#pragma once

#include <type_traits>

struct ReflectedClass
{
  inline static void reflect();
};

template<typename T>
struct is_reflected_class : std::is_base_of<ReflectedClass, T>
{};

template<typename T>
static constexpr bool is_reflected_class_v = is_reflected_class<T>::value;

// Expands to nothing. Used as a delay point by SPECULAR_DEFER.
#define SPECULAR_EMPTY()

// Delays a macro call by one rescan. `SPECULAR_DEFER(F)()` first expands to
// `F SPECULAR_EMPTY()()`, then a later rescan removes SPECULAR_EMPTY and calls F.
#define SPECULAR_DEFER(id) id SPECULAR_EMPTY()

// Emits its arguments while also inserting a deferred empty call. This keeps a
// recursive macro call from expanding immediately while that macro is disabled.
#define SPECULAR_OBSTRUCT(...) __VA_ARGS__ SPECULAR_DEFER(SPECULAR_EMPTY)()

// Forces repeated rescans of deferred macro output. Recursive preprocessor
// macros only make progress when their delayed calls are rescanned enough times.
#define SPECULAR_EVAL(...) SPECULAR_EVAL1(SPECULAR_EVAL1(SPECULAR_EVAL1(__VA_ARGS__)))
#define SPECULAR_EVAL1(...) SPECULAR_EVAL2(SPECULAR_EVAL2(SPECULAR_EVAL2(__VA_ARGS__)))
#define SPECULAR_EVAL2(...) SPECULAR_EVAL3(SPECULAR_EVAL3(SPECULAR_EVAL3(__VA_ARGS__)))
#define SPECULAR_EVAL3(...) SPECULAR_EVAL4(SPECULAR_EVAL4(SPECULAR_EVAL4(__VA_ARGS__)))
#define SPECULAR_EVAL4(...) SPECULAR_EVAL5(SPECULAR_EVAL5(SPECULAR_EVAL5(__VA_ARGS__)))
#define SPECULAR_EVAL5(...) __VA_ARGS__

// Token-pasting helpers. The extra indirection expands arguments before ##.
#define SPECULAR_CAT(a, b) SPECULAR_CAT_I(a, b)
#define SPECULAR_CAT_I(a, b) a##b
#define SPECULAR_CAT3(a, b, c) SPECULAR_CAT3_I(a, b, c)
#define SPECULAR_CAT3_I(a, b, c) a##b##c

// Probe/check helpers. A probe expands to two arguments; CHECK returns the
// second argument, so probed cases become 1 and all other cases become 0.
#define SPECULAR_PROBE() ~, 1
#define SPECULAR_SECOND(a, b, ...) b
#define SPECULAR_CHECK(...) SPECULAR_SECOND(__VA_ARGS__, 0)

// Returns 1 if x starts with parentheses, otherwise 0. This is used both for
// tuple detection and as the recursion stop condition: the sentinel is not a tuple.
#define SPECULAR_IS_PAREN(x) SPECULAR_CHECK(SPECULAR_IS_PAREN_PROBE x)
#define SPECULAR_IS_PAREN_PROBE(...) SPECULAR_PROBE()

// Boolean helpers for macro conditionals.
#define SPECULAR_NOT(x) SPECULAR_CHECK(SPECULAR_CAT(SPECULAR_NOT_, x))
#define SPECULAR_NOT_0 SPECULAR_PROBE()
#define SPECULAR_BOOL(x) SPECULAR_NOT(SPECULAR_NOT(x))

// Macro-level if. `SPECULAR_IF(c)(true_tokens, false_tokens)`.
#define SPECULAR_IF(c) SPECULAR_CAT(SPECULAR_IF_, SPECULAR_BOOL(c))
#define SPECULAR_IF_1(t, f) t
#define SPECULAR_IF_0(t, f) f

// Tuple/string helpers.
#define SPECULAR_UNPACK(...) __VA_ARGS__
#define SPECULAR_FIRST(first, ...) first
#define SPECULAR_STRINGIZE(x) SPECULAR_STRINGIZE_I(x)
#define SPECULAR_STRINGIZE_I(x) #x

