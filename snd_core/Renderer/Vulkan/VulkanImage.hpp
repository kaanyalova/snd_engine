#pragma once
#include <functional>
#include <optional>
#include <vk_mem_alloc_raii.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

#include "VulkanCommandBuffer.hpp"
#include "snd_core/Image/Image.hpp"

class VulkanRenderer;

using VulkanImageCommandLambda = std::function<void(const vk::CommandBuffer& command_buffer)>;

/**
 * An image that's allocated on the GPU and that's bound to one of the slots on the descriptor set
 * when the image is deleted it marks itself so that the slot the image is bound to can be reused
 */
class VulkanImage {
  public:
    VulkanImage(VulkanRenderer& renderer, ImageLayout layout);
    auto inner() const -> const vk::Image& { return *m_image; }
    auto inner_view() const -> const vk::ImageView& { return *m_image_view; }

    auto load_image(const vk::CommandBuffer& command_buffer, ImageView image_view) -> void;

    // this is to be called when the image is loaded by the scene and it is bound to the descriptor
    auto set_slot(uint32_t slot) -> void { m_bound_slot = slot; }

    VulkanImage(VulkanImage&&) noexcept = default;
    ~VulkanImage();

  private:
    VulkanRenderer& m_renderer;

    vma::raii::Image m_image = nullptr;
    vk::raii::ImageView m_image_view = nullptr;
    vma::raii::Buffer m_buffer = nullptr;

    uint32_t m_width = 0;
    uint32_t m_height = 0;
    vk::Format m_format = vk::Format::eUndefined;

    int32_t m_bound_slot = -1;

    ImageLayout m_layout = {};

    std::optional<ImageView> m_image_data_view = std::nullopt;

    auto allocate_image() -> void;
    auto allocate_image_buffer(const ImageLayout& image) -> void;
    auto copy_image_data_to_buffer(const ImageView& image) -> void;
    auto copy_buffer_to_image(const vk::CommandBuffer& command_buffer) -> void;
};
