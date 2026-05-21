#pragma once
#include <string>
#include "../state.hpp"

namespace inventory_api {
    std::string get_all(AppState& state, int warehouse_id);
    std::string get_sku(AppState& state, int warehouse_id, const std::string& sku);
    std::string upsert(AppState& state, int warehouse_id, const std::string& body);
    std::string del(AppState& state, int warehouse_id, const std::string& sku);
}
