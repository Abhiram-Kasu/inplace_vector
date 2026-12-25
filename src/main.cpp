#include "inplace_vector.hpp"
#include <cassert>
#include <format>
auto main() -> int {
  auto vec = inplace_vector<int, 24>{};

  for (auto i{0uz}; i < 24; ++i) {
    assert(vec.push_back(1));
  }
  for (auto item : vec) {
    assert(item == 1);
  }

  // Upgrade test
  const auto heap_vec = std::move(vec).upgrade();
  assert(heap_vec.size() == 24);
  for (auto item : heap_vec) {
    assert(item == 1);
  }
}
