#ifndef GH_GAME_ENEMY_GRAB_H
#define GH_GAME_ENEMY_GRAB_H

#include "game_actor_motion.h"
#include "game_enemy_hit_reaction.h"
#include "game_enemy_recovery_rows.h"

/* The live dependency, independent of the placement and EMS object. */
static inline uint32_t gh_enemy_grab_target_00234da8(const void *elf, size_t size, unsigned dep)
{
  return dep < 0x200 || dep >= 0x27f
             ? 0
             : gh_enemy_switch_target(elf, size, 0x439dc0, 125, dep - 0x202u, 0x234de0);
}

static inline unsigned gh_enemy_default_grab_row(uint32_t grab_target)
{
  return grab_target == 0x234de0 ? 0x50c : grab_target == 0x234e24 ? 0x7cc : 0;
}

typedef struct {
  unsigned row, tracking, brace, fixed_sequence;
} gh_enemy_grab_start;

/* 234DE0..2355C0. Each destination chooses a directory row and two
 * independent clocks. The caller performs the single 234F9C draw only
 * for the near branch and keeps the result across a suspended bind. */
static inline gh_enemy_grab_start gh_enemy_grab_layout(uint32_t grab_target, float distance, unsigned level,
                                                       unsigned draw)
{
  const unsigned ordinary = gh_enemy_default_grab_row(grab_target);
  if (ordinary)
    return (gh_enemy_grab_start){ordinary, 20, 0, 0};
  switch (grab_target) {
  case 0x234e68:
    return (gh_enemy_grab_start){0x2bd8, 20, 0, 0};
  case 0x234eac:
    return (gh_enemy_grab_start){0x36c4, 20, 0, 0};
  case 0x234ef0:
    return (gh_enemy_grab_start){0xc5c, 40, 30, 0};
  case 0x234f38:
    if (distance > 9.0f)
      return (gh_enemy_grab_start){0x210c, 20, 30, 0};
    return (gh_enemy_grab_start){(draw & 1u) ? 0x20cc : 0x20f0, 40, 30, 0};
  case 0x235044:
    return (gh_enemy_grab_start){0x1a58, 40, 30, 0};
  case 0x23508c:
    return (gh_enemy_grab_start){0x30f0, 40, 30, 1};
  case 0x2350ac:
    return (gh_enemy_grab_start){0x33c0, 40, 30, 0};
  case 0x2350f4:
    return (gh_enemy_grab_start){0x39d0, 40, 30, 0};
  case 0x23513c:
    return (gh_enemy_grab_start){0xfec, 50, 0, 1};
  case 0x235160:
    return (gh_enemy_grab_start){0x1d90, 25, 0, 1};
  case 0x23525c:
    return (gh_enemy_grab_start){0x2eec, 30, 0, 0};
  case 0x2352a0:
    return (gh_enemy_grab_start){distance < 4.0f ? 0x2400 : 0x2414, 15, 0, 0};
  case 0x235338:
    return (gh_enemy_grab_start){0x1b4c, 30, 0, 0};
  case 0x23537c:
    return (gh_enemy_grab_start){0x1544, 20, 0, 0};
  case 0x235400:
    return (gh_enemy_grab_start){0x1460, 20, 0, 0};
  case 0x235444:
  case 0x23547c:
    return (gh_enemy_grab_start){
        distance >= 9.0f && (grab_target == 0x23547c || level >= 4) ? 0x1494 : 0x1460, 20, 0, 0};
  case 0x2354e4:
    return (gh_enemy_grab_start){0x1494, 20, 0, 0};
  case 0x235534:
    return (gh_enemy_grab_start){0x3bcc, 40, 30, 0};
  case 0x23557c:
    return (gh_enemy_grab_start){0x3b2c, 40, 30, 0};
  default:
    return (gh_enemy_grab_start){0};
  }
}

/* 23566C binds one pair. Once selected, neither the current Heat
 * nor the distance determines which column is still playing. */
static inline int gh_enemy_grab_pair(const uint8_t *data, size_t size, size_t mot, size_t seq,
                                     gh_enemy_grab_start plan)
{
  if (!plan.row || plan.row > size || size - plan.row < (plan.fixed_sequence ? 8u : 12u))
    return 0;
  return gh_enemy_motion_pair_at(data, size, mot, seq, plan.row, 4) ||
         (!plan.fixed_sequence && gh_enemy_motion_pair_at(data, size, mot, seq, plan.row, 8));
}

/* Only four destinations can change their row with distance or a
 * random draw. The motion validator never consumes another draw. */
static inline int gh_enemy_grab_variable_row(unsigned label)
{
  return label == 0x234f38 || label == 0x2352a0 || label == 0x235444 || label == 0x23547c;
}

typedef struct {
  unsigned action, player_argument;
} gh_enemy_grab_capture;

/* Only the four capture blocks at 235A18..235AC0 branch back
 * into 235CD0. Other successes return straight to 235D94. */
static inline int gh_enemy_grab_continues(gh_enemy_grab_capture capture)
{
  return capture.action >= 0x50 && capture.action <= 0x53;
}

