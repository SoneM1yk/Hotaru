#pragma once

#include <Eigen/Geometry>

#include <string>

namespace hotaru {

struct MeshComponent
{
    std::string name;
};

struct TransformComponent
{
    Eigen::Vector3f translate;
    Eigen::Quaternionf rotation;
    Eigen::Vector3f scale;
};

}