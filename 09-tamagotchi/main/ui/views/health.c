#include "health.h"
#include "oled.h"
#include "rotary_encoder.h"
#include "ui/screen.h"

extern OLED oled;
extern RotaryEncoder rotary_encoder;

int current = 0;

static void render(Screen *self) {
  State state = state_get();
  oled_write_text(&oled, 0, 0, false, "%s", state.name);
  pet_sprite_render(false);

  if (state.effects_count <= 0)
    return;

  for (int i = 0; i < state.effects_count; i++) {
    oled_write_text(&oled, 40, 10 + i * oled.font.line_height, false, "%s",
                    effect_to_string(state.effects[i]));
  }
}

void next() {}
void prev() {}

static void update(Screen *self) {
  RotaryDirection direction = rotary_encoder_direction(&rotary_encoder);
  RotaryClick click = rotary_encoder_get_click(&rotary_encoder);

  if (click == ROTARY_CLICK_DOUBLE)
    screen_pop();

  if (direction == ROTARY_CLOCKWISE)
    next();

  if (direction == ROTARY_COUNTERCLOCKWISE)
    prev();
}

static Screen health_screen = {
    .render = render,
    .update = update,
};

void health_view(void) {
  current = 0;
  screen_push(health_screen);
}
