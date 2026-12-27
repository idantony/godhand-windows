#include "../core/game_casino_ticket.h"
/* R000 REL1A10: the authored preload and ticket ID complete before
 * allocating the aggregate DogRace/Coliseum/JukeBox work. No constructor
 * or gameplay readiness is acknowledged until its real implementation. */
static gh_scene_status room_r000_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room || s->module.init_offset != 0x1a10 || !s->b.work ||
      s->b.work->room || !s->b.assets || !s->b.assets->heap || !s->b.assets->dvd || !s->cockpit || !s->b.id)
    return GH_SCENE_ARGUMENT;
  *pc = 0;
  if (!s->r000_init_stage) {
    gh_object_view resource = {0};
    gh_object_status status = gh_game_objects_load_wait_001fe8a0(&s->r000_load, s->objects, 0x371,
                                                                 &s->object_resources, 1, &resource, pc);
    if (status)
      return status == GH_OBJECT_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    s->r000_init_stage = 1;
  }
  if (s->r000_init_stage == 1) {
    gh_id_error status = gh_game_cockpit_load_ticket_0013e418(s->cockpit, s->b.id, s->b.assets->dvd,
                                                              s->b.assets->heap, s->b.work->language);
    if (status) {
      *pc = gh_game_cockpit_frontier(s->cockpit);
      if (!*pc)
        *pc = 0x13e418;
      return status == GH_ID_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    }
    s->r000_init_stage = 2;
  }
  if (s->r000_init_stage == 2) {
    /* REL1A90/1A94 sign-extends the original low half, rather than
   * displaying an unsigned ticket balance above32767. */
    const uint16_t half = (uint16_t)gh_core_save_get_casino_tickets_001fc3d0(s->b.save);
    const int32_t count = half < 0x8000u ? (int32_t)half : (int32_t)half - 0x10000;
    if (gh_game_cockpit_set_casino_ticket_count(s->cockpit, count)) {
      *pc = 0x1aa0;
      return GH_SCENE_CALLEE;
    }
    s->r000_init_stage = 3;
  }
  if (s->r000_init_stage == 3) {
    if (gh_heap_allocate(s->b.assets->heap, 0x6280, 16, &s->r000_work) != GH_MEM_OK) {
      *pc = 0x30f550;
      return GH_SCENE_CALLEE;
    }
    s->r000_init_stage = 4;
  }
  /* The next original call is DogRace's constructor, not Initialize.
  * Storage remains owned until the ordinary room-init cancellation. */
  *pc = 0x1aa8;
  return GH_SCENE_UNSUPPORTED;
}
static gh_scene_status room_r000_move(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room || s->module.move_offset != 0x21d8 || !s->b.work ||
      s->b.work->room)
    return GH_SCENE_ARGUMENT;
  *pc = 0x21d8;
  return GH_SCENE_UNSUPPORTED;
}
