#pragma once
#include <map>
#include <vector>
#include "models/warehouse.hpp"
#include "models/route.hpp"
#include "ds/graph.hpp"
#include "ds/avl_tree.hpp"
#include "ds/stack.hpp"

struct AppState {
    std::map<int, Warehouse>          warehouses;
    std::vector<Route>                routes;
    Graph                             graph;
    std::map<int, AVLTree>            inventories;   // one AVL tree per warehouse id
    std::map<int, Stack<std::string>> racks;         // one stack per warehouse id
    int                               next_id = 1;
};
