#include "./include/UniquePtr.h"
#include "./include/SharedPtr.h"
#include <iostream>
int main()
{
    SharedPtr<int> a(new int(100));

    SharedPtr<int> b(std::move(a));

    std::cout << a.use_count(); // 0
    std::cout << b.use_count(); // 1
}
