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
  size_t col_num;
  size_t row_num = 0;
  std::vector<std::vector<size_t>> cols_by_row;
  std::vector<std::vector<size_t>> rows_by_col;

  while (getline(input_file, cmd)) {
    if (cmd.empty())
      break;
    col_num = cmd.size();
    for (size_t c = 0; c < col_num; c++) {
      if (cmd.c_str()[c] == '#') {
        cols_by_row[row_num].push_back(c);
        rows_by_col[c].push_back(row_num);
      }
    }
    row_num++;
  }

  for (size_t row = 0; row < cols_by_row.size(); row++) {
    std::cout << row << std::endl;
    auto cols = cols_by_row[row];
    auto n = cols.size();
    for (size_t i = 0; i < n - 1; i++) {
      auto col_l = cols[i];
      for (size_t k = i + 1; k < n; k++) {
        std::cout << k << std::endl;
        auto col_r = cols[k];
        std::cout << row << ": " << col_l << ", " << col_r;
        assert_msg(col_r > col_l, "wrong coordinate (%lu, %lu)", col_l, col_r);
        auto len = col_r - col_l;
        // for (auto col)
        // std::cout << " len=" << len << ", *row_it=" << *row_it << std::endl;
        // for (; row_it != rows.end(); row_it++) {
        //   if (*row_it - row != len) {
        //     continue;
        //   }
        //   std::cout << "*row_it=" << *row_it << std::endl;
        //   for (auto bcr : cols_by_row[*row_it]) {
        //     if (bcr == col_r) {
        //       std::cout << "(" << row << "," << col_l << ")";
        //       std::cout << "(" << row << "," << col_r << ")";
        //       std::cout << "(" << *row_it << "," << bcr << ")" << std::endl;
        //       res++;
        //     }
        //   }
        // }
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