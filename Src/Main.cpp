#include "Application.h"
#include "Renderer/Renderer.h"

int main(int argc, char **args)
{
  auto app = App::Application::getInstance();

  app->createRootWindow("Wayland Vulkan Test", 400, 400);

  vulkan_test();

  return app->Run();
}