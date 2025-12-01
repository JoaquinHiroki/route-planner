#include "pathfinding.hpp"

Pathfinder::Pathfinder(const std::unordered_map<long long, std::vector<std::pair<long long, double>>>& input_adj,
                       const std::unordered_map<long long, std::pair<double, double>>& input_coords) {
    for (const auto& kv : input_adj) {
        std::vector<Edge> edges;
        for (const auto& p : kv.second) {
            edges.push_back({p.first, p.second});
        }
        adj_list[kv.first] = edges;
    }
    coords = input_coords;
}

std::vector<long long> Pathfinder::bfs(long long start, long long goal) {
    std::queue<std::vector<long long>> q;
    q.push({start});
    std::set<long long> visited;
    visited.insert(start);

    while (!q.empty()) {
        std::vector<long long> path = q.front();
        q.pop();
        long long node = path.back();

        if (node == goal) return path;

        if (adj_list.find(node) != adj_list.end()) {
            for (const auto& edge : adj_list[node]) {
                if (visited.find(edge.to) == visited.end()) {
                    visited.insert(edge.to);
                    std::vector<long long> new_path = path;
                    new_path.push_back(edge.to);
                    q.push(new_path);
                }
            }
        }
    }
    return {};
}

std::vector<long long> Pathfinder::dfs(long long start, long long goal) {
    std::stack<std::vector<long long>> s;
    s.push({start});
    std::set<long long> visited;
    visited.insert(start);

    while (!s.empty()) {
        std::vector<long long> path = s.top();
        s.pop();
        long long node = path.back();

        if (node == goal) return path;

        if (adj_list.find(node) != adj_list.end()) {
            for (const auto& edge : adj_list[node]) {
                if (visited.find(edge.to) == visited.end()) {
                    visited.insert(edge.to);
                    std::vector<long long> new_path = path;
                    new_path.push_back(edge.to);
                    s.push(new_path);
                }
            }
        }
    }
    return {};
}

std::vector<long long> Pathfinder::ucs(long long start, long long goal) {
    std::priority_queue<std::pair<double, long long>, std::vector<std::pair<double, long long>>, std::greater<std::pair<double, long long>>> pq;
    pq.push({0.0, start});
    
    std::unordered_map<long long, double> cost_so_far;
    cost_so_far[start] = 0.0;
    
    std::unordered_map<long long, long long> came_from;
    came_from[start] = -1;

    while (!pq.empty()) {
        auto current_pair = pq.top();
        pq.pop();
        double current_cost = current_pair.first;
        long long current = current_pair.second;

        if (current == goal) {
            std::vector<long long> path;
            long long curr = goal;
            while (curr != -1) {
                path.push_back(curr);
                curr = came_from[curr];
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        if (current_cost > cost_so_far[current]) continue;

        if (adj_list.find(current) != adj_list.end()) {
            for (const auto& edge : adj_list[current]) {
                double new_cost = cost_so_far[current] + edge.weight;
                if (cost_so_far.find(edge.to) == cost_so_far.end() || new_cost < cost_so_far[edge.to]) {
                    cost_so_far[edge.to] = new_cost;
                    pq.push({new_cost, edge.to});
                    came_from[edge.to] = current;
                }
            }
        }
    }
    return {};
}

double Pathfinder::heuristic(long long node, long long goal) {
    if (coords.find(node) == coords.end() || coords.find(goal) == coords.end()) return 0.0;
    double dx = coords[node].first - coords[goal].first;
    double dy = coords[node].second - coords[goal].second;
    return std::sqrt(dx*dx + dy*dy);
}

std::vector<long long> Pathfinder::a_star(long long start, long long goal) {
    std::priority_queue<std::pair<double, long long>, std::vector<std::pair<double, long long>>, std::greater<std::pair<double, long long>>> pq;
    pq.push({0.0, start});
    
    std::unordered_map<long long, double> cost_so_far;
    cost_so_far[start] = 0.0;
    
    std::unordered_map<long long, long long> came_from;
    came_from[start] = -1;

    while (!pq.empty()) {
        auto current_pair = pq.top();
        pq.pop();
        long long current = current_pair.second;

        if (current == goal) {
            std::vector<long long> path;
            long long curr = goal;
            while (curr != -1) {
                path.push_back(curr);
                curr = came_from[curr];
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        if (adj_list.find(current) != adj_list.end()) {
            for (const auto& edge : adj_list[current]) {
                double new_cost = cost_so_far[current] + edge.weight;
                if (cost_so_far.find(edge.to) == cost_so_far.end() || new_cost < cost_so_far[edge.to]) {
                    cost_so_far[edge.to] = new_cost;
                    double priority = new_cost + heuristic(edge.to, goal);
                    pq.push({priority, edge.to});
                    came_from[edge.to] = current;
                }
            }
        }
    }
    return {};
}

bool Pathfinder::dls(long long node, long long goal, int depth, std::vector<long long>& path, std::set<long long>& visited) {
    path.push_back(node);
    visited.insert(node);

    if (node == goal) return true;
    if (depth <= 0) {
        path.pop_back();
        visited.erase(node);
        return false;
    }

    if (adj_list.find(node) != adj_list.end()) {
        for (const auto& edge : adj_list[node]) {
            if (visited.find(edge.to) == visited.end()) {
                if (dls(edge.to, goal, depth - 1, path, visited)) return true;
            }
        }
    }

    path.pop_back();
    visited.erase(node);
    return false;
}

std::vector<long long> Pathfinder::iddfs(long long start, long long goal, int max_depth) {
    for (int depth = 0; depth <= max_depth; ++depth) {
        std::vector<long long> path;
        std::set<long long> visited;
        if (dls(start, goal, depth, path, visited)) {
            return path;
        }
    }
    return {};
}
