#include <assert.h>
#include <math.h>

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

#define NOB_STRIP_PREFIX
#include "lib/nob/nob.h"

#define OLIVEC_IMPLEMENTATION
#include "lib/olive/olive.c"

#include "game.h"

#define FPS             60
#define DISPLAY_WIDTH   800
#define DISPLAY_HEIGHT  600
#define DELTA_TIME      (1.0f/FPS)

static Color display[DISPLAY_WIDTH * DISPLAY_HEIGHT];

#define AUDIO_SAMPLE_RATE 48000
static_assert(AUDIO_SAMPLE_RATE%FPS==0, "Sample rate must be divisible by FPS");
#define AUDIO_CHANNELS  2
#define AUDIO_CAPACITY  (AUDIO_SAMPLE_RATE*AUDIO_CHANNELS/FPS)
static int16_t audio[AUDIO_CAPACITY];

Game game_init (void)
{
  return (Game) {
    .fps = FPS,
    .display = display,
    .display_width = DISPLAY_WIDTH,
    .display_height = DISPLAY_HEIGHT,
  
    .audio = audio,
    .audio_sample_rate = AUDIO_SAMPLE_RATE,
    .audio_channels = AUDIO_CHANNELS
  };
}

float angle = 0.0f;

void game_update (void)
{
  for (size_t i=0; i < ARRAY_LEN(display); i++) {
    display[i] = (Color) {
      .r = 50,
      .g = 50,
      .b = 50,
      .a = 255
    };
  }

  Olivec_Canvas oc = {
    .pixels = (uint32_t*) display,
    .width = DISPLAY_WIDTH,
    .height = DISPLAY_HEIGHT,
    .stride = DISPLAY_WIDTH
  };

  size_t vert_count = 3;
  float cx = DISPLAY_WIDTH/2;
  float cy = DISPLAY_HEIGHT/2;
  float dangle = 2*M_PI/vert_count;
  float mag = DISPLAY_WIDTH/4;

  olivec_triangle3c(
              oc, 
              cx + cosf(dangle*0 + angle)*mag, cy + sinf(dangle*0 + angle)*mag,
              cx + cosf(dangle*1 + angle)*mag, cy + sinf(dangle*1 + angle)*mag,
              cx + cosf(dangle*2 + angle)*mag, cy + sinf(dangle*2 + angle)*mag,
              0xFFFF0000, 0xFF00FF00, 0xFF0000FF
  );

  angle += 2*M_PI*DELTA_TIME;
}

void game_key_up(int key)
{
  TODO("");
  UNUSED(key);
}

void game_key_down(int key)
{
  TODO("");
  UNUSED(key);

}