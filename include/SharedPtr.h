#pragma once
#include "ControlBlock.h"
#include <utility>
#include <cstddef>
#include <string>
#include <iostream>

template <typename T>
class WeakPtr;
template <typename T>

class SharedPtr
{
private:
    T *m_ptr;
    ControlBlock *m_control;
    void releaseOwnership() noexcept
    {
        if (m_control == nullptr)
            return;

        --m_control->strongCount;

        if (m_control->strongCount == 0)
        {
            ++m_control->weakCount;

            delete m_ptr;

            --m_control->weakCount;

            if (m_control->weakCount == 0)
            {
                delete m_control;
            }
        }

        m_ptr = nullptr;
        m_control = nullptr;
    }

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

    // Get Operator
    T *get() const noexcept
    {
        return m_ptr;
    }

    // Bool Operator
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

    std::size_t use_count() const noexcept
    {
        if (m_control == nullptr)
            return 0;
        else
            return m_control->strongCount;
    }

    void reset(T *ptr = nullptr)
    {
        if (ptr == m_ptr)
            return;

        SharedPtr<T> temp(ptr);
        temp = ptr;
    }

    void swap(SharedPtr &other) noexcept
    {
        // T *temp;
        // temp = m_ptr;
        // m_ptr = other.m_ptr;
        // other.m_ptr = temp;

        // ControlBlock *tempControl = m_control;
        // m_control = other.m_control;
        // other.m_control = tempControl;

        std::swap(m_ptr, other.m_ptr);
        std::swap(m_control, other.m_control);
    }

    ~SharedPtr()
    {
        releaseOwnership();
    }

    friend class WeakPtr<T>;

    // not allowing copy constructor
    //  SharedPtr(const SharedPtr &) = delete;
    // SharedPtr &operator=(const SharedPtr &) = delete;
};

template <typename T, typename... Args>
SharedPtr<T> makeShared(Args &&...args)
{
    T *ptr = new T(std::forward<Args>(args)...);

    SharedPtr<T> result(ptr);

    return result;
}
