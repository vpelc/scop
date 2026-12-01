#ifndef LOGICAL_DEVICE_HPP

#define LOGICAL_DEVICE_HPP

#include "vk_context.hpp"
#include "queueFamilies.hpp"
#include "1_validationLayers.hpp"


class LogicalDevice
{
	public:

		LogicalDevice(vk_context &ctx);
		~LogicalDevice();

	private:

		vk_context	&ctx;
};


#endif