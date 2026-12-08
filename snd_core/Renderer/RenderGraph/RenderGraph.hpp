#pragma once
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

#include "snd_core/Renderer/RenderGraph/BufferAttachment.hpp"
#include "snd_core/Renderer/RenderGraph/ColorAttachment.hpp"
#include "snd_core/Renderer/RenderGraph/RenderPass.hpp"
#include "snd_core/Renderer/Vulkan/VulkanBuffer.hpp"
#include "snd_core/Renderer/Vulkan/VulkanRenderer.hpp"

using ResourceId = uint64_t;

struct RenderGraphBarrierState {
    vk::ImageLayout image_layout;
    vk::PipelineStageFlagBits2 pipeline_stage_flags;
    vk::AccessFlagBits2 access_flags;
};

class RenderGraph {
  public:
    RenderGraph(VulkanRenderer& renderer, VulkanScene& scene);
    auto get_renderer() -> VulkanRenderer& { return m_renderer; }

    auto new_pass(std::string_view name, RenderPass&& pass) -> void;

    auto new_color_attachment(std::string_view name, ColorAttachment&& attachment) -> void;
    auto create_image_resources() -> void;
    auto new_buffer_attachment(std::string_view name, BufferAttachment&& attachment) -> void;

    auto execute(VulkanCommandBuffer& command_buffer) -> void;

    auto get_color_attachment(std::string_view name) -> std::optional<ColorAttachment>;
    auto get_buffer_attachment(std::string_view name) -> std::optional<BufferAttachment>;

  private:
    std::vector<RenderPass> m_passes;

    std::unordered_map<ResourceId, size_t> m_ids_to_color_attachments;
    std::unordered_map<ResourceId, size_t> m_ids_to_buffer_attachments;

    std::vector<ResourceId> m_color_attachment_ids;
    std::vector<ColorAttachment> m_color_attachments;
    std::vector<ResourceId> m_buffer_attachment_ids;
    std::vector<BufferAttachment> m_buffer_attachments;

    std::vector<VulkanImage> m_image_resources;
    std::vector<RenderGraphBarrierState> m_image_barrier_states;

    std::vector<VulkanBuffer> m_buffer_resources;
    std::vector<RenderGraphBarrierState> m_buffer_barrier_states;

    VulkanRenderer& m_renderer;
    VulkanScene& m_scene;

    auto get_context_for_pass(VulkanCommandBuffer& command_buffer) -> RenderPassContext;

    auto validate_passes() -> void;
    auto optimize_passes() -> void;
    auto execute_passes(VulkanCommandBuffer& command_buffer) -> void;
    auto populate_barrier_states() -> void;

    // checks for the graph
    auto does_attachments_exist_before_use() -> bool;
    auto does_gpu_support_used_image_formats() -> bool;
    auto create_resources() -> void;
};
