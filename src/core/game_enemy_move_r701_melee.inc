/*437150:216 ->21B1C8,22A ->21B5C4. Retain each actual C1,
 * including the ordinary home/chase predecessor sampled by2705D8. */
static int r701_em2a_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  const unsigned dep = word(p + 0x564);
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || s->pending_ai_pc != 0x21a538 || (dep != 0x216 && dep != 0x22a) ||
      !gh_r701_melee_resource(&m->b, dep) || !registered_stage6_owner(s, p) ||
      !registered_own_motion_resource(s) || !positive_hp(p) || p[0x17c3] > 1 || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_factory ||
      s->runtime.timers->room_weapon_handle || word(p + 0x6ec))
    return 0;
  const gh_md1_attack_set set = gh_md1_attack_family(dep);
  const int pair = completed_registered_motion_call(s,0,10,2u*p[0x17c3]) &&
      gh_md1_issued_attack(m->b.resource,m->b.resource_bytes,m->motion.offset,m->sequence_offset,set,NULL);
  if (post)
    return pair;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (p[0x2f6] || s->substate67_stage == 168)
    return pair;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
    const gh_md1_attack_row *t = gh_md1_attack_at(row, set);
    return t && (delta == 4 || (delta == 8 && t->columns == 2)) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + delta, 0, 10, 2u * p[0x17c3], 1);
  }
  if (pair)
    return (half(p + 0x3ac) & 0x10u) != 0;
  if (s->substate67_stage && s->substate67_stage != 160)
    return 0;
  return (completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
          (bound_recovery_row(s, 0x67c) || bound_recovery_row(s, 0x684))) ||
         (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
          (bound_recovery_row(s, 0x648) || bound_recovery_row(s, 0x650) || bound_recovery_row(s, 0x658) ||
           bound_recovery_row(s, 0x660) || bound_recovery_row(s, 0x66c) || bound_recovery_row(s, 0x674)));
}
