#include "../include/0_setup/0_baseCode.hpp"

int main (int argc, char *argv[]) 
{

  if (argc)
    argv[1] = nullptr;

  MyTriangleApp app;

  try {
    app.run();
  }
  catch (const std::exception& e) {
    std::cerr << e.what() << std::endl;
    return  EXIT_FAILURE;
  }
  return EXIT_SUCCESS; 
  }
