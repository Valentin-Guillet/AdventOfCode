
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using Node = int;
using Coords = std::pair<int, int>;

int get_center(const std::vector<std::vector<Node>> &neighbors) {
  std::unordered_set<Node> edges;
  for (Node node = 0; node < (Node)neighbors.size(); ++node) {
    if (neighbors[node].size() < 4)
      edges.insert(node);
  }

  std::vector<std::unordered_set<Node>> levels;
  levels.push_back(std::move(edges));
  size_t index = 0;
  while (!levels[index].empty()) {
    levels.push_back(std::unordered_set<Node>());
    const std::unordered_set<Node> &level = levels[index];
    for (Node node : level) {
      for (Node neigh : neighbors[node]) {
        if (!level.contains(neigh) &&
            (index == 0 || !levels[index - 1].contains(neigh))) {
          levels[index + 1].insert(neigh);
        }
      }
    }
    index++;
  }

  return *levels[levels.size() - 2].begin() + 1;
}

Coords get_coords(const std::vector<std::vector<Node>> &neighbors,
                  const Coords first_coords[3], Node target) {
  Node corner;
  for (Node node = 0; node < (Node)neighbors.size(); ++node) {
    if (neighbors[node].size() == 2) {
      corner = node;
      break;
    }
  }

  std::vector<Coords> node_coords(neighbors.size(), Coords{-1, -1});
  node_coords[corner] = {0, 0};
  node_coords[neighbors[corner][0]] = {0, 1};
  node_coords[neighbors[corner][1]] = {1, 0};

  Coords max_coords;
  std::unordered_set<Node> edge{neighbors[corner][0], neighbors[corner][1]};
  while (!edge.empty()) {
    std::unordered_map<Node, std::vector<Node>> node_parent_map;
    for (Node node : edge) {
      for (Node neigh : neighbors[node]) {
        const Coords &neigh_coords = node_coords[neigh];
        if (neigh_coords.first != -1 && neigh_coords.second != -1)
          continue;
        node_parent_map[neigh].push_back(node);
      }
    }

    std::unordered_set<Node> next_edge;
    for (const auto &[next_node, parents] : node_parent_map) {
      Coords next_coords;
      if (parents.size() == 1) {
        const Coords &parent_coords = node_coords[parents[0]];
        if (parent_coords.first == 0)
          next_coords = {parent_coords.first, parent_coords.second + 1};
        else
          next_coords = {parent_coords.first + 1, parent_coords.second};
      } else {
        next_coords.first = std::max(node_coords[parents[0]].first,
                                     node_coords[parents[1]].first);
        next_coords.second = std::max(node_coords[parents[0]].second,
                                      node_coords[parents[1]].second);
        max_coords.first = next_coords.first;
        max_coords.second = next_coords.second;
      }
      node_coords[next_node] = next_coords;
      next_edge.insert(next_node);
    }
    edge = std::move(next_edge);
  }

  Coords target_coords = node_coords[target - 1];
  size_t hzt_order[3] = {0, 1, 2};
  size_t hzt_target_order[3] = {0, 1, 2};
  std::sort(hzt_order, hzt_order + 2, [&](size_t i, size_t j) {
    return first_coords[i].first < first_coords[j].first;
  });
  std::sort(hzt_target_order, hzt_target_order + 2, [&](size_t i, size_t j) {
    return node_coords[i].first < node_coords[j].first;
  });
  if (hzt_order[0] != hzt_target_order[0]) { // Flip along vertical axis
    target_coords.first = max_coords.first - target_coords.first;
    target_coords.first += (first_coords[0].first - (max_coords.first - node_coords[0].first));
  } else {
    target_coords.first += (first_coords[0].first - node_coords[0].first);
  }

  size_t vrt_order[3] = {0, 1, 2};
  size_t vrt_target_order[3] = {0, 1, 2};
  std::sort(vrt_order, vrt_order + 2, [&](size_t i, size_t j) {
    return first_coords[i].second < first_coords[j].second;
  });
  std::sort(vrt_target_order, vrt_target_order + 2, [&](size_t i, size_t j) {
    return node_coords[i].second < node_coords[j].second;
  });
  if (vrt_order[0] != vrt_target_order[0]) { // Flip along vertical axis
    target_coords.second = max_coords.second - target_coords.second;
    target_coords.second += (first_coords[0].second - (max_coords.second - node_coords[0].second));
  } else {
    target_coords.second += (first_coords[0].second - node_coords[0].second);
  }
  return target_coords;
}

int main(int argc, char *argv[]) {
  bool first_half = true;
  std::string ans;

  std::ifstream myfile("input");
  for (int i = 1; i < argc; ++i) {
    std::string arg(argv[i]);
    if (arg == "-t" || arg == "--test")
      myfile = std::ifstream("test_input");

    else if (arg == "-s" || arg == "--second")
      first_half = false;
  }

  std::vector<std::vector<Node>> neighbors;
  if (myfile.is_open()) {
    std::string input;
    while (getline(myfile, input)) {
      size_t ind = input.find('-');
      Node node1 = std::stoi(input.substr(0, ind++)) - 1;
      while (true) {
        size_t end_ind = input.find(',', ind + 1);
        Node node2 = std::stoi(input.substr(ind, end_ind - ind)) - 1;
        Node min_node = std::min(node1, node2);
        Node max_node = std::max(node1, node2);
        while (neighbors.size() < (size_t)max_node + 1)
          neighbors.push_back(std::vector<Node>());
        neighbors[min_node].push_back(max_node);
        neighbors[max_node].push_back(min_node);
        if (end_ind == std::string::npos)
          break;
        ind = end_ind + 1;
      }
    }
    myfile.close();
  } else {
    std::cout << "Unable to open file" << std::endl;
    return 1;
  }

  if (first_half) {
    ans = std::to_string(get_center(neighbors));
  } else {
    Coords fixed_coords[3] = {{47, 30}, {29, 59}, {56, 35}};
    Coords coords = get_coords(neighbors, fixed_coords, 2026);
    ans = std::to_string(coords.first) + ',' + std::to_string(coords.second);
  }

  std::cout << "Answer : " << ans << std::endl;
  return 0;
}
