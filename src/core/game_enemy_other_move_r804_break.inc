/*3BDEF4 ->1CC668, 42A7A4 selects the362-specific two-piece animation. */
static gh_actor_motion_status r804_broken362_move(gh_enemy_other_move *s, gh_enemy_weapon_init *h,
                                                  const gh_om_frame_runtime *r)
{
  gh_actor_model *m = &h->model;
  gh_enemy_weapon *w = h->weapon;
  uint8_t *p = m->root.bytes;
  if (!gh_r804_broken362_model(m) || w->r804_break_stage != 5 || !r || r->init != w->bindings.init)
    return stop(s, 0x1cc668, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->owner && s->owner != h)
    return GH_ACTOR_MOTION_BUSY;
  s->owner = h;
  s->frontier = 0;
  if (word(p + 0x2f4) != 0xb00u && word(p + 0x2f4) != 0x10b00u)
    return stop(s, 0x1cc668, GH_ACTOR_MOTION_UNSUPPORTED);
  for (unsigned i = 0; i < 2; i++)
    if (h->hit[i].bytes) {
      uint32_t pc = 0;
      put_half(h->hit[i].bytes + 0x46, 0);
      put(h->hit[i].bytes + 0x4c, 0);
      if (gh_hitarea_object_set_active_001fd668(&h->hit[i], 0, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
    }
  if (!s->stage)
    s->stage = 1;
  if (s->stage == 1) {
    if (!p[0x2f6]) {
      uint32_t pc = 0;
      if (!r->release_effect || r->release_effect(r->context, &w->object.view, 8, 2, &pc))
        return stop(s, pc ? pc : 0x306200, GH_ACTOR_MOTION_UNSUPPORTED);
      p[0x2f6] = 1;
    }
    s->stage = 2;
  }
  if (s->stage == 2) {
    const gh_boot_work *work = w->bindings.work;
    fenv_t env;
    if (!begin(&env))
      return stop(s, 0x292f50, GH_ACTOR_MOTION_CALLEE);
    const float rate = mul(scalar(r->init->enemies + 0x548), work->canonical_rate574);
    if (!isfinite(rate)) {
      fesetenv(&env);
      return stop(s, 0x292f50, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    put_float(p + 0x5a8, rate);
    if (scalar(p + 0x66c) > 0)
      put_float(p + 0x66c, sub(scalar(p + 0x66c), rate));
    p[0x664] = p[0x665] = 0;
    for (unsigned i = 1; i < m->part_count && i <= 2; i++) {
      gh_actor_part *part = m->parts + i;
      if (!part->bytes || !part->alias_d0) {
        fesetenv(&env);
        return stop(s, 0x1cc708, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      put_float(part->bytes + 0x100,
                add(scalar(part->bytes + 0x100), mul(rate, i == 1 ? .87266463f : -.87266463f)));
      put_float(part->alias_d0, add(scalar(part->alias_d0), mul(rate, i == 1 ? .02f : -.02f)));
      put_float(part->alias_d0 + 8, add(scalar(part->alias_d0 + 8), mul(rate, i == 1 ? .05f : -.05f)));
    }
    put_float(m->root.alias_f0 + 4, add(scalar(m->root.alias_f0 + 4), scalar(p + 0x630)));
    put_float(p + 0x630, sub(scalar(p + 0x630), .013f));
    float alpha = sub(scalar(p + 0x24c), .02f);
    if (alpha <= 0) {
      alpha = 0;
      put(p + 0x2f4, 1);
    }
    put_float(p + 0x24c, alpha);
    put(p + 0x250, word(p + 0x250) | 0x10u);
    if (fesetenv(&env))
      return stop(s, 0x1cc990, GH_ACTOR_MOTION_CALLEE);
    s->stage = 3;
  }
  if (s->stage == 3) {
    uint32_t pc = 0;
    if (gh_game_model_texture_scroll_0014e4d0(m, scalar(p + 0x5a8), &s->texture_cursor, &pc))
      return stop(s, pc ? pc : 0x14e4d0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = 4;
  }
  if (gh_actor_model_update_hierarchy_00149eb8(m, w->bindings.policy))
    return stop(s, m->frontier ? m->frontier : 0x149eb8, GH_ACTOR_MOTION_UNSUPPORTED);
  memcpy(p + 0x490, m->root.alias_f0, 12);
  memcpy(p + 0x5d0, p + 0x100, 12);
  return finished(s);
}
