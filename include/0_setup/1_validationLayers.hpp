#ifndef VALIDATTION_LAYERS_HPP

#define VALIDATTION_LAYERS_HPP

#include <iostream>
#include <vector>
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

    bool                      checkValidationLayerSupport();
    std::vector<const char*>  getRequiredExtensions();
  private:

      

};


#endif // VALIDATTION_LAYERS_HPP


