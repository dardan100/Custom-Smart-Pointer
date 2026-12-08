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

    ~UniquePtr()
    {
        delete m_ptr;
        std::cout << "UniquePtr destroyed" << std::endl;
    }
};
