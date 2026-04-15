#include "Specular.hpp"

#include <iostream>

reflected_type(Test, (int, a), (int, c))
};

struct Example
{
  int value;
};

int main()
{
  if (Specular::Registry::is_reflected<Example>())
  {
    std::cerr << "Example was reflected before the test created it.\n";
    return 1;
  }

  Specular::TypeInfo& reflection = Specular::Registry::reflect<Example>();
  reflection.name = "Example";

  if (!Specular::Registry::is_reflected<Example>())
  {
    std::cerr << "Example was not reflected after reflect<Example>().\n";
    return 1;
  }

  const Specular::TypeInfo& reflected = Specular::Registry::get<Example>();

  std::cout << "Reflection:\n";
  std::cout << "  name: " << reflected.name << '\n';
  std::cout << "  reflected: " << std::boolalpha << reflected.reflected << '\n';

  return reflected.reflected ? 0 : 1;
}
