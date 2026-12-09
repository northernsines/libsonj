#ifndef WIN_H
#define WIN_H

#include <stdbool.h>
#include "gfx2D.h"
#include <X11/Xlib.h>

//An abstract representation of a x11 window.
typedef struct {
    Framebuffer framebuf;
    bool minimized;
    bool focused;
    Display *x_dpy;
    Window x_win;
    XEvent x_event;
}Win;

Win* winCreate(size_t w, size_t h);
void winDestroy(Win* win);

void winPresent(Win* win);
bool winUpdate(Win* win);

#endif