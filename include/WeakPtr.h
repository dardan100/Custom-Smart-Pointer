#pragma once
#include "SharedPtr.h"

template <typename T>
class WeakPtr
{
private:
    T *m_ptr;
    ControlBlock *m_control;

    void releaseWeakOwnership() noexcept
    {
        if (m_control != nullptr)
        {
            --m_control->weakCount;

            if (m_control->strongCount == 0 && m_control->weakCount == 0)
            {
                delete m_control;
            }
        }

        m_ptr = nullptr;
        m_control = nullptr;
    }

public:
    WeakPtr() noexcept : m_ptr(nullptr), m_control{nullptr} {};

    WeakPtr(const SharedPtr<T> &other) noexcept
        : m_ptr(other.m_ptr), m_control(other.m_control)
    {
        if (m_control != nullptr)
        {
            ++m_control->weakCount;
        }
    }

    WeakPtr(const WeakPtr &other) noexcept
        : m_ptr(other.m_ptr), m_control(other.m_control)
    {
        if (m_control != nullptr)
        {
            ++m_control->weakCount;
        }
    }

    ~WeakPtr()
    {
        releaseWeakOwnership();
    }

    WeakPtr &operator=(const WeakPtr &other) noexcept
    {
        if (this != &other)
        {
            releaseWeakOwnership();

            m_ptr = other.m_ptr;
            m_control = other.m_control;

            if (m_control != nullptr)
            {
                m_control->weakCount++;
            }
        }
        return *this;
    }

    WeakPtr(WeakPtr &&other) noexcept : m_ptr(other.m_ptr), m_control(other.m_control)
    {
        other.m_ptr = nullptr;
        other.m_control = nullptr;
    }

    WeakPtr &operator=(WeakPtr &&other) noexcept
    {
        if (this != &other)
        {
            releaseWeakOwnership();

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

    bool expired() const noexcept
    {
        return use_count() == 0;
    }

    SharedPtr<T> lock() const noexcept
    {
        if (expired())
        {
            return SharedPtr<T>();
        }

        SharedPtr<T> result;
        result.m_ptr = m_ptr;
        result.m_control = m_control;
        ++m_control->strongCount;

        return result;
    }

    void reset() noexcept
    {
        releaseWeakOwnership();
    }

    void swap(WeakPtr &other) noexcept
    {
        std::swap(m_ptr, other.m_ptr);
        std::swap(m_control, other.m_control);
    }

    WeakPtr &operator=(const SharedPtr<T> &other) noexcept
    {
        WeakPtr<T> temp(other);
        swap(temp);

        return *this;
    }
};
