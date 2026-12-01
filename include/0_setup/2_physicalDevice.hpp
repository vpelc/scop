#ifndef PHYSICAL_DEVICE_HPP

#define	PHYSICAL_DEVICE_HPP

#include "../vk_context.hpp"
#include "../queueFamilies.hpp"

#include <iostream>
#include <vector>
#include <vulkan/vulkan_core.h>
#include <cstring>
#include <string>
#include <map>

class PhysicalDevice
{

	public:

		PhysicalDevice(vk_context &ctx);
	
		void	pickFirstSuitableDevice(std::vector<VkPhysicalDevice> devices);
		void	pickMostSuitableDevice(std::vector<VkPhysicalDevice> devices);

		bool	isDeviceSuitable(VkPhysicalDevice device);
		int		rateDeviceSuitability(VkPhysicalDevice device);

	private:
		vk_context	&ctx;
};




#endif
