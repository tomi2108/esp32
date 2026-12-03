#include "cemetery.h"

extern HttpClient *http_client;

DeadPet *cemetery;
int cemetery_size = 0;

DeadPet *cemetery_get() { return cemetery; };
int cemetery_get_size() { return cemetery_size; };

static void decode_dead_pet(const t_json_value *body, DeadPet *out) {
  json_value_bool(json_object_get(body, "is_dead"), &out->is_dead);
  out->name = json_value_string(json_object_get(body, "name"));
  out->dead_at = json_value_string(json_object_get(body, "dead_at"));
  out->created_at = json_value_string(json_object_get(body, "created_at"));
  const char *species = json_value_string(json_object_get(body, "species"));
  out->species = pet_species(species);
}

static t_json_value *cemetery_body;
static void cemetery_refresh_task(void *arg) {
  Response *res = client_send_get(http_client, "/cemetery");
  if (res == NULL || res->body == NULL)
    return;

  t_json_value *body = json_parse_buffer(res->body);
  response_destroy(res);
  if (body == NULL)
    return;

  if (cemetery_body)
    json_value_destroy(cemetery_body);
  cemetery_body = body;

  cemetery_size = 0;

  int count = json_array_size(body);
  for (int i = 0; i < count; i++) {
    DeadPet dead_pet = {0};
    decode_dead_pet(json_array_get(body, i), &dead_pet);
    cemetery[cemetery_size++] = dead_pet;
  }
}

void cemetery_refresh_async(void) {
  task_start("cemetery_refresh", cemetery_refresh_task, NULL);
}
