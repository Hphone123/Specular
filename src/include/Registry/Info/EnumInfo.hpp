#pragma once

#include "Map.hpp"
#include "Registry/Info/Reflection.hpp"
#include "String.hpp"

#include <cstdint>

namespace Specular
{

struct EnumInfo : Reflection
{
  char * name;
  CppUtil::Map<const char *, int64_t> members;

  EnumInfo& member(const char * name);
  EnumInfo& member(const char * name, const int64_t value);

  CppUtil::String to_string() const override;
};

const bool operator==(const EnumInfo& a, const EnumInfo& b);
const bool operator!=(const EnumInfo& a, const EnumInfo& b);

}
