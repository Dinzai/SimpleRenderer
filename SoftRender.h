
#pragma once
#include "Matrix_3D.h"

#define WIDTH 320
#define HEIGHT 200

class Object
{
public:
    virtual void Draw(const SGL::Mat4& finalMatrix) = 0;

};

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
    if(x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
    {
        framebuffer[y * WIDTH + x] = colour;
    }
    return;
}

inline void DrawLine(const SGL::Vec2 &lhs, const SGL::Vec2 &rhs)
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
        PutPixel(x, y, 0xFF0000);
        x += stepX;
        y += stepY;
    }
}



