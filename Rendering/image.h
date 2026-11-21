#pragma once

#include <cstddef>

#include "color.h"

class Image
{
public:
    Image(size_t width_, size_t height_) :
        width(width_),
        height(height_)
    {
        // black image
        data = new Color[width_ * height_];
    }

    ~Image() {delete data;}


    inline void set_color(size_t i, size_t j, const Color& col)
    {
        data[index(i,j)] = col;
    }

    inline void accum_color(const Color& col, size_t i, size_t j)
    {
        data[index(i,j)] = data[index(i,j)] + col;
    }

    inline Color get_color(size_t i, size_t j) const
    {
        return data[index(i,j)];
    }

    inline size_t get_width() const {return width;}
    inline size_t get_height() const {return height;}

private:

    // index of pixel i, j
    inline size_t index(size_t i, size_t j) const
    {
        return j * width + i;
    }

    const size_t width;
    const size_t height;
    Color* data;
};