#include "kdtree.hpp"

KDTree::KDTree(const std::vector<std::pair<long long, std::pair<double, double>>>& input_points) {
    std::vector<Point> points;
    points.reserve(input_points.size());
    for (const auto& p : input_points) {
        points.push_back({p.second.first, p.second.second, p.first});
    }
    root = build(points, 0);
}

std::unique_ptr<Node> KDTree::build(std::vector<Point>& points, int depth) {
    if (points.empty()) return nullptr;

    int axis = depth % 2;
    size_t mid = points.size() / 2;

    std::nth_element(points.begin(), points.begin() + mid, points.end(),
        [axis](const Point& a, const Point& b) {
            return axis == 0 ? a.x < b.x : a.y < b.y;
        });

    auto node = std::make_unique<Node>(points[mid], axis);
    
    std::vector<Point> left_points(points.begin(), points.begin() + mid);
    std::vector<Point> right_points(points.begin() + mid + 1, points.end());

    node->left = build(left_points, depth + 1);
    node->right = build(right_points, depth + 1);

    return node;
}

double KDTree::dist_sq(const Point& p1, double x, double y) {
    return (p1.x - x) * (p1.x - x) + (p1.y - y) * (p1.y - y);
}

void KDTree::nearest(Node* node, double x, double y, Node*& best, double& min_dist_sq) {
    if (!node) return;

    double d = dist_sq(node->point, x, y);
    if (d < min_dist_sq) {
        min_dist_sq = d;
        best = node;
    }

    int axis = node->axis;
    double diff = (axis == 0 ? x - node->point.x : y - node->point.y);

    Node* near = (diff < 0) ? node->left.get() : node->right.get();
    Node* far = (diff < 0) ? node->right.get() : node->left.get();

    nearest(near, x, y, best, min_dist_sq);

    if (diff * diff < min_dist_sq) {
        nearest(far, x, y, best, min_dist_sq);
    }
}

long long KDTree::nearest_neighbor(double x, double y) {
    if (!root) return -1;
    Node* best = nullptr;
    double min_dist_sq = std::numeric_limits<double>::max();
    nearest(root.get(), x, y, best, min_dist_sq);
    return best ? best->point.id : -1;
}
