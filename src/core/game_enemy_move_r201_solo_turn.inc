static int r201_solo_turn_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r201_solo_turn_pair(s->runtime.motion) ||
      !positive_hp(p) || invalid_registered_motion_witness(s) ||
      !registered_stage6_owner_mirror(s, p, p[0x17c3]) || !registered_own_motion_resource(s) ||
      s->pending_ai_pc != 0x214298 || s->substate67_stage != 60 || half(p + 0x2f4) != 0x800 ||
      p[0x2f6] != 1 || p[0x2f7] > 1)
    return 0;
  return card_attack_ended(s->runtime.motion, p, s->runtime.motion->motion.frames, 0) &&
         completed_interval_sample(s->runtime.motion, p, 0);
}
