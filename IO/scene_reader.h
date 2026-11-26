#pragma once

#include <map>
#include <string>

#include <material.h>
#include <scene.h>


class SceneReader
{
public:
    // reads obj and mtl files into a Scene
    static Scene read_scene_from_files(const std::string& obj_file, const std::string& mtl_file);
    static std::map<std::string, Material> read_mtl_file(const std::string& mtl_file);
private:
    
};