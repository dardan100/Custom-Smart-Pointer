#include "./include/UniquePtr.h"

int main()
{
    UniquePtr<int> a(new int(100));
    UniquePtr<int> b(new int(200));

    b = std::move(a);

    return 0;
}
