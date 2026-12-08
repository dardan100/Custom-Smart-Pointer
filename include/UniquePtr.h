#pragma once

#include <iostream>

template <typename T>
class UniquePtr
{
private:
    T *m_ptr;

public:
    // Deafult Constructor
    UniquePtr() : m_ptr(nullptr)
    {
        std::cout << "Empty UniquePtr created" << std::endl;
    }

    explicit UniquePtr(T *p) : m_ptr(p)
    {
        std::cout << "UniquePtr acquired ownership" << std::endl;
    }

    // Move contruction
    UniquePtr(UniquePtr &&other) noexcept
    {
        m_ptr = other.m_ptr;
        other.m_ptr = nullptr;

        std::cout << "ownership is moved" << std::endl;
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

    ~UniquePtr()
    {
        delete m_ptr;
        std::cout << "UniquePtr destroyed" << std::endl;
    }

    // Disable Copy Constructor
    UniquePtr(const UniquePtr &) = delete;
    UniquePtr &operator=(const UniquePtr &) = delete;
};
