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

int solve(const char *filename) {
  assert(filename != NULL);
  std::ifstream input_file(filename);
  if (!input_file.is_open()) {
    println("Couldn't open input file {}", filename);
  }

  uint64_t res = 0;
  string program;
  size_t i = 1;
  size_t p = 0;
  getline(input_file, program);
  // std::cout << program << ", " << program.size() << std::endl;
  auto pchars = program.c_str();
  while (p < program.size()) {
    // std::cout << p << " - " << pchars[p] << " - " << waypoint[i] <<
    // std::endl;
    if (pchars[p] == waypoint[i]) {
      p++;
    }
    i = (i + 1) % len;
    res++;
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