#include <iostream>
#include <cassert>
#include <type_traits>
#include <utility>
#include "../include/UniquePtr.h"

class Resource
{
private:
    int m_value;

public:
    inline static int aliveCount = 0;
    inline static int destroyedCount = 0;

    Resource(int value = 0) : m_value(value)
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

    int getValue() const
    {
        return m_value;
    }

    void setValue(int value)
    {
        m_value = value;
    }
};

class Person
{
private:
    std::string m_name;
    int m_age;

public:
    Person(const std::string &name, int age)
        : m_name(name), m_age(age)
    {
    }

    const std::string &getName() const
    {
        return m_name;
    }

    int getAge() const
    {
        return m_age;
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

void testGetPointer()
{
    int *raw = new int(100);

    UniquePtr<int> ptr(raw);

    assert(ptr.get() == raw);
    assert(*ptr.get() == 100);

    std::cout << "Original address: " << raw << std::endl;
    std::cout << "Returned address: " << ptr.get() << std::endl;
}

void testGetEmptyPointer()
{
    UniquePtr<int> ptr;

    assert(ptr.get() == nullptr);

    std::cout << "get() returned nullptr" << std::endl;
}

void testBoolTrue()
{
    UniquePtr<int> ptr(new int(100));

    assert(static_cast<bool>(ptr) == true);

    if (ptr)
    {
        std::cout << "UniquePtr owns a resource" << std::endl;
    }
}

void testBoolFalse()
{
    UniquePtr<int> ptr;

    assert(static_cast<bool>(ptr) == false);
    assert(!ptr);

    if (!ptr)
    {
        std::cout << "UniquePtr is empty" << std::endl;
    }
}

void testDereferenceRead()
{
    UniquePtr<int> ptr(new int(100));

    assert(*ptr == 100);

    std::cout << "Value: " << *ptr << std::endl;
}

void testDereferenceWrite()
{
    UniquePtr<int> ptr(new int(100));

    assert(*ptr == 100);

    std::cout << "Before: " << *ptr << std::endl;

    *ptr = 500;

    assert(*ptr == 500);
    assert(*ptr.get() == 500);

    std::cout << "After: " << *ptr << std::endl;
}

void testArrowOperator()
{
    UniquePtr<Resource> ptr(new Resource(100));

    assert(ptr->getValue() == 100);

    std::cout << "Before: " << ptr->getValue() << std::endl;

    ptr->setValue(500);

    assert(ptr->getValue() == 500);

    std::cout << "After: " << ptr->getValue() << std::endl;
}

void testReleaseOwnership()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> ptr(new Resource(100));

        Resource *original = ptr.get();

        Resource *raw = ptr.release();

        assert(raw == original);
        assert(ptr.get() == nullptr);
        assert(!ptr);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);

        assert(raw->getValue() == 100);

        std::cout << "Ownership released" << std::endl;
        std::cout << "Resource is still alive" << std::endl;

        delete raw;

        assert(Resource::aliveCount == 0);
        assert(Resource::destroyedCount == 1);
    }

    assert(Resource::destroyedCount == 1);
}

void testReleaseEmpty()
{
    UniquePtr<int> ptr;

    int *raw = ptr.release();

    assert(raw == nullptr);
    assert(ptr.get() == nullptr);
    assert(!ptr);

    std::cout << "release() returned nullptr" << std::endl;
}

void testResetWithoutArgument()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> ptr(new Resource(100));

        assert(Resource::aliveCount == 1);

        ptr.reset();

        assert(ptr.get() == nullptr);
        assert(!ptr);

        assert(Resource::aliveCount == 0);
        assert(Resource::destroyedCount == 1);

        std::cout << "Resource released by reset()"
                  << std::endl;
    }

    assert(Resource::destroyedCount == 1);
}

void testResetWithNewResource()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> ptr(new Resource(100));

        assert(Resource::aliveCount == 1);
        assert(ptr->getValue() == 100);

        Resource *newResource = new Resource(500);

        assert(Resource::aliveCount == 2);

        ptr.reset(newResource);

        assert(ptr.get() == newResource);
        assert(ptr->getValue() == 500);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 1);

        std::cout << "Old resource destroyed" << std::endl;
        std::cout << "New value: " << ptr->getValue() << std::endl;
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 2);
}

void testResetEmptyPointer()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> ptr;

        ptr.reset();

        assert(ptr.get() == nullptr);
        assert(!ptr);

        assert(Resource::aliveCount == 0);
        assert(Resource::destroyedCount == 0);

        std::cout << "Reset on empty UniquePtr is safe"
                  << std::endl;
    }

    assert(Resource::destroyedCount == 0);
}

void testSelfReset()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> ptr(new Resource(100));

        Resource *original = ptr.get();

        ptr.reset(ptr.get());

        assert(ptr.get() == original);
        assert(ptr->getValue() == 100);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);

        std::cout << "Self reset preserved the resource"
                  << std::endl;
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

