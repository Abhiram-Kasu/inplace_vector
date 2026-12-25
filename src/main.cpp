#include "inplace_vector.hpp"
#include <cassert>
#include <format>
#include <type_traits>
auto main() -> int {
  auto vec = inplace_vector<int, 24>{};

  for (auto i{0uz}; i < 24; ++i) {
    assert(vec.push_back(1));
  }
  for (auto item : vec) {
    assert(item == 1);
  }

  // test indexers
  auto &item = vec[0];
  auto span = vec[0, 2].value();
  const auto copy = vec;
  auto const_span = copy[0, 2].value();

  static_assert(std::is_same_v<decltype(const_span), std::span<const int>>);
  static_assert(std::is_same_v<decltype(copy[0]), const int &>);

  static_assert(std::is_same_v<decltype(span), std::span<int>>);
  static_assert(std::is_same_v<decltype(vec[0]), int &>);

  // Upgrade test
  const auto heap_vec = std::move(vec).upgrade();
  assert(heap_vec.size() == 24);
  for (auto item : heap_vec) {
    assert(item == 1);
  }
}
