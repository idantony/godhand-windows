/* Reuse the original MD2 selector and the typed OM361 locomotion primitive. */
static int r702_md2_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && s->pending_ai_pc == 0x21a538 &&
         gh_r702_md2_binding(&s->runtime.motion->b) && registered_stage6_owner(s, p) && positive_hp(p) &&
         !s->runtime.timers->held && !s->runtime.timers->loose && !s->runtime.timers->room_weapon_factory &&
         !s->runtime.timers->room_weapon_handle && !s->runtime.timers->room_weapon_stage &&
         registered_own_motion_resource(s);
}
static int r702_armed_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || s->runtime.entry->object.view.bytes != p ||
      !gh_r702_armed_binding(&s->runtime.motion->b) || !registered_stage6_owner(s, p) || !positive_hp(p) ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_factory ||
      s->runtime.timers->room_weapon_handle || s->runtime.timers->room_weapon_stage ||
      !registered_own_motion_resource(s))
    return 0;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(s->runtime.timers);
  gh_object_view resource;
  return gh_enemy_timers_weapon_kind(s->runtime.timers) == 0x361 &&
         gh_registered_equipment_owner(s->runtime.entry, held, 0x361) &&
         gh_registered_equipment_resource(held->weapon, &resource);
}
