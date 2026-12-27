/* Shared Slot2.Move1E4D48 first ready/bet branch. Scroll velocity is
 * consumed by the EXISTING cObj3190A8 frame, never integrated twice here. */
typedef struct {
  gh_game_services *s;
  gh_slot2_native *slot;
} room_slot2_scroll_context;
static int room_slot2_scroll_view(room_slot2_scroll_context *c, const void *identity,
                                  gh_title_player_view *view)
{
  if (!c || !c->s || !c->slot || c->slot != room_slot2_current_owner(c->s))
    return 0;
  int issued = identity == c->slot->stick;
  for (unsigned i = 0; i < 3; i++)
    if (identity == c->slot->reels[i].reel.scroll)
      issued = 1;
  if (!issued)
    return 0;
  for (size_t i = 0; i < c->s->meshes.count; i++) {
    const gh_scene_mesh_object *o = NULL, *registered = NULL;
    if (gh_scene_meshes_object_at(&c->s->meshes, i, &o) || o != identity)
      continue;
    return !gh_scene_meshes_registered_root(&c->s->meshes, o->handle, &registered, view) && registered == o;
  }
  return 0;
}
static int room_slot2_rotation(void *context, const void *identity, float *rotation)
{
  gh_title_player_view view;
  if (!rotation || !room_slot2_scroll_view(context, identity, &view))
    return 0;
  memcpy(rotation, view.bytes + 0x100, 4);
  return isfinite(*rotation);
}
static int room_slot2_speed(void *context, const void *identity, float speed, uint32_t *pc)
{
  gh_title_player_view view;
  *pc = 0x1e8f78;
  if (!isfinite(speed) || !room_slot2_scroll_view(context, identity, &view))
    return 0;
  uint8_t *p = view.bytes;
  memcpy(p + 0x340, &speed, 4);
  w32(p + 0x344, 0);
  w32(p + 0x348, 0);
  /*31A0B8 clears original350 bit3;31A088 sets it only for nonzero XYZ. */
  uint32_t flags = u32(p + 0x350) & ~0x10000000u;
  if (speed != 0)
    flags |= 0x10000000u;
  w32(p + 0x350, flags);
  *pc = 0;
  return 1;
}
static int room_slot2_position(void *context, const void *identity, float angle, uint32_t *pc)
{
  room_slot2_scroll_context *c = context;
  gh_title_player_view view;
  *pc = 0x150128;
  if (!isfinite(angle) || !room_slot2_scroll_view(c, identity, &view))
    return 0;
  float previous;
  memcpy(&previous, view.bytes + 0x100, 4);
  uint8_t mode = view.bytes[0x140];
  memcpy(view.bytes + 0x100, &angle, 4);
  view.bytes[0x140] = 4;
  const gh_scene_mesh_object *o = identity;
  if (gh_scene_meshes_root_refresh_00149eb8(&c->s->meshes, o->handle, pc)) {
    memcpy(view.bytes + 0x100, &previous, 4);
    view.bytes[0x140] = mode;
    return 0;
  }
  *pc = 0;
  return 1;
}
static void room_slot2_publish_reel(gh_slot2_native *slot, unsigned index)
{
  gh_slot_reel_move *r = &slot->reels[index];
  uint8_t *p = slot->bytes + 0x58 + index * 0xe8;
  w32(p + 4, r->phase);
  w32(p + 8, r->subphase);
  w32(p + 0xc, r->subcounter);
  w32(p + 0x10, r->timer);
  memcpy(p + 0xb8, &r->reel.speed, 4);
  w32(p + 0xc0, r->flags);
  for (unsigned i = 0; i < 3; i++)
    w32(p + 0xa8 + i * 4, r->reel.visible[i]);
  w32(p + 0xd8, r->requests[1][2]);
  w32(p + 0xdc, r->requests[2][0]);
  w32(p + 0xe0, r->extra_e0);
  memcpy(p + 0xe4, &r->target_degrees, 4);
}
static int room_slot2_core_cue(gh_game_services *s, uint16_t program, uint32_t *pc)
{
  *pc = 0x2cb8a0;
  const gh_sound_scene *scene = s->b.sound_scene;
  if (!s->b.voices || !scene || !scene->ready || scene->control != s->b.sound_control ||
      scene->registry != s->b.audio_registry)
    return 1;
  gh_voice_status e = gh_se_voice_bind_origin_seh(s->b.voices, scene->seh.bytes, scene->seh.size);
  uint32_t handle = 0;
  if (!e)
    e = gh_se_voice_request_origin(s->b.voices, 0, (int16_t)program, -1, -1, 0, 0, &handle);
  if (e) {
    uint32_t at = gh_se_voice_frontier(s->b.voices);
    if (at)
      *pc = at;
    return 1;
  }
  *pc = 0;
  return 0;
}
static int room_slot2_bet_lights(gh_game_services *s, gh_slot2_native *slot, uint8_t *cursor, uint32_t *pc)
{
  static const uint8_t indices[] = {5, 6, 8, 7, 9};
  uint16_t bet = gh_slot_machine_u16(slot->bytes + 0x3d2);
  if (bet > 3) {
    *pc = 0x1e6a48;
    return 1;
  }
  while (*cursor < 5) {
    unsigned i = *cursor;
    int enabled = bet == 3 || (bet >= 2 && i < 3) || (bet == 1 && i == 0);
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, slot->layer[indices[i]], enabled, pc))
      return 1;
    (*cursor)++;
  }
  return 0;
}
static int room_slot2_ready_control(gh_game_services *s, gh_slot2_native *slot, uint32_t *pc)
{
  gh_slot2_play_state *p = &s->slot2_play;
  uint8_t *raw = slot->bytes;
  if (!p->control_stage) {
    uint32_t phase = u32(raw + 4), sub = u32(raw + 8);
    static const uint32_t handlers[] = {0x1e4e28, 0x1e5268, 0x1e5448, 0x1e58b8, 0x1e6718, 0x1e58f8,
                                        0x1e5d08, 0x1e5f30, 0x1e6270, 0x1e6498, 0x1e66c0};
    if (phase) {
      *pc = phase < 11 ? handlers[phase] : 0x1e4d48;
      return 1;
    }
    if (sub > 1) {
      *pc = sub == 2 ? 0x1e5178 : sub == 3 ? 0x1e51bc : 0x1e5228;
      return 1;
    }
    if (!sub) {
      for (unsigned i = 0; i < 6; i++)
        gh_custom_id_integer_002d6548(&slot->hud_work[3 + i], u32(raw + 0x36c + i * 4));
      gh_slot_machine_half(raw + 0x3d2, 0);
      gh_slot_machine_half(raw + 0x3e8, (uint16_t)((unsigned)raw[0x3d8] << 11));
      p->cursor = 0;
      p->control_stage = 1;
    } else
      p->control_stage = 2;
  }
  if (p->control_stage == 1) {
    static const uint8_t indices[] = {5, 6, 8, 7, 9, 5, 6, 8, 7, 9, 10, 11, 10, 10, 10};
    while (p->cursor < 15) {
      unsigned i = p->cursor;
      if (i == 10)
        gh_slot_machine_half(raw + 0x3e0, 0);
      else if (i >= 12)
        gh_slot_machine_half(raw + 0x3e0 + (i - 11) * 2, 0);
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, slot->layer[indices[i]], 0, pc))
        return 1;
      p->cursor++;
    }
    for (unsigned i = 0; i < 3; i++) {
      slot->reels[i].phase = slot->reels[i].subphase = slot->reels[i].subcounter = 0;
      slot->reels[i].active = slot->reels[i].done = slot->reels[i].stage = 0;
      w32(raw + 0x58 + i * 0xe8 + 4, 0);
      w32(raw + 0x58 + i * 0xe8 + 8, 0);
      w32(raw + 0x58 + i * 0xe8 + 0xc, 0);
    }
    w32(raw + 8, 1);
    p->control_stage = 2;
  }
  if (p->control_stage == 2) {
    /* Original debug-only58C:200 +1B0 repeat chord; never a new QA shortcut. */
    if ((u32((const uint8_t *)s->b.work + 0x58c) & 0x200u) && (p->repeat & (UINT64_C(0xcc00) << 26)))
      if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, 1000, 0)) {
        *pc = 0x1fa750;
        return 1;
      }
    p->control_stage = 3;
  }
  if (p->control_stage == 3) {
    if (!gh_slot2_wager_001e4fb4(slot, s->b.save, s->b.work, p->press, &p->action, &p->cue, pc))
      return 1;
    p->cursor = 0;
    p->control_stage = p->action == GH_SLOT2_HELP ? 8 : 4;
  }
  if (p->control_stage == 8) {
    *pc = 0x1e7660;
    return 1;
  }
  if (p->control_stage == 4) {
    if ((p->action == GH_SLOT2_BET || p->action == GH_SLOT2_REFUND) &&
        room_slot2_bet_lights(s, slot, &p->cursor, pc))
      return 1;
    p->control_stage = 5;
  }
  if (p->control_stage == 5) {
    if (p->cue && room_slot2_core_cue(s, p->cue, pc))
      return 1;
    if (p->action == GH_SLOT2_LEAVE) {
      w32(raw + 4, 4);
      w32(raw + 8, 0);
      w32(raw + 0xc, 0);
    }
    p->control_stage = 6;
  }
  *pc = 0;
  return 0;
}
static int room_slot2_main_frame(gh_game_services *s, gh_slot2_native *slot, uint32_t *pc)
{
  if (!s || !slot || slot != room_slot2_current_owner(s) || s->r005_ui.owner != slot ||
      s->r005_ui.stage != 8) {
    *pc = 0x1e4d48;
    return 1;
  }
  gh_slot2_play_state *p = &s->slot2_play;
  uint64_t frame = u32((const uint8_t *)s->b.work + 0x210);
  if (p->active && p->frame == frame) {
    if (p->complete) {
      *pc = 0;
      return 0;
    }
  } else {
    if (p->active && !p->complete) {
      *pc = 0x1e4d48;
      return 1;
    }
    *p = (gh_slot2_play_state){.frame = frame, .active = 1};
    memcpy(&p->press, (const uint8_t *)s->b.work + 0x1a0, 8);
    memcpy(&p->repeat, (const uint8_t *)s->b.work + 0x1b0, 8);
  }
  if (!p->move_stage) {
    if (room_slot2_ready_control(s, slot, pc))
      return 1;
    p->move_stage = 1;
  }
  room_slot2_scroll_context context = {s, slot};
  if (p->move_stage == 1) {
    uint32_t phase = u32(slot->bytes + 0x314);
    if (!phase) {
      if (!room_slot2_speed(&context, slot->stick, 0, pc))
        return 1;
      w32(slot->bytes + 0x364, 0);
      w32(slot->bytes + 0x314, 1);
      w32(slot->bytes + 0x318, 0);
      w32(slot->bytes + 0x31c, 0);
    } else if (phase != 1) {
      *pc = 0x1e79e8;
      return 1;
    }
    p->move_stage = 2;
  }
  const gh_slot_reel_move_bindings bindings = {&context, room_slot2_rotation, room_slot2_speed,
                                               room_slot2_position};
  while (p->move_stage < 5) {
    unsigned i = p->move_stage - 2;
    if (!gh_slot2_reel_move_001e8830(&slot->reels[i], &bindings, frame, pc))
      return 1;
    room_slot2_publish_reel(slot, i);
    p->move_stage++;
  }
  gh_custom_id_integer_002d6548(&slot->hud_work[0],
                                (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
  p->complete = 1;
  *pc = 0;
  return 0;
}
