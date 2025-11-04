#ifndef APPLICATION_H
#define APPLICATION_H

#include <wayland-client-protocol.h>
#include <wayland-client.h>

#include "Window.h"

namespace App
{

/**
 * @brief An Application Class to abstract away Wayland
 * @details **NOTE** Singleton class \n
 * The constructor is private
 */
class Application
{
public:
  ~Application();

  /**
   * @brief The main loop for Application
   *
   * @return int
   */
  int Run();

  void createRootWindow(std::string_view title, int height, int width);

  const Window *GetRootWindow() const { return m_window; };

  /**
   * @brief Get the static Instance object
   *
   * @return Application*
   */
  static Application *getInstance();

public:
  wl_display *m_display;
  wl_compositor *m_compositor;
  wl_shm *m_shm;
  xdg_wm_base *m_xdg_base;

private:
  Application();

private:
  Window *m_window;

  static Application *s_application;
};
} // Namespace App

#endif