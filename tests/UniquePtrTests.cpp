#include <iostream>
#include <cassert>
#include <type_traits>
#include <utility>
#include "../include/UniquePtr.h"

class Resource
{
public:
    inline static int aliveCount = 0;
    inline static int destroyedCount = 0;

    Resource()
    {
        ++aliveCount;

        std::cout << "Resource created" << std::endl;
    }

    ~Resource()
    {
        --aliveCount;
        ++destroyedCount;

        std::cout << "Resource destroyed" << std::endl;
    }
};

// ========================================
// PHASE 01 - BASIC OWNERSHIP AND RAII
// ========================================

// Test 01
void testDefaultConstructor()
{
    UniquePtr<int> ptr;
}

// Test 02
void testParameterizedConstructor()
{
    UniquePtr<int> ptr1(new int(100));
    UniquePtr<double> ptr2(new double(25.5));
    UniquePtr<char> ptr3(new char('A'));
}

// Test 03
void testCustomClassLifetime()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> ptr(new Resource());

        assert(Resource::aliveCount == 1);
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// Test 04
void testNestedScope()
{
    Resource::destroyedCount = 0;

    std::cout << "Before scope" << std::endl;

    {
        UniquePtr<Resource> ptr(new Resource());

        assert(Resource::aliveCount == 1);

        std::cout << "Inside scope" << std::endl;
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);

    std::cout << "After scope" << std::endl;
}

// Helper function for Test 05
void earlyReturn()
{
    UniquePtr<Resource> ptr(new Resource());

    assert(Resource::aliveCount == 1);

    std::cout << "Before early return" << std::endl;

    return;
}

// Test 05
void testEarlyReturn()
{
    Resource::destroyedCount = 0;

    earlyReturn();

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// ========================================
// PHASE 02 - COPY AND MOVE SEMANTICS
// ========================================

// Test 06
void testCopyConstructorDisabled()
{
    static_assert(
        !std::is_copy_constructible_v<UniquePtr<int>>,
        "Copy constructor must be disabled");

    std::cout << "Copy constructor is disabled"
              << std::endl;
}

// Test 07
void testCopyAssignmentDisabled()
{
    static_assert(
        !std::is_copy_assignable_v<UniquePtr<int>>,
        "Copy assignment must be disabled");

    std::cout << "Copy assignment is disabled"
              << std::endl;
}

// Test 08
void testMoveConstructor()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> a(new Resource());

        assert(Resource::aliveCount == 1);

        UniquePtr<Resource> b(std::move(a));

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);

        std::cout << "Ownership transferred from a to b"
                  << std::endl;
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// Test 09
void testMoveAssignment()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> a(new Resource());
        UniquePtr<Resource> b(new Resource());

        assert(Resource::aliveCount == 2);

        b = std::move(a);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 1);

        std::cout << "Old resource released"
                  << std::endl;

        std::cout << "Ownership transferred from a to b"
                  << std::endl;
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 2);
}

// Test 10
void testMoveEmptyUniquePtr()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> a;

        UniquePtr<Resource> b(std::move(a));

        assert(Resource::aliveCount == 0);
        assert(Resource::destroyedCount == 0);

        std::cout << "Empty UniquePtr moved successfully"
                  << std::endl;
    }

    assert(Resource::destroyedCount == 0);
}

// Test 11
void testSelfMoveAssignment()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> a(new Resource());

        assert(Resource::aliveCount == 1);

        a = std::move(a);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);

        std::cout << "Self-move assignment is safe"
                  << std::endl;
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// Test 12
void testMoveIntoEmptyUniquePtr()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> a(new Resource());
        UniquePtr<Resource> b;

        assert(Resource::aliveCount == 1);

        b = std::move(a);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);

        std::cout << "Ownership moved into empty UniquePtr"
                  << std::endl;
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// Test 13
void testMoveFromEmptyUniquePtr()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> a;
        UniquePtr<Resource> b(new Resource());

        assert(Resource::aliveCount == 1);

        b = std::move(a);

        assert(Resource::aliveCount == 0);
        assert(Resource::destroyedCount == 1);

        std::cout << "Old resource released successfully"
                  << std::endl;
    }

    assert(Resource::destroyedCount == 1);
}

// Test 14
void testMultipleOwnershipTransfers()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> a(new Resource());

        assert(Resource::aliveCount == 1);

        UniquePtr<Resource> b(std::move(a));

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);

        UniquePtr<Resource> c(std::move(b));

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);

        std::cout << "Multiple ownership transfers successful"
                  << std::endl;
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// ========================================
// TEST RUNNER
// ========================================

void runTest(const char *name, void (*test)())
{
    std::cout << "\n================================"
              << std::endl;

    std::cout << "[RUN] " << name << std::endl;

    std::cout << "================================"
              << std::endl;

    assert(Resource::aliveCount == 0);

    test();

    assert(Resource::aliveCount == 0);

    std::cout << "[PASS] " << name << std::endl;
}

// ========================================
// MAIN
// ========================================

int main()
{
#ifdef NDEBUG
    std::cerr << "Error: Assertions are disabled!\n";
    return 1;
#endif

    std::cout << "\nPHASE 01 - BASIC OWNERSHIP AND RAII\n";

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

    std::cout << "\nPHASE 02 - COPY AND MOVE SEMANTICS\n";

    runTest("Test 06 - Copy Constructor Disabled",
            testCopyConstructorDisabled);

    runTest("Test 07 - Copy Assignment Disabled",
            testCopyAssignmentDisabled);

    runTest("Test 08 - Move Constructor",
            testMoveConstructor);

    runTest("Test 09 - Move Assignment",
            testMoveAssignment);

    runTest("Test 10 - Move Empty UniquePtr",
            testMoveEmptyUniquePtr);

    runTest("Test 11 - Self-Move Assignment",
            testSelfMoveAssignment);

    runTest("Test 12 - Move Into Empty UniquePtr",
            testMoveIntoEmptyUniquePtr);

    runTest("Test 13 - Move From Empty UniquePtr",
            testMoveFromEmptyUniquePtr);

    runTest("Test 14 - Multiple Ownership Transfers",
            testMultipleOwnershipTransfers);

    std::cout << "\n================================\n";
    std::cout << "All 14 tests passed!\n";
    std::cout << "================================\n";

    return 0;
}
