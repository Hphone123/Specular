#pragma once

#include "Registry/Info/EnumInfo.hpp"
#include "Registry/Info/PrimitiveTypes.hpp"
#include "Registry/Info/Reflection.hpp"

namespace Specular
{
  struct TypeInfo;

  enum class MemberTypes
  {
    PRIMITIVE,
    ARRAY,
    FIXED,
    CLASS,
    ENUM
  };

  struct MemberTypeInfo : Reflection
  {
    bool refelect = true;
    MemberTypes type_type;
    union MemberType
    {
      PrimitiveTypes  primitive;
      FixedInfo*      fixed;
      MemberTypeInfo* array;
      TypeInfo*       structural;
      EnumInfo*       enumerated;
    
      MemberType();
      ~MemberType();
    }           type;

    CppUtil::String to_string() const override;
  };
}
