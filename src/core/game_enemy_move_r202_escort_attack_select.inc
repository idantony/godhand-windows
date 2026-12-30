    if(s->substate67_stage==SELECT_ATTACK&&r202_escort){
      const unsigned heat = heat_category(s);
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      uint32_t ticks;
      gh_actor_motion_status scale_status =
          gh_enemy_attack_tracking_0021f5a0(s->elf, s->elf_bytes, word(p + 0x564), heat, 15, &ticks);
      if (scale_status)
        return stop(s, 0x21f648, scale_status);
      stamp19_attack_parameters(p, 20, 0, 0x37);
      for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
        put(p + off + 12, 0);
        put_half(p + off + 16, 0xff);
      }
        set_melee_tracking(p, ticks, 0, 0, 0x3f800000);p[0x1864]=0;
        s->reaction_resource_offset=0x15dc;
        s->substate67_phase=4;
        s->substate67_stage=OPEN_ATTACK;
    }
