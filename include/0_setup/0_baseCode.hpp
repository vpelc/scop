#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <iostream>
#include <stdexcept>
#include <cstdlib>

const uint32_t WIDTH  = 800;
const uint32_t HEIGHT = 600;

const std::vector<const char*> validationLayers = 
{

}

class MyTriangleApp
{

  public:
    
    void    run();

  private:
    
    GLFWwindow* window;
    VkInstance  instance;

    void  initWindow();

    void  initVulkan();
    
    void  mainloop();

    void  cleanup();
  
};

