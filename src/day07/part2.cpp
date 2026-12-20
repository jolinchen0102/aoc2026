#include "Coord.h"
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

constexpr auto kSHOVEL = "SHOVEL";
constexpr auto kX = "X";
constexpr auto kAT = "at";
constexpr auto kBETWEEN = "between";

using Id = std::string;
using LocationMap = std::unordered_map<Id, Coord>;
static LocationMap KnownLocations;

enum REL { AT, OFFSET, BETWEEN };

struct At {
  Coord pos;
};
struct Offset {
  Coord delta;
  Id from;
};

struct Between {
  Id a, b;
};
using Instruction = std::variant<At, Offset, Between>;

struct Statement {
  REL rule;
  Id src;
  Instruction instruction;
};
using InstructionQueue = std::deque<Statement>;
static InstructionQueue unknown{};

int to_int(std::string_view str) {
  size_t n = str.size();
  auto sign = str.substr(0, 1);
  auto num = str.substr(1, n);
  if (sign != "-" && sign != "+") {
    num = str;
  }
  int v{};
  std::from_chars(num.data(), num.data() + num.size(), v);
  if (sign == "-") {
    v = -v;
  }
  return v;
}

Coord to_coord(std::string_view str) {
  size_t comma = str.find(',');
  size_t n = str.size();
  assert(comma != std::string::npos);
  return Coord{.x = to_int(str.substr(0, comma)),
               .y = to_int(str.substr(comma + 1, n))};
}

void parse_rule(Statement &stm, REL rule, iss &iss) {
  switch (rule) {
  case AT: {
    stm.rule = AT;
    std::string coord;
    iss >> coord;
    stm.instruction = At{.pos = to_coord(coord)};
    break;
  };
  case OFFSET: {
    stm.rule = OFFSET;
    std::string tmp;
    iss >> tmp;
    assert(tmp == "from");
    Id from;
    iss >> from;
    stm.instruction = Offset{.from = from};
    break;
  };
  case BETWEEN: {
    stm.rule = BETWEEN;
    std::string tmp;
    Between btwn;
    iss >> btwn.a; // a
    iss >> tmp;    // and
    assert(tmp == "and");
    iss >> btwn.b;
    stm.instruction = std::move(btwn);
    break;
  }
  }
}

Statement parse_line(std::string_view cmd) {
  iss iss(cmd.data());
  Id src{};
  iss >> src; // A
  string tmp;
  iss >> tmp; // is
  iss >> tmp;
  Statement stm{.src = src};
  if (tmp == kAT) {
    parse_rule(stm, AT, iss);
  } else if (tmp == kBETWEEN) {
    parse_rule(stm, BETWEEN, iss);
  } else {
    // from
    parse_rule(stm, OFFSET, iss);
    std::get<Offset>(stm.instruction).delta = to_coord(tmp);
  }
  return stm;
}

bool resolve_loc(const Statement &stm) {
  switch (stm.rule) {
  case AT: {
    KnownLocations[stm.src] = std::get<At>(stm.instruction).pos;
    return true;
  }
  case OFFSET: {
    auto &offset = std::get<OFFSET>(stm.instruction);
    if (KnownLocations.contains(offset.from)) {
      KnownLocations[stm.src] = KnownLocations[offset.from] + offset.delta;
      return true;
    }
    break;
  }
  case BETWEEN: {
    auto &btn = std::get<BETWEEN>(stm.instruction);
    if (KnownLocations.contains(btn.a) && KnownLocations.contains(btn.b)) {
      KnownLocations[stm.src] =
          (KnownLocations[btn.a] + KnownLocations[btn.b]) / 2;
      return true;
    }
    break;
  }
  }
  unknown.push_back(stm);
  return false;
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
    Statement stm = parse_line(cmd);
    resolve_loc(stm);
  }
  KnownLocations[kSHOVEL] = Coord{14998, 12951};
  while (!KnownLocations.contains(kX)) {
    size_t n = unknown.size();
    size_t i = 0;
    while (i++ < n) {
      auto cur = unknown.front();
      unknown.pop_front();
      resolve_loc(cur);
    }
  }
  auto const &res = KnownLocations[kX];
  std::cout << res << std::endl;
  return -1;
}

int main(int argc, char **argv) {
  assert(argc >= 2 && "Give an input file as argument");
  char *filename = argv[1];
  println("Using input file: {}", filename);
  int res = solve(filename);
  println("answer: {}", res);
}