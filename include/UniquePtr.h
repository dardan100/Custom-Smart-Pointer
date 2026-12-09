#pragma once

#include <iostream>
#include <utility>

template <typename T>
class UniquePtr
{
private:
    T *m_ptr;

public:
    // Deafult Constructor
    UniquePtr() noexcept : m_ptr(nullptr)
    {
    }

    explicit UniquePtr(T *p) noexcept : m_ptr(p)
    {
    }

    // Move contruction
    UniquePtr(UniquePtr &&other) noexcept
    {
        m_ptr = other.m_ptr;
        other.m_ptr = nullptr;
    }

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

    T *get() const noexcept
    {
        return m_ptr;
    }

    explicit operator bool() const noexcept
    {
        return m_ptr != nullptr;
    }

    T &operator*() const noexcept
    {
        return *m_ptr;
    }

    T *operator->() const noexcept
    {
        return m_ptr;
    }

    T *release() noexcept
    {
        T *temp = m_ptr;
        m_ptr = nullptr;

        return temp;
    }

    void reset(T *p = nullptr) noexcept
    {
        if (m_ptr != p)
        {
            T *oldPtr = m_ptr;

            m_ptr = p;

            delete oldPtr;
        }
    }

    ~UniquePtr()
    {
        delete m_ptr;
        std::cout << "UniquePtr destroyed" << std::endl;
    }

    // Disable Copy Constructor
    UniquePtr(const UniquePtr &) = delete;
    UniquePtr &operator=(const UniquePtr &) = delete;
};

template <typename T, typename... Args>
UniquePtr<T> makeUnique(Args &&...args)
{

    T *ptr = new T(std::forward<Args>(args)...);
    UniquePtr<T> result(ptr);
    return result;
}
