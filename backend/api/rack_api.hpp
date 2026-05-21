#pragma once
#include <string>
#include "../state.hpp"

namespace rack_api {
    std::string get_stack(AppState& state, int warehouse_id);
    std::string push(AppState& state, int warehouse_id, const std::string& body);
    std::string pop(AppState& state, int warehouse_id);
}
