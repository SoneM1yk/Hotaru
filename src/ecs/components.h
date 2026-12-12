#pragma once

#include <Eigen/Core>

#include <string>

namespace hotaru {

struct MeshComponent
{
    std::string name;
};

struct TransformComponent
{
    Eigen::Vector3f translate;
    Eigen::Vector3f scale;
};

}