#include "0_setup/2_physicalDevice.hpp"

PhysicalDevice::PhysicalDevice(vk_context &ctx) : ctx(ctx)
{
	uint32_t deviceCount = 0;
	vkEnumeratePhysicalDevices(ctx.instance, &deviceCount, nullptr);

	if (deviceCount == 0)
		throw std::runtime_error("failed to find GPUs with Vulkan support!");

	std::vector<VkPhysicalDevice> devices(deviceCount);
	vkEnumeratePhysicalDevices(ctx.instance, &deviceCount, devices.data());
	
	pickMostSuitableDevice(devices);

	VkPhysicalDeviceProperties	deviceProperties;
	vkGetPhysicalDeviceProperties(ctx.physicalDevice, &deviceProperties);

	std::cout << "Device picked : " << deviceProperties.deviceName << std::endl;
	
}
/*	Function that will check suitability of a physical device
		and return the most suitable one choosen via rating
	Used with rateDeviceSuitability() : rating designed in this function
*/

void	PhysicalDevice::pickMostSuitableDevice(std::vector<VkPhysicalDevice> devices)
{
	std::multimap<int, VkPhysicalDevice> candidates;

	for (const auto& device : devices) 
	{
		int score = rateDeviceSuitability(device);
		candidates.insert(std::make_pair(score, device));
	}

	if (candidates.rbegin()->first > 0)
		ctx.physicalDevice = candidates.rbegin()->second;
	else
		throw std::runtime_error("failed to find a suitable GPU!");
}

int		PhysicalDevice::rateDeviceSuitability(VkPhysicalDevice device)
{
	VkPhysicalDeviceProperties	deviceProperties;
	VkPhysicalDeviceFeatures	deviceFeatures;

	vkGetPhysicalDeviceProperties(device, &deviceProperties);
	vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

	QueueFamilyIndices indices = findQueueFamilies(device);

	int score = 0;

	if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
		score += 1000;
	
	score += deviceProperties.limits.maxImageDimension2D;

	if(!deviceFeatures.geometryShader || !indices.isComplete())
		return 0;
	
	return score;
}


/*	Function that will check suitability of a physical device
		and return the first one found
	Used with isDeviceSuitable()		
*/
void	PhysicalDevice::pickFirstSuitableDevice(std::vector<VkPhysicalDevice> devices)
{

	for (const auto& device : devices)
	{
		if (isDeviceSuitable(device)) 
		{
			ctx.physicalDevice = device;
			break;
		}
	}
	if (ctx.physicalDevice == VK_NULL_HANDLE)
		throw std::runtime_error("failed to find a suitable GPU!");
}

bool	PhysicalDevice::isDeviceSuitable(VkPhysicalDevice device)
{
	VkPhysicalDeviceProperties	deviceProperties;
	VkPhysicalDeviceFeatures	deviceFeatures;

	vkGetPhysicalDeviceProperties(device, &deviceProperties);
	vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

	QueueFamilyIndices indices = findQueueFamilies(device);


	return deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU
		&& deviceFeatures.geometryShader && indices.isComplete();
}

QueueFamilyIndices	findQueueFamilies(VkPhysicalDevice &device)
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
		if (indices.isComplete())
		i++;
	}
	return indices;
}
