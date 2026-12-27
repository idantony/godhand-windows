/* R005 real REL1A0/240. R001 JMP0 already targets this room through
 * its original Door transaction; do not replace it with a new jump. */
static gh_scene_status room_r005_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->b.work || s->b.work->room != 5 || !s->module.bound || s->module.room != 5 ||
      s->module.init_offset != 0x1a0 || s->module.move_offset != 0x240 || !s->b.assets ||
      !s->b.assets->heap || !s->b.assets->dvd || !s->cockpit || !s->b.id || !s->b.save.bytes ||
      s->b.save.size < 0xa8)
    return GH_SCENE_ARGUMENT;
  const uint8_t *rel = s->module.input.allocation.pointer;
  if (!rel || s->module.input.file_bytes != 5318) {
    *pc = 0x1a0;
    return GH_SCENE_ARGUMENT;
  }
  if (!s->r005_stage) {
    *pc = 0x100;
    if (gh_heap_allocate(s->b.assets->heap, 0xa90, 16, &s->r005_work))
      return GH_SCENE_CALLEE;
    s->r005_stage = 1;
  }
  if (s->r005_stage == 1) {
    *pc = 0x1e4730;
    if (!gh_slot2_construct_001e4730(&s->r005, s->r005_work.pointer, 0xa90))
      return GH_SCENE_CALLEE;
    s->r005_stage = 2;
  }
  if (s->r005_stage == 2) {
    gh_id_error e = gh_game_cockpit_load_ticket_0013e418(s->cockpit, s->b.id, s->b.assets->dvd,
                                                         s->b.assets->heap, s->b.work->language);
    if (e) {
      *pc = gh_game_cockpit_frontier(s->cockpit);
      if (!*pc)
        *pc = 0x13e418;
      return e == GH_ID_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    }
    const uint16_t n = (uint16_t)gh_core_save_get_casino_tickets_001fc3d0(s->b.save);
    if (gh_game_cockpit_set_casino_ticket_count(s->cockpit,
                                                n < 0x8000 ? (int32_t)n : (int32_t)n - 0x10000)) {
      *pc = 0x13e6b0;
      return GH_SCENE_CALLEE;
    }
    s->r005_stage = 3;
  }
  if (s->r005_stage == 3) {
    /* REL20C SetEnable(manager,0), not ResetArea and not a fabricated hit. */
    if (room_set_area_enabled(s, 0, 1, pc))
      return GH_SCENE_CALLEE;
    s->r005_stage = 4;
    s->r005_cursor = 0;
  }
  if (s->r005_stage == 4) {
    while (s->r005_cursor < 10) {
      uint32_t layer = u32(rel + 0xcf8 + s->r005_cursor * 4);
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, layer, 0, pc))
        return GH_SCENE_CALLEE;
      s->r005_cursor++;
    }
    s->r005_stage = 5;
  }
  if (s->r005_stage == 5) {
    *pc = 0x1e6780;
    if (!gh_slot2_set_layers_001e6780(&s->r005, rel + 0xca8, 48))
      return GH_SCENE_CALLEE;
    s->r005_stage = 6;
    s->r005_cursor = 0;
  }
  if (s->r005_stage == 6) {
    while (s->r005_cursor < 4) {
      const uint8_t *name = rel + 0xcd8 + s->r005_cursor * 8;
      uint64_t key = 0;
      for (unsigned i = 0; i < 8 && name[i]; i++)
        key |= (uint64_t)name[i] << (i * 8);
      *pc = 0x2c5420;
      if (gh_scene_search_scroll_002c5420(&s->pools, &s->meshes, key, &s->r005_scroll[s->r005_cursor]))
        return GH_SCENE_CALLEE;
      if (!s->r005_scroll[s->r005_cursor]) {
        *pc = 0x1e47c0;
        return GH_SCENE_UNSUPPORTED;
      }
      s->r005_cursor++;
    }
    const void *scroll[3] = {0};
    const gh_scene_mesh_object *stick = NULL;
    for (unsigned i = 0; i < 4; i++) {
      const gh_scene_mesh_object *o = NULL;
      gh_title_player_view view;
      *pc = 0x1e47c0;
      if (gh_scene_meshes_registered_root(&s->meshes, s->r005_scroll[i], &o, &view))
        return GH_SCENE_CALLEE;
      if (i < 3)
        scroll[i] = o;
      else
        stick = o;
    }
    const uint8_t *rows[] = {rel + 0xba0, rel + 0xbf8, rel + 0xc50};
    const size_t bytes[] = {84, 84, 84};
    if (!gh_slot2_bind_001e47c0(&s->r005, 0, scroll, rows, bytes, 21, stick))
      return GH_SCENE_CALLEE;
    s->r005_stage = 7;
    s->r005_cursor = 0;
  }
  if (s->r005_stage == 7) {
    while (s->r005_cursor < 12) {
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, s->r005.layer[s->r005_cursor], 0, pc))
        return GH_SCENE_CALLEE;
      s->r005_cursor++;
    }
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, s->r005.layer[1], 1, pc))
      return GH_SCENE_CALLEE;
    s->r005_stage = 8;
  }
  if (s->r005_stage == 8) {
    /* Authored REL758..808 scalar payouts/settings after Initialize. */
    const uint32_t values[] = {100, 10000, 5000, 700, 700, 700, 700, 60, 80, 80, 4, 4, 4, 4};
    for (unsigned i = 0; i < 14; i++)
      w32(s->r005.bytes + 0x368 + i * 4, values[i]);
    s->r005_stage = 9;
  }
  *pc = 0;
  return GH_SCENE_OK;
}
#include "game_services_r005_slot_ui.inc"
/* Original 1E5D08/1E5F30/1E6270. The task owns the award emitter.
 * It has neither an actor transform nor a positional override. The caller
 * advances result_stage only after the native effect has been acquired. */
