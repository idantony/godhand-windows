#ifndef GH_GAME_ENEMY_GUARD_MOTION_H
#define GH_GAME_ENEMY_GUARD_MOTION_H

#include "game_enemy_hit_reaction.h"
#include "game_enemy_entry.h"
#include "game_actor_motion.h"
#include "game_actor_sequence.h"

/* 23AFD8 dispatches the guard and its exit separately. They have
 * different lower bounds and two unrelated exits reuse their opening
 * pair. Keep the entry side effect separate from the motion offset. */
typedef struct gh_enemy_guard_motion {
  unsigned row;
  unsigned callback;
} gh_enemy_guard_motion;

static inline gh_enemy_guard_motion gh_enemy_guard_row(const void *elf, size_t bytes, unsigned dep,
                                                       int exiting)
{
  const unsigned leaf = exiting
                            ? gh_enemy_switch_target(elf, bytes, 0x43a840, 0x7a, dep - 0x205u, 0x23b454)
                            : gh_enemy_switch_target(elf, bytes, 0x43a640, 0x7d, dep - 0x202u, 0x23b074);
  if (exiting) {
    switch (leaf) {
    case 0x23b454:
      return (gh_enemy_guard_motion){0x3a4, 0};
    case 0x23b464:
      return (gh_enemy_guard_motion){0x1b88, 0};
    case 0x23b474:
      return (gh_enemy_guard_motion){0x2bb8, 0};
    case 0x23b484:
      return (gh_enemy_guard_motion){0x36a0, 0};
    case 0x23b494:
      return (gh_enemy_guard_motion){0xb7c, 0};
    case 0x23b4a4:
      return (gh_enemy_guard_motion){0x3c14, 0};
    case 0x23b4b4:
      return (gh_enemy_guard_motion){0x3c24, 0};
    case 0x23b4c4:
      return (gh_enemy_guard_motion){0x1a20, 0};
    case 0x23b4d4:
      return (gh_enemy_guard_motion){0x1a20, 0};
    case 0x23b4e4:
      return (gh_enemy_guard_motion){0x326c, 0};
    case 0x23b4f4:
      return (gh_enemy_guard_motion){0x3724, 0};
    case 0x23b504:
      return (gh_enemy_guard_motion){0x1e3c, 0};
    case 0x23b514:
      return (gh_enemy_guard_motion){0x1f88, 0};
    case 0x23b524:
      return (gh_enemy_guard_motion){0x17e8, 0};
    case 0x23b534:
      return (gh_enemy_guard_motion){0x3b0c, 0};
    case 0x23b544:
      return (gh_enemy_guard_motion){0x346c, 0};
    case 0x23b554:
      return (gh_enemy_guard_motion){0x1d58, 0};
    case 0x23b564:
      return (gh_enemy_guard_motion){0x2ed4, 0};
    case 0x23b574:
      return (gh_enemy_guard_motion){0x23b0, 0};
    case 0x23b584:
      return (gh_enemy_guard_motion){0x13c0, 0};
    default:
      return (gh_enemy_guard_motion){0};
    }
  }
  switch (leaf) {
  case 0x23b074:
    return (gh_enemy_guard_motion){0x39c, 0};
  case 0x23b084:
    return (gh_enemy_guard_motion){0x1b80, 0};
  case 0x23b094:
    return (gh_enemy_guard_motion){0x7c4, 0};
  case 0x23b0a4:
    return (gh_enemy_guard_motion){0x2ba8, 0};
  case 0x23b0b4:
    return (gh_enemy_guard_motion){0x3698, 0};
  case 0x23b0c4:
    return (gh_enemy_guard_motion){0xb74, 0};
  case 0x23b0d4:
    return (gh_enemy_guard_motion){0x3c0c, 0};
  case 0x23b0e4:
    return (gh_enemy_guard_motion){0x3c1c, 0x26b1e8};
  case 0x23b0fc:
    return (gh_enemy_guard_motion){0x1e34, 0};
  case 0x23b10c:
    return (gh_enemy_guard_motion){0x1f80, 0};
  case 0x23b11c:
    return (gh_enemy_guard_motion){0x17d8, 0};
  case 0x23b12c:
    return (gh_enemy_guard_motion){0x3afc, 0};
  case 0x23b13c:
    return (gh_enemy_guard_motion){0x345c, 0};
  case 0x23b14c:
    return (gh_enemy_guard_motion){0x1a18, 0x2cba48};
  case 0x23b1a4:
    return (gh_enemy_guard_motion){0x1a18, 0};
  case 0x23b1b4:
    return (gh_enemy_guard_motion){0x326c, 0};
  case 0x23b1c4:
    return (gh_enemy_guard_motion){0x3724, 0};
  case 0x23b1d4:
    return (gh_enemy_guard_motion){0x1d50, 0};
  case 0x23b1e4:
    return (gh_enemy_guard_motion){0x2ecc, 0};
  case 0x23b1f4:
    return (gh_enemy_guard_motion){0x23a8, 0};
  case 0x23b204:
    return (gh_enemy_guard_motion){0x13b8, 0};
  default:
    return (gh_enemy_guard_motion){0};
  }
}
/* The original23AFD8 row is selected by the live dependency, as in Move.
 * This is a C1/resource proof only: action, HP, timer, rank, Take and the
 * counter's refund/cue retry remain the caller's original decisions. */
static inline unsigned gh_enemy_guard_issued_row(const gh_enemy_entry *entry, const gh_actor_motion *motion,
                                                 unsigned flags)
{
  if (!entry || !motion || !entry->object.view.bytes || entry->object.view.size <= 0x17c3 ||
      motion->b.model != &entry->initialize.model.model ||
      motion->b.model->root.bytes != entry->object.view.bytes ||
      !gh_enemy_entry_model_has_registered_resource(motion->b.model) ||
      !gh_actor_motion_matches_enemy_call(entry, motion, flags, 1, 0) || motion->flags != flags ||
      motion->blend_frames != 3)
    return 0;
  const uint8_t *actor = entry->object.view.bytes;
  if (actor[0x17c3] > 1 || flags != 2u * actor[0x17c3])
    return 0;
  const gh_enemy_guard_motion guard =
      gh_enemy_guard_row(entry->b.boot_elf, entry->b.boot_elf_bytes, gh_elf_le32(actor + 0x564), 0);
  const gh_object_view *resource = &entry->resource;
  if (!guard.row || !resource->file_extent_known || resource->file_extent > resource->size ||
      resource->file_extent < 8 || guard.row > resource->file_extent - 8 ||
      motion->motion.offset != gh_elf_le32(resource->bytes + guard.row) ||
      motion->sequence_offset != gh_elf_le32(resource->bytes + guard.row + 4))
    return 0;
  return guard.row;
}

/* Sample the issued SEQ interval, not the next +430 animation cursor.
 * The guard can survive a selector change or a paused20B18C refund. */
static inline int gh_enemy_guard_sampled(const gh_enemy_entry *entry, const gh_actor_motion *motion,
                                         const uint8_t *actor, unsigned flags, unsigned interval_count,
                                         unsigned expected_mask)
{
  return entry && actor == entry->object.view.bytes && gh_enemy_guard_issued_row(entry, motion, flags) &&
         motion->sequence_time >= 0 && motion->sequence_time < motion->motion.frames &&
         interval_count <= 0xffffu && gh_elf_le16(actor + 0x3ac) == expected_mask &&
         gh_actor_sequence_completed_mask(motion, actor, (int)interval_count, expected_mask);
}
#endif
