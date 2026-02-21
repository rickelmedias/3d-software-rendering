#include <stdio.h>
#include <stdbool.h>
#include <X11/Xlib.h>
#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "lib/nob/nob.h"
#include "game.h"

int main(void) {
  Game game = game_init ();
  printf("game.fps                = %zu \n", game.fps);
  printf("game.display_width      = %zu \n", game.display_width);
  printf("game.display_height     = %zu \n", game.display_height);
  printf("game.audio_sample_rate  = %zu \n", game.audio_sample_rate);
  printf("game.audio_channels     = %zu \n", game.audio_channels);

  Display* display = XOpenDisplay (NULL);
  if (display == NULL)
  {
    fprintf(stderr, "ERROR: could not open the default display\n");
    return 1;
  }

  printf("display = %pd\n", display);

  Window window = XCreateSimpleWindow(
                        display,
                        XDefaultRootWindow(display),
                        0, 0,
                        game.display_width, game.display_height,
                        0,
                        0,
                        0);

  printf("window = %ld\n", window);

  XWindowAttributes wa = {0};
  XGetWindowAttributes(display, window, &wa);

  XImage* image = XCreateImage (
                      display,
                      wa.visual,
                      wa.depth,
                      ZPixmap,
                      0,
                      (char*) game.display,
                      game.display_width,
                      game.display_height,
                      32,
                      game.display_width * sizeof(*game.display));

  printf("image = %p\n", image);

  GC gc = XCreateGC(display, window, 0, NULL);
  printf("gc = %p\n", gc);


  Atom wm_delete_window = XInternAtom(display, "WM_DELETE_WINDOW", False);
  XSetWMProtocols(display, window, &wm_delete_window, 1);

  XSelectInput(display, window, KeyPressMask | PointerMotionMask);
  
  XStoreName(display, window, "Rendering 3D");
  XMapWindow(display, window);

  uint64_t delta_time = NANOS_PER_SEC/game.fps;

  bool quit = false;
  while (!quit)
  {
    uint64_t begin = nob_nanos_since_unspecified_epoch();
    while (XPending (display) > 0) 
    {
      XEvent event = {0};
      XNextEvent (display, &event);

      switch (event.type) 
      {
        case KeyPress: 
        {
          switch (XLookupKeysym(&event.xkey, 0))
          {
            case 'q':
              quit = 1;
              break;
          }
          break;

          case MotionNotify: 
          {
            // event.xmotion.x, event.xmotion.y
          }
          break;

          case ClientMessage: 
          {
            if ((Atom) event.xclient.data.l[0] == wm_delete_window) {
              quit = 1;
            }
          }
          break;

          default: {}
        }
      }

    }

    game_update();
    uint64_t end = nob_nanos_since_unspecified_epoch();

    uint16_t delta = end - begin;

    if (delta < delta_time)
    {
      usleep((delta_time - delta)/1000);
    }

    XPutImage(display, window, gc, image, 0, 0, 0, 0, game.display_width, game.display_height);
  }

  return 0;
}
