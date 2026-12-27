#include "game_actor_motion_r301_em0c_jump.h"
/*43C240/43C420 native20C: own EM70 D60 local4@4/CORE8E@5;
 *D68 COREAE@1 preserves the floor-specific normalization to local11 or local14. */
static int r301_em0c_jump_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x301 || !v->source_owner || v->direct_request ||
      v->part_index != -1)
    return 0;
  const int jump = v->requested_bank > 0 && v->info.bank == v->requested_bank &&
                   v->requested_program == 4 && v->variants == 1 &&
                   (v->info.program == 4 || v->info.program == 5);
  const int core = !v->requested_bank && !v->info.bank && v->requested_program == 0x8e &&
                   v->info.program == 0x8e && !v->variants;
  const int deck = v->requested_bank > 0 && v->info.bank == v->requested_bank &&
                   v->requested_program == 0x11 && v->info.program == 0x11 && !v->variants;
  const int landed_local =
      deck || (v->requested_bank > 0 && v->info.bank == v->requested_bank && v->requested_program == 0x14 &&
               v->variants == 1 && (v->info.program == 0x14 || v->info.program == 0x15));
  const int landed_core = !v->requested_bank && !v->info.bank && v->requested_program == 0xae &&
                          v->info.program == 0xae && !v->variants;
 const int turn=!v->requested_bank&&!v->info.bank&&v->requested_program==0x8d&&v->info.program==0x8d&&!v->variants;
 if(!jump&&!core&&!landed_local&&!landed_core&&!turn)return 0;
  if (jump || landed_local) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x20c, &bank) || bank != v->info.bank)
      return 0;
  }
  /* 213EA8's actual31-frame 1EBC has one interval21..31/10.
   * Literal sound proof is independent of the current interval value. */
  const int chase = gh_r301_em0c_jump_resource(&m->b) && m->bound && m->complete && m->sequence_valid &&
                    m->b.model == model && model->motion_owner == m && m->motion.frames == 31 &&
                    !m->start_frame_bits && m->blend_frames == 10 && model->root.bytes[0x17c3] <= 1 &&
                    m->flags == 2u * model->root.bytes[0x17c3] &&
                    gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
                    gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1ebc);
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 5085312u || !gh_r301_em0c_jump_resource(&m->b) ||
        !finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&now, &v->finite_source))
      return 0;
  } else if ((deck || turn) && (chase || gh_r301_em0c_walk_row(m) || gh_r301_em0c_creep_turn_row(m))) {
    const unsigned row = chase ? 0x1ebc : gh_r301_em0c_walk_row(m) ? 0x1ec4 : gh_r301_em0c_creep_turn_row(m);
    /* The deck maps CORE AA footsteps to EM0C program 11. The turn
   * still uses bank zero for 8D. */
    if (!o || o->model != model || o->resource != e->resource.bytes || o->resource_bytes != 5085312u ||
        o->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound ||
        o->source_flags || o->variations || o->source_bank ||
        o->source_program != (v->requested_bank ? 0xaa : 0x8d) || o->bank != (v->requested_bank ? 1 : 0) ||
        o->program != v->requested_program)
      return 0;
    static const unsigned rows[5] = {0x1ec4, 0x1eb4, 0x864, 0x85c, 0x1ebc};
    static const uint32_t records[5][4] = {{0xaa0007, 0xaa000e, 0xaa0015, 0xaa001b},
                                           {0xaa0009, 0xaa0014, 0xaa0021, 0xaa002c},
                                           {0xaa000f, 0xaa0018, 0x8d0006, 0},
                                           {0xaa0010, 0xaa001a, 0x8d0008, 0},
                                           {0xaa0005, 0xaa0011, 0xaa0014, 0x8d000a}};
    unsigned n = 0;
    while (n < 5 && row != rows[n])
      ++n;
    const unsigned count = (n < 2 || n == 4) ? 4 : 3;
    if (n == 5 || o->record_index >= count)
      return 0;
    const uint32_t literal[3] = {records[n][o->record_index], 0, 0};
    if ((literal[0] >> 16) != o->source_program ||
        !literal_pending_sound_row_at(m, (n < 2 || n == 4) ? 0x20 : 0x28, count, o->record_index, literal))
      return 0;
  } else {
    const unsigned row = gh_r301_em0c_jump_row(m), index = core ? 1 : 0;
    const int landed = landed_local || landed_core;
    if (row != (landed ? 0xd68u : 0xd60u) || !o || o->model != model || o->resource != e->resource.bytes ||
        o->resource_bytes != 5085312u || o->sequence_offset != m->sequence_offset ||
        v->request_key != &m->pending_sound || o->record_index != index || o->source_flags ||
        o->variations || o->source_bank != (jump ? 1 : 0) || o->bank != (v->requested_bank ? 1 : 0) ||
        o->source_program != (jump   ? 4
                              : core ? 0x8e
                                     : 0xae) ||
        o->program != v->requested_program)
      return 0;
    const uint32_t literal[3] = {jump ? 0x00040004u : core ? 0x008e0005u : 0x00ae0001u, 0, jump ? 1u : 0u};
    if (!literal_pending_sound_row(m, landed ? 1 : 2, index, literal))
      return 0;
  }
  if (turn) {
    const uint32_t swing[16] = {0x008d0000u, 0x020b005cu, 0x246u,      0x200000u, 0x500050u, 0x5a0040u,
                                0x800080u,   0x60000u,    0x30005u,    0x300u,    0xffffu,   0,
                                0x95340u,    16000u,      0x5fc080ffu, 0};
    return !memcmp(v->descriptor, swing, 48) && (!sample || !memcmp(sample, swing + 12, 16));
  }
  uint32_t d[12], pcm[4];
  if (deck) {
    const uint32_t local[12] = {0x00110000u | (uint16_t)v->info.bank,
                                0x0223000au,
                                0x23cu,
                                0x200000u,
                                0x005a005au,
                                0x005a0040u,
                                0x0080ff80u,
                                0x70000u,
                                0x50005u,
                                0x300u,
                                0xffffu,
                                0};
    memcpy(d, local, 48);
    pcm[0] = 0x5be0u;
    pcm[1] = 16000u;
    pcm[2] = 0x5fcb80ffu;
    pcm[3] = 0;
  } else if (jump || landed_local) {
    const unsigned alt = (unsigned)v->info.program - (jump ? 4u : 20u);
    const uint32_t local[12] = {((uint32_t)v->info.program << 16) | (uint16_t)v->info.bank,
                                (jump ? 0x022a0003u : 0x022d000cu) + alt,
                                jump ? 0x250u : 0x264u,
                                0x200000u,
                                jump ? (alt ? 0x730073u : 0x7d007du) : 0x7d007du,
                                0x5a0040u,
                                jump ? 0u : 0x64ff9cu,
                                jump ? 0x60000u : 0x50000u,
                                (jump ? 0x10185u : 0x10145u) - (alt ? 0x100u : 0),
                                0x400u,
                                0xffffu,
                                0};
    memcpy(d, local, 48);
    pcm[0] = jump ? (alt ? 0xc660u : 0xbbd0u) : (alt ? 0xab50u : 0x9ae0u);
    pcm[1] = 11025u;
    pcm[2] = 0x5fcb80ffu;
    pcm[3] = 0;
  } else {
    const uint32_t cue[2][12] = {{0x008e0000u, 0x020b005du, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u,
                                  0x00800080u, 0x60000u, 0x30005u, 0x300u, 0xffffu, 0},
                                 {0x00ae0000u, 0x021c0067u, 0x23cu, 0x100000u, 0x500050u, 0x5a0040u,
                                  0x0100ff00u, 0x30000u, 0x30005u, 0x401u, 0xffffu, 0}};
    memcpy(d, cue[landed_core ? 1 : 0], 48);
    pcm[0] = core ? 0x57420u : 0x9a790u;
    pcm[1] = core ? 16000u : 14000u;
    pcm[2] = 0x5fc080ffu;
    pcm[3] = 0;
  }
  return !memcmp(v->descriptor, d, 48) && (!sample || !memcmp(sample, pcm, 16));
}
