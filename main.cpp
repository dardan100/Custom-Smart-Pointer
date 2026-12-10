#include "./include/UniquePtr.h"
#include "./include/SharedPtr.h"
#include <iostream>

int main()
{
    auto a = makeShared<int>(100);

    auto b = makeShared<double>(25.5);

    auto c = makeShared<Person>("Dardan", 25);

    auto d = makeShared<Person>("Alice", 30);

    std::cout << *a;
    std::cout << *b;
    std::cout << c->getName();
}
