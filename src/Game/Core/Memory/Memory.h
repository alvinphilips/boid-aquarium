#pragma once

#ifndef IRIS_CORE_MEMORY_H
#define IRIS_CORE_MEMORY_H

#include <cstddef>

namespace iris::core::memory {
    constexpr size_t KILOBYTES(const size_t kb) { return kb * 1024; }
    constexpr size_t MEGABYTES(const size_t mb) { return KILOBYTES(mb) * 1024; }
    constexpr size_t GIGABYTES(const size_t gb) { return MEGABYTES(gb) * 1024; }
}

#include "Arena.h" // ArenaAllocator
#include "Pool.h" // PoolAllocator

#endif