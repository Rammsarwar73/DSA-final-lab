#include "rack_api.hpp"
#include "../utils/json_helper.hpp"
#include "../utils/response.hpp"

using namespace std;

namespace rack_api {

static string stack_to_json(Stack<string>& s) {
    const auto& items = s.items();
    vector<string> arr;
    for (int i = (int)items.size() - 1; i >= 0; --i) // top-to-bottom
        arr.push_back(json::str(items[i]));
    return json::array(arr);
}

string get_stack(AppState& state, int wid) {
    if (!state.warehouses.count(wid)) return http::not_found("Warehouse not found");
    auto& rack = state.racks[wid];
    return http::ok(json::object({{"warehouseId", json::num(wid)}, {"size", json::num(rack.size())}, {"pallets", stack_to_json(rack)}}));
}

string push(AppState& state, int wid, const string& body) {
    if (!state.warehouses.count(wid)) return http::not_found("Warehouse not found");
    string pallet = json::extract_string(body, "palletId");
    if (pallet.empty()) return http::bad_request("palletId is required");
    auto& rack = state.racks[wid];
    rack.push(pallet);
    return http::ok(json::object({{"warehouseId", json::num(wid)}, {"pushed", json::str(pallet)}, {"size", json::num(rack.size())}, {"pallets", stack_to_json(rack)}}));
}

string pop(AppState& state, int wid) {
    if (!state.warehouses.count(wid)) return http::not_found("Warehouse not found");
    auto& rack = state.racks[wid];
    if (rack.empty()) return http::bad_request("Rack is empty");
    string popped = rack.pop();
    return http::ok(json::object({{"warehouseId", json::num(wid)}, {"popped", json::str(popped)}, {"size", json::num(rack.size())}, {"pallets", stack_to_json(rack)}}));
}

} // namespace rack_api
