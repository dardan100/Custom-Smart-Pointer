#include "../include/SharedPtr.h"
#include <iostream>
#include <cassert>
#include <utility>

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
        std::cout << "Resource created\n";
    }

    ~Resource()
    {
        --aliveCount;
        ++destroyedCount;
        std::cout << "Resource destroyed\n";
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

void resetCounters()
{
    assert(Resource::aliveCount == 0);
    Resource::destroyedCount = 0;
}

// ========================================
// PHASE 01 - CONSTRUCTORS AND RAII
// ========================================

// Test 01
void testDefaultConstructor()
{
    SharedPtr<int> ptr;

    assert(ptr.get() == nullptr);
    assert(ptr.use_count() == 0);
    assert(!ptr);
}

// Test 02
void testParameterizedConstructor()
{
    SharedPtr<int> ptr(new int(100));

    assert(ptr.get() != nullptr);
    assert(ptr.use_count() == 1);
    assert(*ptr == 100);
    assert(ptr);

    SharedPtr<double> ptr2(new double(200.2));

    assert(ptr2.use_count() == 1);
    assert(*ptr2 == 200.2);

    SharedPtr<char> ptr3(new char('A'));

    assert(ptr3.use_count() == 1);
    assert(*ptr3 == 'A');
}

// Test 03
void testCustomClassLifetime()
{
    resetCounters();

    {
        SharedPtr<Resource> ptr(new Resource(100));

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);
        assert(ptr.use_count() == 1);
        assert(ptr->getValue() == 100);
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// Test 04
void testNestedScope()
{
    resetCounters();

    {
        SharedPtr<Resource> a(new Resource(100));

        assert(Resource::aliveCount == 1);

        {
            SharedPtr<Resource> b(new Resource(200));

            assert(Resource::aliveCount == 2);
            assert(a.use_count() == 1);
            assert(b.use_count() == 1);
        }

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 1);
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 2);
}

// Test 05
void earlyReturnHelper()
{
    SharedPtr<Resource> ptr(new Resource(100));

    assert(Resource::aliveCount == 1);

    return;
}

void testEarlyReturn()
{
    resetCounters();

    earlyReturnHelper();

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// Test 06
void testNullptrConstructor()
{
    SharedPtr<int> ptr(nullptr);

    assert(ptr.get() == nullptr);
    assert(ptr.use_count() == 0);
    assert(!ptr);
}

// ========================================
// PHASE 02 - COPY SEMANTICS
// ========================================

// Test 07
void testCopyConstructor()
{
    resetCounters();

    {
        SharedPtr<Resource> a(new Resource(100));
        SharedPtr<Resource> b(a);

        assert(a.get() == b.get());
        assert(a.use_count() == 2);
        assert(b.use_count() == 2);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);
    }

    assert(Resource::destroyedCount == 1);
}

// Test 08
void testCopyAssignment()
{
    resetCounters();

    {
        SharedPtr<Resource> a(new Resource(100));
        SharedPtr<Resource> b(new Resource(200));

        assert(Resource::aliveCount == 2);

        b = a;

        assert(a.get() == b.get());
        assert(a.use_count() == 2);
        assert(b.use_count() == 2);

        assert(b->getValue() == 100);
        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 1);
    }

    assert(Resource::destroyedCount == 2);
}

// Test 09
void testCopyEmpty()
{
    SharedPtr<int> a;
    SharedPtr<int> b(a);

    assert(!a);
    assert(!b);

    assert(a.use_count() == 0);
    assert(b.use_count() == 0);
}

// Test 10
void testCopyIntoEmpty()
{
    SharedPtr<int> a(new int(100));
    SharedPtr<int> b;

    b = a;

    assert(a.get() == b.get());
    assert(a.use_count() == 2);
    assert(b.use_count() == 2);
    assert(*b == 100);
}

