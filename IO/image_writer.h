#pragma once

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include <image.h>


class ImageWriter
{
public:
    // Write an image out to ppm file
    static void write_image_ppm(std::string file_name, const Image& image)
    {
        std::ofstream out(file_name + ".ppm");

        if(!out)
        {
            std::cerr << "Failed to open output file " << file_name << ".ppm, aborting" << std::endl;
            abort();
        }

        // Write ppm header
        out << "P3\n" << 
                std::to_string(image.get_width()) << " " << std::to_string(image.get_height()) << "\n" <<
                "255\n";

        // Write rounded values
        out << std::fixed << std::setprecision(0);

        for(size_t j = 0; j < image.get_height(); j++)
        {
            for(size_t i = 0; i < image.get_width(); i++)
            {
                const Color col = 255.0f * image.get_color(i, j);
                out << col.r << " " << col.g << " " << col.b << " ";
            }
            // newlines to separate rows
            out << "\n";
        }        
    }
};