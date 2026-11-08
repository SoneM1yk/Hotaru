#include "entity.h"

namespace hotaru {

void Entity::SetMesh(Mesh* mesh)
{
    (void)mesh;
}

EntityImpl::EntityImpl(entt::registry& registry, entt::entity id) :
    registry_(registry), id_(id)
{}

EntityImpl::~EntityImpl()
{}

entt::entity EntityImpl::ID() const
{
    return id_;
}

std::string EntityImpl::Name() const
{
    return name_;
}

void EntityImpl::SetName(std::string_view name)
{
    name_ = std::string(name);
}

}