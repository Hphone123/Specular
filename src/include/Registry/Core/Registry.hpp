#pragma once

#include "Registry/Info/Info.hpp"

namespace Specular
{

struct Registry
{
  class Types
  {
  private:

    template<typename T>
    static TypeInfo& reflection()
    {
      static TypeInfo reflection = TypeInfo();
      return reflection;
    }

  public:

    /**
      * @brief Checks wether @c T is reflected
      *
      * @tparam T The checked type
      * @return true @c T is reflected
      * @return false @c T is not yet reflected
      */
    template<typename T>
    static const bool is_reflected()
    {
      return reflection<T>().reflected;
    };

    /**
      * @brief Reflect a new class
      *
      * @tparam T The class to reflect
      * @return TypeInfo& The type information to be filled
      * @throw If the class this is called on is already reflected
      */
    template<typename T>
    [[ nodiscard("Caller should add atributes to returned info!") ]] static TypeInfo& reflect()
    {
      if (is_reflected<T>())
        throw "Modifying already reflected types is disallowed!\nAdd to the existing reflection to modify this types reflection!";

      auto& tmp = reflection<T>();
      tmp.reflected = true;
      return tmp;
    };

    /**
      * @brief Get an already reflected type
      *
      * @tparam T The type who'se information to get
      * @return const TypeInfo& The types information
      * @note The returned object is marked @c const to prevent accidental changes to the reflection-object post-reflection.
      * @throw If the class this is called on was not already reflected before
      */
    template<typename T>
    [[ nodiscard("Discarding the info of a get operation make the get-operation useless!") ]] static const TypeInfo& get()
    {
      if (!is_reflected<T>())
        throw "This type is not reflected yet. Use `reflect<T>()` to reflect it!";
      return reflection<T>();
    }
  };

  class Enums
  {
  private:

    template<typename T>
    static EnumInfo& reflection()
    {
      static EnumInfo reflection = EnumInfo();
      return reflection;
    }

  public:

    /**
      * @brief Checks wether @c T is reflected
      *
      * @tparam T The checked type
      * @return true @c T is reflected
      * @return false @c T is not yet reflected
      */
    template<typename T>
    static const bool is_reflected()
    {
      return reflection<T>().reflected;
    };

    /**
      * @brief Reflect a new Enum
      *
      * @tparam T The enum to reflect
      * @return TypeInfo& The type information to be filled
      * @throw If the class this is called on is already reflected
      */
    template<typename T>
    [[ nodiscard("Caller should add atributes to returned info!") ]] static EnumInfo& reflect()
    {
      if (is_reflected<T>())
        throw "Modifying already reflected types is disallowed!\nAdd to the existing reflection to modify this types reflection!";

      auto& tmp = reflection<T>();
      tmp.reflected = true;
      return tmp;
    };

    /**
      * @brief Get an already reflected type
      *
      * @tparam T The type who'se information to get
      * @return const TypeInfo& The types information
      * @note The returned object is marked @c const to prevent accidental changes to the reflection-object post-reflection.
      * @throw If the class this is called on was not already reflected before
      */
    template<typename T>
    [[ nodiscard("Discarding the info of a get operation make the get operation useless!") ]] static const EnumInfo& get()
    {
      if (!is_reflected<T>())
        throw "This type is not reflected yet. Use `reflect<T>()` to reflect it!";
      return reflection<T>();
    }
  };

  template<typename T>
  static const bool is_reflected()
  {
    return Types::is_reflected<T>();
  }

  template<typename T>
  [[ nodiscard("Caller should add atributes to returned info!") ]] static TypeInfo& reflect()
  {
    return Types::reflect<T>();
  }

  template<typename T>
  [[ nodiscard("Discarding the info of a get operation make the get-operation useless!") ]] static const TypeInfo& get()
  {
    return Types::get<T>();
  }

  template<typename T>
  static const bool is_reflected_enum()
  {
    return Enums::is_reflected<T>();
  }

  template<typename T>
  [[ nodiscard("Caller should add atributes to returned info!") ]] static EnumInfo& reflect_enum()
  {
    return Enums::reflect<T>();
  }

  template<typename T>
  [[ nodiscard("Discarding the info of a get operation make the get operation useless!") ]] static const EnumInfo& get_enum()
  {
    return Enums::get<T>();
  }
};

}
