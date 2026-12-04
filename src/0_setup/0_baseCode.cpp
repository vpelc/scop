#include "0_setup/0_baseCode.hpp"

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
  instance.emplace(ctx, layers);
  layers.setupDebugMessenger(ctx.instance);
  windowSurface.emplace(ctx, window);
  physicalDevice.emplace(ctx);
  logicalDevice.emplace(ctx);
  swapChain.emplace(ctx, window);
  imageView.emplace(ctx, *swapChain);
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
  // vkDestroyInstance(instance, nullptr); //should be destroyed last

  glfwDestroyWindow(window);

  glfwTerminate();
}

// void  MyTriangleApp::createInstance( ValidationLayers &layers)
Instance::Instance(vk_context &ctx, ValidationLayers &layers) : ctx(ctx)
{
  if (enableValidationLayers && !layers.checkValidationLayerSupport()) 
  {
      throw std::runtime_error("validation layers requested, but not available!");
  }

  VkApplicationInfo appInfo{};
  appInfo.sType               = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName    = "Hello Triangle";
  appInfo.applicationVersion  = VK_MAKE_VERSION(1, 0, 0);
  appInfo.pEngineName         = "No Engine";
  appInfo.engineVersion       = VK_MAKE_VERSION(1, 0, 0);
  appInfo.apiVersion          = VK_API_VERSION_1_0;

  VkInstanceCreateInfo createInfo{};
  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &appInfo;

  auto extensions = layers.getRequiredExtensions();
  createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
  createInfo.ppEnabledExtensionNames = extensions.data();

  VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
  if (enableValidationLayers)
  {
    createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
    createInfo.ppEnabledLayerNames = validationLayers.data();

    layers.populateDebugMessengerCreateInfo(debugCreateInfo);
    createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT*) &debugCreateInfo;
  }
  else 
  {
    createInfo.enabledLayerCount = 0;

    createInfo.pNext = nullptr;
  }

  if ( vkCreateInstance(&createInfo, nullptr, &ctx.instance) != VK_SUCCESS)
    throw std::runtime_error("failed to create instance!");
}

Instance::~Instance() { vkDestroyInstance(ctx.instance, nullptr); }
