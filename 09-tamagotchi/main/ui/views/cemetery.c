#include "cemetery.h"

static void render(Screen *self) {
  DeadPet *cemetery = cemetery_get();
  int size = cemetery_get_size();
  // TODO: render cemetery
}
static void update(Screen *self) {}

Screen cemetery_screen = {.render = render, .update = update};

void cemetery_view(void) { screen_push(cemetery_screen); }
