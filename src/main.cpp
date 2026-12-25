#include "inplace_vector.hpp"
#include <cassert>
#include <format>
auto main() -> int {
  auto vec = inplace_vector<int, 24>{};

  for (auto i{0uz}; i < 24; ++i) {
    assert(vec.push_back(static_cast<int>(i)));
  }
}
