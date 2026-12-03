#pragma once

#include "client.h"
#include "env.h"
#include "json.h"
#include "response.h"
#include "services/wallet.h"
#include <stdint.h>

int32_t game_publish_score(char *game_code, int32_t score);
