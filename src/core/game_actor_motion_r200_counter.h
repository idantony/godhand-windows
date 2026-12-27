#ifndef GH_R200_COUNTER_H
#define GH_R200_COUNTER_H
#include "game_actor_motion_r200_square.h"
#include "game_actor_motion_r200_em1a_counter.h"
/* 20D324 restores17AC before274238 publishes6900 variant1. The old
 * authenticated short/grab C1 survives until23AFD8 binds7C4. */
static inline int gh_r200_counter_refund(const gh_actor_motion_bindings *b)
{
  if(gh_r200_em1a_square_resource(b))return gh_r200_em1a_counter_refund(b);
  if (!gh_r200_square_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r200_square_word(p + 0x548) >> 16;
  return (gh_r200_square_word(p + 0x2f4) & 65535u) == 0x6900u && p[0x2f6] <= 3 && p[0x2f7] == 1 &&
         hp >= 3 && hp < 0x8000u && gh_r200_square_word(p + 0x17ac) == hp &&
         hp <= (gh_r200_square_word(p + 0x548) & 65535u) && gh_r200_square_word(p + 0x17b4) == 3 &&
         !p[0x17b9] && p[0x17ba] == 1 && p[0x17bb] == 1 && p[0x17bc] == 1 && p[0x17bd] == 1;
}
/* Sample the issued guard independently of its mutable Take ledger.
 *20A524 overwrites17AC and debits before20AF18 tests this same C1. */
static inline unsigned gh_r200_counter_clip(const gh_actor_motion *m)
{
  if(m&&gh_r200_em1a_square_resource(&m->b))return gh_r200_em1a_counter_clip(m);
  if (!m || !gh_r200_square_resource(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  uint16_t count, flags;
  const uint8_t *interval = gh_twin_sample_intervals(m, p, 1, &count, &flags);
  if (!interval || count || flags || m->start_frame_bits || m->flags != 2u * p[0x17c3] ||
      gh_actor_sequence_interval_mask(interval, count, m->sequence_time, m->sequence_window) != flags)
    return 0;
  const unsigned rows[2] = {0x7c4, 0x3a4};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.frames == (i ? 16u : 31u) && m->blend_frames == (i ? 10u : 3u) &&
        m->motion.offset == gh_r200_square_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r200_square_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r200_counter_source(const gh_actor_motion *m)
{
  if(m&&gh_r200_em1a_square_resource(&m->b))return gh_r200_em1a_counter_source(m);
  return m && gh_r200_counter_refund(&m->b) && !m->b.model->root.bytes[0x2f6] &&
         (gh_r200_square_row(m) || gh_r200_counter_clip(m));
}
/* 43A640[202-202]->23B094;202 is below43A840's205 base, so
 * phase2 uses the original default23B454 row3A4. */
static inline int gh_r200_counter_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  if(gh_r200_em1a_square_resource(b))return gh_r200_em1a_counter_parameters(b,mo,se,start,blend,flags);
  if (!gh_r200_counter_refund(b) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const unsigned phase = b->model->root.bytes[0x2f6];
  const unsigned row = phase < 2 ? 0x7c4 : 0x3a4;
  return blend == (phase < 2 ? 3u : 10u) && mo == gh_r200_square_word(b->resource + row) &&
         se == gh_r200_square_word(b->resource + row + 4);
}
static inline int gh_r200_counter_bound(const gh_actor_motion *m)
{
  if(m&&gh_r200_em1a_square_resource(&m->b))return gh_r200_em1a_counter_bound(m);
  if (!m || !gh_r200_counter_refund(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  /* Phase2 still carries7C4 until the original exit bind completes. */
  if (p[0x2f6] == 2 && !m->start_frame_bits && m->blend_frames == 3 && m->flags == 2u * p[0x17c3] &&
      m->motion.frames == 31 && m->motion.offset == gh_r200_square_word(m->b.resource + 0x7c4) &&
      m->sequence_offset == gh_r200_square_word(m->b.resource + 0x7c8))
    return 1;
  return gh_r200_counter_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags) &&
         m->motion.frames == (p[0x2f6] < 2 ? 31 : 16);
}
/* Only the synchronous native274238 callback may create CORE7C. A
 * captured voice retains its existing source/epoch lifetime afterwards. */
static inline int gh_r200_counter_sound_request(const gh_actor_model *model,
                                                const gh_motion_sound_request *q)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || m->b.model != model || !q || model->counter_sound_request != q || !gh_r200_counter_source(m) ||
      q->model != model || q->actor != &model->enemy_entry->object.view || q->bank || q->program != 0x7c ||
      q->part || q->other_actor || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface)
    return 0;
  for (unsigned i = 0; i < sizeof(q->sequence_record); i++)
    if (q->sequence_record[i])
      return 0;
  return 1;
}
#endif
