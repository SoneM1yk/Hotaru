#include "backend/driver.h"
#include "backend/swapchain.h"

#include "renderer.h"
#include "view.h"
#include "ecs/scene.h"

#include "resource/resource_manager.h"
#include "resource/mesh.h"

#include <hotaru/config.h>
#include <hotaru/engine.h>
#include <hotaru/view.h>

#include <spdlog/spdlog.h>

#include <memory>
#include <utility>
#include <unordered_map>

namespace hotaru {

struct Engine::Impl
{
    std::unique_ptr<Driver> driver;
    std::unique_ptr<RendererImpl> renderer;
    std::vector<std::unique_ptr<ViewImpl>> views;
    std::vector<std::unique_ptr<SceneImpl>> scenes;
    std::unique_ptr<ResourceManager> resManager;

    std::unordered_map<std::string, std::unique_ptr<StaticMesh>> meshes;
};

Engine::Engine()
    : impl_(std::make_unique<Impl>())
{}

Engine::~Engine()
{}

std::unique_ptr<Engine> Engine::Create(const AppConfig& config)
{
    auto engine = std::unique_ptr<Engine>(new Engine);
    auto& impl = engine->impl_;

    auto driver = Driver::Create(DriverConfig{
        .backend = config.backend,
        .surface_type = config.surface_type,
    });
    if (!driver) {
        SPDLOG_ERROR("Failed to create render driver: {}",
                     driver.error().message);
        return nullptr;
    }
    impl->driver = std::move(*driver);

    impl->resManager = 
        std::make_unique<ResourceManager>(impl->driver.get());

    return engine;
}

View* Engine::CreateView(const NativeSurfaceDesc& desc)
{
    auto res = impl_->driver->CreateSwapchain(desc);
    if (!res) {
        SPDLOG_ERROR("Failed to create swapchain: {}",
                     res.error().message);
        return nullptr;
    }
    std::unique_ptr<Swapchain> swapchain = std::move(res.value());
    impl_->views.push_back(
        std::make_unique<ViewImpl>(std::move(swapchain)));

    return impl_->views.back().get();
}

Renderer* Engine::CreateRenderer() 
{
    impl_->renderer = std::make_unique<RendererImpl>();
    Status res = impl_->renderer->Init(impl_->driver.get());
    if (!res) {
        Error err = res.error();
        SPDLOG_ERROR(err.message);
        return nullptr;
    }

    return impl_->renderer.get();
}

Scene* Engine::CreateScene()
{
    std::unique_ptr<SceneImpl> scene = std::make_unique<SceneImpl>();
    impl_->scenes.push_back(std::move(scene));
    return impl_->scenes.back().get();
}

StaticMesh* Engine::CreateStaticMesh(std::string_view name)
{
    std::string mesh_name{ name };
    if (impl_->meshes.find(mesh_name) != impl_->meshes.end()) {
        SPDLOG_ERROR("Already have mesh with name: {}", name);
        return nullptr;
    }

    auto mesh = std::make_unique<StaticMeshImpl>(impl_->resManager.get());
    mesh->SetName(name);
    auto mesh_ptr = mesh.get();
    impl_->meshes.emplace(mesh_name, std::move(mesh));
    return mesh_ptr;
}

void Engine::DestroyStaticMesh(StaticMesh* mesh)
{
    if (mesh == nullptr) {
        return;
    }

    impl_->meshes.erase(mesh->Name());
}

} // namespace hotaru
