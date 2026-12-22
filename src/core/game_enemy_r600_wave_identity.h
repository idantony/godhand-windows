#ifndef GH_GAME_ENEMY_R600_WAVE_IDENTITY_H
#define GH_GAME_ENEMY_R600_WAVE_IDENTITY_H
#include "game_enemy_row2.h"
static inline int gh_r600_md0_dependency(uint32_t dependency)
{
  return dependency == 0x201u || dependency == 0x228u;
}
static inline int gh_r600_wave_dependency(uint32_t dependency)
{
  return gh_r600_md0_dependency(dependency) || dependency == 0x21au || dependency == 0x22cu;
}
static inline int gh_r600_wave_slot(unsigned stamp, unsigned appearance)
{
  return (stamp >= 20 && stamp <= 25 && !appearance) || (stamp >= 27 && stamp <= 30 && appearance == 6);
}
/* Raw retained-particle qualification only. Its caller retains the immutable
 * particle birth/resource witness after manager unlink; this is not ownership. */
static inline int gh_r600_wave_actor_fields(unsigned kind, uint32_t flags, unsigned stamp,
                                            unsigned appearance, uint32_t dependency)
{
  return kind == 0x20d && flags == 0x44020000u && gh_r600_wave_slot(stamp, appearance) &&
         gh_r600_wave_dependency(dependency);
}
static inline int gh_r600_wave_request(const gh_enemy_request *r)
{
  return r && r->object_kind == 0x20d && r->flags == 0x44020000u &&
         gh_r600_wave_slot(r->entry_number, r->appearance) && gh_enemy_stage6_is_cem00_entry(r, 0x600);
}
/* Preserve the established exchange API policy: initialize runtime from the
 * authored dependency, apply exchange, then compare the actual raw dependency. */
static inline int gh_r600_wave_runtime_matches(const gh_enemy_request *r, uint32_t actual)
{
  if (!r)
    return 0;
  unsigned texture = 0;
  uint32_t runtime = r->dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(runtime, r->dependency_flags, &texture, &runtime);
  return gh_r600_wave_dependency(runtime) && actual == runtime;
}
#endif
