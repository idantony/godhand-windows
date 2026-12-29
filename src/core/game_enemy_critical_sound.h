#ifndef GH_GAME_ENEMY_CRITICAL_SOUND_H
#define GH_GAME_ENEMY_CRITICAL_SOUND_H
#include "game_enemy_move.h"
#include "game_enemy_md2_take.h"
#include <string.h>

int gh_enemy_transform_breakup_paid(const gh_enemy202_hit_call *, const gh_enemy_entry *);

/* 271D5C is one original bank0/program1 root request. The preceding
 * Take has already validated its C1 and effect-specific rules. Preserve
 * that completed native debit, rather than inferring a producer from a
 * room, stamp or a newly selected reaction state. Non-player contacts and
 * standalone/transform wrappers keep their existing certified paths. */
static inline int gh_enemy_core01_sound_context(const gh_enemy202_move *s, const gh_enemy_entry *e,
                                                const gh_actor_motion *m, const gh_motion_sound_request *q)
{
  static const uint8_t empty_record[12] = {0};
  if (!s || !e || !m || !q || !s->enemy || !s->player || !s->player->bytes || s->player->size < 0x300 ||
      s->player->original_vtable214 != 0x41d220 || e != &s->enemy->entry ||
      gh_enemy_actor_from_entry(e) != s->enemy || s->runtime.entry != e || s->runtime.motion != m ||
      m != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.hitareas != &s->enemy->hitareas || s->stage != 2 || !s->damage.reacted ||
      s->damage.phase != 17 || !gh_enemy_entry_model_has_registered_resource(m->b.model) ||
      m->b.model != &e->initialize.model.model || m->b.model->enemy_entry != e ||
      m->b.model->motion_owner != m || m->b.work != e->b.work || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || e->object.view.size < 0x17b8 ||
      q->model != m->b.model || q->actor != &e->object.view || q->bank || q->program != 1 || q->part ||
      q->other_actor || q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, empty_record, 12))
    return 0;
  const gh_enemy_actor *enemy = s->enemy;
  const uint8_t *p = e->object.view.bytes;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *source = NULL;
  uint16_t flags, hp;
  uint32_t before, power, total, chain;
  memcpy(&flags, p + 0x3ac, 2);
  memcpy(&hp, p + 0x54a, 2);
  memcpy(&before, p + 0x17ac, 4);
  memcpy(&power, p + 0x17b4, 4);
  memcpy(&total, p + 0x17a4, 4);
  memcpy(&chain, p + 0x17a8, 4);
  return (flags & 0x100u) && enemy->hitareas.created[0] && body->state == e->b.init && !body->fallback &&
         body->group == 2 && !gh_hitarea_object_actor(body, &owner) && owner == q->actor &&
         !gh_hitarea_object_last_hit_actor(body, &source) && source == s->player &&
         enemy->take_debit.valid && enemy->take_debit.handle == e->handle &&
         enemy->take_debit.owner_identity == e->resource.source.owner_identity &&
         enemy->take_debit.generation == e->resource.source.generation && power &&
         enemy->take_debit.before == before && enemy->take_debit.after == hp &&
         enemy->take_debit.power == power && enemy->take_debit.total == total &&
         enemy->take_debit.chain == chain;
}
static inline int gh_enemy_core01_sound_issued(const gh_actor_model *model, const void *key)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && key && s->issued_core01 == key && s->runtime.motion && s->runtime.motion->b.model == model &&
         gh_enemy_core01_sound_context(s, e, s->runtime.motion, s->issued_core01);
}

/* 271D5C and 271DF4 publish one synchronous sound request while the
 * contact is still owned by Move. Both the producer and the consumer
 * must agree on the same paid reaction, even if the clip changes later. */
static inline int gh_enemy_critical_sound_owner(const gh_enemy202_move *s, const gh_enemy_entry *entry,
                                                const gh_actor_motion *motion,
                                                const gh_motion_sound_request *request)
{
  /* A scenery Give and a player Give can both reach the same two
   * synchronous CORE cues. Their contact ledgers have different owners. */
  if (s && !s->enemy && entry && motion && request && s->damage.effect == 0x53) {
    const gh_enemy_hitareas *areas = s->runtime.hitareas;
    return s->stage == 2 && s->runtime.entry == entry && s->runtime.motion == motion && areas &&
           areas->created[0] && request->actor == &entry->object.view && !request->bank &&
           request->model == motion->b.model && request->model == &entry->initialize.model.model &&
           request->model->motion_owner == motion &&
           ((request->program == 1 && s->damage.phase == 17) ||
            (request->program == 0x121 && (s->damage.phase == 61 || s->damage.phase == 62))) &&
           gh_enemy_transform_breakup_paid(&s->damage, entry) &&
           (s->damage.paid_contact.sequence_flags & 0x100u);
  }
  if (!s || !entry || !motion || !request || !s->enemy || !s->player || &s->enemy->entry != entry ||
      s->runtime.entry != entry || s->runtime.motion != motion ||
      s->runtime.hitareas != &s->enemy->hitareas || s->stage != 2 || !s->damage.reacted || request->bank ||
      request->actor != &entry->object.view || request->model != motion->b.model ||
      !((request->program == 1 && s->damage.phase == 17) ||
        (request->program == 0x121 && s->damage.phase == 62)))
    return 0;
  if (s->damage.effect == 0x19)
    return gh_enemy_md0_combo19_recoil(s->enemy, s->player) ||
           (motion == &s->enemy->motion.motion &&
            gh_enemy_unarmed_skill_entry(s->enemy, s->player, s->damage.effect, 0x301));
  return !s->damage.effect && (gh_enemy_r102_md4_square_critical(s->enemy, s->player) ||
                               gh_enemy_r103_md2_forward45_square_critical(s->enemy, s->player));
}
#endif
