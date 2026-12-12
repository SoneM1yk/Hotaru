#pragma once

#include <hotaru/view.h>
#include <memory>

namespace hotaru {

class Swapchain;
class SceneImpl;

class ViewImpl : public View
{
public:
    explicit ViewImpl(std::unique_ptr<Swapchain> swapchain);
    ~ViewImpl() override;

    Swapchain* GetSwapchain();
    Camera* GetCamera() const override;
    Status Resize(const Extent& ext) override;

    void SetScene(Scene* scene) override;
    SceneImpl* GetScene() const;

private:
    std::unique_ptr<Swapchain> swapchain_;
    SceneImpl* scene_ = nullptr;
};

}
