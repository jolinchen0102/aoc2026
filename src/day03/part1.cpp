#include "logging.h"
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

struct Coordinate {
  size_t row;
  size_t col;
};

int solve(const char *filename) {
  assert(filename != NULL);
  std::ifstream input_file(filename);
  if (!input_file.is_open()) {
    println("Couldn't open input file {}", filename);
  }

  uint64_t res = 0;
  string cmd;
  std::vector<std::string> grid;
  size_t row_num = 0;
  while (getline(input_file, cmd)) {
    if (cmd.empty())
      break;
    row_num++;
    grid.push_back(cmd);
  }
  size_t col_num = grid[0].size();
  for (size_t trl = 0; trl < row_num - 1; trl++) {
    for (size_t tcl = 0; tcl < col_num - 1; tcl++) {
      if (grid[trl][tcl] == '.') {
        continue;
      }
      // top left to right
      for (size_t tcr = tcl + 1; tcr < row_num; tcr++) {
        if (grid[trl][tcr] == '.') {
          continue;
        }
        auto len = tcr - tcl;
        if (trl + len >= col_num || grid[trl + len][tcl] == '.' ||
            grid[trl + len][tcr] == '.') {
          continue;
        }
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