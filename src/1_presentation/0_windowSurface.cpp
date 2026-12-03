#include "1_presentation/0_windowSurface.hpp"

WindowSurface::WindowSurface(vk_context &ctx, GLFWwindow *window) : ctx(ctx)
{
	if(glfwCreateWindowSurface(ctx.instance, window, nullptr, &ctx.surface) != VK_SUCCESS)
		throw std::runtime_error("failed to create window surface!");
	
}

WindowSurface::~WindowSurface() { vkDestroySurfaceKHR(ctx.instance, ctx.surface, nullptr); }