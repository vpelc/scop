#ifndef LOGICAL_DEVICE_HPP

#define LOGICAL_DEVICE_HPP

#include "vk_context.hpp"
#include "queueFamilies.hpp"
#include "1_validationLayers.hpp"
#include "2_physicalDevice.hpp"

#include <set>

class LogicalDevice
{
	
	private:

		vk_context	&ctx;

	public:

		LogicalDevice(vk_context &ctx);
		~LogicalDevice();


};


#endif