// Applies func to each tuple argument:
//   SPECULAR_FOR_EACH(F, (int, a), (float, b)) -> F(int, a) F(float, b)
// A non-parenthesized sentinel is appended, and recursion stops when `first`
// is no longer parenthesized.
#define SPECULAR_FOR_EACH(func, ...)                                      \
  SPECULAR_EVAL(SPECULAR_FOR_EACH_IMPL(func, __VA_ARGS__, SPECULAR_END))

#define SPECULAR_FOR_EACH_IMPL(func, first, ...)                          \
  SPECULAR_IF(SPECULAR_IS_PAREN(first))(                                  \
    func first                                                            \
    SPECULAR_OBSTRUCT(SPECULAR_FOR_EACH_INDIRECT)()(func, __VA_ARGS__),   \
  )

#define SPECULAR_FOR_EACH_INDIRECT() SPECULAR_FOR_EACH_IMPL

// Separator callback used by SPECULAR_FOR_EACH_SEP. A macro instead of a raw
// comma so the comma is not treated as an argument separator too early.
#define SPECULAR_COMMA() ,

// Like SPECULAR_FOR_EACH, but emits sep() between expanded items. Used for
// template parameter lists, where output must be comma-separated.
#define SPECULAR_FOR_EACH_SEP(func, sep, ...)                                \
  SPECULAR_EVAL(SPECULAR_FOR_EACH_SEP_IMPL_A(func, sep, __VA_ARGS__, SPECULAR_END))

// Two implementation names are alternated so a recursive step never tries to
// expand the same macro while it is still disabled by the preprocessor.
#define SPECULAR_FOR_EACH_SEP_IMPL_A(func, sep, first, next, ...)            \
  SPECULAR_CAT3(SPECULAR_FOR_EACH_SEP_CASE_A_, SPECULAR_IS_PAREN(first), SPECULAR_IS_PAREN(next))(func, sep, first, next, __VA_ARGS__)

#define SPECULAR_FOR_EACH_SEP_IMPL_B(func, sep, first, next, ...)            \
  SPECULAR_CAT3(SPECULAR_FOR_EACH_SEP_CASE_B_, SPECULAR_IS_PAREN(first), SPECULAR_IS_PAREN(next))(func, sep, first, next, __VA_ARGS__)

// Case suffixes are `<first_is_tuple><next_is_tuple>`.
// 00/01: no first tuple, so stop.
// 10: last real tuple, emit it without a trailing separator.
// 11: emit current tuple, emit separator, recurse from `next`.
#define SPECULAR_FOR_EACH_SEP_CASE_A_00(func, sep, first, next, ...)
#define SPECULAR_FOR_EACH_SEP_CASE_A_01(func, sep, first, next, ...)
#define SPECULAR_FOR_EACH_SEP_CASE_A_10(func, sep, first, next, ...)          \
  func first
#define SPECULAR_FOR_EACH_SEP_CASE_A_11(func, sep, first, next, ...)          \
  func first sep()                                                           \
  SPECULAR_OBSTRUCT(SPECULAR_FOR_EACH_SEP_INDIRECT_B)()(func, sep, next, __VA_ARGS__)

#define SPECULAR_FOR_EACH_SEP_CASE_B_00(func, sep, first, next, ...)
#define SPECULAR_FOR_EACH_SEP_CASE_B_01(func, sep, first, next, ...)
#define SPECULAR_FOR_EACH_SEP_CASE_B_10(func, sep, first, next, ...)          \
  func first
#define SPECULAR_FOR_EACH_SEP_CASE_B_11(func, sep, first, next, ...)          \
  func first sep()                                                           \
  SPECULAR_OBSTRUCT(SPECULAR_FOR_EACH_SEP_INDIRECT_A)()(func, sep, next, __VA_ARGS__)

#define SPECULAR_FOR_EACH_SEP_INDIRECT_A() SPECULAR_FOR_EACH_SEP_IMPL_A
#define SPECULAR_FOR_EACH_SEP_INDIRECT_B() SPECULAR_FOR_EACH_SEP_IMPL_B

