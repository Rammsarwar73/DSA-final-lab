#pragma once
#include <map>
#include <vector>
#include <tuple>

class Graph {
public:
    void add_node(int id);
    void remove_node(int id);
    void add_edge(int src, int dst, double cost);
    void remove_edge(int src, int dst);
    bool has_node(int id) const;

    std::vector<int> get_nodes() const;
    std::vector<std::tuple<int,int,double>> get_edges() const;

    std::pair<std::vector<std::tuple<int,int,double>>, double> prim_mst() const;
    std::vector<int> bfs(int start) const;

private:
    std::map<int, std::vector<std::pair<int,double>>> adj_;
};
