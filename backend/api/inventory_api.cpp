#include "inventory_api.hpp"
#include "../utils/json_helper.hpp"
#include "../utils/response.hpp"

using namespace std;

namespace inventory_api {

string get_all(AppState& state, int wid) {
    if (!state.warehouses.count(wid)) return http::not_found("Warehouse not found");
    vector<string> items;
    for (auto& [sku, qty] : state.inventories[wid].inorder())
        items.push_back(json::object({{"sku", json::str(sku)}, {"quantity", json::num(qty)}}));
    return http::ok(json::array(items));
}

string get_sku(AppState& state, int wid, const string& sku) {
    if (!state.warehouses.count(wid)) return http::not_found("Warehouse not found");
    int qty = state.inventories[wid].search(sku);
    if (qty < 0) return http::not_found("SKU not found");
    return http::ok(json::object({{"sku", json::str(sku)}, {"quantity", json::num(qty)}}));
}

string upsert(AppState& state, int wid, const string& body) {
    if (!state.warehouses.count(wid)) return http::not_found("Warehouse not found");
    string sku = json::extract_string(body, "sku");
    int    qty = json::extract_int(body, "quantity");
    if (sku.empty()) return http::bad_request("sku is required");
    if (qty < 0)     return http::bad_request("quantity cannot be negative");
    state.inventories[wid].insert(sku, qty);
    return http::ok(json::object({{"sku", json::str(sku)}, {"quantity", json::num(qty)}}));
}

string del(AppState& state, int wid, const string& sku) {
    if (!state.warehouses.count(wid)) return http::not_found("Warehouse not found");
    if (state.inventories[wid].search(sku) < 0) return http::not_found("SKU not found");
    state.inventories[wid].remove(sku);
    return http::ok("{\"success\":true}");
}

} // namespace inventory_api
