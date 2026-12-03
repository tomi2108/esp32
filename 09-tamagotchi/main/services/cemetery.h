#pragma once

#include "client.h"
#include "common/task.h"
#include "json.h"
#include "response.h"
#include "services/state.h"

typedef struct DeadPet {
  bool is_dead;
  const char *created_at;
  const char *name;
  const char *dead_at;
  PetSpecies species;
} DeadPet;

DeadPet *cemetery_get();
int cemetery_get_size();

void cemetery_refresh_async(void);
