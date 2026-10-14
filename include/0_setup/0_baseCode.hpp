#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <iostream>
#include <stdexcept>
#include <cstdlib>

const uint32_t WIDTH = 800;
const uint32_t HEIGHT = 600;

class MyTriangleApp
{

  public:
    
    void    run();

  private:
    
    GLFWwindow* window;

    void  initWindow();

    void  initVulkan();
    
    void  mainloop();

    void cleanup();
  
};

