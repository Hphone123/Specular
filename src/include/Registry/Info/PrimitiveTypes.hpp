#pragma once

#include "Registry/Info/Reflection.hpp"
#include "String.hpp"
#include <cstdint>
namespace Specular
{

struct TypeInfo;

enum class PrimitiveTypes : uint8_t
{
  _bool,
  _uint8,
  _uint16,
  _uint32,
  _uint64,
  _int8,
  _int16,
  _int32,
  _int64,
  _string,
};

CppUtil::String to_string(PrimitiveTypes type);

template<typename T>
struct primitive
{
};

template<>
struct primitive<uint8_t>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_uint8;
};

template<>
struct primitive<uint16_t>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_uint16;
};

template<>
struct primitive<uint32_t>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_uint32;
};

template<>
struct primitive<uint64_t>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_uint64;
};

template<>
struct primitive<int8_t>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_int8;
};

template<>
struct primitive<int16_t>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_int16;
};

template<>
struct primitive<int32_t>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_int32;
};

template<>
struct primitive<int64_t>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_int64;
};

template<>
struct primitive<bool>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_bool;
};

template<>
struct primitive<const char *>
{
  static constexpr PrimitiveTypes value = PrimitiveTypes::_string;
};

template<typename T>
static constexpr PrimitiveTypes primitive_v = primitive<T>::value;

struct FixedInfo : Reflection
{
  uint64_t  beforeDec;
  uint64_t  afterDec;
  bool      isSigned;
  TypeInfo& base_t;

  FixedInfo();
  ~FixedInfo();

  CppUtil::String to_string() const override;
};

}
