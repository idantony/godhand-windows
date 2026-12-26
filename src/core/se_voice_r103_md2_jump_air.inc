/* 254958 after genuine19/3 Square: EM0A SoundNo0 chooses0/1/2 once.
 * Birth requires the active callback. A finite PCM retains its issued
 * EMS handle/resource epoch after the airborne/floor motion has advanced. */
#include "game_enemy_md2_take.h"
static int r103_md2_jump_voice_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  if (!v || !v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_program || !m || !m->enemy_entry || !m->motion_owner || !m->work ||
      m->work->room != 0x103)
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_enemy202_move *move = e->reaction_move;
  const uint8_t *p = m->root.bytes;
  const gh_actor_motion *clip = m->motion_owner;
  return p && m->root.size >= 0x17d0 && move && move->enemy && &move->enemy->entry == e &&
         move->runtime.motion == clip && move->runtime.entry == e && move->pending_ai_pc == 0x254450 &&
         move->state1_phase == 10 && v->request_key == &move->reaction_sound &&
         gh_enemy_r103_md2_jump_square(move->enemy, move->player, 1) && w(p + 0x2f4) == 0x01000801u &&
         !h(p + 0x424) && clip->bound && clip->complete && clip->sequence_valid &&
         clip->motion.offset == w(e->resource.bytes + 0xa68) &&
         clip->sequence_offset == w(e->resource.bytes + 0xa6c) && clip->blend_frames == 3 &&
         gh_actor_motion_matches_enemy_call(e, clip, 2, 1, 0) && clip->flags == 2u * p[0x17c3];
}
static int r103_md2_jump_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_object_view *b = &v->r103_md2_jump_resource;
  return v->registered_r103_md2_jump_air && e && m->native_identity == m && m->ready &&
         e->handle == v->r103_md2_jump_handle && gh_enemy_entry_model_has_registered_resource(m) &&
         e->resource.kind == b->kind && e->resource.bytes == b->bytes &&
         e->resource.file_extent == b->file_extent && same_finite_source(&e->resource.source, &b->source);
}
static int r103_md2_jump_voice(const struct voice *v, const uint8_t *sample)
{
  if (v->requested_program || v->requested_bank != v->info.bank || v->info.program < 0 ||
      v->info.program > 2 || v->variants != 2 ||
      (!v->registered_r103_md2_jump_air && !r103_md2_jump_voice_birth(v)) ||
      (v->registered_r103_md2_jump_air && !r103_md2_jump_voice_live(v)))
    return 0;
  const unsigned pick = (unsigned)v->info.program;
  const uint8_t *p = v->descriptor;
  static const uint32_t authored[3][11] = {
      {0x02280000u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0, 0x10000u, 0x10245u, 0x400u, 0xffffu, 0},
      {0x02280001u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0, 0x10000u, 0x10045u, 0x400u, 0xffffu, 0},
      {0x02280002u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0, 0x10000u, 0x10045u, 0x400u, 0xffffu, 0}};
  static const uint32_t offsets[3] = {0xdca0u, 0xe580u, 0xf040u};
  return h(p) == (uint16_t)v->info.bank && h(p + 2) == pick && !memcmp(p + 4, authored[pick], 44) &&
         (!sample || (w(sample) == offsets[pick] && w(sample + 4) == 11025u &&
                      w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
}
