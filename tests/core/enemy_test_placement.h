#ifndef GH_ENEMY_TEST_PLACEMENT_H
#define GH_ENEMY_TEST_PLACEMENT_H
#include "game_enemy_entry.h"
#include <string.h>

/* Synthetic Take fixtures can move a live actor between placements.
 * Restore both spawn records, the active room and the two actor fields.
 * This does not replace the model, registration or resource generation. */
typedef struct {
  gh_enemy_request request, spawn;
  uint16_t entry_room, stamp;
  int16_t room;
  uint8_t appearance;
} gh_test_placement;

static inline gh_test_placement gh_test_placement_save(const gh_enemy_entry *e)
{
  gh_test_placement old = {.request = e->request,
                           .spawn = e->initialize.request,
                           .entry_room = e->entry_room,
                           .room = e->b.work->room,
                           .appearance = e->object.view.bytes[0x1650]};
  memcpy(&old.stamp, e->object.view.bytes + 0x640, 2);
  return old;
}
static inline int gh_test_placement_bind(gh_enemy_entry *e)
{
  e->entry_room = (uint16_t)e->b.work->room;
  e->initialize.request = e->request;
  return gh_enemy_entry_matches_spawn(e, e->b.work, e->b.init);
}
static inline void gh_test_placement_restore(gh_enemy_entry *e, const gh_test_placement *old)
{
  e->request = old->request;
  e->initialize.request = old->spawn;
  e->entry_room = old->entry_room;
  e->b.work->room = old->room;
  e->object.view.bytes[0x1650] = old->appearance;
  memcpy(e->object.view.bytes + 0x640, &old->stamp, 2);
}
#endif
