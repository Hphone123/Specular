#pragma once

#include "Array.hpp"
#include "Fixed.hpp"
#include <cstdint>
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

enum class array_type_e
{
  ARRAY,
  RESIZABLE_ARRAY,
  DYNAMIC_ARRAY
};

template<typename T>
struct array_type
{};

template<typename U>
struct array_type<CppUtil::Array<U>>
{
  static constexpr array_type_e value = array_type_e::ARRAY;
};
template<typename U>
struct array_type<CppUtil::ResizableArray<U>>
{
  static constexpr array_type_e value = array_type_e::RESIZABLE_ARRAY;
};
template<typename U>
struct array_type<CppUtil::DynamicArray<U>>
{
  static constexpr array_type_e value = array_type_e::DYNAMIC_ARRAY;
};

template<typename T>
static constexpr array_type_e array_type_v = array_type<T>::value;

template<typename T>
struct is_fixed
{
  static constexpr bool value = false;
};

template<uint64_t a, uint64_t b, bool s, typename t>
struct is_fixed<CppUtil::Fixed<a, b, s, t>>
{
  static constexpr bool value = true;
};

template<typename T>
static constexpr bool is_fixed_v = is_fixed<T>::value;

template<typename T>
struct fixed_base
{
};

template<uint64_t a, uint64_t b, bool s, typename t>
struct fixed_base<CppUtil::Fixed<a, b, s, t>>
{
  using type = t;
};

template<typename T, typename = std::enable_if<is_fixed_v<T>, T>>
using fixed_base_t = typename fixed_base<T>::type;

template<typename T>
struct fixed_traits
{
  static_assert(is_fixed_v<T>, "Cannot get fixed_traits of non-fixed type T!");
};

template<uint64_t a, uint64_t b, bool s, typename t>
struct fixed_traits<CppUtil::Fixed<a, b, s, t>>
{
  static constexpr uint64_t beforeDec = a;
  static constexpr uint64_t afterDec  = b;
  static constexpr bool     isSigned  = s;
  using                     base_t    = t;  
};