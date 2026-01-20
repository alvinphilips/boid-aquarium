#include "Arena.h"

#include <Core/Debug/Logger.h>

#include <cstring>

namespace iris::core::memory {
    ArenaAllocator::ArenaAllocator(const size_t reserve) : _offset(0), _capacity(reserve) {
        IRIS_CORE_INFO("Arena Allocator: Creating a new Arena with a capacity of {} bytes", _capacity);
        _base = new char[reserve];
    }

    ArenaAllocator::~ArenaAllocator() {
        IRIS_CORE_INFO("Arena Allocator: Deallocating all memory! {} bytes ({} used)", _capacity, _offset);
        delete[] _base;
    }

    void *ArenaAllocator::InternalPush(const size_t bytes, const size_t alignment) {
        // Try to allocate memory
        if (InternalPushNonZero(bytes, alignment) == nullptr) {
            return nullptr;
        }

        // Zero memory
        const size_t initial = _offset - bytes;
        memset(_base + initial, 0, bytes);
        return _base + initial;
    }

    void *ArenaAllocator::InternalPushNonZero(const size_t bytes, const size_t alignment) {
        const size_t misalignment = _offset & (alignment - 1);
        const size_t padding = (misalignment != 0) ? alignment - misalignment : 0;

        const size_t initial = _offset + padding;
        const size_t final = initial + bytes;
        if (final > _capacity) {
            IRIS_CORE_ERROR("Arena Allocator: Limit reached, cannot allocate any more memory!");
            return nullptr;
        }

        IRIS_CORE_INFO("Arena Allocator: Allocating {} bytes", bytes);
        _offset = final;
        return _base + initial;
    }

    void ArenaAllocator::Pop(const size_t bytes) {
        if (bytes > _offset) {
            IRIS_CORE_ERROR("Arena Allocator: Trying to free {} bytes when only {} are allocated!", bytes, _offset);
            _offset = 0;
            return;
        }
        _offset -= bytes;
    }

    size_t ArenaAllocator::GetPosition() const {
        IRIS_CORE_INFO("Arena Allocator: Current position is {}", _offset);
        return _offset;
    }

    /// Set Arena back to specified position
    void ArenaAllocator::SetPositionBack(const size_t position) {
        if (position > _capacity) {
            IRIS_CORE_ERROR("Arena Allocator: Trying to set position {} beyond our capacity of {}!", position, _capacity);
            return;
        }
        IRIS_CORE_INFO("Setting position back to {}", position);
        _offset = position;
    }

    void ArenaAllocator::Clear() {
        _offset = 0;
    }

    size_t ArenaAllocator::Size() const
    {
        return _capacity;
    }

    ArenaAllocator::TempArenaMarker ArenaAllocator::GetScopedMarker() {
        return TempArenaMarker {*this};
    }

    ArenaAllocator::TempArenaMarker::TempArenaMarker(ArenaAllocator &allocator)
            : _allocator(allocator), _offset(allocator._offset) {}

    ArenaAllocator::TempArenaMarker::~TempArenaMarker() {
        _allocator.SetPositionBack(_offset);
    }
}