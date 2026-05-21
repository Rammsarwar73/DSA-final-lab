#pragma once
#include <string>
#include "../state.hpp"

namespace network_api {
    std::string get_mst(AppState& state);
    std::string get_bfs(AppState& state, int start_id);
}
