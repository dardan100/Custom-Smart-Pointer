#include "./include/UniquePtr.h"

int main()
{
    auto ptr = makeUnique<double>(25.5);
    UniquePtr<int> ptr2 = makeUnique<int>(42);
}
