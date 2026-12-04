#ifndef WINDOW_H
#define WINDOW_H

#include "gfx2D.h"

typedef struct {
    Framebuffer framebuf;
}Window;
Window* windowLaunch(int w, int h);
int windowGetDisplayWidth(void);
int windowGetDisplayHeight(void);

#endif