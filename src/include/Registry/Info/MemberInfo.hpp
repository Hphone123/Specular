#pragma once

#include "Registry/Info/EnumInfo.hpp"
#include "Registry/Info/PrimitiveTypes.hpp"
#include "Registry/Info/TypeInfo.hpp"

namespace Specular
{

enum class MemberTypes
{
  PRIMITIVE,
  CLASS,
  ENUM
};

struct MemberInfo
{
  char *      name;
  MemberTypes typeType;
  union MemberTypeInfo
  {
    PrimitiveTypes  primitive;
    TypeInfo        structural;
    EnumInfo        enumerated;

    MemberTypeInfo();
    ~MemberTypeInfo();
  }                 type;

  MemberInfo() {};
  template<typename T>
  MemberInfo(const char * name);
  MemberInfo(const MemberInfo& other);
  MemberInfo& operator=(const MemberInfo& other);
};

inline MemberInfo::MemberTypeInfo::MemberTypeInfo() :
  primitive()
{
};

inline MemberInfo::MemberTypeInfo::~MemberTypeInfo()
{
}

}
