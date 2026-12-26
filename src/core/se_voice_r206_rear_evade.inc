/* R206 EMS6 em0c.dat MD1/runtime205,15A8: CORE8D@5 and CORE-AA@19.
 * 205 is absent from local_footstep: AA retains bank0 and the actual
 * captured surface selects AA/AC/B9/B6/B0. Keep the common CORE family. */
static int r206_rear_evade_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  if (!v || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank ||
      v->info.bank)
    return 0;
  const int core = v->requested_program == 0x8d && v->info.program == 0x8d && !v->variants;
  const unsigned requested = (unsigned)v->requested_program;
  const int step =
      requested == 0xaa || requested == 0xac || requested == 0xb9 || requested == 0xb6 || requested == 0xb0;
  if (!core && !step)
    return 0;
  if (core) {
    /* Original CORE.SES141: full stamped descriptor and sample92. */
    static const uint32_t descriptor[12] = {0x008d0000u, 0x020b005cu, 0x246u,    0x200000u,
                                            0x500050u,   0x5a0040u,   0x800080u, 0x60000u,
                                            0x30005u,    0x300u,      0xffffu,   0};
    static const uint32_t pcm[4] = {0x95340u, 16000u, 0x5fc080ffu, 0};
    if (memcmp(v->descriptor, descriptor, 48) || (sample && memcmp(sample, pcm, 16)))
      return 0;
  } else if (!core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work ||
      !((model->work->room==0x206&&gh_r202_escort_model(model,&e->object.view)) ||
        gh_r700_em24_recovery_binding(&m->b)) || m->b.model != model)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const uint32_t start = p[0x2f7] ? 0u : 0x40800000u;
  if ((w(p + 0x2f4) & 65535u) != 0xa00 || p[0x2f6] != 1 || p[0x2f7] > 1 || p[0x17c3] ||
      m->blend_frames != 3 || m->flags != 0x40 || m->start_frame_bits != start ||
      !gh_actor_motion_matches_enemy_call(e, m, 0x40, 1, start) || m->motion.offset != w(r + 0x15a4) ||
      m->sequence_offset != w(r + 0x15a8) || !o || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->source_bank ||
      o->bank || o->record_index != (step ? 1u : 0u))
    return 0;
  if (core ? (o->source_program != 0x8d || o->program != 0x8d)
           : (o->source_program != 0xaa || gh_actor_sequence_core_footstep_base(o) != (int)requested ||
              o->program != v->requested_program))
    return 0;
  const uint32_t literal[] = {step ? 0xaa0013u : 0x8d0005u, 0, 0};
  return literal_pending_sound_row(m, 2, step ? 1u : 0u, literal);
}
