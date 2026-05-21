#include "network_api.hpp"
#include "../utils/json_helper.hpp"
#include "../utils/response.hpp"

using namespace std;

namespace network_api {

string get_mst(AppState& state) {
    auto [edges, total] = state.graph.prim_mst();
    vector<string> arr;
    for (auto& [src, dst, cost] : edges)
        arr.push_back(json::object({{"src", json::num(src)}, {"dst", json::num(dst)}, {"cost", json::num(cost)}}));
    return http::ok(json::object({{"edges", json::array(arr)}, {"totalCost", json::num(total)}}));
}

string get_bfs(AppState& state, int start_id) {
    if (!state.warehouses.count(start_id)) return http::not_found("Warehouse not found");
    auto order = state.graph.bfs(start_id);
    vector<string> arr;
    for (int id : order) {
        string name = state.warehouses.count(id) ? state.warehouses[id].name : "Unknown";
        arr.push_back(json::object({{"id", json::num(id)}, {"name", json::str(name)}}));
    }
    return http::ok(json::object({{"startId", json::num(start_id)}, {"traversal", json::array(arr)}, {"reachable", json::num((int)order.size())}}));
}

} // namespace network_api
