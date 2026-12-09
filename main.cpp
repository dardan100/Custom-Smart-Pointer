#include "./include/UniquePtr.h"

int main()
{
    UniquePtr<int> ptr(new int(100));

    std::cout << *ptr << std::endl;

    *ptr = 500;

    std::cout << *ptr << std::endl;
}
