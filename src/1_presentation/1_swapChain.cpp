#include "1_swapChain.hpp"


SwapChainSupportDetails SwapChain::querySwapChainSupport
			(VkPhysicalDevice &device, VkSurfaceKHR &surface) 
{
    SwapChainSupportDetails details;
	vkGetPhysicalDeviceSurfaceCapabilitiesKHR
			(device, surface, &details.capabilities);

	uint32_t formatCount;
	vkGetPhysicalDeviceSurfaceFormatsKHR
			(device, surface, &formatCount, nullptr);
	if (formatCount != 0)
	{
		details.formats.resize(formatCount);
		vkGetPhysicalDeviceSurfaceFormatsKHR
				(device, surface, &formatCount, details.formats.data());
	}

	uint32_t presentModeCount;
	vkGetPhysicalDeviceSurfacePresentModesKHR
			(device, surface, &presentModeCount, nullptr);
	if (presentModeCount != 0)
	{
		details.presentModes.resize(presentModeCount);
		vkGetPhysicalDeviceSurfacePresentModesKHR
				(device, surface, &presentModeCount, details.presentModes.data());
	}

    return details;
}

VkSurfaceFormatKHR	chooseSwapSurfaceFormat
		(const std::vector<VkSurfaceFormatKHR>& availableFormats)
{
	for	(const auto& availableFormat : availableFormats)
	{
		if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB 
				&& availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
			return availableFormat;
	}
	return availableFormats[0];
}

VkPresentModeKHR	chooseSwapPresentMode
		(const std::vector<VkPresentModeKHR>& availablePresentModes)
{
	for (const auto& availablePresentMode : availablePresentModes) 
	{
		if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR)
			return availablePresentMode;
	}

	return VK_PRESENT_MODE_FIFO_KHR;
}


VkExtent2D chooseSwapExtent
	(const VkSurfaceCapabilitiesKHR& capabilities, GLFWwindow *window)
{
	if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
		return capabilities.currentExtent;

	int	width, height;
	glfwGetFramebufferSize(window, &width, &height);

	VkExtent2D actualExtent = {
		static_cast<uint32_t>(width),
		static_cast<uint32_t>(height)
	};

	actualExtent.width = std::clamp(actualExtent.width,
		capabilities.minImageExtent.width,
		capabilities.maxImageExtent.width);
	actualExtent.height = std::clamp(actualExtent.height,
		capabilities.minImageExtent.height,
		capabilities.maxImageExtent.height);
	
	return actualExtent;
}

SwapChain::SwapChain(vk_context &ctx, GLFWwindow *window) : ctx(ctx)
{
	SwapChainSupportDetails swapChainSupport = 
			querySwapChainSupport(ctx.physicalDevice, ctx.surface);

	surfaceFormat = chooseSwapSurfaceFormat(swapChainSupport.formats);

	presentMode = chooseSwapPresentMode(swapChainSupport.presentModes);

	extent = chooseSwapExtent(swapChainSupport.capabilities, window);

	imageCount = swapChainSupport.capabilities.minImageCount + 1;
	if (swapChainSupport.capabilities.maxImageCount > 0
			&& imageCount > swapChainSupport.capabilities.maxImageCount)
		imageCount = swapChainSupport.capabilities.maxImageCount;

	VkSwapchainCreateInfoKHR createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
	createInfo.surface = ctx.surface;

	createInfo.minImageCount = imageCount;
	createInfo.imageFormat = surfaceFormat.format;
	createInfo.imageColorSpace = surfaceFormat.colorSpace;
	createInfo.imageExtent = extent;
	createInfo.imageArrayLayers = 1;
	createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

	QueueFamilyIndices indices = findQueueFamilies(ctx.physicalDevice, ctx.surface);
	uint32_t queueFamilyIndices[] = {indices.graphicsFamily.value(), 
										indices.presentFamily.value()};
										
	if (indices.graphicsFamily != indices.presentFamily)
	{
		createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
		createInfo.queueFamilyIndexCount = 2;
		createInfo.pQueueFamilyIndices = queueFamilyIndices;
	}
	else
	{
		createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		createInfo.queueFamilyIndexCount = 0;
		createInfo.pQueueFamilyIndices = nullptr;
	}

	createInfo.preTransform = swapChainSupport.capabilities.currentTransform;

	createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;

	createInfo.presentMode = presentMode;
	createInfo.clipped = VK_TRUE;

	createInfo.oldSwapchain = VK_NULL_HANDLE;

	if (vkCreateSwapchainKHR(ctx.device, &createInfo, nullptr, &ctx.swapChain) 
			!= VK_SUCCESS)
		throw	std::runtime_error("failed to create swap chain!");

	vkGetSwapchainImagesKHR(ctx.device, ctx.swapChain, &imageCount, nullptr);
	swapChainImages.resize(imageCount);
	vkGetSwapchainImagesKHR(ctx.device, ctx.swapChain, &imageCount, swapChainImages.data());
}

SwapChain::~SwapChain() { vkDestroySwapchainKHR(ctx.device, ctx.swapChain, nullptr); }

VkSurfaceFormatKHR	SwapChain::getSurfaceFormat() { return this->surfaceFormat; }

VkPresentModeKHR	SwapChain::getPresentMode() { return this->presentMode; }

VkExtent2D	SwapChain::getExtent() { return this->extent; }

uint32_t	SwapChain::getImageCount() { return this->imageCount; }

std::vector<VkImage>	SwapChain::getSwapChainImages() { return this->swapChainImages; }