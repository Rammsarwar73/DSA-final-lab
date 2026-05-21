#include "warehouse_api.hpp"
#include "../utils/json_helper.hpp"
#include "../utils/response.hpp"
#include <algorithm>

using namespace std;

namespace warehouse_api {

string get_all(AppState& state) {
    vector<string> items;
    for (auto& [id, w] : state.warehouses)
        items.push_back(json::object({{"id", json::num(w.id)}, {"name", json::str(w.name)}, {"location", json::str(w.location)}}));
    return http::ok(json::array(items));
}

string create(AppState& state, const string& body) {
    string name     = json::extract_string(body, "name");
    string location = json::extract_string(body, "location");
    if (name.empty()) return http::bad_request("name is required");

    int id = state.next_id++;
    state.warehouses[id] = {id, name, location};
    state.graph.add_node(id);

    return http::ok(json::object({{"id", json::num(id)}, {"name", json::str(name)}, {"location", json::str(location)}}));
}

string del(AppState& state, int id) {
    if (!state.warehouses.count(id)) return http::not_found("Warehouse not found");
    state.warehouses.erase(id);
    state.graph.remove_node(id);
    state.inventories.erase(id);
    state.racks.erase(id);
    state.routes.erase(
        remove_if(state.routes.begin(), state.routes.end(),
            [id](const Route& r){ return r.src == id || r.dst == id; }),
        state.routes.end());
    return http::ok("{\"success\":true}");
}

} // namespace warehouse_api
