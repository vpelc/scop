#ifndef SWAP_CHAIN_HPP

#define	SWAP_CHAIN_HPP

#include "vk_context.hpp"

#include <vector>

struct SwapChainSupportDetails 
{
	VkSurfaceCapabilitiesKHR	capabilities;
	std::vector<VkSurfaceFormatKHR> formats;
	std::vector<VkPresentModeKHR> presentModes;
};

class SwapChain
{
	private:

		vk_context	&ctx;

	public:

		SwapChain();
		static SwapChainSupportDetails querySwapChainSupport
			(VkPhysicalDevice &, VkSurfaceKHR &);

};




#endif