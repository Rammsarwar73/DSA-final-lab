#pragma once
#include <string>
#include "../state.hpp"

namespace route_api {
    std::string get_all(AppState& state);
    std::string create(AppState& state, const std::string& body);
    std::string del(AppState& state, int src, int dst);
}