// Chooses one of two implementation macros based on whether one or two macro
// arguments were provided.
#define SPECULAR_OVERLOAD_1_2(_1, _2, name, ...) name

// `()` unpacks to nothing, so FIRST is not parenthesized and this returns 0.
// `((typename, T), (uint64_t, size))` unpacks to parenthesized items and returns 1.
#define SPECULAR_TUPLE_LIST_HAS_ITEMS(tuple)                                 \
  SPECULAR_IS_PAREN(SPECULAR_FIRST(SPECULAR_UNPACK tuple))

// Member tuple transforms. Input is always `(type, member)`.
#define SPECULAR_APPLY_MEMBER(type, member) \
  .with_member<type>(#member)

// Same as SPECULAR_APPLY_MEMBER, but for dependent contexts inside class templates.
#define SPECULAR_APPLY_MEMBER_TEMPLATE(type, member) \
  .template with_member<type>(#member)

#define SPECULAR_DEFINE_MEMBER(type, member) \
  type member;

// Non-template reflected class convenience wrapper. The class body is left open
// intentionally so users can add functions before writing the closing `};`.
#define reflected_class(class_name, ...)                                      \
  class class_name;                                                           \
  inline const Specular::TypeInfo& class_name##_reflection =                  \
    Specular::reflect<class_name>(#class_name)                                \
    SPECULAR_FOR_EACH(SPECULAR_APPLY_MEMBER, __VA_ARGS__)                     \
  ;                                                                           \
  class class_name                                                            \
  {                                                                           \
    SPECULAR_FOR_EACH(SPECULAR_DEFINE_MEMBER, __VA_ARGS__)

#define reflected_type(class_name, ...) \
  reflected_class(class_name, __VA_ARGS__)

// Template-argument tuple transforms. Supported forms:
//   `(typename, T)`       -> template param `typename T`, reflected as `<void, T>`, name "T"
//   `(uint64_t, size)`    -> template param `uint64_t size`, reflected as `<uint64_t, size>`, name "size"
//   `(uint64_t size)`     -> template param `uint64_t size`, reflected as `<void, void>`, name "uint64_t size"
#define SPECULAR_TEMPLATE_PARAM(...)                                         \
  SPECULAR_OVERLOAD_1_2(__VA_ARGS__, SPECULAR_TEMPLATE_PARAM_2, SPECULAR_TEMPLATE_PARAM_1)(__VA_ARGS__)

#define SPECULAR_TEMPLATE_PARAM_1(declaration) declaration
#define SPECULAR_TEMPLATE_PARAM_2(type, name) type name

#define SPECULAR_TEMPLATE_ARG_NAME(...)                                      \
  SPECULAR_OVERLOAD_1_2(__VA_ARGS__, SPECULAR_TEMPLATE_ARG_NAME_2, SPECULAR_TEMPLATE_ARG_NAME_1)(__VA_ARGS__)

#define SPECULAR_TEMPLATE_ARG_NAME_1(declaration) declaration
#define SPECULAR_TEMPLATE_ARG_NAME_2(type, name) name

#define SPECULAR_TEMPLATE_ARG_TYPE(...)                                      \
  SPECULAR_OVERLOAD_1_2(__VA_ARGS__, SPECULAR_TEMPLATE_ARG_TYPE_2, SPECULAR_TEMPLATE_ARG_TYPE_1)(__VA_ARGS__)

#define SPECULAR_TEMPLATE_ARG_TYPE_1(declaration) void
#define SPECULAR_TEMPLATE_ARG_TYPE_2(type, name)                             \
  SPECULAR_IF(SPECULAR_IS_TEMPLATE_TYPE_PARAM(type))(void, type)

#define SPECULAR_TEMPLATE_ARG_VALUE(...)                                     \
  SPECULAR_OVERLOAD_1_2(__VA_ARGS__, SPECULAR_TEMPLATE_ARG_VALUE_2, SPECULAR_TEMPLATE_ARG_VALUE_1)(__VA_ARGS__)

#define SPECULAR_TEMPLATE_ARG_VALUE_1(declaration) void
#define SPECULAR_TEMPLATE_ARG_VALUE_2(type, name)                            \
  SPECULAR_IF(SPECULAR_IS_TEMPLATE_TYPE_PARAM(type))(name, name)

#define SPECULAR_IS_TEMPLATE_TYPE_PARAM(type)                                \
  SPECULAR_CHECK(SPECULAR_CAT(SPECULAR_TEMPLATE_TYPE_PARAM_, type))

// These markers make typename/class template parameters reflect as void for now.
#define SPECULAR_TEMPLATE_TYPE_PARAM_typename SPECULAR_PROBE()
#define SPECULAR_TEMPLATE_TYPE_PARAM_class SPECULAR_PROBE()

// Reflection-chain transforms for template arguments.
#define SPECULAR_APPLY_TEMPLATE_ARG(...)                                     \
  .template with_template_arg<SPECULAR_TEMPLATE_ARG_TYPE(__VA_ARGS__), SPECULAR_TEMPLATE_ARG_VALUE(__VA_ARGS__)>(SPECULAR_STRINGIZE(SPECULAR_TEMPLATE_ARG_NAME(__VA_ARGS__)))

#define SPECULAR_APPLY_TEMPLATE_ARG_TEMPLATE(...)                            \
  .template with_template_arg<SPECULAR_TEMPLATE_ARG_TYPE(__VA_ARGS__), SPECULAR_TEMPLATE_ARG_VALUE(__VA_ARGS__)>(SPECULAR_STRINGIZE(SPECULAR_TEMPLATE_ARG_NAME(__VA_ARGS__)))

// Dispatches between a plain class and a class template. Empty template-arg
// lists are written as `()`, and must not generate `template<> class Name`.
#define reflected_template_class(template_args, class_name, members)          \
  SPECULAR_CAT(reflected_template_class_, SPECULAR_TUPLE_LIST_HAS_ITEMS(template_args))(template_args, class_name, members)

// Empty template-arg list: generate a normal class, but still allow an empty
// member list `()` through SPECULAR_FOR_EACH.
#define reflected_template_class_0(template_args, class_name, members)        \
  class class_name                                                            \
  {                                                                           \
    inline static const Specular::TypeInfo& reflection =                      \
      Specular::reflect<class_name>(#class_name)                              \
      SPECULAR_FOR_EACH(SPECULAR_APPLY_MEMBER, SPECULAR_UNPACK members)       \
    ;                                                                         \
    SPECULAR_FOR_EACH(SPECULAR_DEFINE_MEMBER, SPECULAR_UNPACK members)

// Non-empty template-arg list: generate a class template. Member-template calls
// use `.template` because the reflect result is dependent in this context.
#define reflected_template_class_1(template_args, class_name, members)                                    \
  template<SPECULAR_FOR_EACH_SEP(SPECULAR_TEMPLATE_PARAM, SPECULAR_COMMA, SPECULAR_UNPACK template_args)> \
  class class_name : ReflectedClass                                                                       \
  {                                                                                                       \
  public:                                                                                                 \
    inline static void reflect()                                                                          \
    {                                                                                                     \
      Specular::reflect<class_name>(#class_name)                                                          \
      SPECULAR_FOR_EACH(SPECULAR_APPLY_TEMPLATE_ARG_TEMPLATE, SPECULAR_UNPACK template_args)              \
      SPECULAR_FOR_EACH(SPECULAR_APPLY_MEMBER_TEMPLATE, SPECULAR_UNPACK members);                         \
    };                                                                                                    \
    SPECULAR_FOR_EACH(SPECULAR_DEFINE_MEMBER, SPECULAR_UNPACK members)                                    \
  private:

#define reflected__class(template_args, class_name, members, body)    \
  reflected_template_class(template_args, class_name, members)        \
  SPECULAR_UNPACK body                                                \
  }

#define __reflected__class(template_args, class_name, members, body)  \
  reflected_template_class(template_args, class_name, members)        \
  SPECULAR_UNPACK body                                                \
  }
