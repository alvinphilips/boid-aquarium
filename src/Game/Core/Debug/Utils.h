//
// Created by alvin on 2025-12-29.
//

#ifndef UBITORCONTESTAPI_UTILS_H
#define UBITORCONTESTAPI_UTILS_H
#include <sstream>

#include "app.h"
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
    };
}

#endif //UBITORCONTESTAPI_UTILS_H