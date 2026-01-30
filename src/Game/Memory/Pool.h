#pragma once

#include <cstddef>

namespace iris::memory {
    template <typename T>
    class PoolAllocator {
        using stored_type = T;
        T* _data;
        size_t _capacity;
    public:
        explicit PoolAllocator(const size_t capacity) : _capacity(capacity) {
            _data = new T[capacity];
        }
        ~PoolAllocator() {
            delete[] _data;
        }
    };
}
