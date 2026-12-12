#include "../include/SharedPtr.h"
#include "../include/WeakPtr.h"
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
// PHASE 01 - CONSTRUCTORS
// ========================================

// Test 01
void testDefaultConstructor()
{
    WeakPtr<int> weak;

    assert(weak.use_count() == 0);
    assert(weak.expired());
}

// Test 02
void testConstructorFromSharedPtr()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> weak(shared);

    assert(shared.use_count() == 1);
    assert(weak.use_count() == 1);
    assert(!weak.expired());
}

// Test 03
void testConstructorFromEmptySharedPtr()
{
    SharedPtr<int> shared;

    WeakPtr<int> weak(shared);

    assert(shared.use_count() == 0);
    assert(weak.use_count() == 0);
    assert(weak.expired());
}

// Test 04
void testNoStrongCountIncrease()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> a(shared);
    WeakPtr<int> b(shared);
    WeakPtr<int> c(shared);

    assert(shared.use_count() == 1);

    assert(a.use_count() == 1);
    assert(b.use_count() == 1);
    assert(c.use_count() == 1);
}

// ========================================
// PHASE 02 - COPY SEMANTICS
// ========================================

// Test 05
void testCopyConstructor()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> a(shared);
    WeakPtr<int> b(a);

    assert(shared.use_count() == 1);
    assert(a.use_count() == 1);
    assert(b.use_count() == 1);

    assert(!a.expired());
    assert(!b.expired());
}

// Test 06
void testCopyAssignment()
{
    SharedPtr<int> x(new int(100));
    SharedPtr<int> y(new int(200));

    WeakPtr<int> a(x);
    WeakPtr<int> b(y);

    b = a;

    assert(x.use_count() == 1);
    assert(y.use_count() == 1);

    SharedPtr<int> locked = b.lock();

    assert(locked.get() == x.get());
    assert(*locked == 100);
    assert(x.use_count() == 2);
}

// Test 07
void testCopyEmpty()
{
    WeakPtr<int> a;
    WeakPtr<int> b(a);

    assert(a.expired());
    assert(b.expired());

    assert(a.use_count() == 0);
    assert(b.use_count() == 0);
}

// Test 08
void testSelfCopyAssignment()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> weak(shared);

    WeakPtr<int> &ref = weak;
    weak = ref;

    assert(!weak.expired());
    assert(weak.use_count() == 1);

    SharedPtr<int> locked = weak.lock();

    assert(locked.get() == shared.get());
}

// ========================================
// PHASE 03 - MOVE SEMANTICS
// ========================================

// Test 09
void testMoveConstructor()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> a(shared);
    WeakPtr<int> b(std::move(a));

    assert(a.expired());
    assert(a.use_count() == 0);

    assert(!b.expired());
    assert(b.use_count() == 1);

    assert(shared.use_count() == 1);
}

// Test 10
void testMoveAssignment()
{
    SharedPtr<int> x(new int(100));
    SharedPtr<int> y(new int(200));

    WeakPtr<int> a(x);
    WeakPtr<int> b(y);

    b = std::move(a);

    assert(a.expired());
    assert(a.use_count() == 0);

    assert(!b.expired());
    assert(b.use_count() == 1);

    SharedPtr<int> locked = b.lock();

    assert(locked.get() == x.get());
    assert(*locked == 100);
}

// Test 11
void testMoveEmpty()
{
    WeakPtr<int> a;
    WeakPtr<int> b(std::move(a));

    assert(a.expired());
    assert(b.expired());

    assert(a.use_count() == 0);
    assert(b.use_count() == 0);
}

// Test 12
void testSelfMoveAssignment()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> weak(shared);

    WeakPtr<int> &ref = weak;
    weak = std::move(ref);

    assert(!weak.expired());
    assert(weak.use_count() == 1);

    SharedPtr<int> locked = weak.lock();

    assert(locked.get() == shared.get());
}

// ========================================
// PHASE 04 - EXPIRED
// ========================================

// Test 13
void testExpiredFalse()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> weak(shared);

    assert(!weak.expired());
}

