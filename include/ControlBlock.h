#pragma once
#include <cstddef>

struct ControlBlock
{
    std::size_t strongCount;
    std::size_t weakCount;

    ControlBlock() : strongCount(1), weakCount(0) {}
};