void testConstUniquePtrAccess()
{
    const UniquePtr<Resource> ptr(new Resource(100));

    // Test get()
    assert(ptr.get() != nullptr);

    // Test operator bool()
    assert(static_cast<bool>(ptr));

    // Test operator*()
    assert((*ptr).getValue() == 100);

    // Test operator->()
    assert(ptr->getValue() == 100);

    std::cout << "All const access methods work"
              << std::endl;

    ptr->setValue(500);

    assert(ptr->getValue() == 500);

    std::cout << "Resource value: " << ptr->getValue()
              << std::endl;
}

void testMovedFromState()
{
    UniquePtr<int> a(new int(100));

    assert(a.get() != nullptr);
    assert(static_cast<bool>(a));

    UniquePtr<int> b(std::move(a));

    assert(a.get() == nullptr);
    assert(!a);

    assert(b.get() != nullptr);
    assert(static_cast<bool>(b));
    assert(*b == 100);

    std::cout << "Source UniquePtr is empty" << std::endl;
    std::cout << "Destination value: " << *b << std::endl;
}

void testMoveOwnershipIdentity()
{
    Resource::destroyedCount = 0;

    {
        UniquePtr<Resource> a(new Resource(100));

        Resource *original = a.get();

        UniquePtr<Resource> b(std::move(a));

        assert(a.get() == nullptr);
        assert(b.get() == original);

        UniquePtr<Resource> c;

        c = std::move(b);

        assert(b.get() == nullptr);
        assert(c.get() == original);

        assert(!a);
        assert(!b);
        assert(static_cast<bool>(c));

        assert(c->getValue() == 100);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);

        std::cout << "Original address: " << original
                  << std::endl;

        std::cout << "Final address: " << c.get()
                  << std::endl;

        std::cout << "Ownership identity preserved"
                  << std::endl;
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

void testExceptionSafety()
{
    Resource::destroyedCount = 0;
    try
    {
        UniquePtr<Resource> ptr(new Resource(100));
        assert(Resource::aliveCount == 1);
        throw std::runtime_error("Simulated execption");
    }
    catch (const std::exception &e)
    {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

void testMakeUniqueMultipleArguments()
{
    auto person = makeUnique<Person>("Dardan", 25);

    assert(person.get() != nullptr);

    assert(person->getName() == "Dardan");

    assert(person->getAge() == 25);
}

void testMakeUniqueDereference()
{
    auto person = makeUnique<int>(42);
    assert(*person == 42);
}
void testMakeUniqueDouble()
{
    auto person = makeUnique<double>(42.2);
    assert(*person == 42.2);
}

void testMakeUniqueResource()
{
    Resource::destroyedCount = 0;

    {
        auto resource = makeUnique<Resource>();

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);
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

    // ========================================
    // PHASE 01 - BASIC OWNERSHIP AND RAII
    // ========================================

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

    // ========================================
    // PHASE 02 - COPY AND MOVE SEMANTICS
    // ========================================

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

    // ========================================
    // PHASE 03 - POINTER ACCESS AND MANAGEMENT
    // ========================================

    std::cout << "\nPHASE 03 - POINTER ACCESS AND MANAGEMENT\n";

    runTest("Test 15 - Get Pointer",
            testGetPointer);

    runTest("Test 16 - Get Empty Pointer",
            testGetEmptyPointer);

    runTest("Test 17 - Bool True",
            testBoolTrue);

    runTest("Test 18 - Bool False",
            testBoolFalse);

    runTest("Test 19 - Dereference Read",
            testDereferenceRead);

    runTest("Test 20 - Dereference Write",
            testDereferenceWrite);

    runTest("Test 21 - Arrow Operator",
            testArrowOperator);

    runTest("Test 22 - Release Ownership",
            testReleaseOwnership);

    runTest("Test 23 - Release Empty",
            testReleaseEmpty);

    runTest("Test 24 - Reset Without Argument",
            testResetWithoutArgument);

    runTest("Test 25 - Reset With New Resource",
            testResetWithNewResource);

    runTest("Test 26 - Reset Empty Pointer",
            testResetEmptyPointer);

    runTest("Test 27 - Self Reset",
            testSelfReset);

    runTest("Test 28 - Const UniquePtr Access",
            testConstUniquePtrAccess);

    runTest("Test 29 - Moved-from State",
            testMovedFromState);

    runTest("Test 30 - Move Ownership Identity",
            testMoveOwnershipIdentity);

    runTest("Test 31 - Exception Safety",
            testExceptionSafety);

    runTest("Test 32 - Forwarding Multiple Arguments with makeUnique",
            testMakeUniqueMultipleArguments);

    runTest("Test 33 - Forwarding Multiple Arguments with makeUnique",
            testMakeUniqueMultipleArguments);

    runTest("Test 34 - Forwarding Multiple Arguments with makeUnique",
            testMakeUniqueMultipleArguments);

    runTest("Test 35 - Forwarding Multiple Arguments with makeUnique",
            testMakeUniqueMultipleArguments);

    std::cout << "\n================================\n";
    std::cout << "All 32 tests passed!\n";
    std::cout << "================================\n";

    return 0;
}
// g++ -std=c++17 -Wall -Wextra -Wpedantic tests/UniquePtrTests.cpp -o UniquePtrTests.exe
//.\UniquePtrTests.exe
