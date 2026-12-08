#include <iostream>
#include "../include/UniquePtr.h"

class Resource
{
public:
    Resource()
    {
        std::cout << "Resource created" << std::endl;
    }

    ~Resource()
    {
        std::cout << "Resource destroyed" << std::endl;
    }
};

// Test 01 - Default Constructor
void testDefaultConstructor()
{
    UniquePtr<int> ptr;
}

// Test 02 - Parameterized Constructor
void testParameterizedConstructor()
{
    UniquePtr<int> ptr1(new int(100));
    UniquePtr<double> ptr2(new double(25.5));
    UniquePtr<char> ptr3(new char('A'));
}

// Test 03 - Custom Class Lifetime
void testCustomClassLifetime()
{
    UniquePtr<Resource> ptr(new Resource());
}

// Test 04 - Nested Scope
void testNestedScope()
{
    std::cout << "Before scope" << std::endl;

    {
        UniquePtr<Resource> ptr(new Resource());

        std::cout << "Inside scope" << std::endl;
    }

    std::cout << "After scope" << std::endl;
}

// Test 05 - Early Return
void testEarlyReturn()
{
    UniquePtr<Resource> ptr(new Resource());

    std::cout << "Before early return" << std::endl;

    return;
}

void runTest(const char *name, void (*test)())
{

    std::cout << "\n================================"
              << std::endl;

    std::cout << name << std::endl;

    std::cout << "================================"
              << std::endl;

    test();

    std::cout << "[COMPLETED] " << name << std::endl;
}

int main()
{
    runTest("Test 01 - Default Constructor",
            testDefaultConstructor);

    runTest("Test 02 - Parameterized Constructor",
            testParameterizedConstructor);

    runTest("Test 03 - Custom Class Lifetime",
            testCustomClassLifetime);

    runTest("Test 04 - Nested Scope",
            testNestedScope);

    runTest("Test 05 - Early Return",
            testEarlyReturn);

    std::cout << "\nAll 5 tests completed!" << std::endl;

    return 0;
}
