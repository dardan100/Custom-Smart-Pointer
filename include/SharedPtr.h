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
    std::size_t use_count() const noexcept
    {
        if (m_control == nullptr)
            return 0;
        else
            return m_control->strongCount;
    }

    ~SharedPtr()
    {
        if (m_control == nullptr)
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
    }
    SharedPtr(const SharedPtr &) = delete;
    SharedPtr &operator=(const SharedPtr &) = delete;
};
