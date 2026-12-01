#ifndef VALIDATTION_LAYERS_HPP

#define VALIDATTION_LAYERS_HPP

#include <iostream>
#include <vector>
#include <stdexcept>
#include <vulkan/vulkan_core.h>
#include <cstring>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

const std::vector<const char*> validationLayers = { 
      "VK_LAYER_KHRONOS_validation" 
};

#ifdef NDEBUG
  constexpr bool enableValidationLayers = false;
#else 
  constexpr bool enableValidationLayers = true;
#endif //NDEBUG



class ValidationLayers
{
  
  
  public:
  
                              ~ValidationLayers();
    bool                      checkValidationLayerSupport();
    std::vector<const char*>  getRequiredExtensions();
    void                      setupDebugMessenger(const VkInstance);
    void                      populateDebugMessengerCreateInfo(
                                  VkDebugUtilsMessengerCreateInfoEXT& createInfo);
    VkResult                  CreateDebugUtilsMessengerEXT(VkInstance instance, 
                                  const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, 
                                  const VkAllocationCallbacks* pAllocator, 
                                  VkDebugUtilsMessengerEXT* pDebugMessenger);
    void                      DestroyDebugUtilsMessengerEXT(VkInstance instance, 
                                  VkDebugUtilsMessengerEXT debugMessenger, 
                                  const VkAllocationCallbacks* pAllocator);


  private:
    VkInstance                instance        = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT  debugMessenger  = VK_NULL_HANDLE;

      

};


#endif // VALIDATTION_LAYERS_HPP


