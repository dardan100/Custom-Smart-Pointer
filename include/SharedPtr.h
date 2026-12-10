#pragma once
#include "ControlBlock.h"
#include <utility>
#include <cstddef>

template <typename T>
class SharedPtr
{
private:
    T *m_ptr;
    ControlBlock *m_control;
    void releaseOwnership() noexcept
    {
        if (m_ptr == nullptr)
            return;

        --m_control->strongCount;

        if (m_control->strongCount == 0)
        {
            delete m_ptr;
            m_ptr = nullptr;

            if (m_control->weakCount == 0)
            {
                delete m_control;
                m_control = nullptr;
            }
        }
    };

public:
    SharedPtr() noexcept : m_ptr(nullptr), m_control{nullptr} {};

    explicit SharedPtr(T *ptr)
        : m_ptr(ptr), m_control(nullptr)
    {
        if (ptr != nullptr)
        {
            try
            {
                m_control = new ControlBlock();
            }
            catch (...)
            {
                delete m_ptr;
                throw;
            }
        }
    }
    // Copy Constructor
    SharedPtr(const SharedPtr &other) noexcept : m_ptr(other.m_ptr), m_control(other.m_control)
    {
        if (m_control != nullptr)
        {
            m_control->strongCount++;
        }
    }

    // Copy Assigment
    SharedPtr &operator=(const SharedPtr &other) noexcept
    {

        if (this != &other)
        {
            releaseOwnership();

            m_ptr = other.m_ptr;
            m_control = other.m_control;

            if (m_control != nullptr)
            {
                m_control->strongCount++;
            }
        }

        return *this;
    }

    // Move Constructor
    SharedPtr(SharedPtr &&other) noexcept : m_ptr(other.m_ptr), m_control(other.m_control)
    {
        other.m_ptr = nullptr;
        other.m_control = nullptr;
    }

    // Move Assigment Operator
    SharedPtr &operator=(SharedPtr &&other) noexcept
    {
        if (this != &other)
        {
            releaseOwnership();

            m_ptr = other.m_ptr;
            m_control = other.m_control;

            other.m_ptr = nullptr;
            other.m_control = nullptr;
        }

        return *this;
    }

    std::size_t use_count() const noexcept
    {
        if (m_control == nullptr)
            return 0;
        else
            return m_control->strongCount;
    }

    ~SharedPtr()
    {
        releaseOwnership();
    }

    // not allowing copy constructor
    //  SharedPtr(const SharedPtr &) = delete;
    // SharedPtr &operator=(const SharedPtr &) = delete;
};
