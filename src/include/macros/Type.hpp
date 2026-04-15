#pragma once

#define SPECULAR_APPLY_MEMBER(type, member) \
  .with_member<type>(#member)

#define SPECULAR_DEFINE_MEMBER(type, member) \
  type member;

#define SPECULAR_FOR_EACH_1(M, x) \
  M x

#define SPECULAR_FOR_EACH_2(M, x, ...) \
  M x SPECULAR_FOR_EACH_1(M, __VA_ARGS__)

#define SPECULAR_FOR_EACH_3(M, x, ...) \
  M x SPECULAR_FOR_EACH_2(M, __VA_ARGS__)

#define SPECULAR_FOR_EACH_4(M, x, ...) \
  M x SPECULAR_FOR_EACH_3(M, __VA_ARGS__)

#define SPECULAR_FOR_EACH_5(M, x, ...) \
  M x SPECULAR_FOR_EACH_4(M, __VA_ARGS__)

#define SPECULAR_GET_FOR_EACH(_1, _2, _3, _4, _5, NAME, ...) \
  NAME

#define SPECULAR_FOR_EACH(M, ...)     \
  SPECULAR_GET_FOR_EACH(__VA_ARGS__,  \
    SPECULAR_FOR_EACH_5,              \
    SPECULAR_FOR_EACH_4,              \
    SPECULAR_FOR_EACH_3,              \
    SPECULAR_FOR_EACH_2,              \
    SPECULAR_FOR_EACH_1)(M, __VA_ARGS__)

#define reflected_type(class_name, ...)                       \
  class class_name;                                           \
  inline const Specular::TypeInfo& class_name##_reflection =  \
    Specular::reflect<class_name>()                           \
    SPECULAR_FOR_EACH(SPECULAR_APPLY_MEMBER, __VA_ARGS__)     \
  ;                                                           \
  class class_name                                            \
  {                                                           \
    SPECULAR_FOR_EACH(SPECULAR_DEFINE_MEMBER, __VA_ARGS__)
