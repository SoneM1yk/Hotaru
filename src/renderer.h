#pragma once

#include <hotaru/renderer.h>
#include <hotaru/result.h>

#include "backend/frame.h"

#include <memory>
#include <optional>
#include <vector>

namespace hotaru {

class Driver;
class CommandList;
class Pipeline;
class Program;
class ViewImpl;

class RendererImpl : public Renderer 
{
public:
    RendererImpl();
    virtual ~RendererImpl();

    Status Init(Driver* driver);

    virtual bool BeginFrame(View* view) override;
    virtual void Render() override;
    virtual void EndFrame() override;
    
private:
    Driver* driver_ = nullptr;
    std::unique_ptr<Pipeline> pipeline_;
    std::vector<std::unique_ptr<CommandList>> command_lists_;
    CommandList* current_command_list_ = nullptr;
    std::unique_ptr<Program> program_;

    Swapchain* swapchain_ = nullptr;
    ViewImpl* view_ = nullptr;
    std::optional<Frame> frame_;
};

}
