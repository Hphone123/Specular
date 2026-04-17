#pragma once

#include "String.hpp"

namespace Specular
{

struct Reflection
{
  bool reflected = false;

  Reflection();
  Reflection(bool reflected);

  virtual CppUtil::String to_string() const = 0;
};

}
