#include "view.h"

#include "backend/swapchain.h"
#include "ecs/scene.h"

#include <utility>

namespace hotaru {

ViewImpl::ViewImpl(std::unique_ptr<Swapchain> swapchain)
    : swapchain_(std::move(swapchain))
{}

ViewImpl::~ViewImpl() = default;

Camera* ViewImpl::GetCamera() const 
{
    return nullptr;
}

Swapchain* ViewImpl::GetSwapchain() 
{
    return swapchain_.get();
}

Status ViewImpl::Resize(const Extent& ext)
{
    return swapchain_->Resize(ext);
}

void ViewImpl::SetScene(Scene* scene) 
{
    scene_ = static_cast<SceneImpl*>(scene);
}

SceneImpl* ViewImpl::GetScene() const
{
    return scene_;
}

} // namespace hotaru
