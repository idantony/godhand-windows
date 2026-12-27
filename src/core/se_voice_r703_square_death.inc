#include "game_actor_motion_r703_square_death.h"
static int r703_square_death_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                   const uint8_t *sample)
{
  if (!v || v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned selected = (uint16_t)v->info.program;
  const int core = !v->info.bank;
  static const uint32_t local[2][11] = {
      {0x012e0008, 0x25f, 0x200000, 0x730073, 0x5a0040, 0x64ff38, 0, 0x1e0145, 0x400, 0xffff, 0},
      {0x012e0009, 0x25f, 0x200000, 0x7d007d, 0x5a0040, 0x64ff38, 0, 0x1e0045, 0x400, 0xffff, 0}};
  static const uint32_t core_b4[11] = {0x0420006c, 0x25a,   0x200000, 0x640064, 0x5a0040, 0x80ff80,
                                       0x10000,    0x60005, 0x301,    0xffff,   0};
  if (w(v->descriptor) != ((selected << 16) | (uint16_t)v->info.bank))
    return 0;
  if (core) {
    if (v->direct_request || v->requested_program != 0xb4 || selected != 0xb4 || v->variants ||
        memcmp(v->descriptor + 4, core_b4, 44) ||
        (sample &&
         (w(sample) != 0xe6d0 || w(sample + 4) != 16000 || w(sample + 8) != 0x5fc080ff || w(sample + 12))))
      return 0;
  } else if (!v->direct_request || v->requested_program != 8 || selected < 8 || selected > 9 ||
             v->variants != 1 || memcmp(v->descriptor + 4, local[selected - 8], 44) ||
             (sample && (w(sample) != (selected == 8 ? 0xf920u : 0x11f40u) || w(sample + 4) != 11025 ||
                         w(sample + 8) != 0x5fcb80ff || w(sample + 12))))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !gh_r703_square_death_row(m))
    return 0;
  if (!core) {
    int32_t bank = -1;
    return !o && !gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks, 0x21f, &bank) &&
           bank == v->requested_bank &&
           gh_enemy_r703_square_death_sound_request(model, (const gh_motion_sound_request *)v->request_key);
  }
  const unsigned row = gh_r703_square_death_row(m);
  const uint32_t literal[3] = {0x00b40000u | (row == 0x1760 ? 27u : 23u), 0, 0x8000};
  return o && o->model == model && v->request_key == &m->pending_sound && o->resource == m->b.resource &&
         o->resource_bytes == m->b.resource_bytes && o->sequence_offset == m->sequence_offset &&
         !o->source_bank && !o->bank && o->source_program == 0xb4 && o->program == 0xb4 &&
         !o->source_flags && !o->variations && !o->record_index &&
         literal_pending_sound_row_at(m, 32, 1, 0, literal);
}
