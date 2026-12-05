#include "RenderPass.hpp"

#include "RenderGraph.hpp"
#include "snd_core/Utils/HashUtils.hpp"

auto RenderPass::setup(RenderPassContext& context) -> void {
    m_render_pass_data.on_setup_callback(context);
}

auto RenderPassData::get_referenced_color_attachment_by_index() -> const ColorAttachment& {
}
RenderPass::RenderPass(RenderPassData&& data) : m_render_pass_data(data) {
}
auto RenderPass::execute(RenderPassContext& context) -> void {
    m_render_pass_data.on_execute_callback(context);
}

auto RenderPassBuilder::with_shader(std::string_view shader_name) -> RenderPassBuilder& {
    uint64_t shader_id = HashUtils::hash(shader_name);
    m_render_pass_data.shader_id = shader_id;

    return *this;
}

auto RenderPassBuilder::with_color_attachment(std::string_view name, RenderPassAccess flags, uint32_t binding)
    -> RenderPassBuilder& {
    uint64_t attachment_id = HashUtils::hash(name);

    m_render_pass_data.referenced_color_attachments.emplace_back(attachment_id);
    m_render_pass_data.buffer_attachment_access_flags.emplace_back(flags);
    m_render_pass_data.color_attachment_bindings.emplace_back(binding);

    return *this;
}
auto RenderPassBuilder::with_buffer_attachment(std::string_view name, RenderPassAccess flags) -> RenderPassBuilder& {
    uint64_t attachment_id = HashUtils::hash(name);
    m_render_pass_data.referenced_buffer_attachments.emplace_back(attachment_id);
    m_render_pass_data.buffer_attachment_access_flags.emplace_back(flags);

    return *this;
}
auto RenderPassBuilder::bind_scene() -> RenderPassBuilder& {
    m_render_pass_data.bind_scene_buffer = true;

    return *this;
}
auto RenderPassBuilder::on_execute(std::function<void(RenderPassContext& context)>&& callback) -> RenderPassBuilder& {
    m_render_pass_data.on_execute_callback = std::move(callback);

    return *this;
}
auto RenderPassBuilder::on_setup(std::function<void(RenderPassContext& context)>&& callback) -> RenderPassBuilder& {
    m_render_pass_data.on_setup_callback = std::move(callback);

    return *this;
}

auto RenderPassBuilder::build() -> RenderPass {
    // todo: verify this
    return RenderPass(std::move(m_render_pass_data));
}
