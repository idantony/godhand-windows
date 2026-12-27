/* EM0F's genuine OM364 Give30 ledger owns EAC/EBC/A78, not EM24's1710. */
#include "game_actor_motion_r701_em26.h"
#include "game_enemy_damage.h"
#include "game_actor_motion_r101_md3_square_air.h"
static int r700_em0f_grenade_sound_birth(const gh_actor_model *model, const gh_sequence_sound_proof *o,
                                         const void *key)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const uint8_t *rp = model ? model->root.bytes : NULL;
  const int r101 = m && e && gh_r101_em0f_getup_resource(&m->b) && rp && !h(rp + 0x54a) &&
                   w(rp + 0x17ac) > 0 && w(rp + 0x17ac) <= w(rp + 0x17b4) &&
                   (w(rp + 0x17b4) == 3 || w(rp + 0x17b4) == 50);
  if (!m || !e || (!r101 && !gh_r700_wave_resource(&m->b)) || e->request.dependency_kind != 0x20f ||
      e->request.dependency_flags ||
      (!r101 && !gh_enemy_r700_grenade_retained((const gh_enemy_actor *)e)) || m->b.model != model ||
      !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != 3 ||
      model->root.bytes[0x17c3] > 1 || m->flags != 2u * model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (!o)
    return m->motion.offset == w(r + (r101&&w(p+0x17b4)==3?0xeb4:0xeac)) &&
           m->sequence_offset == w(r + (r101&&w(p+0x17b4)==3?0xeb8:0xeb0)) &&
           gh_r700_wave_body_air_sound(model, (const gh_motion_sound_request *)key);
  if (key != &m->pending_sound || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank || o->source_flags || o->variations || o->bank)
    return 0;
  const unsigned row = (w(p + 0x2f4) == 0x02030801u ||
     (r101&&w(p+0x17b4)==3&&w(p+0x2f4)==0x01030801u)) ? 0xebc :
     w(p + 0x2f4) == 0x02050801u ? 0xa78 : 0;
  if (!row || m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4))
    return 0;
  static const uint8_t landing[12] = {1, 0, 0xb4};
  static const uint8_t recovery[48] = {15, 0, 0xaa, 0, 0, 0, 0,    0, 0,  0, 0,    0, 28, 0, 0xaa, 0,
                                       0,  0, 0,    0, 0, 0, 0,    0, 35, 0, 0xaa, 0, 0,  0, 0,    0,
                                       0,  0, 0,    0, 2, 0, 0x8d, 0, 0,  0, 0,    0, 0,  0, 0,    0};
  const uint8_t *literal = row == 0xebc ? landing : recovery;
  const unsigned count = row == 0xebc ? 1 : 4;
  const size_t se = m->sequence_offset, n = e->resource.file_extent;
  if (se > n || n - se < 32 || o->record_index >= count)
    return 0;
  const unsigned off = h(r + se + 12);
  if (h(r + se + 14) != count || off < 32 || off > n - se || count > (n - se - off) / 12 ||
      memcmp(r + se + off, literal, 12 * count) ||
      memcmp(m->pending_sound.sequence_record, literal + 12 * o->record_index, 12) ||
      o->source_program != h(literal + 12 * o->record_index + 2))
    return 0;
  return o->source_program == 0xaa ? gh_actor_sequence_core_footstep_base(o) == o->program
                                   : o->program == o->source_program;
}
static int r700_em0f_grenade_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return v->registered_r700_em0f_grenade && e && m->motion_owner &&
         (gh_r700_wave_owner(&m->motion_owner->b, 1)||
          gh_r101_em0f_getup_resource(&m->motion_owner->b)) && e->request.dependency_kind == 0x20f &&
         !e->request.dependency_flags && e->handle == v->r700_em0f_grenade_handle && v->source_owner &&
         v->part_index == -1 && v->finite_source_known && e->resource.bytes == v->sequence_resource &&
         same_finite_source(&e->resource.source, &v->finite_source);
}
static int r700_em0f_grenade_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                   const uint8_t *sample)
{
  if (!v || !v->source_owner || v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned bank = v->info.bank > 0, base = (uint16_t)v->requested_program,
                 program = (uint16_t)v->info.program;
  if (bank ? (base || v->variants != 1 || program > 1) : (v->variants || program != base))
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{1, 0, UINT64_C(0x505030201238db92), {0x87c0, 0x2b11, 0x5fcb80ff, 0}},
                  {1, 1, UINT64_C(0x8cd0908f6154f5dc), {0x93c0, 0x2b11, 0x5fcb80ff, 0}},
                  {0, 0xb4, UINT64_C(0x660157c4c8f01ac2), {0xe6d0, 0x3e80, 0x5fc080ff, 0}},
                  {0, 0x8d, UINT64_C(0x9145ef4a3542c459), {0x95340, 0x3e80, 0x5fc080ff, 0}},
                  {0, 0xaa, UINT64_C(0xe0881026bb7b9ff7), {0x89480, 0x36b0, 0x5fc080ff, 0}},
                  {0, 0xac, UINT64_C(0x9e72ad0b004c51f9), {0x89df0, 0x36b0, 0x5fc080ff, 0}},
                  {0, 0xb0, UINT64_C(0x4b1253b5c74bada3), {0x9cf00, 0x36b0, 0x5fc080ff, 0}},
                  {0, 0xb6, UINT64_C(0x504a4bd6fda1c31d), {0x9d3f0, 0x36b0, 0x5fc080ff, 0}},
                  {0, 0xb9, UINT64_C(0xf084c5755ea7ffeb), {0x9b9b0, 0x36b0, 0x5fc080ff, 0}}};
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].bank == bank && profiles[i].program == program)
      break;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned at = 4; at < 48; at++)
    hash = (hash ^ v->descriptor[at]) * UINT64_C(1099511628211);
  if (i == sizeof(profiles) / sizeof(*profiles) || profiles[i].hash != hash ||
      w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  /* The synchronous callback minted this immutable source receipt before
  *queued PCM preparation. Do not require a second live254958 callback. */
  if (v->registered_r700_em0f_grenade)
    return r700_em0f_grenade_voice_live(v);
  if (v->registered_finite_voice)
    return 0;
  return (v->direct_request ? !o && bank : !bank && o) &&
         r700_em0f_grenade_sound_birth(v->model, o, v->request_key);
}
