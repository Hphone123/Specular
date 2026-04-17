#pragma once

#include "Array.hpp"
#include "Registry/Info/MemberInfo.hpp"
#include "Registry/Info/Reflection.hpp"
#include "Registry/Info/TemplateArgInfo.hpp"
#include "String.hpp"

#include <type_traits>

namespace Specular
{

struct MemberInfo;

struct TypeInfo : Reflection
{
  const char * name;
  CppUtil::DynamicArray<TemplateArgInfo> templateArgs;
  CppUtil::DynamicArray<MemberInfo> members;

  TypeInfo();
  TypeInfo(const char * name);
  ~TypeInfo();

  // template<typename... Args, typename = std::enable_if_t<std::is_constructible_v<TemplateArgInfo, Args...>>>
  // TypeInfo& with_template_arg(Args&& ...args);

  // template<typename T>
  // TypeInfo& with_template_arg(const char * name);

  template<typename T, T value>
  TypeInfo& with_template_arg(const char * name);

  template<typename T, typename type>
  TypeInfo& with_template_arg(const char * name);

  TypeInfo& with_member(MemberInfo& mem);

  template<typename T>
  TypeInfo& with_member(const char * name);

  CppUtil::String to_string() const override;
};

const bool operator==(const TypeInfo& a, const TypeInfo& b);
const bool operator!=(const TypeInfo& a, const TypeInfo& b);

}
