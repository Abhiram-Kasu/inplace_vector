#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <initializer_list>
#include <memory>
#include <ranges>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

template <typename T, std::size_t Default_Size> struct inplace_vector {
public:
  using ValueType = T;
  struct OutOfSpaceError {};
  struct InvalidIndexError {};

private:
  std::array<T, Default_Size> m_data{};
  std::size_t m_size{0};

public:
  inplace_vector() {}

  template <std::same_as<T>... Args>
    requires(sizeof...(Args) < Default_Size)
  inplace_vector(Args &&...elements) {
    m_data = {std::forward<Args>(elements)...};
    m_size = sizeof...(Args);
  }

  auto push_back(T &&item) -> std::expected<T *, OutOfSpaceError> {
    if (m_size > Default_Size - 1) {
      return std::unexpected{OutOfSpaceError{}};
    }
    auto &ref = m_data[m_size];
    ref = std::forward<T>(item);
    ++m_size;
    return &ref;
  }

  auto emplace_back(auto &&...args) -> std::expected<T *, OutOfSpaceError>
    requires std::is_constructible_v<T, decltype(args)...>
  {
    if (m_size > Default_Size - 1) {
      return std::unexpected{OutOfSpaceError{}};
    }
    auto &ref = m_data[m_size];
    std::construct_at(&ref, std::forward<decltype(args)...>(args)...);
    ++m_size;
    return &ref;
  }

  auto as_span() { return std::span<T>(m_data.data(), m_size); }

  operator const std::span<T>() const { return as_span(); }
  operator std::span<T>() { return std::span<T>(m_data.data(), m_size); }

  auto operator[](std::size_t index) {
    if (index >= m_size) {
      return std::unexpected{InvalidIndexError{}};
    }

    return m_data[index];
  }

  auto size() -> std::size_t { return m_size; }

  auto upgrade(this inplace_vector<T, Default_Size> &&self) noexcept(
      std::is_nothrow_move_assignable_v<T>) -> std::vector<T> {
    // potentially optimize for if the data is tribially constructible
    return self.as_span() | std::views::as_rvalue |
           std::ranges::to<std::vector>();
  }
  // Iterator stuff
  using iterator = typename std::span<T>::iterator;
  using const_iterator = typename std::span<const T>::iterator;

  iterator begin() noexcept { return as_span().begin(); }
  iterator end() noexcept { return as_span().end(); }

  const_iterator begin() const noexcept { return as_span().begin(); }
  const_iterator end() const noexcept { return as_span().end(); }
  const_iterator cbegin() const noexcept { return begin(); }
  const_iterator cend() const noexcept { return end(); }
};
