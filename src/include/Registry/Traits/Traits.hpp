#pragma once

#include "Array.hpp"
#include <type_traits>

//* This file provides SFINAE structs for Getting

template<typename T>
struct is_array
{
  static constexpr bool value = false;
};

template<typename U>
struct is_array<CppUtil::Array<U>>
{
  static constexpr bool value = true;
};
template<typename U>
struct is_array<CppUtil::ResizableArray<U>>
{
  static constexpr bool value = true;
};
template<typename U>
struct is_array<CppUtil::DynamicArray<U>>
{
  static constexpr bool value = true;
};

template<typename T>
inline constexpr bool is_array_v = is_array<T>::value;

template<typename T>
struct array_base
{
};

template<typename U>
struct array_base<CppUtil::Array<U>>
{
  using type = U;
};
template<typename U>
struct array_base<CppUtil::ResizableArray<U>>
{
  using type = U;
};
template<typename U>
struct array_base<CppUtil::DynamicArray<U>>
{
  using type = U;
};

template<typename T, typename = std::enable_if_t<is_array_v<T>>>
using array_base_t = typename array_base<T>::type;


