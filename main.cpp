#include "./include/UniquePtr.h"
#include "./include/SharedPtr.h"
#include "./include/WeakPtr.h"
#include <iostream>

int main()
{
    SharedPtr<int> a(new int(100));
    SharedPtr<int> b(new int(200));

    WeakPtr<int> w(a);

    w = b;

    auto result = w.lock();

    std::cout << *result;
}
