#pragma once

#include "Registry/Info/MemberInfo.hpp"

namespace Specular
{

inline TypeInfo::TypeInfo() :
  name(""),
  reflected(false),
  templateArgs(0),
  members(2)
{
};

inline TypeInfo::TypeInfo(const char * name) :
  name(name),
  reflected(true),
  templateArgs(0),
  members(2)
{
};

inline TypeInfo::~TypeInfo()
{
}

inline const bool operator==(const TypeInfo& a, const TypeInfo& b)
{
  return ((a.name == b.name) && (a.reflected == b.reflected) && (a.templateArgs == b.templateArgs) && (a.members == b.members));
}

inline const bool operator!=(const TypeInfo& a, const TypeInfo& b)
{
  return !(a == b);
}

inline MemberInfo::MemberInfo(const MemberInfo& other) :
  name(other.name),
  typeType(other.typeType)
{
  switch (typeType)
  {
    case MemberTypes::PRIMITIVE:
      this->type.primitive = other.type.primitive;
      break;
    case MemberTypes::CLASS:
      this->type.structural = other.type.structural;
      break;
    case MemberTypes::ENUM:
      this->type.enumerated = other.type.enumerated;
  }
};

inline MemberInfo& MemberInfo::operator=(const MemberInfo& other)
{
  this->name = other.name;
  this->typeType = other.typeType;

  switch (typeType)
  {
    case MemberTypes::PRIMITIVE:
      this->type.primitive = other.type.primitive;
      break;
    case MemberTypes::CLASS:
      this->type.structural = other.type.structural;
      break;
    case MemberTypes::ENUM:
      this->type.enumerated = other.type.enumerated;
  }

  return *this;
}

inline bool operator!=(const MemberInfo& a, const MemberInfo& b)
{
  if ((a.name != b.name) || (a.typeType != b.typeType))
    return false;

  switch (a.typeType)
  {
    case MemberTypes::PRIMITIVE:
      return a.type.primitive == b.type.primitive;
    case MemberTypes::CLASS:
      return a.type.structural == b.type.structural;
    case MemberTypes::ENUM:
      return a.type.enumerated == b.type.enumerated;
  }

  return false;
}

template<typename ...Args, typename>
inline TypeInfo& TypeInfo::with_template_arg(Args&& ...args)
{
  this->templateArgs.add(TemplateArgInfo(std::forward<Args>(args)...));
  return *this;
};

template<typename... Args, typename>
inline TypeInfo& TypeInfo::with_member(Args&& ...args)
{
  const auto member = MemberInfo(std::forward<Args>(args)...);
  switch (member.typeType)
  {
    default:
      break;
    case MemberTypes::CLASS:
      if (!member.type.structural.reflected)
        throw "Cannot use un-reflected types in reflected types!";
      break;
    case MemberTypes::ENUM:
      if (!member.type.enumerated.reflected)
        throw "Cannot use un-reflected enums in reflected types!";
      break;
  }
  this->members.add(member);
  return *this;
}

template<typename T>
inline MemberInfo::MemberInfo(const char * name) :
  name(const_cast<char *>(name))
{
  if constexpr (std::is_same_v<T, bool>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_bool;
  }
  else if constexpr (std::is_same_v<T, uint8_t>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_uint8;
  }
  else if constexpr (std::is_same_v<T, uint16_t>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_uint16;
  }
  else if constexpr (std::is_same_v<T, uint32_t>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_uint32;
  }
  else if constexpr (std::is_same_v<T, uint64_t>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_uint64;
  }
  else if constexpr (std::is_same_v<T, int8_t>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_int8;
  }
  else if constexpr (std::is_same_v<T, int16_t>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_int16;
  }
  else if constexpr (std::is_same_v<T, int32_t>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_int32;
  }
  else if constexpr (std::is_same_v<T, int64_t>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_int64;
  }
  else if constexpr (std::is_same_v<T, const char *> || std::is_same_v<T, char *>)
  {
    this->typeType = MemberTypes::PRIMITIVE;
    this->type.primitive = PrimitiveTypes::_string;
  }
  else
  {
    this->typeType = MemberTypes::CLASS;
    this->type.structural = TypeInfo();
  }
}

template<typename T>
inline TypeInfo& TypeInfo::with_member(const char * name)
{
  MemberInfo member;
  member.name = const_cast<char *>(name);

  if constexpr (std::is_same_v<T, bool>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_bool;
  }
  else if constexpr (std::is_same_v<T, uint8_t>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_uint8;
  }
  else if constexpr (std::is_same_v<T, uint16_t>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_uint16;
  }
  else if constexpr (std::is_same_v<T, uint32_t>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_uint32;
  }
  else if constexpr (std::is_same_v<T, uint64_t>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_uint64;
  }
  else if constexpr (std::is_same_v<T, int8_t>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_int8;
  }
  else if constexpr (std::is_same_v<T, int16_t>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_int16;
  }
  else if constexpr (std::is_same_v<T, int32_t>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_int32;
  }
  else if constexpr (std::is_same_v<T, int64_t>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_int64;
  }
  else if constexpr (std::is_same_v<T, const char *> || std::is_same_v<T, char *>)
  {
    member.typeType = MemberTypes::PRIMITIVE;
    member.type.primitive = PrimitiveTypes::_string;
  }
  else
  {
    member.typeType = MemberTypes::CLASS;
    member.type.structural = TypeInfo();
  }

  this->with_member(member);
  return *this;
}

};
