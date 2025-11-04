#ifndef WAYLAND_H
#define WAYLAND_H

#include <cstdint>
#include <wayland-client-protocol.h>
#include <wayland-client.h>

#include "xdg/xdg-shell-client-protocol.h"

namespace App
{
namespace Wayland
{
static void wl_registry_handle(void *data, struct wl_registry *registry,
    uint32_t name, const char *interface, uint32_t version);
static void wl_registry_remove(void *data, struct wl_registry *registry,
    uint32_t name);

static void xdg_wm_base_ping(void *data, struct xdg_wm_base *xdg_wm_base,
    uint32_t serial);

static void xdg_toplevel_configure(void *data, struct xdg_toplevel *toplevel,
    int32_t width, int32_t height, struct wl_array *states);
static void xdg_toplevel_close(void *data, struct xdg_toplevel *toplevel);

static void xdg_surface_configure(void *data, struct xdg_surface *xdg_surface,
    uint32_t serial);

extern void frame_done(void *data, struct wl_callback *cb, uint32_t time);

namespace Events
{

extern void wl_seat_capabilities(void *data, struct wl_seat *wl_seat,
    uint32_t capabilities);

extern void wl_seat_name(void *data, struct wl_seat *wl_seat, const char *name);

static void mouse_enter(void *data, struct wl_pointer *pointer, uint32_t serial,
    struct wl_surface *surface, wl_fixed_t x, wl_fixed_t y);
static void mouse_leave(void *data, struct wl_pointer *pointer, uint32_t serial,
    struct wl_surface *surface);
static void mouse_move(void *data, struct wl_pointer *pointer, uint32_t time,
    wl_fixed_t x, wl_fixed_t y);
static void mouse_click(void *data, struct wl_pointer *pointer, uint32_t serial,
    uint32_t time, uint32_t button, uint32_t state);
static void mouse_scroll(void *data, struct wl_pointer *pointer, uint32_t time,
    uint32_t axis, wl_fixed_t value);
static void mouse_scroll_start(void *data, struct wl_pointer *pointer,
    uint32_t axis_source);
static void mouse_scroll_end(void *data, struct wl_pointer *pointer,
    uint32_t time, uint32_t axis);
static void mouse_scroll_discrete(void *data, struct wl_pointer *pointer,
    uint32_t axis, int32_t discrete);
static void mouse_frame(void *data, struct wl_pointer *pointer);

static void keyboard_keymap(void *data, struct wl_keyboard *keyboard,
    uint32_t format, int32_t fd, uint32_t size);
static void keyboard_focus(void *data, struct wl_keyboard *keyboard,
    uint32_t serial, struct wl_surface *surface, struct wl_array *keys);
static void keyboard_key(void *data, struct wl_keyboard *keyboard,
    uint32_t serial, uint32_t time, uint32_t key, uint32_t state);
static void keyboard_focus_lose(void *data, struct wl_keyboard *keyboard,
    uint32_t serial, struct wl_surface *surface);
static void keyboard_modifiers(void *data, struct wl_keyboard *keyboard,
    uint32_t serial, uint32_t depressed, uint32_t latched, uint32_t locked,
    uint32_t group);
static void keyboard_repeat_info(void *data, struct wl_keyboard *keyboard,
    int32_t rate, int32_t delay);
} // namespace Events

extern const struct wl_registry_listener g_registry_listener;
extern const struct xdg_wm_base_listener g_wm_base_listener;
extern const struct xdg_toplevel_listener g_toplevel_listener;
extern const struct xdg_surface_listener g_xdg_surface_listener;
extern const struct wl_callback_listener g_surface_listener;
extern const struct wl_seat_listener g_seat_listener;
extern const struct wl_pointer_listener g_pointer_listener;
extern const struct wl_keyboard_listener g_keyboard_listener;
} // namespace Wayland
} // namespace App

#endif