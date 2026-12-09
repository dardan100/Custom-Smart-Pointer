#pragma once

#include <utility>

template <typename T>
class UniquePtr
{
private:
    T *m_ptr;

public:
    // Default Constructor
    UniquePtr() noexcept
        : m_ptr(nullptr)
    {
    }

    // Parameterized Constructor
    explicit UniquePtr(T *p) noexcept
        : m_ptr(p)
    {
    }

    // Copy Constructor - Deleted
    UniquePtr(const UniquePtr &) = delete;

    // Copy Assignment - Deleted
    UniquePtr &operator=(const UniquePtr &) = delete;

    // Move Constructor
    UniquePtr(UniquePtr &&other) noexcept
        : m_ptr(other.m_ptr)
    {
        other.m_ptr = nullptr;
    }

    // Move Assignment
    UniquePtr &operator=(UniquePtr &&other) noexcept
    {
        if (this != &other)
        {
            delete m_ptr;

            m_ptr = other.m_ptr;

            other.m_ptr = nullptr;
        }

        return *this;
    }

    // Destructor
    ~UniquePtr()
    {
        delete m_ptr;
    }

    // Get
    T *get() const noexcept
    {
        return m_ptr;
    }

    // Boolean Conversion
    explicit operator bool() const noexcept
    {
        return m_ptr != nullptr;
    }

    // Dereference Operator
    T &operator*() const noexcept
    {
        return *m_ptr;
    }

    // Arrow Operator
    T *operator->() const noexcept
    {
        return m_ptr;
    }

    // Release
    T *release() noexcept
    {
        T *temp = m_ptr;

        m_ptr = nullptr;

        return temp;
    }

    // Reset
    void reset(T *p = nullptr) noexcept
    {
        if (m_ptr != p)
        {
            T *oldPtr = m_ptr;

            m_ptr = p;

            delete oldPtr;
        }
    }
};

// Factory Function
template <typename T, typename... Args>
UniquePtr<T> makeUnique(Args &&...args)
{
    T *ptr = new T(std::forward<Args>(args)...);

    UniquePtr<T> result(ptr);

    return result;
}
