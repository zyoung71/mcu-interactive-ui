#pragma once

#include "platform/platform_config.h"
#include <cstring>
#include <util/BitUtils.hpp>
#include <math/Vec2.hpp>

template<uint32_t width, uint32_t height, uint32_t color_space_bits>
class FrameBuffer
{
public:
    constexpr static size_t buffer_size = (width * height * color_space_bits + 7) / 8;

private:
    uint8_t* buffer;

    static_assert(buffer_size < MCU_MEM_SIZE);

public:
    FrameBuffer()
    {
        buffer = new uint8_t[buffer_size];
        memset(buffer, 0, buffer_size);
    }
    ~FrameBuffer()
    {
        delete[] buffer;
    }

    uint_bits_t<color_space_bits> GetPixel(Vec2i32 pos) const
    {
        return GetPixel(pos.x, pos.y);
    }

    uint_bits_t<color_space_bits> GetPixel(int32_t x, int32_t y) const
    {
        if (x >= width || x < 0 || y >= height || y < 0)
            return 0;

        size_t pix_idx = y * width + x;
        size_t bit_idx = pix_idx * color_space_bits;
        size_t byte_idx = bit_idx / 8;

        if (color_space_bits < 8)
        {
            size_t bit_off = bit_idx % 8;
            uint8_t shift = 8 - color_space_bits - bit_off;
            uint8_t mask = (1U << color_space_bits) - 1;

            return (buffer[byte_idx] >> shift) & mask;
        }

        uint_bits_t<color_space_bits> color;
        size_t byte_count = color_space_bits / 8;
        for (size_t i = 0; i < byte_count; i++)
            color = (color << 8) | buffer[byte_idx + i];

        return color;
    }

    void SetPixel(Vec2i32 pos, uint_bits_t<color_space_bits> color)
    {
        SetPixel(pos.x, pos.y, color);
    }

    void SetPixel(int32_t x, int32_t y, uint_bits_t<color_space_bits> color)
    {
        if (x >= width || x < 0 || y >= height || y < 0)
            return;

        size_t pix_idx = y * width + x;
        size_t bit_idx = pix_idx * color_space_bits;
        size_t byte_idx = bit_idx / 8;

        if (color_space_bits < 8)
        {
            size_t bit_off = bit_idx % 8;
            uint8_t shift = 8 - color_space_bits - bit_off;
            uint8_t mask = ((1U << color_space_bits) - 1) << shift;

            buffer[byte_idx] = (buffer[byte_idx] & ~mask) | ((color << shift) & mask);
        }
        else
        {
            size_t byte_count = color_space_bits / 8;
            for (size_t i = 0; i < byte_count; i++)
                buffer[byte_idx + i] = (color >> (8 * (byte_count - 1 - i))) & 0xFF;
        }
    }

    void Clear()
    {
        memset(buffer, 0, buffer_size);
    }

    inline uint8_t* GetBuffer()
    {
        return buffer;
    }
    inline const uint8_t* GetBuffer() const
    {
        return buffer;
    }

    consteval static inline uint32_t GetWidth()
    {
        return width;
    }
    consteval static inline uint32_t GetHeight()
    {
        return height;
    }
    consteval static inline uint32_t GetColorSpaceBits()
    {
        return color_space_bits;
    }
};