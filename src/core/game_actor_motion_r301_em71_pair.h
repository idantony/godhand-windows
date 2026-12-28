#ifndef GH_R301_EM71_PAIR_H
#define GH_R301_EM71_PAIR_H
#include "game_actor_motion_r301_em71_grab.h"
/* The enemy in slot 2 owns both sides of the grab. It can still lend
 * the animation resource while its next motion is being bound. */
/* 236BD4 subtracts a rank-dependent amount separately from Take.
 * The pre-hit ledger still identifies the original three-point hit. */
static inline int gh_r301_em71_escape_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_r301_em71_body_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = p[0x54a] + 256u * p[0x54b], saved = gh_r607_light_word(p + 0x17ac);
  const unsigned gap = saved > hp ? saved - hp : 0;
  return hp && hp < 0x8000 && saved <= (p[0x548] + 256u * p[0x549]) &&
         (gap == 23 || gap == 21 || gap == 18) && gh_r607_light_word(p + 0x17b4) == 3 &&
         !gh_r607_light_word(p + 0x6ec) && !gh_r607_light_word(p + 0x6f0) &&
         !gh_r607_light_word(p + 0x700) && !gh_r607_light_word(p + 0x704);
}
/* 11CE7C continues PL00's borrowed 101C after 236C18. The captor
 * can finish F34, idle and choose its next move before PL00 releases
 * the resource. Check its registered owner here. The player must
 * still hold the original phase-seven invocation, not a new binding. */
static inline int gh_r301_em71_escape_tail_lender(const gh_enemy_entry *e, const gh_boot_work *work)
{
  const gh_actor_model *model = e ? &e->initialize.model.model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  return e && work && e->b.work == work && e->published && e->handle && m && m->b.model == model &&
         model->ready && model->parts_ready && gh_r301_em71_escape_paid(&m->b);
}
static inline int gh_r301_em71_pair_source(const gh_enemy_entry *e, const gh_boot_work *work)
{
  const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
  if (!e || !work || e->b.work != work || work->room != 0x301 || !e->published || !e->handle ||
      !m->motion_owner || m->motion_owner->b.model != m || !m->ready || !m->parts_ready ||
      !gh_r301_em71_turn_resource(&m->motion_owner->b))
    return 0;
  const uint8_t *p = e->object.view.bytes;
  const gh_actor_motion *motion = m->motion_owner;
  /* 236B00 selects 6C before the player finishes 1024. The enemy may
  * still own 1004 or have already started the 2248 wait. Neither
  * case can initiate another catch. */
  if (gh_r607_light_word(p + 0x2f4) == 0x16c00u)
    return !motion->start_frame_bits && motion->blend_frames == 10 && motion->flags == 2u * p[0x17c3] &&
           gh_actor_motion_matches_enemy_call(e, motion, 2, 1, 0) &&
           motion->motion.offset == gh_r607_light_word(e->resource.bytes + 0x2248) &&
           motion->sequence_offset == gh_r607_light_word(e->resource.bytes + 0x224c);
  if (gh_r607_light_word(p + 0x2f4) == 0x6c00u)
    return p[0x436] && motion->bound && motion->complete && motion->sequence_valid && !motion->step_stage &&
           !motion->sequence_stage && !motion->sequence_pending && !motion->start_frame_bits &&
           motion->blend_frames == 3 && !motion->flags &&
           gh_actor_motion_matches_enemy_call(e, motion, 0, 1, 0) &&
           motion->motion.offset == gh_r607_light_word(e->resource.bytes + 0x1004) &&
           motion->sequence_offset == gh_r607_light_word(e->resource.bytes + 0x1008);
  return (gh_r607_light_word(p + 0x2f4) & 0xff00ffffu) == 0x4f00u && p[0x2f6] <= 7;
}
static inline int gh_r301_em71_pair_lender(const gh_enemy_entry *e, const gh_boot_work *work)
{
  if (!gh_r301_em71_pair_source(e, work))
    return 0;
  const gh_actor_motion *m = e->initialize.model.model.motion_owner;
  const uint8_t *p = e->object.view.bytes;
  if ((gh_r607_light_word(p + 0x2f4) & 0xffffu) == 0x6c00u)
    return 1; /* source proved exact terminal C1 */
  const unsigned phase = p[0x2f6], row = phase >= 6   ? 0xffcu
                                         : phase >= 4 ? 0x1004u
                                         : phase >= 2 ? 0xff4u
                                                      : 0x100cu;
  if (!phase && gh_r301_em71_grab_row(m))
    return 1;
  return m->bound && m->complete && m->sequence_valid && !m->start_frame_bits && !m->flags &&
         gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) &&
         ((m->blend_frames == (phase >= 4 ? 3u : 0u) &&
           m->motion.offset == gh_r607_light_word(e->resource.bytes + row) &&
           m->sequence_offset == gh_r607_light_word(e->resource.bytes + row + 4)) ||
          /* The old C1 survives native phase2/4 until its own next binding. */
          (phase == 2 && p[0x436] && !m->blend_frames &&
           m->motion.offset == gh_r607_light_word(e->resource.bytes + 0x100c) &&
           m->sequence_offset == gh_r607_light_word(e->resource.bytes + 0x1010)) ||
          (phase == 4 && p[0x436] && !m->blend_frames &&
           m->motion.offset == gh_r607_light_word(e->resource.bytes + 0xff4) &&
           m->sequence_offset == gh_r607_light_word(e->resource.bytes + 0xff8)) ||
          /* Escape can be selected before the previous paired clip ends. */
          (phase == 6 && !m->blend_frames &&
           ((m->motion.offset == gh_r607_light_word(e->resource.bytes + 0x100c) &&
             m->sequence_offset == gh_r607_light_word(e->resource.bytes + 0x1010)) ||
            (m->motion.offset == gh_r607_light_word(e->resource.bytes + 0xff4) &&
             m->sequence_offset == gh_r607_light_word(e->resource.bytes + 0xff8)))));
}
static inline int gh_r301_em71_pair_enemy_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                     size_t seq, uint32_t start, unsigned blend,
                                                     uint16_t flags)
{
  const gh_enemy_entry *e = b && b->model ? b->model->enemy_entry : NULL;
  if (!e || !gh_r301_em71_pair_source(e, b->work) ||
      (gh_r607_light_word(e->object.view.bytes + 0x2f4) & 0xff00ffffu) != 0x4f00u)
    return 0;
  const unsigned phase = e->object.view.bytes[0x2f6], row = phase >= 6   ? 0xffcu
                                                            : phase >= 4 ? 0x1004u
                                                            : phase >= 2 ? 0xff4u
                                                                         : 0x100cu;
  return b->model == &e->initialize.model.model && b->resource == e->resource.bytes &&
         b->resource_bytes == e->resource.file_extent && !start && !flags &&
         blend == (phase >= 4 ? 3u : 0u) && mot == gh_r607_light_word(b->resource + row) &&
         seq == gh_r607_light_word(b->resource + row + 4);
}
/* 23CFB0 selects the normal 2248/224C wait. 23D114 reads the
 * actor's mirror again even though the paired attack used flags zero. */
