#include "game_actor_motion_r201_solo_locomotion.h"
/*244CF8 EM76 and EM26 appearance17 D78: own local6 and room2:FA at frame2.
 *These two literal records use distinct registered sound banks. */
/*213710 emits the real direct local6 before replacing the retained idle
 *C1 with the approach pair. Capture this synchronous caller's resource
 *epoch, rather than claiming that the voice came from an idle SEQ. */
static int r701_em26_walk_voice(const struct voice *v, const uint8_t *sample)
{
  if (!v->model || !v->source_owner || !v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->requested_program != 6 || v->info.program != 6 || v->variants)
    return 0;
  const int em0f = w(v->descriptor + 4) == 0x022a0005u;
  static const uint32_t em0f_descriptor[11] = {0x022a0005,0x250,0x200000,0x7d007d,
      0x5a0040,0xc8ff38,0x10000,0x10085,0x400,0xffff,0};
  static const uint32_t descriptor[11] = {0x002a0005, 0x250,   0x200000, 0x7f007f, 0x5a0040, 0xc8ff38,
                                          0x10000,    0x10085, 0x400,    0xffff,   0};
  if (w(v->descriptor) != (0x60000u | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, em0f ? em0f_descriptor : descriptor, 44) ||
      (sample &&
       (w(sample) != (em0f ? 0x76b0u : 0x88a0u) || w(sample + 4) != 11025u || w(sample + 8) != 0x5fcb80ffu || w(sample + 12))))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  if (e && m && (gh_r700_wave_walk_binding(&m->b)||gh_r201_solo_unarmed_resource(&m->b))) {
    const uint8_t *p = model->root.bytes;
    const gh_enemy202_move *c = e->reaction_move;
    const gh_motion_sound_request *request = (const gh_motion_sound_request *)v->request_key;
    if (gh_r201_solo_unarmed_resource(&m->b)) {
      int32_t bank = -1;
      if (!request || !em0f || !e->b.banks || gh_enemy_se_resolve_002cb418(e->b.banks, 0x20f, &bank) ||
          bank != v->requested_bank || request->sequence_record_index || request->sequence_surface ||
          memcmp(request->sequence_record, (const uint8_t[12]){0}, 12))
        return 0;
    }
    return em0f == (e->request.dependency_kind == 0x20f) && w(p + 0x2f4) == 0x600u && p[0x17c3]<=1 &&
           m->flags==2u*p[0x17c3] &&
           !w(p + 0x424) && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) && c && c->enemy &&
           &c->enemy->entry == e && c->runtime.entry == e && c->runtime.motion == m &&
           c->pending_ai_pc == 0x213710 && c->substate67_stage == 82 && request &&
           request->model == model && request->actor == &e->object.view && request->bank == 1 &&
           request->program == 6 && !request->part && !request->other_actor && !request->argument7 &&
           !request->argument8 && !request->sequence_owner;
  }
  if (em0f)
    return 0;
  if (!e || !m || !model->work || model->work->room != 0x701 || e->b.work != model->work ||
      e->request.object_kind != 0x21d || e->request.dependency_kind != 0x226 ||
      e->request.dependency_flags || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) ||
      e->initialize.model.occurrence != 2 || model->part_count != 31 ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5155392u ||
      e->resource.file_extent > e->resource.size || m->b.model != model ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || model->root.bytes != e->object.view.bytes ||
      w(model->root.bytes + 0x2f4) != 0x600u || w(model->root.bytes + 0x564) != 0x226 ||
      model->root.bytes[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  const gh_enemy202_move *c = e->reaction_move;
  const gh_motion_sound_request *request = (const gh_motion_sound_request *)v->request_key;
  return c && c->enemy && &c->enemy->entry == e && c->runtime.entry == e && c->runtime.motion == m &&
         c->pending_ai_pc == 0x213710 && c->substate67_stage == 82 && request && request->model == model &&
         request->actor == &e->object.view && request->bank == 1 && request->program == 6 &&
         !request->part && !request->other_actor && !request->argument7 && !request->argument8 &&
         !request->sequence_owner;
}
/* The same native20F wait retains EM08 MD3's literal CORE29 records.
 * Capture only its actual F94 C1; a signed finite voice keeps its source epoch. */
