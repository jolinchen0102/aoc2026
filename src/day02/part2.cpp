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

constexpr auto waypoint = "roygbv";
constexpr size_t len = 6;

size_t getIndex(char c) {
  switch (c) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  default: {
    std::cerr << "invalid char: " << c << std::endl;
  }
  }
  return 0;
}

struct CharCounter {
  char c;
  size_t count;
};

int solve(const char *filename) {
  assert(filename != NULL);
  std::ifstream input_file(filename);
  if (!input_file.is_open()) {
    println("Couldn't open input file {}", filename);
  }

  uint64_t res = 0;
  string program;
  size_t i = 1;

  getline(input_file, program);
  // std::cout << program << ", " << program.size() << std::endl;
  auto pchars = program.c_str();
  // charCount = {{'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0}};
  std::array<CharCounter, len> charCount;
  for (size_t i = 0; i < len; i++) {
    charCount[i].c = waypoint[i];
    charCount[i].count = 0;
  }

  for (const auto c : program) {
    charCount[getIndex(c)].count++;
  }

  int prev = 0;
  size_t p = program.size();
  std::cout << p << std::endl;
  while (p > 0) {
    // check for each waypoint
    size_t k = 0;
    // std::cout << "prev=" << prev << std::endl;
    while (k < len) {
      int r = (prev - k + len) % len;
      // std::cout << "r=" << r << ", k=" << k << std::endl;
      char w = waypoint[r];
      if (charCount[r].count > 0) {
        charCount[r].count--;
        p--;
        auto dist = (r == prev) ? len : (r - prev + len) % len;
        res += dist;
        // std::cout << "+" << dist << std::endl;
        prev = r;
        break;
      }
      k++;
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