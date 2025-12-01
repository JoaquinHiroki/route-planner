#pragma once
#include <vector>
#include <unordered_map>
#include <queue>
#include <stack>
#include <set>
#include <cmath>
#include <limits>
#include <algorithm>
#include <iostream>

struct Edge {
    long long to;
    double weight;
};

class Pathfinder {
public:
    Pathfinder(const std::unordered_map<long long, std::vector<std::pair<long long, double>>>& adj, 
               const std::unordered_map<long long, std::pair<double, double>>& node_coords);

    std::vector<long long> bfs(long long start, long long goal);
    std::vector<long long> dfs(long long start, long long goal);
    std::vector<long long> ucs(long long start, long long goal);
    std::vector<long long> a_star(long long start, long long goal);
    std::vector<long long> iddfs(long long start, long long goal, int max_depth);

private:
    std::unordered_map<long long, std::vector<Edge>> adj_list;
    std::unordered_map<long long, std::pair<double, double>> coords;

    double heuristic(long long node, long long goal);
    bool dls(long long node, long long goal, int depth, std::vector<long long>& path, std::set<long long>& visited);
};
