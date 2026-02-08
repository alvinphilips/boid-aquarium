#include "AllocDebug.h"

#include <cstdio>

#include <Memory/Arena.h>

namespace iris::debug {
    void AllocDebug::StoreStats()
    {
        const auto percent_used = static_cast<float>(_alloc->GetPosition()) / static_cast<float>(_alloc->Size()) * 100;

        snprintf(buffer, AllocatorDebugBufferSize, "%s Allocator: %zu out out %zu in use (%.2f%%)",
                 _name, _alloc->GetPosition(), _alloc->Size(), percent_used);
    }

    const char *AllocDebug::GetPrintStr() const {
        return buffer;
    }
}