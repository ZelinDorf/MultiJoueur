#pragma once

#include <DirectXMath.h>

using namespace DirectX;

namespace Utils
{
    /* =========================
       XMFLOAT2
       ========================= */

    inline XMFLOAT2 operator+(const XMFLOAT2& a, const XMFLOAT2& b)
    {
        return { a.x + b.x, a.y + b.y };
    }

    inline XMFLOAT2 operator-(const XMFLOAT2& a, const XMFLOAT2& b)
    {
        return { a.x - b.x, a.y - b.y };
    }

    inline XMFLOAT2 operator*(const XMFLOAT2& a, const XMFLOAT2& b)
    {
        return { a.x * b.x, a.y * b.y };
    }

    inline XMFLOAT2 operator*(const XMFLOAT2& v, float s)
    {
        return { v.x * s, v.y * s };
    }

    inline XMFLOAT2 operator/(const XMFLOAT2& v, float s)
    {
        return { v.x / s, v.y / s };
    }

    inline XMFLOAT2& operator+=(XMFLOAT2& a, const XMFLOAT2& b)
    {
        a = a + b;
        return a;
    }

    /* =========================
       XMFLOAT3
       ========================= */

    inline XMFLOAT3 operator+(const XMFLOAT3& a, const XMFLOAT3& b)
    {
        return { a.x + b.x, a.y + b.y, a.z + b.z };
    }

    inline XMFLOAT3 operator-(const XMFLOAT3& a, const XMFLOAT3& b)
    {
        return { a.x - b.x, a.y - b.y, a.z - b.z };
    }

    inline XMFLOAT3 operator*(const XMFLOAT3& a, const XMFLOAT3& b)
    {
        return { a.x * b.x, a.y * b.y, a.z * b.z };
    }

    inline XMFLOAT3 operator*(const XMFLOAT3& v, float s)
    {
        return { v.x * s, v.y * s, v.z * s };
    }

    inline XMFLOAT3 operator/(const XMFLOAT3& v, float s)
    {
        return { v.x / s, v.y / s, v.z / s };
    }

    inline XMFLOAT3& operator+=(XMFLOAT3& a, const XMFLOAT3& b)
    {
        a = a + b;
        return a;
    }

    inline XMFLOAT3& operator-=(XMFLOAT3& a, const XMFLOAT3& b)
    {
        a = a - b;
        return a;
    }

    inline XMFLOAT3& operator*=(XMFLOAT3& a, float s)
    {
        a = a * s;
        return a;
    }

    inline XMFLOAT3& operator/=(XMFLOAT3& a, float s)
    {
        a = a / s;
        return a;
    }

    /* =========================
       XMFLOAT4
       ========================= */

    inline XMFLOAT4 operator+(const XMFLOAT4& a, const XMFLOAT4& b)
    {
        return { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w };
    }

    inline XMFLOAT4 operator*(const XMFLOAT4& v, float s)
    {
        return { v.x * s, v.y * s, v.z * s, v.w * s };
    }

    /* =========================
       Fonctions utiles
       ========================= */

    inline float Length(const XMFLOAT3& v)
    {
        return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    }

    inline XMFLOAT3 Normalize(const XMFLOAT3& v)
    {
        float len = Length(v);
        return (len > 0.0f) ? v / len : XMFLOAT3{ 0,0,0 };
    }

    inline float Dot(const XMFLOAT3& a, const XMFLOAT3& b)
    {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    inline XMFLOAT3 Cross(const XMFLOAT3& a, const XMFLOAT3& b)
    {
        return
        {
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        };
    }

    inline float Distance(XMFLOAT3 pos1, XMFLOAT3 pos2)
    {
        return (sqrt((pos2.x - pos1.x) * (pos2.x - pos1.x) + (pos2.y - pos1.y) * (pos2.y - pos1.y) + (pos2.z - pos1.z) * (pos2.z - pos1.z)));
    }

    inline float AngleBetween(const XMFLOAT3& a, const XMFLOAT3& b)
    {
        float lenA = Length(a);
        float lenB = Length(b);

        if (lenA == 0.0f || lenB == 0.0f)
            return 0.0f; // ou erreur

        float cosTheta = Dot(a, b) / (lenA * lenB);

        // Sécurité numérique
        cosTheta = std::fmax(-1.0f, std::fmin(1.0f, cosTheta));

        return std::acos(cosTheta); // radians
    }
}


struct Convert
{
	static int ConvertToInt1(const char* data);
	static int ConvertToInt4(const char* data);
	static float ConvertToFloat(const char* data);
	static bool ConvertToBool(const char* data);
	static XMFLOAT3 ConvertToXMFLOAT3(const char* data);

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
	
	static char* int1ToByte(int convert);
	static char* int4ToByte(int convert);
	static char* floatToByte(float convert);
	static char* boolToByte(bool convert);
	static char* XMFLOAT3ToByte(XMFLOAT3 convert);

    static bool WorldToScreenPos(XMFLOAT3 worldPos, XMFLOAT4X4 view, XMFLOAT4X4 proj, int windowWidth, int windowHeight, XMFLOAT2& screenPos);
};