// Test 14
void testExpiredTrue()
{
    resetCounters();

    SharedPtr<Resource> shared(new Resource(100));

    WeakPtr<Resource> weak(shared);

    assert(!weak.expired());

    shared.reset();

    assert(weak.expired());
    assert(weak.use_count() == 0);

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// ========================================
// PHASE 05 - LOCK
// ========================================

// Test 15
void testLockValidResource()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> weak(shared);

    assert(shared.use_count() == 1);

    SharedPtr<int> locked = weak.lock();

    assert(locked);
    assert(locked.get() == shared.get());
    assert(*locked == 100);

    assert(shared.use_count() == 2);
    assert(locked.use_count() == 2);
    assert(weak.use_count() == 2);
}

// Test 16
void testLockExpiredResource()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> weak(shared);

    shared.reset();

    assert(weak.expired());

    SharedPtr<int> locked = weak.lock();

    assert(!locked);
    assert(locked.get() == nullptr);
    assert(locked.use_count() == 0);
}

// Test 17
void testLockEmptyWeakPtr()
{
    WeakPtr<int> weak;

    SharedPtr<int> locked = weak.lock();

    assert(!locked);
    assert(locked.use_count() == 0);
}

// Test 18
void testMultipleLocks()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> weak(shared);

    {
        SharedPtr<int> a = weak.lock();

        assert(shared.use_count() == 2);

        SharedPtr<int> b = weak.lock();

        assert(shared.use_count() == 3);

        SharedPtr<int> c = weak.lock();

        assert(shared.use_count() == 4);

        assert(a.get() == b.get());
        assert(b.get() == c.get());
    }

    assert(shared.use_count() == 1);
    assert(weak.use_count() == 1);
}

// Test 19
void testLockExtendsLifetime()
{
    resetCounters();

    SharedPtr<Resource> shared(new Resource(100));

    WeakPtr<Resource> weak(shared);

    SharedPtr<Resource> locked = weak.lock();

    assert(shared.use_count() == 2);

    shared.reset();

    assert(!weak.expired());
    assert(weak.use_count() == 1);
    assert(locked->getValue() == 100);

    assert(Resource::aliveCount == 1);
    assert(Resource::destroyedCount == 0);

    locked.reset();

    assert(weak.expired());
    assert(weak.use_count() == 0);

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);
}

// ========================================
// PHASE 06 - RESET AND SWAP
// ========================================

// Test 20
void testReset()
{
    SharedPtr<int> shared(new int(100));

    WeakPtr<int> weak(shared);

    weak.reset();

    assert(weak.expired());
    assert(weak.use_count() == 0);

    assert(shared.use_count() == 1);
    assert(*shared == 100);
}

// Test 21
void testResetExpired()
{
    resetCounters();

    SharedPtr<Resource> shared(new Resource(100));

    WeakPtr<Resource> weak(shared);

    shared.reset();

    assert(weak.expired());
    assert(Resource::destroyedCount == 1);

    weak.reset();

    assert(weak.expired());
    assert(weak.use_count() == 0);

    assert(Resource::destroyedCount == 1);
}

// Test 22
void testSwap()
{
    SharedPtr<int> x(new int(100));
    SharedPtr<int> y(new int(200));

    WeakPtr<int> a(x);
    WeakPtr<int> b(y);

    a.swap(b);

    SharedPtr<int> lockedA = a.lock();
    SharedPtr<int> lockedB = b.lock();

    assert(lockedA.get() == y.get());
    assert(lockedB.get() == x.get());

    assert(*lockedA == 200);
    assert(*lockedB == 100);

    assert(x.use_count() == 2);
    assert(y.use_count() == 2);
}

// ========================================
// PHASE 07 - LIFETIME MANAGEMENT
// ========================================

// Test 23
void testMultipleWeakObservers()
{
    resetCounters();

    SharedPtr<Resource> shared(new Resource(100));

    WeakPtr<Resource> a(shared);
    WeakPtr<Resource> b(shared);
    WeakPtr<Resource> c(shared);

    assert(shared.use_count() == 1);

    shared.reset();

    assert(a.expired());
    assert(b.expired());
    assert(c.expired());

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);

    a.reset();
    b.reset();

    assert(c.expired());
    assert(c.use_count() == 0);

    c.reset();

    assert(Resource::destroyedCount == 1);
}