static int room_slot2_prize_effect(gh_game_services *s, unsigned index, uint32_t *pc)
{
  gh_slot2_native *slot = room_slot2_current_owner(s);
  *pc = 0x306528;
  if (!slot || !s->b.init || slot != s->r005_task_owner || slot != s->r005_ui.owner ||
      s->r005_ui.stage != 8 || !s->slot2_play.active || s->slot2_play.complete ||
      s->slot2_play.control_stage != 13 || s->slot2_play.result_stage || u32(slot->bytes + 4) != 3)
    return 1;
  const unsigned sub = u32(slot->bytes + 8), counter = u32(slot->bytes + 0xc);
  if (!((index == 1 && sub == 1 && !counter) ||
        (index == 2 && ((sub == 3 && !counter) || (sub == 2 && counter == 1)))))
    return 1;

  gh_effect_create_call call = {0};
  const gh_effect_create_request request = {.bank = 1, .index = index, .mode = -1, .selector = -1};
  const gh_effect_create_bindings bindings = {
      .storage = player_effect_storage(s),
      .work = s->b.work,
      .random = &s->b.init->random,
      .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
  if (gh_effect_create_begin(&call, &request) || gh_game_effect_create_00306528(&call, &bindings) ||
      !call.complete) {
    if (call.frontier)
      *pc = call.frontier;
    return 1;
  }
  *pc = 0;
  return 0;
}
#include "game_services_slot2_play_native.inc"
#include "game_services_r005_slot_start.inc"
static gh_scene_status room_r005_move(void *context,uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->b.work || s->b.work->room != 5 || s->r005_stage != 9 || !s->r005.bound ||
      !s->r005_work.pointer)
    return GH_SCENE_ARGUMENT;
  if (s->r005_task_frontier) {
    *pc = s->r005_task_frontier;
    return GH_SCENE_UNSUPPORTED;
  }
  /* Original SetActBtn: priority4/life15h, callback1E4920, same Slot2 object. */
  if (room_r001_area_hit(s, s->r005.area) && !s->r005_action_stage) {
  return gh_game_services_slot2_offer(s,s->r005.bytes,pc);
  }
  *pc = 0;
  return GH_SCENE_OK;
}
