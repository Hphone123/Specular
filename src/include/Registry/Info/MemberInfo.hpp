#pragma once

#include "Registry/Info/MemberTypeInfo.hpp"
#include "Registry/Info/Reflection.hpp"
#include "String.hpp"
#include <new>

namespace Specular
{
struct MemberInfo : Reflection
{
  const char *    name;
  bool            refelect = true;
  MemberTypeInfo& type;

  MemberInfo();
  MemberInfo(const char * name, MemberTypeInfo& type);
  template<typename T>
  MemberInfo(const char * name);
  MemberInfo(const MemberInfo& other);
  MemberInfo& operator=(const MemberInfo& other);

  CppUtil::String to_string() const override;
};

bool operator!=(const MemberInfo& a, const MemberInfo& b);

}

#include "Registry/Info/TypeInfo.hpp"
