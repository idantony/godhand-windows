#ifndef GH_GAME_ENEMY_DESTINATION_H
#define GH_GAME_ENEMY_DESTINATION_H
#include "../assets/elf_file_span.h"
#include "game_actor_motion.h"
#include "game_init.h"
#include <string.h>

typedef struct {
  unsigned motion, sequence;
} gh_enemy_walk_pair;

/* 436690 routes modes 0, 2, 4, 6 and 8 through the same dispatcher.
 * Use the live dependency after model exchange. Special destinations
 * with an extra sound or linked-object call stay with their owners.
 * This covers the unarmed walk, before 219360 applies held overrides. */
static inline gh_actor_motion_status gh_enemy_walk_00218d04(const void *elf, size_t bytes,
                                                            unsigned dependency, unsigned variant,
                                                            unsigned mode, gh_enemy_walk_pair *out)
{
  if (!out)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (mode > 8 || mode % 2 || variant > 1)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  const uint8_t *modes = gh_elf_file_span(elf, bytes, 0x436690, 9 * 4);
  if (!modes)
    return GH_ACTOR_MOTION_BOUNDS;
  if (gh_elf_le32(modes + 4 * mode) != 0x218d04)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  uint32_t target = 0x218d30;
  const unsigned index = dependency - 0x202u;
  if (index < 125) {
    const uint8_t *table = gh_elf_file_span(elf, bytes, 0x4366e0, 125 * 4);
    if (!table)
      return GH_ACTOR_MOTION_BOUNDS;
    target = gh_elf_le32(table + 4 * index);
  }
  unsigned row;
  switch (target) {
  case 0x218d30:
    row = 0xc0;
    break;
  case 0x218d5c:
    row = 0xc0;
    break;
  case 0x218d6c:
    row = 0x660;
    break;
  case 0x218d94:
    row = 0x25ec;
    break;
  case 0x218da4:
    row = variant ? 0x114 : 0x660;
    break;
  case 0x218df0:
    row = 0x35e4;
    break;
  case 0x218e00:
    row = 0x10c0;
    break;
  case 0x218e2c:
    row = 0x3ca0;
    break;
  case 0x218e3c:
    row = 0x1fc8;
    break;
  case 0x218e68:
    row = 0x840;
    break;
  case 0x218e94:
    row = 0x1ec4;
    break;
  case 0x218ec0:
    row = 0x1908;
    break;
  case 0x218eec:
    row = 0x3050;
    break;
  case 0x218efc:
    row = 0x3274;
    break;
  case 0x218f0c:
    row = 0x1578;
    break;
  case 0x218f38:
    row = 0x3a18;
    break;
  case 0x218f48:
    row = 0x3430;
    break;
  case 0x218f74:
    row = 0xd10;
    break;
  case 0x218f84:
    row = 0xd38;
    break;
  case 0x218f94:
    row = 0x2454;
    break;
  case 0x218fa4:
    row = 0x2154;
    break;
  case 0x218fb4:
    row = 0x2d54;
    break;
  case 0x21934c:
    row = 0x228c;
    break;
  default:
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  *out = (gh_enemy_walk_pair){row, row + (target == 0x218d5c ? 8u : 4u)};
  return GH_ACTOR_MOTION_OK;
}
/* 218FC4 and 21915C use the same dependency index as 218D04.
 * Runs of four-instruction leaves load adjacent MOT and SEQ words.
 * The linked object at 219248 and the voice calls at 2190F0 / 2192E8
 * must keep their own service order. Neither is a load-only leaf. */
static inline gh_actor_motion_status gh_enemy_destination_pair(const void *elf, size_t bytes,
                                                               unsigned dependency, unsigned mode,
                                                               gh_enemy_walk_pair *out)
{
  if (!out)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (!(mode & 1u))
    return gh_enemy_walk_00218d04(elf, bytes, dependency, 0, mode, out);
  if (mode > 7)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  const int escape = mode == 7;
  const uint8_t *modes = gh_elf_file_span(elf, bytes, 0x436690, 9 * 4);
  if (!modes)
    return GH_ACTOR_MOTION_BOUNDS;
  if (gh_elf_le32(modes + 4 * mode) != (escape ? 0x21915cu : 0x218fc4u))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  const unsigned index = dependency - 0x202u;
  unsigned target = escape ? 0x219188 : 0x218ff0;
  if (index < 125) {
    const uint8_t *table = gh_elf_file_span(elf, bytes, escape ? 0x436ae0 : 0x4368e0, 125 * 4);
    if (!table)
      return GH_ACTOR_MOTION_BOUNDS;
    target = gh_elf_le32(table + 4 * index);
  }

  static const uint16_t pursuit[] = {0xb0,   0x650,  0x35d4, 0x25dc, 0x10b0, 0x3c90, 0x830,  0x1fb8,
                                     0x18f8, 0x3040, 0x3274, 0x1eb4, 0x1568, 0x3a08, 0x3420, 0xd00};
  static const uint16_t retreat[] = {0x114, 0x114,  0xc0,   0x35e4, 0x10c0, 0x3ca0,
                                     0x840, 0x1fc8, 0x1ec4, 0x1908, 0x3050, 0x3274};
  static const uint16_t retreat_tail[] = {0x1578, 0x3a18, 0x3430, 0xd10, 0xd38, 0x2454, 0x2154};
  unsigned row;
  if (!escape && target >= 0x218ff0 && target <= 0x2190e0 && !(target & 15u))
    row = pursuit[(target - 0x218ff0) / 16];
  else if (!escape && (target == 0x21913c || target == 0x21914c))
    row = target == 0x21913c ? 0x2d48 : 0x227c;
  else if (escape && target >= 0x219188 && target <= 0x219238 && (target & 15u) == 8)
    row = retreat[(target - 0x219188) / 16];
  else if (escape && target >= 0x219278 && target <= 0x2192d8 && (target & 15u) == 8)
    row = retreat_tail[(target - 0x219278) / 16];
  else if (escape && (target == 0x21933c || target == 0x21934c))
    row = target == 0x21933c ? 0x2d54 : 0x228c;
  else
    return GH_ACTOR_MOTION_UNSUPPORTED;
  *out = (gh_enemy_walk_pair){row, row + 4};
  return GH_ACTOR_MOTION_OK;
}

/* 213768 uses the live dependency after texture exchange. The branch
 * targets describe an adjacent pair, a cue before the pair, or the
 * distance-dependent sequence. 213A58 reads the hand afterwards. */
typedef struct {
  unsigned row, cue;
  int choose_sequence;
} gh_enemy_approach_plan;

static inline gh_actor_motion_status gh_enemy_approach_00213768(const void *elf, size_t bytes,
                                                                unsigned dependency, unsigned flags,
                                                                gh_enemy_approach_plan *out)
{
  if (!out)
    return GH_ACTOR_MOTION_ARGUMENT;
  const unsigned index = dependency - 0x202u;
  unsigned target = 0x213794;
  if (index < 125) {
    const uint8_t *table = gh_elf_file_span(elf, bytes, 0x435500, 125 * 4);
    if (!table)
      return GH_ACTOR_MOTION_BOUNDS;
    target = gh_elf_le32(table + 4 * index);
  }

  static const uint16_t first[] = {0xc0, 0x660, 0x35e4};
  static const uint16_t middle[] = {0x10c0, 0x3ca0, 0x840,  0x1fc8, 0x1ec4, 0x1578,
                                    0x3a18, 0x3430, 0x1908, 0x3050, 0x3274};
  gh_enemy_approach_plan plan = {0};
  if (target >= 0x213794 && target <= 0x2137b4 && (target & 15u) == 4)
    plan.row = first[(target - 0x213794) / 16];
  else if (target >= 0x2137f0 && target <= 0x213890 && !(target & 15u))
    plan.row = middle[(target - 0x2137f0) / 16];
  else {
    switch (target) {
    case 0x2137c4:
      plan.row = flags & 0x04000000u ? 0x25f4 : 0x25ec;
      break;
    case 0x2138a0:
      plan.row = 0x3734;
      plan.choose_sequence = 1;
      break;
    case 0x213918:
      plan.row = 0x3d34;
      break;
    case 0x213928:
    case 0x213974:
      plan.row = target == 0x213928 ? 0xd10 : 0xd38;
      plan.cue = 6;
      break;
    case 0x2139c0:
    case 0x2139d0:
      plan.row = target == 0x2139c0 ? 0x2454 : 0x2154;
      break;
    case 0x2139e0:
      plan.row = 0x1bd0;
      plan.cue = 10;
      break;
    case 0x213a34:
    case 0x213a44:
      plan.row = target == 0x213a34 ? 0x2d54 : 0x228c;
      break;
    default:
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
  }
  *out = plan;
  return GH_ACTOR_MOTION_OK;
}

/* 213C20 overrides the rank/heat distance for two dependencies. */
static inline float gh_enemy_approach_limit(unsigned dep, float turn, float ordinary)
{
  if (dep == 0x264)
    return turn < 0x1.657184p-2f ? 9.0f : 1.0f; /* EE 3EB2B8C2 */
  return dep == 0x265 ? 1.0f : ordinary;
}

/* 213D34 falls through to 213DA4. Both read and write the SAME +5F4.
 * A paused sound resumes after its draw and before the following tick. */
enum {
  GH_APPROACH_SELECT = 79,
  GH_APPROACH_TICK6 = 84,
  GH_APPROACH_PLAY6,
  GH_APPROACH_TICK10,
  GH_APPROACH_PLAY10
};

static inline uint8_t gh_enemy_approach_first_tick(unsigned dep)
{
  if ((dep >= 0x20f && dep <= 0x211) || dep == 0x226 || (dep >= 0x270 && dep <= 0x274))
    return GH_APPROACH_TICK6;
  return dep >= 0x220 && dep <= 0x222 ? GH_APPROACH_TICK10 : GH_APPROACH_SELECT;
}

typedef gh_actor_motion_status (*gh_approach_cue_fn)(void *, unsigned);
static inline gh_actor_motion_status gh_enemy_approach_voices_00213d34(gh_game_mt *random, uint8_t *timer,
                                                                       uint8_t *stage,
                                                                       gh_approach_cue_fn play,
                                                                       void *context)
{
  while (*stage >= GH_APPROACH_TICK6 && *stage <= GH_APPROACH_PLAY10) {
    const int six = *stage <= GH_APPROACH_PLAY6;
    uint32_t value;
    memcpy(&value, timer, sizeof(value));
    if (*stage == GH_APPROACH_TICK6 || *stage == GH_APPROACH_TICK10) {
      if (value) {
        --value;
      } else {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(random, &draw))
          return GH_ACTOR_MOTION_UNSUPPORTED;
        value = 120 + draw % 60;
        ++*stage;
      }
      memcpy(timer, &value, sizeof(value));
    }
    if (*stage == GH_APPROACH_PLAY6 || *stage == GH_APPROACH_PLAY10) {
      gh_actor_motion_status status = play(context, six ? 6 : 10);
      if (status)
        return status;
    }
    *stage = six ? GH_APPROACH_TICK10 : GH_APPROACH_SELECT;
  }
  return GH_ACTOR_MOTION_OK;
}

int gh_enemy_approach_sound_request(const gh_actor_model *, const gh_motion_sound_request *);

/* 213C90 runs after the near selection, only when +5F0 was already zero. */
static inline int gh_enemy_approach_timeout_00213c90(unsigned dep)
{
  return dep == 0x20a || dep == 0x245 || dep == 0x250 || dep == 0x278 || dep == 0x279;
}
#endif
