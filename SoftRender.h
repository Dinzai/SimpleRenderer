
#pragma once
#include "Matrix_3D.h"
#include <memory>
#define WIDTH 320
#define HEIGHT 200

struct RGB
{
    double red;
    double green;
    double blue;
} typedef Color;

Color ColorFromHex(uint32_t hex)
{
    RGB color;
    color.red = ((hex >> 16) & 0xFF) / 255.0;
    color.green = ((hex >> 8) & 0xFF) / 255.0;
    color.blue = (hex & 0xFF) / 255.0;
    return color;
}

uint32_t HexFromValue(int r, int g, int b)
{
    return ((r & 0xFF) << 16) |
           ((g & 0xFF) << 8) |
           (b & 0xFF);
}

u_int32_t framebuffer[WIDTH * HEIGHT];

inline void Clear()
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        framebuffer[i] = 0x101010;
    }
}

inline void PutPixel(int x, int y, u_int32_t colour)
{
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
    {
        framebuffer[y * WIDTH + x] = colour;
    }
    return;
}

inline void DrawLine(const SGL::Vec2 &lhs, const SGL::Vec2 &rhs, u_int32_t colour)
{
    float dx = rhs.x - lhs.x;
    float dy = rhs.y - lhs.y;

    float mag = sqrt(dx * dx + dy * dy);

    float stepX = dx / mag;
    float stepY = dy / mag;

    float x = lhs.x;
    float y = lhs.y;

    for (int i = 0; i < mag; i++)
    {
        PutPixel(x, y, colour);
        x += stepX;
        y += stepY;
    }
}
