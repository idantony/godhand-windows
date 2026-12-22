/* Original26B208 ->1D0818, scoped typed EM79 OM362 companion. */
gh_actor_motion_status gh_enemy_timers_break_r804_362_001d0818(gh_enemy_timers *s, gh_enemy_entry *e,
                                                               gh_motion_sound_consumer sound,
                                                               void *context, uint32_t *frontier)
{
  if (!s || !e || !frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = s->frontier = 0x1d0818;
  gh_enemy_weapon_init *h = registered_weapon(s);
  if (!h && s->loose && s->loose->factory.r804_break_stage)
    h = registered_factory(s->loose);
  if (!h || !h->weapon || h->weapon->kind != 0x362 || !e->initialize.model.model.motion_owner ||
      !gh_r804_entry_binding(&e->initialize.model.model.motion_owner->b) ||
      h->weapon->bindings.work != e->b.work || h->weapon->bindings.pools != e->b.pools)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  gh_enemy_weapon *w = h->weapon;
  gh_actor_model *m = &h->model;
  uint8_t *p = w->object.view.bytes;
  if (!w->r804_break_stage) {
    gh_object_view r;
    if ((s->loose&&!r804_loose_chain_bound(s,e)) || !gh_registered_equipment_owner(e, h, 0x362) ||
        !gh_registered_equipment_resource(w, &r) || !m->part_count || m->part_count > 8 ||
        !m->parts[0].bytes || !m->parts[0].alias_d0 || !m->root.alias_f0)
      return GH_ACTOR_MOTION_UNSUPPORTED;
    w->resource = r;
    memcpy(p + 0x490, m->root.alias_f0, 12);
    put(p, 0x24c, 0x3f800000u);
    put(p, 0x250, word(p, 0x250) & ~0x10u);
    put(p, 0x630, 0x3dba5e36u);
    put(p, 0x600, 0);
    w->r804_break_stage = 1;
  }
  if (w->r804_break_stage == 1) {
    gh_actor_model_status z = gh_actor_model_clear_external_parent(m, h);
    if (z)
      return weapon_error(s, 0x1cf160, z);
    m->parts[0].parent_is_model = 1;
    memset(m->parts[0].bytes + 0x100, 0, 12);
    z = gh_actor_model_update_hierarchy_00149eb8(m, e->b.policy);
    if (z)
      return weapon_error(s, m->frontier ? m->frontier : 0x149eb8, z);
    h->parent = NULL;
    h->parent_model = NULL;
    w->loose_model = m;
    w->loose_source_handle = e->handle;
    s->held->next_factory=s->loose;
    s->loose = s->held;
    s->held = NULL;
    put(p, 0x2f4, 0xb00u);
    w->r804_break_stage = 2;
  }
  if (w->r804_break_stage == 2) {
    for (unsigned i = 0; i < m->script.mesh_count; i++) {
      const gh_actor_node_packets *n;
      gh_actor_model_status z = gh_actor_model_packet_at(m, i, &n);
      if (z)
        return weapon_error(s, 0x1b7280, z);
      if (n->node[0x40c] == 0 || n->node[0x40c] == 0x40) {
        z = gh_actor_model_node_mask_flags(m, i, 0x380, ~1u, n->node[0x40c] ? 0 : 1);
        if (z)
          return weapon_error(s, 0x1b7280, z);
      }
    }
    w->r804_break_stage = 3;
  }
  if (w->r804_break_stage == 3) {
    if (!sound)
      return GH_ACTOR_MOTION_UNSUPPORTED;
    if (!w->r804_break_sound.model)
      w->r804_break_sound =
          (gh_motion_sound_request){.model = m, .actor = &w->object.view, .program = 0x116};
    uint32_t handle = 0;
    gh_actor_motion_status z = sound(context, &w->r804_break_sound, &handle, frontier);
    if (z) {
      s->frontier = *frontier ? *frontier : 0x2cba48;
      return z;
    }
    w->r804_break_part = 1;
    w->r804_break_component = 0;
    w->r804_break_stage = 4;
  }
  if (w->r804_break_stage == 4) {
    fenv_t env;
    if (feholdexcept(&env))
      return GH_ACTOR_MOTION_CALLEE;
    if (fesetround(FE_TOWARDZERO)) {
      fesetenv(&env);
      return GH_ACTOR_MOTION_CALLEE;
    }
    for (; w->r804_break_part < m->part_count && w->r804_break_part <= 7; w->r804_break_part++) {
      for (; w->r804_break_component < 6; w->r804_break_component++) {
        const unsigned c = w->r804_break_component;
        uint32_t draw = 0;
        if (gh_game_mt_next_0030f348(&e->b.init->random, &draw)) {
          fesetenv(&env);
          return GH_ACTOR_MOTION_ARGUMENT;
        }
        const uint32_t bits =
            c == 1 ? gh_frame_unit_bits_0030f518_word(draw) : gh_frame_jitter_bits_0031d020_word(draw);
        float value;
        memcpy(&value, &bits, 4);
        const volatile float scaled = value * (c == 1 ? .6f : c < 3 ? .3f : .5235988f);
        const unsigned offset = 0x6b0 + 32u * (w->r804_break_part - 1) + (c < 3 ? 16 + 4 * c : 4 * (c - 3));
        const float stored = scaled;
        memcpy(p + offset, &stored, 4);
      }
      w->r804_break_component = 0;
    }
    if (fesetenv(&env))
      return GH_ACTOR_MOTION_CALLEE;
    w->r804_break_stage = 5;
  }
  *frontier = s->frontier = 0;
  return GH_ACTOR_MOTION_OK;
}
