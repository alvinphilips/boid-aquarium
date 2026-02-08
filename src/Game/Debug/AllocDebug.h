#pragma once

#include <cstddef>

namespace iris::memory {
    struct ArenaAllocator;
}

namespace iris::debug {
    /// Allows an easy way to preview allocator stats. Observer only.
    class AllocDebug
    {
    public:
        AllocDebug(memory::ArenaAllocator* alloc, const char* name) : _alloc(alloc), _name(name) {}
        void StoreStats();
        [[nodiscard]] const char* GetPrintStr() const;

    private:
        static constexpr size_t AllocatorDebugBufferSize = 100;
        memory::ArenaAllocator* _alloc;
        const char* _name;
        char buffer[AllocatorDebugBufferSize] = {};
    };
}