// Test 24
void testWeakPtrOutlivesResource()
{
    resetCounters();

    WeakPtr<Resource> weak;

    {
        SharedPtr<Resource> shared(new Resource(100));

        weak = WeakPtr<Resource>(shared);

        assert(!weak.expired());
        assert(weak.use_count() == 1);
        assert(Resource::aliveCount == 1);
    }

    assert(weak.expired());
    assert(weak.use_count() == 0);

    assert(Resource::aliveCount == 0);
    assert(Resource::destroyedCount == 1);

    SharedPtr<Resource> locked = weak.lock();

    assert(!locked);

    weak.reset();
}

// ========================================
// PHASE 08 - CIRCULAR OWNERSHIP
// ========================================

class Company;

class Person
{
public:
    inline static int aliveCount = 0;

    SharedPtr<Company> company;

    Person()
    {
        ++aliveCount;
        std::cout << "Person created\n";
    }

    ~Person()
    {
        --aliveCount;
        std::cout << "Person destroyed\n";
    }
};

class Company
{
public:
    inline static int aliveCount = 0;

    WeakPtr<Person> person;

    Company()
    {
        ++aliveCount;
        std::cout << "Company created\n";
    }

    ~Company()
    {
        --aliveCount;
        std::cout << "Company destroyed\n";
    }
};

// Test 25
void testCircularOwnershipPrevention()
{
    assert(Person::aliveCount == 0);
    assert(Company::aliveCount == 0);

    {
        SharedPtr<Person> p(new Person());
        SharedPtr<Company> c(new Company());

        p->company = c;
        c->person = WeakPtr<Person>(p);

        assert(p.use_count() == 1);
        assert(c.use_count() == 2);

        assert(!c->person.expired());

        assert(Person::aliveCount == 1);
        assert(Company::aliveCount == 1);

        // Keep Company alive temporarily so its WeakPtr
        // is not destroyed during Person destruction.
        p.reset();

        assert(Person::aliveCount == 0);
        assert(Company::aliveCount == 1);
        assert(c->person.expired());
        assert(c.use_count() == 1);
    }

    assert(Person::aliveCount == 0);
    assert(Company::aliveCount == 0);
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
    runTest("02 - Constructor From SharedPtr", testConstructorFromSharedPtr);
    runTest("03 - Constructor From Empty SharedPtr", testConstructorFromEmptySharedPtr);
    runTest("04 - No Strong Count Increase", testNoStrongCountIncrease);

    runTest("05 - Copy Constructor", testCopyConstructor);
    runTest("06 - Copy Assignment", testCopyAssignment);
    runTest("07 - Copy Empty", testCopyEmpty);
    runTest("08 - Self Copy Assignment", testSelfCopyAssignment);

    runTest("09 - Move Constructor", testMoveConstructor);
    runTest("10 - Move Assignment", testMoveAssignment);
    runTest("11 - Move Empty", testMoveEmpty);
    runTest("12 - Self Move Assignment", testSelfMoveAssignment);

    runTest("13 - Expired False", testExpiredFalse);
    runTest("14 - Expired True", testExpiredTrue);

    runTest("15 - Lock Valid Resource", testLockValidResource);
    runTest("16 - Lock Expired Resource", testLockExpiredResource);
    runTest("17 - Lock Empty WeakPtr", testLockEmptyWeakPtr);
    runTest("18 - Multiple Locks", testMultipleLocks);
    runTest("19 - Lock Extends Lifetime", testLockExtendsLifetime);

    runTest("20 - Reset", testReset);
    runTest("21 - Reset Expired", testResetExpired);
    runTest("22 - Swap", testSwap);

    runTest("23 - Multiple Weak Observers", testMultipleWeakObservers);
    runTest("24 - WeakPtr Outlives Resource", testWeakPtrOutlivesResource);
    runTest("25 - Circular Ownership Prevention", testCircularOwnershipPrevention);

    std::cout << "\n================================\n";
    std::cout << "All 25 WeakPtr tests passed!\n";
    std::cout << "================================\n";

    return 0;
}
