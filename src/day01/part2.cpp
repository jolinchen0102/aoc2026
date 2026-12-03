#include "logging.h"
#include <algorithm>
#include <atomic>
#include <cassert>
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

int solve(const char *filename) {
  assert(filename != NULL);
  std::ifstream input_file(filename);
  if (!input_file.is_open()) {
    println("Couldn't open input file {}", filename);
  }

  uint64_t res = 1;
  std::unordered_map<uint64_t, uint64_t> idToCount{};
  string cmd;
  while (getline(input_file, cmd)) {
    if (cmd.empty())
      break;
    uint64_t id = std::atoi(cmd.c_str());
    idToCount[id]++;
  }
  std::vector<std::pair<uint64_t, uint64_t>> vec(idToCount.begin(),
                                                 idToCount.end());
  std::ranges::partial_sort(
      vec, vec.begin() + 3, [](const auto &a, const auto &b) {
        return std::tie(a.second, a.first) < std::tie(b.second, b.first);
      });

  for (size_t i = 0; i < 3; i++) {
    res *= vec[i].first;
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