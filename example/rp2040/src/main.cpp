#include <pico/stdio.h>

#include <interactive-ui/ScreenManager.hpp>
#include <interactive-ui/FrameBuffer.hpp>
#include <interactive-ui/components/TextComponent.hpp>
#include <interactive-ui/components/FunctionComponent.hpp>

// mock SSD1306 display
static constexpr Vec2i32 screen_dimensions_1 = Vec2i32(128, 64);

// mock ST7789 display
static constexpr Vec2i32 screen_dimensions_2 = Vec2i32(240, 320);

int main()
{
    stdio_init_all();

    DisplayInterface* display; // The HAL for the actual display screen is implemented by the user externally.
    ScreenManager manager(display);

    // Optional framebuffers per display. Only use if your screen does not support reading pixels.
    FrameBuffer<128, 64, 1> s1_fb;
    FrameBuffer<240, 320, 16> s2_fb;

    Screen menu(&manager, screen_dimensions_1);

    TextComponent text1(&manager, Vec2i32{20, 20}, "Hello", nullptr, 1, &menu);

    TextBoxComponent text2(&manager, Vec2i32{0, 0}, Vec2i32{31, 15}, "TEXT", nullptr, 1, &menu);

    FunctionComponent sine_wave(&manager, Vec2i32{32, 32}, Vec2i32{64, 32}, std::sin, 99, &menu);

    sine_wave.SetThickness(5);
    sine_wave.AutoFit();
    
    text1.AddComponentTable(&menu, nullptr, nullptr, &text2, nullptr);
    text2.AddComponentTable(&menu, nullptr, nullptr, nullptr, &text1);

    manager.PushScreen(&menu);

    while (1)
    {
        manager.Update();
    }

    return 0;
}