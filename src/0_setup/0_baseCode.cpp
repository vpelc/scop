#include "../../include/0_setup/0_baseCode.hpp"

void  MyTriangleApp::run()
{
  initWindow();
  initVulkan();
  mainloop();
  cleanup();
}

void  createInstance()
{
  VkApplicationInfo appInfo{};
  appInfo.sType               = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName    = "Hello Triangle";
  appInfo.applicationVersion  = VK_MAKE_VERSION(1, 0, 0);
  appInfo.pEngineName         = "No Engine";
  appInfo.engineVersion       = VK_MAKE_VERSION(1, 0, 0);
  appInfo.apiVersion          = VK_API_VERSION_1_0;

  VkInstanceCreateInfo createInfo{};
  createInfo.sType            = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &appInfo;

  uint32_t      glfwExtensionCount = 0;
  const char**  glfwExtensions;

  glfwExtensions  = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
  
  createInfo.enabledExtensionCount    = glfwExtensionCount;
  createInfo.ppEnabledExtensionNames  = glfwExtensions;
  createInfo.enabledLayerCount        = 0;

  // VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);
  if ( vkCreateInstance(&createInfo, nullptr, &instance))
    throw std::runtime_error("failed to create instance!");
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
  createInstance();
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
  vkDestroyInstance(instance, nullptr); //should be destroyed last

  glfwDestroyWindow(window);

  glfwTerminate();
}
