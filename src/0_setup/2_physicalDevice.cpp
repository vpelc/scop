#include "0_setup/2_physicalDevice.hpp"

PhysicalDevice::PhysicalDevice(vk_context &ctx) : ctx(ctx)
{
	uint32_t deviceCount = 0;
	vkEnumeratePhysicalDevices(ctx.instance, &deviceCount, nullptr);

	if (deviceCount == 0)
		throw std::runtime_error("failed to find GPUs with Vulkan support!");

	std::vector<VkPhysicalDevice> devices(deviceCount);
	vkEnumeratePhysicalDevices(ctx.instance, &deviceCount, devices.data());
	
	pickMostSuitableDevice(devices, ctx.surface);

	VkPhysicalDeviceProperties	deviceProperties;
	vkGetPhysicalDeviceProperties(ctx.physicalDevice, &deviceProperties);

	std::cout << "Device picked : " << deviceProperties.deviceName << std::endl;
	
}
/*	Function that will check suitability of a physical device
		and return the most suitable one choosen via rating
	Used with rateDeviceSuitability() : rating designed in this function
*/

void	PhysicalDevice::pickMostSuitableDevice
			(std::vector<VkPhysicalDevice> devices, VkSurfaceKHR &surface)
{
	std::multimap<int, VkPhysicalDevice> candidates;

	for (const auto& device : devices) 
	{
		int score = rateDeviceSuitability(device, surface);
		candidates.insert(std::make_pair(score, device));
	}

	if (candidates.rbegin()->first > 0)
		ctx.physicalDevice = candidates.rbegin()->second;
	else
		throw std::runtime_error("failed to find a suitable GPU!");
}

int		PhysicalDevice::rateDeviceSuitability
			(VkPhysicalDevice device, VkSurfaceKHR &surface)
{
	VkPhysicalDeviceProperties	deviceProperties;
	VkPhysicalDeviceFeatures	deviceFeatures;

	vkGetPhysicalDeviceProperties(device, &deviceProperties);
	vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

	QueueFamilyIndices indices = findQueueFamilies(device, surface);

	bool extensionsSupported = checkDeviceExtensionSupport(device);

	bool swapChainAdequate = false;
	if (extensionsSupported)
	{
		SwapChainSupportDetails swapChainSupport = SwapChain::querySwapChainSupport(device, surface);
		swapChainAdequate = !swapChainSupport.formats.empty()
		&& !swapChainSupport.presentModes.empty();
	}

	int score = 0;

	if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
		score += 1000;
	
	score += deviceProperties.limits.maxImageDimension2D;

	if(!deviceFeatures.geometryShader || !indices.isComplete()
		|| !extensionsSupported || !swapChainAdequate)
		return 0;
	
	return score;
}


/*	Function that will check suitability of a physical device
		and return the first one found
	Used with isDeviceSuitable()		
*/
void	PhysicalDevice::pickFirstSuitableDevice
			(std::vector<VkPhysicalDevice> devices, VkSurfaceKHR &surface)
{

	for (const auto& device : devices)
	{
		if (isDeviceSuitable(device, surface)) 
		{
			ctx.physicalDevice = device;
			break;
		}
	}
	if (ctx.physicalDevice == VK_NULL_HANDLE)
		throw std::runtime_error("failed to find a suitable GPU!");
}

bool	PhysicalDevice::isDeviceSuitable
			(VkPhysicalDevice device, VkSurfaceKHR &surface)
{
	VkPhysicalDeviceProperties	deviceProperties;
	VkPhysicalDeviceFeatures	deviceFeatures;

	vkGetPhysicalDeviceProperties(device, &deviceProperties);
	vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

	QueueFamilyIndices indices = findQueueFamilies(device, surface);

	bool extensionsSupported = checkDeviceExtensionSupport(device);

	bool swapChainAdequate = false;
	if (extensionsSupported)
	{
		SwapChainSupportDetails swapChainSupport = SwapChain::querySwapChainSupport(device, surface);
		swapChainAdequate = !swapChainSupport.formats.empty()
		&& !swapChainSupport.presentModes.empty();
	}

	return deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU
		&& deviceFeatures.geometryShader && indices.isComplete() && extensionsSupported
		&& swapChainAdequate;
}

bool	PhysicalDevice::checkDeviceExtensionSupport(VkPhysicalDevice device)
{
	uint32_t extensionCount;
	vkEnumerateDeviceExtensionProperties(device, nullptr, 
						&extensionCount, nullptr);
	
	std::vector<VkExtensionProperties> availableExtensions(extensionCount);
	vkEnumerateDeviceExtensionProperties(device, nullptr,
						&extensionCount, availableExtensions.data());

	std::set<std::string> requiredExtensions(deviceExtensions.begin(),
												deviceExtensions.end());
	for (const auto& extension : availableExtensions){
		requiredExtensions.erase(extension.extensionName);
	}

	return requiredExtensions.empty();
}


QueueFamilyIndices	findQueueFamilies(VkPhysicalDevice &device, VkSurfaceKHR &surface)
{
	QueueFamilyIndices indices;

	uint32_t	queueFamilyCount = 0;
	vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

	std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
	vkGetPhysicalDeviceQueueFamilyProperties(device,
						&queueFamilyCount, queueFamilies.data());

	int i = 0; 
	for (const auto& queueFamily : queueFamilies) 
	{
		if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
			indices.graphicsFamily = i;
		VkBool32 presentSupport = false;
		vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);
		if (presentSupport)
			indices.presentFamily = i; 
		if (indices.isComplete())
		i++;
	}
	return indices;
}
