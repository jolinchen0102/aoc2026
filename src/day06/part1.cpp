#include "logging.h"
#include "utils.h"
#include <__config>
#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <stdio.h>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using std::getline;
using std::ifstream;
using std::string;
using iss = std::istringstream;
using std::println;

using Id = std::uint32_t;
using UniqueIds = std::unordered_set<Id>;
static UniqueIds unique_ids;
using Grid = std::unordered_map<Id, UniqueIds>;
static Grid grid;

void print_grid() {
  std::cout << "------------------" << std::endl;
  for (const auto &[key, neighbors] : grid) {
    std::cout << key << ": ";
    for (auto nei : neighbors) {
      std::cout << nei << ", ";
    }
    std::cout << std::endl;
  }
  std::cout << "++++++++++++++++++" << std::endl;
}

struct Edge {
  Id Src{};
  std::vector<Id> Dests;

  void AddToUniqueIds() {
    unique_ids.insert(Src);
    for (auto id : Dests) {
      unique_ids.insert(id);
    }
  }

  void AddToGrid() {
    for (auto neighbour : Dests) {
      grid[Src].insert(neighbour);
      grid[neighbour].insert(Src);
    }
    // print_grid();
  }
};

Id to_id(std::string_view s) {
  Id v{};
  std::from_chars(s.data(), s.data() + s.size(), v);
  return v;
}

Edge parse_line(std::string_view cmd) {
  Edge e;
  size_t start = 0;
  size_t end = cmd.find('-');
  e.Src = to_id(cmd.substr(start, end - start));
  start = end + 1;
  end = cmd.find(',');
  while (end != std::string::npos) {
    e.Dests.push_back(to_id(cmd.substr(start, end - start)));
    start = end + 1;
    end = cmd.find(',', start);
  }
  end = cmd.size();
  e.Dests.push_back(to_id(cmd.substr(start, end - start)));
  return e;
}

UniqueIds find_nodes_in_dist(Id node, size_t k) {
  UniqueIds levels;
  levels.insert(node);
  UniqueIds visited;
  for (size_t i = 0; i < k; i++) {
    UniqueIds neighbors;
    for (auto s : levels) {
      visited.insert(s);
      for (auto dst : grid[s]) {
        if (!visited.contains(dst)) {
          neighbors.insert(dst);
        }
      }
    }
    levels = std::move(neighbors);
  }
  return levels;
}

int solve(const char *filename) {
  assert(filename != NULL);
  std::ifstream input_file{filename};
  if (!input_file.is_open()) {
    println("Couldn't open input file {}", filename);
  }
  std::string cmd;

  while (getline(input_file, cmd)) {
    if (cmd.empty())
      break;
    Edge e = parse_line(cmd);
    e.AddToUniqueIds();
    e.AddToGrid();
  }

  auto num_ids = unique_ids.size();
  auto num_edge_nodes = std::sqrt(num_ids);
  auto dist_to_center = num_edge_nodes - 1;

  std::vector<Id> corners;
  corners.reserve(4);
  for (const auto &[key, neighbors] : grid) {
    if (neighbors.size() == 2) {
      corners.push_back(key);
    }
  }
  assert_msg(corners.size() == 4, "found %lu corners", corners.size());
  UniqueIds set_a = find_nodes_in_dist(corners[0], dist_to_center);
  UniqueIds set_b = find_nodes_in_dist(corners[1], dist_to_center);
  UniqueIds set_c = find_nodes_in_dist(corners[2], dist_to_center);
  for (auto const &node : set_a) {
    if (set_b.contains(node) && set_c.contains(node)) {
      return node;
    }
  }

  return -1;
}

int main(int argc, char **argv) {
  assert(argc >= 2 && "Give an input file as argument");
  char *filename = argv[1];
  println("Using input file: {}", filename);
  int res = solve(filename);
  println("answer: {}", res);
}