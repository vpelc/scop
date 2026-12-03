#ifndef	WINDOW_SURFACE_HPP

#define	WINDOW_SURFACE_HPP

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>


#include "vk_context.hpp"

#include <stdexcept>

class WindowSurface
{
	private:

		vk_context	&ctx;

	public:
		WindowSurface(vk_context &ctx, GLFWwindow *window);
		~WindowSurface();
};



#endif