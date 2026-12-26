/* 2289B8 uses two clips. The second is conditional on a miss, an
 * authored 10 marker, Heat >= 2 and the low bit of a single MT draw.
 * Both hits share the contact latch. Each has its own shape and blend. */
/* Original2284C8, EM08's six-phase rush. Stages are local uint8 values. */
static int r203_em08_rush_clip(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r203_em08_shared_owner(s, p) || !completed_registered_motion_call(s, 0, 3, 0))
    return 0;
  const unsigned phase = p[0x2f6];
  const unsigned row = phase <= 1 ? 0x1e84 : phase <= 3 ? 0x1e8c : 0x1e98;
  return bound_attack_pair(s, (const uint16_t[]){(uint16_t)row}, 1);
}
static gh_actor_motion_status advance_em08_rush_002284c8(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 180, TURN, SAMPLE, END, ROTATE, TRANSLATE, GIVE };
  const gh_enemy_move_actor *r = &s->runtime;
  gh_actor_motion *m = r->motion;
  const gh_title_player_view *actor = &r->entry->object.view;
  uint32_t pc = 0;
  if (!r203_em08_shared_owner(s, p) || !s->player || !r->bindings->canonical_rate || !r->hitareas)
    return stop(s, 0x2284c8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if (half(p + 0x2f4) != 0x2a00 || p[0x2f6] > 5 || p[0x2f7] ||
        ((p[0x2f6] & 1u) && !r203_em08_rush_clip(s, p)))
      return stop(s, 0x2284c8, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    gh_actor_motion_status rc = enemy_attack_record_contact_00262a10(s, p);
    if (rc)
      return rc;
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = (p[0x2f6] & 1u) ? TURN : BIND;
  }
  if (s->substate67_stage == BIND) {
    const unsigned phase = s->substate67_phase;
    const gh_object_view *o = &r->entry->resource;
    gh_actor_motion_call *call = &s->substate67_motion;
    const unsigned row = phase == 0 ? 0x1e84 : phase == 2 ? 0x1e8c : 0x1e98;
    if (!call->active) {
      const unsigned heat = heat_category(s);
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      if (!o->bytes || !o->file_extent_known || o->file_extent < row + 12 || o->file_extent > o->size ||
          m->b.resource != o->bytes)
        return stop(s, 0x2a8578, GH_ACTOR_MOTION_BOUNDS);
      p[0x1864] = 0;
      if (phase == 2)
        stamp19_attack_parameters(p, 20, 3, 0x37);
      const unsigned delta = phase == 2 && heat == 5 ? 8 : 4;
      gh_actor_motion_status rc = gh_actor_motion_call_open_parameters_002a8578(
          call, m, &m->b, word(o->bytes + row), word(o->bytes + row + delta), 0, 3, 0, 1);
      if (rc)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, rc);
    }
    gh_actor_motion_status rc = gh_actor_motion_call_step_002a8578(call);
    if (rc)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, rc);
    if (phase == 0)
      put(p + 0x5fc, 0);
    if (phase == 2) {
      const unsigned heat = heat_category(s);
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      static const uint8_t turns[] = {11, 12, 13, 13, 15};
      put(p + 0x5f0, turns[heat - 1]);
      put(p + 0x600, word(p + 0x104));
      put_half(p + 0x568, (uint16_t)(heat >= 5 ? 3 : heat >= 2 ? 2 : 1));
    }
    p[0x2f6] = (uint8_t)(phase + 1);
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == TURN) {
    float from[3], to[3];
    if (s->substate67_phase == 1) {
      if (!position(actor, from) || !position(s->player, to))
        return stop(s, 0x2db6b0, GH_ACTOR_MOTION_BOUNDS);
      gh_actor_motion_status rc = turn_pi16_002a7498(s, p, from, to);
      if (rc)
        return rc;
    } else if (s->substate67_phase == 3 && word(p + 0x5f0)) {
      put(p + 0x5f0, word(p + 0x5f0) - 1);
      if (!position(actor, from) || !position(s->player, to))
        return stop(s, 0x2db6b0, GH_ACTOR_MOTION_BOUNDS);
      const float cap = mul(number(word(p + 0x5a8)), number(0x3e490fdbu));
      float turn, heading, yaw;
      if (!isfinite(cap) || gh_player_target_angle_002da038(s->elf, s->elf_bytes, from, to,
                                                            number(word(p + 0x600)), cap, &turn, &pc))
        return stop(s, pc ? pc : 0x2da038, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_id_angle_reference_001f7d48(add(number(word(p + 0x600)), turn), &heading) ||
          gh_id_angle_reference_001f7d48(add(number(word(p + 0x104)), turn), &yaw))
        return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x600, bits(heading));
      put(p + 0x104, bits(yaw));
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended;
    gh_actor_motion_status rc = gh_actor_motion_step_00157c18(m, *r->bindings->canonical_rate,
                                                              GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (rc)
      return stop(s, pc ? pc : 0x157c18, rc);
    if (ended) {
      if (s->substate67_phase == 1)
        ++p[0x2f6];
      else if (s->substate67_phase == 3) {
        const unsigned heat = heat_category(s);
        if (!heat || heat > 5)
          return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
        static const uint8_t turns[] = {11, 12, 13, 13, 15};
        put(p + 0x5f0, turns[heat - 1]);
        put(p + 0x600, word(p + 0x104));
        if (p[0x1864])
          put_half(p + 0x568, 0);
        const int16_t left = (int16_t)(uint16_t)(half(p + 0x568) - 1u);
        put_half(p + 0x568, (uint16_t)left);
        if (left <= 0 || r->entry->b.init->enemies[0x53d] || r->entry->b.init->enemies[0x53c])
          p[0x2f6] = 4;
      }
    }
    s->substate67_stage = ended && s->substate67_phase == 5 ? END : ROTATE;
  }
  if (s->substate67_stage == END) {
    gh_actor_motion_status rc = choose_after_substate_002705d8(s, p);
    if (rc)
      return rc;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, r->entry->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, r->entry->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = GIVE;
  }
  if (s->substate67_stage == GIVE) {
    gh_actor_motion_status rc = gh_enemy_attack_area_00260b30(s);
    if (rc)
      return rc;
    if (half(p + 0x3ac) & 3u)
      put(p + 0x5fc, 1);
    if (word(p + 0x5fc))
      put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

/*229268: EM08's zero-power guard-break. Original C1, bounded tracking,
 * root motion, then either the ended escape/chooser or the live Give tail. */
static int r203_em08_guard_clip(const gh_enemy202_move *s, const uint8_t *p)
{
  return r203_em08_shared_owner(s, p) && word(p + 0x2f4) == 0x12d00u &&
         completed_registered_motion_call(s, 0, 10, 0) &&
         bound_attack_pair(s, (const uint16_t[]){0x1e7c}, 1);
}
static gh_actor_motion_status advance_em08_guard_00229268(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 210, TURN, SAMPLE, ROTATE, TRANSLATE, END, GIVE };
  const gh_enemy_move_actor *r = &s->runtime;
  gh_actor_motion *m = r->motion;
  const gh_title_player_view *actor = &r->entry->object.view;
  uint32_t pc = 0;
  if (!r203_em08_shared_owner(s, p) || !s->player || !r->bindings->canonical_rate || !r->hitareas)
    return stop(s, 0x229268, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if (half(p + 0x2f4) != 0x2d00 || p[0x2f6] > 1 || p[0x2f7] || (p[0x2f6] && !r203_em08_guard_clip(s, p)))
      return stop(s, 0x229268, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    s->substate67_phase = 1;
    s->substate67_stage = p[0x2f6] ? TURN : BIND;
  }
  if (s->substate67_stage == BIND) {
    const gh_object_view *o = &r->entry->resource;
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      if (!o->bytes || !o->file_extent_known || o->file_extent < 0x1e84 || o->file_extent > o->size ||
          m->b.resource != o->bytes)
        return stop(s, 0x2a8578, GH_ACTOR_MOTION_BOUNDS);
      p[0x1864] = 0;
      stamp19_attack_parameters(p, 0, 0x10, 0x4c);
      put(p + 0x5f0, 15);
      gh_actor_motion_status rc = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(o->bytes + 0x1e7c), word(o->bytes + 0x1e80), 0, 10, 0, 1);
      if (rc)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    }
    gh_actor_motion_status rc = gh_actor_motion_call_step_002a8578(c);
    if (rc)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    const unsigned heat = heat_category(s);
    if (!heat || heat > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    static const uint8_t turns[] = {11, 12, 13, 13, 15};
    put(p + 0x5f0, turns[heat - 1]);
    put(p + 0x5fc, 0);
    put(p + 0x16dc, 0);
    p[0x2f6] = 1;
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == TURN) {
    if ((int32_t)word(p + 0x5f0) > 0) {
      put(p + 0x5f0, word(p + 0x5f0) - 1);
      float from[3], to[3];
      if (!position(actor, from) || !position(s->player, to))
        return stop(s, 0x2db6b0, GH_ACTOR_MOTION_BOUNDS);
      gh_actor_motion_status rc = turn_pi16_002a7498(s, p, from, to);
      if (rc)
        return rc;
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended;
    gh_actor_motion_status rc = gh_actor_motion_step_00157c18(m, *r->bindings->canonical_rate,
                                                              GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (rc)
      return stop(s, pc ? pc : 0x157c18, rc);
    s->substate67_phase = ended ? 2 : 1;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, r->entry->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, r->entry->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = s->substate67_phase == 2 ? END : GIVE;
  }
  if (s->substate67_stage == END) {
    if (!r203_em08_guard_clip(s, p) || !card_attack_ended(m, p, 36, 0))
      return stop(s, 0x229268, GH_ACTOR_MOTION_UNSUPPORTED);
    int chosen = 0;
    gh_actor_motion_status rc = GH_ACTOR_MOTION_OK;
    if (p[0x1864]) {
      rc = evade_player_clear_00273960(s, p, &chosen);
      if (rc)
        return rc;
    }
    if (!chosen) {
      rc = choose_after_substate_002705d8(s, p);
      if (rc)
        return rc;
    }
    s->substate67_stage = 5;
    return advance_state0_tail(s, p);
  }
  if (s->substate67_stage == GIVE) {
    gh_actor_motion_status rc = gh_enemy_attack_area_00260b30(s);
    if (rc)
      return rc;
    if (half(p + 0x3ac) & 0x10u) {
      int chosen = 0;
      rc = attack_choice_00262aa8(s, p, &chosen);
      if (rc)
        return rc;
      if (chosen) {
        s->substate67_stage = 5;
        return advance_state0_tail(s, p);
      }
    }
    if (half(p + 0x3ac) & 3u)
      put(p + 0x5fc, 1);
    if (word(p + 0x5fc))
      put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

static gh_actor_motion_status advance_escort_002289b8(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=230, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, FOLLOW, GIVE };
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    const gh_title_player_view *actor=&runtime->entry->object.view;
    const gh_boot_work *work=runtime->entry->b.work;
    uint32_t pc=0;
    const int native24 = s->enemy && runtime->entry == &s->enemy->entry &&
                         motion == &s->enemy->motion.motion && runtime->timers == &s->enemy->timers &&
                         runtime->entry->object.view.bytes == p &&
                         gh_r700_em24_recovery_binding(&motion->b) &&
                         !invalid_registered_motion_witness(s) && positive_hp(p) && p[0x17c3] <= 1;
    if ((!r202_escort_owner(s, p) && !r203_em08_shared_owner(s, p) && !native24) || !s->player ||
        !runtime->hitareas || !runtime->bindings->canonical_rate)
      return stop(s, 0x2289b8, GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        const unsigned phase=p[0x2f6];
        if(half(p+0x2f4)!=0x2b00||phase>3||p[0x2f7])
            return stop(s,0x2289b8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(phase&&!escort_combo_clip(s,p,phase==3))
            return stop(s,0x2289b8,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        gh_actor_motion_status rc=enemy_attack_record_contact_00262a10(s,p);
        if(rc)return rc;
        s->substate67_phase=(uint8_t)(phase|1u);
        s->substate67_stage=(phase&1u)?TURN:BIND;
    }
    const int second=s->substate67_phase==3;
    if(s->substate67_stage==BIND){
        const gh_object_view *r=&runtime->entry->resource;
        const size_t row=second?0x1604:0x15f8;
        const unsigned heat=heat_category(s);
        if(!heat||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(!r->bytes||!r->file_extent_known||r->file_extent<row+12||r->file_extent>r->size||
               motion->b.resource!=r->bytes)return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
            p[0x1864]=0;
            stamp19_attack_parameters(p,20,second?3:0,0x37);
            gh_actor_motion_status rc=gh_actor_motion_call_open_parameters_002a8578(call,motion,&motion->b,
                word(r->bytes+row),word(r->bytes+row+(heat==5?8:4)),0,second?1:3,native24?2u*p[0x17c3]:0,1);
            if(rc)return stop(s,call->frontier?call->frontier:0x2a8578,rc);
        }
        gh_actor_motion_status rc=gh_actor_motion_call_step_002a8578(call);
        if(rc)return stop(s,call->frontier?call->frontier:0x2a8578,rc);
        /* 438730/438750: truncate 15 or 5 scaled by .75, .8, .9, .9, 1. */
        static const uint8_t turns[2][5]={{11,12,13,13,15},{3,4,4,4,5}};
        put(p+0x5f0,turns[second][heat-1]);
        if(!second)put(p+0x5fc,0);
        p[0x2f6]=s->substate67_phase;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const unsigned left=word(p+0x5f0);
        if(left){
            float from[3],to[3];
            if(!position(actor,from)||!position(s->player,to))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
            const gh_actor_motion_status rc=turn_pi16_002a7498(s,p,from,to);
            if(rc)return rc;
            put(p+0x5f0,left-1);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        const gh_actor_motion_status rc=gh_actor_motion_step_00157c18(motion,*runtime->bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(rc)return stop(s,pc?pc:0x157c18,rc);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        const gh_actor_motion_status rc=choose_after_substate_002705d8(s,p);
        if(rc)return rc;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=FOLLOW;
    }
    if(s->substate67_stage==FOLLOW){
        if(!second&&(half(p+0x3ac)&0x10u)&&!p[0x1864]){
            const unsigned heat=heat_category(s);
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            if(heat>=2){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&runtime->entry->b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw&1u)++p[0x2f6];
            }
        }
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        if(!p[0x1864]){
            const gh_actor_motion_status rc=gh_enemy_attack_area_00260b30(s);
            if(rc)return rc;
        }
        if(half(p+0x3ac)&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
