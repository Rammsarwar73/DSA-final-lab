#include "server.hpp"
#include "utils/response.hpp"
#include "api/warehouse_api.hpp"
#include "api/route_api.hpp"
#include "api/inventory_api.hpp"
#include "api/rack_api.hpp"
#include "api/network_api.hpp"

#include <winsock2.h>
#include <ws2tcpip.h>
#include <sstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cctype>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

// ── Path helpers ──────────────────────────────────────────────────────────────

bool path_starts(const string& path, const string& prefix) {
    return path.rfind(prefix, 0) == 0;
}

static vector<string> split_path(const string& path) {
    vector<string> segs;
    istringstream ss(path);
    string seg;
    while (getline(ss, seg, '/'))
        if (!seg.empty()) segs.push_back(seg);
    return segs;
}

string path_segment(const string& path, int index) {
    auto segs = split_path(path);
    if (index < 0 || index >= (int)segs.size()) return "";
    return segs[index];
}

int segment_int(const string& path, int index) {
    string s = path_segment(path, index);
    if (s.empty()) return 0;
    try { return stoi(s); } catch (...) { return 0; }
}

// ── HTTP request parser ───────────────────────────────────────────────────────

HttpRequest parse_request(const string& raw) {
    HttpRequest req;
    istringstream ss(raw);
    string line;

    if (!getline(ss, line)) return req;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    istringstream rl(line);
    rl >> req.method >> req.path;

    // Strip query string
    auto q = req.path.find('?');
    if (q != string::npos) req.path = req.path.substr(0, q);

    // Find Content-Length in headers
    int content_length = 0;
    while (getline(ss, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) break;
        string lower = line;
        transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c){ return tolower(c); });
        if (lower.rfind("content-length:", 0) == 0)
            try { content_length = stoi(line.substr(15)); } catch (...) {}
    }

    if (content_length > 0) {
        req.body.resize(content_length);
        ss.read(&req.body[0], content_length);
    }
    return req;
}

// ── Router ────────────────────────────────────────────────────────────────────

string route_request(const HttpRequest& req, AppState& state) {
    const string& m = req.method;
    const string& p = req.path;

    if (m == "OPTIONS") return http::options_preflight();

    if (p == "/api/warehouses") {
        if (m == "GET")  return warehouse_api::get_all(state);
        if (m == "POST") return warehouse_api::create(state, req.body);
    }
    if (path_starts(p, "/api/warehouses/")) {
        auto segs = split_path(p);
        if (segs.size() == 3 && m == "DELETE")
            return warehouse_api::del(state, stoi(segs[2]));
    }

    if (p == "/api/routes") {
        if (m == "GET")  return route_api::get_all(state);
        if (m == "POST") return route_api::create(state, req.body);
    }
    if (path_starts(p, "/api/routes/")) {
        auto segs = split_path(p);
        if (segs.size() == 4 && m == "DELETE")
            return route_api::del(state, stoi(segs[2]), stoi(segs[3]));
    }

    if (p == "/api/mst" && m == "GET") return network_api::get_mst(state);

    if (path_starts(p, "/api/bfs/") && m == "GET") {
        auto segs = split_path(p);
        if (segs.size() == 3) return network_api::get_bfs(state, stoi(segs[2]));
    }

    if (path_starts(p, "/api/inventory/")) {
        auto segs = split_path(p);
        if (segs.size() == 3) {
            int wid = stoi(segs[2]);
            if (m == "GET")  return inventory_api::get_all(state, wid);
            if (m == "POST") return inventory_api::upsert(state, wid, req.body);
        }
        if (segs.size() == 4) {
            int wid = stoi(segs[2]); string sku = segs[3];
            if (m == "GET")    return inventory_api::get_sku(state, wid, sku);
            if (m == "DELETE") return inventory_api::del(state, wid, sku);
        }
    }

    if (path_starts(p, "/api/rack/")) {
        auto segs = split_path(p);
        if (segs.size() == 3 && m == "GET")
            return rack_api::get_stack(state, stoi(segs[2]));
        if (segs.size() == 4 && m == "POST") {
            int wid = stoi(segs[2]);
            if (segs[3] == "push") return rack_api::push(state, wid, req.body);
            if (segs[3] == "pop")  return rack_api::pop(state, wid);
        }
    }

    return http::not_found();
}

// ── Server loop ───────────────────────────────────────────────────────────────

void run_server(AppState& state, int port) {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { cerr << "WSAStartup failed\n"; return; }

    SOCKET srv = socket(AF_INET, SOCK_STREAM, 0);
    if (srv == INVALID_SOCKET) { cerr << "socket() failed\n"; WSACleanup(); return; }

    int opt = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons((u_short)port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(srv, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cerr << "bind() failed on port " << port << "\n";
        closesocket(srv); WSACleanup(); return;
    }

    listen(srv, SOMAXCONN);
    cout << "Supply Chain API running on http://localhost:" << port << "\n";

    while (true) {
        SOCKET client = accept(srv, nullptr, nullptr);
        if (client == INVALID_SOCKET) continue;
        char buf[65536] = {};
        int  bytes = recv(client, buf, sizeof(buf) - 1, 0);
        if (bytes > 0) {
            HttpRequest req  = parse_request(string(buf, bytes));
            string      resp = route_request(req, state);
            send(client, resp.c_str(), (int)resp.size(), 0);
        }
        closesocket(client);
    }

    closesocket(srv);
    WSACleanup();
}
