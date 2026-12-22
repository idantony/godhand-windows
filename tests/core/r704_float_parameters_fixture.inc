/* Registered R704 EMS model supplied by the existing real-room fixture. */
static void verify_r704_float_parameters(gh_enemy_actor *actor)
{
  const gh_actor_model *model = &actor->entry.initialize.model.model;
  gh_actor_motion_bindings b = actor->motion.motion.b;
  uint8_t *p = model->root.bytes;
  const uint8_t *r = actor->entry.resource.bytes;
  uint8_t saved[4];
  memcpy(saved, p + 0x2f4, 4);
  const uint8_t mirror = p[0x17c3];
  p[0x17c3] = 0;
  for (unsigned phase = 0; phase < 6; phase++)
    for (unsigned variant = 0; variant < 2; variant++) {
      put(p + 0x2f4, 0x9c00u | (phase << 16) | (variant << 24));
      C(gh_enemy_r704_parameters(&b, word(r + 0x38b8), word(r + 0x38bc), 0, 10, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x38b8), word(r + 0x38bc), 0, 3, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x38b8), word(r + 0x38bc), 1, 10, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x38b8), word(r + 0x38bc), 0, 10, 2));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x38b0), word(r + 0x38b4), 0, 10, 0));
    }
  put(p + 0x2f4, 0x069c00);
  C(!gh_enemy_r704_parameters(&b, word(r + 0x38b8), word(r + 0x38bc), 0, 10, 0));
  put(p + 0x2f4, 0x02009c00);
  C(!gh_enemy_r704_parameters(&b, word(r + 0x38b8), word(r + 0x38bc), 0, 10, 0));
  put(p + 0x2f4, 0x9c00);
  const gh_object_source_witness source = actor->entry.resource.source;
  actor->entry.resource.source.generation++;
  C(!gh_enemy_r704_parameters(&b, word(r + 0x38b8), word(r + 0x38bc), 0, 10, 0));
  actor->entry.resource.source = source;
  b.resource++;
  C(!gh_enemy_r704_parameters(&b, word(r + 0x38b8), word(r + 0x38bc), 0, 10, 0));
  memcpy(p + 0x2f4, saved, 4);
  p[0x17c3] = mirror;
}
