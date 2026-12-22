/* Actual EM42 3604/365C C1s retain their two normal/Heat5 SEQs.
 * The shared part emitter, ESP12/20/1A and ribbon implementations are reused. */
static unsigned r607_attack_rows(unsigned member)
{
  return member == 0xa4 || member == 0xa5 ? 2u : member == 0xa6 || member == 0xa7 ? 10u : 0u;
}
static int r607_attack_owner(const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!model || !model->work || model->work->room != 0x607 || !actor || !actor->bytes ||
      actor->size < 0x1978 || !gh_enemy_entry_model_has_registered_resource(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  if (!e || actor != &e->object.view || model != &e->initialize.model.model ||
      model->root.bytes != actor->bytes || !gh_enemy_stage6_is_cem00_entry(&e->request, 0x607) ||
      e->request.object_kind != 0x242 || e->request.dependency_kind != 0x242 ||
      e->initialize.model.occurrence != 2 || model->part_count != 40 || !e->resource.file_extent_known ||
      e->resource.file_extent != 4803968u || e->resource.file_extent > e->resource.size)
    return 0;
  const uint8_t *p = actor->bytes;
  const unsigned dep = w(p + 0x564), stamp = e->request.entry_number;
  return (dep == 0x242 || dep == 0x243) && dep == (e->request.dependency_flags ? 0x243u : 0x242u) &&
         h(p + 0x640) == stamp && p[0x1651] == stamp && p[0x1650] == e->request.appearance &&
         w(p + 0x1648) == 0x242 && w(p + 0x164c) == e->request.dependency_flags &&
         (w(p + 0x1644) == e->request.flags || w(p + 0x1644) == (e->request.flags & 0xefff7fffu));
}
const uint8_t *gh_effect_r607_attack_record(const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!r607_attack_owner(model, actor))
    return NULL;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = actor->bytes, *r = e->resource.bytes;
  if (!m || w(p + 0x2f4) != 0x11500u || p[0x17c3] || w(p + 0x6ec) || w(p + 0x6f0) ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 10 || m->flags)
    return NULL;
  static const unsigned rows[] = {0x3604, 0x365c};
  unsigned member = 0;
  for (unsigned i = 0; i < 2; i++)
    for (unsigned hot = 0; hot < 2; hot++)
      if (m->motion.offset == w(r + rows[i]) && m->sequence_offset == w(r + rows[i] + 4 + 4 * hot))
        member = 0xa4 + 2 * i + hot;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (!member || seq > n || n - seq < 0x20 || memcmp(r + seq, "SEQ\0", 4) || r[seq + 0x1c] != 1 ||
      h(r + seq + 0x16) != 1)
    return NULL;
  const unsigned off = h(r + seq + 0x14);
  if (off < 0x20 || off > n - seq || n - seq - off < 12)
    return NULL;
  const uint8_t *v = r + seq + off;
  if (w(v) || h(v + 4) || v[6] || v[7] != 0x58 || v[8] != member || v[9] != 0xff || v[10] != 7 || v[11] ||
      m->sequence_stage || !m->sequence_effect_gate || !(p[0x410] & 0x80) || h(p + 0x3ae) != 1 ||
      w(p + 0x3b0) != (member << 8 | 0x58u) || w(p + 0x3b4) || w(p + 0x3b8) != 0x7ff ||
      memcmp(p + 0x41c, &m->sequence_time, 4) || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window <= 0 || m->sequence_time < 0 ||
      m->sequence_time >= m->sequence_window)
    return NULL;
  return v;
}
static int r607_attack_row(const gh_game_effects *owner, unsigned member, gh_effect_view record)
{
  const unsigned count = r607_attack_rows(member);
  gh_effect_view est;
  if (!count || !record.bytes || record.size != 0x2f0 || lookup_est(owner, 0x58, member, &est) ||
      !est.bytes || est.size != 16 + count * 0x2f0 || w(est.bytes + 4) != count)
    return 0;
  const uintptr_t first = (uintptr_t)est.bytes + 16, at = (uintptr_t)record.bytes;
  if (at < first || at - first >= count * 0x2f0 || (at - first) % 0x2f0)
    return 0;
  static const uint64_t hashes[4][10] = {
      {UINT64_C(0xCE79FC49D69BF8DA), UINT64_C(0x2249AABE0774A67D)},
      {UINT64_C(0x526887718861D772), UINT64_C(0x57228EEF5980984D)},
      {UINT64_C(0x245CA4BAC1F27F3B), UINT64_C(0x462198D1C49BC445), UINT64_C(0x7A3DD5708C5C5BFF),
       UINT64_C(0x6DBE2F00F0F41B6E), UINT64_C(0x79E087760E43DAC4), UINT64_C(0xFED5C583066926CE),
       UINT64_C(0x5BDBC441BAA13646), UINT64_C(0xD7B3051D61E5DD76), UINT64_C(0xEFBD6E5D98592BBC),
       UINT64_C(0x2E22A1FE168C4829)},
      {UINT64_C(0xCD28CE4A785EC56B), UINT64_C(0x60830AF0F92333D1), UINT64_C(0xD367D8CD00124F47),
       UINT64_C(0x2B3558E8D1A06500), UINT64_C(0x1B6E0D8FDCE270CE), UINT64_C(0x6F409F683BBF4DE0),
       UINT64_C(0x16FADBAC8C1A1B82), UINT64_C(0xFC3DBDD4075DDD86), UINT64_C(0xDA0ABB92FA4421CC),
       UINT64_C(0xD7978143A7BBAD59)}};
  uint64_t value = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    value = (value ^ record.bytes[i]) * UINT64_C(1099511628211);
  return value == hashes[member - 0xa4][(at - first) / 0x2f0];
}
