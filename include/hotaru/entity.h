#pragma once

#include <Eigen/Geometry>

namespace hotaru {

class StaticMesh;

class Entity
{
public:
    virtual ~Entity() {}
    virtual void SetStaticMesh(StaticMesh* mesh) = 0;
    virtual void SetTranslation(Eigen::Vector3f vec) = 0;
    virtual void SetRotation(Eigen::Quaternionf rot) = 0;
    virtual void SetScale(Eigen::Vector3f scale) = 0;
};

}