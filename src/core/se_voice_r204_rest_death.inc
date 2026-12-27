static int r204_rest_death_impact_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const gh_motion_sound_request *r = v ? v->request_key : NULL;
  if (!s || !r || !v->source_owner || !v->direct_request || v->part_index != -1 || v->requested_bank <= 0 ||
      v->requested_program != 42 || !s->enemy || s->stage != 2 || r != &s->hit_sound ||
      e != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry != e ||
      r->model != m || r->actor != &e->object.view || r->bank != 1 || r->program != 42 || r->part ||
      r->other_actor || r->argument7 || r->argument8 || r->sequence_owner ||
      w(e->object.view.bytes + 0x17c4) != 1 || h(e->object.view.bytes + 0x17c8) != 42 ||
      !gh_enemy_r204_rest_square_death_take(s->enemy, s->player))
    return 0;
  int32_t bank = -1;
  return (e->request.dependency_kind == 0x20a || e->request.dependency_kind == 0x20c) &&
         !gh_enemy_se_resolve_002cb418(e->b.banks, e->request.dependency_kind, &bank) &&
         bank == v->requested_bank;
}
static int r204_rest_death_impact_profile(const struct voice *v, int16_t bank, int16_t program,
                                          const uint8_t *p, const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_object_source_witness now;
  if (!v->registered_r204_rest_sound || !e || !v->direct_request || !v->source_owner ||
      v->part_index != -1 || v->requested_bank != bank || bank <= 0 || v->requested_program != 42 ||
      (program != 42 && program != 43) || !v->finite_source_known ||
      !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
      !same_finite_source(&v->finite_source, &now) || e->request.object_kind != 0x205 || !e->b.work ||
      e->b.work->room != 0x204 || !gh_enemy205_is_r204_entry(&e->request, 0x204) ||
      e->resource.kind != 0x205 || e->resource.file_extent != 5064320u)
    return 0;
  const unsigned dep = e->request.dependency_kind;
  if (dep != 0x20a && dep != 0x20c)
    return 0;
  static const uint32_t profiles[4][16] = {
      {0x2a0000u, 0x4060011u, 0x50u, 0x210000u, 0x6e006eu, 0x5a0040u, 0x80ff80u, 0xff0000u, 0x105u, 0x300u,
       0xffffu, 0x0u, 0x0u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x2b0000u, 0x4060012u, 0x50u, 0x210000u, 0x6e006eu, 0x5a0040u, 0x80fe00u, 0xff0000u, 0x5u, 0x300u,
       0xffffu, 0x0u, 0x2b80u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x2a0000u, 0x41f0010u, 0x50u, 0x210000u, 0x6e006eu, 0x5a0040u, 0x80ff80u, 0xff0000u, 0x105u, 0x300u,
       0xffffu, 0x0u, 0x0u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x2b0000u, 0x4200011u, 0x50u, 0x210000u, 0x6e006eu, 0x5a0040u, 0x80fe00u, 0xff0000u, 0x5u, 0x300u,
       0xffffu, 0x0u, 0x2b80u, 0x3e80u, 0x5fcb80ffu, 0x0u}};
  const uint32_t *r = profiles[(dep == 0x20c ? 2 : 0) + (unsigned)(program - 42)];
  return w(p) == ((uint32_t)(uint16_t)program << 16 | (uint16_t)bank) && !memcmp(p + 4, r + 1, 44) &&
         (!sample || !memcmp(sample, r + 12, 16));
}
