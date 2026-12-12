#pragma once

#include <hotaru/scene.h>

#include <memory>
#include <functional>

namespace hotaru {

class EntityImpl;

class SceneImpl : public Scene
{
public:
    SceneImpl();
    virtual ~SceneImpl();

    Entity* AddEntity(std::string_view name) override;
    void Destroy(Entity* entity) override;

    void TraverseEntity(std::function<void(EntityImpl*)>);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}