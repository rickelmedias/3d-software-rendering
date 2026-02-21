#include <assert.h>

#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "lib/nob/nob.h"

#define OLIVEC_IMPLEMENTATION
#include "lib/olive/olive.c"

#include "game.h"

#define FPS             60
#define DISPLAY_WIDTH   800
#define DISPLAY_HEIGHT  600

static Color display[DISPLAY_WIDTH * DISPLAY_HEIGHT];

#define AUDIO_SAMPLE_RATE 48000
static_assert(AUDIO_SAMPLE_RATE%FPS==0, "Sample rate must be divisible by FPS");
#define AUDIO_CHANNELS  2
#define AUDIO_CAPACITY  (AUDIO_SAMPLE_RATE*AUDIO_CHANNELS/FPS)
static int16_t audio[AUDIO_CAPACITY];

Game game_init (void)
{
  for (size_t i=0; i < ARRAY_LEN(display); i++) {
    display[i] = (Color) {
      .r = 0xFF,
      .g = 0x00,
      .b = 0x00,
      .a = 0xFF
    };
  }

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

void game_update (void)
{
  TODO("");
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