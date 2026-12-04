#ifndef SWAP_CHAIN_HPP

#define	SWAP_CHAIN_HPP

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "vk_context.hpp"
#include "queueFamilies.hpp"

#include <vector>
#include <algorithm>
#include <limits>

struct SwapChainSupportDetails 
{
	VkSurfaceCapabilitiesKHR	capabilities;
	std::vector<VkSurfaceFormatKHR> formats;
	std::vector<VkPresentModeKHR> presentModes;
};

class SwapChain
{
	private:

		vk_context				&ctx;
		VkSurfaceFormatKHR		surfaceFormat;
		VkPresentModeKHR		presentMode;
		VkExtent2D				extent;
		uint32_t				imageCount;
		// VkSwapchainKHR			swapChain;
		std::vector<VkImage>	swapChainImages;
		
		public:
		
		VkSurfaceFormatKHR		getSurfaceFormat();
		VkPresentModeKHR		getPresentMode();
		VkExtent2D				getExtent();
		uint32_t				getImageCount();
		std::vector<VkImage>	getSwapChainImages();
		
		SwapChain(vk_context &, GLFWwindow *window);
		~SwapChain();
		static SwapChainSupportDetails querySwapChainSupport
			(VkPhysicalDevice &, VkSurfaceKHR &);

};




#endif