#pragma once

#include "Registry/Info/EnumInfo.hpp"
#include "Registry/Info/PrimitiveTypes.hpp"
#include "Registry/Info/TypeInfo.hpp"
#include "Registry/Traits/Traits.hpp"
#include "Specular/Macros/ReflectedClass.hpp"

namespace Specular
{

struct Registry
{
  struct Primitives
  {
    class Fixed
    {

    private:
  
      template<typename T>
      static FixedInfo& reflection()
      {
        static_assert(is_fixed_v<T>, "Cannot refelect T as Fixed if T is not a Fixed!");

        static FixedInfo reflection = FixedInfo();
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
      [[ nodiscard("Caller should add atributes to returned info!") ]] static FixedInfo& reflect()
      {
        auto& res = reflection<T>();
        if (res.reflected)
          throw "Modifying already reflected types is disallowed!\nAdd to the existing reflection to modify this types reflection!";
        res.reflected = true;
        res.type.fixed = FixedInfo();
        res.type.fixed.beforeDec = fixed_traits<T>::beforeDec;
        res.type.fixed.afterDec  = fixed_traits<T>::afterDec;
        res.type.fixed.isSigned  = fixed_traits<T>::isSigned;
        if constexpr (std::is_integral_v<typename fixed_traits<T>::base_t>)
        {
          res.type.fixed.base_t  = primitive_v<typename fixed_traits<T>::base_t>;
        }
        else
        {
          if (!Registry::Types::is_reflected<typename fixed_traits<T>::base_t>())
            throw "Cannot reflect fixed based on unreflected base_t!";
          res.type.fixed.base_t  = Registry::Types::get<typename fixed_traits<T>::base_t>();
        }
        return res;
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
      [[ nodiscard("Discarding the info of a get operation make the get-operation useless!") ]] static const FixedInfo& get()
      {   
        if (!is_reflected<T>())
          throw "This type is not reflected yet. Use `reflect<T>()` to reflect it!";
        return reflection<T>();
      }
    };
  };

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
    [[ nodiscard("Caller should add atributes to returned info!") ]] static TypeInfo& reflect(const char * name)
    {
      if (is_reflected<T>())
        throw "Modifying already reflected types is disallowed!\nAdd to the existing reflection to modify this types reflection!";

      auto& tmp = reflection<T>();
      tmp.reflected = true;
      tmp.name = name;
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
      if constexpr (is_reflected_class_v<T>)
        if (!is_reflected<T>())
          T::reflect();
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
};

}
