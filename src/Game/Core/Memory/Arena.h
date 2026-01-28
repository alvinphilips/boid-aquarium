#pragma once

#ifndef IRIS_CORE_MEMORY_ARENA_H
#define IRIS_CORE_MEMORY_ARENA_H

#include <cstddef>

#include "Span.h"

namespace iris::core::memory {
    class ArenaAllocator {
        class TempArenaMarker {
            ArenaAllocator& _allocator;
            size_t _offset;
            explicit TempArenaMarker(ArenaAllocator& allocator);
        public:
            TempArenaMarker(const TempArenaMarker&) = delete;
            TempArenaMarker& operator=(const TempArenaMarker&) = delete;
            ~TempArenaMarker();

            friend class ArenaAllocator;
        };

        void* InternalPush(size_t bytes, size_t alignment = 1);
        void* InternalPushNonZero(size_t bytes, size_t alignment = 1);

    public:
        explicit ArenaAllocator(size_t reserve);
        ~ArenaAllocator();

        template <typename T>
        [[nodiscard]] Span<T> PushArray(size_t count);

        template <typename T>
        [[nodiscard]] Span<T> PushArrayNonZero(size_t count);

        template <typename T>
        [[nodiscard]] T* Push();

        template <typename T>
        [[nodiscard]] T* PushNonZero();

        void Pop(size_t bytes);

        [[nodiscard]] size_t GetPosition() const;

        void SetPositionBack(size_t position);

        void Clear();

        [[nodiscard]] size_t Size() const;

        [[nodiscard]] TempArenaMarker GetScopedMarker();

    private:
        char* _base;
        size_t _offset;
        const size_t _capacity;
    };

    #pragma region Template Implementations
    template<typename T>
    Span<T> ArenaAllocator::PushArray(const size_t count) {
        return Span<T>(static_cast<T*>(InternalPush(sizeof(T) * count, alignof(T))), count);
    }

    template<typename T>
    Span<T> ArenaAllocator::PushArrayNonZero(const size_t count) {
        return Span<T>(static_cast<T*>(InternalPushNonZero(sizeof(T) * count, alignof(T))), count);
    }

    template<typename T>
    T* ArenaAllocator::Push() {
        return PushArray<T>(1).Data();
    }

    template<typename T>
    T* ArenaAllocator::PushNonZero() {
        return PushArrayNonZero<T>(1).Data();
    }
    #pragma endregion
}

#endif