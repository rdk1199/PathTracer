#pragma once

struct Color 
{
    float r, g, b;

    // Default color is black
    Color():
        r(0.0f),
        g(0.0f),
        b(0.0f)
    {}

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

    float sq_mag() const {return r*r + g*g + b*b;}

    static const Color kBlack;
    static const Color kWhite;
    static const Color kOnes;
    static const Color kMaxColor;
};

inline Color operator+(const Color& a, const Color& b)
{
    return Color{a.r + b.r, a.g + b.g, a.b + b.b};
}

inline Color operator-(const Color& a, const Color& b)
{
    return Color{a.r - b.r, a.g - b.g, a.b - b.b};
}

inline Color operator*(const float s, const Color& col)
{
    return Color{s * col.r, s * col.g, s*col.b};
}

inline Color operator*(const Color& a, const Color& b)
{
    return Color{a.r * b.r, a.g * b.g, a.b * b.b};
}

inline Color operator/(const Color& c, float d)
{
    return Color{c.r/d, c.g/d, c.b/d};
}