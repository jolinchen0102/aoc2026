#include "logging.h"
#include "utils.h"
#include <__config>
#include <algorithm>
#include <array>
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
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

using std::getline;
using std::ifstream;
using std::string;
using iss = std::istringstream;
using std::println;

size_t operate(std::string_view cmd, size_t num) {
  auto c_len = cmd.size();
  assert(c_len);
  switch (cmd[0]) {
  case '*': {
    auto val = std::atoi(cmd.substr(1, c_len - 1).data());
    return num * val > 9999 ? num : num * val;
  }
  case '/': {
    auto val = std::atoi(cmd.substr(1, c_len - 1).data());
    return num / val;
  }
  case 'o': {
    // oct
    size_t res{};
    size_t i = 1;
    while (num) {
      res += (num % 8) * i;
      i *= 10;
      num /= 8;
    }
    return res > 9999 ? num : res;
  }
  case 'b': {
    // bksp
    return num / 10;
  }
  default: {
    // num
    if (c_len == 1) {
      auto val = std::atoi(cmd.data());
      auto res = num * 10 + val;
      return res > 9999 ? num : res;
    }
    // ->
    size_t from = cmd[0] - '0';
    size_t to = cmd[3] - '0';
    size_t res{};
    size_t i = 1;
    while ((i == 1) || num) {
      if (num % 10 == from) {
        res += i * to;
      } else {
        res += i * (num % 10);
      }
      i *= 10;
      num /= 10;
    }
    return res;
  }
  }
}

int solve(const char *filename) {
  assert(filename != NULL);
  uint64_t res = 0;
  std::ifstream file{filename};
  if (!file.is_open()) {
    println("Couldn't open input file {}", filename);
  }
  std::string line;
  getline(file, line);
  std::istringstream iss{line};
  std::vector<std::string> cmds;
  std::vector<size_t> nums;
  std::string word;
  while (iss >> word) {
    if (word.size() == 3) {
      nums.push_back(word[1] - '0');
    }
    auto len = word.size();
    cmds.push_back(word.substr(1, len - 2));
  }

  std::cout << nums.size();
  std::unordered_set<int> unique;
  std::unordered_set<int> prev = {0};
  auto prev_all_size = unique.size();
  while (true) {
    // std::cout << "round " << i << std::endl;
    std::unordered_set<int> level;
    for (const auto num : prev) {
      for (const auto &cmd : cmds) {
        auto new_num = operate(cmd, num);
        unique.emplace(new_num);
        level.emplace(new_num);
        // std::cout << "num=" << num << ", cmd=" << cmd << ", num_num=" <<
        // new_num
        //           << std::endl;
      }
    }
    if (prev_all_size == unique.size()) {
      break;
    }
    prev_all_size = unique.size();
    prev = level;
  }
  for (const auto &u : unique) {
    res += u;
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