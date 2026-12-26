#include "game_actor_motion_r700_em0f64.h"
/* Original CORE0:3A is the complete3-line EST at core.dat+139E40. */
static int r700_em0f64_hold_birth(const gh_actor_model *m, const gh_effect_create_request *q)
{
  if (!m || !q || q->bank || q->index != 0x3a || q->mode != -1 || q->selector != -1 || !q->actor ||
      q->actor->bytes != m->root.bytes || q->actor->size != m->root.size ||
      !gh_r700_em0f64_player_bound(m->motion_owner))
    return 0;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = m->root.bytes, *r = t->b.resource;
  const gh_enemy_entry *e = t->b.borrowed_resource_entry;
  const size_t n = e->resource.file_extent, seq = t->sequence_offset;
  if (seq > n || n - seq < 0x20 || memcmp(r + seq, "SEQ\0", 4) || r[seq + 28] != 1 || h(r + seq + 22) != 1)
    return 0;
  const unsigned off = h(r + seq + 20);
  static const uint8_t literal[12] = {255, 255, 255, 255, 0, 0, 0, 0, 0x3a, 255, 1, 0};
  return off >= 0x20 && off <= n - seq && n - seq - off >= 12 && !memcmp(r + seq + off, literal, 12) &&
         !t->sequence_stage && t->sequence_effect_gate && (p[0x410] & 0x80) && h(p + 0x3ae) == 1 &&
         w(p + 0x3b0) == 0x3a00u && w(p + 0x3b4) == UINT32_MAX && w(p + 0x3b8) == 0x1ffu &&
         !memcmp(p + 0x41c, &t->sequence_time, 4) && isfinite(t->sequence_time) &&
         isfinite(t->sequence_window) && t->sequence_window > 0 && t->sequence_time >= 0 &&
         t->sequence_time < t->sequence_window;
}
static int r700_em0f64_hold_row(const gh_game_effects *owner, gh_effect_view row)
{
  gh_effect_view est;
  if (!owner || !row.bytes || row.size != 0x2f0 || lookup_est(owner, 0, 0x3a, &est) || !est.bytes ||
      est.size != 16 + 3 * 0x2f0 || w(est.bytes + 4) != 3)
    return 0;
  /*306030 indexes TBL with index*4. CORE3A is139E40, not next3B. */
  static const uint64_t hashes[3] = {UINT64_C(0x1e694023abc82455), UINT64_C(0x337f3e2adee7af85),
                                     UINT64_C(0x43073ca9a382c1be)};
  for (unsigned i = 0; i < 3; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0) {
      uint64_t value = UINT64_C(14695981039346656037);
      for (unsigned j = 0; j < 0x2f0; j++) {
        value ^= row.bytes[j];
        value *= UINT64_C(1099511628211);
      }
      return value == hashes[i];
    }
  return 0;
}
