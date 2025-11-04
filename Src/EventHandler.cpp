#include "EventHandler.h"
#include <cstdio>
#include <cstring>
#include <wayland-client-protocol.h>

#define BYTE_TO_BINARY_PATTERN "%c%c%c%c"
#define BYTE_TO_BINARY(byte)                                                   \
  ((byte) & 0x08 ? '1' : '0'), ((byte) & 0x04 ? '1' : '0'),                    \
      ((byte) & 0x02 ? '1' : '0'), ((byte) & 0x01 ? '1' : '0')

namespace App
{
EventHandler::EventHandler()
{
  m_xkb_context = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
  m_mouse_event_callbacks =
      new std::vector<std::function<void(struct mouse_event *)>>();
}

void EventHandler::onMouseEvent(struct wl_pointer *pointer)
{
  for (auto &cb : *m_mouse_event_callbacks)
  {
    cb(&mouse_event);
  }

  memset(&mouse_event, 0, sizeof(mouse_event));
}

void EventHandler::onKeyboardFocus(struct wl_keyboard *keyboard,
    struct wl_array *keys)
{
  fprintf(stderr, "Keyboard focused!\n");
}
void EventHandler::onKeyboardFocusLose(struct wl_keyboard *keyboard)
{
  fprintf(stderr, "Keyboard lost focus!\n");
}
void EventHandler::onKeyEvent(struct wl_keyboard *keyboard, uint32_t key,
    uint32_t state)
{
  fprintf(stderr, "Key Event!\n");
}
void EventHandler::onKeyboardModifiers(struct wl_keyboard *keyboard,
    uint32_t depressed, uint32_t latched, uint32_t locked, uint32_t group)
{
  fprintf(stderr, "Keyboard modifier event!\n");
}
void EventHandler::setKeyboardRepeatInfo(struct wl_keyboard *keyboard,
    int32_t rate, int32_t delay)
{
  fprintf(stderr, "Keyboard repeat info!\n");
}

void EventHandler::registerMouseCallBack(
    std::function<void(struct mouse_event *)> cb)
{
  m_mouse_event_callbacks->push_back(cb);
}
} // namespace App