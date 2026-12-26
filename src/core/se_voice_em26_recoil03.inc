#include "game_actor_motion_r700_wave_take19.h"
#include "game_actor_motion_r702_lethal19.h"
#include "game_enemy_em26_recoil03.h"
#include "se_voice_r700_wave_body_air.inc"
/* Original24F638 EM26 heavy recoil: two pre-bind CORE cues, the
 * post-bind local0C, then literalB4 records in the two landing tracks. */
#include "se_voice_r700_wave_getup.inc"
static int em26_recoil03_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  if (r700_wave_body_air_voice(v,o,sample)) return 1;
  if(r700_wave_getup_voice(v,o,sample))return 1;
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || (!gh_r700_em26_take19_resource(&m->b)&&!gh_r700_em24_recovery_binding(&m->b)) || m->b.model != model || !v->source_owner ||
      v->part_index != -1 || v->requested_bank != v->info.bank || v->variants ||
      v->requested_program != v->info.program)
    return 0;
  const unsigned bank = v->info.bank > 0, program = (uint16_t)v->info.program;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0, 0x2b, UINT64_C(0x12612bccf2c58199), {0xbddd0, 0x5622, 0x5fc080ff, 0}},
                  {0, 0x2e, UINT64_C(0x650fb5df1883f648), {0x40b70, 0x4650, 0x5fc080ff, 0}},
                  {0, 0xb4, UINT64_C(0x660157c4c8f01ac2), {0xe6d0, 0x3e80, 0x5fc080ff, 0}},
                  {1, 12, UINT64_C(0x35631cc680a16ff6), {0xed10, 0x2b11, 0x5fcb80ff, 0}}};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  const int em24=gh_r700_em24_recovery_binding(&m->b);
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].bank == bank && profiles[i].program == program &&
        (em24&&bank&&program==12?UINT64_C(0x2b386a6ecda4c106):profiles[i].hash) == hash)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles) ||
      w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank))
    return 0;
  /* EM0F and EM26 local0C have the same authored descriptor bytes but
  * different native sample offsets. Select PCM by the registered emNo,
  * never by the shared physical EM76 container or descriptor hash alone. */
  const uint32_t em0f_local0c[4] = {0xf7c0, 0x2b11, 0x5fcb80ff, 0};
  const uint32_t em24_local0c[4] = {0xaa80,0x2b11,0x5fcb80ff,0};
  const uint32_t *pcm =
      em24&&bank&&program==12 ? em24_local0c :
      bank && program == 12 && w(model->root.bytes + 0x564) == 0x20f ? em0f_local0c : profiles[i].pcm;
  if (sample && memcmp(sample, pcm, 16))
    return 0;
  /* The registered source/PCM receipt survives subsequent C1 replacement;
  * only the fresh direct callback or actual SEQ may mint it. */
  if (v->registered_finite_voice)
    return 1;
  if (v->direct_request)
    return !o && program != 0xb4 &&
           gh_enemy_em26_recoil03_sound_request(model, (const gh_motion_sound_request *)v->request_key);
  if (bank || program != 0xb4 || !o || !gh_r702_19_bound_recoil(m) || v->request_key != &m->pending_sound ||
      !m->bound || !m->complete || !m->sequence_valid || m->b.model->motion_owner != m ||
      m->start_frame_bits || m->blend_frames != 5 || model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0) || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank || o->bank || o->source_program != 0xb4 ||
      o->program != 0xb4 || o->source_flags || o->variations)
    return 0;
  const uint8_t *r = e->resource.bytes;
  unsigned row = 0;
  const unsigned first = em24 ? 0x16c0u : 0xe54u, second = em24 ? 0x16c8u : 0xe5cu;
  if (m->motion.offset == w(r + first) && m->sequence_offset == w(r + first + 4))
    row = first;
  if (m->motion.offset == w(r + second) && m->sequence_offset == w(r + second + 4))
    row = second;
  if (!row || o->record_index > (em24 ? 1u : row == 0xe54 ? 0u : 1u))
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  const uint8_t literal[12] = {o->record_index ? (em24?(row==0x16c0?26:21):22) : 1, 0, 0xb4, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32)
    return 0;
  const unsigned off = h(r + seq + 12), count = h(r + seq + 14);
  return off >= 32 && off <= n - seq && count <= (n - seq - off) / 12 && o->record_index < count &&
         !memcmp(r + seq + off + 12 * o->record_index, literal, 12) &&
         !memcmp(m->pending_sound.sequence_record, literal, 12);
}
