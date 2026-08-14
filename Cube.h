#pragma once
#include <array>
#include <SDL3/SDL.h>
#include "SoftRender.h"
#include "Matrix_3D.h"

class Cube 
{
public:
    Cube()
    {
        Init();
    }

    void SetColor(int r, int g, int b)
    {
        uint32_t colour =  HexFromValue(r,g,b);
        this->colour = colour;
    }

    void Draw(const SGL::Mat4 &finalMatrix) 
    {
        std::array<SGL::Vec2, 8> screenVerts = ConvertToScreen(finalMatrix, WIDTH, HEIGHT);
        DrawLine(screenVerts[0], screenVerts[1], colour);
        DrawLine(screenVerts[1], screenVerts[2], colour);
        DrawLine(screenVerts[2], screenVerts[3], colour);
        DrawLine(screenVerts[3], screenVerts[0], colour);

        DrawLine(screenVerts[4], screenVerts[5], colour);
        DrawLine(screenVerts[5], screenVerts[6], colour);
        DrawLine(screenVerts[6], screenVerts[7], colour);
        DrawLine(screenVerts[7], screenVerts[4], colour);

        DrawLine(screenVerts[0], screenVerts[4], colour);
        DrawLine(screenVerts[1], screenVerts[5], colour);
        DrawLine(screenVerts[2], screenVerts[6], colour);
        DrawLine(screenVerts[3], screenVerts[7], colour);
    }

private:
    std::array<SGL::Vec4, 8> ToClipSpace(const SGL::Mat4 &finalMatrix)
    {
        std::array<SGL::Vec4, 8> transformed;
        for (int i = 0; i < 8; i++)
        {
            transformed[i] = finalMatrix * SGL::Vec4(verts[i], 1);
        }
        return transformed;
    }

    std::array<SGL::Vec3, 8> PerspectiveDivide(const SGL::Mat4 &finalMatrix)
    {
        std::array<SGL::Vec4, 8> clipSpace = ToClipSpace(finalMatrix);

        std::array<SGL::Vec3, 8> ndc;

        for (int i = 0; i < 8; i++)
        {
            ndc[i] = clipSpace[i].PerspectiveDivide();
        }

        return ndc;
    }

    std::array<SGL::Vec2, 8> ConvertToScreen(const SGL::Mat4 &finalMatrix, int width, int height)
    {
        std::array<SGL::Vec3, 8> ndc = PerspectiveDivide(finalMatrix);

        std::array<SGL::Vec2, 8> screenSpace;

        for (int i = 0; i < 8; i++)
        {
            screenSpace[i] = ndc[i].ToScreen(width, height);
        }

        return screenSpace;
    }

private:
    void Init()
    {
        verts[0] = SGL::Vec3(-0.5, -0.5, -0.5);
        verts[1] = SGL::Vec3(0.5, -0.5, -0.5);
        verts[2] = SGL::Vec3(0.5, 0.5, -0.5);
        verts[3] = SGL::Vec3(-0.5, 0.5, -0.5);
        verts[4] = SGL::Vec3(-0.5, -0.5, 0.5);
        verts[5] = SGL::Vec3(0.5, -0.5, 0.5);
        verts[6] = SGL::Vec3(0.5, 0.5, 0.5);
        verts[7] = SGL::Vec3(-0.5, 0.5, 0.5);
        colour = 0XFF0000;
    }
    u_int32_t colour;
    SGL::Vec3 verts[8];
};

class Model : public Cube
{
public:
    Model() : Cube()
    {
    }

    SGL::Transform transform;
};