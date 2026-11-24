#ifndef BASE_CODE_HPP

#define BASE_CODE_HPP

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>


#include "1_validationLayers.hpp"
#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <optional>

const uint32_t WIDTH  = 800;
const uint32_t HEIGHT = 600;

/*lass Instance
{

  public:

    Instance(vk_context &);
    ~Instance();
  
  private:

    vk_context &ctx;
};*/

class MyTriangleApp
{

  public:
    
    void    run();

  private:
    
    GLFWwindow*       window;
    ValidationLayers  layers;
    VkInstance        instance;
    

    void  initWindow();

    void  initVulkan();
    
    void  mainloop();

    void  cleanup();
    
    void  createInstance(ValidationLayers& layers);
};


#endif
