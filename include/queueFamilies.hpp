#ifndef QUEUE_FAMILIES_HPP

#define QUEUE_FAMILIES_HPP

#include <cstdint>
#include <optional>
#include <vector>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

struct QueueFamilyIndices
{
	std::optional<uint32_t>	graphicsFamily;
	
	bool isComplete() {
        return graphicsFamily.has_value();
    }
};

QueueFamilyIndices	findQueueFamilies(VkPhysicalDevice &);

#endif