#include "scene_reader.h"

#include <cassert>
#include <fstream>
#include <iostream>
#include <string>

std::map<std::string, Material> SceneReader::read_mtl_file(const std::string& file_name)
{
    std::ifstream file(file_name);

    if(!file.is_open())
    {
        std::cout << "could not open " << file_name << std::endl;
        abort();
    }

    // Name of the material currently being built
    std::string current_material;
    std::map<std::string, Material> name_to_material;
    
    // Places to store the read values
    Color base_color;
    float roughness;
    float refractive_index;
    float metallic;
    float opacity;
    Color emissive;

    std::string line;
    while(std::getline(file, line))
    {
        if(line.size() < 2)
        {
            // Line is too short to be of interest
            continue;
        }

        if(line.substr(0, 6) == "newmtl")
        {
            if(current_material.empty())
            {
                // We're starting the very first material, so there's no previous material to complete
                current_material = line.substr(7, line.size() - 7);
                continue;
            }

            // Finish the current material
            name_to_material.insert({current_material, Material(base_color, roughness, refractive_index, metallic, opacity, emissive)});

            // The remainder of the line is the new material name
            current_material = line.substr(7, line.size() - 7);
        }
        else if(line.substr(0,2) == "Kd")
        {
            int parsed = std::sscanf(line.c_str(), "Kd %f %f %f", &base_color.r, &base_color.g, &base_color.b);
            assert(parsed == 3);
        }
        else if(line.substr(0,2) == "Pr")
        {
            // Roughness
            int parsed = std::sscanf(line.c_str(), "Pr %f", &roughness);
            assert(parsed == 1);
        }
        else if(line.substr(0,2) == "Pm")
        {
            // Metallicity
            int parsed = std::sscanf(line.c_str(), "Pm %f", &metallic);
            assert(parsed == 1);
        }
        else if(line.substr(0,2) == "d ")
        {
            // Opacity
            int parsed = std::sscanf(line.c_str(), "d %f", &opacity);
            assert(parsed == 1);
        }
        else if(line.substr(0,2) == "Ke")
        {
            // Emissive
            int parsed = std::sscanf(line.c_str(), "Ke %f %f %f", &emissive.r, &emissive.g, &emissive.b);
            assert(parsed == 3);
        }
        else if(line.substr(0,2) == "Ni")
        {
            // Index of refraction
            int parsed = std::sscanf(line.c_str(), "Ni %f", &refractive_index);
            assert(parsed == 1);
        }
        else
        {
            // Irrelevant field, comment, etc.
            continue;
        }
    }

    // Finish the current material
    name_to_material.insert({current_material, Material(base_color, roughness, refractive_index, metallic, opacity, emissive)});

    return name_to_material;
}