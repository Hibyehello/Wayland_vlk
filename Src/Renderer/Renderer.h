#include "glm/glm/glm.hpp"

#include <string_view>
#include <string>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>

extern void vulkan_test();

namespace App
{
namespace Renderer
{

class Renderer
{
public:
  Renderer(std::string_view appName);
  ~Renderer() = default;

private:
  void createVkInstance();
  bool getExtensionLists(std::vector<const char*>* extension_list);

private:
  VkInstance m_vk_instance;
  std::string m_appName;

};

} // namespace Renderer
} // namespace App