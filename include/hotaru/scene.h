#pragma once

#include <string_view>

namespace hotaru {

class Entity;

class Scene 
{
public:
    virtual ~Scene() = default;

    virtual Entity* AddEntity(std::string_view name) = 0;
    virtual void Destroy(Entity* entity) = 0;

};

}
