#include "logging.h"
#include "utils.h"
#include <algorithm>
#include <atomic>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <stdio.h>
#include <unordered_map>
#include <vector>

using std::getline;
using std::ifstream;
using std::string;
using iss = std::istringstream;
using std::println;

using Grid = std::vector<std::string>;

struct Coordinate {
  int row;
  int col;
  Coordinate operator-(const Coordinate &other) const {
    return {this->row - other.row, this->col - other.col};
  }
  Coordinate operator+(const Coordinate &other) const {
    return {this->row + other.row, this->col + other.col};
  }

  bool isInRange(size_t nr, size_t nc) {
    if (row >= 0 && row < nr && col >= 0 && col < nc) {
      return true;
    }
    return false;
  }

  bool isTree(const Grid &grid) {
    size_t num_rows = grid.size();
    size_t num_cols = grid[0].size();
    if (!isInRange(num_rows, num_cols)) {
      return false;
    }
    if (grid[row][col] != '#') {
      return false;
    }
    return true;
  }
};

std::ostream &operator<<(std::ostream &os, const Coordinate &c) {
  os << "(" << c.row << "," << c.col << ")";
  return os;
}

bool rotate(const Grid &grid, const Coordinate &a, const Coordinate &b) {
  Coordinate dab = a - b; // a->b : (x, y)
  Coordinate dac = Coordinate{.row = -dab.col, .col = dab.row};
  Coordinate c = a + dac;
  if (!c.isTree(grid) || c.row <= a.row) {
    return false;
  }
  Coordinate d = b + dac;
  if (!d.isTree(grid)) {
    return false;
  }
  return true;
}

int solve(const char *filename) {
  assert(filename != NULL);
  std::ifstream input_file(filename);
  if (!input_file.is_open()) {
    println("Couldn't open input file {}", filename);
  }

  uint64_t res = 0;
  string cmd;
  Grid grid;
  std::vector<Coordinate> trees;
  size_t num_rows = get_num_rows(filename);
  size_t num_cols = get_num_cols(filename);
  int r = 0;
  while (getline(input_file, cmd)) {
    if (cmd.empty())
      break;
    grid.push_back(cmd);
    auto k = cmd.size();
    for (int c = 0; c < k; c++) {
      if (cmd[c] == '#') {
        trees.push_back(Coordinate{.row = r, .col = c});
      }
    }
    r++;
  }
  std::cout << trees.size() << std::endl;

  size_t n_trees = trees.size();
  for (size_t i = 0; i < n_trees - 1; i++) {
    for (size_t j = i + 1; j < n_trees; j++) {
      const auto a = trees[i];
      const auto b = trees[j];
      if (rotate(grid, a, b)) {
        res++;
      }
    }
  }

  return res;
}

int main(int argc, char **argv) {
  assert(argc >= 2 && "Give an input file as argument");
  char *filename = argv[1];
  println("Using input file: {}", filename);
  int res = solve(filename);
  println("answer: {}", res);
}