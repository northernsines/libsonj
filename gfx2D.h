#ifndef GFX2D_H
#define GFX2D_H

#include <inttypes.h>
#include <stddef.h>

//The principle 2D abstraction: an array of pixels h * stride;
//w is the visual width, while stride is the actual distance between
//two pixels on different rows. may or may not equal height
//(for example using a width of half the stride for a split view)
typedef struct {
    size_t w, h;
    size_t stride;
    uint32_t* framebuf;
}Framebuffer;

//creates a framebuffer of the given width and height
//stride equals width by default
//returns NULL on fail
Framebuffer* gfx2dFramebufCreate(size_t w, size_t h);
//reallocs a framebuffer with the new given values
Framebuffer* gfx2dFramebufResize(size_t w, size_t h, size_t stride);
//blits the contents of one framebuffer onto another
//at the specified topleft corner
void gfx2dBlit(Framebuffer* dst, Framebuffer* src, size_t x, size_t y);

void gfx2dFramebufDestroy(Framebuffer* framebuf);

#endif