// Test 11
void testCopyFromEmpty()
{
    resetCounters();

    SharedPtr<Resource> a(new Resource(100));
    SharedPtr<Resource> b;

    a = b;

    assert(!a);
    assert(!b);

    assert(a.use_count() == 0);
    assert(b.use_count() == 0);

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// Test 12
void testSelfCopyAssignment()
{
    resetCounters();

    SharedPtr<Resource> a(new Resource(100));

    Resource *original = a.get();

    SharedPtr<Resource> &ref = a;
    a = ref;

    assert(a.get() == original);
    assert(a.use_count() == 1);
    assert(a->getValue() == 100);

    assert(Resource::aliveCount == 1);
    assert(Resource::destroyedCount == 0);
}

// Test 13
void testMultipleOwners()
{
    resetCounters();

    {
        SharedPtr<Resource> a(new Resource(100));
        SharedPtr<Resource> b(a);
        SharedPtr<Resource> c(b);
        SharedPtr<Resource> d(c);

        assert(a.use_count() == 4);
        assert(b.use_count() == 4);
        assert(c.use_count() == 4);
        assert(d.use_count() == 4);

        assert(a.get() == d.get());
        assert(Resource::aliveCount == 1);
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// ========================================
// PHASE 03 - MOVE SEMANTICS
// ========================================

// Test 14
void testMoveConstructor()
{
    resetCounters();

    SharedPtr<Resource> a(new Resource(100));

    Resource *original = a.get();

    SharedPtr<Resource> b(std::move(a));

    assert(a.get() == nullptr);
    assert(a.use_count() == 0);

    assert(b.get() == original);
    assert(b.use_count() == 1);

    assert(Resource::aliveCount == 1);
    assert(Resource::destroyedCount == 0);
}

// Test 15
void testMoveAssignment()
{
    resetCounters();

    {
        SharedPtr<Resource> a(new Resource(100));
        SharedPtr<Resource> b(new Resource(200));

        Resource *original = a.get();

        b = std::move(a);

        assert(!a);
        assert(a.use_count() == 0);

        assert(b.get() == original);
        assert(b.use_count() == 1);
        assert(b->getValue() == 100);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 1);
    }

    assert(Resource::destroyedCount == 2);
}

// Test 16
void testMoveEmpty()
{
    SharedPtr<int> a;

    SharedPtr<int> b(std::move(a));

    assert(!a);
    assert(!b);

    assert(a.use_count() == 0);
    assert(b.use_count() == 0);
}

// Test 17
void testMoveIntoEmpty()
{
    SharedPtr<int> a(new int(100));
    SharedPtr<int> b;

    int *original = a.get();

    b = std::move(a);

    assert(!a);
    assert(a.use_count() == 0);

    assert(b.get() == original);
    assert(b.use_count() == 1);
    assert(*b == 100);
}

// Test 18
void testMoveFromEmpty()
{
    resetCounters();

    SharedPtr<Resource> a(new Resource(100));
    SharedPtr<Resource> b;

    a = std::move(b);

    assert(!a);
    assert(!b);

    assert(a.use_count() == 0);
    assert(b.use_count() == 0);

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// Test 19
void testSelfMoveAssignment()
{
    resetCounters();

    SharedPtr<Resource> a(new Resource(100));

    Resource *original = a.get();

    SharedPtr<Resource> &ref = a;
    a = std::move(ref);

    assert(a.get() == original);
    assert(a.use_count() == 1);
    assert(a->getValue() == 100);

    assert(Resource::aliveCount == 1);
    assert(Resource::destroyedCount == 0);
}

// ========================================
// PHASE 04 - RESOURCE LIFETIME
// ========================================

// Test 20
void testSharedResourceLifetime()
{
    resetCounters();

    {
        SharedPtr<Resource> a(new Resource(100));

        assert(a.use_count() == 1);

        {
            SharedPtr<Resource> b(a);

            assert(a.use_count() == 2);

            {
                SharedPtr<Resource> c(b);

                assert(a.use_count() == 3);
                assert(b.use_count() == 3);
                assert(c.use_count() == 3);

                assert(Resource::aliveCount == 1);
            }

            assert(a.use_count() == 2);
            assert(Resource::destroyedCount == 0);
        }

        assert(a.use_count() == 1);
        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);
    }

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// ========================================
// PHASE 05 - ACCESS OPERATORS
// ========================================

// Test 21
void testGetPointer()
{
    int *raw = new int(100);

    SharedPtr<int> ptr(raw);

    assert(ptr.get() == raw);
    assert(*ptr.get() == 100);
}

// Test 22
void testGetEmptyPointer()
{
    SharedPtr<int> ptr;

    assert(ptr.get() == nullptr);
}

// Test 23
void testBoolTrue()
{
    SharedPtr<int> ptr(new int(100));

    assert(static_cast<bool>(ptr));
}

// Test 24
void testBoolFalse()
{
    SharedPtr<int> ptr;

    assert(!ptr);
}

// Test 25
void testDereferenceRead()
{
    SharedPtr<int> ptr(new int(100));

    assert(*ptr == 100);
}

// Test 26
void testDereferenceWrite()
{
    SharedPtr<int> ptr(new int(100));

    *ptr = 500;

    assert(*ptr == 500);
}

// Test 27
void testArrowOperator()
{
    SharedPtr<Resource> ptr(new Resource(100));

    assert(ptr->getValue() == 100);

    ptr->setValue(500);

    assert(ptr->getValue() == 500);
}

// Test 28
void testSharedModification()
{
    SharedPtr<Resource> a(new Resource(100));
    SharedPtr<Resource> b(a);

    b->setValue(500);

    assert(a->getValue() == 500);
    assert(b->getValue() == 500);

    assert(a.get() == b.get());
    assert(a.use_count() == 2);
}

// ========================================
// PHASE 06 - RESET AND SWAP
// ========================================

// Test 29
void testResetWithoutArgument()
{
    resetCounters();

    SharedPtr<Resource> ptr(new Resource(100));

    ptr.reset();

    assert(!ptr);
    assert(ptr.get() == nullptr);
    assert(ptr.use_count() == 0);

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// Test 30
void testResetWithNewResource()
{
    resetCounters();

    {
        SharedPtr<Resource> ptr(new Resource(100));

        ptr.reset(new Resource(200));

        assert(ptr->getValue() == 200);
        assert(ptr.use_count() == 1);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 1);
    }

    assert(Resource::destroyedCount == 2);
}

// Test 31
void testResetEmpty()
{
    SharedPtr<int> ptr;

    ptr.reset();

    assert(!ptr);
    assert(ptr.use_count() == 0);

    ptr.reset(new int(100));

    assert(ptr);
    assert(ptr.use_count() == 1);
    assert(*ptr == 100);
}

// Test 32
void testResetSharedResource()
{
    resetCounters();

    {
        SharedPtr<Resource> a(new Resource(100));
        SharedPtr<Resource> b(a);

        assert(a.use_count() == 2);

        a.reset();

        assert(!a);
        assert(a.use_count() == 0);

        assert(b.use_count() == 1);
        assert(b->getValue() == 100);

        assert(Resource::aliveCount == 1);
        assert(Resource::destroyedCount == 0);

        b.reset();

        assert(Resource::aliveCount == 0);
        assert(Resource::destroyedCount == 1);
    }

    assert(Resource::destroyedCount == 1);
}

// Test 33
void testSwap()
{
    SharedPtr<int> a(new int(100));
    SharedPtr<int> b(new int(200));
    SharedPtr<int> c(a);

    int *originalA = a.get();
    int *originalB = b.get();

    a.swap(b);

    assert(a.get() == originalB);
    assert(b.get() == originalA);

    assert(*a == 200);
    assert(*b == 100);
    assert(*c == 100);

    assert(a.use_count() == 1);
    assert(b.use_count() == 2);
    assert(c.use_count() == 2);
}

// Test 34
void testSwapWithEmpty()
{
    SharedPtr<int> a(new int(100));
    SharedPtr<int> b;

    int *original = a.get();

    a.swap(b);

    assert(!a);
    assert(a.use_count() == 0);

    assert(b.get() == original);
    assert(b.use_count() == 1);
    assert(*b == 100);
}

// ========================================
// PHASE 07 - ASSIGNMENT SAFETY
// ========================================

struct Node
{
    int value;
    SharedPtr<Node> next;

    Node(int v) : value(v) {}
};

// Test 35
void testNestedCopyAssignment()
{
    SharedPtr<Node> a(new Node(100));

    a->next = SharedPtr<Node>(new Node(200));

    Node *original = a->next.get();

    a = a->next;

    assert(a.get() == original);
    assert(a->value == 200);
    assert(a.use_count() == 1);
}

// ========================================
// TEST RUNNER
// ========================================

void runTest(const char *name, void (*test)())
{
    std::cout << "\n[RUN]  " << name << '\n';

    test();

    assert(Resource::aliveCount == 0);

    std::cout << "[PASS] " << name << '\n';
}

int main()
{
#ifdef NDEBUG
    std::cerr << "Error: Assertions are disabled!\n";
    return 1;
#endif

    runTest("01 - Default Constructor", testDefaultConstructor);
    runTest("02 - Parameterized Constructor", testParameterizedConstructor);
    runTest("03 - Custom Class Lifetime", testCustomClassLifetime);
    runTest("04 - Nested Scope", testNestedScope);
    runTest("05 - Early Return", testEarlyReturn);
    runTest("06 - Nullptr Constructor", testNullptrConstructor);

    runTest("07 - Copy Constructor", testCopyConstructor);
    runTest("08 - Copy Assignment", testCopyAssignment);
    runTest("09 - Copy Empty", testCopyEmpty);
    runTest("10 - Copy Into Empty", testCopyIntoEmpty);
    runTest("11 - Copy From Empty", testCopyFromEmpty);
    runTest("12 - Self Copy Assignment", testSelfCopyAssignment);
    runTest("13 - Multiple Owners", testMultipleOwners);

    runTest("14 - Move Constructor", testMoveConstructor);
    runTest("15 - Move Assignment", testMoveAssignment);
    runTest("16 - Move Empty", testMoveEmpty);
    runTest("17 - Move Into Empty", testMoveIntoEmpty);
    runTest("18 - Move From Empty", testMoveFromEmpty);
    runTest("19 - Self Move Assignment", testSelfMoveAssignment);

    runTest("20 - Shared Resource Lifetime", testSharedResourceLifetime);

    runTest("21 - Get Pointer", testGetPointer);
    runTest("22 - Get Empty Pointer", testGetEmptyPointer);
    runTest("23 - Bool True", testBoolTrue);
    runTest("24 - Bool False", testBoolFalse);
    runTest("25 - Dereference Read", testDereferenceRead);
    runTest("26 - Dereference Write", testDereferenceWrite);
    runTest("27 - Arrow Operator", testArrowOperator);
    runTest("28 - Shared Modification", testSharedModification);

    runTest("29 - Reset Without Argument", testResetWithoutArgument);
    runTest("30 - Reset With New Resource", testResetWithNewResource);
    runTest("31 - Reset Empty", testResetEmpty);
    runTest("32 - Reset Shared Resource", testResetSharedResource);
    runTest("33 - Swap", testSwap);
    runTest("34 - Swap With Empty", testSwapWithEmpty);

    runTest("35 - Nested Copy Assignment", testNestedCopyAssignment);

    std::cout << "\n================================\n";
    std::cout << "All 35 SharedPtr tests passed!\n";
    std::cout << "================================\n";

    return 0;
}
