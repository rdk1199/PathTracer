#pragma once

#include <string>

#include <scene.h>

class SceneReader
{
    // reads obj and mtl files into a Scene
    static Scene read_scene_from_files(const std::string& obj_file, const std::string& mtl_file);
};