static int r201_solo_wait29_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !v->source_owner || v->part_index != -1 || v->direct_request || v->requested_bank ||
      v->info.bank || v->requested_program != 0x29 || v->info.program != 0x29 || v->variants ||
      !e->b.work || e->b.work->room != 0x201 || e->request.object_kind != 0x208 ||
      e->request.dependency_kind != 0x20f || e->request.entry_number < 7 || e->request.entry_number > 11 ||
      e->initialize.model.occurrence != 3 || e->resource.kind != 0x208 || !e->resource.file_extent_known ||
      e->resource.file_extent != 4093120u || e->resource.file_extent > e->resource.size ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, 0x201))
    return 0;
  if (!v->registered_finite_voice) {
    if (!o || !gh_r201_solo_unarmed_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
        m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u * model->root.bytes[0x17c3] ||
        !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->motion.frames != 93 ||
        m->motion.offset != w(m->b.resource + 0xf94) || m->sequence_offset != w(m->b.resource + 0xf98) ||
        v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
        o->source_bank || o->source_program != 0x29 || o->bank || o->program != 0x29 || o->source_flags ||
        o->variations || o->record_index < 5 || o->record_index > 8)
      return 0;
    const unsigned frame = 11u + 17u * ((unsigned)o->record_index - 5u);
    const uint32_t words[3] = {frame | 0x00290000u, 0, 0};
    if (!literal_pending_sound_row(m, 9, (unsigned)o->record_index, words))
      return 0;
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 4093120u ||
        !finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  static const uint32_t descriptor[12] = {0x290000u,   0x020b001eu, 0x46u,       0x00100000u,
                                          0x00500050u, 0x005a0040u, 0x00800080u, 0x00010000u,
                                          5u,          0x300u,      0xffffu,     0u};
  static const uint32_t pcm[4] = {0x95340u, 16000u, 0x5fc080ffu, 0u};
  return !memcmp(v->descriptor, descriptor, 48) && (!sample || !memcmp(sample, pcm, 16));
}
static int r701_em26_entry_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  if(r201_solo_wait29_voice(v,o,sample))return 1;
  if(r701_em26_walk_voice(v,sample))return 1;
  const int room = v->requested_bank == 2 && v->requested_program == 0xfa;
  const int local = v->requested_bank > 0 && v->requested_program == 6;
  if ((!room && !local) || !v->model || !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->info.bank != v->requested_bank || v->info.program != v->requested_program || v->variants)
    return 0;
  const uint8_t *d = v->descriptor;
  static const uint32_t local_desc[11] = {0x002a0005, 0x250,   0x200000, 0x7f007f, 0x5a0040, 0xc8ff38,
                                          0x10000,    0x10085, 0x400,    0xffff,   0};
  static const uint32_t room_desc[11] = {0x02170005, 0x25a, 0x200000, 0x780078, 0x5a0040, 0xc8ff38,
                                         0x10000,    5,     0,        0xffff,   0};
  static const uint32_t em0f_desc[11] = {0x022a0005, 0x250,   0x200000, 0x7d007d, 0x5a0040, 0xc8ff38,
                                         0x10000,    0x10085, 0x400,    0xffff,   0};
  const int em0f = local && w(d + 4) == em0f_desc[0];
  const int tower = room && v->model->work && v->model->work->room == 0x700;
  static const uint32_t r700_room[11] = {0x02170008, 0x25a, 0x200000, 0x780078, 0x5a0040, 0xc8ff38,
                                         0x10000,    5,     0,        0xffff,   0};
  if (w(d) != ((uint32_t)(uint16_t)v->requested_program << 16 | (uint16_t)v->requested_bank) ||
      memcmp(d + 4, tower ? r700_room : room ? room_desc : em0f ? em0f_desc : local_desc, 44) ||
      (sample && (w(sample) != (tower ? 0x6900u : room ? 0x3680u : em0f ? 0x76b0u : 0x88a0u) || w(sample + 4) != (room ? 16000u : 11025u) ||
                  w(sample + 8) != (room ? 0x5fc080ffu : 0x5fcb80ffu) || w(sample + 12))))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  if (!gh_wave_244cf8_issued(m,e) || m->b.model!=model ||
      (local && em0f != (e->request.dependency_kind == 0x20f)) ||
      !o || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->source_bank != (room ? 2 : 1) || o->bank != (room ? 2 : 1) ||
      o->source_program != (room ? 0xfa : 6) || o->program != (room ? 0xfa : 6) ||
      o->record_index != (room ? 2u : 0u))
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  gh_sequence_sound_proof actual;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) &&
         actual.record_index == o->record_index && w(record) == (room ? 0x00fa0002u : 0x00060002u) &&
         !w(record + 4) && w(record + 8) == (room ? 2u : 1u);
}
/*EM1D MD0's original shared6B/6C rows use the resolved EM2A bank. */
/*23C090/23CF90: the real EM76 MD2/MD3 F94 uses its dependency's
 *SES, including the sequence's literal11 and2744E0 direct10/11.*/
