#include "./include/UniquePtr.h"
#include "./include/SharedPtr.h"
#include "./include/WeakPtr.h"
#include <iostream>

int main()
{
    std::cout << sizeof(int *) << '\n';

    std::cout << sizeof(UniquePtr<int>) << '\n';

    std::cout << sizeof(SharedPtr<int>) << '\n';

    std::cout << sizeof(WeakPtr<int>) << '\n';

    std::cout << sizeof(ControlBlock) << '\n';
}
