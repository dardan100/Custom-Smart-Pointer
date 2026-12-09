#include "./include/UniquePtr.h"
#include "./include/SharedPtr.h"
#include <iostream>

int main()
{
    SharedPtr<int> a;

    SharedPtr<int> b(new int(100));

    std::cout << a.use_count(); // 0
    std::cout << b.use_count(); // 1
}
