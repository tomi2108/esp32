#include "main_menu.h"
#include "icons.h"

extern PassiveBuzzer buzzer;
extern int wholenote;
extern OLED oled;
extern RotaryEncoder rotary_encoder;

Option main_menu_options[MAIN_MENU_LENGTH] = {
    {.key = "Comida", .value = 0},      {.key = "Ropita", .value = 1},
    {.key = "Semillas", .value = 2},    {.key = "Mensajitos", .value = 3},
    {.key = "Tienda", .value = 4},      {.key = "Duchita", .value = 5},
    {.key = "Juegos", .value = 6},      {.key = "Tareas", .value = 7},
    {.key = "Misiones", .value = 8},    {.key = "Salud", .value = 9},
    {.key = "Cementerio", .value = 10},
};

static void on_select(void *ctx, int32_t value) {
  switch (value) {
  case 0:
    inventory_view(ITEM_TYPE_CONSUMABLE);
    break;
  case 1:
    inventory_view(ITEM_TYPE_EQUIPPABLE);
    break;
  case 2:
    inventory_view(ITEM_TYPE_SEED);
    break;
  case 3:
    inbox_view();
    break;
  case 4:
    shop_view();
    break;
  case 5: {
    action_shower();
    screen_pop();
    break;
  }
  case 6:
    games_view();
    break;
  case 7:
    missions_view(MISSIONS_MANUAL);
    break;
  case 8:
    missions_view(MISSIONS_AUTOMATIC);
    break;
  case 9:
    health_view();
    break;
  case 10:
    cemetery_view();
    break;
  default:
    break;
  }
}

Menu main_menu = {.buzzer = &buzzer,
                  .current = 0,
                  .selected = -1,
                  .on_select = on_select,
                  .length = MAIN_MENU_LENGTH,
                  .options = main_menu_options};

static void render(Screen *self) {
  const uint8_t h = ICON_HEIGHT;
  const uint8_t w = ICON_WIDTH;
  const uint8_t dx = w + 4;
  const uint8_t dy = w + 4;

  const uint8_t tb_x = 0;
  const uint8_t tb_y = 10;

  Icon icons[MAIN_MENU_LENGTH] = {
      icons_food_restaurant_eating_utensils_fork_knife(),
      icons_hats_sunglasses(), icons_tools_crafting_farming_plant_crop(),
      icons_software_email_mailbox_unread_new_messages(),
      icons_software_shopping_cart(), icons_cosmetics_bath_shower_1(),
      icons_controller_gamepad(), icons_map_markers_flagpole(),
      icons_map_markers_building_treasure_pot_of_gold_luck(),
      icons_misc_medkit_medicine_health_suitcase(),
      // TODO: look for cemetery icon
      icons_misc_medkit_medicine_health_suitcase()};

  oled_write_text(&oled, 0, 0, false, "%s",
                  main_menu_options[main_menu.current].key);

  for (int i = 0; i < MAIN_MENU_LENGTH; i++) {
    uint8_t col = i % 6;
    uint8_t row = i / 6;
    uint8_t x = tb_x + col * dx;
    uint8_t y = tb_y + row * dy;
    oled_draw_bitmap(&oled, x, y, w, h, main_menu.current == i, icons[i]);
  }
}

static void update(Screen *self) {
  RotaryDirection direction = rotary_encoder_direction(&rotary_encoder);
  RotaryClick click = rotary_encoder_get_click(&rotary_encoder);

  if (click == ROTARY_CLICK_DOUBLE)
    screen_pop();

  if (direction == ROTARY_CLOCKWISE)
    menu_next(&main_menu);

  if (direction == ROTARY_COUNTERCLOCKWISE)
    menu_prev(&main_menu);

  if (click == ROTARY_CLICK_SINGLE && main_menu.current >= 0 &&
      main_menu.current < MAIN_MENU_LENGTH) {
    rotary_encoder_wait_for_release(&rotary_encoder);
    menu_select(&main_menu);
  }
}

Screen main_menu_screen = {
    .render = render,
    .update = update,
};

void main_menu_view(void) {
  main_menu.current = 0;
  main_menu.selected = -1;
  screen_push(main_menu_screen);
}
