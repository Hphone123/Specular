#pragma once

#include "Registry/Info/MemberTypeInfo.hpp"
#include "Registry/Info/Reflection.hpp"
#include "String.hpp"
#include <cstdint>
#include <type_traits>

namespace Specular
{

enum class TemplateArgTypes : uint8_t
{
  _type,
  _bool,
  _uint8,
  _uint16,
  _uint32,
  _uint64,
  _int8,
  _int16,
  _int32,
  _int64
};

template<typename T>
struct template_arg_type
{};

template<>
struct template_arg_type<bool>
{
  static constexpr TemplateArgTypes value = TemplateArgTypes::_bool;
};

template<>
struct template_arg_type<uint8_t>
{
  static constexpr TemplateArgTypes value = TemplateArgTypes::_uint8;
};

template<>
struct template_arg_type<uint16_t>
{
  static constexpr TemplateArgTypes value = TemplateArgTypes::_uint16;
};

template<>
struct template_arg_type<uint32_t>
{
  static constexpr TemplateArgTypes value = TemplateArgTypes::_uint32;
};

template<>
struct template_arg_type<uint64_t>
{
  static constexpr TemplateArgTypes value = TemplateArgTypes::_uint64;
};

template<>
struct template_arg_type<int8_t>
{
  static constexpr TemplateArgTypes value = TemplateArgTypes::_int8;
};

template<>
struct template_arg_type<int16_t>
{
  static constexpr TemplateArgTypes value = TemplateArgTypes::_int16;
};

template<>
struct template_arg_type<int32_t>
{
  static constexpr TemplateArgTypes value = TemplateArgTypes::_int32;
};

template<>
struct template_arg_type<int64_t>
{
  static constexpr TemplateArgTypes value = TemplateArgTypes::_int64;
};

template<typename T, typename = std::enable_if<std::is_integral_v<T>, T>>
static constexpr TemplateArgTypes template_arg_type_v = template_arg_type<T>::value;

CppUtil::String to_string(TemplateArgTypes type);

struct TemplateArgInfo : Reflection
{
  const char *      name;
  TemplateArgTypes  type;
  union TemplateArgType
  {
    MemberTypeInfo* _type;
    bool            _bool;
    uint8_t         _uint8;
    uint16_t        _uint16;
    uint32_t        _uint32;
    uint64_t        _uint64;
    int8_t          _int8;
    int16_t         _int16;
    int32_t         _int32;
    int64_t         _int64;
    const char *    _string;

    TemplateArgType();
    ~TemplateArgType();
  }                 value;

  TemplateArgInfo();

  TemplateArgInfo(const TemplateArgInfo& other);

  ~TemplateArgInfo();

  CppUtil::String to_string() const override;
};

const bool operator==(const TemplateArgInfo& a, const TemplateArgInfo& b);
const bool operator!=(const TemplateArgInfo& a, const TemplateArgInfo& b);

}
