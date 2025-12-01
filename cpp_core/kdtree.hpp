#pragma once
#include <vector>
#include <memory>
#include <cmath>
#include <algorithm>
#include <limits>

struct Point {
    double x, y;
    long long id;
};

struct Node {
    Point point;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
    int axis;

    Node(Point pt, int ax) : point(pt), axis(ax), left(nullptr), right(nullptr) {}
};

class KDTree {
public:
    KDTree(const std::vector<std::pair<long long, std::pair<double, double>>>& points);
    long long nearest_neighbor(double x, double y);

private:
    std::unique_ptr<Node> root;
    std::unique_ptr<Node> build(std::vector<Point>& points, int depth);
    void nearest(Node* node, double x, double y, Node*& best, double& min_dist_sq);
    double dist_sq(const Point& p1, double x, double y);
};
