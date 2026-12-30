/* 437150's real20D group shares21CD78, with EM1E's own MD4 SEQs. */
#include "game_actor_motion_r702_native.h"
static int r702_em01_family_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || e->request.dependency_kind != 0x201 || !gh_r702_native_binding(&m->b) ||
      model != m->b.model || !v->source_owner || v->direct_request || v->part_index != -1)
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int core = v->requested_bank == 0;
  if (core ? (v->requested_bank || v->info.bank || v->variants || selected != base)
           : (v->requested_bank < 1 || v->requested_bank != v->info.bank ||
              ((base == 0 || base == 4 || base == 6) ? (v->variants != 1 || selected < base || selected > base + 1)
                                        : (v->variants || selected != base))))
    return 0;
  static const struct {
    uint8_t core;
    uint16_t program;
    uint64_t hash;
    uint32_t pcm[4];
  } descriptors[] = {{0, 0, UINT64_C(0x0bd908adf639f13b), {0xbd70u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {0, 1, UINT64_C(0x2145b33c636be09d), {0xc550u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {0, 11, UINT64_C(0x2b55e3d9a75121e7), {0x15470u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {1, 29, UINT64_C(0x45fd818a6e522fe7), {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {0, 7, UINT64_C(0xb69185de3b3a12f2), {0xaba0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {1, 131, UINT64_C(0xd8fd14e204d133ee), {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {1, 132, UINT64_C(0x6a25ddc44c6fedbf), {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {1, 133, UINT64_C(0x124af32ff85d6b41), {0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {1, 135, UINT64_C(0x0c35c7af4193d21a), {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {1, 141, UINT64_C(0x9145ef4a3542c459), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {1, 143, UINT64_C(0x5c7ef7dd2ec4953e), {0x92400u, 0x4650u, 0x5fc080ffu, 0x0u}},
                     {1, 273, UINT64_C(0xad24bc1f0b0587de), {0x4e6a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {1, 275, UINT64_C(0x067429866ba7068d), {0x51310u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {0, 4, UINT64_C(0x6721afa6ac569588), {0x8e00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {0, 5, UINT64_C(0xc09ad9d2543ad848), {0x9570u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {0, 6, UINT64_C(0xf6fca9e769c12182), {0x9db0u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  unsigned which = 0;
  for (; which < sizeof(descriptors) / sizeof(*descriptors); which++)
    if (descriptors[which].program == selected && descriptors[which].core == core)
      break;
  const uint8_t *d = v->descriptor;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(0x100000001b3);
  if (which == sizeof(descriptors) / sizeof(*descriptors) ||
      w(d) != (selected << 16 | (uint16_t)v->info.bank) || hash != descriptors[which].hash ||
      (sample && memcmp(sample, descriptors[which].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned state = h(p + 0x2f4);
  const int combo = state == 0x1600;
  const int long_grab=state==0x4e00&&p[0x2f6]<=7;
  const int plain=gh_r702_plain_binding(&m->b)&&!p[0x2f7]&&
    (long_grab||((state==0x1500||state==0x4b00||state==0x1600)&&p[0x2f6]==1));
  const int armed =
      gh_r702_armed_binding(&m->b) && !p[0x2f7] &&
      ((combo && (p[0x2f6] == 3 || p[0x2f6] == 5 || p[0x2f6] == 7)) || (state == 0x4700 && p[0x2f6] == 1));
  const unsigned blend=long_grab?(p[0x2f6]<4?0:3):plain?10:combo? (p[0x2f6] == 3 ? 5 : 2) : 3;

  if (!o || (!plain && !armed) || p[0x17c3] > 1 || h(p + 0x424) || v->request_key != &m->pending_sound ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->flags!=(long_grab?0:2u*p[0x17c3]) ||
      m->blend_frames != blend || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->bank != (core ? 0 : 1) || o->program != v->requested_program)
    return 0;
  if (!issued_melee_cue(m, o, base, core ? 0 : 1))
    return 0;
  const size_t clip = m->motion.offset, seq = m->sequence_offset;
  if (plain && state == 0x4b00)
    return clip == w(r + 0x7cc) && (seq == w(r + 0x7d0) || seq == w(r + 0x7d4));
  if (armed && state == 0x4700)
    return gh_r702_pair(&m->b, clip, seq, 0x474) || gh_r702_pair(&m->b, clip, seq, 0x4a4);
  return gh_r702_native_parameters(&m->b, clip, seq, 0, blend, m->flags);
}
