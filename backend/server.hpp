#pragma once
#include <string>
#include "state.hpp"

struct HttpRequest {
    std::string method;
    std::string path;
    std::string body;
};

HttpRequest  parse_request(const std::string& raw);
std::string  route_request(const HttpRequest& req, AppState& state);
void         run_server(AppState& state, int port);

// Path helpers
bool        path_starts(const std::string& path, const std::string& prefix);
std::string path_segment(const std::string& path, int index); // 0-based, split by '/'
int         segment_int(const std::string& path, int index);
