#ifndef WINDOW_H
#define WINDOW_H

#include <string>
#include <vector>
#include <wayland-client-protocol.h>
#include <wayland-client.h>

#include "EventHandler.h"
#include "Renderer/Renderer.h"
#include "xdg/xdg-shell-client-protocol.h"

namespace App
{

class Window
{
public:
  Window();
  ~Window();

  void createWindow(std::string_view title, int height, int width);
  int createChildWindow();

  void render(uint32_t time = 0);

  void setTitle(std::string_view title);
  void setSize(int height, int width);
  void moveWindow(mouse_event *e);

  wl_surface *getSurface() const { return m_surface; }
  EventHandler *GetEventHandler() const { return m_event_handler; }
  bool isFirstFrame() { return m_first_frame; }

  void close() { shutdown = true; }

  void onMouseEvent(struct mouse_event *e);

private:
  void createOrRecreateBuffer();
  void handleResize(uint32_t serial);

private:
  std::string m_title;
  unsigned int m_height;
  unsigned int m_width;
  uint32_t m_last_frame_time;
  bool m_first_frame = true;
  bool shutdown = false;

  uint16_t mouse_buttons;
  struct
  {
    double x, y;
  } pointer_pos;

  struct wl_shm_pool *m_pool;
  uint8_t *m_pool_data;
  struct wl_surface *m_surface;
  struct wl_buffer *m_buffers[2];
  struct wl_callback *m_surface_callback;
  struct wl_callback_listener m_surface_listener;

  struct xdg_surface *m_xdg_surface;
  struct xdg_toplevel *m_toplevel;

  std::vector<Window> children;
  EventHandler *m_event_handler;
  Renderer::Renderer* m_renderer;
};

} // namespace App

#endif // WINDOW_H