#include "server.hpp"
#include "state.hpp"
#include <iostream>

static void seed_data(AppState& state) {
    // ── Warehouses ────────────────────────────────────────────────────────────
    auto add_wh = [&](const std::string& name, const std::string& loc) {
        int id = state.next_id++;
        state.warehouses[id] = {id, name, loc};
        state.graph.add_node(id);
        return id;
    };

    int w1 = add_wh("Karachi Hub",       "Karachi, Sindh");
    int w2 = add_wh("Lahore Central",    "Lahore, Punjab");
    int w3 = add_wh("Islamabad Depot",   "Islamabad, ICT");
    int w4 = add_wh("Faisalabad Store",  "Faisalabad, Punjab");

    // ── Routes (cost = distance in km) ───────────────────────────────────────
    auto add_rt = [&](int s, int d, double cost) {
        state.routes.push_back({s, d, cost});
        state.graph.add_edge(s, d, cost);
    };

    add_rt(w1, w2, 1210.0);
    add_rt(w2, w3,  380.0);
    add_rt(w2, w4,  180.0);
    add_rt(w3, w4,  310.0);
    add_rt(w1, w4, 1100.0);

    // ── Inventory (AVL tree per warehouse) ───────────────────────────────────
    state.inventories[w1].insert("SKU-ELEC-001", 120);
    state.inventories[w1].insert("SKU-FURN-002",  45);
    state.inventories[w1].insert("SKU-APPL-003",  80);

    state.inventories[w2].insert("SKU-CLTH-001", 200);
    state.inventories[w2].insert("SKU-ELEC-001",  60);
    state.inventories[w2].insert("SKU-FOOD-004", 300);

    state.inventories[w3].insert("SKU-APPL-003",  30);
    state.inventories[w3].insert("SKU-FOOD-004", 150);
    state.inventories[w3].insert("SKU-TOOL-005",  90);

    state.inventories[w4].insert("SKU-FURN-002",  55);
    state.inventories[w4].insert("SKU-TOOL-005",  70);
    state.inventories[w4].insert("SKU-CLTH-001", 110);

    // ── Pallet racks (Stack per warehouse) ───────────────────────────────────
    state.racks[w1].push("PLT-KHI-001");
    state.racks[w1].push("PLT-KHI-002");

    state.racks[w2].push("PLT-LHR-001");
    state.racks[w2].push("PLT-LHR-002");

    state.racks[w3].push("PLT-ISB-001");

    state.racks[w4].push("PLT-FSD-001");
    state.racks[w4].push("PLT-FSD-002");

    std::cout << "Seed data loaded: "
              << state.warehouses.size() << " warehouses, "
              << state.routes.size()     << " routes\n";
}

int main() {
    AppState state;
    seed_data(state);
    run_server(state, 8080);
    return 0;
}
