#include "game_actor_motion_em42_hold.h"
/* 23A5B0/23A5D0 lend 36D8/36E8 to PL00 01/19. The two frame-zero
 * C2 records are CORE0:59 and 5A, not the enemy CORE58:59 family. */
static int r607_player_hold_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  return m && a && a->bytes && a->size >= GH_TITLE_PLAYER_BYTES && m->root.bytes == a->bytes &&
         m->native_identity == m && m->ready && m->parts_ready && m->part_count && m->work &&
         m->work->room == 0x607 && a->original_vtable214 == 0x41d220 && w(a->bytes + 0x214) == 0x41d220 &&
         w(a->bytes + 0x2fc) >> 16 == 0x100;
}
const uint8_t *gh_effect_r607_player_hold_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!r607_player_hold_owner(m, a) || !m->motion_owner)
    return NULL;
  const gh_actor_motion *x = m->motion_owner;
  const uint8_t *p = a->bytes;
  const gh_enemy_entry *e = x->b.borrowed_resource_entry;
  const unsigned phase = p[0x2f6],
                 row = phase == 1   ? 0x36d8
                       : phase == 3 ? 0x36e8
                                    : 0,
                 member = phase == 1 ? 0x59 : 0x5a;
  if (!row || h(p + 0x2f4) != 0x1901 || p[0x2f7] || !e || !gh_em42_lender(e, m->work) || x->b.model != m ||
      x->b.work != m->work || x->b.borrowed_resource_owner != &e->initialize.model.model ||
      x->b.borrowed_resource_handle != e->handle || x->b.borrowed_resource_pools != e->b.pools ||
      x->b.resource != e->resource.bytes || x->b.resource_bytes != e->resource.size ||
      !x->original_call.complete || !x->original_call.release_previous || x->original_call.model != m ||
      x->original_call.work != m->work || x->original_call.resource != e->resource.bytes ||
      x->original_call.resource_bytes != e->resource.size || x->original_call.start_frame_bits ||
      x->original_call.blend_frames || x->original_call.flags || x->start_frame_bits || x->blend_frames ||
      x->original_call.motion_offset != w(e->resource.bytes + row) ||
      x->motion.offset != w(e->resource.bytes + row) ||
      x->original_call.candidate_offset != w(e->resource.bytes + row + 4) ||
      x->sequence_offset != w(e->resource.bytes + row + 4) || !x->sequence_valid ||
      !x->sequence_effect_gate || x->sequence_stage || !isfinite(x->sequence_time) ||
      !isfinite(x->sequence_window) || x->sequence_time < 0 || x->sequence_time >= x->sequence_window ||
      h(p + 0x3ae) != 1 || w(p + 0x3b0) != (member << 8) || w(p + 0x3b4) || w(p + 0x3b8) != 0x7ff)
    return NULL;
  const size_t seq = x->sequence_offset;
  if (seq > e->resource.file_extent || e->resource.file_extent - seq < 24)
    return NULL;
  const uint8_t *s = e->resource.bytes + seq;
  const unsigned offset = h(s + 20);
  if (w(s) != 0x00514553u || h(s + 22) != 1 || offset > e->resource.file_extent - seq ||
      e->resource.file_extent - seq - offset < 12)
    return NULL;
  const uint8_t *r = s + offset;
  static const uint8_t prefix[8] = {0};
  if (memcmp(r, prefix, 8) || r[8] != member || r[9] != 0xff || r[10] != 7 || r[11])
    return NULL;
  return r;
}
static int r607_player_hold_row(const uint8_t *r, unsigned member, unsigned ordinal)
{
  static const uint64_t hashes[2][8] = {
      {UINT64_C(0xF52250944D035206), UINT64_C(0x4E065B2A5C660BB3), UINT64_C(0x45F2F7CCCC5268AA),
       UINT64_C(0x1305E0C0C7AA028B), UINT64_C(0x40C196068CB55775), UINT64_C(0x648A53C664E16C57),
       UINT64_C(0x4EE2DE7E6F25723B), UINT64_C(0x81A7EEA3C6423339)},
      {UINT64_C(0x0A24B19F234B4153), UINT64_C(0xB9206B913557650D), UINT64_C(0x28646EC6180F3229),
       UINT64_C(0x41906E79138F9DAD), UINT64_C(0x6F1D2EE42EB335A3), UINT64_C(0xB25B690948F8BD67)}};
  if (!r || (member != 0x59 && member != 0x5a) || ordinal >= (member == 0x59 ? 8u : 6u))
    return 0;
  uint64_t value = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 0; j < 0x2f0; j++)
    value = (value ^ r[j]) * UINT64_C(0x100000001b3);
  return value == hashes[member - 0x59][ordinal];
}
gh_effect_status gh_effect_create_r607_player_hold_0014fb48(gh_effect_create_call *c,
                                                            const gh_effect_create_request *r,
                                                            uint32_t scale, const gh_actor_model *m)
{
  const uint8_t *record = r ? gh_effect_r607_player_hold_record(m, r->actor) : NULL;
  if (!record || r->bank || r->index != record[8] || r->mode || r->selector != -1 || !scale ||
      scale != w(r->actor->bytes + 0x114) || (scale & 0x80000000u) || (scale & 0x7f800000u) == 0x7f800000u)
    return GH_EFFECT_UNSUPPORTED;
  gh_effect_status status = gh_effect_create_begin(c, r);
  if (!status) {
    c->configuration_model = m;
    c->configuration_nested_scale = scale;
  }
  return status;
}
static int r607_player_hold_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  if (!c || !b || c->request.bank || c->request.mode || c->request.selector != -1 ||
      (c->request.index != 0x59 && c->request.index != 0x5a) || !c->configuration_nested_scale ||
      c->configuration_model != b->model || !b->model || b->work != b->model->work)
    return 0;
  const uint8_t *r = gh_effect_r607_player_hold_record(b->model, c->request.actor);
  return r && r[8] == c->request.index &&
         c->configuration_nested_scale == w(c->request.actor->bytes + 0x114);
}
/* Canonical pointer/ordinal survives original emitter expiry and slot reuse. */
static int r607_player_hold_registered_row(const gh_game_effects *owner, gh_effect_view row,
                                           unsigned member)
{
  if ((member != 0x59 && member != 0x5a) || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est;
  const unsigned count = member == 0x59 ? 8u : 6u;
  if (gh_effect_est_at_00306030(owner, 0, member, &est) || !est.bytes || est.size != 16 + count * 0x2f0 ||
      w(est.bytes + 4) != count)
    return 0;
  const uintptr_t base = (uintptr_t)est.bytes + 16, at = (uintptr_t)row.bytes;
  if (at < base || at - base >= count * 0x2f0 || (at - base) % 0x2f0)
    return 0;
  return r607_player_hold_row(row.bytes, member, (unsigned)((at - base) / 0x2f0));
}
