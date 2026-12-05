#pragma once

#include "BufferAttachment.hpp"
#include "snd_core/Renderer/RenderGraph/ColorAttachment.hpp"
#include "snd_core/Renderer/Vulkan/VulkanCommandBuffer.hpp"
#include "snd_core/Renderer/Vulkan/VulkanImage.hpp"
#include "snd_core/SlotMap.hpp"
class RenderGraph;

class RenderPassContext {
  public:
    RenderPassContext(VulkanRenderer& renderer, RenderGraph& render_graph, VulkanCommandBuffer& command_buffer);

    auto get_color_attachment(std::string_view name) -> std::optional<ColorAttachment>;
    auto get_buffer_attachment(std::string_view name) -> std::optional<BufferAttachment>;
    auto get_command_buffer() -> VulkanCommandBuffer& { return m_command_buffer; }
    auto get_renderer() -> VulkanRenderer&;

  private:
    VulkanRenderer& m_renderer;
    RenderGraph& m_render_graph;
    VulkanCommandBuffer& m_command_buffer;
};

using ColorAttachmentBindingIndex = uint32_t;
using ResourceId = uint64_t;

enum class RenderPassAccess : uint8_t {
    Read,
    Write,
    ReadAndWrite,
};

enum class RenderPassLoadOperation : uint8_t {
    Load,
    Clear,
    DontCare,
};

enum class RenderPassStoreOperation : uint8_t {
    Store,
    DontCare,
};



struct RenderPassData {
    ResourceId id;
    ResourceId shader_id;

    // where are the color attachments bound
    std::vector<uint32_t> color_attachment_bindings;

    // indexed by the referenced attachments
    std::vector<RenderPassAccess> color_attachment_access_flags;
    std::vector<RenderPassAccess> buffer_attachment_access_flags;

    std::vector<ResourceId> referenced_color_attachments;
    std::vector<ResourceId> referenced_buffer_attachments;

    bool bind_scene_buffer;

    // before the pass i need to put barriers (if necessary) to transition form the
    // flush state to the invalidate state

    std::vector<RenderPassImageBarrierState> destination_image_barrier_states;

    std::function<void(RenderPassContext& context)> on_execute_callback;
    std::function<void(RenderPassContext& context)> on_setup_callback;

    auto get_referenced_color_attachment_by_index() -> const ColorAttachment&;
};

class RenderPass {
  public:
    RenderPass(RenderPassData&&);
    auto execute(RenderPassContext& context) -> void;
    auto setup(RenderPassContext& context) -> void;

    auto get_data() const -> const RenderPassData& { return m_render_pass_data; }
    auto get_data_mut() -> RenderPassData& { return m_render_pass_data; }

    virtual ~RenderPass() = default;

  private:
    RenderPassData m_render_pass_data;
};

enum class RenderPassType : uint8_t {
    Graphics,
    Compute,
};

class RenderPassBuilder {
  public:
    auto with_shader(std::string_view shader_name) -> RenderPassBuilder&;

    // color attachments are bound to VulkanRenderer::DescriptorSetBindings::Transient which is 2
    auto with_color_attachment(std::string_view name, RenderPassAccess flags, uint32_t binding) -> RenderPassBuilder&;

    auto with_buffer_attachment(std::string_view name, RenderPassAccess flags) -> RenderPassBuilder&;

    // Bind the scene data on buffer referenced by the push constant
    auto bind_scene() -> RenderPassBuilder&;

    // the callback to be called after the resources are bound
    auto on_execute(std::function<void(RenderPassContext& context)>&& callback) -> RenderPassBuilder&;

    auto on_setup(std::function<void(RenderPassContext& context)>&& callback) -> RenderPassBuilder&;
    auto build() -> RenderPass;

  private:
    RenderPassData m_render_pass_data = {};
};
