#ifndef PHYSICAL_DEVICE_HPP

#define	PHYSICAL_DEVICE_HPP

#include "vk_context.hpp"
#include "queueFamilies.hpp"
#include "1_swapChain.hpp"

#include <iostream>
#include <vector>
#include <vulkan/vulkan_core.h>
#include <cstring>
#include <string>
#include <map>
#include <set>

inline const std::vector<const char *> deviceExtensions = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME};

class PhysicalDevice
{
	private:
		vk_context	&ctx;

	public:

		PhysicalDevice(vk_context &ctx);
	
		void	pickFirstSuitableDevice(std::vector<VkPhysicalDevice> devices, VkSurfaceKHR &surface);
		void	pickMostSuitableDevice(std::vector<VkPhysicalDevice> devices, VkSurfaceKHR &surface);

		bool	isDeviceSuitable(VkPhysicalDevice device, VkSurfaceKHR &surface);
		int		rateDeviceSuitability(VkPhysicalDevice device, VkSurfaceKHR &surface);

		bool	checkDeviceExtensionSupport(VkPhysicalDevice device);

};




#endif
