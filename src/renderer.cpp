#include "renderer.h"

#include <hotaru/shaders/default_vert.h>
#include <hotaru/shaders/default_frag.h>

#include "view.h"
#include "backend/command_list.h"
#include "backend/frame.h"
#include "backend/driver.h"
#include "backend/pipeline.h"
#include "backend/program.h"
#include "backend/swapchain.h"
#include "ecs/scene.h"
#include "ecs/entity.h"
#include "resource/mesh.h"
#include "resource/resource_manager.h"

#include <spdlog/spdlog.h>

#include <optional>

namespace hotaru {

RendererImpl::RendererImpl() = default;

RendererImpl::~RendererImpl()
{}

Status RendererImpl::Init(Driver* driver)
{
    driver_ = driver;

    program_ = TRY(driver->CreateProgram());
    
    TRY_STATUS(program_->
        SetShader(ShaderStage::VERTEX, shaders::DefaultVert()));
    TRY_STATUS(program_->
        SetShader(ShaderStage::FRAGMENT, shaders::DefaultFrag()));

    for (int i = 0; i < Swapchain::kFramesInFlight; i++) {
        auto list = driver_->CreateCommandList();
        if (!list) {
            return Failure(ErrorCode::RuntimeError,
                "Failed to create command list!");
        }
        command_lists_.push_back(std::move(list.value()));
    }

    return {};
}

bool RendererImpl::BeginFrame(View* view)
{
    if (view == nullptr) {
        return false;
    }
    view_ = static_cast<ViewImpl*>(view);
    swapchain_ = view_->GetSwapchain();
    if (auto res = swapchain_->AcquireFrame(); res) {
        frame_ = std::move(res.value());
    }
    else {
        SPDLOG_ERROR("Failed to acquire frame: {}", res.error().message);
        return false;
    }

    if (pipeline_ == nullptr) {
        const DescriptorBindingDesc descriptor_bindings[] {
            {
                .binding = 0,
                .type = DescriptorType::UniformBuffer,
                .count = 1,
                .stages = static_cast<uint32_t>(ShaderStage::VERTEX),
            },
        };
        PipelineDesc desc {
            .program = program_.get(),
            .color_format = frame_->desc.color_format,
            .descriptor_bindings = descriptor_bindings,
        };
        auto pipeline = driver_->CreatePipeline(desc);
        if (!pipeline) {
            SPDLOG_ERROR("Failed to create pipeline: {}",
                         pipeline.error().message);
            frame_.reset();
            return false;
        }
        pipeline_ = std::move(pipeline.value());
    }

    // AcquireFrame waited for this slot's fence, independent of image_index.
    current_command_list_ = command_lists_.at(frame_->frame_index).get();
    current_command_list_->Begin();
    return true;
}

void RendererImpl::Render()
{
    if (!frame_.has_value() || pipeline_ == nullptr ||
        current_command_list_ == nullptr) {
        return;
    }

    auto command_list = current_command_list_;
    RenderPassDesc desc{};
    command_list->BeginRenderPass(*frame_, desc);
    command_list->BindPipeline(pipeline_.get());

    SceneImpl* scene = view_ != nullptr ? view_->GetScene() : nullptr;
    if (scene != nullptr) {
        scene->TraverseEntity([&] (EntityImpl* entity) {
            if (entity == nullptr) {
                return;
            }

            StaticMeshImpl* mesh = entity->GetStaticMesh();
            if (mesh == nullptr) {
                return;
            }

            const Buffer* vertex_buffer = mesh->GetVertexBuffer();
            if (vertex_buffer == nullptr || mesh->VertexCount() == 0) {
                return;
            }

            command_list->BindVertexBuffer(vertex_buffer);

            const Buffer* index_buffer = mesh->GetIndexBuffer();
            if (index_buffer != nullptr && mesh->IndexCount() > 0) {
                command_list->BindIndexBuffer(index_buffer);
                command_list->DrawIndexed(mesh->IndexCount());
            }
            else {
                command_list->Draw(mesh->VertexCount());
            }
        });
    }

    command_list->EndRenderPass();
}

void RendererImpl::EndFrame()
{
    if (!frame_.has_value()) {
        return;
    }

    auto command_list = current_command_list_;
    current_command_list_ = nullptr;
    command_list->End();

    Status status = driver_->Submit(command_list, *frame_);
    if (!status) {
        SPDLOG_ERROR("Failed to submit frame: {}", status.error().message);
        frame_.reset();
        return;
    }

    status = swapchain_->Present(*frame_);
    if (!status) {
        SPDLOG_ERROR("Failed to present frame: {}", status.error().message);
    }
    frame_.reset();
}

}
