#pragma once

#include <hotaru/entity.h>

#include <entt/entt.hpp>

namespace hotaru {

class EntityImpl: public Entity 
{
public:
    EntityImpl(entt::registry& registry, entt::entity id);
    virtual ~EntityImpl();

    entt::entity ID() const;
    std::string Name() const;

    void SetName(std::string_view name);

private:
    entt::registry& registry_;
    entt::entity id_;
    std::string name_;
};

}