static int r700_wave_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!v || !e || !m || !v->source_owner || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->requested_program != v->info.program || v->variants ||
      (!gh_r700_wave_walk_binding(&m->b)&&!gh_r201_solo_unarmed_resource(&m->b)))
    return 0;
  const unsigned dep = e->request.dependency_kind, program = (unsigned)v->requested_program;
  if ((dep != 0x20f && dep != 0x226) || (program != 10 && program != 11))
    return 0;
  const unsigned slot = program == 10 ? 8u : 9u;
  const uint32_t descriptor[12] = {(program << 16) | (uint16_t)v->info.bank,
                                   0x022b0000u | slot,
                                   0x255u,
                                   0x200000u,
                                   0x780078u,
                                   0x5a0040u,
                                   0x64ff38u,
                                   0x30000u,
                                   0x10085u,
                                   0x400u,
                                   0xffffu,
                                   0};
  const uint32_t pcm[4] = {dep == 0x20f ? (program == 10 ? 0x11a10u : 0x135b0u)
                                        : (program == 10 ? 0x10f60u : 0x11d00u),
                           11025u, 0x5fcb80ffu, 0};
  if (memcmp(v->descriptor, descriptor, 48) || (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned state = h(p + 0x2f4);
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] != 1 || p[0x2f7] || p[0x17c3] > 1 ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u*p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  unsigned row = 0;
  for (unsigned candidate = 0xf94; candidate <= 0xf9c; candidate += 8)
    if (m->motion.offset == w(r + candidate) && m->sequence_offset == w(r + candidate + 4)) {
      row = candidate;
      break;
    }
  if (!row || ((state == 0x6b00 || p[0x17c3]) && row != 0xf94))
    return 0;
  int32_t bank = -1;
  if (!e->b.banks || gh_enemy_se_resolve_002cb418(e->b.banks, dep, &bank) || bank != v->requested_bank)
    return 0;
  if (v->direct_request) {
    const gh_enemy202_move *c = e->reaction_move;
    const gh_motion_sound_request *request = (const gh_motion_sound_request *)v->request_key;
    return !o && c && c->enemy && &c->enemy->entry == e && c->runtime.entry == e &&
           c->runtime.motion == m && c->pending_ai_pc == (state == 0x6b00 ? 0x23b968u : 0x23c620u) &&
           c->substate67_stage == 109 && c->substate67_phase == (state == 0x6b00 ? 0x6b : 0x6c) &&
           request == &c->reaction_sound && request->model == model && request->actor == &e->object.view &&
           request->bank == 1 && request->program == (int16_t)program && !request->part &&
           !request->other_actor && !request->argument7 && !request->argument8 &&
           !request->sequence_owner && !request->sequence_record_index && !request->sequence_surface &&
           !memcmp(request->sequence_record, (const uint8_t[12]){0}, 12) && (h(p + 0x3ac) & 3u) &&
           !w(p + 0x5f0) && !h(p + 0x424);
  }
  if (program != 11 || !o || v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->bank != 1 || o->source_program != 11 || o->program != 11 ||
      o->source_flags || o->variations || o->record_index != (row == 0xf94 ? 0u : 7u))
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) ||
      actual.record_index != o->record_index)
    return 0;
  const uint8_t *seq = r + m->sequence_offset;
  const size_t offset = h(seq + 12) + (size_t)o->record_index * 12;
  return h(seq + 14) == (row == 0xf94 ? 9u : 8u) &&
         m->sequence_offset + offset + 12 <= e->resource.file_extent &&
         !memcmp(m->pending_sound.sequence_record, seq + offset, 12) &&
         h(seq + offset) == (row == 0xf94 ? 14u : 37u) && h(seq + offset + 2) == 11 &&
         !w(seq + offset + 4) && w(seq + offset + 8) == 1;
}
/* Native EM75/76 MD0: wait23E8 local10 at32, stagger2374 local35 at1.
 * Original EM75 SES selects10/11 through its one-variant descriptor. */
