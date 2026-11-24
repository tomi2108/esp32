#include "pet.h"

extern OLED oled;

static void render(Screen *self) {
  State state = state_get();

  oled_write_text(&oled, 0, 0, false, "%s", state.name);
  pet_sprite_render(true);

  if (state.is_dead)
    return oled_write_text(&oled, 0, 52, false, "Descansa en paz %s",
                           state.name);

  wallet_render(60, 0);
  toolbar_render();
  stats_render();
}

static void update(Screen *self) { toolbar_update(); }

static Screen pet_screen = {
    .render = render,
    .update = update,
};

void pet_view(void) { screen_push(pet_screen); }
