#ifndef GFX2D_H
#define GFX2D_H
#include <inttypes.h>

//The principle 2D abstraction: an array of pixels h * stride;
//w is the visual width, while stride is the actual distance between
//two pixels on different rows. may or may not equal height
//(for example using a width of half the stride for a split view)
typedef struct {
    int w, h;
    int stride;
    uint32_t* framebuf;
}Framebuffer;

//creates a framebuffer of the given width and height
//stride equals width by default
//returns NULL on fail
Framebuffer* gfx2dFramebufCreate(int w, int h);
//blits the contents of one framebuffer onto another
void gfx2dBlit(Framebuffer* dst, Framebuffer* src);

void gfx2dFramebufDestroy(Framebuffer* framebuf);

#endif