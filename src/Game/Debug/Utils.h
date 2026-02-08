#pragma once

#include <sstream>

#include <Math/Matrix.h>
#include <Math/Vectors.h>

namespace iris::debug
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
}
