/*!
 * @file vma_Impl.cpp
 * @author Machillka (machillka2007@gmail.com)
 * @brief VulkanMemoryAllocator 的唯一实现翻译单元。
 *
 * VMA 通过 volk 动态加载 Vulkan 入口，不静态链接 Vulkan Loader：
 * `VMA_STATIC_VULKAN_FUNCTIONS=0` + `VMA_DYNAMIC_VULKAN_FUNCTIONS=1`，
 * 实际函数指针由 `VulkanRHIDevice::CreateAllocator` 通过 `VmaVulkanFunctions` 传入。
 * @version 0.2
 * @date 2026-12-08
 *
 * @copyright Copyright (c) 2026
 *
 */

// volk.h 必须先于 VMA 头文件，确保 VK_NO_PROTOTYPES 生效。
#include <volk.h>

#define VMA_IMPLEMENTATION

#include <vk_mem_alloc.h>
