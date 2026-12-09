CC := clang
CFLAGS := -Wall -Werror -O1
ifeq ($(shell uname -s),Linux)
	XINC := -I/usr/include
	XLIB := -lX11
else
	XINC := -I/opt/X11/include
	XLIB := -L/opt/X11/lib -lX11
endif
XFLAGS = $(XINC) $(XLIB)
SRCS := main.c win.c gfx2D.c gfx3D.c
OUT = test

PHONY: build build-raw run clean

build: 
	$(CC) $(CFLAGS) $(SRCS) -o $(OUT) $(XFLAGS)

build-raw:
	$(CC)			$(SRCS) -o $(OUT) $(XFLAGS)

run:
	./$(OUT)

clean:
	rm -f $(OUT)