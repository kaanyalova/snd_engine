#pragma once
#include <functional>
#include <optional>
#include <vk_mem_alloc_raii.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

#include "snd_core/Image/Image.hpp"

class VulkanRenderer;

using VulkanImageCommandLambda = std::function<void(vk::raii::CommandBuffer& command_buffer)>;

/**
 * An image that's allocated on the GPU and that's bound to one of the slots on the descriptor set
 * when the image is deleted it marks itself so that the slot the image is bound to can be reused
 */
class VulkanImage {
  public:
    VulkanImage(VulkanRenderer& renderer, const ImageView& image);
    auto inner() const -> const vk::Image& { return *m_image; }
    auto inner_view() const -> const vk::ImageView& { return *m_image_view; }

    // this is to be called when the image is loaded by the scene and it is bound to the descriptor
    auto set_slot(uint32_t slot) -> void { m_bound_slot = slot; }

    // the creator of the image is responsible for running its commands
    auto has_command() const -> bool { return m_command.has_value(); }
    auto get_command() const -> const std::optional<VulkanImageCommandLambda>& { return m_command; }
    auto run_command(vk::raii::CommandBuffer& command_buffer) const -> void;

  private:
    VulkanRenderer& m_renderer;

    vma::raii::Image m_image = nullptr;
    vk::raii::ImageView m_image_view = nullptr;
    vma::raii::Buffer m_buffer = nullptr;

    uint32_t m_width = 0;
    uint32_t m_height = 0;
    vk::Format m_format = vk::Format::eUndefined;

    int32_t m_bound_slot = -1;

    std::optional<VulkanImageCommandLambda> m_command = std::nullopt;

    auto set_command(VulkanImageCommandLambda&& command) -> void { m_command = std::move(command); }

    auto allocate_image(const ImageView& image) -> void;
    auto allocate_image_buffer(const ImageView& image) -> void;
    auto copy_image_data_to_buffer(const ImageView& image) -> void;
    auto copy_buffer_to_image() -> void;
};
