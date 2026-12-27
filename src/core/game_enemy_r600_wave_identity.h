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
/*The earlier REL07F8/0D18 group uses the SAME EM0D MD0/MD4 tables.
 *Keep its original placement flags separate from13C8's44020000 rows.
 *Stamp8's native210 selects another MD and is deliberately not included.*/
static inline int gh_r600_initial_actor_fields(unsigned kind, uint32_t flags, unsigned stamp,
                                               unsigned appearance, uint32_t dependency)
{
  static const struct {
    uint8_t stamp, appearance;
    uint16_t dependency;
    uint32_t flags;
  } rows[] = {{0, 0, 0x201, 0x44000000u},   {1, 0, 0x201, 0x44000000u},   {2, 0, 0x21a, 0x54000000u},
              {3, 0, 0x21a, 0x54000000u},   {4, 2, 0x21a, 0x44000008u},   {6, 2, 0x22c, 0x44000000u},
              {7, 0, 0x201, 0x54000000u},   {0xb, 0, 0x201, 0x54000004u}, {0xc, 0, 0x21a, 0x54000008u},
              {0x11, 5, 0x228, 0x04008000u}};
  if (kind != 0x20d)
    return 0;
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i)
    if (stamp == rows[i].stamp && appearance == rows[i].appearance && flags == rows[i].flags &&
        dependency == rows[i].dependency)
      return 1;
  return 0;
}
static inline int gh_r600_initial_wave_request(const gh_enemy_request *r)
{
  if (!r || !gh_enemy_stage6_is_cem00_entry(r, 0x600))
    return 0;
  unsigned texture = 0;
  uint32_t actual = r->dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(actual, r->dependency_flags, &texture, &actual);
  return gh_r600_initial_actor_fields(r->object_kind, r->flags, r->entry_number, r->appearance, actual);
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
  return (kind == 0x20d && flags == 0x44020000u && gh_r600_wave_slot(stamp, appearance) &&
          gh_r600_wave_dependency(dependency)) ||
         gh_r600_initial_actor_fields(kind,flags,stamp,appearance,dependency);
}
static inline int gh_r600_wave_request(const gh_enemy_request *r)
{
  return r && ((r->object_kind == 0x20d && r->flags == 0x44020000u &&
         gh_r600_wave_slot(r->entry_number, r->appearance) && gh_enemy_stage6_is_cem00_entry(r, 0x600)) ||
         gh_r600_initial_wave_request(r));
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
