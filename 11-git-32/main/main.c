#include "buzzer.h"
#include "client.h"
#include "common/task.h"
#include "env.h"
#include "mqttt.h"
#include "oled.h"
#include "rotary_encoder.h"
#include "services/aquarium.h"
#include "ui/screen.h"
#include "wifi.h"
#include <stdint.h>

HttpClient *http_client;

static void init() { task_manager_init(); }

void app_main(void) { init(); }
