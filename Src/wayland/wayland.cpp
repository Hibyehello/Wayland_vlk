#include "wayland.h"
#include "xdg/xdg-shell-client-protocol.h"
#include <cassert>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include "Application.h"
#include "EventHandler.h"
#include "Window.h"

namespace App
{
namespace Wayland
{

const struct wl_registry_listener g_registry_listener = {
  .global = wl_registry_handle,
  .global_remove = wl_registry_remove
};

const struct xdg_wm_base_listener g_wm_base_listener = {
  .ping = xdg_wm_base_ping,
};

const struct xdg_toplevel_listener g_toplevel_listener = {
  .configure = xdg_toplevel_configure,
  .close = xdg_toplevel_close,
};

const struct xdg_surface_listener g_xdg_surface_listener = {
  .configure = xdg_surface_configure,
};

const struct wl_callback_listener g_surface_listener = {
  .done = frame_done,
};

const struct wl_seat_listener g_seat_listener = {
  .capabilities = Events::wl_seat_capabilities,
  .name = Events::wl_seat_name,
};

const struct wl_pointer_listener g_pointer_listener = {
  .enter = Events::mouse_enter,
  .leave = Events::mouse_leave,
  .motion = Events::mouse_move,
  .button = Events::mouse_click,
  .axis = Events::mouse_scroll,
  .frame = Events::mouse_frame,
  .axis_source = Events::mouse_scroll_start,
  .axis_stop = Events::mouse_scroll_end,
  .axis_discrete = Events::mouse_scroll_discrete,

};

const struct wl_keyboard_listener g_keyboard_listener = {
  .keymap = Events::keyboard_keymap,
  .enter = Events::keyboard_focus,
  .leave = Events::keyboard_focus_lose,
  .key = Events::keyboard_key,
  .modifiers = Events::keyboard_modifiers,
  .repeat_info = Events::keyboard_repeat_info,
};

// Todo give these their own file
static void wl_registry_handle(void *data, struct wl_registry *registry,
    uint32_t name, const char *interface, uint32_t version)
{
  Application *app = (Application *)data;
  if (strcmp(interface, wl_compositor_interface.name) == 0)
  {
    app->m_compositor = (wl_compositor *)wl_registry_bind(registry, name,
        &wl_compositor_interface, 4);
  }

  if (strcmp(interface, wl_shm_interface.name) == 0)
  {
    app->m_shm =
        (wl_shm *)wl_registry_bind(registry, name, &wl_shm_interface, 1);
  }

  if (strcmp(interface, xdg_wm_base_interface.name) == 0)
  {
    app->m_xdg_base = (xdg_wm_base *)wl_registry_bind(registry, name,
        &xdg_wm_base_interface, 1);
    xdg_wm_base_add_listener(app->m_xdg_base, &g_wm_base_listener, app);
  }

  if (strcmp(interface, wl_seat_interface.name) == 0)
  {
    EventHandler *handler = app->GetRootWindow()->GetEventHandler();
    handler->m_seat =
        (wl_seat *)wl_registry_bind(registry, name, &wl_seat_interface, 7);
    wl_seat_add_listener(handler->m_seat, &g_seat_listener, handler);
  }
}
static void wl_registry_remove(void *data, struct wl_registry *registry,
    uint32_t name)
{}

static void xdg_wm_base_ping(void *data, struct xdg_wm_base *xdg_wm_base,
    uint32_t serial)
{
  xdg_wm_base_pong(xdg_wm_base, serial);
}

static void xdg_toplevel_configure(void *data, struct xdg_toplevel *toplevel,
    int32_t width, int32_t height, struct wl_array *states)
{
  Window *window = (Window *)data;

  if (width == 0 || height == 0)
    return;

  window->setSize(height, width);
}

static void xdg_toplevel_close(void *data, struct xdg_toplevel *toplevel)
{
  Window *window = (Window *)data;

  window->close();
}

static void xdg_surface_configure(void *data, struct xdg_surface *xdg_surface,
    uint32_t serial)
{
  Window *window = (Window *)data;
  xdg_surface_ack_configure(xdg_surface, serial);

  if (window->isFirstFrame())
    window->render();
}

void frame_done(void *data, struct wl_callback *cb, uint32_t time)
{
  wl_callback_destroy(cb);

  Window *window = (Window *)data;

  cb = wl_surface_frame(window->getSurface());
  wl_callback_add_listener(cb, &g_surface_listener, window);

  window->render(time);
}

/**  */
namespace Events
{
void wl_seat_capabilities(void *data, struct wl_seat *wl_seat,
    uint32_t capabilities)
{
  EventHandler *handler = (EventHandler *)data;

  bool have_pointer = capabilities & WL_SEAT_CAPABILITY_POINTER;

  fprintf(stderr, "Checking Capabilites! %p\n", (handler->m_pointer));

  if (have_pointer && handler->m_pointer == nullptr)
  {
    fprintf(stderr, "Pointer Found!\n");
    handler->m_pointer = wl_seat_get_pointer(handler->m_seat);
    wl_pointer_add_listener(handler->m_pointer, &g_pointer_listener, handler);
  }
  else if (!have_pointer && handler->m_pointer != nullptr)
  {
    wl_pointer_release(handler->m_pointer);
    handler->m_pointer = nullptr;
  }

  bool have_keyboard = capabilities & WL_SEAT_CAPABILITY_KEYBOARD;

  if (have_keyboard && handler->m_keyboard == nullptr)
  {
    handler->m_keyboard = wl_seat_get_keyboard(handler->m_seat);
    wl_keyboard_add_listener(handler->m_keyboard, &g_keyboard_listener,
        handler);
  }
  else if (!have_keyboard && handler->m_keyboard != nullptr)
  {
    wl_keyboard_release(handler->m_keyboard);
    handler->m_keyboard = nullptr;
  }
}

static void mouse_enter(void *data, struct wl_pointer *pointer, uint32_t serial,
    struct wl_surface *surface, wl_fixed_t x, wl_fixed_t y)
{
  EventHandler *handler = (EventHandler *)data;
  handler->mouse_event.event_mask |= MOUSE_ENTER;
  handler->mouse_event.serial = serial;
  handler->mouse_event.surface_x = x;
  handler->mouse_event.surface_y = y;
}

static void mouse_leave(void *data, struct wl_pointer *pointer, uint32_t serial,
    struct wl_surface *surface)
{
  EventHandler *handler = (EventHandler *)data;
  handler->mouse_event.event_mask |= MOUSE_LEAVE;
  handler->mouse_event.serial = serial;
}

static void mouse_move(void *data, struct wl_pointer *pointer, uint32_t time,
    wl_fixed_t x, wl_fixed_t y)
{
  EventHandler *handler = (EventHandler *)data;
  handler->mouse_event.event_mask |= MOUSE_MOVE;
  handler->mouse_event.time = time;
  handler->mouse_event.surface_x = x;
  handler->mouse_event.surface_y = y;
}

static void mouse_click(void *data, struct wl_pointer *pointer, uint32_t serial,
    uint32_t time, uint32_t button, uint32_t state)
{
  EventHandler *handler = (EventHandler *)data;
  handler->mouse_event.event_mask |= MOUSE_CLICK;
  handler->mouse_event.time = time;
  handler->mouse_event.serial = serial;
  handler->mouse_event.button = button;
  handler->mouse_event.state = state;
}

static void mouse_scroll(void *data, struct wl_pointer *pointer, uint32_t time,
    uint32_t axis, wl_fixed_t value)
{
  EventHandler *handler = (EventHandler *)data;
  handler->mouse_event.event_mask |= MOUSE_SCROLL;
  handler->mouse_event.time = time;
  handler->mouse_event.axes[axis].valid = true;
  handler->mouse_event.axes[axis].value = value;
}

static void mouse_scroll_start(void *data, struct wl_pointer *pointer,
    uint32_t axis_source)
{
  EventHandler *handler = (EventHandler *)data;
  handler->mouse_event.event_mask |= MOUSE_SCROLL_START;
  handler->mouse_event.axis_source = axis_source;
}

static void mouse_scroll_end(void *data, struct wl_pointer *pointer,
    uint32_t time, uint32_t axis)
{
  EventHandler *handler = (EventHandler *)data;
  handler->mouse_event.event_mask |= MOUSE_SCROLL_STOP;
  handler->mouse_event.time = time;
  handler->mouse_event.axes[axis].valid = true;
}

static void mouse_scroll_discrete(void *data, struct wl_pointer *pointer,
    uint32_t axis, int32_t discrete)
{
  EventHandler *handler = (EventHandler *)data;
  handler->mouse_event.event_mask |= MOUSE_SCROLL_STOP;
  handler->mouse_event.axes[axis].valid = true;
  handler->mouse_event.axes[axis].discrete = discrete;
}

static void mouse_frame(void *data, struct wl_pointer *pointer)
{
  EventHandler *handler = (EventHandler *)data;
  handler->onMouseEvent(pointer);
}

static void keyboard_keymap(void *data, struct wl_keyboard *keyboard,
    uint32_t format, int32_t fd, uint32_t size)
{
  EventHandler *handler = (EventHandler *)data;
  assert(format == WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1);

  char *map_shm = (char *)mmap(NULL, size, PROT_READ, MAP_SHARED, fd, 0);
  assert(map_shm != MAP_FAILED);

  struct xkb_keymap *keymap = xkb_keymap_new_from_string(handler->m_xkb_context,
      map_shm, XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS);
  munmap(map_shm, size);
  close(fd);

  struct xkb_state *state = xkb_state_new(keymap);
  xkb_keymap_unref(handler->m_xkb_keymap);
  xkb_state_unref(handler->m_xkb_state);
  handler->m_xkb_keymap = keymap;
  handler->m_xkb_state = state;
}

static void keyboard_focus(void *data, struct wl_keyboard *keyboard,
    uint32_t serial, struct wl_surface *surface, struct wl_array *keys)
{
  EventHandler *handler = (EventHandler *)data;
  handler->onKeyboardFocus(keyboard, keys);
}

static void keyboard_key(void *data, struct wl_keyboard *keyboard,
    uint32_t serial, uint32_t time, uint32_t key, uint32_t state)
{
  EventHandler *handler = (EventHandler *)data;
  handler->onKeyEvent(keyboard, key, state);
}

static void keyboard_focus_lose(void *data, struct wl_keyboard *keyboard,
    uint32_t serial, struct wl_surface *surface)
{
  EventHandler *handler = (EventHandler *)data;
  handler->onKeyboardFocusLose(keyboard);
}

static void keyboard_modifiers(void *data, struct wl_keyboard *keyboard,
    uint32_t serial, uint32_t depressed, uint32_t latched, uint32_t locked,
    uint32_t group)
{
  EventHandler *handler = (EventHandler *)data;
  handler->onKeyboardModifiers(keyboard, depressed, latched, locked, group);
}

static void keyboard_repeat_info(void *data, struct wl_keyboard *keyboard,
    int32_t rate, int32_t delay)
{
  EventHandler *handler = (EventHandler *)data;
  handler->setKeyboardRepeatInfo(keyboard, rate, delay);
}

void wl_seat_name(void *data, struct wl_seat *wl_seat, const char *name)
{
#ifdef Debug
  fprintf(stderr, "seat name: %s\n", name);
#endif
}
} // namespace Events

} // namespace Wayland
} // namespace App