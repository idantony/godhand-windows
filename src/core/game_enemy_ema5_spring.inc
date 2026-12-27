/*28AE18: EMA5 joint29, carried15E0 and velocity15F0.
 * Original atan clamp +/-0x3F060A92, spring .5, damping .2, follow .015. */
static uint32_t ema5_part_spring_0028ae18(gh_enemy2a2_init *prefix)
{
  const unsigned dep = word(prefix->root->bytes + 0x564);
  if (dep != 0x2a7 && dep != 0x2ab)
    return 0;
  gh_actor_model *model = &prefix->model.model;
  if (model->part_count <= 29)
    return 0;
  gh_actor_part *part = model->parts + 29;
  if (!part->bytes)
    return 0;
  uint8_t *p = prefix->root->bytes;
  float matrix[16], inverse[16], local[4];
  memcpy(matrix, part->bytes + 0x80, sizeof(matrix));
  uint32_t pc = 0;
  if (gh_actor_matrix_inverse_00147568(matrix, inverse, prefix->bindings.policy, &pc))
    return pc ? pc : 0x147568;

  fenv_t env;
  if (!begin(&env))
    return 0x28ae18;
  float carried[3];
  memcpy(carried, p + 0x15e0, sizeof(carried));
  const uint8_t *position = prefix->root->alias_f0;
  carried[0] = add(carried[0], sub(scalar(position), scalar(p + 0x490)));
  carried[2] = add(carried[2], sub(scalar(position + 8), scalar(p + 0x498)));
  if (gh_scene_at_apply_world_001508d8(inverse, carried, local)) {
    (void)fesetenv(&env);
    return 0x30a2b0;
  }
  const float horizontal = sqrtf(add(mul(local[0], local[0]), mul(local[2], local[2])));
  float angle;
  if (gh_game_angle_001f8180(local[1], horizontal, &angle, GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc)) {
    (void)fesetenv(&env);
    return pc ? pc : 0x1f8180;
  }
  const float limit = scalar(&(const uint32_t){0x3f060a92});
  const float speed = scalar(p + 0x5a8);
  angle = fminf(limit, fmaxf(-limit, -angle));
  float pitch = add(scalar(part->bytes + 0x100), mul(mul(angle, 0.5f), speed));
  float impulse = scalar(p + 0x15f0);
  pitch = add(pitch, mul(impulse, speed));
  if (pitch > limit || pitch < -limit) {
    pitch = fminf(limit, fmaxf(-limit, pitch));
    impulse = 0;
  }
  impulse = add(mul(impulse, sub(1.0f, mul(speed, 0.2f))), mul(mul(-pitch, 0.5f), speed));
  const float follow[3] = {0, 0, 0.015f};
  const gh_scene_at_status transform = gh_scene_at_apply_world_001508d8(matrix, follow, local);
  if (fesetenv(&env) || !isfinite(pitch) || !isfinite(impulse))
    return 0x28ae18;
  if (transform)
    return 0x30a2b0;
  put_float(part->bytes + 0x100, pitch);
  put_float(p + 0x15f0, impulse);
  memcpy(p + 0x15e0, local, 12);
  return 0;
}
