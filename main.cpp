#include <iostream>

#include "Geometry/intersection.h"
#include "IO/image_writer.h"
#include "Rendering/image.h"

int main()
{
    Color purple(1.0, 0.0, 1.0);

    Image image(1000, 1000);

    for(size_t i = 0; i < 1000; i++)
    {
        for(size_t j = 0; j < 1000; j++)
        {
            image.set_color(i, j, purple);
        }
    }

    ImageWriter::write_image_ppm("test_image", image);

    return 0;
}