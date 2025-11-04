#include "Renderer.h"
#include <vector>
#include <vulkan/vulkan_core.h>

void vulkan_test()
{
  uint32_t extensionCount = 0;
  vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);

  fprintf(stderr, "%i vulkan extensions are supported!\n", extensionCount);

  glm::mat4 mat;
  glm::vec4 v;
  auto test = mat * v;
}

namespace App
{
namespace Renderer
{

Renderer::Renderer(std::string_view appName) : m_appName(appName) { createVkInstance(); }

void Renderer::createVkInstance()
{
  VkApplicationInfo info{};
  info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  info.pApplicationName = m_appName.c_str();
  info.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
  info.pEngineName = "No Engine";
  info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
  info.apiVersion = VK_API_VERSION_1_4;

  VkInstanceCreateInfo createInfo {};
  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &info;

  std::vector<const char*> supported_extensions;
  if(!getExtensionLists(&supported_extensions))
  {
    fprintf(stderr, "VULKAN: Unabled to get extensions, aborting...\n");
    abort();
  }
  createInfo.enabledExtensionCount = supported_extensions.size();
  createInfo.ppEnabledExtensionNames = supported_extensions.data();
  createInfo.enabledLayerCount = 0; // No Validation layers yet

  VkResult res = vkCreateInstance(&createInfo, nullptr, &m_vk_instance);
  if(res != VK_SUCCESS) {
    fprintf(stderr, "VULKAN: Failed to create Instance!\n");
    abort();
  }
}

bool Renderer::getExtensionLists(std::vector<const char*>* extension_list)
{
  uint32_t extensionCount = 0;
  VkResult res = vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
  if(res != VK_SUCCESS)
  {
    fprintf(stderr, "VULKAN: vkEnumerateInstanceExtensionProperties failed!\n");
    return false;
  }

  if(extensionCount == 0)
  {
    fprintf(stderr, "VULKAN: No Supported Extensions!\n");
    return false;
  }

  std::vector<VkExtensionProperties> available_extensions;
  res = vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, available_extensions.data());

  // For now I only support Vulkan and Wayland
  if(std::find(available_extensions.begin(), available_extensions.end(), "VK_KHR_wayland_surface") != available_extensions.end()) {
    extension_list->push_back("VK_KHR_wayland_surface");
  }

  return true;
}

} // namespace Renderer
} // namespace App