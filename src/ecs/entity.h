#pragma once

#include <hotaru/entity.h>

#include "ecs/components.h"

#include <entt/entt.hpp>

namespace hotaru {

class StaticMeshImpl;

class EntityImpl: public Entity 
{
public:
    EntityImpl(entt::registry& registry, entt::entity id);
    virtual ~EntityImpl();

    entt::entity ID() const;
    std::string Name() const;

    void SetName(std::string_view name);

    virtual void SetStaticMesh(StaticMesh* mesh) override;
    virtual void SetTranslation(Eigen::Vector3f vec) override;
    virtual void SetRotation(Eigen::Quaternionf rot) override;
    virtual void SetScale(Eigen::Vector3f scale) override;

    StaticMeshImpl* GetStaticMesh() const;
    TransformComponent GetTransform() const;

private:
    void EnsureTransformComponent();

    entt::registry& registry_;
    entt::entity id_;
    std::string name_;
    StaticMeshImpl* mesh_ = nullptr;
};

}