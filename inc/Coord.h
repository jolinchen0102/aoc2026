#pragma once

#include <cassert>
#include <functional>
#include <ostream>

struct Coord {
  int x;
  int y;
  bool operator==(const Coord &) const = default;
  Coord operator-(const Coord &other) const {
    return {x - other.x, y - other.y};
  }

  Coord operator+(const Coord &other) const {
    return {x + other.x, y + other.y};
  }

  Coord operator/(int k) const {
    assert(k != 0);
    return {x / k, y / k};
  }
};

inline std::ostream &operator<<(std::ostream &os, const Coord &c) {
  os << "(" << c.x << "," << c.y << ")";
  return os;
}

template <> struct std::hash<Coord> {
  std::size_t operator()(const Coord &c) const noexcept {
    // Pack both ints into one 64-bit value — lossless, so no collisions.
    return std::hash<std::uint64_t>{}(
        (static_cast<std::uint64_t>(static_cast<std::uint32_t>(c.x)) << 32) |
        static_cast<std::uint32_t>(c.y));
  }
};