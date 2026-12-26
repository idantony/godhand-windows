#ifndef GH_EFFECT_R704_ATTACK_H
#define GH_EFFECT_R704_ATTACK_H
#include "game_enemy_r704.h"
#include "game_actor_motion_r704_ranged23.h"
#include "game_actor_motion_r704_hold5e.h"
#include "game_effect_create.h"
#include <math.h>
static inline uint32_t gh_r704_fxword(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline const uint8_t *gh_r704_split_effect_record(const gh_actor_model *model)
{
  if (!gh_enemy_r704_model(model) || !model->motion_owner)
    return NULL;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (gh_r704_fxword(p + 0x2f4) != 0x19a00 || p[0x17c3] || !m->sequence_valid || !m->bound ||
      !m->complete || m->flags || m->blend_frames || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) ||
      m->motion.offset != gh_r704_fxword(r + 0x38b0) || m->sequence_offset != gh_r704_fxword(r + 0x38b4) ||
      (gh_r704_fxword(p + 0x3ae) & 65535u) != 1 || !(p[0x410] & 0x80))
    return NULL;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4) || r[seq + 0x1c] != 1)
    return NULL;
  uint16_t off, count;
  memcpy(&off, r + seq + 20, 2);
  memcpy(&count, r + seq + 22, 2);
  if (count != 1 || off < 32 || off > n - seq || n - seq - off < 12)
    return NULL;
  const uint8_t *record = r + seq + off, *pending = p + 0x3b0;
  static const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0xbd, 0x18, 0xff, 7, 0};
  return !memcmp(record, literal, 12) && pending[0] == 0xbd && pending[1] == 0x18 && !pending[2] &&
                 !pending[3] && !gh_r704_fxword(pending + 4) && pending[8] == 255 && pending[9] == 7 &&
                 !pending[10] && !pending[11]
             ? record
             : NULL;
}
/*438E90[265-209] ->230B90: alternate3908/BD1A, normal380C/BD26/27.
 * These are the actual one-row frame-zero C2 records, not a direct EST call. */
static inline const uint8_t *gh_r704_pair_effect_record(const gh_actor_model *model)
{
  if (!gh_enemy_r704_model(model) || !model->motion_owner)
    return NULL;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (gh_r704_fxword(p + 0x2f4) != 0x11700u || p[0x17c3] || !m->bound || !m->complete ||
      !m->sequence_valid || m->flags || m->blend_frames != 3 || m->start_frame_bits ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || (gh_r704_fxword(p + 0x3ae) & 65535u) != 1 ||
      !(p[0x410] & 0x80))
    return NULL;
  const unsigned alternate = (gh_r704_fxword(p + 0x16d4) & 0x20000000u) != 0;
  const unsigned row = alternate ? 0x3908 : 0x380c;
  if (m->motion.offset != gh_r704_fxword(r + row) || (m->sequence_offset != gh_r704_fxword(r + row + 4) &&
                                                      m->sequence_offset != gh_r704_fxword(r + row + 8)))
    return NULL;
  const unsigned member = alternate                                           ? 0x1a
                          : m->sequence_offset == gh_r704_fxword(r + row + 8) ? 0x27
                                                                              : 0x26;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4) || r[seq + 0x1c] != 1)
    return NULL;
  uint16_t off, count;
  memcpy(&off, r + seq + 20, 2);
  memcpy(&count, r + seq + 22, 2);
  if (count != 1 || off < 32 || off > n - seq || n - seq - off < 12)
    return NULL;
  const uint8_t *c = r + seq + off, *pending = p + 0x3b0;
  return !gh_r704_fxword(c) && !c[4] && !c[5] && !c[6] && c[7] == 0xbd && c[8] == member && c[9] == 255 &&
                 c[10] == 7 && !c[11] && pending[0] == 0xbd && pending[1] == member && !pending[2] &&
                 !pending[3] && !gh_r704_fxword(pending + 4) && pending[8] == 255 && pending[9] == 7 &&
                 !pending[10] && !pending[11]
             ? c
             : NULL;
}
/*21E3A0's six original attacks publish their own frame-zero BD
 *groups. Authenticate both heat SEQs and exact pending14FB48 record. */
