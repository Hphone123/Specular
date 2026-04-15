#pragma once

#include <cstdint>

namespace Specular
{

enum class TemplateArgTypes
{
  _type,
  _bool,
  _uint8,
  _uint16,
  _uint32,
  _uint64,
  _int8,
  _int16,
  _int32,
  _int64,
  _string
};

struct TemplateArgInfo
{
  const char *      name;
  TemplateArgTypes  type;
  union
  {
    uint64_t      _type;
    bool          _bool;
    uint8_t       _uint8;
    uint16_t      _uint16;
    uint32_t      _uint32;
    uint64_t      _uint64;
    int8_t        _int8;
    int16_t       _int16;
    int32_t       _int32;
    int64_t       _int64;
    const char *  _string;
  }                 value;

  TemplateArgInfo() {};

  TemplateArgInfo(const TemplateArgInfo& other) :
    name(other.name),
    type(other.type),
    value(other.value)
  {
  };

  ~TemplateArgInfo() {};
};

inline const bool operator==(const TemplateArgInfo& a, const TemplateArgInfo& b)
{
  return (a.name == b.name) && (a.type == b.type) && (a.value._uint64 == b.value._uint64);
}

inline const bool operator!=(const TemplateArgInfo& a, const TemplateArgInfo& b)
{
  return !(a == b);
}

}
