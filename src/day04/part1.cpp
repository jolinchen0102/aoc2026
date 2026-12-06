#include "logging.h"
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
#include <unordered_map>
#include <vector>

using std::getline;
using std::ifstream;
using std::string;
using iss = std::istringstream;
using std::println;

constexpr char SPECIAL = '?';
constexpr string BARCODE = "roygbv";
constexpr auto LEN = BARCODE.size();

struct Perm {
  std::vector<std::string> _perms;

  void append(char c) {
    if (_perms.size() == 0) {
      _perms.push_back(std::string(1, c));
      return;
    }
    for (auto &s : _perms) {
      s += c;
    }
  }

  void append_all() {
    if (_perms.size() == 0) {
      for (char c : BARCODE) {
        _perms.push_back(std::string(1, c));
      }
      return;
    }
    std::vector<std::string> tmp;
    tmp.reserve(_perms.size() * LEN);
    for (auto s : _perms) {
      for (const auto code : BARCODE) {
        tmp.push_back(s + std::string(1, code));
      }
    }
    _perms = std::move(tmp);
  }

  size_t size() const { return _perms.size(); }
  std::string_view at(size_t i) const { return _perms[i]; }
  auto begin() const { return _perms.begin(); }
  auto end() const { return _perms.end(); }
};

std::ostream &operator<<(std::ostream &os, const Perm &p) {
  for (const auto &perm : p) {
    os << perm << ",";
  }
  return os;
}

Perm get_perm(std::string_view str) {
  size_t len = str.size();
  Perm p;
  for (size_t i = 0; i < len; i++) {
    char c = str[i];
    if (c == SPECIAL) {
      p.append_all();
    } else {
      p.append(c);
    }
    // std::cout << i << " - " << p << std::endl;
  }
  return p;
}

bool match_same_len(std::string_view perm, const std::string_view &str) {
  assert_msg(perm.size() == str.size(), "length not equal %lu != %lu",
             perm.size(), str.size());
  size_t n = perm.size();
  bool match{1};
  for (size_t i = 0; i < n; i++) {
    if (str[i] == SPECIAL) {
      continue;
    }
    match &= str[i] == perm[i];
    if (!match)
      return false;
  }
  return true;
}

bool match(std::string_view perm, std::string_view str) {
  size_t ns = str.size();
  size_t np = perm.size();
  if (ns < np) {
    return match_same_len(perm.substr(0, ns), str);
  }
  return match_same_len(perm, str);
}

bool try_match(size_t len, const std::string_view str) {
  auto head = str.substr(0, len);
  const auto perm = get_perm(head);
  size_t n = perm.size();
  // std::cout << "head=" << head << " -- all perms: " << perm << std::endl;
  size_t str_len = str.size();
  for (size_t i = 0; i < n; i++) {
    auto cur_perm = perm.at(i);
    // std::cout << "cur_perm=" << cur_perm << std::endl;
    bool can_match{1};
    for (size_t s = len; s < str_len; s += len) {
      auto substr = str.substr(s, len);
      can_match &= match(cur_perm, substr);
      // std::cout << "try-matching " << substr << " == " << cur_perm << " -- "
      //           << can_match << std::endl;
      if (!can_match) {
        break;
      }
    }
    if (can_match) {
      // std::cout << "found match: " << cur_perm << std::endl;
      return true;
    }
  }
  return false;
}

int solve(const char *filename) {
  assert(filename != NULL);
  std::ifstream input_file(filename);
  if (!input_file.is_open()) {
    println("Couldn't open input file {}", filename);
  }

  uint64_t res = 0;
  string cmd;
  while (getline(input_file, cmd)) {
    if (cmd.empty())
      break;
    auto len = cmd.size();
    if (len == 1) {
      res++;
      continue;
    }
    std::cout << "matching: " << cmd << std::endl;
    size_t min_len = 1;
    while (!try_match(min_len, cmd)) {
      min_len++;
    }
    std::cout << "min_len=" << min_len << "\n" << std::endl;
    res += min_len;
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