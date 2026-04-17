#include <iostream>
#include "Specular.hpp"

struct tmp {;};

reflected__class(
  (), 
  Test, 
  (
    (int, a), 
    (int, c)
  ), 
  (
    inline static void hello_world()
    {
      std::cout << "Hello World!" << std::endl;
    };
  )
);

reflected__class(
  ((typename, T), (uint64_t, size)), 
  Test3, 
  (
    (int, a), 
    (T, c)
  ), 
  (

  )
);


reflected__class(
  (), 
  Test2, 
  (
    (CppUtil::Array<Test>, a), 
    (CppUtil::Array<CppUtil::Array<Test>>, b)
  ), 
  (
    inline static void hello_world()
    {
      std::cout << "Hello World!" << std::endl;
    };
  )
);

struct Example
{
  int value;
};

int main()
{
  if (Specular::Registry::Types::is_reflected<Example>())
  {
    std::cerr << "Example was reflected before the test created it.\n";
    return 1;
  }

  Specular::TypeInfo& reflection = Specular::Registry::Types::reflect<Example>("Example");

  if (!Specular::Registry::Types::is_reflected<Example>())
  {
    std::cerr << "Example was not reflected after reflect<Example>().\n";
    return 1;
  }

  std::cout << Specular::Registry::Types::get<Test>().to_string() << std::endl;
  std::cout << Specular::Registry::Types::get<Test2>().to_string() << std::endl;
  std::cout << Specular::Registry::Types::get<Test3<Test, 1>>().to_string() << std::endl;
  std::cout << Specular::Registry::Types::get<Test3<Test2, 1>>().to_string() << std::endl;
  std::cout << Specular::Registry::Types::get<Test3<uint64_t, 64>>().to_string() << std::endl;
  std::cout << Specular::Registry::Types::get<Test3<tmp, 64>>().to_string() << std::endl;
  return 0;
}
