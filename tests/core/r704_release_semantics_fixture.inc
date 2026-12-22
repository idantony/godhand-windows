#include "game_actor_motion_call.h"
#include "game_actor_motion_ik.h"
#include "game_effect_r704_attack.h"
/* Pure receipt probes on actual registered R704/DAT, not animated Move/PCM.
 * The original ELF t1 writers and C caller APIs independently pin inversion. */
static void verify_r704_release_semantics(gh_enemy_actor *a, const uint8_t *elf, size_t elf_bytes)
{
  C(a && elf);
  gh_enemy_entry *e = &a->entry;
  gh_actor_model *model = &e->initialize.model.model;
  gh_actor_motion *m = &a->motion.motion;
  const gh_actor_motion saved = *m;
  const uint8_t *r = e->resource.bytes;
  const size_t n = e->resource.file_extent;
  uint8_t *p = e->object.view.bytes;
  static const uint32_t pcs[] = {0x25402c, 0x25f074, 0x214bdc, 0x2146c4, 0x23c348,
                                 0x247bb4, 0x247de4, 0x247eec, 0x2480e0, 0x229da8,
                                 0x229e78, 0x229ff8, 0x22a0d0, 0x22a150, 0x22a1f0};
  for (unsigned i = 0; i < sizeof(pcs) / sizeof(*pcs); i++) {
    const size_t off = pcs[i] - 0xff000u;
    C(off <= elf_bytes && elf_bytes - off >= 4 && word(elf + off) == 0x482du);
  }
  const uint32_t state = word(p + 0x2f4), previous_hp = word(p + 0x17ac), power = word(p + 0x17b4);
 const uint32_t behavior=word(p+0x16d0),status=word(p+0x16d4);
 const uint32_t item=word(p+0x560);
  const uint16_t hp = (uint16_t)(p[0x54a] | (unsigned)p[0x54b] << 8);
  const uint8_t mirror = p[0x17c3], mark = p[0x410];
  uint8_t pending[14];
  memcpy(pending, p + 0x3ae, sizeof(pending));
  const gh_enemy202_move *previous = e->reaction_move;
  const gh_object_source_witness source = e->resource.source;
  const gh_motion_ik_globals *blend = model->blend_globals;
  gh_motion_ik_globals ik = {0};
  C(!gh_motion_ik_globals_from_elf(&ik, elf, elf_bytes));
  model->blend_globals = &ik;
  m->b.ik_globals = &ik;
  gh_enemy202_move *s = calloc(1, sizeof(*s));
  C(s);
  s->enemy = a;
  s->runtime.entry = e;
  s->runtime.motion = m;
  s->runtime.timers = &a->timers;
  p[0x17c3] = 0;
  p[0x54a] = p[0x54b] = 0;
  put(p + 0x17ac, 1);
  put(p + 0x17b4, 12);
  put(p + 0x16d0, 0x24000002u);
  put(p + 0x16d4, 0x20001000u);
  put(p + 0x2f4, 0x701);
  C(!gh_motion_open_mtb3(r, n, word(r + 0x3818), &m->motion));
  m->sequence_offset = word(r + 0x381c);
  m->bound = m->complete = m->sequence_valid = 1;
  m->flags = 0;
  m->start_frame_bits = 0;
  m->blend_frames = 5;
  m->original_call = (gh_actor_motion_invocation){.model = model,
                                                  .work = e->b.work,
                                                  .resource = r,
                                                  .resource_bytes = n,
                                                  .motion_offset = m->motion.offset,
                                                  .candidate_offset = m->sequence_offset,
                                                  .blend_frames = 5,
                                                  .complete = 1,
                                                  .release_previous = 1};
  e->reaction_move = s;
  s->pending_ai_pc = 0x253de8;
  s->state1_phase = 9;
  s->reaction_sound = (gh_motion_sound_request){.model = model, .actor = &e->object.view, .bank = 1};
  C(gh_enemy_r704_knockdown_sound_request(model, &s->reaction_sound));
  m->original_call.release_previous = 0;
  C(!gh_enemy_r704_knockdown_sound_request(model, &s->reaction_sound));
  m->original_call.release_previous = 1;
  put(p + 0x2f4, 0x102);
  s->pending_ai_pc = 0x25ed00;
  s->death_phase = 4;
  s->reaction_sound.program = 8;
  C(gh_enemy_r704_death_sound_request(model, &s->reaction_sound));
  m->original_call.release_previous = 0;
  C(!gh_enemy_r704_death_sound_request(model, &s->reaction_sound));
  m->original_call.release_previous = 1;
  e->resource.source.generation++;
  C(!gh_enemy_r704_death_sound_request(model, &s->reaction_sound));
  e->resource.source = source;
  /* Exact retained currency cursor chosen at2925EC; this is not a new draw. */
  put(p + 0x2f4, 0x50202u);
  put(p + 0x560, 0xffffu);
  put(p + 0x16d4, 0x20001002u);
  s->stage = 8;
  s->dispatch_pc = 0x25e600;
  s->pending_ai_pc = 0x25f1f0;
  s->death_fade_phase = 7;
  s->death_item = 0x3c4;
  C(gh_enemy202_move_has_selected_currency_drop(s, a, 0x3c4));
  C(!gh_enemy202_move_has_selected_currency_drop(s, a, 0x3c3));
  s->death_drop.selected_kind = 0x3c3;
  C(!gh_enemy202_move_has_selected_currency_drop(s, a, 0x3c4));
  s->death_drop.selected_kind = 0;
  s->death_fade_phase = 6;
  C(!gh_enemy202_move_has_selected_currency_drop(s, a, 0x3c4));
  s->death_fade_phase = 7;
  m->original_call.release_previous = 0;
  C(!gh_enemy202_move_has_selected_currency_drop(s, a, 0x3c4));
  m->original_call.release_previous = 1;
  e->resource.source.generation++;
  C(!gh_enemy202_move_has_selected_currency_drop(s, a, 0x3c4));
  e->resource.source = source;
  C(gh_enemy202_move_has_selected_currency_drop(s, a, 0x3c4));
  m->original_call = (gh_actor_motion_invocation){0};
  gh_actor_motion_call call = {.current = m,
                               .next = m->b,
                               .motion_offset = word(r + 0x3818),
                               .candidate_offset = word(r + 0x381c),
                               .blend_frames = 5,
                               .release_previous = 1,
                               .active = 1};
  C(gh_actor_motion_matches_pending_enemy_call(e, &call, m, 0x3818, 0x381c, 0, 5, 0, 1));
  call.release_previous = 0;
  C(!gh_actor_motion_matches_pending_enemy_call(e, &call, m, 0x3818, 0x381c, 0, 5, 0, 1));
  /* Exact literalBD18 birth from real38B4 requires the released C1. */
  put(p + 0x2f4, 0x19a00);
  C(!gh_motion_open_mtb3(r, n, word(r + 0x38b0), &m->motion));
  m->sequence_offset = word(r + 0x38b4);
  m->blend_frames = 0;
  m->original_call = (gh_actor_motion_invocation){.model = model,
                                                  .work = e->b.work,
                                                  .resource = r,
                                                  .resource_bytes = n,
                                                  .motion_offset = m->motion.offset,
                                                  .candidate_offset = m->sequence_offset,
                                                  .complete = 1,
                                                  .release_previous = 1};
  p[0x3ae] = 1;
  p[0x3af] = 0;
  memset(p + 0x3b0, 0, 12);
  p[0x3b0] = 0xbd;
  p[0x3b1] = 0x18;
  p[0x3b8] = 255;
  p[0x3b9] = 7;
  p[0x410] |= 0x80;
  C(gh_r704_split_effect_record(model));
  m->original_call.release_previous = 0;
  C(!gh_r704_split_effect_record(model));
  *m = saved;
  model->blend_globals = blend;
  e->reaction_move = previous;
  e->resource.source = source;
 put(p+0x2f4,state);put(p+0x17ac,previous_hp);put(p+0x17b4,power);put(p+0x16d0,behavior);put(p+0x16d4,status);put(p+0x560,item);
  p[0x54a] = (uint8_t)hp;
  p[0x54b] = (uint8_t)(hp >> 8);
  p[0x17c3] = mirror;
  p[0x410] = mark;
  memcpy(p + 0x3ae, pending, sizeof(pending));
  free(s);
}
