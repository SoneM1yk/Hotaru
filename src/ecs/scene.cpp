#include "scene.h"
#include "entity.h"

#include <entt/entt.hpp>

#include <unordered_map>

namespace hotaru {

struct SceneImpl::Impl
{
    entt::registry registry;

    std::unordered_map<entt::entity, std::unique_ptr<Entity>> entities;
};

SceneImpl::SceneImpl():
    impl_(std::make_unique<Impl>())
{
    
}

SceneImpl::~SceneImpl()
{}

Entity* SceneImpl::AddEntity(std::string_view name)
{
    entt::entity id = impl_->registry.create();
    auto entity = std::make_unique<EntityImpl>(impl_->registry, id);
    entity->SetName(name);

    impl_->entities[id] = std::move(entity);

    return impl_->entities[id].get();
}

void SceneImpl::Destroy(Entity* entity)
{
    if (entity == nullptr) {
        return;
    }

    auto entity_impl = static_cast<EntityImpl*>(entity);
    impl_->registry.destroy(entity_impl->ID());
    impl_->entities.erase(entity_impl->ID());
}

}
