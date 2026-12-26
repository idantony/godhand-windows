#ifndef GH_GAME_OL0E_BREAK_WITNESS_H
#define GH_GAME_OL0E_BREAK_WITNESS_H
#include "game_om35ef.h"
#include "game_om_frame.h"
static inline const gh_om_frame_state *gh_ol0e_break_frame(const gh_actor_model *m)
{
  const gh_om_object *o = gh_ol0e_registered_owner(m, NULL);
  if (!o || !m->work || m->work->room != 0x700 || !o->initialization)
    return NULL;
  const gh_ol0e_state *s = (const gh_ol0e_state *)o->initialization;
  const gh_om_frame_state *f = s->pending_frame;
  const uint8_t *p = o->view.bytes;
  if (!f || f->object != o || f->entry != 0x1721d0 || f->phase != 1 || !f->runtime_bound ||
      f->runtime.init != s->common.bindings->init || p[0x2f5] || p[0x2f6] || p[0x2f7])
    return NULL;
  if (p[0x2f4] == 2)
    return f;
  /* 1724DC's surviving HitArea debit enters 1731B8 in mode zero.
   * Only its two live callbacks carry special_phase3/4 and timer6. */
  if (!p[0x2f4] && (f->special_phase == 3 || f->special_phase == 4) && f->damage_calls[0].phase == 4 &&
      f->damage_calls[0].original_hit && (uint16_t)(p[0xda0] | (unsigned)p[0xda1] << 8) == 6 &&
      !(p[0xd99] & 0x80))
    return f;
  return NULL;
}
static inline int gh_ol0e_break_effect_request(const gh_actor_model *m, const gh_effect_create_call *c)
{
  const gh_om_frame_state *f = gh_ol0e_break_frame(m);
  return f && f->object->view.bytes[0x2f4] == 2 && f->om35d_activation_stage == 1 && c == &f->activation_effect && c->active &&
         c->identity == c && c->request.bank == 1 && c->request.index == 0xb &&
         c->request.actor == &f->object->view && c->request.mode == -1 && c->request.selector == -1 &&
         !c->configuration_model && !c->configuration_positioned &&
         !c->configuration_sequence_part_plus_one && !c->attachment_selector;
}
static inline int gh_ol0e_break_sound_request(const gh_actor_model *m, const void *key)
{
  const gh_om_frame_state *f = gh_ol0e_break_frame(m);
  if (!f || key != &f->break_sound || f->break_sound.model != m ||
      f->break_sound.actor != &f->object->view || f->break_sound.other_actor ||
      f->break_sound.part || f->break_sound.argument7 || f->break_sound.argument8 ||
      f->break_sound.sequence_owner || f->break_sound.sequence_record_index ||
      f->break_sound.sequence_surface)
    return 0;
  for (unsigned i = 0; i < 12; i++)
    if (f->break_sound.sequence_record[i])
      return 0;
  if (f->object->view.bytes[0x2f4] == 2)
    return f->break_sound.bank == 2 &&
           ((f->om35d_activation_stage == 2 && f->break_sound.program == 0x2e) ||
            (f->om35d_activation_stage == 8 && f->break_sound.program == 4));
  return (f->special_phase == 3 && f->break_sound.bank == 2 && f->break_sound.program == 0x2d) ||
         (f->special_phase == 4 && !f->break_sound.bank && f->break_sound.program == 0xa);
}
#endif
