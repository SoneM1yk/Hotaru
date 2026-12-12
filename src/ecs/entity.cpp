#include "entity.h"

#include "components.h"

#include "resource/mesh.h"

namespace hotaru {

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

void EntityImpl::SetStaticMesh(StaticMesh* mesh)
{
    if (mesh == nullptr) {
        registry_.remove<MeshComponent>(id_);
        mesh_ = nullptr;
        return;
    }
    // TODO: Support process old mesh
    registry_.emplace<MeshComponent>(id_, mesh->Name());
    mesh_ = static_cast<StaticMeshImpl*>(mesh);
}

StaticMeshImpl* EntityImpl::GetStaticMesh() const
{
    return mesh_;
}

void EntityImpl::SetTranslate(Eigen::Vector3f vec)
{

}

void EntityImpl::SetRotation(Eigen::Quaternionf rot)
{

}

void EntityImpl::SetScale(Eigen::Vector3f scale)
{

}


}