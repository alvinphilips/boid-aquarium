#pragma once

#include <cstddef>

namespace iris::memory {
    constexpr size_t KILOBYTES(const size_t kb) { return kb * 1024; }
    constexpr size_t MEGABYTES(const size_t mb) { return KILOBYTES(mb) * 1024; }
    constexpr size_t GIGABYTES(const size_t gb) { return MEGABYTES(gb) * 1024; }
}

#include "Span.h" // Span
#include "Arena.h" // ArenaAllocator
#include "Pool.h" // PoolAllocator
