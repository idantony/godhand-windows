#include "game_camera.h"
/* Genuine registered R704 EMS from the entry fixture; no synthetic room registration. */
static void verify_r704_split_parameters(gh_enemy_actor *actor)
{
  gh_actor_model *model = &actor->entry.initialize.model.model;
  gh_actor_motion_bindings bindings = actor->motion.motion.b;
  uint8_t *p = model->root.bytes;
  const uint8_t *r = actor->entry.resource.bytes;
  uint8_t state[4];
  memcpy(state, p + 0x2f4, 4);
  const uint8_t mirror = p[0x17c3];
  p[0x17c3] = 0;
  for (unsigned phase = 0; phase < 4; phase++) {
    put(p + 0x2f4, 0x9a00u | (phase << 16));
    const unsigned row = phase < 2 ? 0x38b0 : 0x3778, blend = phase < 2 ? 0 : 3;
    C(gh_enemy_r704_parameters(&bindings, word(r + row), word(r + row + 4), 0, blend, 0));
    C(!gh_enemy_r704_parameters(&bindings, word(r + row), word(r + row + 4), 1, blend, 0));
    C(!gh_enemy_r704_parameters(&bindings, word(r + row), word(r + row + 4), 0, blend, 2));
    C(!gh_enemy_r704_parameters(&bindings, word(r + row), word(r + row + 4), 0, blend == 3 ? 0 : 3, 0));
    C(!gh_enemy_r704_parameters(&bindings, word(r + 0x3724), word(r + 0x3728), 0, blend, 0));
    const uint8_t *resource = bindings.resource;
    bindings.resource++;
    C(!gh_enemy_r704_parameters(&bindings, word(r + row), word(r + row + 4), 0, blend, 0));
    bindings.resource = resource;
    const gh_object_source_witness source = actor->entry.resource.source;
    actor->entry.resource.source.generation++;
    C(!gh_enemy_r704_parameters(&bindings, word(r + row), word(r + row + 4), 0, blend, 0));
    actor->entry.resource.source = source;
  }
  memcpy(p + 0x2f4, state, 4);
  p[0x17c3] = mirror;
  gh_game_init_state *init = actor->entry.b.init;
  const gh_game_camera saved = init->camera;
  gh_game_camera *active = init->active_camera;
  gh_game_devil_camera split = {0};
  uint32_t pc = 0;
  C(!gh_game_devil_camera_bind_parts_00139b68(&split, init, model, 36, 37, &pc));
  const gh_actor_part *eye = NULL, *look = NULL;
  C(!gh_actor_model_part_at(model, 36, &eye) && !gh_actor_model_part_at(model, 37, &look));
  C(split.target == model && split.eye == eye && split.look_at == look &&
    init->active_camera == &split.identity && init->camera.mode == 0x40);
  C(!gh_game_devil_camera_bind_parts_00139b68(&split, init, model, 36, 37, &pc) && split.eye == eye &&
    split.look_at == look);
  init->camera = saved;
  init->active_camera = active;
  /* Existing Devil API retains its distinct27/28 original arguments. */
  memset(&split, 0, sizeof(split));
  C(!gh_game_devil_camera_bind_00138e38(&split, init, model, &pc));
  C(!gh_actor_model_part_at(model, 27, &eye) && !gh_actor_model_part_at(model, 28, &look));
  C(split.eye == eye && split.look_at == look);
  init->camera = saved;
  init->active_camera = active;
}
