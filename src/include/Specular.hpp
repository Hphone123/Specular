#pragma once

#include "Specular/Macros/ReflectedClass.hpp"
#include "Registry/Registry.hpp"
#include "Registry/Info/Info.hpp"

namespace Specular
{

template<typename T>
const bool is_reflected()
{
  return Registry::Types::is_reflected<T>();
}
template<typename T>
TypeInfo& reflect(const char * name = "")
{
  return Registry::Types::reflect<T>(name);
}
template<typename T>
const TypeInfo& get()
{
  return Registry::Types::get<T>();
}

namespace Enums
{

template<typename T>
const bool is_reflected()
{
  return Registry::Enums::is_reflected<T>();
}
template<typename T>
EnumInfo& reflect()
{
  return Registry::Enums::reflect<T>();
}
template<typename T>
const EnumInfo& get()
{
  return Registry::Enums::get<T>();
}

};
};