static inline const uint8_t *gh_r704_braced_melee_effect_record(const gh_actor_model *model)
{
  if (!gh_enemy_r704_model(model) || !model->motion_owner)
    return NULL;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const size_t n = e->resource.file_extent;
  if (gh_r704_fxword(p + 0x2f4) != 0x11500u || p[0x2f7] || p[0x17c3] ||
      !(gh_r704_fxword(p + 0x16d0) & 0x800000u) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || (gh_r704_fxword(p + 0x3ae) & 65535u) != 1 ||
      !(p[0x410] & 0x80) || m->sequence_stage || !m->sequence_effect_gate ||
      memcmp(p + 0x41c, &m->sequence_time, 4) || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window <= 0 || m->sequence_time < 0 ||
      m->sequence_time >= m->sequence_window)
    return NULL;
  static const struct {
    unsigned row, normal, hot;
  } calls[] = {{0x37a0, 6, 7},       {0x37d0, 8, 0},       {0x37dc, 10, 11},
               {0x38f0, 0x1c, 0x1c}, {0x38fc, 0x20, 0x20}, {0x391c, 0x24, 0x25}};
  unsigned member = 0;
  for (unsigned i = 0; i < sizeof(calls) / sizeof(*calls); i++)
    if (m->motion.offset == gh_r704_fxword(r + calls[i].row)) {
      if (m->sequence_offset == gh_r704_fxword(r + calls[i].row + 4))
        member = calls[i].normal;
      else if (calls[i].hot && m->sequence_offset == gh_r704_fxword(r + calls[i].row + 8))
        member = calls[i].hot;
    }
  const size_t seq = m->sequence_offset;
  if (!member || seq > n || n - seq < 32)
    return NULL;
  const unsigned off = r[seq + 20] + 256u * r[seq + 21], count = r[seq + 22] + 256u * r[seq + 23];
  const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0xbd, (uint8_t)member, 255, 7, 0};
  if (memcmp(r + seq, "SEQ", 4) || r[seq + 0x1c] != 1 || count != 1 || off < 32 || off > n - seq ||
      n - seq - off < 12 || memcmp(r + seq + off, literal, 12) ||
      gh_r704_fxword(p + 0x3b0) != (0xbdu | (member << 8)) || gh_r704_fxword(p + 0x3b4) ||
      gh_r704_fxword(p + 0x3b8) != 0x7ffu)
    return NULL;
  return r + seq + off;
}
/*443AC0[265] standing-death3988's exact original BD2B C2. */
static inline const uint8_t *gh_r704_hold_death_effect_record(const gh_actor_model *model)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !gh_r704_hold_death_binding(&m->b) || !gh_r704_hold_bound(m, 0x3988))
    return NULL;
  const uint8_t *p = model->root.bytes, *r = m->b.resource;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  /*The real queued C2, exact3988 invocation and239184 birth receipt
  *are the authority here;25EC50's death flags do not make an attack. */
  if (seq > n || n - seq < 0x74 || p[0x2f6] != 1 || (gh_r704_fxword(p + 0x3ae) & 65535u) != 1)
    return NULL;
  static const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0xbd, 0x2b, 0xff, 7, 0};
  const uint8_t *s = r + seq;
  return !memcmp(s, "SEQ\0", 4) && s[0x1c] == 1 && s[0x14] == 0x68 && !s[0x15] && s[0x16] == 1 &&
                 !s[0x17] && !memcmp(s + 0x68, literal, 12) && gh_r704_fxword(p + 0x3b0) == 0x2bbdu &&
                 !gh_r704_fxword(p + 0x3b4) && gh_r704_fxword(p + 0x3b8) == 0x7ffu
             ? s + 0x68
             : NULL;
}

/*2269F0: normal37E8/37EC, heat37F0 and alternate38E8/38EC
 *publish three different original groups. They share the native lifetime. */
static inline const uint8_t *gh_r704_ranged23_effect_record(const gh_actor_model *model)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !gh_r704_ranged_bound(m))
    return NULL;
  const uint8_t *p = model->root.bytes, *r = m->b.resource;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  if (p[0x2f6] != 1 || (gh_r704_fxword(p + 0x3ae) & 65535u) != 1 || !(p[0x410] & 0x80) || seq > n ||
      n - seq < 32)
    return NULL;
  const unsigned member = m->motion.offset == gh_r704_fxword(r + 0x38e8) ? 0x22
                          : seq == gh_r704_fxword(r + 0x37f0)            ? 5
                                                                         : 1;
  const uint8_t *s = r + seq;
  const size_t at = s[0x14] + 256u * s[0x15];
  const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0xbd, (uint8_t)member, 255, 7, 0};
  return !memcmp(s, "SEQ\0", 4) && s[0x1c] == 1 && s[0x16] == 1 && !s[0x17] && at >= 32 && at <= n - seq &&
                 n - seq - at >= 12 && !memcmp(s + at, literal, 12) &&
                 gh_r704_fxword(p + 0x3b0) == (0xbdu | (member << 8)) && !gh_r704_fxword(p + 0x3b4) &&
                 gh_r704_fxword(p + 0x3b8) == 0x7ffu
             ? s + at
             : NULL;
}

