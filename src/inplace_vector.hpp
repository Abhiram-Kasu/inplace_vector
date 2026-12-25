#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <initializer_list>
#include <memory>
#include <span>
#include <type_traits>
#include <utility>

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

  operator const std::span<T>() const {
    return std::span<T>(m_data.data(), m_size);
  }
  operator std::span<T>() { return std::span<T>(m_data.data(), m_size); }

  auto operator[](std::size_t index) {
    if (index >= m_size) {
      return std::unexpected{InvalidIndexError{}};
    }

    return m_data[index];
  }
};
