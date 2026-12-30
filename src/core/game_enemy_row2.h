#ifndef GH_GAME_ENEMY_ROW2_H
#define GH_GAME_ENEMY_ROW2_H
#include "game_enemy_initialize.h"
#include "../assets/elf_file_span.h"
#ifdef __cplusplus
extern "C" {
#endif

/* Ordinary portions of the authored MD0 6B8 sweep. Callers must
 * also authenticate the own176-frame MOT/SEQ and completed interval.
 * Never normalize away critical100, attack02 or active/windup800. */
static inline int gh_enemy_em27_ordinary_sweep_flags(unsigned flags)
{
 return flags==0xc0u||flags==0x4c0u||flags==0xd0u;
}

size_t gh_enemy_chase_motion_row_00213ea8(uint32_t dependency);
int gh_enemy221_transform_profile(uint16_t room,uint32_t flags);
int gh_enemy220_transform_request(const gh_enemy_request *,uint16_t room);
/* 20B91C -> 25F1F0. All three variants use object 220. The retained
 * corpse bit selects another path. Callers authenticate the live child
 * or the retained pool handle and generation after 290770 unlinks it. */
static inline int gh_enemy_transform_fade_state(const gh_enemy_request *r, const uint8_t *p, size_t size)
{
  return r && p && size >= 0x16d8 && r->object_kind == 0x220 && r->entry_number == 0xff &&
         r->dependency_kind >= 0x220 && r->dependency_kind <= 0x222 &&
         gh_elf_le16(p + 0x2fe) == r->object_kind && gh_elf_le16(p + 0x640) == r->entry_number &&
         gh_elf_le32(p + 0x564) == r->dependency_kind && gh_elf_le32(p + 0x1644) == r->flags &&
         gh_elf_le16(p + 0x2f4) == 0x0202 && !p[0x2f7] && !gh_elf_le16(p + 0x54a) &&
         (gh_elf_le32(p + 0x16d4) & 0x101000u) == 0x100000u;
}

int gh_enemy_em1f_clone_request(const gh_enemy_request *,uint16_t room);

/* Original26009C..260108. This is a constructor policy, not a room
 * admission list. The emitted request can outlive the rank that chose it. */
typedef enum {
  GH_TRANSFORM_FIXED_220,
  GH_TRANSFORM_EARLY_RANK,
  GH_TRANSFORM_DOWNGRADE_222,
  GH_TRANSFORM_THREE_WAY
} gh_transform_selection_policy;

static inline gh_transform_selection_policy gh_transform_policy(uint16_t room)
{
  if (room == 0x100)
    return GH_TRANSFORM_FIXED_220;
  if (room > 0x100 && room < 0x106)
    return GH_TRANSFORM_EARLY_RANK;
  return (room >> 8) < 3 ? GH_TRANSFORM_DOWNGRADE_222 : GH_TRANSFORM_THREE_WAY;
}

/*26004C has already consumed exactly one MT word, including fixed arms.*/
static inline uint32_t gh_transform_select_dependency(uint16_t room, unsigned rank, uint32_t draw)
{
  const gh_transform_selection_policy policy = gh_transform_policy(room);
  if (policy == GH_TRANSFORM_FIXED_220)
    return 0x220;
  if (policy == GH_TRANSFORM_EARLY_RANK)
    return rank == 5 ? 0x221 : 0x220;
  const uint32_t dependency = 0x220u + draw % 3u;
  return policy == GH_TRANSFORM_DOWNGRADE_222 && dependency == 0x222 ? 0x221 : dependency;
}

/* Closed-form union over the constructor's valid historical rank/draw
 * outcomes. Never reroll MT or infer a submitted request from current rank. */
static inline unsigned gh_transform_dependency_mask(uint16_t room)
{
  switch (gh_transform_policy(room)) {
  case GH_TRANSFORM_FIXED_220:
    return 1u;
  case GH_TRANSFORM_EARLY_RANK:
  case GH_TRANSFORM_DOWNGRADE_222:
    return 3u;
  case GH_TRANSFORM_THREE_WAY:
    return 7u;
  }
  return 0;
}

/* Ordinary25E790 uses0; landing/fall uses01000000 (SEQ200 ->02000000).
 * The independent25FB20 caller passes00400000 into the same25FE30.
 * No caller produces a mixture of these mutually exclusive values. */
static inline int gh_transform_emitted_request(uint16_t room, uint32_t dependency, uint32_t flags)
{
  if (flags != 0 && flags != 0x01000000u && flags != 0x02000000u && flags != 0x00400000u)
    return 0;
  if (dependency < 0x220u || dependency > 0x222u)
    return 0;
  return (gh_transform_dependency_mask(room) & (1u << (dependency - 0x220u))) != 0;
}

/* Bounded actual R100 row2 profile for shared EM202 initialization. */
int gh_enemy202_is_row2_profile(const gh_enemy_request *);
int gh_enemy202_is_r100_appearance2_profile(const gh_enemy_request *);
int gh_enemy202_is_r100_supported_profile(const gh_enemy_request *);
int gh_enemy202_is_room_supported_profile(const gh_enemy_request *,uint16_t room);
/* Stamp membership only. Callers retain all actor, state and owner checks. */
int gh_enemy202_is_r101_em0f_stamp(unsigned stamp);
int gh_enemy202_is_r101_wave4_stamp(unsigned stamp);
/* Shared actor and damage checks for 25ED00, drops and 202058. */
int gh_enemy202_is_r101_em0f_defeat(const gh_title_player_view *actor);
int gh_enemy201_is_r200_entry(const gh_enemy_request *,uint16_t room);
/* REL1578 can assign 3D9 to two entrance and three middle placements.
 * The caller must also check the live reward, since room flags can omit it. */
static inline int gh_enemy201_is_r200_key_carrier(const gh_enemy_request *request, uint16_t room,
                                                  unsigned stamp)
{
  return gh_enemy201_is_r200_entry(request, room) && request->entry_number == stamp &&
         (stamp == 0 || stamp == 0x0b || stamp == 0x10 || stamp == 0x11 || stamp == 0x15);
}
/* Same original cEm00 factory/Init for authored R200 and R204 placements. */
int gh_enemy205_is_r204_entry(const gh_enemy_request *,uint16_t room);
int gh_enemy_stage2_is_cem00_entry(const gh_enemy_request *,uint16_t room);
/* REL FD0 can assign its one floor key to either surviving thrower. */
static inline int gh_enemy201_is_pair_carrier(const gh_enemy_request *r, uint16_t room, unsigned stamp,
                                              unsigned appearance, uint32_t dep)
{
  return room == 0x201 && (stamp == 2 || stamp == 3) && appearance == 14 && dep == 0x205 &&
         gh_enemy_stage2_is_cem00_entry(r, room) && r->entry_number == stamp;
}
/* R608 original EM14 app23 bridge-event actor, before and after2761B0. */
int gh_enemy214_is_r608_entry(const gh_enemy_request *,uint16_t);
int gh_enemy_is_cem00_placement(const gh_enemy_request *,uint16_t room);
int gh_enemy_stage3_is_cem00_entry(const gh_enemy_request *,uint16_t room);
int gh_enemy278_is_r303_entry(const gh_enemy_request *,uint16_t room);
int gh_enemy278_is_r303_partner(const gh_enemy_request *,uint16_t room);
int gh_enemy252_is_r302_entry(const gh_enemy_request *,uint16_t room);
int gh_enemy252_is_r302_reinforcement(const gh_enemy_request *,uint16_t room);
int gh_enemy_stage4_is_cem00_entry(const gh_enemy_request *,uint16_t room);
/* EM10 keeps the original MD after 2082C0 changes its runtime dependency. */
int gh_enemy_r400_em10_model(const gh_enemy_request *, uint32_t runtime, unsigned *model);
int gh_enemy225_is_r604_entry(const gh_enemy_request *,uint16_t room);
int gh_enemy_stage5_is_cem00_entry(const gh_enemy_request *,uint16_t room);
int gh_enemy_stage6_is_cem00_entry(const gh_enemy_request *,uint16_t room);
int gh_enemy_stage7_is_cem00_entry(const gh_enemy_request *,uint16_t);
int gh_enemy_stage8_is_cem00_entry(const gh_enemy_request *,uint16_t);
int gh_enemy_mixed_is_cem00_entry(const gh_enemy_request *,uint16_t);
int gh_enemy_mixed_matches_runtime(const gh_enemy_request *,uint16_t,uint32_t);
/* Outputs remain untouched for a flag/dependency with no recovered exchange. */
unsigned gh_enemy_appearance24_offset_0020fec8(unsigned dependency);
int gh_enemy_texture_exchange_selection_002082c0(uint32_t dependency,uint32_t flags,unsigned *,uint32_t *runtime_dependency);
int gh_enemy203_is_r104_entry(const gh_enemy_request *,uint16_t room);
int gh_enemy203_is_r202_entry(const gh_enemy_request *,uint16_t room);
int gh_enemy203_is_boss_entry(const gh_enemy_request *,uint16_t room);
/* Live entries from the original R103 EMS. */
int gh_enemy204_is_r103_entry(const gh_enemy_request *,uint16_t room);
/* Original 2070CC default body radius, explicit bounded ChopZero. */
int gh_enemy202_body_radius_002070cc(uint32_t scale,uint32_t nominal,uint32_t *bits);

/* Original fixed directory word, bounded by the next populated sparse member. */
gh_actor_model_status gh_enemy_resource_directory_entry(const gh_object_view *,size_t,
 const char *tag,gh_bundle_entry *);

/* Original 2DDEA0 pack selector. Unsupported pairs leave output alone. */
gh_actor_model_status gh_enemy_model_occurrence_002ddea0(uint32_t kind,
    uint32_t dependency, unsigned *occurrence);

typedef struct {
    size_t motion_offset;
    size_t sequence_offset;
    uint8_t main_state;
    uint8_t substate;
    uint8_t phase;
    uint8_t phase_detail;
} gh_enemy_initial_motion_selection;

gh_actor_model_status gh_enemy204_motion_select_002036b0(
    const gh_enemy_request *, const gh_object_view *, gh_enemy_initial_motion_selection *);

/* Original appearance-2 branch 203C38 on unexchanged EM202/200, /202, /203. The caller
 * still owns the state writes and the actual 2A8578 Begin call. */
gh_actor_model_status gh_enemy202_appearance2_select_00203c38(
    const gh_enemy_request *, const gh_object_view *, gh_enemy_initial_motion_selection *);
/* Actual R100 appearance-5 rows and their shared motion directory. */
gh_actor_model_status gh_enemy202_appearance5_select_00203b3c(
    const gh_enemy_request *, const gh_object_view *, gh_enemy_initial_motion_selection *);
/* Actual R102 353 passengers select the original airborne motion. */
gh_actor_model_status gh_enemy202_appearance6_select_00203c78(
    const gh_enemy_request *, const gh_object_view *, gh_enemy_initial_motion_selection *);
/* R100 appearance9 uses the dependency's already selected directory. */
gh_actor_model_status gh_enemy202_appearance9_select_0020393c(
    const gh_enemy_request *, const gh_object_view *, gh_enemy_initial_motion_selection *);
gh_actor_model_status gh_enemy202_appearance1_select_00203a9c(
    const gh_enemy_request *, const gh_object_view *, gh_enemy_initial_motion_selection *);
gh_actor_model_status gh_enemy202_appearance4_select_00203a18(
    const gh_enemy_request *, const gh_object_view *, gh_enemy_initial_motion_selection *);
gh_actor_model_status gh_enemy202_appearance0_select_0020393c(
    const gh_enemy_request *, const gh_object_view *, gh_enemy_initial_motion_selection *);
#ifdef __cplusplus
}
#endif
#endif
