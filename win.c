#include "win.h"
#include <X11/X.h>
#include <stdint.h>
#include <stdlib.h>
#include <X11/Xlib.h>


Win* winCreate(size_t w, size_t h) {
    Win* win = malloc(sizeof(Win));
    if(!win) return NULL;
    win->x_dpy = XOpenDisplay(NULL);
    XSynchronize(win->x_dpy, True);
    if(!win->x_dpy) {
        free(win);
        return NULL;
    }
    win->x_win = XCreateSimpleWindow(
        win->x_dpy,                     // display
        DefaultRootWindow(win->x_dpy),  // parent
        0, 0,                           // Initial coordinates
        w, h,                           // Initial dimensions
        0,                              // Border width
        0,                              // Border pixel color
        WhitePixel(win->x_dpy, 0)       // Background pixel color
    );
    win->framebuf.framebuf = malloc((w*h) * sizeof(uint32_t));
    XMapWindow(win->x_dpy, win->x_win);
    XSelectInput(win->x_dpy, win->x_win, ExposureMask);
    XCreateImage(
        win->x_dpy,
        DefaultVisual(win->x_dpy, DefaultScreen(win->x_dpy)),   // Visual
        DefaultDepth(win->x_dpy, DefaultScreen(win->x_dpy)),    // Depth
        ZPixmap,                                                // Format
        0,                                                      // Offset
        (char*)win->framebuf.framebuf,                          // Pointer to pixel buffer
        w, h,                                                   // dimensions  
        32,                                                     // bits per pixel
        0                                                       // bytes per line (stride)
    );
    return win;
}

void winDestroy(Win* win) {

}

void winPresent(Win* win) {

}

bool winUpdate(Win* win) {
    XNextEvent(win->x_dpy, &win->x_event);
    return true;
}
