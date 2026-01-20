#pragma once

#ifndef IRIS_CORE_MEMORY_SPAN_H
#define IRIS_CORE_MEMORY_SPAN_H

#include <cassert>

#include "Core/Core.h"

namespace iris::core::memory
{
    inline constexpr size_t dynamic_extent = -1;

    /// Simple, C++17 Span for contiguous memory access
    /// Based on https://en.cppreference.com/w/cpp/container/span.html
    template <typename T, size_t Extent = dynamic_extent>
    class Span
    {
    public:
        using iterator = T*;
        using const_iterator = const T*;

        constexpr Span() : _data{nullptr}, _size{0}
        {
            static_assert(Extent == dynamic_extent || Extent == 0, "Extent must be dynamic_extent or zero");
        }

        explicit constexpr Span(T* data, const size_t size) : _data{data}, _size{size}
        {
            if constexpr (Extent != dynamic_extent)
            {
                IRIS_ASSERT(size == Extent, "Extent must be dynamic_extent or identical to size");
            }
        }

        template <size_t N, typename = std::enable_if_t<Extent == dynamic_extent || N == Extent>>
        explicit constexpr Span(T (&arr)[N]) : _data{arr}, _size{N} {}

        constexpr iterator begin() noexcept { return _data; }
        constexpr const_iterator begin() const noexcept { return _data; }

        constexpr iterator end() noexcept { return _data + _size; }
        constexpr const_iterator end() const noexcept { return _data + _size; }

        constexpr const_iterator cbegin() const noexcept { return _data; }
        constexpr const_iterator cend() const noexcept { return _data + _size; }

        constexpr T& Front() { return *_data; }
        constexpr const T& Front() const { return *_data; }

        constexpr T& Back() { return *(_data + _size - 1); }
        constexpr const T& Back() const { return *(_data + _size - 1); }

        [[nodiscard]] constexpr T* Data() noexcept { return _data; }
        [[nodiscard]] constexpr const T* Data() const noexcept { return _data; }

        constexpr T& operator[](const size_t index) { return *(_data + index); }
        constexpr const T& operator[](const size_t index) const { return *(_data + index); }

        constexpr T GetWithDefault(const size_t index, const T val) const
        {
            if (index >= _size)
            {
                return val;
            }
            return *(_data + index);
        }

        constexpr Span<const T, Extent> ReadOnly() const noexcept
        {
            // NOTE: This static_cast isn't strictly necessary, but serves to communicate intent
            return Span<const T, Extent>{static_cast<const T*>(_data), _size};
        }

        [[nodiscard]] constexpr Span<T> Subspan(size_t offset, const size_t count = dynamic_extent) const
        {
            auto subspan_size = count == dynamic_extent ? _size - offset : count;
            return Span<T>{_data + offset, subspan_size};
        }

        [[nodiscard]] constexpr bool Empty() const noexcept { return _size == 0; }
        [[nodiscard]] constexpr size_t Size() const noexcept { return _size; }

        static constexpr Span<const T, Extent> EmptySpan() noexcept { return Span<const T, Extent>{}; }
    private:
        T* _data;
        size_t _size;
    };

    template <typename T, size_t Extent = dynamic_extent>
    using ReadOnlySpan = Span<const T, Extent>;

    template <typename T, typename Container>
    static constexpr Span<T> GetSpan(Container&& container)
    {
        return Span<T>{container.data(), container.size()};
    }

    template <typename T, typename Container>
    static constexpr ReadOnlySpan<T> GetReadOnlySpan(Container&& container)
    {
        return ReadOnlySpan<T>{container.data(), container.size()};
    }
}

#endif
