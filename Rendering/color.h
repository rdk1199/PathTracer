#pragma once

struct Color 
{
    float r, g, b;

    Color(float r_, float g_, float b_):
        r(r_),
        g(g_),
        b(b_)
    {}

    Color(float x):
        r(x),
        g(x),
        b(x)
    {}

    static const Color kBlack;
    static const Color kWhite;
    static const Color kOnes;
    static const Color kMaxColor;
};

Color operator+(const Color& a, const Color& b)
{
    return Color{a.r + b.r, a.g + b.g, a.b + b.b};
}

Color operator-(const Color& a, const Color& b)
{
    return Color{a.r - b.r, a.g - b.g, a.b - b.b};
}

Color operator*(const float s, const Color& col)
{
    return Color{s * col.r, s * col.g, s*col.b};
}

Color operator*(const Color& a, const Color& b)
{
    return Color{a.r * b.r, a.g * b.g, a.b * b.b};
}

struct IntColor
{
    int r,g,b;

    IntColor(Color color):
        r(color.r),
        g(color.g),
        b(color.b)
    {}
};

