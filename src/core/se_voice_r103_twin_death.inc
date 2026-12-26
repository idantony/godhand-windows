#include "game_actor_motion_r103_twin_death.h"
static int r103_twin_death_voice_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *move = e ? e->reaction_move : NULL;
  if (!v || !v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_program != 8 ||
      v->requested_bank < 1 || !m || !move || !move->enemy || &move->enemy->entry != e ||
      move->runtime.entry != e || move->runtime.motion != m->motion_owner ||
      move->dispatch_pc != 0x25e600 ||
      (move->pending_ai_pc != 0x25e790 && move->pending_ai_pc != 0x25ed00) || move->death_phase != 4 ||
      v->request_key != &move->reaction_sound || h(m->root.bytes + 0x424) || m->root.bytes[0x2f6])
    return 0;
  const unsigned row = gh_r103_twin_dead_bound(m->motion_owner);
  return move->pending_ai_pc == 0x25e790 ? (row == 0x338 || row == 0x340) : row >= 0x370 && row <= 0x388;
}
static int r103_twin_death_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_object_view *b = &v->r103_twin_death_resource;
  return v->registered_r103_twin_death && e && m->native_identity == m && m->ready &&
         e->handle == v->r103_twin_death_handle && gh_enemy_entry_model_has_registered_resource(m) &&
         e->resource.kind == b->kind && e->resource.bytes == b->bytes &&
         e->resource.file_extent == b->file_extent && same_finite_source(&e->resource.source, &b->source);
}
static int r103_twin_death_voice(const struct voice *v, const uint8_t *sample)
{
  if (v->requested_program != 8 || v->requested_bank != v->info.bank || v->variants != 1 ||
      (v->info.program != 8 && v->info.program != 9) ||
      (!v->registered_r103_twin_death && !r103_twin_death_voice_birth(v)) ||
      (v->registered_r103_twin_death && !r103_twin_death_voice_live(v)))
    return 0;
  const unsigned alternate = v->info.program == 9;
  const uint8_t *p = v->descriptor;
  return h(p) == (unsigned)v->info.bank && h(p + 2) == (unsigned)v->info.program &&
         w(p + 4) == (alternate ? 0x012e0008u : 0x012e0007u) && w(p + 8) == 0x25fu &&
         w(p + 12) == 0x200000u && w(p + 16) == (alternate ? 0x7d007du : 0x780078u) &&
         w(p + 20) == 0x5a0040u && w(p + 24) == 0x64ff38u && !w(p + 28) &&
         w(p + 32) == (alternate ? 0x10045u : 0x10145u) && w(p + 36) == 0x400u && w(p + 40) == 0xffffu &&
         !w(p + 44) &&
         (!sample || (w(sample) == (alternate ? 0x17120u : 0x147b0u) && w(sample + 4) == 11025u &&
                      w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
}
