#pragma once

#ifndef IRIS_CORE_TIME_H
#define IRIS_CORE_TIME_H

namespace iris::core
{
    /// Collect time (matches API provided delta time to prevent accidental drift)
    struct Time
    {
        inline static float elapsed;
        inline static float delta;

        static constexpr void Update(const float dt)
        {
            elapsed += dt;
            delta = dt;
        }
    };
}

#endif
