#pragma once

#include "Map.hpp"

#include <cstdint>

namespace Specular
{

struct EnumInfo
{
  char * name;
  bool reflected;
  CppUtil::Map<const char *, int64_t> members;

  EnumInfo& member(const char * name);
  EnumInfo& member(const char * name, const int64_t value);
};

inline const bool operator==(const EnumInfo& a, const EnumInfo& b)
{
  return ((a.name == b.name) && (a.reflected == b.reflected) && (a.members == b.members));
}

inline const bool operator!=(const EnumInfo& a, const EnumInfo& b)
{
  return !(a == b);
}

inline EnumInfo& EnumInfo::member(const char * name)
{
  if (this->members.has(name))
    throw "Redefinition of enum member!";
  this->members[name] = (this->members.idx(this->members.size() - 1).u) + 1;
  return *this;
}

inline EnumInfo& EnumInfo::member(const char * name, const int64_t value)
{
  if (this->members.has(name))
    throw "Redefinition of enum member!";
  this->members[name] = value;
  return *this;
}

}
