#ifndef GH_ACTOR_MOTION_STANDING_DEATH_H
#define GH_ACTOR_MOTION_STANDING_DEATH_H
#include "game_actor_motion.h"
#include <string.h>

/* 25EB20 supplies an adjacent MOT/SEQ pair from the actor's own directory.
 * The caller authenticates its live model and selects the format. Released
 * samples can still be identified by row, but cannot authorize a new call. */
typedef struct {
  uint16_t first;
  uint16_t frames[2];
} gh_standing_death_pair;
static const gh_standing_death_pair gh_death_acc = {0xacc, {56, 61}};
static const gh_standing_death_pair gh_death_338 = {0x338, {41, 39}};
static const gh_standing_death_pair gh_death_1338 = {0x1338, {55, 36}};

static inline unsigned gh_standing_death_row(const gh_actor_motion_bindings *b,
                                             const gh_standing_death_pair *pair, size_t motion,
                                             size_t sequence, const gh_actor_motion *sample)
{
  if (!pair || !b || !b->resource || b->resource_bytes < (size_t)pair->first + 16)
    return 0;
  for (unsigned side = 0; side < 2; ++side) {
    unsigned row = pair->first + 8 * side;
    uint32_t directory[2];
    memcpy(directory, b->resource + row, sizeof directory);
    if (motion == directory[0] && sequence == directory[1] &&
        (!sample || sample->motion.frames == pair->frames[side]))
      return row;
  }
  return 0;
}

static inline int gh_standing_death_abi(const gh_actor_motion_bindings *b, uint32_t start, uint32_t blend,
                                        uint16_t flags)
{
  return b && b->model && b->model->root.bytes && b->model->root.size > 0x17c3 && !start && blend == 5 &&
         flags == 2u * b->model->root.bytes[0x17c3];
}

static inline int gh_standing_death_parameters(const gh_actor_motion_bindings *b,
                                               const gh_standing_death_pair *pair, size_t motion,
                                               size_t sequence, uint32_t start, uint32_t blend,
                                               uint16_t flags)
{
  return pair && gh_standing_death_abi(b, start, blend, flags) &&
         gh_standing_death_row(b, pair, motion, sequence, NULL);
}

static inline int gh_standing_death_bound(const gh_actor_motion *m, const gh_standing_death_pair *pair)
{
  return pair && m && m->bound && m->complete && m->sequence_valid &&
         gh_standing_death_abi(&m->b, m->start_frame_bits, m->blend_frames, m->flags) &&
         gh_standing_death_row(&m->b, pair, m->motion.offset, m->sequence_offset, m) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