static int r700_native_boss_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  if (!v || !v->model || !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->requested_bank != 1 || v->info.bank != 1)
    return 0;
  const int stagger = v->requested_program == 35;
  if (stagger ? (v->info.program != 35 || v->variants)
              : (v->requested_program != 10 || (v->info.program != 10 && v->info.program != 11) ||
                 v->variants != 1))
    return 0;
  const unsigned selected = (unsigned)v->info.program;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned k = 4; k < 48; k++)
    hash = (hash ^ v->descriptor[k]) * UINT64_C(0x100000001b3);
  static const uint32_t pcm[3][4] = {
      {0x21c10, 16000, 0x5fcb80ff, 0}, {0x23a40, 16000, 0x5fcb80ff, 0}, {0x2a0f0, 18000, 0x5fcb80ff, 0}};
  if (w(v->descriptor) != (selected << 16 | 1u) ||
      hash != (stagger          ? UINT64_C(0x550e6f8da07459b4)
               : selected == 10 ? UINT64_C(0xe199fc588359dd0d)
                                : UINT64_C(0x85c5930cfaf4df26)) ||
      (sample && memcmp(sample, pcm[stagger ? 2 : selected - 10], 16)))
    return 0;
  /* The captured source/MD/registry epoch remains checked by the shared
  * finite owner on every duplicate/setup/mix/stop path, after C1 changes. */
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  const gh_late_boss *boss =
      e && model->work ? gh_late_boss_placement(&e->request, model->work->room) : NULL;
  const int em75 = model->work && model->work->room == 0x401;
  const unsigned kind = em75 ? 0x275u : 0x276u;
  const uint32_t flags = em75 ? 0x44080000u : 0;
  if (!e || !m || !boss || boss->dependency != kind || !model->work ||
      (!em75 && model->work->room != 0x700) || e->b.work != model->work || e->request.object_kind != kind ||
      e->request.dependency_kind != kind || e->request.entry_number || e->request.appearance ||
      e->request.flags != flags || e->request.dependency_flags || e->initialize.model.occurrence ||
      model->part_count != (em75 ? 38u : 33u) || model != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(model) || model->root.bytes != e->object.view.bytes ||
      model->root.size < 0x1978 || !e->resource.file_extent_known ||
      e->resource.file_extent != (em75 ? 2764480u : 5777856u) ||
      e->resource.file_extent > e->resource.size || m->b.model != model || m->b.work != model->work ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned state = w(p + 0x2f4);
  const unsigned row = stagger ? 0x2374 : 0x23e8;
  if ((stagger ? state != 0x11901u : (state != 0x16b00u && state != 0x16c00u)) || p[0x2f7] || p[0x17c3] ||
      h(p + 0x640) || w(p + 0x564) != kind || w(p + 0x1644) != flags || w(p + 0x1648) != kind || w(p + 0x164c) ||
      p[0x1650] || p[0x1651] || w(p + 0x118) != boss->scale || w(p + 0x6ec) || w(p + 0x6f0) || !m->bound ||
      !m->complete || !m->sequence_valid || m->start_frame_bits ||
      m->blend_frames != (stagger ? 0u : 10u) || m->flags ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->motion.offset != w(r + row) ||
      m->sequence_offset != w(r + row + 4) || !o || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank != 1 || o->bank != 1 ||
      o->source_program != (stagger ? 35 : 10) || o->program != o->source_program || o->source_flags ||
      o->variations || o->record_index)
    return 0;
  gh_sequence_sound_proof actual;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) && !actual.record_index &&
         w(m->pending_sound.sequence_record) == (stagger ? 0x00230001u : 0x000a0020u) &&
         !w(m->pending_sound.sequence_record + 4) && w(m->pending_sound.sequence_record + 8) == 1;
}
static int r701_em03_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  if(r700_native_boss_voice(v,o,sample))return 1;
  if(r700_wave_recovery_voice(v,o,sample))return 1;
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const uint8_t *d = v->descriptor;
  const unsigned program = (unsigned)v->requested_program;
  const unsigned runtime = model && model->root.bytes ? w(model->root.bytes + 0x564) : 0;
  const unsigned family = runtime == 0x22a   ? 0u
                          : runtime == 0x203 ? 1u
                          : runtime == 0x216 ? 2u
                          : runtime == 0x24b ? 3u
                          : runtime == 0x225 ? 4u
                          : runtime == 0x24d ? 5u
                          : runtime == 0x224 ? 6u
                          : runtime == 0x226 ? 7u
                                             : 8u;
  const unsigned slot = program == 10   ? (family >= 3 ? 8u : 9u)
                        : program == 11 ? (family >= 3 ? 9u : 10u)
                        : program == 16 ? ((family == 6 || family == 7) ? UINT32_MAX
                                           : family == 3                ? 11u
                                                                        : 12u)
                                        : UINT32_MAX;
  const unsigned gain = family == 2                                   ? (program == 10   ? 120u
                                                                         : program == 11 ? 95u
                                                                                         : 125u)
                        : family == 3                                 ? (program == 10 ? 115u : 120u)
                        : (family == 5 || family == 6 || family == 7) ? 120u
                                                                      : 125u;
  if (family == 8 || slot == UINT32_MAX || !v->source_owner || v->part_index != -1 ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank ||
      v->info.program != v->requested_program || v->variants ||
      w(d) != ((program << 16) | (uint16_t)v->info.bank) ||
      w(d + 4) != ((family == 1 ? 0x022d0000u : 0x022b0000u) | slot) || w(d + 8) != 0x255u ||
      w(d + 12) != 0x200000u || w(d + 16) != gain * 0x10001u || w(d + 20) != 0x5a0040u ||
      w(d + 24) != 0x64ff38u || w(d + 28) != 0x30000u || w(d + 32) != 0x10085u || w(d + 36) != 0x400u ||
      w(d + 40) != 0xffffu || w(d + 44))
    return 0;
  static const unsigned samples[8][3] = {{0xfe60, 0x11d00, 0x18b70}, {0xfc20, 0x10be0, 0x12d20},
                                         {0xddd0, 0xf410, 0x11200},  {0xb950, 0xe5a0, 0x160d0},
                                         {0xb0c0, 0xd320, 0x11f60},  {0xb3d0, 0xd1a0, 0xfba0},
                                         {0xca40, 0xfa50, 0},        {0x10f60, 0x11d00, 0}};
  const unsigned offset = samples[family][program == 10 ? 0u : program == 11 ? 1u : 2u];
  if (sample &&
      (w(sample) != offset || w(sample + 4) != 11025u || w(sample + 8) != 0x5fcb80ffu || w(sample + 12)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const int r700_em24 = m && gh_r700_em24_recovery_binding(&m->b);
  if (!e || !m || !model->work || (model->work->room != 0x701 && !r700_em24) || e->b.work != model->work ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, model->work->room) ||
      (e->request.object_kind != 0x21d && !r700_em24) ||
      (e->request.dependency_kind != 0x203 && e->request.dependency_kind != 0x216 &&
       e->request.dependency_kind != 0x225 && e->request.dependency_kind != 0x224 &&
       e->request.dependency_kind != 0x226) ||
      e->request.dependency_flags > 1 || model != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(model) ||
      e->initialize.model.occurrence != (r700_em24                             ? 1u
                                         : e->request.dependency_kind == 0x203 ? 0u
                                         : e->request.dependency_kind == 0x216 ? 4u
                                         : e->request.dependency_kind == 0x225 ? 1u
                                         : e->request.dependency_kind == 0x226 ? 2u
                                                                               : 3u) ||
      !e->resource.file_extent_known || e->resource.file_extent != (r700_em24 ? 5777856u : 5155392u) ||
      e->resource.file_extent > e->resource.size || m->b.model != model ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  unsigned txe = 0;
  uint32_t expected = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(expected, e->request.dependency_flags, &txe, &expected);
  if (!p || model->root.bytes != e->object.view.bytes || runtime != expected ||
      w(p + 0x1648) != e->request.dependency_kind || w(p + 0x164c) != e->request.dependency_flags ||
      h(p + 0x640) != e->request.entry_number || p[0x1650] != e->request.appearance ||
      p[0x1651] != e->request.entry_number || p[0x17c3] > (r700_em24 ? 1 : 0) || p[0x2f7] ||
      p[0x2f6] != 1 || (h(p + 0x2f4) != 0x6b00 && h(p + 0x2f4) != 0x6c00) || m->blend_frames != 10 ||
      m->flags != 2u * p[0x17c3] || m->start_frame_bits ||
      !gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0))
    return 0;
  static const struct {
    unsigned row, index, frame, program;
  } records[] = {{0x3c4, 0, 2, 10},
                 {0x3cc, 0, 9, 11},
                 {0x3d4, 1, 17, 10},
                 {0x3dc, 0, 6, 11},
                 {0x3e4, 0, 7, 16},
                 {0x3ec, 0, 4, 10},
                 /*225/24D13F0 has local16/frame9.13E8 has only CORE-AA;
   *22418DC/18E4 have no SE sounds. Zero-program rows only prove
   *the real C1 for23C5F4/23D3E4's direct10/11 tail request. */
                 {0x13f0, 0, 9, 16},
                 {0x13e8, 0, 0, 0},
                 {0x18dc, 0, 0, 0},
                 {0x18e4, 0, 0, 0},
                 /*EM26 MD2: original F94/F9C publish local11 at14/37. */
                 {0xf94, 0, 14, 11},
                 {0xf9c, 7, 37, 11}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++) {
    const unsigned row = records[i].row;
    if ((family < 4 && row >= 0x400) || ((family == 4 || family == 5) && row != 0x13e8 && row != 0x13f0) ||
        (family == 6 && row != 0x18dc && row != 0x18e4) || (family == 7 && row != 0xf94 && row != 0xf9c))
      continue;
    if (h(p + 0x2f4) == 0x6b00 && row == 0x3e4)
      continue;
    if (m->motion.offset != w(r + records[i].row) || m->sequence_offset != w(r + records[i].row + 4))
      continue;
    if (!o) {
      const gh_enemy202_move *c = e->reaction_move;
      if (r700_em24 &&
          (!c || !c->enemy || &c->enemy->entry != e ||
           c->substate67_phase != (h(p + 0x2f4) == 0x6b00 ? 0x6b : 0x6c) ||
           c->pending_ai_pc != (h(p + 0x2f4) == 0x6b00 ? 0x23b968u : 0x23c620u) || !(h(p + 0x3ac) & 3u) ||
           w(p + 0x5f0) || h(p + 0x424) || c->reaction_sound.actor != &e->object.view ||
           c->reaction_sound.other_actor || c->reaction_sound.part || c->reaction_sound.argument7 ||
           c->reaction_sound.argument8 || c->reaction_sound.sequence_owner ||
           c->reaction_sound.sequence_record_index || c->reaction_sound.sequence_surface ||
           memcmp(c->reaction_sound.sequence_record, (const uint8_t[12]){0}, 12)))
        return 0;
      return v->direct_request && (program == 10 || program == 11) && c && c->runtime.entry == e &&
             c->runtime.motion == m && c->substate67_stage == 109 && v->request_key == &c->reaction_sound &&
             c->reaction_sound.model == model && c->reaction_sound.bank == 1 &&
             c->reaction_sound.program == (int16_t)program;
    }
    return !v->direct_request && v->request_key == &m->pending_sound && o->model == model &&
           o->resource == r && o->resource_bytes == e->resource.file_extent &&
           o->sequence_offset == m->sequence_offset && o->source_bank == 1 && o->bank == 1 &&
           o->source_program == program && o->program == (int16_t)program && !o->source_flags &&
           !o->variations && o->record_index == records[i].index && program == records[i].program &&
           w(m->pending_sound.sequence_record) == ((program << 16) | records[i].frame) &&
           !w(m->pending_sound.sequence_record + 4) && w(m->pending_sound.sequence_record + 8) == 1;
  }
  return 0;
}
/*R701 EM03/EM16: original MD1 melee selectors69C/6A4/6B0/6DC/6F4,
 *234E24 grab7CC and2363E8's7D8/7E0/7E8/7F0 share one SEQ producer.
 *The complete native C1 and its current original record authenticate birth;
 *each bank retains its own exact SES and PCM sample. */
