#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

#include "kdtree.hpp"
#include "pathfinding.hpp"

PYBIND11_MODULE(route_planner_cpp, m) {
    m.doc() = "Route Planner C++ Core optimized algorithms";
    
    py::class_<KDTree>(m, "KDTree")
        .def(py::init<const std::vector<std::pair<long long, std::pair<double, double>>>&>())
        .def("nearest_neighbor", &KDTree::nearest_neighbor);

    py::class_<Pathfinder>(m, "Pathfinder")
        .def(py::init<const std::unordered_map<long long, std::vector<std::pair<long long, double>>>&, 
                      const std::unordered_map<long long, std::pair<double, double>>&>())
        .def("bfs", &Pathfinder::bfs)
        .def("dfs", &Pathfinder::dfs)
        .def("ucs", &Pathfinder::ucs)
        .def("a_star", &Pathfinder::a_star)
        .def("iddfs", &Pathfinder::iddfs);
    
    m.def("add", [](int i, int j) { return i + j; }, "A function that adds two numbers (test)");
}


