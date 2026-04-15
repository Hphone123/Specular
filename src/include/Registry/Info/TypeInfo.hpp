#pragma once

#include "Array.hpp"
#include "Registry/Info/TemplateArgInfo.hpp"

#include <type_traits>
#include <utility>

namespace Specular
{

struct MemberInfo;

struct TypeInfo
{
  const char * name;
  bool reflected;
  CppUtil::DynamicArray<TemplateArgInfo> templateArgs;
  CppUtil::DynamicArray<MemberInfo> members;

  TypeInfo();
  TypeInfo(const char * name);
  ~TypeInfo();

  template<typename... Args, typename = std::enable_if_t<std::is_constructible_v<TemplateArgInfo, Args...>>>
  TypeInfo& with_template_arg(Args&& ...args);

  template<typename... Args, typename = std::enable_if_t<std::is_constructible_v<MemberInfo, Args...>>>
  TypeInfo& with_member(Args&& ...args);

  template<typename T>
  TypeInfo& with_member(const char * name);
};

}
