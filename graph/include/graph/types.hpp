#pragma once

#include <cstddef>
#include <vector>
#include <set>
#include <limits>
#include "graph.hpp"
#include "../../../tests/linalg/include/Matrix.h"

using node_name_t = std::size_t; // имена вершин
using weight_t = double; // веса ребер
using matrix_t = linalg::Matrix; // матрица смежности

template <typename T>
using graph_t = graph::Graph<node_name_t, T, weight_t>; // шаблон графа

using component_t = std::set<node_name_t>; // компонента сильной связности
using components_t = std::vector<component_t>; // компоненты сильной связности
using route_t = std::vector<node_name_t>; // маршрут

constexpr weight_t INF = std::numeric_limits<weight_t>::infinity();
constexpr weight_t EPS = 1e-12;