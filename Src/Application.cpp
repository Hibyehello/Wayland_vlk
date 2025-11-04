#include "Application.h"
#include "wayland/wayland.h"

#include <cstddef>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>

namespace App
{
Application::Application() : m_window(new Window())
{
  m_display = wl_display_connect(NULL);
  if (!m_display)
  {
    fprintf(stderr, "Failed to connect to the Wayland Display!\n");
    exit(-1);
  }

  struct wl_registry *registry = wl_display_get_registry(m_display);
  wl_registry_add_listener(registry, &Wayland::g_registry_listener, this);
  wl_display_roundtrip(m_display);

#if defined(Debug)
  fprintf(stderr, "Connection established!\n");
#endif
}

Application::~Application()
{
  wl_display_disconnect(m_display);

  delete m_window;
  delete s_application;
}

int Application::Run()
{
  while (wl_display_dispatch(m_display)) {}
  return 0;
}

void Application::createRootWindow(std::string_view title, int height,
    int width)
{
  m_window->createWindow(title, height, width);
}

Application *Application::getInstance()
{
  if (s_application == nullptr)
    s_application = new Application();

  return s_application;
}

Application *Application::s_application = nullptr;
} // namespace App