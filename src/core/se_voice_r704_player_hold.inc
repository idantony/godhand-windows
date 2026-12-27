#include "game_enemy_r704.h"
#include "game_enemy_r602_hold.h"
/*121798 PL00 uses EM65's39EC/39F4, while retaining its own real MD.
 *The issuer and every later voice hold a separate immutable lender epoch. */
static int r704_player_hold_parameters(const struct voice *v, const uint8_t *sample)
{
  if(r200_player15_voice_parameters(v,sample))return 1;
  /* The borrowed PL1D clip also issues the existing CORE 50 and 121. */
  if (v && !v->requested_bank && (v->requested_program == 0x50 || v->requested_program == 0x121) &&
      v->model && v->model->work && v->model->work->room == 0x602)
    return r804_hold54_parameters(v, sample);
  if (!v || !v->model || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank)
    return 0;
  static const struct {
    unsigned requested, bank, base, variants;
  } bases[] = {{0x4B, 0, 75, 0},  {0x57, 0, 87, 0},  {0x54, 0, 84, 0},   {0x4E, 0, 78, 0},
               {0x10B, 3, 67, 0}, {0x1A, 0, 26, 0},  {0x25, 0, 37, 0},   {0x29, 0, 41, 0},
               {0x3C, 0, 60, 0},  {0x46, 0, 70, 1},  {0x48, 0, 72, 1},   {0x4A, 0, 74, 0},
               {0x4C, 0, 76, 1},  {0x52, 0, 82, 1},  {0x55, 0, 85, 1},   {0xB4, 0, 180, 0},
               {0xCA, 3, 2, 0},   {0xCF, 3, 7, 0},   {0xD7, 3, 15, 2},   {0xE2, 3, 26, 0},
               {0xE3, 3, 27, 0},  {0x109, 3, 65, 1}, {0x11C, 0, 284, 0}, {0x123, 0, 291, 0}};
  int base_ok = 0;
  for (unsigned i = 0; i < sizeof(bases) / sizeof(*bases); i++)
    if ((unsigned)v->requested_program == bases[i].requested && (unsigned)v->info.bank == bases[i].bank &&
        v->variants == bases[i].variants && (unsigned)v->info.program >= bases[i].base &&
        (unsigned)v->info.program <= bases[i].base + bases[i].variants)
      base_ok = 1;
  if (!base_ok)
    return 0;
  static const struct {
    unsigned bank, program;
    uint32_t descriptor[12], sample[4];
  } rows[] = {{0,
               75,
               {0x4B0000u, 0x21C0034u, 0x41u, 0x200000u, 0x3C003Cu, 0x5A0040u, 0x100FF00u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9FF70u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               87,
               {0x570000u, 0x21C003Eu, 0x41u, 0x200000u, 0x500050u, 0x5A0040u, 0x100FF00u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9C240u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               84,
               {0x540000u, 0x21C003Bu, 0x41u, 0x200000u, 0x3C003Cu, 0x5A0040u, 0x100FF00u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9E000u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               78,
               {0x4E0000u, 0x21C0037u, 0x41u, 0x200000u, 0x5A005Au, 0x5A0040u, 0x100FF00u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x99EE0u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {3,
               67,
               {0x430003u, 0x21C0024u, 0x41u, 0x210000u, 0x460046u, 0x5A0040u, 0x100FF00u, 0xFF0000u, 0x5u,
                0x0u, 0xFFFFu, 0x0u},
               {0x1B2A0u, 0x36B0u, 0x5FCB80FFu, 0x0u}},
              {0,
               26,
               {0x1A0000u, 0x20B0013u, 0x46u, 0x210000u, 0x730073u, 0x5A0040u, 0x800080u, 0xFF0000u, 0x4u,
                0x0u, 0xFFFFu, 0x0u},
               {0xA7DC0u, 0x4650u, 0x5FC080FFu, 0x0u}},
              {0,
               37,
               {0x250000u, 0x20B001Cu, 0x46u, 0x110000u, 0x5A005Au, 0x5A0040u, 0x80FF80u, 0xFF0000u, 0x5u,
                0x300u, 0xFFFFu, 0x0u},
               {0x57420u, 0x3E80u, 0x5FC080FFu, 0x0u}},
              {0,
               41,
               {0x290000u, 0x20B001Eu, 0x46u, 0x100000u, 0x500050u, 0x5A0040u, 0x800080u, 0x10000u, 0x5u,
                0x300u, 0xFFFFu, 0x0u},
               {0x95340u, 0x3E80u, 0x5FC080FFu, 0x0u}},
              {0,
               60,
               {0x3C0000u, 0x1140028u, 0x25Au, 0x230000u, 0x640064u, 0x5A0040u, 0x800080u, 0xFF0000u, 0x4u,
                0x0u, 0xFFFFu, 0x0u},
               {0x1AAB0u, 0x5622u, 0x5FC080FFu, 0x0u}},
              {0,
               70,
               {0x460000u, 0x21C002Fu, 0x41u, 0x200000u, 0x190019u, 0x5A0040u, 0x100FF00u, 0x0u, 0x105u,
                0x400u, 0xFFFFu, 0x0u},
               {0x89480u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               71,
               {0x470000u, 0x21C0030u, 0x41u, 0x200000u, 0x190019u, 0x5A0040u, 0x100FF00u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x89AF0u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               72,
               {0x480000u, 0x21C0031u, 0x41u, 0x200000u, 0x2D002Du, 0x5A0040u, 0x100FF00u, 0x0u, 0x105u,
                0x400u, 0xFFFFu, 0x0u},
               {0x89DF0u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               73,
               {0x490000u, 0x21C0032u, 0x41u, 0x200000u, 0x2D002Du, 0x5A0040u, 0x100FF00u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x89DF0u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               74,
               {0x4A0000u, 0x21C0033u, 0x41u, 0x200000u, 0x500050u, 0x5A0040u, 0x100FF00u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9A790u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               76,
               {0x4C0000u, 0x21C0035u, 0x41u, 0x200000u, 0x280028u, 0x5A0040u, 0x100FF00u, 0x0u, 0x105u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9CF00u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               77,
               {0x4D0000u, 0x21C0036u, 0x41u, 0x200000u, 0x280028u, 0x5A0040u, 0x100FF00u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9CF00u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               82,
               {0x520000u, 0x21C0039u, 0x41u, 0x200000u, 0x320032u, 0x5A0040u, 0x100FF00u, 0x0u, 0x105u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9D3F0u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               83,
               {0x530000u, 0x21C003Au, 0x41u, 0x200000u, 0x320032u, 0x5A0040u, 0x100FF00u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9D9A0u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               85,
               {0x550000u, 0x21C003Cu, 0x41u, 0x200000u, 0x320032u, 0x5A0040u, 0x1EFFE2u, 0x0u, 0x105u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9B9B0u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               86,
               {0x560000u, 0x21C003Du, 0x41u, 0x200000u, 0x320032u, 0x5A0040u, 0x1EFFE2u, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x9B9B0u, 0x36B0u, 0x5FC080FFu, 0x0u}},
              {0,
               180,
               {0xB40000u, 0x420006Cu, 0x25Au, 0x200000u, 0x640064u, 0x5A0040u, 0x80FF80u, 0x10000u,
                0x60005u, 0x301u, 0xFFFFu, 0x0u},
               {0xE6D0u, 0x3E80u, 0x5FC080FFu, 0x0u}},
              {3,
               2,
               {0x20003u, 0xF0002u, 0x50u, 0x210000u, 0x7F007Fu, 0x5A0040u, 0x0u, 0xFF0000u, 0x5u, 0x0u,
                0xFFFFu, 0x0u},
               {0x2EC0u, 0x2B11u, 0x5FCB80FFu, 0x0u}},
              {3,
               7,
               {0x70003u, 0xF0007u, 0x55u, 0x210000u, 0x7F007Fu, 0x5A0040u, 0x0u, 0xFF0000u, 0x5u, 0x0u,
                0xFFFFu, 0x0u},
               {0xD370u, 0x2B11u, 0x5FCB80FFu, 0x0u}},
              {3,
               15,
               {0xF0003u, 0xF000Eu, 0x55u, 0x210000u, 0x7F007Fu, 0x5A0040u, 0x0u, 0xFF0000u, 0x205u, 0x0u,
                0xFFFFu, 0x0u},
               {0xF4F0u, 0x2B11u, 0x5FCB80FFu, 0x0u}},
              {3,
               16,
               {0x100003u, 0xF000Fu, 0x55u, 0x210000u, 0x7F007Fu, 0x5A0040u, 0x0u, 0xFF0000u, 0x5u, 0x0u,
                0xFFFFu, 0x0u},
               {0x103B0u, 0x2B11u, 0x5FCB80FFu, 0x0u}},
              {3,
               17,
               {0x110003u, 0xF0010u, 0x55u, 0x210000u, 0x7F007Fu, 0x5A0040u, 0x0u, 0xFF0000u, 0x5u, 0x0u,
                0xFFFFu, 0x0u},
               {0x11900u, 0x2B11u, 0x5FCB80FFu, 0x0u}},
              {3,
               26,
               {0x1A0003u, 0xF0017u, 0x50u, 0x210000u, 0x7F007Fu, 0x5A0040u, 0x0u, 0xFF0000u, 0x5u, 0x0u,
                0xFFFFu, 0x0u},
               {0x12C80u, 0x2B11u, 0x5FCB80FFu, 0x0u}},
              {3,
               27,
               {0x1B0003u, 0xF0018u, 0x50u, 0x210000u, 0x7F007Fu, 0x5A0040u, 0x0u, 0xFF0000u, 0x5u, 0x0u,
                0xFFFFu, 0x0u},
               {0x13DA0u, 0x2B11u, 0x5FCB80FFu, 0x0u}},
              {3,
               65,
               {0x410003u, 0x21C0022u, 0x41u, 0x210000u, 0x190019u, 0x5A0040u, 0x100FF00u, 0xFF0000u,
                0x105u, 0x0u, 0xFFFFu, 0x0u},
               {0x1AD10u, 0x36B0u, 0x5FCB80FFu, 0x0u}},
              {3,
               66,
               {0x420003u, 0x21C0023u, 0x41u, 0x210000u, 0x280028u, 0x5A0040u, 0x100FF00u, 0xFF0000u, 0x5u,
                0x0u, 0xFFFFu, 0x0u},
               {0x1A8A0u, 0x36B0u, 0x5FCB80FFu, 0x0u}},
              {0,
               284,
               {0x11C0000u, 0x100008Eu, 0x264u, 0x220000u, 0x6E006Eu, 0x5A0040u, 0x0u, 0x0u, 0x60005u, 0x0u,
                0xFFFFu, 0x0u},
               {0xCDE10u, 0x3E80u, 0x5FC080FFu, 0x0u}},
              {0,
               291,
               {0x1230000u, 0x1000095u, 0x64u, 0x230000u, 0x780078u, 0x5A0040u, 0x80FF80u, 0xFF0000u,
                0x60005u, 0x0u, 0xFFFFu, 0x0u},
               {0x35460u, 0x4650u, 0x5FC080FFu, 0x0u}}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if ((unsigned)v->info.bank == rows[i].bank && (unsigned)v->info.program == rows[i].program &&
        !memcmp(v->descriptor, rows[i].descriptor, 48) && (!sample || !memcmp(sample, rows[i].sample, 16)))
      return 1;
  return 0;
}
static int r704_player_hold_sound_live(const struct voice *v, const uint8_t *data, size_t bytes)
{
  const gh_enemy_entry *e = v->r704_player_hold_entry;
  const gh_actor_model *model = v->model;
  void *registered = NULL;
  if (!e || !v->r704_player_hold_pools || !v->r704_player_hold_handle || !model ||
      gh_room_object_lookup(v->r704_player_hold_pools, v->r704_player_hold_handle, GH_ROOM_OBJECT_ENEMY, e,
                            &registered) ||
      registered != &e->object)
    return 0;
  return e->handle == v->r704_player_hold_handle && e->b.pools == v->r704_player_hold_pools &&
         (gh_em65_lender(e, model->work)||gh_r200_em1a_pair_lender(&e->initialize.model.model)||
          gh_r602_em64_hold_lender(e,model->work)) && model->native_identity == model && model->ready &&
         model->parts_ready && model->root.bytes == v->r704_player_hold_root &&
         model->root.size >= GH_TITLE_PLAYER_BYTES && model->root.original_vtable214 == 0x41d220 &&
         w(model->root.bytes + 0x214) == 0x41d220 && (w(model->root.bytes + 0x2fc) >> 16) == 0x100 &&
         data == e->resource.bytes && bytes == e->resource.file_extent && v->finite_source_known &&
         same_finite_source(&v->finite_source, &e->resource.source) &&
         !gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, data, bytes);
}
static const gh_enemy_entry *r704_player_hold_sound_birth(const struct voice *v,
                                                          const gh_sequence_sound_proof *o)
{
  const gh_enemy_entry*r200=r200_player15_voice_birth(v,o);if(r200)return r200;
  if (o && v && v->model && gh_r602_em64_player1d_row(v->model->motion_owner)) {
    const gh_actor_model *pl = v->model;
    const gh_actor_motion *held = pl->motion_owner;
    const gh_enemy_entry *lender = held->b.borrowed_resource_entry;
    const unsigned idx = o->record_index;
    static const uint32_t records[9] = {0x00cf0002, 0x00250001, 0x00d00020, 0x00d70053, 0x011c005d,
                                        0x0123005d, 0x0050008a, 0x01230001, 0x01210001};
    if (idx >= 9 || !lender || held->b.model != pl || pl->enemy_entry || pl->native_identity != pl ||
        !pl->ready || !pl->parts_ready || pl->root.size < GH_TITLE_PLAYER_BYTES ||
        pl->root.original_vtable214 != 0x41d220 || w(pl->root.bytes + 0x214) != 0x41d220 ||
        h(pl->root.bytes + 0x2fe) != 0x100 || v->request_key != &held->pending_sound ||
        !r704_player_hold_parameters(v, NULL) || o->source_bank || o->source_flags || o->variations ||
        o->bank || o->model != pl || o->resource != lender->resource.bytes ||
        o->resource_bytes != lender->resource.file_extent || o->sequence_offset != held->sequence_offset ||
        o->source_program != (records[idx] >> 16) || o->program != v->requested_program ||
        o->source_program != v->requested_program)
      return NULL;
    const uint32_t record[3] = {records[idx], 0, 0};
    return !memcmp(held->pending_sound.sequence_record, record, 12) ? lender : NULL;
  }
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->b.borrowed_resource_entry : NULL;
  void *registered = NULL;
  if (!o || !e || !m->b.borrowed_resource_pools || !m->b.borrowed_resource_handle ||
      gh_room_object_lookup(m->b.borrowed_resource_pools, m->b.borrowed_resource_handle,
                            GH_ROOM_OBJECT_ENEMY, e, &registered) ||
      registered != &e->object || !r704_player_hold_parameters(v, NULL) ||
      !gh_em65_lender(e, model->work) || model->enemy_entry || model->native_identity != model ||
      !model->ready || !model->parts_ready || model->root.size < GH_TITLE_PLAYER_BYTES ||
      model->root.original_vtable214 != 0x41d220 || w(model->root.bytes + 0x214) != 0x41d220 ||
      (w(model->root.bytes + 0x2fc) >> 16) != 0x100 || m->b.model != model || m->b.work != model->work ||
      m->b.borrowed_resource_owner != &e->initialize.model.model ||
      m->b.borrowed_resource_handle != e->handle || m->b.borrowed_resource_pools != e->b.pools ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.size)
    return NULL;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned phase = p[0x2f6], row = phase == 1 ? 0x39ec : phase == 3 ? 0x39f4 : 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  if (!row || h(p + 0x2f4) != 0x1f01 || p[0x2f7] || h(p + 0x424) || !m->bound || !m->complete ||
      !m->sequence_valid || m->start_frame_bits || m->blend_frames || m->flags ||
      m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4) || !c->complete ||
      !c->release_previous || c->model != model || c->work != model->work || c->resource != r ||
      c->resource_bytes != e->resource.size || c->motion_offset != m->motion.offset ||
      c->candidate_offset != m->sequence_offset || c->start_frame_bits || c->blend_frames || c->flags ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->source_bank || o->bank || o->program != v->requested_program)
    return NULL;
  static const struct {
    unsigned row, index;
    uint8_t literal[12];
  } records[] = {{0x39EC, 0, {3, 0, 207, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39EC, 1, {92, 0, 215, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39EC, 2, {107, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39EC, 3, {107, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39EC, 4, {125, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39F4, 0, {3, 0, 41, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39F4, 1, {18, 0, 227, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39F4, 2, {46, 0, 226, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39F4, 3, {71, 0, 37, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39F4, 4, {73, 0, 202, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39F4, 5, {87, 0, 74, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39F4, 6, {96, 0, 70, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39F4, 7, {22, 0, 60, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39F4, 8, {50, 0, 26, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
  const uint8_t *cue = m->pending_sound.sequence_record;
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if (records[i].row == row && records[i].index == o->record_index &&
        !memcmp(cue, records[i].literal, 12) && o->source_program == h(cue + 2))
      return e;
  return NULL;
}
static int r704_player_hold_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  if (!r704_player_hold_parameters(v, sample))
    return 0;
  return v->registered_finite_voice ? v->r704_player_hold_entry != NULL
                                    : r704_player_hold_sound_birth(v, o) != NULL;
}
