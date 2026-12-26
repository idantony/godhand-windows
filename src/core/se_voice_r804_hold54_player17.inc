#include "game_actor_motion_r804_entry.h"
/* Only the real CORE/SE78 descriptors and SYS samples used by 2373B0
 * and the two PL00 borrowed 11DE30 clips. Disabled CORE cues stay disabled. */
static int r804_hold54_parameters(const struct voice *v, const uint8_t *sample)
{
  static const struct {
    unsigned local, program;
    uint64_t hash;
    uint32_t pcm[4];
  } rows[] = {{0u, 0x83u, UINT64_C(0xd8fd14e204d133ee), {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0u, 0x84u, UINT64_C(0x6a25ddc44c6fedbf), {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0u, 0x10u, UINT64_C(0x4af3847f232d91db), {0x88600u, 0x5622u, 0x5fc080ffu, 0x0u}},
              {0u, 0x121u, UINT64_C(0x2fa671170c932b23), {0x176d0u, 0x4e20u, 0x5fc080ffu, 0x0u}},
              {0u, 0x123u, UINT64_C(0x13255d625073ad71), {0x35460u, 0x4650u, 0x5fc080ffu, 0x0u}},
              {0u, 0x50u, UINT64_C(0xa515a3b04efde8f0), {0xe6d0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0u, 0x17u, UINT64_C(0xf23613f2b42d0d24), {0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0u, 0x4au, UINT64_C(0xee89192a00811466), {0x9a790u, 0x36b0u, 0x5fc080ffu, 0x0u}},
              {1u, 0x4u, UINT64_C(0x4041a925e9f4a678), {0xa100u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {1u, 0x5u, UINT64_C(0x9ce0ae028fcde838), {0xa940u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {1u, 0xau, UINT64_C(0x39b4bd6d9a14490e), {0x19ee0u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int local = v->requested_bank > 0;
  if (v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank != v->info.bank ||
      (local ? ((base == 4) ? (v->variants != 1 || selected < 4 || selected > 5)
                            : (base != 10 || v->variants || selected != 10))
             : (v->variants || selected != base)))
    return 0;
  unsigned i = 0;
  for (; i < sizeof(rows) / sizeof(*rows); i++)
    if (rows[i].local == (unsigned)local && rows[i].program == selected)
      break;
  if (i == sizeof(rows) / sizeof(*rows) || w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(1099511628211);
  return hash == rows[i].hash && (!sample || !memcmp(sample, rows[i].pcm, 16));
}
static int r804_hold54_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r804_entry_binding(&m->b) || m->b.model != model || model->part_count != 30 ||
      !r804_hold54_parameters(v, sample))
    return 0;
  const unsigned base = (unsigned)v->requested_program;
  if (v->requested_bank ? (base != 4 && base != 10) : (base != 0x83 && base != 0x84))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (!o || h(p + 0x2f4) != 0x5400 || p[0x2f6] < 1 || p[0x2f6] > 3 || p[0x2f7] || p[0x17c3] ||
      h(p + 0x424) || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->start_frame_bits ||
      m->blend_frames || m->flags || m->motion.offset != w(r + 0x20d8) ||
      m->sequence_offset != w(r + 0x20dc) || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->source_bank != (v->requested_bank ? 1u : 0u) || o->bank != (v->requested_bank ? 1 : 0) ||
      o->program != v->requested_program || o->source_program != base)
    return 0;
  const size_t at = m->sequence_offset, n = e->resource.file_extent;
  if (at > n || n - at < 32 || w(r + at) != 0x00514553u || h(r + at + 14) != 10 || o->record_index >= 10)
    return 0;
  const size_t off = h(r + at + 12) + o->record_index * 12u;
  if (off > n - at || n - at - off < 12)
    return 0;
  const uint8_t *cue = r + at + off;
  static const uint16_t frames[] = {23, 42, 59, 76, 145, 22, 39, 57, 74, 188};
  const unsigned i = o->record_index, program = i < 4 ? 0x84 : i == 4 ? 0x83 : i == 9 ? 10 : 4;
  return base == program && h(cue) == frames[i] && h(cue + 2) == program && !w(cue + 4) &&
         w(cue + 8) == (i >= 5) && !memcmp(cue, m->pending_sound.sequence_record, 12);
}
/* Lender identity is checked through the registry before dereferencing its
 * captured entry. No later C1 replacement can renew a resource generation. */
static int r804_player17_sound_live(const struct voice *v, const uint8_t *data, size_t bytes)
{
  const gh_enemy_entry *e = v->r804_player17_entry;
  void *object = NULL;
  const gh_actor_model *model = v->model;
  if (!e || !v->r804_player17_pools || !v->r804_player17_handle || !model || !v->source_owner ||
      v->part_index != -1 || v->requested_bank ||
      (v->info.bank && !(v->info.bank == 3 &&
       ((v->info.program==9&&v->requested_program==0xd1)||
        (v->info.program==26&&v->requested_program==0xe2&&gh_r700_hold53_lender(e,model->work))))) ||
      gh_room_object_lookup(v->r804_player17_pools, v->r804_player17_handle, GH_ROOM_OBJECT_ENEMY, e,
                            &object))
    return 0;
  if (object != &e->object || e->handle != v->r804_player17_handle ||
      e->b.pools != v->r804_player17_pools || (!gh_em79_lender(e,model->work)&&!gh_r700_hold53_lender(e,model->work)) ||
      model->native_identity != model || !model->ready || !model->parts_ready ||
      model->root.bytes != v->r804_player17_root || model->root.size < GH_TITLE_PLAYER_BYTES ||
      model->root.original_vtable214 != 0x41d220 || w(model->root.bytes + 0x214) != 0x41d220 ||
      w(model->root.bytes + 0x2fc) >> 16 != 0x100 || data != e->resource.bytes ||
      bytes != e->resource.file_extent || !v->finite_source_known ||
      !same_finite_source(&v->finite_source, &e->resource.source))
    return 0;
  return !gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, data, bytes);
}
static const gh_enemy_entry *r804_player17_sound_birth(const struct voice *v,
                                                       const gh_sequence_sound_proof *o)
{
  const gh_enemy_entry *native10=r700_player10_sound_birth(v,o);
  if(native10)return native10;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->b.borrowed_resource_entry : NULL;
  void *registered = NULL;
  if (!e || !m->b.borrowed_resource_pools || !m->b.borrowed_resource_handle ||
      gh_room_object_lookup(m->b.borrowed_resource_pools, m->b.borrowed_resource_handle,
                            GH_ROOM_OBJECT_ENEMY, e, &registered) ||
      registered != &e->object)
    return NULL;
  const int language = !v->requested_bank && v->requested_program == 0xd1 && v->info.bank == 3 &&
                       v->info.program == 9 && !v->variants && !v->direct_request && v->source_owner &&
                       v->part_index == -1;
  if (!o || !m || !e || (!language && !r804_hold54_parameters(v, NULL)) || v->requested_bank ||
      !gh_em79_lender(e, model->work) || model->native_identity != model || !model->ready ||
      !model->parts_ready || model->root.size < GH_TITLE_PLAYER_BYTES ||
      model->root.original_vtable214 != 0x41d220 || w(model->root.bytes + 0x214) != 0x41d220 ||
      w(model->root.bytes + 0x2fc) >> 16 != 0x100 || m->b.model != model || m->b.work != model->work ||
      m->b.borrowed_resource_owner != &e->initialize.model.model ||
      m->b.borrowed_resource_handle != e->handle || m->b.borrowed_resource_pools != e->b.pools ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.size ||
      !e->resource.file_extent_known || e->resource.file_extent != 2034944u)
    return NULL;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned phase = p[0x2f6], row = phase == 1 ? 0x20e0 : phase == 3 ? 0x20e8 : 0;
  if (!row || h(p + 0x2f4) != 0x1101 || p[0x2f7] || h(p + 0x424) || !m->bound || !m->complete ||
      !m->sequence_valid || m->start_frame_bits || m->blend_frames || m->flags ||
      m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4) ||
      !m->original_call.complete || !m->original_call.release_previous || m->original_call.model != model ||
      m->original_call.work != model->work || m->original_call.resource != r ||
      m->original_call.resource_bytes != e->resource.size ||
      m->original_call.motion_offset != m->motion.offset ||
      m->original_call.candidate_offset != m->sequence_offset || m->original_call.start_frame_bits ||
      m->original_call.blend_frames || m->original_call.flags || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->source_bank ||
      o->bank || o->source_program != (unsigned)v->requested_program || o->program != v->requested_program)
    return NULL;
  const size_t at = m->sequence_offset, n = e->resource.file_extent;
  const unsigned count = phase == 1 ? 15u : 3u;
  if (at > n || n - at < 32 || w(r + at) != 0x00514553u || h(r + at + 14) != count ||
      o->record_index >= count)
    return NULL;
  const size_t off = h(r + at + 12) + o->record_index * 12u;
  if (off > n - at || n - at - off < 12)
    return NULL;
  static const uint16_t first_frames[] = {3, 6, 27, 27, 43, 43, 63, 63, 79, 79, 167, 167, 220, 104, 147};
  static const uint16_t first_programs[] = {0x10,  0xd0,  0x121, 0x123, 0x121, 0x123, 0x121, 0x123,
                                            0x121, 0x123, 0x121, 0x123, 0x50,  0xcf,  0xd1};
  static const uint16_t last_frames[] = {6, 12, 26}, last_programs[] = {0xca, 0x17, 0x4a};
  const unsigned i = o->record_index, frame = phase == 1 ? first_frames[i] : last_frames[i],
                 program = phase == 1 ? first_programs[i] : last_programs[i];
  const uint8_t *cue = r + at + off;
  return h(cue) == frame && h(cue + 2) == program && !w(cue + 4) && !w(cue + 8) &&
                 program == (unsigned)v->requested_program &&
                 !memcmp(cue, m->pending_sound.sequence_record, 12)
             ? e
             : NULL;
}
static int r804_player17_pcm_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                   const uint8_t *sample)
{
  if(r700_player10_pcm_voice(v,o,sample))return 1;
  if (!r804_hold54_parameters(v, sample) || v->requested_bank)
    return 0;
  const unsigned program = (unsigned)v->requested_program;
  if (program != 0x10 && program != 0x121 && program != 0x123 && program != 0x50 && program != 0x17 &&
      program != 0x4a)
    return 0;
  return v->registered_finite_voice ? v->r804_player17_entry != NULL
                                    : r804_player17_sound_birth(v, o) != NULL;
}
