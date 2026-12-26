/* ESP25 uses two nine-point rims, a transformed grid, and two packet arenas.
 * 2F7D88 releases the packets and ring, then base 2EBC50 releases the grid.
 * The native pointers live in typed metadata, never in EE address fields. */
static int r700_cylinder_record(const gh_game_effects *e, gh_effect_view row, uint32_t tag)
{
  if (!e || !row.bytes || row.size != 0x2f0 || (tag != 0x20001u && tag != 0x60001u))
    return 0;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(e, 1, tag >> 16, &est) || !est.bytes || est.size != 16 + 8 * 0x2f0 ||
      w(est.bytes + 4) != 8)
    return 0;
  const unsigned first = tag == 0x20001u ? 3 : 0, end = tag == 0x20001u ? 5 : 6;
  for (unsigned i = first; i < end; i++) {
    if (row.bytes != est.bytes + 16 + 0x2f0 * i)
      continue;
    const uint8_t *r = row.bytes;
    const int falling = tag == 0x20001u;
    const int base = !falling && i == 5;
    const unsigned radius = base ? 320u : 350u;
    static const uint32_t top[] = {0x40000000, 0x40800000, 0x40c00000, 0x41000000, 0x41200000, 0x3f99999a};
    return w(r) == (base || (falling && i == 4) ? 0x1e0e0010u : 0x1e3e0010u) &&
           w(r + 4) == (base ? 0x800000u : 0x801000u) && w(r + 0x130) == 0x25000001u && !w(r + 0x138) &&
           !w(r + 0x13c) && w(r + 0x140) == (falling ? 0x41c40000u : top[i]) && !w(r + 0x144) &&
           !w(r + 0x148) &&
           w(r + 0x14c) == (falling      ? 0x3dcccccdu
                            : i && !base ? top[i - 1]
                                         : 0) &&
           !w(r + 0x150) && !w(r + 0x154) && w(r + 0x158) == (falling ? 0xbec28f5cu : 0) && !w(r + 0x15c) &&
           w(r + 0x16c) == radius && w(r + 0x170) == radius && w(r + 0x174) == radius &&
           w(r + 0x178) == radius && !w(r + 0x18c) && !w(r + 0x190);
  }
  return 0;
}
static esp_metadata *r700_cylinder_owner(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->type != 0x25 || v->actor || v->selector || v->light_part || !v->serial ||
      w(v->payload + 0xf0) != 0x44f7d0u || w(v->payload + 0x10c) != UINT32_MAX)
    return NULL;
  const uintptr_t delta = (uintptr_t)v->payload - (uintptr_t)e->native->esp;
  if (delta >= 0x100000u || (delta & 0x3ffu))
    return NULL;
  const unsigned slot = (unsigned)(delta >> 10);
  gh_effect_esp_view live;
  if (gh_effect_create_esp_at(e, slot, &live) || live.serial != v->serial || live.payload != v->payload ||
      live.type != v->type || live.actor || live.selector || live.light_part ||
      live.emitter_serial != v->emitter_serial || live.initialized != v->initialized ||
      live.record.bytes != v->record.bytes || v->record.size != live.record.size ||
      !r700_cylinder_record(e, live.record, w(v->payload + 0x23a)))
    return NULL;
  return e->native->esps + slot;
}
gh_effect_esp25_geometry *gh_effect_esp25_buffers(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  esp_metadata *m = r700_cylinder_owner(e, v);
  if (!m || !m->initialized || !m->trail_pools || m->trail_pools != e->native->trail_pools)
    return NULL;
  const uint8_t *p = v->payload;
  if (w(p + 0x300) != 18 || w(p + 0x304) != 48 || w(p + 0x308) != 16 || w(p + 0x30c) != 8 ||
      w(p + 0x310) != 1 || p[0x319] || p[0x31a] || p[0x31b] > 1 || (p[0x31b] && w(p + 0x23a) != 0x20001u))
    return NULL;
  const gh_room_arena_allocation *a = m->trail;
  gh_effect_esp25_geometry *g = &m->cylinder;
  if (!g->a || !g->b || !g->ring || !g->uv || g->a != a[0].pointer || g->b != a[1].pointer ||
      g->ring != a[2].pointer || g->uv != a[3].pointer || a[0].bytes != 0x6f0 || a[1].bytes != 0x6f0 ||
      a[2].bytes != 0x140 || a[3].bytes != 0x120)
    return NULL;
  return g;
}
int gh_effect_r700_esp25_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  return gh_effect_esp25_buffers(e, v) != NULL;
}
static void esp25_rim(uint8_t *ring, float x, float y)
{
  /* 2F811C uses 3FB4FDF4 for the diagonals. Duplicate the seam. */
  const uint32_t bits = 0x3fb4fdf4u;
  float divisor;
  memcpy(&divisor, &bits, 4);
  const float dx = x / divisor, dy = y / divisor;
  const float rim[9][4] = {{-x, 0, 0, 1},   {-dx, dy, 0, 1}, {0, y, 0, 1},     {dx, dy, 0, 1}, {x, 0, 0, 1},
                           {dx, -dy, 0, 1}, {0, -y, 0, 1},   {-dx, -dy, 0, 1}, {-x, 0, 0, 1}};
  memcpy(ring, rim, sizeof(rim));
}
gh_effect_status gh_effect_esp25_initialize_002f7e30(gh_game_effects *e, unsigned slot, uint32_t serial,
                                                     uint32_t work594)
{
  gh_effect_esp_view v;
  if (gh_effect_create_esp_at(e, slot, &v) || v.serial != serial || v.initialized || !v.globals ||
      !v.globals->initialized)
    return GH_EFFECT_ARGUMENT;
  esp_metadata *m = r700_cylinder_owner(e, &v);
  if (!m || m->trail_pools || !e->native->trail_pools)
    return GH_EFFECT_UNSUPPORTED;
  const uint8_t *r = v.record.bytes;
  uint8_t *p = v.payload;
  const float x = (float)w(r + 0x16c) / 100.f, y = (float)w(r + 0x170) / 100.f;
  const float u = (float)w(r + 0x174) / 100.f, t = (float)w(r + 0x178) / 100.f;
  memcpy(p + 0x2f0, &x, 4);
  memcpy(p + 0x2f4, &u, 4);
  memcpy(p + 0x2f8, &y, 4);
  memcpy(p + 0x2fc, &t, 4);
  for (unsigned i = 0; i < 3; i++) {
    memcpy(p + 0x320 + i * 16, r + 0x13c + i * 12, 12);
    ww(p + 0x32c + i * 16, 0x3f800000u);
  }
  memcpy(p + 0x350, p + 0x330, 12);
  ww(p + 0x35c, 0x3f800000u);
  p[0x31b] = (uint8_t)(w(r + 0x158) != 0);
  if (p[0x31b])
    memcpy(p + 0x330, p + 0x320, 12);
  ww(p + 0x300, 18);
  ww(p + 0x304, 48);
  ww(p + 0x308, 16);
  ww(p + 0x30c, 8);
  ww(p + 0x310, 1);
  p[0x319] = r[0x18c] != 0;
  p[0x31a] = r[0x18d] != 0;
  p[0x314] = r[0x18e];
  p[0x315] = r[0x18f];
  p[0x318] = r[0x190] != 0;
  m->trail_pools = e->native->trail_pools;
  /* Keep 2F8034's allocation order, with slots in destructor order. */
  static const unsigned slots[] = {0, 1, 3, 2}, sizes[] = {0x6f0, 0x6f0, 0x120, 0x140};
  for (unsigned i = 0; i < 4; i++) {
    gh_room_arena_allocation *a = m->trail + slots[i];
    if (gh_room_arena_allocate_002a9538(m->trail_pools, 0x754240, work594, sizes[i], 16, a) ||
        !a->pointer) {
      if (release_trail(m))
        return GH_EFFECT_ARGUMENT;
      return GH_EFFECT_UNSUPPORTED;
    }
  }
  m->cylinder = (gh_effect_esp25_geometry){.a = m->trail[0].pointer,
                                           .b = m->trail[1].pointer,
                                           .uv = m->trail[3].pointer,
                                           .ring = m->trail[2].pointer};
  esp25_rim(m->cylinder.ring, x, y);
  esp25_rim(m->cylinder.ring + 0x90, u, t);
  vf0(m->cylinder.ring + 0x120);
  vf0(m->cylinder.ring + 0x130);
  m->initialized = 1;
  return GH_EFFECT_OK;
}
