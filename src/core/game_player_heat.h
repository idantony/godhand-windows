#ifndef GH_GAME_PLAYER_HEAT_H
#define GH_GAME_PLAYER_HEAT_H

#include "game_actor_model.h"
#include <string.h>

/* 114120/1142E0 operate on PL00. The state, CORE effects and attached voices
 * share that actor even when the current action advances before playback. */
static inline int gh_player_heat_actor(const gh_title_player_view *actor)
{
  if (!actor || !actor->bytes || actor->size < GH_TITLE_PLAYER_BYTES ||
      actor->original_vtable214 != 0x41d220)
    return 0;
  uint32_t vtable;
  uint16_t kind;
  memcpy(&vtable, actor->bytes + 0x214, sizeof(vtable));
  memcpy(&kind, actor->bytes + 0x2fe, sizeof(kind));
  return vtable == actor->original_vtable214 && kind == 0x100;
}

static inline int gh_player_heat_model(const gh_actor_model *model)
{
  return model && model->native_identity == model && model->work && model->bound && model->parts_ready &&
         model->part_count && model->part_count <= 255 && gh_player_heat_actor(&model->root);
}

#endif
