#pragma once

#include "macros/Type.hpp"
#include "Registry/Registry.hpp"

namespace Specular
{

template<typename T>
const bool is_reflected()
{
  return Registry::is_reflected<T>();
}
template<typename T>
TypeInfo& reflect()
{
  return Registry::reflect<T>();
}
template<typename T>
const TypeInfo& get()
{
  return Registry::get<T>();
}

namespace Enums
{

template<typename T>
const bool is_reflected()
{
  return Registry::is_reflected_enum<T>();
}
template<typename T>
EnumInfo& reflect()
{
  return Registry::reflect_enum<T>();
}
template<typename T>
const EnumInfo& get()
{
  return Registry::get_enum<T>();
}

};
};
