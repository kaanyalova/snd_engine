#include "RenderGraph.hpp"

#include <ostream>

#include "snd_core/Renderer/Vulkan/VulkanScene.hpp"
#include "snd_core/Utils/HashUtils.hpp"

RenderGraph::RenderGraph(VulkanRenderer& renderer) : m_renderer(renderer) {
}

auto RenderGraph::new_pass(std::string_view name, RenderPass&& pass) -> void {
    m_passes.emplace_back(pass);
}

auto RenderGraph::new_color_attachment(std::string_view name, ColorAttachment&& attachment) -> void {
    uint64_t id = HashUtils::hash(name);

    m_color_attachments.emplace_back(attachment);
    m_color_attachment_ids.push_back(id);
    m_ids_to_color_attachments.insert_or_assign(id, m_color_attachments.size() - 1);
}

auto RenderGraph::create_image_resources() -> void {
    for (auto& attachment : m_color_attachments) {
        Image image = Image {
            .width = attachment.width,
            .height = attachment.height,
            .data = {},
            .format = attachment.format,
        };

        // this shouldn't need to run any commands
        auto vulkan_image = VulkanImage(m_renderer, image.view());
        assert(vulkan_image.has_command() == false);

        m_image_resources.emplace_back(std::move(vulkan_image));
    }
}

auto RenderGraph::execute(VulkanCommandBuffer& command_buffer) -> void {
}

auto RenderGraph::get_color_attachment(const std::string_view name) -> std::optional<ColorAttachment> {
    uint64_t id = HashUtils::hash(name);
    const auto it = m_ids_to_color_attachments.find(id);
    if (it == m_ids_to_color_attachments.end()) {
        return std::nullopt;
    }
    return m_color_attachments[it->second];
}

auto RenderGraph::get_buffer_attachment(std::string_view name) -> std::optional<BufferAttachment> {
    uint64_t id = HashUtils::hash(name);

    const auto it = m_ids_to_buffer_attachments.find(id);
    if (it == m_ids_to_buffer_attachments.end()) {
        return std::nullopt;
    }
    return m_buffer_attachments[it->second];
}

auto RenderGraph::get_context_for_pass(VulkanCommandBuffer& command_buffer) -> RenderPassContext {
    return RenderPassContext(m_renderer, *this, command_buffer);
}

auto RenderGraph::validate_passes() -> void {
}

auto RenderGraph::optimize_passes() -> void {
}

auto RenderGraph::execute_passes(VulkanCommandBuffer& command_buffer) -> void {
    auto context = get_context_for_pass(command_buffer);

    for (auto& pass : m_passes) {
        pass.execute(context);
    }
}

auto RenderGraph::populate_barrier_states() -> void {
    // set the initial layout sourc
    for (size_t i = 0; i < m_color_attachments.size(); i++) {
    }

    for (RenderPass& pass : m_passes) {
        RenderPassData& data = pass.get_data_mut();

        for (size_t i = 0; i < data.referenced_color_attachments.size(); i++) {
            // get the referenced color attachment and its accesss flags
            ResourceId id = data.referenced_color_attachments[i];
            size_t attachment_index = m_ids_to_color_attachments.at(id);
            const ColorAttachment& attachment = m_color_attachments[attachment_index];
            RenderPassAccess access = data.color_attachment_access_flags[i];
        }
    }
} /*
                     * if (!m_ids_to_color_attachments.contains(color_resource_id)) {
                                 std::println("colour attachment with id {} not found", color_resource_id);
                                 continue;
                             }

                             ResourceId index = m_ids_to_color_attachments.at(color_resource_id);
                             const ColorAttachment& color_attachment = m_color_attachments[index];

                             data.
                      */

auto RenderGraph::does_attachments_exist_before_use() -> bool {
    return true;
}

auto RenderGraph::does_gpu_support_used_image_formats() -> bool {
    return true;
}

auto RenderGraph::create_resources() -> void {
}