static int r701_family_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!model || !model->root.bytes || !v->source_owner || v->part_index != -1 || v->direct_request)
    return 0;
  const unsigned runtime = w(model->root.bytes + 0x564), base = (unsigned)v->requested_program,
                 selected = (unsigned)v->info.program;
  const unsigned family = runtime == 0x22a   ? 0u
                          : runtime == 0x203 ? 1u
                          : runtime == 0x216 ? 2u
                          : runtime == 0x24b ? 3u
                                             : 4u;
  const int core = base >= 0x80;
  const unsigned variants = base == 4 ? 1u : base == 6 && family < 2 ? 1u : 0u;
  if (family == 4 || (core ? (v->requested_bank || v->info.bank || v->variants || selected != base)
                           : (v->requested_bank < 1 || v->requested_bank != v->info.bank ||
                              (base != 0 && base != 4 && base != 6 && base != 11 && base != 17) ||
                              v->variants != variants || selected < base || selected > base + variants)))
    return 0;
  static const struct {
    unsigned family, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0, 0, UINT64_C(0x0bd908adf639f13b), {0x5a00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 4, UINT64_C(0xed401101fc7fd458), {0x25b0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 5, UINT64_C(0x6e80306633116438), {0x3000u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 6, UINT64_C(0xddd0df905c1362b2), {0x3890u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 7, UINT64_C(0x5051a652b45dde92), {0x45c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 11, UINT64_C(0x7e16d55cf71a8d17), {0x11d00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 0, UINT64_C(0x2e63c31e36e59663), {0x8bf0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 4, UINT64_C(0x6721afa6ac569588), {0x4a20u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 5, UINT64_C(0xc09ad9d2543ad848), {0x5280u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 6, UINT64_C(0xf6fca9e769c12182), {0x5b60u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 7, UINT64_C(0xb58edb14dabc3f02), {0x7700u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 11, UINT64_C(0x948092cd661e9e31), {0x10be0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2, 0, UINT64_C(0x0556dcad13cf9cea), {0x4530u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2, 4, UINT64_C(0xed401101fc7fd458), {0x15e0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2, 5, UINT64_C(0x6e80306633116438), {0x1bf0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2, 6, UINT64_C(0xf9843ef0a0b814d1), {0x23c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2, 7, UINT64_C(0x5051a652b45dde92), {0x3040u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2, 11, UINT64_C(0x5cdd15168e2fc4e7), {0xf410u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {3, 0, UINT64_C(0xc3761782cd4d2793), {0x3ec0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {3, 4, UINT64_C(0x6721afa6ac569588), {0x1ff0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {3, 5, UINT64_C(0x6e80306633116438), {0x2860u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {3, 6, UINT64_C(0xf9843ef0a0b814d1), {0x2ff0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {3, 11, UINT64_C(0x7d737f6483322b9c), {0xe5a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {4, 131, UINT64_C(0xd8fd14e204d133ee), {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {4, 132, UINT64_C(0x6a25ddc44c6fedbf), {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {4, 133, UINT64_C(0x124af32ff85d6b41), {0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {4, 135, UINT64_C(0x0c35c7af4193d21a), {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {4, 141, UINT64_C(0x9145ef4a3542c459), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}}};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  unsigned i = 0;
  for (; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].family == (core ? 4u : family) && profiles[i].program == selected)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles) || hash != profiles[i].hash ||
      w(v->descriptor) != ((selected << 16) | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes;
  if (!e || !m || !model->work || model->work->room != 0x701 || e->b.work != model->work ||
      e->request.object_kind != 0x21d || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) ||
      (e->request.dependency_kind != 0x203 && e->request.dependency_kind != 0x216) ||
      e->request.dependency_flags > 1 || model != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(model) ||
      e->initialize.model.occurrence != (e->request.dependency_kind == 0x203 ? 0u : 4u) ||
      model->part_count != 30 || !e->resource.file_extent_known || e->resource.file_extent != 5155392u ||
      e->resource.file_extent > e->resource.size || m->b.model != model ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || p != e->object.view.bytes || p[0x17c3] || p[0x2f7] ||
      m->start_frame_bits || m->flags || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || !o ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->bank != (core ? 0 : 1) || o->program != (int16_t)base)
    return 0;
  unsigned txe = 0;
  uint32_t expected = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(expected, e->request.dependency_flags, &txe, &expected);
  if (runtime != expected)
    return 0;
  const uint8_t *r = e->resource.bytes;
  const unsigned state = h(p + 0x2f4), phase = p[0x2f6];
  int pair = 0;
  if (state == 0x1500 && phase == 1 && m->blend_frames == 10) {
    static const unsigned rows[] = {0x69c, 0x6a4, 0x6b0, 0x6dc, 0x6f4};
    for (unsigned j = 0; j < 5; j++)
      if (m->motion.offset == w(r + rows[j]) &&
          (m->sequence_offset == w(r + rows[j] + 4) ||
           ((j != 0 && j != 2) && m->sequence_offset == w(r + rows[j] + 8))))
        pair = 1;
    /*21B470's216-only second draw selects6D0; rank5 uses6D8.
     * It shares the same genuine EM16 local6 PCM, not an old-voice conflict. */
    if (family == 2 && m->motion.offset == w(r + 0x6d0) &&
        (m->sequence_offset == w(r + 0x6d4) || m->sequence_offset == w(r + 0x6d8)))
      pair = 1;
  } else if (state == 0x4b00 && phase == 1 && m->blend_frames == 10) {
    pair = m->motion.offset == w(r + 0x7cc) &&
           (m->sequence_offset == w(r + 0x7d0) || m->sequence_offset == w(r + 0x7d4));
  } else if (state == 0x4e00 && (phase == 1 || phase == 3 || phase == 5 || phase == 7) &&
             m->blend_frames == (phase < 4 ? 0u : 3u)) {
    const unsigned row = phase < 2 ? 0x7e8u : phase < 4 ? 0x7d8u : 0x7e0u;
    pair = (m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4)) ||
           (phase == 1 && m->motion.offset == w(r + 0x7f0) && m->sequence_offset == w(r + 0x7f4));
  }
  if (!pair)
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) ||
      actual.record_index != o->record_index || actual.sequence_offset != o->sequence_offset ||
      actual.source_program != o->source_program || actual.source_bank != o->source_bank)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  return !w(record + 4) &&
         ((base == 17 && !o->source_bank && o->source_program == 0xaa && h(record + 2) == 0xaa &&
           !w(record + 8)) ||
          (o->source_bank == (core ? 0 : 1) && o->source_program == base && h(record + 2) == base &&
           (core ? !w(record + 8) || w(record + 8) == 0x8000u : w(record + 8) == 1)));
}
/* Original EM1D SEQ420 record4/frame50 resolves EM2A local40.
 * The actual bank number is assigned by SeBank, not fixed to bank1. */
static int r701_arrival_local40(const struct voice *v, const gh_sequence_sound_proof *origin,
                                const uint8_t *sample)
{
  const uint8_t *d = v->descriptor;
  const gh_actor_model *model = v->model;
  if (!model || v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->requested_program != 40 || v->info.program != 40 ||
      v->variants || w(d) != ((40u << 16) | (uint16_t)v->info.bank) || w(d + 4) != 0x00280011u ||
      w(d + 8) != 0x250u || w(d + 12) != 0x200000u || w(d + 16) != 0x7f007fu || w(d + 20) != 0x5a0040u ||
      w(d + 24) != 0xc8ff38u || w(d + 28) != 0x30000u || w(d + 32) != 0x10085u || w(d + 36) != 0x401u ||
      w(d + 40) != 0xffffu || w(d + 44) ||
      (sample &&
       (w(sample) != 0x3890u || w(sample + 4) != 11025u || w(sample + 8) != 0x5fcb80ffu || w(sample + 12))))
    return 0;
  /* finite_voice_owner and its captured source epoch remain active on update. */
  if (v->registered_finite_voice)
    return 1;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  if (!e || !m || !model->work || model->work->room != 0x701 ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) || e->request.object_kind != 0x21d ||
      e->request.dependency_kind != 0x203 || e->request.appearance != 2 || e->request.entry_number != 1 ||
      !gh_enemy_entry_model_has_registered_resource(model) || w(model->root.bytes + 0x564) != 0x22a ||
      w(model->root.bytes + 0x2f4) != 0x17100u || model->root.bytes[0x17c3] ||
      v->request_key != &m->pending_sound || !origin || origin->model != model ||
      origin->source_bank != 1 || origin->bank != 1 || origin->source_program != 40 ||
      origin->program != 40 || origin->source_flags || origin->variations || origin->record_index != 4 ||
      origin->resource != e->resource.bytes || origin->resource_bytes != e->resource.file_extent ||
      origin->sequence_offset != m->sequence_offset || e->resource.file_extent < 0x424 ||
      m->motion.offset != w(e->resource.bytes + 0x41c) ||
      m->sequence_offset != w(e->resource.bytes + 0x420) || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags || !m->bound || !m->complete || !m->sequence_valid)
    return 0;
  const gh_actor_motion_invocation *call = &m->original_call;
  if (!call->complete || call->model != model || call->work != e->b.work ||
      call->resource != e->resource.bytes || call->resource_bytes != e->resource.file_extent ||
      call->motion_offset != m->motion.offset || call->candidate_offset != m->sequence_offset ||
      call->start_frame_bits || call->blend_frames != 10 || call->flags || !call->release_previous)
    return 0;
  gh_sequence_sound_proof actual;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) && actual.record_index == 4 &&
         h(m->pending_sound.sequence_record) == 50 && actual.source_bank == 1 &&
         actual.source_program == 40 && !actual.source_flags && !actual.variations && actual.bank == 1 &&
         actual.program == 40;
}
