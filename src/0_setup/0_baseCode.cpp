#include "../../include/0_setup/0_baseCode.hpp"

void  MyTriangleApp::run()
{
  initWindow();
  initVulkan();
  mainloop();
  cleanup();
}


void  MyTriangleApp::initWindow()
{
  glfwInit();

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
  
  window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan", nullptr, nullptr);
}

void  MyTriangleApp::initVulkan()
{

}

void  MyTriangleApp::mainloop()
{
  while (!glfwWindowShouldClose(window)) 
  {
    glfwPollEvents();
  }
}

void  MyTriangleApp::cleanup()
{
  glfwDestroyWindow(window);

  glfwTerminate();
}
