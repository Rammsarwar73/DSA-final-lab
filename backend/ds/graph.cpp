#include "graph.hpp"
#include <set>
#include <queue>
#include <algorithm>

using namespace std;

void Graph::add_node(int id) {
    if (!adj_.count(id)) adj_[id] = {};
}

void Graph::remove_node(int id) {
    adj_.erase(id);
    for (auto& [_, edges] : adj_)
        edges.erase(remove_if(edges.begin(), edges.end(),
            [id](auto& e){ return e.first == id; }), edges.end());
}

void Graph::add_edge(int src, int dst, double cost) {
    add_node(src); add_node(dst);
    remove_edge(src, dst);
    adj_[src].push_back({dst, cost});
    adj_[dst].push_back({src, cost});
}

void Graph::remove_edge(int src, int dst) {
    auto rm = [](auto& vec, int target) {
        vec.erase(remove_if(vec.begin(), vec.end(),
            [target](auto& e){ return e.first == target; }), vec.end());
    };
    if (adj_.count(src)) rm(adj_[src], dst);
    if (adj_.count(dst)) rm(adj_[dst], src);
}

bool Graph::has_node(int id) const { return adj_.count(id) > 0; }

vector<int> Graph::get_nodes() const {
    vector<int> nodes;
    for (auto& [id, _] : adj_) nodes.push_back(id);
    return nodes;
}

vector<tuple<int,int,double>> Graph::get_edges() const {
    vector<tuple<int,int,double>> edges;
    set<pair<int,int>> seen;
    for (auto& [src, neighbors] : adj_) {
        for (auto& [dst, cost] : neighbors) {
            auto key = pair{min(src, dst), max(src, dst)};
            if (!seen.count(key)) {
                seen.insert(key);
                edges.push_back({src, dst, cost});
            }
        }
    }
    return edges;
}

pair<vector<tuple<int,int,double>>, double> Graph::prim_mst() const {
    if (adj_.empty()) return {{}, 0.0};

    using Edge = tuple<double,int,int>; // (cost, from, to)
    priority_queue<Edge, vector<Edge>, greater<Edge>> pq;
    set<int> visited;
    vector<tuple<int,int,double>> mst;
    double total = 0.0;

    int start = adj_.begin()->first;
    visited.insert(start);
    for (auto& [nbr, cost] : adj_.at(start))
        pq.push({cost, start, nbr});

    while (!pq.empty()) {
        auto [cost, from, to] = pq.top(); pq.pop();
        if (visited.count(to)) continue;
        visited.insert(to);
        mst.push_back({from, to, cost});
        total += cost;
        for (auto& [nbr, c] : adj_.at(to))
            if (!visited.count(nbr)) pq.push({c, to, nbr});
    }
    return {mst, total};
}

vector<int> Graph::bfs(int start) const {
    if (!adj_.count(start)) return {};
    vector<int> order;
    set<int> visited;
    queue<int> q;
    visited.insert(start);
    q.push(start);
    while (!q.empty()) {
        int node = q.front(); q.pop();
        order.push_back(node);
        for (auto& [nbr, _] : adj_.at(node))
            if (!visited.count(nbr)) { visited.insert(nbr); q.push(nbr); }
    }
    return order;
}
