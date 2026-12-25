#include "Coord.h"
#include "logging.h"
#include "utils.h"
#include <__config>
#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <stdio.h>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

using std::getline;
using std::ifstream;
using std::string;
using iss = std::istringstream;
using std::println;

struct Input {
  std::string seed{};
  size_t start{};
  size_t len{};
  size_t getMinLen() { return start + len; }
};

std::string_view parse_line(std::string_view strv) {
  auto start = strv.find(": ") + 2;
  return strv.substr(start, strv.size() - start);
}

size_t parse_num(std::string_view strv) {
  auto str = parse_line(strv);
  size_t res{};
  std::from_chars(str.data(), str.data() + str.size(), res);
  return res;
}

Input parse_input(ifstream &input_file) {
  Input input;
  std::string cmd;
  getline(input_file, cmd);
  input.seed = parse_line(cmd);
  getline(input_file, cmd);
  input.start = parse_num(cmd);
  getline(input_file, cmd);
  input.len = parse_num(cmd);
  return input;
}

int solve(const char *filename) {
  assert(filename != NULL);
  std::ifstream input_file{filename};
  if (!input_file.is_open()) {
    println("Couldn't open input file {}", filename);
  }
  auto input = parse_input(input_file);
  auto minLen = input.getMinLen();
  std::string str = input.seed;
  for (size_t i = 0; i < minLen; i++) {
    auto len = i + 1;
    auto from = str.substr(i, len);
    std::reverse(from.begin(), from.end());
    str += from;
  }
  auto pw = str.substr(input.start - 1, input.len);
  std::cout << pw << std::endl;
  return -1;
}

int main(int argc, char **argv) {
  assert(argc >= 2 && "Give an input file as argument");
  char *filename = argv[1];
  println("Using input file: {}", filename);
  int res = solve(filename);
  println("answer: {}", res);
}