static inline const uint8_t *gh_r704_effect_record(const gh_actor_model *model)
{
  const uint8_t *ranged23=gh_r704_ranged23_effect_record(model);if(ranged23)return ranged23;
  const uint8_t *hold_death=gh_r704_hold_death_effect_record(model);if(hold_death)return hold_death;
  if (gh_enemy_r704_model(model) && model->motion_owner) {
    const gh_enemy_entry *e = model->enemy_entry;
    const gh_actor_motion *m = model->motion_owner;
    const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
    const size_t n = e->resource.file_extent, seq = m->sequence_offset;
    if (gh_r704_fxword(p + 0x2f4) == 0x13100u && !p[0x17c3] && m->bound && m->complete &&
        m->sequence_valid && !m->start_frame_bits && m->blend_frames == 3 && !m->flags &&
        gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) &&
        m->motion.offset == gh_r704_fxword(r + 0x3914) && seq == gh_r704_fxword(r + 0x3918) && seq <= n &&
        n - seq >= 32) {
      const unsigned off = r[seq + 20] + 256u * r[seq + 21];
      const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0xbd, 0x1e, 255, 7, 0};
      if (!memcmp(r + seq, "SEQ\0", 4) && r[seq + 28] == 1 && r[seq + 22] == 1 && !r[seq + 23] &&
          off >= 32 && off <= n - seq && n - seq - off >= 12 && !memcmp(r + seq + off, literal, 12) &&
          (gh_r704_fxword(p + 0x3ae) & 65535u) == 1 && (p[0x410] & 0x80) &&
          gh_r704_fxword(p + 0x3b0) == 0x1ebdu && !gh_r704_fxword(p + 0x3b4) &&
          gh_r704_fxword(p + 0x3b8) == 0x7ffu && !m->sequence_stage && m->sequence_effect_gate &&
          !memcmp(p + 0x41c, &m->sequence_time, 4) && isfinite(m->sequence_time) &&
          isfinite(m->sequence_window) && m->sequence_window > 0 && m->sequence_time >= 0 &&
          m->sequence_time < m->sequence_window)
        return r + seq + off;
    }
  }
  const uint8_t *braced=gh_r704_braced_melee_effect_record(model);if(braced)return braced;
  const uint8_t *pair = gh_r704_pair_effect_record(model);
  if(pair)return pair;
  const uint8_t *split = gh_r704_split_effect_record(model);
  if (split)
    return split;
  if (!gh_enemy_r704_model(model) || !model->motion_owner)
    return NULL;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (gh_r704_fxword(p + 0x2f4) != 0x3000u + ((uint32_t)p[0x2f6] << 16) ||
      (p[0x2f6] != 1 && p[0x2f6] != 3 && p[0x2f6] != 5) || p[0x2f7] || p[0x17c3] || !m->sequence_valid ||
      !m->bound || !m->complete || m->flags || m->blend_frames != 3 ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || (gh_r704_fxword(p + 0x3ae) & 65535u) != 1 ||
      !(p[0x410] & 0x80))
    return NULL;
  const unsigned row = p[0x2f6] == 1 ? 0x3758 : p[0x2f6] == 3 ? 0x37ac : 0x37b8;
  const unsigned member = p[0x2f6] == 1 ? 0x11 : p[0x2f6] == 3 ? 0x12 : 0x14;
  if (m->motion.offset != gh_r704_fxword(r + row) ||
      (m->sequence_offset != gh_r704_fxword(r + row + 4) &&
       !(row == 0x37ac && m->sequence_offset == gh_r704_fxword(r + row + 8))))
    return NULL;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4) || r[seq + 0x1c] != 1)
    return NULL;
  uint16_t off, count;
  memcpy(&off, r + seq + 20, 2);
  memcpy(&count, r + seq + 22, 2);
  if (count != 1 || off < 32 || off > n - seq || n - seq - off < 12)
    return NULL;
  const uint8_t *a = r + seq + off, *b = p + 0x3b0;
  const unsigned flags = member == 0x12 ? 3 : 7;
  return !gh_r704_fxword(a) && !a[4] && !a[5] && !a[6] && a[7] == 0xbd && a[8] == member && a[9] == 255 &&
                 a[10] == flags && !a[11] && b[0] == 0xbd && b[1] == member && !b[2] && !b[3] &&
                 !gh_r704_fxword(b + 4) && b[8] == 255 && b[9] == flags && !b[10] && !b[11]
             ? a
             : NULL;
}
int gh_enemy_r704_effect_source(const gh_actor_model *, const gh_effect_create_call *,
                                const gh_effect_create_request *);
gh_effect_status gh_effect_create_r704_attack(gh_effect_create_call *, const gh_effect_create_request *,
                                              const gh_actor_model *);
int gh_effect_r704_esp10_bound(const gh_game_effects*,const gh_effect_esp_view*);
int gh_effect_r704_split_class2_emitter_bound(const gh_game_effects*,const gh_effect_emitter_view*);
int gh_effect_r704_esp10_nested_emitter_bound(const gh_game_effects *, const gh_effect_emitter_view *);
gh_effect_status gh_effect_create_r704_esp10_nested(gh_effect_create_call *, gh_game_effects *, unsigned,
                                                    uint32_t, const float[3], const float[3],
                                                    const float[4], float);
int gh_effect_r704_native_emitter_is_bound(const gh_game_effects*,const gh_effect_emitter_view*);
int gh_effect_r704_native_esp_is_bound(const gh_game_effects*,const gh_effect_esp_view*);
int gh_effect_r704_37e_copies15_is_bound(const gh_game_effects*,const gh_effect_esp_view*);
int gh_effect_r704_actor_root_emitter_bound(const gh_game_effects*,const gh_effect_emitter_view*);
#endif
