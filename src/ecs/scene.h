#pragma once

#include <hotaru/scene.h>

#include <memory>

namespace hotaru {

class SceneImpl : public Scene
{
public:
    SceneImpl();
    virtual ~SceneImpl();

    Entity* AddEntity(std::string_view name) override;
    void Destroy(Entity* entity) override;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}