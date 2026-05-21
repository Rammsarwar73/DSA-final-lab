#include "route_api.hpp"
#include "../utils/json_helper.hpp"
#include "../utils/response.hpp"
#include <algorithm>

using namespace std;

namespace route_api {

string get_all(AppState& state) {
    vector<string> items;
    for (auto& r : state.routes)
        items.push_back(json::object({{"src", json::num(r.src)}, {"dst", json::num(r.dst)}, {"cost", json::num(r.cost)}}));
    return http::ok(json::array(items));
}

string create(AppState& state, const string& body) {
    int    src  = json::extract_int(body, "src");
    int    dst  = json::extract_int(body, "dst");
    double cost = json::extract_double(body, "cost");

    if (src == 0 || dst == 0)           return http::bad_request("src and dst are required");
    if (src == dst)                      return http::bad_request("src and dst must differ");
    if (!state.warehouses.count(src))    return http::bad_request("src warehouse not found");
    if (!state.warehouses.count(dst))    return http::bad_request("dst warehouse not found");
    if (cost <= 0)                       return http::bad_request("cost must be positive");

    // Remove existing route between the same pair if any
    state.routes.erase(
        remove_if(state.routes.begin(), state.routes.end(),
            [src, dst](const Route& r){
                return (r.src == src && r.dst == dst) || (r.src == dst && r.dst == src);
            }),
        state.routes.end());

    state.routes.push_back({src, dst, cost});
    state.graph.add_edge(src, dst, cost);

    return http::ok(json::object({{"src", json::num(src)}, {"dst", json::num(dst)}, {"cost", json::num(cost)}}));
}

string del(AppState& state, int src, int dst) {
    size_t before = state.routes.size();
    state.routes.erase(
        remove_if(state.routes.begin(), state.routes.end(),
            [src, dst](const Route& r){
                return (r.src == src && r.dst == dst) || (r.src == dst && r.dst == src);
            }),
        state.routes.end());
    if (state.routes.size() == before) return http::not_found("Route not found");
    state.graph.remove_edge(src, dst);
    return http::ok("{\"success\":true}");
}

} // namespace route_api
