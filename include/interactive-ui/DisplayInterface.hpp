#pragma once

#include <math/AABB.hpp>

#include "graphics/Font.hpp"
#include "graphics/Color.hpp"
#include "math/Vec2.hpp"
#include "util/ArrayView.hpp"
#include "storage/File.hpp"

using graphics::RGBA;
using graphics::HSV;

namespace colors = graphics::colors;

class ScreenManager;

class DisplayInterface
{
public:
    virtual ~DisplayInterface() = default;

    constexpr virtual Vec2u32 GetDimensions() const = 0;
    constexpr inline AABBi32 GetDimensionsAABB() const
    {
        return AABBi32{0, 0, static_cast<int32_t>(GetDimensions().x), static_cast<int32_t>(GetDimensions().y)};
    }

    virtual void UpdateDisplay() = 0;
    virtual void Power(bool power_on) = 0;
    virtual void SetBrightness(uint8_t contrast) = 0;
    virtual void ClearDisplay() = 0;
    virtual void InvertColors() = 0;

    virtual void DrawPixel(Vec2i32 pos, RGBA color) = 0;
    virtual void DrawPixel(int32_t x, int32_t y, RGBA color) = 0;
    virtual RGBA GetPixel(Vec2i32 pos) const = 0;
    virtual RGBA GetPixel(int32_t x, int32_t y) const = 0;
    
    virtual void DrawCharacter(Vec2i32 pos, char32_t c, const Font& font, Vec2i32 scale, RGBA color);
    //virtual void DrawCharacter(Vec2i32 pos, char32_t c, const FontGroup& font_group, Vec2i32 scale, RGBA color);
    virtual void DrawText(Vec2i32 pos, const char* text, const Font& font, Vec2i32 scale, RGBA color);
    virtual void DrawText(Vec2i32 pos, const char* text, const FontGroup& font_group, Vec2i32 scale, RGBA color);

    virtual void DrawHorizontalLine(Vec2i32 pos_begin, int32_t length, RGBA color);
    virtual void DrawHorizontalLineX1X2(int32_t x1, int32_t x2, int32_t y, RGBA color);
    virtual void DrawVerticalLine(Vec2i32 pos_begin, int32_t length, RGBA color);
    virtual void DrawVerticalLineY1Y2(int32_t y1, int32_t y2, int32_t x, RGBA color);
    virtual void DrawLine(Vec2i32 pos_begin, Vec2i32 pos_end, RGBA color);

    virtual void DrawPolygon(const Vec2i32* points, size_t pos_count, RGBA color);
    virtual void DrawPolygon(const ArrayView<Vec2i32>& points, RGBA color);

    virtual void DrawCircle(Vec2i32 center_pos, int32_t radius, RGBA color);
    virtual void DrawEllipse(Vec2i32 center_pos, Vec2i32 radius, RGBA color);

    virtual void DrawRectangle(Vec2i32 pos, Vec2i32 size, RGBA color);
    virtual void DrawRectangle(AABBi32 dimensions, RGBA color);
    virtual void DrawRectangle(int32_t x_0, int32_t y_0, int32_t len_x, int32_t len_y, RGBA color);

    virtual void DrawRoundedRectangle(Vec2i32 pos, Vec2i32 size, Vec2i32 radius, RGBA color);
    virtual void DrawRoundedRectangle(AABBi32 dimensions, Vec2i32 radius, RGBA color);

    virtual void FillPolygon(const ArrayView<Vec2i32>& points, RGBA color);
    virtual void FillPolygon(const Vec2i32* points, size_t pos_count, RGBA color);

    virtual void FillCircle(Vec2i32 center_pos, int32_t radius, RGBA color);
    virtual void FillEllipse(Vec2i32 center_pos, Vec2i32 radius, RGBA color);

    virtual void FillRectangle(Vec2i32 pos, Vec2i32 size, RGBA color);
    virtual void FillRectangle(AABBi32 dimensions, RGBA color);
    virtual void FillRectangle(int32_t x_0, int32_t y_0, int32_t len_x, int32_t len_y, RGBA color);

    virtual void DrawBitmapImage(Vec2i32 pos, Vec2i32 size, const ArrayView<RGBA>& image);
    virtual void DrawBitmapImage(Vec2i32 pos, const ArrayView2D<RGBA>& image);
    virtual void DrawBitmapImage(Vec2i32 pos, File* file);
};