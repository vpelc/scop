#ifndef	IMAGE_VIEW_HPP

#define IMAGE_VIEW_HPP

#include "vk_context.hpp"
#include "1_swapChain.hpp"

#include <vector>
#include <stdexcept>

class ImageView
{
	private:
	
		vk_context		&ctx;
		std::vector<VkImageView>	swapChainImageViews;
	
	public:
		
		ImageView(vk_context &, SwapChain &s);
		~ImageView();
};



#endif