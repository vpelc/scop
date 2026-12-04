#include "0_setup/3_logicalDevice.hpp"

LogicalDevice::LogicalDevice(vk_context &ctx) : ctx(ctx)
{
	QueueFamilyIndices indices = findQueueFamilies(ctx.physicalDevice, ctx.surface);

	

	std::vector<VkDeviceQueueCreateInfo> queueCreateInfos_v;
	std::set<uint32_t> uniqueQueueFamilies = {indices.graphicsFamily.value(),
												indices.presentFamily.value()};
	
	float queuePriority = 1.0f;
	
	for (uint32_t queueFamily : uniqueQueueFamilies)
	{
		VkDeviceQueueCreateInfo queueCreateInfo{};
		queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
		queueCreateInfo.queueFamilyIndex = queueFamily;
		queueCreateInfo.queueCount = 1;
		queueCreateInfo.pQueuePriorities = &queuePriority;
		queueCreateInfos_v.push_back(queueCreateInfo);
	}


	VkPhysicalDeviceFeatures deviceFeatures{};

	VkDeviceCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos_v.size());
	createInfo.pQueueCreateInfos = queueCreateInfos_v.data();

	createInfo.pEnabledFeatures = &deviceFeatures;

	createInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
	createInfo.ppEnabledExtensionNames = deviceExtensions.data();

	if (enableValidationLayers)
	{
		createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
		createInfo.ppEnabledLayerNames = validationLayers.data();
	}
	else
		createInfo.enabledLayerCount = 0;
	
	if (vkCreateDevice(ctx.physicalDevice, &createInfo, nullptr, &ctx.device) != VK_SUCCESS)
		throw std::runtime_error("failed to create logical device!");

	vkGetDeviceQueue(ctx.device, indices.graphicsFamily.value(), 0, &ctx.graphicQueue);
	vkGetDeviceQueue(ctx.device, indices.presentFamily.value(), 0, &ctx.presentQueue);
}

LogicalDevice::~LogicalDevice() { vkDestroyDevice(ctx.device, nullptr); }