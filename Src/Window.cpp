#include "Window.h"
#include <cstdio>
#include <cstring>
#include <string_view>
#include <sys/mman.h>

#include "Application.h"
#include "SharedMemory.h"
#include "wayland/wayland.h"
#include "xdg/xdg-shell-client-protocol.h"

namespace App
{
Window::Window()
    : m_title(""), m_height(0), m_width(0), m_event_handler(new EventHandler()), m_renderer(new Renderer::Renderer(m_title))
{
  m_event_handler->registerMouseCallBack(
      [this](struct mouse_event *e) { this->onMouseEvent(e); });
}

Window::~Window() {}

void Window::createWindow(std::string_view title, int height, int width)
{
  if (m_surface)
    return;

  m_title = title;
  m_height = height;
  m_width = width;

  m_surface =
      wl_compositor_create_surface(Application::getInstance()->m_compositor);
  m_surface_callback = wl_surface_frame(m_surface);
  m_xdg_surface = xdg_wm_base_get_xdg_surface(
      Application::getInstance()->m_xdg_base, m_surface);
  xdg_surface_add_listener(m_xdg_surface, &Wayland::g_xdg_surface_listener,
      this);
  m_surface_listener = {
    .done = Wayland::frame_done,
  };
  wl_callback_add_listener(m_surface_callback, &Wayland::g_surface_listener,
      (void *)this);

  m_toplevel = xdg_surface_get_toplevel(m_xdg_surface);
  xdg_toplevel_add_listener(m_toplevel, &Wayland::g_toplevel_listener, this);
  xdg_toplevel_set_title(m_toplevel, m_title.c_str());

  createOrRecreateBuffer();
  wl_surface_commit(m_surface);
}

int col = 0x00000000;
void Window::render(uint32_t time)
{
  uint32_t *pixels = (uint32_t *)&m_pool_data[m_height * m_width * 4 * 0];

  for (int y = 0; y < m_height; y++)
  {
    for (int x = 0; x < m_width; x++)
    {
      if (y <= 25)
        pixels[y * m_width + x] = 0xFF333333;
      else
        pixels[y * m_width + x] = col;
    }
  }

  col += 0x010101FF;

  if (col >= 0xFFFFFFFF)
    col = 0x0;

  int elapsed = time - m_last_frame_time;

  wl_surface_attach(m_surface, m_buffers[0], 0, 0);
  wl_surface_damage_buffer(m_surface, 0, 0, INT32_MAX, INT32_MAX);
  wl_surface_commit(m_surface);

  m_last_frame_time = time;
  if (m_first_frame)
    m_first_frame = false;
}

void Window::createOrRecreateBuffer()
{
  if (m_buffers[0])
  {
    for (int i = 0; i < sizeof(m_buffers) / sizeof(void *); i++)
      wl_buffer_destroy(m_buffers[i]);
  }

  const int stride = m_width * 4;
  const int pool_size = m_height * stride * 2;

  int fd = allocate_shm_file(pool_size);
  if (fd < 0)
  {
    fprintf(stderr, "Failed to Allocate the Shared Memory!\n");
    exit(-1);
  }
  m_pool_data = (uint8_t *)mmap(NULL, pool_size, PROT_READ | PROT_WRITE,
      MAP_SHARED, fd, 0);
  if (m_pool_data == MAP_FAILED)
  {
    fprintf(stderr, "Failed to map the pool data!");
  }

  m_pool = wl_shm_create_pool(Application::getInstance()->m_shm, fd, pool_size);
  if (!m_pool)
  {
    fprintf(stderr, "Failed to create Shared Memory Pool!\n");
    exit(-1);
  }

  for (int i = 0; i < sizeof(m_buffers) / sizeof(void *); i++)
  {
    int offset = m_height * stride * i;

    m_buffers[i] = wl_shm_pool_create_buffer(m_pool, offset, m_width, m_height,
        stride, WL_SHM_FORMAT_XRGB8888);
  }
}

void Window::setSize(int height, int width)
{
  if (m_height != height || m_width != width)
  {
    m_height = height;
    m_width = width;

    createOrRecreateBuffer();
  }
}

void Window::handleResize(uint32_t serial)
{
  bool onTopEdge = pointer_pos.y > -5 && pointer_pos.y < 10;
  bool onBottomEdge =
      pointer_pos.y < m_height + 5 && pointer_pos.y > m_height - 10;
  bool onLeftEdge = pointer_pos.x > -5 && pointer_pos.x < 10;
  bool onRightEdge =
      pointer_pos.x < m_width + 5 && pointer_pos.x > m_width - 10;

  if (onBottomEdge && onRightEdge)
  {
    xdg_toplevel_resize(m_toplevel, m_event_handler->m_seat, serial,
        XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM_RIGHT);
    return;
  }
  if (onBottomEdge && onLeftEdge)
  {
    xdg_toplevel_resize(m_toplevel, m_event_handler->m_seat, serial,
        XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM_LEFT);
    return;
  }
  if (onTopEdge && onRightEdge)
  {
    xdg_toplevel_resize(m_toplevel, m_event_handler->m_seat, serial,
        XDG_TOPLEVEL_RESIZE_EDGE_TOP_RIGHT);
    return;
  }
  if (onTopEdge && onLeftEdge)
  {
    xdg_toplevel_resize(m_toplevel, m_event_handler->m_seat, serial,
        XDG_TOPLEVEL_RESIZE_EDGE_TOP_LEFT);
    return;
  }

  if (onBottomEdge)
  {
    xdg_toplevel_resize(m_toplevel, m_event_handler->m_seat, serial,
        XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM);
    return;
  }
  if (onTopEdge)
  {
    xdg_toplevel_resize(m_toplevel, m_event_handler->m_seat, serial,
        XDG_TOPLEVEL_RESIZE_EDGE_TOP);
    return;
  }
  if (onRightEdge)
  {
    xdg_toplevel_resize(m_toplevel, m_event_handler->m_seat, serial,
        XDG_TOPLEVEL_RESIZE_EDGE_RIGHT);
    return;
  }
  if (onLeftEdge)
  {
    xdg_toplevel_resize(m_toplevel, m_event_handler->m_seat, serial,
        XDG_TOPLEVEL_RESIZE_EDGE_LEFT);
    return;
  }
}

void Window::onMouseEvent(struct mouse_event *e)
{
#ifdef Debug
  fprintf(stderr, "(%f, %f)\n", pointer_pos.x, pointer_pos.y);
#endif
  if (e->event_mask & mouse_event_mask::MOUSE_MOVE)
  {
    pointer_pos.x = wl_fixed_to_double(e->surface_x);
    pointer_pos.y = wl_fixed_to_double(e->surface_y);
  }

  if (e->event_mask & mouse_event_mask::MOUSE_CLICK)
  {
    switch (e->button)
    {
    case BTN_LEFT:
      if (pointer_pos.y <
          30) // 30 is the height of the window decorator + 5 pixels
        xdg_toplevel_move(m_toplevel, m_event_handler->m_seat, e->serial);
      handleResize(e->serial);
      break;
    case BTN_RIGHT:
      mouse_buttons = (e->state == WL_POINTER_BUTTON_STATE_PRESSED
                           ? mouse_buttons | RIGHT_BTN_DOWN
                           : mouse_buttons & ~(1 << 1));
      break;
    case BTN_MIDDLE:
      mouse_buttons = (e->state == WL_POINTER_BUTTON_STATE_PRESSED
                           ? mouse_buttons | MIDDLE_BTN_DOWN
                           : mouse_buttons & ~(1 << 2));
      break;
    default:
      fprintf(stderr, "Mouse button unsupported!");
    }
  }
}

} // namespace App