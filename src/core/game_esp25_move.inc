/* Original ESP25 Move2F8570, after its ordinary2FBED0 prefix.
 * The pinned R7001:2/1:6 rows use two world endpoints. Geometry remains
 * in the four original room-heap allocations, never guest pointer casts. */
static float esp25_sub(float a, float b)
{
  volatile float n = a - b;
  return n;
}
static float esp25_distance(const uint8_t *a, const uint8_t *b)
{
  float x = esp25_sub(rf(a), rf(b)), y = esp25_sub(rf(a + 4), rf(b + 4)),
        z = esp25_sub(rf(a + 8), rf(b + 8));
  return sqrtf(add(add(mul(x, x), mul(y, y)), mul(z, z)));
}
static void esp25_ring_end(uint8_t *ring, float width, float height)
{
  float k;
  uint32_t raw = 0x3fb4fdf4u;
  memcpy(&k, &raw, 4);
  const float x = divide(width, k), y = divide(height, k);
  const float xy[9][2] = {{-width, 0}, {-x, y},      {0, height}, {x, y},     {width, 0},
                          {x, -y},     {0, -height}, {-x, -y},    {-width, 0}};
  for (unsigned j = 0; j < 9; j++) {
    uint8_t *p = ring + 0x90 + 16 * j;
    sf(p, xy[j][0]);
    sf(p + 4, xy[j][1]);
    sf(p + 8, 0);
    sf(p + 12, 1);
  }
}
static gh_effect_status gh_esp25_move_002f8570(const gh_esp_update_bindings *b, const gh_effect_esp_view *v,
                                               uint32_t *pc)
{
  if (pc)
    *pc = 0;
  if (!b || !v || !pc || b->policy != GH_STATIC_BINARY32_REFERENCE || !b->storage.effects ||
      v->type != 0x25 || !v->initialized || !v->payload || v->payload_size != 0x400 ||
      !gh_effect_r700_esp25_bound(b->storage.effects, v)) {
    if (pc)
      *pc = 0x2f8570;
    return GH_EFFECT_ARGUMENT;
  }
  gh_effect_esp25_geometry *g = gh_effect_esp25_buffers(b->storage.effects, v);
  if (!g || !g->ring || !g->uv || !g->a || !g->b) {
    *pc = 0x2f8570;
    return GH_EFFECT_ARGUMENT;
  }
  uint8_t *p = v->payload;
  if (p[0x319] || p[0x31a]) {
    *pc = 0x2f8bb8;
    return GH_EFFECT_UNSUPPORTED;
  }
  if (w(p + 0x300) != 18 || w(p + 0x310) != 1 || p[0x31b] > 1) {
    *pc = 0x2f8570;
    return GH_EFFECT_UNSUPPORTED;
  }
  /* Work on local copies: no repeated endpoint integration if a typed
  * world-position or original angle callee refuses this same frame. */
  uint8_t ring[0x140], uv[0x120];
  memcpy(ring, g->ring, 0x140);
  float current[4];
  memcpy(current, p + 0x330, 16);
  uint8_t extending = p[0x31b];
  if (extending) {
    for (unsigned j = 0; j < 3; j++) {
      float delta = rf(p + 0x340 + 4 * j), limit = rf(p + 0x350 + 4 * j);
      current[j] = add(current[j], delta);
      if (delta > 0 && limit < current[j])
        current[j] = limit;
      if (delta < 0 && current[j] < limit)
        current[j] = limit;
      if (!isfinite(current[j]) || !isfinite(delta) || !isfinite(limit)) {
        *pc = 0x2f85bc;
        return GH_EFFECT_UNSUPPORTED;
      }
    }
    float total = esp25_distance(p + 0x320, p + 0x350),
          done = esp25_distance(p + 0x320, (const uint8_t *)current);
    if (!isfinite(total) || total <= 0 || !isfinite(done)) {
      *pc = 0x2f873c;
      return GH_EFFECT_UNSUPPORTED;
    }
    float fraction = divide(done, total);
    float width = add(rf(p + 0x2f0), mul(esp25_sub(rf(p + 0x2f4), rf(p + 0x2f0)), fraction));
    float height = add(rf(p + 0x2f8), mul(esp25_sub(rf(p + 0x2fc), rf(p + 0x2f8)), fraction));
    if (!isfinite(width) || !isfinite(height)) {
      *pc = 0x2f8784;
      return GH_EFFECT_UNSUPPORTED;
    }
    esp25_ring_end(ring, width, height);
    int equal = 1;
    for (unsigned j = 0; j < 4; j++)
      if (current[j] != rf(p + 0x350 + 4 * j))
        equal = 0;
    if (equal) {
      extending = 0;
      esp25_ring_end(ring, rf(p + 0x2f4), rf(p + 0x2fc));
    }
  }
  unsigned slot = (unsigned)((p - b->storage.esp) / 0x400);
  float world[4];
  gh_effect_status status =
      gh_effect_node_world_position_native(b->storage.effects, 0, slot, v->serial, world, b->policy, pc);
  if (status) {
    if (!*pc)
      *pc = 0x2b6160;
    return status;
  }
  float end[2][4];
  for (unsigned i = 0; i < 2; i++)
    for (unsigned j = 0; j < 4; j++) {
      float offset = i ? current[j] : rf(p + 0x320 + 4 * j);
      end[i][j] = j == 3 ? world[j] : add(world[j], offset);
      if (!isfinite(end[i][j])) {
        *pc = 0x2f8d54;
        return GH_EFFECT_UNSUPPORTED;
      }
    }
  float delta[3];
  for (unsigned j = 0; j < 3; j++)
    delta[j] = esp25_sub(end[1][j], end[0][j]);
  float xx = mul(delta[0], delta[0]), zz = mul(delta[2], delta[2]);
  float horizontal = sqrtf(add(xx, zz));
  float length = sqrtf(add(add(xx, mul(delta[1], delta[1])), zz));
  if (!isfinite(horizontal) || !isfinite(length)) {
    *pc = 0x2f8ddc;
    return GH_EFFECT_UNSUPPORTED;
  }
  memcpy(uv, ring, 0x120);
  for (unsigned j = 9; j < 18; j++)
    sf(uv + 16 * j + 8, length);
  float pitch, yaw;
  if (gh_game_angle_001f8180(delta[1], horizontal, &pitch, GH_CAMERA_NATIVE_BINARY32_REFERENCE, pc) ||
      gh_game_angle_001f8180(delta[0], delta[2], &yaw, GH_CAMERA_NATIVE_BINARY32_REFERENCE, pc)) {
    if (!*pc)
      *pc = 0x1f8180;
    return GH_EFFECT_UNSUPPORTED;
  }
  float sx, cx, sy, cy;
  if (gh_sdk_rotation_sincos_reference_0030a5d0(-pitch, &sx, &cx, b->policy, pc) ||
      gh_sdk_rotation_sincos_reference_0030a5d0(yaw, &sy, &cy, b->policy, pc))
    return GH_EFFECT_UNSUPPORTED;
  const float rx[16] = {1, 0, 0, 0, 0, cx, sx, 0, 0, -sx, cx, 0, 0, 0, 0, 1};
  const float ry[16] = {cy, 0, -sy, 0, 0, 1, 0, 0, sy, 0, cy, 0, 0, 0, 0, 1};
  float matrix[16];
  if (gh_actor_matrix_product_00147548(ry, rx, matrix, b->policy, pc))
    return GH_EFFECT_UNSUPPORTED;
  memcpy(matrix + 12, end[0], 16);
  for (unsigned i = 0; i < 18; i++) {
    float input[4], output[4];
    memcpy(input, uv + 16 * i, 16);
    for (unsigned j = 0; j < 4; j++) {
      float value = mul(matrix[j], input[0]);
      value = add(value, mul(matrix[j + 4], input[1]));
      value = add(value, mul(matrix[j + 8], input[2]));
      output[j] = add(value, mul(matrix[j + 12], input[3]));
      if (!isfinite(output[j])) {
        *pc = 0x30a2b0;
        return GH_EFFECT_UNSUPPORTED;
      }
    }
    memcpy(uv + 16 * i, output, 16);
  }
  memcpy(p + 0x330, current, 16);
  p[0x31b] = extending;
  memcpy(g->ring, ring, 0x140);
  memcpy(g->uv, uv, 0x120);
  return GH_EFFECT_OK;
}
