#ifndef BASE_CODE_HPP

#define BASE_CODE_HPP

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>


#include "1_validationLayers.hpp"
#include "2_physicalDevice.hpp"
#include "3_logicalDevice.hpp"
#include "0_windowSurface.hpp"
#include "1_swapChain.hpp"
#include "2_imageView.hpp"
#include "vk_context.hpp"

#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <optional>

const uint32_t WIDTH  = 800;
const uint32_t HEIGHT = 600;

class Instance
{

  public:

    Instance(vk_context &, ValidationLayers &);
    ~Instance();
  
  private:

    vk_context &ctx;
};

class MyTriangleApp
{

  private:
    
    GLFWwindow*             window;
    vk_context              ctx;
    std::optional<Instance> instance;
    ValidationLayers        layers;
    std::optional<PhysicalDevice> physicalDevice;
    std::optional<LogicalDevice>  logicalDevice;
    std::optional<WindowSurface>  windowSurface;
    std::optional<SwapChain>      swapChain;
    std::optional<ImageView>      imageView;

    void  initWindow();

    void  initVulkan();
    
    void  mainloop();

    void  cleanup();
    
    // void  createInstance(ValidationLayers& layers); 
    
  public:
    
    void    run();
};


#endif
