#include "game_actor_motion_r603_pair3e.h"
#include "game_actor_motion_r603_pair3d.h"
#include "game_actor_motion_r301_em70_dash3f.h"
#include "game_enemy_r301_em70_shot.h"
#include "game_actor_motion_r603_chase.h"
#include "se_voice_r603_pair_getup.inc"
/*Finite certificates are born only from the original pair3E SEQ literals.
 *The source handle and DAT epoch survive later rows; no tail claims a new C1.*/
static int r603_pair3e_voice_live(const gh_se_voice_engine *s, const struct voice *v)
{
  if (!v->registered_r603_pair3e || !v->registered_finite_voice || !v->finite_source_known ||
      !v->finite_source.owner || v->finite_source.kind != 0x270 || v->finite_resource_bytes != 5085312u ||
      gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, v->finite_resource,
                                      v->finite_resource_bytes))
    return 0;
  if (v->r603_pair3e_detached)
    return !v->model;
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  /* The 215C dash and the paired entrance issue the same six CORE cues.
   * Check the original owner after the actor has advanced to another row. */
  const int dash = v->registered_r603_pair3e == 3 || v->registered_r603_pair3e == 4;
  if (!e || !m || !model->work ||
      (dash ? model->work->room != 0x301 : (model->work->room != 0x603 && model->work->room != 0x301)) ||
      e->handle != v->r603_pair3e_handle || m->b.model != model || !gh_r603_attack_owner_mode(&m->b, 1) ||
      (dash && e->request.entry_number > 4) || e->resource.bytes != v->finite_resource ||
      e->resource.source.owner != v->finite_source.owner ||
      e->resource.source.owner_identity != v->finite_source.owner_identity ||
      e->resource.source.generation != v->finite_source.generation)
    return 0;
  if (!v->info.bank)
    return gh_audio_startup_ready(s->registry, 0, 0, 0);
  int32_t bank = -1;
  return gh_enemy_se_banks_uses_registry(e->b.banks, s->registry) &&
         !gh_enemy_se_resolve_002cb418(e->b.banks, w(model->root.bytes + 0x564), &bank) &&
         bank == v->info.bank;
}
static int r603_pair3e_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  if(r603_pair_getup_voice(v,o,sample))return 1;
  /* 22BCC0 issues local 22 synchronously after 26BEF0. It has no SEQ
   * record. Check the Move transaction only at birth. The pending voice
   * uses the same finite bank, DAT generation and handle as the dash. */
  if (v->direct_request) {
    if (o || !v->source_owner || v->part_index != -1 || v->variants || v->requested_bank <= 0 ||
        v->requested_bank != v->info.bank || v->requested_program != 0x22 || v->info.program != 0x22 ||
        w(v->descriptor) != (0x220000u | (uint16_t)v->info.bank))
      return 0;
    int secondary = v->registered_r603_pair3e == 4;
    if (v->registered_finite_voice) {
      if (v->registered_r603_pair3e != 3 && !secondary)
        return 0;
    } else {
      if (!gh_enemy_r301_em70_shot_sound_request(v->model, (const gh_motion_sound_request *)v->request_key))
        return 0;
      secondary = w(v->model->root.bytes + 0x564) == 0x274;
      int32_t bank = -1;
      if (gh_enemy_se_resolve_002cb418(v->model->enemy_entry->b.banks, w(v->model->root.bytes + 0x564),
                                       &bank) ||
          bank != v->info.bank)
        return 0;
    }
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned i = 4; i < 48; ++i)
      hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
    /* EM74 shares the launch operation but owns its own local bank. */
    return hash == (secondary ? UINT64_C(0x7d5b13fe77cc63c6) : UINT64_C(0xd1bf4160fd4864cc)) &&
           (!sample ||
            (!w(sample) && w(sample + 4) == 16000 && w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
  }
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank < 0 ||
      v->requested_bank != v->info.bank)
    return 0;
  const unsigned cue = (unsigned)v->info.program, requested = (unsigned)v->requested_program;
  const unsigned family = v->registered_r603_pair3e ? (v->registered_r603_pair3e > 2 ?
                            v->registered_r603_pair3e - 2u : v->registered_r603_pair3e)
                          : model && model->root.bytes && w(model->root.bytes + 0x564) == 0x274 ? 2u
                                                                                                : 1u;
  if (requested == 4 && v->info.bank) {
    if (v->variants != 2 || cue < 4 || cue > 6)
      return 0;
  } else if (v->variants || requested != cue)
    return 0;
  static const struct {
    unsigned family, cue;
    uint64_t hash;
    uint32_t offset, rate, flags;
  } profiles[] = {{1, 4, UINT64_C(0x1e5d3101b592b028), 0xb770, 11025, 0x5fcb80ff},
                  {1, 5, UINT64_C(0x94a4610390cffc77), 0xbb70, 11025, 0x5fcb80ff},
                  {1, 6, UINT64_C(0x546343d658ed7a14), 0xc6d0, 11025, 0x5fcb80ff},
                  {1, 31, UINT64_C(0x286d125ea4fff9cf), 0x33f70, 16000, 0x5fcb80ff},
                  {2, 4, UINT64_C(0x1e5d3101b592b028), 0x98d0, 11025, 0x5fcb80ff},
                  {2, 5, UINT64_C(0x94a4610390cffc77), 0x9cc0, 11025, 0x5fcb80ff},
                  {2, 6, UINT64_C(0xd25d6f9c12c8c94c), 0xa130, 11025, 0x5fcb80ff},
                  {2, 31, UINT64_C(0xe1305bbef21998fe), 0x1f7b0, 16000, 0x5fcb80ff},
                  {1, 26, UINT64_C(0xa4f94f1f379e7939), 0x235c0, 11025, 0x5fcb80ff},
                  {1, 27, UINT64_C(0x4f563b8656ffb501), 0x265b0, 11025, 0x5fcb80ff},
                  {1, 28, UINT64_C(0x206f138fa5be7f69), 0x296c0, 11025, 0x5fcb80ff},
                  {1, 29, UINT64_C(0xbfc608b736de66b1), 0x2c770, 11025, 0x5fcb80ff},
                  {2, 25, UINT64_C(0xcf4cbfa4af0db8e1), 0x18040, 11025, 0x5fcb80ff},
                  {0, 142, UINT64_C(0x7cec6230372c7280), 0x57420, 16000, 0x5fc080ff},
                  {0, 141, UINT64_C(0x9145ef4a3542c459), 0x95340, 16000, 0x5fc080ff},
                  {0, 180, UINT64_C(0x660157c4c8f01ac2), 0xe6d0, 16000, 0x5fc080ff},
                  {0, 174, UINT64_C(0xf3ace97749d8b408), 0x9a790, 14000, 0x5fc080ff},
                  {0, 175, UINT64_C(0x9a2c52240882a51f), 0x9ff70, 14000, 0x5fc080ff},
                  {0, 187, UINT64_C(0x3143a01ed35574b5), 0x9c240, 14000, 0x5fc080ff},
                  {0, 184, UINT64_C(0x0462b72c997cce10), 0x9e000, 14000, 0x5fc080ff},
                  {0, 178, UINT64_C(0x9df7c12dd1c7545c), 0x99ee0, 14000, 0x5fc080ff}};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 4; j < 48; ++j)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(1099511628211);
  unsigned profile = 0;
  for (; profile < sizeof(profiles) / sizeof(*profiles); ++profile)
    if (profiles[profile].cue == cue && profiles[profile].family == (v->info.bank ? family : 0))
      break;
  if (profile == sizeof(profiles) / sizeof(*profiles) ||
      w(v->descriptor) != (cue << 16 | (uint16_t)v->info.bank) || hash != profiles[profile].hash ||
      (sample && (w(sample) != profiles[profile].offset || w(sample + 4) != profiles[profile].rate ||
                  w(sample + 8) != profiles[profile].flags || w(sample + 12))))
    return 0;
  if (v->registered_finite_voice)
    return v->registered_r603_pair3e != 0;
  const unsigned state = model && model->root.bytes ? h(model->root.bytes + 0x2f4) : 0;
  if (state == 0x6b00 && m && o && model->root.bytes[0x2f7] == 1 &&
      gh_r301_em70_after_shot_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                         m->blend_frames, m->flags)) {
    if (!m->bound || !m->complete || !m->sequence_valid ||
        !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 0, 0, 0) ||
        v->request_key != &m->pending_sound || o->model != model || o->resource != m->b.resource ||
        o->resource_bytes != m->b.resource_bytes || o->sequence_offset != m->sequence_offset ||
        o->source_flags || o->variations || o->program != (int)requested)
      return 0;
    /* The alternate SEQ has one local voice and one to three CORE 8D cues. */
    static const uint8_t frames[5][3] = {{8, 13, 22}, {8, 24, 0}, {17, 0, 0}, {12, 0, 0}, {7, 15, 26}};
    static const unsigned counts[5] = {4, 3, 2, 2, 4};
    const unsigned dep = w(model->root.bytes + 0x564) - 0x270, i = o->record_index;
    if (dep >= 5 || i >= counts[dep])
      return 0;
    const unsigned local = i + 1 == counts[dep], program = local ? (dep == 4 ? 25u : 26u + dep) : 0x8du;
    const uint32_t row[3] = {(program << 16) | (local ? 1u : frames[dep][i]), 0, local};
    return requested == program && o->source_program == (int)program && o->source_bank == (int)local &&
           o->bank == (int)local && !!v->info.bank == local &&
           literal_pending_sound_row_at(m, 0x20, counts[dep], i, row);
  }
  const int dash = state == 0x3f00 && m && model->work && model->work->room == 0x301;
  const unsigned row = dash              ? gh_r301_em70_dash3f_row(m)
                       : state == 0x3d00 ? gh_r603_pair3d_row(m)
                       : state == 0x3e00 ? gh_r603_pair3e_row(m)
                       : state == 0x700  ? gh_r603_chase_row(m)
                                         : 0;
  if (!o || !row || !model || !model->enemy_entry || !m->bound || !m->complete || !m->sequence_valid ||
      (dash
           ? (row != 0x215c || model->root.bytes[0x2f6] > 1 || model->root.bytes[0x2f7] ||
              !h(model->root.bytes + 0x54a) || (h(model->root.bytes + 0x54a) & 0x8000u) || v->info.bank ||
              o->bank || o->source_bank)
           : (!gh_r603_pair3e_resource(&m->b) || (state != 0x3d00 && state != 0x3e00 && state != 0x700))) ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != m->b.resource ||
      o->resource_bytes != m->b.resource_bytes || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->program != (int)requested)
    return 0;
  if (state == 0x700) {
    static const uint32_t chase[2][3] = {{0x00ae0015, 0, 0}, {0x008e0007, 0, 0}};
    const unsigned i = o->record_index;
    if (row != 0xd08 || i >= 2 || o->source_bank || o->bank || v->requested_bank || v->info.bank ||
        !literal_pending_sound_row_at(m, 0x20, 2, i, chase[i]) ||
        o->source_program != (int)(chase[i][0] >> 16))
      return 0;
    return i ? requested == 0x8e : gh_actor_sequence_core_footstep_base(o) == (int)requested;
  }
  static const uint32_t entry[6][3] = {{0x008e0006, 0, 0}, {0x008d000b, 0, 0}, {0x008d0010, 0, 0},
                                       {0x008d0015, 0, 0}, {0x008d001a, 0, 0}, {0x00ae001f, 0, 0x00008000}};
  static const uint32_t second[2][3] = {{0x008e000e, 0, 0}, {0x0004000e, 0, 1}};
  static const uint32_t exit[2][3] = {{0x00b4000f, 0, 0}, {0x001f0002, 0, 1}};
  /*3D's main row2164 differs from3E216C by exactly one authored frame.
  *The two10/18-frame main holds each contain their own local1F literal.*/
  static const uint32_t main_second[2][3] = {{0x008e000f, 0, 0}, {0x0004000f, 0, 1}};
  static const uint32_t main_hold2[3] = {0x001f0002, 0, 1};
  static const uint32_t main_hold3[3] = {0x001f0003, 0, 1};
  const unsigned count = row == 0x215c                                     ? 6
                         : row == 0x216c || row == 0x2164 || row == 0x2184 ? 2
                         : row == 0x218c || row == 0x2174                  ? 1
                                                                           : 0,
                 i = o->record_index;
  if (!count || i >= count)
    return 0;
  const uint32_t *a = row == 0x215c   ? entry[i]
                      : row == 0x216c ? second[i]
                      : row == 0x2164 ? main_second[i]
                      : row == 0x218c ? main_hold2
                      : row == 0x2174 ? main_hold3
                                      : exit[i];
  if (!literal_pending_sound_row_at(m, 0x20, count, i, a) || o->source_program != (int)(a[0] >> 16) ||
      o->source_bank != (int)(a[2] & 255))
    return 0;
  if (a[2] & 255)
    return o->bank == 1 && requested == (a[0] >> 16);
  if (o->bank || v->info.bank)
    return 0;
  return o->source_program == 0xae ? gh_actor_sequence_core_footstep_base(o) == (int)requested
                                   : requested == (a[0] >> 16);
}
