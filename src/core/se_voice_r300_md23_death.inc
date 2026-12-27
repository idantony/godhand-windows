#include "game_actor_motion_r300_md2_square_death.h"
#include "game_enemy_move.h"
/* The shared MD2-named API authenticates both original R300 MD2 and
 * MD3 standing-death families. Birth remains the real synchronous call;
 * a submitted finite sound retains only its captured resource epoch. */
static int r300_md23_death_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !t || !v->source_owner || v->part_index != -1 || !(gh_r300_md2_square_death_resource(&t->b)||
        (v->registered_finite_voice&&gh_r301_em0c_jump_resource(&t->b))))
    return 0;
  /* AT6 shares the original ACC/AD4 transaction, but retains EM0C's
   * own room bank. A finite voice uses its captured epoch, not old HP. */
  const int r301=gh_r301_em0c_jump_resource(&t->b);
  const unsigned md = e->initialize.model.occurrence;
  if (md != 2 && md != 3)
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != (r301?5085312u:5366464u) ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  } else {
    if (v->direct_request) {
      if (o || !gh_enemy_r300_md2_death_sound_request(m, (const gh_motion_sound_request *)v->request_key))
        return 0;
    } else {
      const unsigned row = gh_r300_md2_square_death_row(t);
      if (!o || !gh_r300_md2_square_death_bound(t) || v->request_key != &t->pending_sound ||
          o->model != m || o->resource != e->resource.bytes ||
          o->resource_bytes != e->resource.file_extent || o->sequence_offset != t->sequence_offset ||
          o->source_bank || o->bank || o->source_program != 0xb4 || o->program != 0xb4 || o->source_flags ||
          o->variations)
        return 0;
      static const struct {
        uint16_t row;
        uint8_t index, count, literal[12];
      } records[] = {{0xacc, 0, 1, {28, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0xad4, 0, 2, {21, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0xad4, 1, 2, {42, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0x1338, 0, 2, {29, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0x1338, 1, 2, {44, 0, 180, 0, 0, 0, 0, 0, 0, 128, 0, 0}},
                     {0x1340, 0, 1, {19, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
      int found = 0;
      for (unsigned n = 0; n < sizeof(records) / sizeof(*records); n++) {
        uint32_t words[3];
        memcpy(words, records[n].literal, 12);
        if (row == records[n].row && o->record_index == records[n].index &&
            literal_pending_sound_row(t, records[n].count, records[n].index, words))
          found = 1;
      }
      if (!found)
        return 0;
    }
  }
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  if (v->direct_request) {
    int32_t bank = -1;
    if (base != 8 || v->variants != 1 || selected < 8 || selected > 9 || v->requested_bank <= 0 ||
        gh_enemy_se_resolve_002cb418(e->b.banks, w(m->root.bytes + 0x564), &bank) || bank != v->info.bank ||
        v->requested_bank != bank)
      return 0;
  } else if (base != 0xb4 || selected != 0xb4 || v->variants || v->requested_bank || v->info.bank)
    return 0;
  if (r301 && v->direct_request) {
    const unsigned alt = selected - 8u;
    const uint32_t d[12] = {((uint32_t)selected << 16) | (uint16_t)v->info.bank,
                            0x012e0006u + alt,
                            0x25fu,
                            0x200000u,
                            0x780078u,
                            0x5a0040u,
                            0,
                            0,
                            alt ? 0x10045u : 0x10145u,
                            0x400u,
                            0xffffu,
                            0};
    const uint32_t pcm[4] = {alt ? 0x129e0u : 0x10840u, 11025u, 0x5fcb80ffu, 0};
    return !memcmp(v->descriptor, d, 48) && (!sample || !memcmp(sample, pcm, 16));
  }
  static const struct {
    uint8_t md, program, descriptor[48], sample[16];
  } profiles[] = {
      {2,
       8,
       {0, 0, 0, 0, 6, 0, 46, 1, 95, 2, 0, 0, 0, 0, 32, 0, 115, 0,   115, 0, 64, 0, 90, 0,
        0, 0, 0, 0, 0, 0, 0,  0, 69, 1, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {240, 241, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {2,
       9,
       {0, 0, 0, 0, 7, 0, 46, 1, 95, 2, 0, 0, 0, 0, 32, 0, 115, 0,   115, 0, 64, 0, 90, 0,
        0, 0, 0, 0, 0, 0, 0,  0, 69, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {16, 27, 1, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {3,
       8,
       {0,  0,   0,   0, 6, 0, 46, 1, 95, 2, 0, 0, 0, 0, 32, 0, 125, 0,   125, 0, 64, 0, 90, 0,
        56, 255, 100, 0, 0, 0, 0,  0, 69, 1, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {96, 119, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {3,
       9,
       {0,  0,   0,   0, 7, 0, 46, 1, 95, 2, 0, 0, 0, 0, 32, 0, 125, 0,   125, 0, 64, 0, 90, 0,
        56, 255, 100, 0, 0, 0, 0,  0, 69, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {32, 135, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {0,
       180,
       {0,   0,   0,   0, 108, 0, 32, 4, 90, 2, 0, 0, 0, 0, 32, 0, 100, 0,   100, 0, 64, 0, 90, 0,
        128, 255, 128, 0, 0,   0, 1,  0, 5,  0, 6, 0, 1, 3, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {208, 230, 0, 0, 128, 62, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}}};
  for (unsigned n = 0; n < sizeof(profiles) / sizeof(*profiles); n++) {
    if ((profiles[n].md && md != profiles[n].md) || selected != profiles[n].program)
      continue;
    return w(v->descriptor) == (selected << 16 | (uint16_t)v->info.bank) &&
           !memcmp(v->descriptor + 4, profiles[n].descriptor + 4, 44) &&
           (!sample || !memcmp(sample, profiles[n].sample, 16));
  }
  return 0;
}
