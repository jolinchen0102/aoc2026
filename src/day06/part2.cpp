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
#include <fstream>
#include <iostream>
#include <optional>
#include <ostream>
#include <sstream>
#include <stdio.h>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using std::getline;
using std::ifstream;
using std::string;
using iss = std::istringstream;
using std::println;

using Id = std::uint32_t;
using UniqueIds = std::unordered_set<Id>;
static UniqueIds unique_ids;
using Grid = std::unordered_map<Id, UniqueIds>;
static Grid grid;

struct Coord {
  int x;
  int y;
  bool operator==(const Coord &) const = default;
};

template <> struct std::hash<Coord> {
  std::size_t operator()(const Coord &c) const noexcept {
    // Pack both ints into one 64-bit value — lossless, so no collisions.
    return std::hash<std::uint64_t>{}(
        (static_cast<std::uint64_t>(static_cast<std::uint32_t>(c.x)) << 32) |
        static_cast<std::uint32_t>(c.y));
  }
};
using UniqueCoords = std::unordered_set<Coord>;

// walk (dx, 0), (0, dy)
struct Dir {
  int dx;
  int dy;
  constexpr std::array<Dir, 2> steps() const {
    return {Dir{dx, 0}, Dir{0, dy}};
  }

  constexpr std::array<Coord, 2> neighbors(Coord src) const {
    auto ds = steps();
    std::array<Coord, 2> res;
    res[0] = Coord{.x = src.x + ds[0].dx, .y = src.y + ds[0].dy};
    res[1] = Coord{.x = src.x + ds[1].dx, .y = src.y + ds[1].dy};
    return res;
  }

  constexpr Dir operator-() const { return {-dx, -dy}; }
};

constexpr std::array<Dir, 4> kdirs = {Dir(1, 1), Dir(1, -1), Dir(-1, 1),
                                      Dir(-1, -1)};

struct LocationInfo {
  Id id;
  size_t dist_to_corner;
  Coord coord;
};

struct Line {
  double k{}; // slope
  double c{}; // intercept
  Line() = default;
  Line(Coord a, Coord b) { SetLine(a, b); }
  void SetLine(Coord a, Coord b) {
    k = static_cast<double>(a.y - b.y) / (a.x - b.x);
    c = a.y - k * a.x;
  }
  bool operator==(const Line &other) { return k == other.k && c == other.c; }
  bool operator!=(const Line &other) { return k != other.k || c != other.c; }
};

using DistsToAll = std::array<LocationInfo, 3>;
void print_grid() {
  std::cout << "------------------" << std::endl;
  for (const auto &[key, neighbors] : grid) {
    std::cout << key << ": ";
    for (auto nei : neighbors) {
      std::cout << nei << ", ";
    }
    std::cout << std::endl;
  }
  std::cout << "++++++++++++++++++" << std::endl;
}

struct Edge {
  Id Src{};
  std::vector<Id> Dests;

  void AddToUniqueIds() {
    unique_ids.insert(Src);
    for (auto id : Dests) {
      unique_ids.insert(id);
    }
  }

  void AddToGrid() {
    for (auto neighbour : Dests) {
      grid[Src].insert(neighbour);
      grid[neighbour].insert(Src);
    }
    // print_grid();
  }
};

Id to_id(std::string_view s) {
  Id v{};
  std::from_chars(s.data(), s.data() + s.size(), v);
  return v;
}

Edge parse_line(std::string_view cmd) {
  Edge e;
  size_t start = 0;
  size_t end = cmd.find('-');
  e.Src = to_id(cmd.substr(start, end - start));
  start = end + 1;
  end = cmd.find(',');
  while (end != std::string::npos) {
    e.Dests.push_back(to_id(cmd.substr(start, end - start)));
    start = end + 1;
    end = cmd.find(',', start);
  }
  end = cmd.size();
  e.Dests.push_back(to_id(cmd.substr(start, end - start)));
  return e;
}

// node must be a corner
UniqueCoords find_nodes_in_dist(Coord node, size_t k, const Dir &dir) {
  UniqueCoords levels;
  levels.insert(node);
  UniqueCoords visited;
  for (size_t i = 0; i < k; i++) {
    UniqueCoords neighbors;
    for (auto s : levels) {
      visited.insert(s);
      for (auto neighbor : dir.neighbors(s)) {
        if (!visited.contains(neighbor)) {
          neighbors.insert(neighbor);
        }
      }
    }
    levels = std::move(neighbors);
  }
  return levels;
}

int get_dist(Id src, Id dst) {
  int dist = 0;
  if (src == dst)
    return dist;
  UniqueIds levels;
  levels.insert(src);
  UniqueIds visited;
  while (true) {
    dist++;
    UniqueIds neighbors;
    for (auto s : levels) {
      visited.insert(s);
      for (auto node : grid[s]) {
        if (node == dst) {
          return dist;
        }
        if (!visited.contains(node)) {
          neighbors.insert(node);
        }
      }
    }
    levels = std::move(neighbors);
  }
  return -1;
}

