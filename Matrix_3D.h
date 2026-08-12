#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Brett Rogers

// August 11, 2026

// Free use

// Simple Graphics Math Lib
namespace SGL
{

    constexpr float PI = 3.14159265358979323846f;

    inline float DegreesToRadians(float degrees)
    {
        return (PI / 180) * degrees;
    }

    class Vector2
    {
    public:
        Vector2() : x(0), y(0)
        {
        }

        Vector2(float x, float y) : x(x), y(y)
        {
        }

        float operator*(const Vector2 &lhs) const
        {
            return (x * lhs.x + y * lhs.y);
        }

        Vector2 operator*(float scalar) const
        {
            return {x * scalar, y * scalar};
        }

        Vector2 operator/(float scalar) const
        {
            return {x / scalar, y / scalar};
        }

        Vector2 operator+(const Vector2 &lhs) const
        {
            return {x + lhs.x, y + lhs.y};
        }

        Vector2 operator-(const Vector2 &lhs) const
        {
            return {x - lhs.x, y - lhs.y};
        }

        float &operator[](int index)
        {
            // handle out of range first

            if (index < 0 || index >= 2)
            {
                printf("Error, index %d out of range. Undefined", index);
                abort();
            }

            return *(&x + index);
        }

        const float &operator[](int index) const
        {
            // handle out of range first

            if (index < 0 || index >= 2)
            {
                printf("Error, index %d out of range. Undefined", index);
                abort();
            }

            return *(&x + index);
        } // y comes after x!

        // x and y are contigious in memory!
        float x;
        float y;
    } typedef Vec2;

    class Vector3
    {
    public:
        Vector3() : xy(0, 0), z(0)
        {
        }
        Vector3(float x, float y, float z) : xy(x, y), z(z)
        {
        }

        Vec2 ToScreen(int screenWidth, int ScreenHeight) const
        {
            return {(xy.x + 1) * 0.5f * screenWidth, (1 - xy.y) * 0.5f * ScreenHeight};
        }

        float operator*(const Vector3 &lhs) const
        {
            return (xy * lhs.xy + z * lhs.z);
        }

        Vector3 operator*(float scalar) const
        {
            Vector2 result = xy * scalar;
            float c = z * scalar;
            return {result.x, result.y, c};
        }

        Vector3 operator/(float scalar) const
        {
            Vector2 result = xy / scalar;
            float c = z / scalar;
            return {result.x, result.y, c};
        }

        Vector3 operator+(const Vector3 &lhs) const
        {
            Vector2 result = xy + lhs.xy;
            float c = z + lhs.z;
            return {result.x, result.y, c};
        }

        Vector3 operator-(const Vector3 &lhs) const
        {
            Vector2 result = xy - lhs.xy;
            float c = z - lhs.z;
            return {result.x, result.y, c};
        }

        float &operator[](int index)
        {
            // handle out of range first

            if (index < 0 || index >= 3)
            {
                printf("Error, index %d out of range. Undefined", index);
                abort();
            }
            if (index == 0)
            {
                return xy.x;
            }
            if (index == 1)
            {
                return xy.y;
            }
            if (index == 2)
            {
                return z;
            }
        }

        const float &operator[](int index) const
        {
            // handle out of range first

            if (index < 0 || index >= 3)
            {
                printf("Error, index %d out of range. Undefined", index);
                abort();
            }

            if (index == 0)
            {
                return xy.x;
            }
            if (index == 1)
            {
                return xy.y;
            }
            if (index == 2)
            {
                return z;
            }
        }

        Vec2 xy;
        float z;
    } typedef Vec3;

    class Vector4
    {
    public:
        Vector4() : xyz(0, 0, 0), w(0)
        {
        }

        Vector4(float x, float y, float z, float w) : xyz(x, y, z), w(w)
        {
        }

        Vector4(const Vec3 &lhs, float w) : xyz(lhs.xy.x, lhs.xy.y, lhs.z), w(w)
        {
        }

        Vec3 PerspectiveDivide() const
        {
            return {xyz.xy.x / w, xyz.xy.y / w, xyz.z / w};
        }

        const Vector4 GetVec4() const
        {
            return {xyz.xy.x, xyz.xy.y, xyz.z, w};
        }

        float operator*(const Vector4 &lhs) const
        {
            return (xyz * lhs.xyz + w * lhs.w);
        }

        Vector4 operator*(float scalar) const
        {
            Vec3 result = xyz * scalar;
            float v = w * scalar;
            return {result.xy.x, result.xy.y, result.z, v};
        }

        Vector4 operator/(float scalar) const
        {
            Vec3 result = xyz / scalar;
            float v = w / scalar;
            return {result.xy.x, result.xy.y, result.z, v};
        }

        Vector4 operator+(const Vector4 &lhs) const
        {
            Vec3 result = xyz + lhs.xyz;
            float v = w + lhs.w;
            return {result.xy.x, result.xy.y, result.z, v};
        }

        Vector4 operator-(const Vector4 &lhs) const
        {
            Vec3 result = xyz - lhs.xyz;
            float v = w - lhs.w;
            return {result.xy.x, result.xy.y, result.z, v};
        }

        float &operator[](int index)
        {
            // handle out of range first

            if (index < 0 || index >= 4)
            {
                printf("Error, index %d out of range. Undefined", index);
                abort();
            }
            if (index == 0)
            {
                return xyz.xy.x;
            }
            if (index == 1)
            {
                return xyz.xy.y;
            }
            if (index == 2)
            {
                return xyz.z;
            }
            return w;
        }

