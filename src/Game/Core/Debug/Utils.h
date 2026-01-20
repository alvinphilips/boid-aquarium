#pragma once

#ifndef IRIS_CORE_DEBUG_UTILS_H
#define IRIS_CORE_DEBUG_UTILS_H

#include <sstream>

#include "Core/Math/Matrix.h"
#include "Core/Math/Vectors.h"

namespace iris::core::debug
{
    struct Utils
    {
        template <typename T, size_t N>
        static std::string ToString(const math::Vector<T, N> v)
        {
            std::stringstream ss;
            ss << "{ ";
            for (size_t i = 0; i < N; i++)
            {
                ss << v.data[i];

                if (i != N - 1)
                {
                    ss << ", ";
                }
            }
            ss << " }";

            return ss.str();
        }

        template <size_t R, size_t C>
        static std::string ToString(const math::Matrix<R, C> m)
        {
            std::stringstream ss;
            ss << "[ ";
            for (size_t r = 0; r < R; r++)
            {
                for (size_t c = 0; c < C; c++)
                {
                    ss << m(r, c);
                    if (c != C - 1)
                    {
                        ss << ", ";
                    }
                }
                ss << '\n';
            }
            ss << "]";

            return ss.str();
        }
    };

    /// Allows an easy way to preview allocator stats. Observer only.
    class AllocDebug
    {
    public:
        AllocDebug(memory::ArenaAllocator* alloc, const char* name) : alloc(alloc), name(name) {}
        void StoreStats()
        {
            const auto percent_used = static_cast<float>(alloc->GetPosition()) / static_cast<float>(alloc->Size()) * 100;

            sprintf_s(buffer, AllocatorDebugBufferSize, "%s Allocator: %llu out out %llu in use (%.2f%%)",
                name, alloc->GetPosition(), alloc->Size(), percent_used);
        }

        [[nodiscard]] const char* GetPrintStr() const
        {
            return buffer;
        }

    private:
        static constexpr size_t AllocatorDebugBufferSize = 100;
        memory::ArenaAllocator* alloc;
        const char* name;
        char buffer[AllocatorDebugBufferSize] = {};
    };
}

#endif