using CoordDepth = std::pair<Coord, size_t>;

Line get_line(LocationInfo const &loc, Dir const &dir) {
  assert(loc.dist_to_corner > 0);
  std::vector<Coord> points;
  points.reserve(2);
  std::vector<CoordDepth> stk;
  stk.push_back({loc.coord, 0});
  UniqueCoords visited;
  while (true) {
    auto [cur, depth] = stk.back();
    stk.pop_back();
    visited.insert(cur);
    if (depth == loc.dist_to_corner - 1) {
      for (auto const &neighbor : dir.neighbors(cur)) {
        points.push_back(neighbor);
      }
      break;
    }
    for (auto const &neighbor : dir.neighbors(cur)) {
      if (!visited.contains(neighbor)) {
        stk.push_back({neighbor, depth + 1});
      }
    }
  }
  assert(points.size() == 2);
  return Line(points[0], points[1]);
}

// all point
bool all_points_reach_same_line(DistsToAll const &allPoints, Dir const &dir,
                                Line &out) {
  Line baseline{};
  bool set = false;
  for (const auto &loc : allPoints) {
    if (loc.dist_to_corner == 0) {
      continue;
    }
    auto line = get_line(loc, dir);
    if (!set) {
      baseline = line;
      set = true;
    } else {
      if (baseline != line) {
        return false;
      }
    }
  }
  out = baseline;
  return true;
}

std::optional<std::pair<Line, Dir>> corner_walk(DistsToAll const &allPoints) {
  Line line;
  for (size_t i = 0; i < 4; i++) {
    auto const &dir = kdirs[i];
    if (all_points_reach_same_line(allPoints, dir, line)) {
      return std::make_pair(line, -dir);
    }
  }
  return std::nullopt;
}

const DistsToAll create_DistsToAll_from(Id corner) {
  auto distA1 = get_dist(corner, 1);
  auto distA2 = get_dist(corner, 2);
  auto distA3 = get_dist(corner, 3);
  assert(distA1 != -1 && distA2 != -1 && distA3 != -1);
  std::cout << "corner=" << corner << std::endl;
  std::cout << "corner-1=" << distA1 << ", corner-2=" << distA2
            << ", corner-3=" << distA3 << std::endl;
  return {
      LocationInfo(1, static_cast<size_t>(distA1), Coord(47, 30)),
      LocationInfo(2, static_cast<size_t>(distA2), Coord(29, 59)),
      LocationInfo(3, static_cast<size_t>(distA3), Coord(56, 35)),
  };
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
    Edge e = parse_line(cmd);
    e.AddToUniqueIds();
    e.AddToGrid();
  }

  auto num_ids = unique_ids.size();
  auto num_edge_nodes = std::sqrt(num_ids);
  auto dist_to_center = num_edge_nodes - 1;
  std::cout << "num_ids=" << num_ids << ", num_edge_nodes=" << num_edge_nodes
            << ", dist_to_center=" << dist_to_center << std::endl;

  std::vector<Id> corners;
  corners.reserve(4);
  for (const auto &[key, neighbors] : grid) {
    if (neighbors.size() == 2) {
      corners.push_back(key);
    }
  }
  assert_msg(corners.size() == 4, "found %lu corners", corners.size());
  auto A = corners[0];
  auto B = corners[2];
  auto aToAll = create_DistsToAll_from(A);
  auto aWalk = corner_walk(aToAll);
  assert(aWalk.has_value());
  auto bToAll = create_DistsToAll_from(B);
  auto bWalk = corner_walk(bToAll);
  assert(bWalk.has_value());
  assert_msg(aWalk->first.k == -bWalk->first.k,
             "parallel line %f == %f, change a corner", aWalk->first.k,
             bWalk->first.k);

  // manual calculation here
  const Coord a{20, 26};
  const auto adir = aWalk->second;
  auto a2026 = get_dist(A, 2026);
  const Coord b{60, 26};
  const auto bdir = bWalk->second;
  auto b2026 = get_dist(B, 2026);

  auto set_a = find_nodes_in_dist(a, a2026, adir);
  auto set_b = find_nodes_in_dist(b, b2026, bdir);
  for (auto const &coord : set_a) {
    if (set_b.contains(coord)) {
      std::cout << "res=(" << coord.x << "," << coord.y << ")" << std::endl;
      return 0;
    }
  }

  return -1;
}

int main(int argc, char **argv) {
  assert(argc >= 2 && "Give an input file as argument");
  char *filename = argv[1];
  println("Using input file: {}", filename);
  int res = solve(filename);
  println("answer: {}", res);
}