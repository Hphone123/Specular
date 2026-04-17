#include "Registry/Info/Info.hpp"

namespace Specular
{

Reflection::Reflection() = default;

Reflection::Reflection(bool reflected) :
  reflected(reflected)
{
}

CppUtil::String to_string(PrimitiveTypes type)
{
  switch (type)
  {
    case Specular::PrimitiveTypes::_bool:
      return "bool";
    case Specular::PrimitiveTypes::_uint8:
      return "uint8";
    case Specular::PrimitiveTypes::_uint16:
      return "uint16";
    case Specular::PrimitiveTypes::_uint32:
      return "uint32";
    case Specular::PrimitiveTypes::_uint64:
      return "uint64";
    case Specular::PrimitiveTypes::_int8:
      return "int8";
    case Specular::PrimitiveTypes::_int16:
      return "int16";
    case Specular::PrimitiveTypes::_int32:
      return "int32";
    case Specular::PrimitiveTypes::_int64:
      return "int64";
    case Specular::PrimitiveTypes::_string:
      return "string";
  }

  return "unknown";
}

CppUtil::String to_string(TemplateArgTypes type)
{
  switch (type)
  {
    case TemplateArgTypes::_type:
      return "typename"_str;
    case TemplateArgTypes::_bool:
      return "bool"_str;
    case TemplateArgTypes::_uint8:
      return "uint8_t"_str;
    case TemplateArgTypes::_uint16:
      return "uint16_t"_str;
    case TemplateArgTypes::_uint32:
      return "uint32_t"_str;
    case TemplateArgTypes::_uint64:
      return "uint64_t"_str;
    case TemplateArgTypes::_int8:
      return "int8_t"_str;
    case TemplateArgTypes::_int16:
      return "int16_t"_str;
    case TemplateArgTypes::_int32:
      return "int32_t"_str;
    case TemplateArgTypes::_int64:
      return "int64_t"_str;
  }
  return "uknown"_str;
}

TemplateArgInfo::TemplateArgType::TemplateArgType() :
  _type(nullptr)
{
}

TemplateArgInfo::TemplateArgType::~TemplateArgType()
{
}

TemplateArgInfo::TemplateArgInfo()
{
}

TemplateArgInfo::TemplateArgInfo(const TemplateArgInfo& other) :
  name(other.name),
  type(other.type),
  value(other.value)
{
}

TemplateArgInfo::~TemplateArgInfo()
{
}

CppUtil::String TemplateArgInfo::to_string() const
{
  auto res = ""_str;
  switch (this->type)
  {
    case TemplateArgTypes::_type:
      return this->value._type->to_string(); //ToDo: Fix
    case TemplateArgTypes::_bool:
      return CppUtil::to_string(this->value._bool);
    case TemplateArgTypes::_uint8:
      return CppUtil::to_string(this->value._uint8);
    case TemplateArgTypes::_uint16:
      return CppUtil::to_string(this->value._uint16);
    case TemplateArgTypes::_uint32:
      return CppUtil::to_string(this->value._uint32);
    case TemplateArgTypes::_uint64:
      return CppUtil::to_string(this->value._uint64);
    case TemplateArgTypes::_int8:
      return CppUtil::to_string(this->value._int8);
    case TemplateArgTypes::_int16:
      return CppUtil::to_string(this->value._int16);
    case TemplateArgTypes::_int32:
      return CppUtil::to_string(this->value._int32);
    case TemplateArgTypes::_int64:
      return CppUtil::to_string(this->value._int64);
  }

  return res;
}

const bool operator==(const TemplateArgInfo& a, const TemplateArgInfo& b)
{
  return (a.name == b.name) && (a.type == b.type) && (a.value._uint64 == b.value._uint64);
}

const bool operator!=(const TemplateArgInfo& a, const TemplateArgInfo& b)
{
  return !(a == b);
}

MemberTypeInfo::MemberType::MemberType() :
  primitive()
{
}

MemberTypeInfo::MemberType::~MemberType()
{
}

CppUtil::String MemberTypeInfo::to_string() const
{
  switch (this->type_type)
  {
    case MemberTypes::PRIMITIVE:
      return Specular::to_string(this->type.primitive);
    case MemberTypes::ARRAY:
      return this->type.array->to_string() + "[]"_str;
    case MemberTypes::FIXED:
      return this->type.fixed->to_string();
    case MemberTypes::CLASS:
      return this->type.structural->name;
    case MemberTypes::ENUM:
      return this->type.enumerated->to_string();
  }

  return "unknown"_str;
}

TypeInfo::TypeInfo() :
  Reflection(false),
  name(""),
  templateArgs(0),
  members(2)
{
}

TypeInfo::TypeInfo(const char * name) :
  Reflection(true),
  name(name),
  templateArgs(0),
  members(2)
{
}

TypeInfo::~TypeInfo()
{
}

const bool operator==(const TypeInfo& a, const TypeInfo& b)
{
  return ((a.name == b.name) && (a.reflected == b.reflected) && (a.templateArgs == b.templateArgs) && (a.members == b.members));
}

const bool operator!=(const TypeInfo& a, const TypeInfo& b)
{
  return !(a == b);
}

TypeInfo& TypeInfo::with_member(MemberInfo& mem)
{
  this->members.add(mem);
  return *this;
}

CppUtil::String TypeInfo::to_string() const
{
  CppUtil::String res = this->name;
  if (this->templateArgs.getCount() > 0)
  {
    res += "<"_str;
    for (int i = 0; i < this->templateArgs.getCount(); i++)
    {
      res += this->templateArgs[i].to_string();
      if (i < this->templateArgs.getCount() - 1)
        res += ", "_str;
    }
    res = res + ">"_str;
  }
  res += " {\n"_str;
  for (int i = 0; i < this->members.getCount(); i++)
  {
    res += "\t"_str + this->members[i].to_string() + ";\n"_str;
  }
  return res + "}"_str;
}

MemberInfo::MemberInfo() :
  name(""),
  type(resolve_type<void>())
{
}

MemberInfo::MemberInfo(const char * name, MemberTypeInfo& type) :
  name(name),
  type(type)
{
}

MemberInfo::MemberInfo(const MemberInfo& other) :
  name(other.name),
  type(other.type)
{
}

MemberInfo& MemberInfo::operator=(const MemberInfo& other)
{
  this->~MemberInfo();
  new (this) MemberInfo(other);
  return *this;
}

CppUtil::String MemberInfo::to_string() const
{
  return this->type.to_string() + " "_str + CppUtil::String(this->name);
}

bool operator!=(const MemberInfo& a, const MemberInfo& b)
{
  if ((a.name != b.name) || (a.type.type_type != b.type.type_type))
    return false;

  switch (a.type.type_type)
  {
    //? We can check references, since the init will always return the same reference for the same type
    case MemberTypes::PRIMITIVE:
      return a.type.type.primitive == b.type.type.primitive;
    case MemberTypes::CLASS:
      return a.type.type.structural == b.type.type.structural;
    case MemberTypes::ENUM:
      return a.type.type.enumerated == b.type.type.enumerated;
    case MemberTypes::ARRAY:
      return a.type.type.array == b.type.type.array;
    case MemberTypes::FIXED:
      return a.type.type.fixed == b.type.type.fixed;
  }

  return false;
}

EnumInfo& EnumInfo::member(const char * name)
{
  if (this->members.has(name))
    throw "Redefinition of enum member!";
  this->members[name] = (this->members.idx(this->members.size() - 1).u) + 1;
  return *this;
}

EnumInfo& EnumInfo::member(const char * name, const int64_t value)
{
  if (this->members.has(name))
    throw "Redefinition of enum member!";
  this->members[name] = value;
  return *this;
}

CppUtil::String EnumInfo::to_string() const
{
  CppUtil::String res = "enum "_str + this->name + "{\n"_str;
  for (int i = 0; i < this->members.size(); i++)
  {
    res = res + this->members.idx(i).t + " = "_str + CppUtil::to_string(this->members.idx(i).u) + "\n"_str;
  }
  return res + "}"_str;
}

const bool operator==(const EnumInfo& a, const EnumInfo& b)
{
  return ((a.name == b.name) && (a.reflected == b.reflected) && (a.members == b.members));
}

const bool operator!=(const EnumInfo& a, const EnumInfo& b)
{
  return !(a == b);
}

FixedInfo::FixedInfo() : base_t((TypeInfo&)Registry::Types::get<void>())
{
}

FixedInfo::~FixedInfo()
{
}

CppUtil::String FixedInfo::to_string() const
{
  return this->isSigned ? "signed fixed<"_str : "unsigned fixed<"_str +
    CppUtil::to_string(this->beforeDec) + ", "_str +  
    CppUtil::to_string(this->afterDec) + ">"_str;
}

}
