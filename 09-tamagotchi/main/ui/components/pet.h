#pragma once

#include "animation.h"
#include "assets/animations.h"
#include "buzzer.h"
#include "common/random.h"
#include "common/task.h"
#include "freertos/projdefs.h"
#include "melody.h"
#include "oled.h"
#include "services/state.h"
#include "ui/overlay.h"

#include <stdbool.h>
#include <stdint.h>

void pet_sprite_render(bool should_talk);
