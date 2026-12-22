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
  /*435D60[265-202] uses the same3724 pair for both directions,
   * including variant2 before its original random side selection. */
  for (unsigned phase = 0; phase < 2; phase++)
    for (unsigned variant = 0; variant < 3; variant++) {
      put(p + 0x2f4, 0x900u | (phase << 16) | (variant << 24));
      C(gh_enemy_r704_parameters(&b, word(r + 0x3724), word(r + 0x3728), 0, 10, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x3724), word(r + 0x3728), 1, 10, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x3724), word(r + 0x3728), 0, 5, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x3724), word(r + 0x3728), 0, 10, 2));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x372c), word(r + 0x3730), 0, 10, 0));
    }
  put(p + 0x2f4, 0x020900u);
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3724), word(r + 0x3728), 0, 10, 0));
  put(p + 0x2f4, 0x03000900u);
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3724), word(r + 0x3728), 0, 10, 0));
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
  b = actor->motion.motion.b;
  const uint16_t saved_hp = (uint16_t)(p[0x54a] | (unsigned)p[0x54b] << 8);
  const uint32_t previous_hp = word(p + 0x17ac), retained_power = word(p + 0x17b4);
  p[0x54a] = p[0x54b] = 0;
  put(p + 0x17ac, 1);
  put(p + 0x17b4, 12);
  /* Original253F9C and25EF6C both use3818/C, blend5. This verifies
   * parameter admission using the actual registered R704 resource,
   * without claiming to execute the death state machine here. */
  const unsigned states[] = {0x701, 0x102};
  for (unsigned i = 0; i < 2; i++)
    for (unsigned phase = 0; phase < 2; phase++) {
      put(p + 0x2f4, states[i] | (phase << 16));
      C(gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 0, 5, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 1, 5, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 0, 3, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 0, 5, 2));
      C(!gh_enemy_r704_parameters(&b, word(r + 0x38b8), word(r + 0x38bc), 0, 5, 0));
    }
  put(p + 0x2f4, 0x102);
  p[0x54a] = 1;
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 0, 5, 0));
  p[0x54a] = 0;
  put(p + 0x17ac, 0);
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 0, 5, 0));
  put(p + 0x17ac, 13);
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 0, 5, 0));
  put(p + 0x17ac, 1);
  put(p + 0x17b4, 11);
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 0, 5, 0));
  put(p + 0x17b4, 12);
  actor->entry.resource.source.generation++;
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 0, 5, 0));
  actor->entry.resource.source = source;
  b.resource++;
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3818), word(r + 0x381c), 0, 5, 0));
  p[0x54a] = (uint8_t)saved_hp;
  p[0x54b] = (uint8_t)(saved_hp >> 8);
  put(p + 0x17ac, previous_hp);
  put(p + 0x17b4, retained_power);
  b = actor->motion.motion.b;
  for (unsigned phase = 0; phase < 4; phase++)
    for (unsigned variant = 0; variant < 2; variant++) {
      put(p + 0x2f4, 0x9f00u | (phase << 16) | (variant << 24));
      const unsigned row = phase < 2 ? (variant ? 0x3978 : 0x3990) : (variant ? 0x3980 : 0x3998);
      const unsigned other = phase < 2 ? (variant ? 0x3980 : 0x3998) : (variant ? 0x3978 : 0x3990);
      C(gh_enemy_r704_parameters(&b, word(r + row), word(r + row + 4), 0, 3, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + row), word(r + row + 4), 1, 3, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + row), word(r + row + 4), 0, 5, 0));
      C(!gh_enemy_r704_parameters(&b, word(r + row), word(r + row + 4), 0, 3, 2));
      C(!gh_enemy_r704_parameters(&b, word(r + other), word(r + other + 4), 0, 3, 0));
    }
  put(p + 0x2f4, 0x049f00u);
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3998), word(r + 0x399c), 0, 3, 0));
  put(p + 0x2f4, 0x02009f00u);
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3990), word(r + 0x3994), 0, 3, 0));
  put(p + 0x2f4, 0x9f00u);
  actor->entry.resource.source.generation++;
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3990), word(r + 0x3994), 0, 3, 0));
  actor->entry.resource.source = source;
  b.resource++;
  C(!gh_enemy_r704_parameters(&b, word(r + 0x3990), word(r + 0x3994), 0, 3, 0));
  memcpy(p + 0x2f4, saved, 4);
  p[0x17c3] = mirror;
}
