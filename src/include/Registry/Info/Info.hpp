#pragma once

#include "Registry/Core/Registry.hpp"
#include "Registry/Info/MemberInfo.hpp"
#include "Registry/Info/MemberTypeInfo.hpp"
#include "Registry/Info/PrimitiveTypes.hpp"
#include "Registry/Info/TemplateArgInfo.hpp"
#include "Registry/Traits/Traits.hpp"
#include <type_traits>

namespace Specular
{

template<typename T>
MemberTypeInfo& resolve_type()
{
  static MemberTypeInfo res = MemberTypeInfo();
  if constexpr (std::is_void_v<T>)
  {
    return res;
  }
  else if constexpr (is_fixed_v<T>)
  {
    res.type_type = MemberTypes::FIXED;
    if (!Registry::Primitives::Fixed::is_reflected<T>())
    {
      res.type.fixed = Registry::Primitives::Fixed::reflect<T>();
    }
    else
    {
      res.type.fixed = Registry::Primitives::Fixed::get<T>();
    }
    return res;
  }
  else if constexpr(std::is_integral_v<T>) 
  {
    res.type_type      = MemberTypes::PRIMITIVE;
    res.type.primitive = primitive_v<T>;
    return res;
  }
  else if constexpr (is_array_v<T>)
  {
    res.type_type = MemberTypes::ARRAY;
    res.type.array = &resolve_type<array_base_t<T>>();
    return res;
  }
  else
  {
    if (!Registry::Types::is_reflected<T>())
      throw "Cannot use un-reflected type T!";
    res.type_type = MemberTypes::CLASS;
    res.type.structural = const_cast<TypeInfo *>(&Registry::Types::get<T>());
    return res;
  }
};

template<typename T, T value>
inline TypeInfo& TypeInfo::with_template_arg(const char * name)
{
  TemplateArgInfo arg;
  arg.name = name;
  arg.type = template_arg_type_v<T>;

  if constexpr (std::is_same_v<T, bool>)
    arg.value._bool = value;
  else if constexpr (std::is_same_v<T, uint8_t>)
    arg.value._uint8 = value;
  else if constexpr (std::is_same_v<T, uint16_t>)
    arg.value._uint16 = value;
  else if constexpr (std::is_same_v<T, uint32_t>)
    arg.value._uint32 = value;
  else if constexpr (std::is_same_v<T, uint64_t>)
    arg.value._uint64 = value;
  else if constexpr (std::is_same_v<T, int8_t>)
    arg.value._int8 = value;
  else if constexpr (std::is_same_v<T, int16_t>)
    arg.value._int16 = value;
  else if constexpr (std::is_same_v<T, int32_t>)
    arg.value._int32 = value;
  else if constexpr (std::is_same_v<T, int64_t>)
    arg.value._int64 = value;

  this->templateArgs.add(arg);
  return *this;
}

template<typename T, typename type>
inline TypeInfo& TypeInfo::with_template_arg(const char * name)
{
  static_assert(std::is_void_v<T>, "Type template arguments must use void as the marker type.");

  TemplateArgInfo arg;
  arg.name = name;
  arg.type = TemplateArgTypes::_type;
  arg.value._type = &resolve_type<type>();
  this->templateArgs.add(arg);
  return *this;
}

template<typename T>
inline TypeInfo& TypeInfo::with_member(const char * name)
{
  MemberInfo member(name, resolve_type<T>());
  this->members.add(member);
  return *this;
}

template<typename T>
inline MemberInfo::MemberInfo(const char * name) :
  name(name),
  type(resolve_type<T>())
{};
};
