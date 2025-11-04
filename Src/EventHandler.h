#ifndef EVENTHANDLER_H
#define EVENTHANDLER_H

#include <cstdint>
#include <functional>
#include <linux/input-event-codes.h>
#include <vector>
#include <wayland-client-protocol.h>
#include <wayland-client.h>
#include <xkbcommon/xkbcommon.h>

namespace App
{
enum mouse_event_mask
{
  MOUSE_ENTER = 1 << 0,
  MOUSE_LEAVE = 1 << 1,
  MOUSE_MOVE = 1 << 2,
  MOUSE_CLICK = 1 << 3,
  MOUSE_SCROLL = 1 << 4,
  MOUSE_SCROLL_START = 1 << 5,
  MOUSE_SCROLL_STOP = 1 << 6,
  MOUSE_SCROLL_DISCRETE = 1 << 7,
};

enum mouse_button_mask
{
  LEFT_BTN_DOWN = 1 << 0,
  RIGHT_BTN_DOWN = 1 << 1,
  MIDDLE_BTN_DOWN = 1 << 2,
};

struct mouse_event
{
  uint32_t event_mask;
  wl_fixed_t surface_x, surface_y;
  uint32_t button, state;
  uint32_t time;
  uint32_t serial;
  struct
  {
    bool valid;
    wl_fixed_t value;
    int32_t discrete;
  } axes[2];
  uint32_t axis_source;
  uint16_t buttons_down;
};

class EventHandler
{
public:
  EventHandler();
  ~EventHandler() = default;

  void onMouseEvent(struct wl_pointer *pointer);
  void onKeyboardFocus(struct wl_keyboard *keyboard, struct wl_array *keys);
  void onKeyboardFocusLose(struct wl_keyboard *keyboard);
  void onKeyEvent(struct wl_keyboard *keyboard, uint32_t key, uint32_t state);
  void onKeyboardModifiers(struct wl_keyboard *keyboard, uint32_t depressed,
      uint32_t latched, uint32_t locked, uint32_t group);
  void setKeyboardRepeatInfo(struct wl_keyboard *keyboard, int32_t rate,
      int32_t delay);

  void registerMouseCallBack(std::function<void(struct mouse_event *)> cb);

public:
  struct wl_seat *m_seat;

  struct wl_keyboard *m_keyboard;
  struct xkb_state *m_xkb_state;
  struct xkb_context *m_xkb_context;
  struct xkb_keymap *m_xkb_keymap;

  struct wl_pointer *m_pointer;
  struct mouse_event mouse_event;

  std::vector<std::function<void(struct mouse_event *)>>
      *m_mouse_event_callbacks;
};

} // namespace App

#endif