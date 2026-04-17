cmake_minimum_required(VERSION 3.14)

project(Specular VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BUILD_TESTS OFF CACHE BOOL "Build tests" FORCE)
set(CREATE_PCH OFF CACHE BOOL "Create precompiled headers" FORCE)

add_subdirectory(src/extern/CppUtil/Exception)
add_subdirectory(src/extern/CppUtil/Array)
add_subdirectory(src/extern/CppUtil/Map)
add_subdirectory(src/extern/CppUtil/String)
add_subdirectory(src/extern/CppUtil/Fixed)

add_library(CppUtil::Array ALIAS Array)
add_library(CppUtil::Map   ALIAS Map)
add_library(CppUtil::Fixed ALIAS Fixed)

add_library(Specular STATIC
  src/source/Registry/Info/Info.cpp)
add_library(Specular::Specular ALIAS Specular)

set(SPECULAR_PUBLIC_HEADERS
  src/include/Specular.hpp
  src/include/Registry/Registry.hpp
  src/include/Registry/Core/Registry.hpp
  src/include/Registry/Info/EnumInfo.hpp
  src/include/Registry/Info/Info.hpp
  src/include/Registry/Info/MemberInfo.hpp
  src/include/Registry/Info/MemberTypeInfo.hpp
  src/include/Registry/Info/PrimitiveTypes.hpp
  src/include/Registry/Info/Reflection.hpp
  src/include/Registry/Info/TemplateArgInfo.hpp
  src/include/Registry/Info/TypeInfo.hpp
  src/include/Registry/Traits/Traits.hpp
  src/include/Specular/Macros/ReflectedClass.hpp)

target_sources(Specular
  PUBLIC
    ${SPECULAR_PUBLIC_HEADERS})

target_include_directories(Specular
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/include>)

target_link_libraries(Specular
  PUBLIC
    CppUtil::Fixed
    CppUtil::Array
    CppUtil::Map)

file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/SpecularClangd.cpp "#include <Specular.hpp>\n")

add_library(SpecularClangd OBJECT
  ${CMAKE_CURRENT_BINARY_DIR}/SpecularClangd.cpp)

target_link_libraries(SpecularClangd
  PRIVATE
    Specular)

option(SPECULAR_BUILD_TESTS "Build Specular tests" OFF)

if(SPECULAR_BUILD_TESTS)
  enable_testing()

  add_executable(SpecularSimpleTest
    test/SpecularSimpleTest.cpp)

  target_link_libraries(SpecularSimpleTest
    PRIVATE
      Specular)

  add_test(NAME SpecularSimpleTest
    COMMAND SpecularSimpleTest)
endif()