static inline int gh_r301_em71_wait_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r301_em71_turn_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r607_light_word(p + 0x2f4) & 0xff00ffffu) == 0x6c00u && p[0x2f6] <= 1;
}
static inline int gh_r301_em71_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  return gh_r301_em71_wait_resource(b) && !start && blend == 10 &&
         flags == 2u * b->model->root.bytes[0x17c3] && mot == gh_r607_light_word(b->resource + 0x2248) &&
         seq == gh_r607_light_word(b->resource + 0x224c);
}
/* Actual ELF:434E2C->211E90 CF8/CFC;43502C->21234C D18/D1C;
 *43522C->2124D4 D20/D24. Same paid registered stamp2, no new actor admission. */
static inline int gh_r301_em71_idle_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if ((!gh_r301_em71_turn_resource(b)&&!gh_r301_em71_escape_paid(b)) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r607_light_word(p + 0x2f4) & 0xffffu) || p[0x2f6] > 3 || p[0x2f7] || flags != 2u * p[0x17c3])
    return 0;
  /*211C08 can publish phase0/2 before replacing the retained C1.
  *The production owner validates pending calls and exact issued receipts. */
  return (mot == gh_r607_light_word(b->resource + 0xcf8) &&
          seq == gh_r607_light_word(b->resource + 0xcfc)) ||
         (mot == gh_r607_light_word(b->resource + 0xd18) &&
          seq == gh_r607_light_word(b->resource + 0xd1c)) ||
         (mot == gh_r607_light_word(b->resource + 0xd20) && seq == gh_r607_light_word(b->resource + 0xd24));
}
#endif