        const float &operator[](int index) const
        {
            // handle out of range first

            if (index < 0 || index >= 4)
            {
                printf("Error, index %d out of range. Undefined", index);
                abort();
            }
            if (index == 0)
            {
                return xyz.xy.x;
            }
            if (index == 1)
            {
                return xyz.xy.y;
            }
            if (index == 2)
            {
                return xyz.z;
            }
            return w;
        }

        Vec3 xyz;
        float w;
    } typedef Vec4;

    class Matrix4
    {
    public:
        Matrix4()
        {
            for (int i = 0; i < 4; i++)
            {
                mat[i] = Vec4(0, 0, 0, 0);
            }
        }

        Matrix4(const Vec4 &row1, const Vec4 &row2, const Vec4 &row3, const Vec4 &row4)
        {
            mat[0] = row1;
            mat[1] = row2;
            mat[2] = row3;
            mat[3] = row4;
        }

        Vec4 operator*(const Vec4 &lhs) const
        {
            return {mat[0] * lhs, mat[1] * lhs, mat[2] * lhs, mat[3] * lhs};
        }

        Vec4 GetColumn(int index) const
        {
            return {mat[0][index],
                    mat[1][index],
                    mat[2][index],
                    mat[3][index]};
        }

        Matrix4 operator*(const Matrix4 &lhs) const
        {
            Matrix4 result;
            for (int row = 0; row < 4; row++)
            {
                for (int column = 0; column < 4; column++)
                {
                    result.mat[row][column] = mat[row] * lhs.GetColumn(column);
                }
            }
            return result;
        }

        Matrix4 Projection(int fov, int WIDTH, int HEIGHT)
        {
            float FOV = fov;
            float FOVhalf = FOV / 2.0;
            float FOVRads = SGL::DegreesToRadians(FOVhalf);
            float tanRADS = tanf(FOVRads);
            float d = 1 / tanRADS;

            float aspectRatio = (float)WIDTH / (float)HEIGHT;

            float nearPlaneZ = 1.0f;
            float farPlaneZ = 100.0f;

            float zRange = nearPlaneZ - farPlaneZ;

            float A = (-farPlaneZ - nearPlaneZ) / zRange;
            float B = 2.0f * farPlaneZ * nearPlaneZ / zRange;

            return Matrix4(Vec4{d / aspectRatio, 0.0f, 0.0f, 0.0f},
                        Vec4{0.0f, d, 0.0f, 0.0f},
                    Vec4{0.0f, 0.0f, A, B},
                Vec4{0.0f, 0.0f, 1.0f, 1.0f});
        }

        void Identity()
        {
            mat[0] = Vec4{1, 0, 0, 0};
            mat[1] = Vec4{0, 1, 0, 0};
            mat[2] = Vec4{0, 0, 1, 0};
            mat[3] = Vec4{0, 0, 0, 1};
        }

        void RotateX(float angle)
        {
            mat[0] = Vec4{1, 0, 0, 0};
            mat[1] = Vec4{0, cos(angle), -sin(angle), 0};
            mat[2] = Vec4{0, sin(angle), cos(angle), 0};
            mat[3] = Vec4{0, 0, 0, 1};
        }

        void RotateY(float angle)
        {
            mat[0] = Vec4{cos(angle), 0, sin(angle), 0};
            mat[1] = Vec4{0, 1, 0, 0};
            mat[2] = Vec4{-sin(angle), 0, cos(angle), 0};
            mat[3] = Vec4{0, 0, 0, 1};
        }

        void RotateZ(float angle)
        {
            mat[0] = Vec4{cos(angle), -sin(angle), 0, 0};
            mat[1] = Vec4{sin(angle), cos(angle), 0, 0};
            mat[2] = Vec4{0, 0, 1, 0};
            mat[3] = Vec4{0, 0, 0, 1};
        }

        void Scale(float sx, float sy, float sz)
        {
            mat[0] = Vec4{sx, 0, 0, 0};
            mat[1] = Vec4{0, sy, 0, 0};
            mat[2] = Vec4{0, 0, sz, 0};
            mat[3] = Vec4{0, 0, 0, 1};
        }

        void Translate(float x, float y, float z)
        {
            mat[0] = Vec4{1, 0, 0, x};
            mat[1] = Vec4{0, 1, 0, y};
            mat[2] = Vec4{0, 0, 1, z};
            mat[3] = Vec4{0, 0, 0, 1};
        }

        Vec4 mat[4];

    } typedef Mat4;

    class Transform
    {
    public:
        Transform() : position(0, 0, 0), rotation(0, 0, 0), scale(1, 1, 1)
        {
        }

        Mat4 GetMatrix()
        {
            Mat4 rotatationX;
            Mat4 rotatationY;
            Mat4 rotatationZ;

            Mat4 translation;
            Mat4 rotatation;
            Mat4 scalation;

            rotatationX.RotateX(rotation.xy.x);
            rotatationY.RotateY(rotation.xy.y);
            rotatationZ.RotateZ(rotation.z);

            scalation.Scale(scale.xy.x, scale.xy.y, scale.z);
            rotatation = rotatationZ * rotatationY * rotatationX;
            translation.Translate(position.xy.x, position.xy.y, position.z);

            return {translation * rotatation * scalation};
        }

        void SetPosition(float x, float y, float z)
        {
            position = Vec3{x, y, z};
        }

        void SetRotation(float ax, float ay, float az)
        {
            rotation = Vec3{ax, ay, az};
        }

        void SetScale(float x, float y, float z)
        {
            scale = Vec3{x, y, z};
        }

    private:
        Vec3 position;
        Vec3 rotation;
        Vec3 scale;
    };

}