/* 235CD0..235D60. 26F1D8 reads the live guard timer, independently
 * of the attempted-grab latch written after this dispatch. */
static inline unsigned gh_enemy_grab_followup_00235cd0(unsigned dependency, unsigned heat, float timer,
                                                       unsigned flags)
{
  if (dependency >= 0x220 && dependency < 0x223)
    return 0x271148;
  if (dependency == 0x264)
    return flags & 0x10u ? 0x271298 : 0;
  return heat >= 3 && !(timer > 0) && (flags & 0x10u) ? 0x262aa8 : 0;
}

/* The second switch is independent of the motion directory. For example,
 * 204 and 25B issue 50C but send the same player argument as 7CC.
 * 235B88/235BC0 clear the variant before the player callback. On resume
 * the published action, not the cleared variant, identifies the branch. */
static inline gh_enemy_grab_capture
gh_enemy_grab_capture_0023587c(const void *elf, size_t size, unsigned dependency, int far, int alternate)
{
  if (dependency < 0x200 || dependency >= 0x27f)
    return (gh_enemy_grab_capture){0};
  switch (gh_enemy_switch_target(elf, size, 0x439fe0, 125, dependency - 0x202u, 0x2358a8)) {
  case 0x2358a8:
    return (gh_enemy_grab_capture){0x4d, 2};
  case 0x2358d4:
    return (gh_enemy_grab_capture){0x4e, 3};
  case 0x235900:
    return (gh_enemy_grab_capture){0x5a, 19};
  case 0x23593c:
    return (gh_enemy_grab_capture){0x4c, 0};
  case 0x235968:
    return (gh_enemy_grab_capture){0x4c, 1};
  case 0x235994:
    return (gh_enemy_grab_capture){0x5d, 21};
  case 0x2359c0:
    return (gh_enemy_grab_capture){0x5e, 23};
  case 0x2359ec:
    return (gh_enemy_grab_capture){0x4f, 4};
  case 0x235a18:
    return (gh_enemy_grab_capture){0x50, 5};
  case 0x235a44:
    return (gh_enemy_grab_capture){0x51, 6};
  case 0x235a70:
    return (gh_enemy_grab_capture){0x53, 8};
  case 0x235a9c:
    return (gh_enemy_grab_capture){0x52, 7};
  case 0x235ac8:
    return alternate ? (gh_enemy_grab_capture){0x55, 13} : (gh_enemy_grab_capture){0x54, 12};
  case 0x235afc:
    return alternate ? (gh_enemy_grab_capture){0x56, 14} : (gh_enemy_grab_capture){0x54, 12};
  case 0x235b5c:
    return (gh_enemy_grab_capture){0x5b, 20};
  case 0x235b88:
    return far ? (gh_enemy_grab_capture){0x59, 17} : (gh_enemy_grab_capture){0x58, 16};
  case 0x235bc0:
    return far ? (gh_enemy_grab_capture){0x59, 17} : (gh_enemy_grab_capture){0x61, 26};
  case 0x235c20:
    return (gh_enemy_grab_capture){0x57, 15};
  case 0x235c4c:
    return (gh_enemy_grab_capture){0x5f, 24};
  case 0x235c78:
    return (gh_enemy_grab_capture){0x60, 25};
  case 0x235ca4:
    return (gh_enemy_grab_capture){0x62, 27};
  default:
    return (gh_enemy_grab_capture){0};
  }
}

/* 12971C takes one of 42 targets. The first run of equally spaced
 * labels publishes class 1, the next class 0. Two final labels
 * share the class 1 stores. The table reorders several arguments. */
static inline unsigned gh_player_grab_state_00129718(const void *elf, size_t size, unsigned argument)
{
  const unsigned label = gh_enemy_switch_target(elf, size, 0x41ce10, 42, argument, 0);
  if (label >= 0x129758 && label < 0x1298a8 && !((label - 0x129758) % 12))
    return ((8u + (label - 0x129758) / 12) << 8) | 1u;
  if (label >= 0x1298a8 && label < 0x129968 && !((label - 0x1298a8) % 16))
    return (0x38u + (label - 0x1298a8) / 16) << 8;
  return label == 0x129968 ? 0x2401u : label == 0x129974 ? 0x2501u : 0;
}

#include "game_action_button_step.h"
#include "game_scenario_soft_event.h"

struct gh_enemy_entry;
/* The synchronous reach and delayed button share the PL00 commit.
 * Only a completed abort may publish the manager cooldown and lender. */
gh_actor_motion_status gh_player_grab_commit_00129718(uint8_t *player, uint8_t *manager, unsigned state,
                                                      gh_soft_player_abort abort_player, void *context,
                                                      uint32_t *frontier);
gh_action_step_status gh_enemy_prompt_press(gh_action_button_frame *, struct gh_enemy_entry *,
                                            gh_soft_player_abort, void *context, uint32_t *captor,
                                            uint32_t *frontier);

struct gh_enemy_actor;
int gh_enemy_grab_active_offer(const struct gh_enemy_actor *, unsigned argument);

#endif
