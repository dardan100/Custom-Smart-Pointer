#include "./include/UniquePtr.h"

int main()
{
    UniquePtr<int> unique(new int(100));

    return 0;
}
