/*23C6A4 still draws once for runtime201;23D104 then selects the real
 *held3B7 row3E4. Resume only the same own-C1 or exact pending call.*/
static int r607_3b7_wait_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r607_3b7_resource(&s->runtime.motion->b) ||
      !positive_hp(p) || p[0x2f7] || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620))
    return 0;
  if (s->substate67_stage == 102 && s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, 0x3e4, 0x3e8, 0, 10, 0, 1);
  if (s->substate67_stage >= 103)
    return gh_r607_3b7_row(s->runtime.motion) == 0x3e4;
  if (half(p + 0x2f4) != (s->pending_ai_pc == 0x23c620 ? 0x6c00 : 0x6b00) || p[0x2f6] > 1)
    return 0;
  return p[0x2f6] ? gh_r607_3b7_row(s->runtime.motion) == 0x3e4 : gh_r607_3b7_row(s->runtime.motion) != 0;
}
static int r500_em0e_wait_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || s->runtime.entry != e || m != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || e->object.view.bytes != p ||
      !gh_r500_em0e_resource(&m->b) || !positive_hp(p) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620) || p[0x17c3] > 1 || word(p + 0x6ec) ||
      word(p + 0x6f0) || s->runtime.timers->held || s->runtime.timers->loose ||
      gh_enemy_timers_room_weapon(s->runtime.timers))
    return 0;
  if (s->substate67_stage >= 105)
    return gh_r500_em0e_wait_row(m) != 0;
  if (half(p + 0x2f4) != (s->pending_ai_pc == 0x23c620 ? 0x6c00 : 0x6b00) || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (s->substate67_stage == 102 && s->substate67_motion.active && !s->substate67_motion.complete) {
    const unsigned row = s->reaction_resource_offset;
    return gh_r500_em0e_wait_pair(&m->b, s->substate67_motion.motion_offset,
                                  s->substate67_motion.candidate_offset) &&
           gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, row, row + 4, 0, 10,
                                                      2u * p[0x17c3], 1);
  }
  if (p[0x2f6])
    return gh_r500_em0e_wait_row(m) != 0;
  return m->bound && m->complete && m->sequence_valid && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0);
}
int gh_enemy_r500_em0e_wait_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || !r500_em0e_wait_owner(s, m->root.bytes) || s->substate67_stage != 109 ||
      !gh_r500_em0e_wait_row(m->motion_owner) || q != &s->reaction_sound || q->model != m ||
      q->actor != &e->object.view || q->bank != 1 || q->other_actor || q->part || q->argument7 ||
      q->argument8 || q->sequence_owner || q->sequence_record_index || q->sequence_surface ||
      memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  const unsigned base = half(m->root.bytes + 0x424);
  return (uint16_t)q->program == (uint16_t)(base + 10) || (uint16_t)q->program == (uint16_t)(base + 11);
}

/* Shared 23B968/23C620 recovery dispatch, native phase 0/1. */
static gh_actor_motion_status advance_substate6b_or_6c(gh_enemy202_move *s,uint8_t *p)
{
    enum { SELECT_MOTION=101, START_MOTION, TURN_TO_PLAYER, STEP_MOTION,
           SELECT_AFTER, ROOT_ROTATION, ROOT_TRANSLATION, CUE, CUE_SOUND };
    const gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    gh_boot_work *work=runtime->entry->b.work;
    gh_title_player_view *actor=&runtime->entry->object.view;
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    const unsigned stamp=half(p+0x640);
    const int opening_actor=(dependency==0x203&&stamp==19)||(dependency==0x200&&stamp==20);
    const int substate6c=s->pending_ai_pc==0x23c620;
    /* Original 43AF40 selects 23C998 for EM1A. Its unarmed 6C
     * bind uses the same rows as 6B with the original t1 zero. */
    /* dep0201 underflows 23C678 and uses the default 6C rows. */
    const int r200_wave=dependency==0x201&&(stamp==6||stamp==7);
    /* 23C168 dispatches by dependency, including an issued transformation
     * after the originating enemy has retired. After 2705D8 the current
     * selector may already belong to the next frame. */
    /* Both dependency tables (43AC50 and 43AEE0) map 220, 221 and 222
     * to the same one-draw 1D68/1D70 pair at 23C168 and 23CFF0. */
    const int street=dependency==0x221&&gh_enemy_entry_r101_devil_matches(runtime->entry,p)&&
        registered_devil_resource(s);
    const int child222 = dependency==0x222 && !enemy && registered_devil_resource(s) &&
        gh_r301_devil222_resource(&motion->b);
    const int devil=!enemy&&(s->pending_ai_pc==0x23b968||substate6c)&&
        (dependency==0x220||street||child222)&&half(p+0x2fe)==0x220&&stamp==0xff;
    if(!enemy&&!devil)return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    const int registered_devil=street||(devil&&registered_devil_resource(s));
    if(registered_devil){
        const int post_choice=(s->substate67_stage>=ROOT_ROTATION&&s->substate67_stage<=CUE_SOUND)||
            (s->substate67_stage>=5&&s->substate67_stage<SELECT_MOTION);
        if((!post_choice&&(half(p+0x2f4)!=(substate6c?0x6c00:0x6b00)||p[0x2f6]>1||p[0x2f7]))||
           ((post_choice||p[0x2f6])&&!gh_actor_motion_bound_transform_recovery(motion)))
            return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->wait_resource.owner)s->wait_resource=runtime->entry->resource.source;
    }else if(devil&&(substate6c||runtime->entry->transform_owner||work->room!=0x100||p[0x2f7]))
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r101_em0f=substate6c&&r101_arena_em0f(enemy)&&!p[0x2f7];
    /* Patched SLUS 23C680 underflows dep0200 into the same default table.
     * The stamp8 unarmed bind reaches 23D134 with t1 zero. */
    const int stamp8_6c=substate6c&&dependency==0x200&&stamp==8&&p[0x1650]==5;
    /* The west EM00 follows the same 23C6A4 default and releases its
     * previous attack SEQ at the original 23D134 bind. */
    const int formation_em00_6c=substate6c&&dependency==0x200&&r100_at2_formation(work,p);
    const int r102_em00_6c=substate6c&&dependency==0x200&&work->room==0x102&&
        stamp==11&&p[0x1650]==5;
    const int common_6b=!substate6c&&p[0x1650]==2&&((dependency==0x200&&stamp==3)||(dependency==0x202&&stamp==4)||(dependency==0x203&&stamp==5));
    /* EM00 underflows the phase 0 dependency table at 23B9C0 and
     * takes the original unarmed default, including 23C340 with t1 zero. */
    const int r101_em00_recovery=!p[0x2f7]&&(r101_em00_stamp12(work->room,p)||
        (!substate6c&&r101_em00_stamp15(work->room,p)));
    const int r101_em02_6b=!substate6c&&r101_em02_stamp5(work->room,p)&&!p[0x2f7];
    const int r101_side_unarmed_6c=substate6c&&r101_arena_airborne(enemy)&&!p[0x2f7]&&
        ((dependency==0x202&&stamp==0x27)||
         /* 23C6A4 takes the same unarmed draw for both side waves. */
         (dependency==0x200&&p[0x1650]==6&&stamp==enemy->entry.request.entry_number&&
          enemy->entry.request.dependency_kind==0x200&&!enemy->entry.request.dependency_flags&&
          !word(p+0x6ec)&&registered_unarmed_em00_choice_owner(s,p)));
    const int r101_em03_recovery=!p[0x2f7]&&
        ((!substate6c&&(r101_em03_stamp0(work->room,p)||r101_gate_exchanged_enemy(work,p)))||
         (substate6c&&r101_arena_airborne(enemy)&&dependency==0x203&&stamp==0x20));
    const int r102_em00_6b=!substate6c&&work->room==0x102&&
        dependency==0x200&&stamp==3&&p[0x1650]==1;
    /* Original dependency0203 slot 43AC54 selects the same unarmed table. */
    const int r102_em03_6b=!substate6c&&r102_em03_stamp8(work,p)&&!p[0x2f7];
    const int em50_recovery=!p[0x2f7]&&
        (gh_enemy203_is_r104_entry(&runtime->entry->request,work->room)||
         (motion&&gh_actor_motion_r202_entry_owner(&motion->b)&&motion->b.model->root.bytes==p&&
          !word(p+0x6ec)&&p[0x17c3]<=1&&registered_motion(runtime)&&!invalid_registered_motion_witness(s)));
    /* Original EM27 uses shared 6B/6C clips via 43ACE4 and 43AF74. */
    const int em27_recovery=(r102_east_em27(work,p)||(substate6c&&r101_arena_em27(work,p)))&&!p[0x2f7];
    /* The AT0F EM0A guard uses the 23BC30 and 23C9F8 motion tables. */
    const int gate_em0a=r102_gate_em0a(work,p)&&!p[0x2f7];
    const int west_em0a=substate6c&&work->room==0x100&&dependency==0x20a&&!stamp&&p[0x1650]==3&&!p[0x2f7];
    /* AT0B stamp 7 also underflows dependency 0200 to 23C6A4. */
    const int r102_area11_6c=substate6c&&
        (r102_area11_em02(work,p)||(r102_area11_obstacle(work,p)&&word(p+0x16c4)==2));
    /* Original 6C dispatch uses default 23C6A4 for the R105 trio:
     * EM00 unsigned underflow, EM03 entry 43AEE4, EM27 entry 43AF74. */
    const int r105=r105_opening_enemy(work,p);
    const int r101_held=work->room==0x101&&dependency==0x203&&stamp==13&&!p[0x1650];
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(runtime->timers);
    if(r101_held&&(!held||!held->weapon||held->weapon->kind!=0x361||word(p+0x6ec)))
        return stop(s,0x23c308,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_om_object *room_weapon=gh_enemy_timers_room_weapon(runtime->timers);
    const int r102_armed_6c=substate6c&&work->room==0x102&&dependency==0x200&&
        stamp==3&&p[0x1650]==1&&room_weapon&&room_weapon->runtime_kind==0x363;
    /* 43AEE0[227-200] reaches 23C6A4. 23D0F4 overrides the
     * random row with 3E4 after the exchanged actor's second swing. */
    const int exchanged_6c=substate6c&&em27_recovery&&room_weapon&&r102_armed_em27(enemy,p)&&
        registered_exchanged_pickup_owner(s,p)&&p[0x17c3]<=1;
    /* The original EM02 6C with OM363 starts resource row 3E4. */
    const int r100_armed_6c=substate6c&&enemy&&r100_armed_em02(enemy,p)&&held&&held->weapon&&
        held->weapon->kind==0x363;
    /* 43AC50 / 43AEE0 select 23B9EC / 23C6A4 for EM02. After the
     * ordinary draw 23C308 / 23D0F4 test +6EC and override with row 3E4. */
    const int attached_362=enemy&&held&&!room_weapon&&!p[0x2f7]&&!p[0x17c3]&&
        !p[0x1650]&&runtime->entry->initialize.model.occurrence==4&&
        registered_motion(runtime)&&registered_own_motion_resource(s)&&
        gh_registered_em02_attachment(runtime->entry,held,0x362);
    const int r702_armed_6c=r702_armed_owner(s,p)&&!p[0x2f7]&&p[0x17c3]<=1;
    const int arena_em0a=substate6c&&r103_arena_em0a(runtime->entry)&&!p[0x2f7];
    const int boss=substate6c&&r103_arena_boss(runtime->entry)&&!p[0x2f7];
    const int arena=substate6c&&(r103_arena_jumper(runtime->entry)||arena_em0a||boss);
    const int west_patrol_em00=work->room==0x100&&dependency==0x200&&stamp==10&&
        p[0x1650]==5&&word(p+0x16c4)==6&&!p[0x2f7];
    const int west_step=substate6c&&(r100_at2_enemy(work,p)||r100_at3_enemy(work,p)||west_patrol_em00);
    const int scenery_recovery=registered_scenery_6b_recovery(s,p,held,room_weapon);
    const int unarmed_em00 = is_unarmed_default_recovery(s, p, held, room_weapon)||scenery_recovery;
    /* 23CC38 uses the existing EM0C two-row table and 23D134 has t1=0.
     * Keep the original phase-0/1 prefix and typed published owner contract. */
    const int em0c_6c = substate6c && enemy && dependency == 0x20c &&
        runtime->entry->request.dependency_kind == 0x20c &&
        actor->size >= 0x1869 && half(p + 0x2fe) == 0x201 &&
        half(p + 0x2f4) == 0x6c00 && p[0x2f6] <= 1 && !p[0x2f7] &&
        !p[0x17c3] && !word(p + 0x6ec) && !held && !room_weapon &&
        registered_motion(runtime);
    /* 43AC50[229-202] follows the default draw. At 23C308 the
     * live right hand replaces the chosen pair with 3E4, as in R205. */
    const int r301_368=gh_r301_cannon_armed_resource(&motion->b);
    const int r205_368 =
        enemy && (gh_r205_carrier_368(&motion->b)||r301_368) && !p[0x2f7] && p[0x17c3] <= 1 &&
        runtime->entry == &enemy->entry && runtime->motion == &enemy->motion.motion &&
        runtime->timers == &enemy->timers && positive_hp(p) && registered_motion(runtime) &&
        registered_own_motion_resource(s) && registered_stage6_owner(s, p) &&
        (!p[0x2f6] ||
         (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x3e4)));
    const int r200_em29=gh_r200_em29_368_resource(&motion->b);
    const int r205_plain_wait=r205_em01_wait_owner(s,p)&&!p[0x2f7];
    const int r205_recovery=(r205_em1a_move_owner(s,p)||r205_plain_wait)&&!p[0x2f7];
    const int r200_recovery = r205_recovery || (
        (!substate6c || dependency == 0x21a || r200_wave || em0c_6c || r200_em29 ||
         (((dependency==0x200&&gh_r200_creep05_resource(&motion->b))||
           (dependency==0x202 && !word(p+0x6ec) && !word(p+0x6f0) &&
            gh_r200_square_resource(&motion->b))) && enemy &&
          runtime->entry == &enemy->entry && runtime->motion == &enemy->motion.motion &&
          runtime->timers == &enemy->timers && !held && !room_weapon)) &&
        !p[0x2f7] && gh_enemy201_is_r200_entry(&runtime->entry->request, work->room));
    const int r303_em78_wait=r303_em78_wait_owner(s,p);
    const int r204_md0_wait=registered_r204_md0_wait_owner(s,p)||r607_3b7_wait_owner(s,p);
    const int r204_md0_armed=r204_md0_wait&&held;
    const int r204_carrier = !substate6c && dependency==0x202 && work->room==0x204 &&
        !p[0x2f7] && held && held->weapon && held->weapon->kind==0x3b7 &&
        held->parent_model==motion->b.model && gh_enemy_entry_model_requests_weapon(held->parent_model,0x3b7);
    const int em52_wait=dependency==0x252&&registered_r302_em52_owner(runtime)&&
        !p[0x2f7]&&(!p[0x2f6]||bound_recovery_row(s,0x24f4));
    /* 43AC68 and 43AEF8 select the fixed EM08 pair, with no MT draw. */
    const int r203_partner=enemy&&dependency==0x208&&!held&&!room_weapon&&!p[0x2f7]&&
        gh_actor_motion_r203_em08_owner(&motion->b)&&registered_motion(runtime)&&
        registered_own_motion_resource(s)&&(!p[0x2f6]||bound_recovery_row(s,0x1ea0));
    const int r203_em0b = enemy && dependency == 0x20b && !p[0x2f7] && !held && !room_weapon &&
                          registered_motion(runtime) && registered_own_motion_resource(s) &&
                          ((work->room == 0x203 && !stamp && !p[0x1650] &&
                            gh_enemy_stage2_is_cem00_entry(&runtime->entry->request, work->room) &&
                            runtime->entry->request.dependency_kind == dependency) ||
                           gh_r403_em06_resource(&motion->b, 0x20b));
    const int r704_wait =
        gh_enemy_r704_model(motion->b.model) && !held && !room_weapon && !word(p + 0x6ec) && !p[0x2f7] &&
        !p[0x17c3] && registered_motion(runtime) && registered_own_motion_resource(s) &&
        (!p[0x2f6] ||
         (completed_registered_motion_call(s, 0, 10, 0) &&
          ((word(p + 0x16d4) & 0x20000000u)
               ? bound_recovery_row(s, 0x3770)
               : (bound_recovery_row(s, 0x372c) || (substate6c && bound_recovery_row(s, 0x3768))))));
    if (r704_wait && word(p + 0x744))
      return stop(s, 0x27ea50, GH_ACTOR_MOTION_UNSUPPORTED);
    const int r400_wait=registered_r400_wait(s,p);
    /* 43AC50/43AEE0 map the street guard's runtime 245 to
     * 23BC30/23C9F8 (nine/six rows), and 22F to 23BBF4/23C998. */
    const int street_wait = r302_recovery_owner(s,p) || (
        (work->room == 0x300 || work->room == 0x304) && !p[0x2f7] && p[0x2f6] <= 1 &&
        (half(p + 0x2f4) == (substate6c ? 0x6c00 : 0x6b00) || s->substate67_stage >= 105) &&
        ((work->room == 0x300 && r300_street_owner(s, p) && r300_home_equipment(s)) ||
         (work->room == 0x304 && ((dependency == 0x200 && registered_unarmed_em00_choice_owner(s,p)) ||
                                  r304_em05_owner(s,p)))));
    const int shield_wait =
        registered_r203_shield_wait(s, p) || (street_wait && (dependency == 0x22f || dependency == 0x21e));
    const int late_wait=late_boss_wait_owner(s,p);
    const int r700_native_wait=r700_native_boss_wait_owner(s,p);
    if(late_wait&&dependency==0x264&&word(p+0x740))return stop(s,0x27daf0,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 23BE70/23CCD0: runtime 205 has a fixed pair, no MT. */
    const int fixed_17f8=r202_escort_wait(s,p) || (street_wait && dependency==0x205);
    const int street_default=street_wait && (dependency==0x200 || dependency==0x22b);
    const int r206_recovery=registered_r206_6b_recovery(s,p);
    const int r500_wait=r500_em0e_wait_owner(s,p);
    const int later_recovery=later_recovery_owner(s,p);
    const int known_recovery_variant =
        r500_wait || street_default || r700_native_wait || r303_em78_wait || r204_md0_wait || r704_wait || later_recovery || late_wait ||
        fixed_17f8 || r206_recovery || r203_partner || r203_em0b || em52_wait || devil || r200_recovery ||
        r205_368 || r204_carrier || r101_held || r101_em0f || r101_side_unarmed_6c || r101_em00_recovery ||
        r101_em02_6b || r101_em03_recovery || r105 || r102_em00_6b || r102_em03_6b || em50_recovery ||
        em27_recovery || r102_em00_6c || r102_armed_6c || r102_area11_6c || r100_armed_6c ||
        r702_armed_6c || attached_362 || gate_em0a || west_em0a || arena || west_step ||
        formation_em00_6c ||
        (work->room == 0x100 && ((opening_actor && !p[0x1650]) || common_6b || stamp8_6c));
    const int shared_recovery=!known_recovery_variant&&registered_em02_em03_6b_recovery(s,p);
    const int md2_wait =
        (r500_wait && (dependency == 0x20a || dependency == 0x245)) ||
        (!known_recovery_variant &&
         (((dependency == 0x20a || dependency == 0x20d) && registered_em0a_wait(s, p)) ||
          (street_wait && dependency == 0x245 && (stamp == 1 || stamp == 13) && !held && !room_weapon)));
    if(!unarmed_em00 && !known_recovery_variant && !shared_recovery && !md2_wait && !r400_wait && !shield_wait)
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    if(scenery_recovery||shared_recovery||r206_recovery||fixed_17f8)s->substate67_phase=0x6b;
    if(street_wait||md2_wait||r204_md0_wait||r303_em78_wait)s->substate67_phase=substate6c?0x6c:0x6b;
    if(r500_wait||r205_368||r205_recovery||r704_wait||later_recovery||r400_wait||shield_wait)s->substate67_phase=substate6c?0x6c:0x6b;
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        if(p[0x2f6]>1)return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!p[0x2f6])p[0x1864]=0;
        s->substate67_stage=p[0x2f6]?TURN_TO_PLAYER:SELECT_MOTION;
    }
    if(s->substate67_stage==SELECT_MOTION){
        const gh_object_view *resource=&runtime->entry->resource;
        unsigned fixed_row =
            r700_native_wait ? 0x23e8
            : r704_wait      ? ((word(p + 0x16d4) & 0x20000000u) ? 0x3770 : 0x372c)
            : later_recovery && (dependency == 0x242 || dependency == 0x243 || dependency == 0x206 ||
                                 (dependency >= 0x270 && dependency <= 0x274) || dependency == 0x207 ||
                                 dependency == 0x211 || dependency == 0x226 || dependency == 0x20f)
                ? later_recovery_row(dependency, substate6c, 0)
                : 0;
        const size_t required =
            r303_em78_wait ? 0x20a4
            : fixed_row        ? fixed_row + 8
            : later_recovery ? ((dependency==0x20c||dependency==0x24f) ? 0x1fa8 : dependency == 0x279 ? 0x20a4
                                : dependency == 0x224 ? 0x18ec
                                : dependency == 0x209 ? 0x3504
                                : dependency == 0x21f ? 0x35c8
                                : dependency == 0x20e                                       ? 0x2fd4
                                : (dependency == 0x213 || dependency == 0x217)            ? 0x2fb4
                                : later_recovery_row(dependency, substate6c, 0) == 0x13f0 ? 0x13f8
                                                                                          : 0x3f4)
            : (r400_wait || shield_wait)                              ? 0x13f8
            : late_wait                                               ? (dependency == 0x264   ? 0x33c0u
                                                                         : dependency == 0x260 ? 0x31e4u
                                                                                               : 0x2becu)
            : fixed_17f8                                               ? 0x1800
            : r203_partner                                            ? 0x1ea8
            : r203_em0b                                               ? 0x1e5c
            : em52_wait                                               ? 0x24fc
            : (r200_recovery || r206_recovery) && dependency == 0x20c ? 0x1fa8
            : r200_recovery && dependency == 0x21a                    ? 0x13f8
            : devil                                                   ? 0x1d78
            : boss                                                    ? 0x1aa0
            : em50_recovery                                           ? 0x1a48
            : r101_em0f                                               ? 0xf9c
            : (gate_em0a || arena_em0a || west_em0a || md2_wait)      ? (substate6c ? 0xbb4 : 0xbcc)
                                                                      : 0x3f4;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<required||
            resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,gate_em0a?(substate6c?0x23c9f8:0x23bc70):substate6c?0x23c6a4:0x23ba2c,
                        GH_ACTOR_MOTION_BOUNDS);
        if(exchanged_6c&&(!gh_registered_em27_room363_attack_motion(motion->b.model)||
           !bound_recovery_row(s,0x4e0)||!card_attack_ended(motion,p,65,0x10)))
            return stop(s,0x23d0f4,GH_ACTOR_MOTION_UNSUPPORTED);
        /*Original23CF00: alternate uses3770 without a draw; only
         *normal6C consumes one shared31CEF8 frame byte (not MT). */
        if (r704_wait && substate6c && !(word(p + 0x16d4) & 0x20000000u)) {
          gh_frame_random *frame = s->grab_frame_random ? s->grab_frame_random : motion->b.sequence_random;
          uint8_t choice;
          if (!frame ||
              (s->grab_frame_random && motion->b.sequence_random &&
               s->grab_frame_random != motion->b.sequence_random) ||
              gh_frame_random_byte_0031cef8(frame, &choice))
            return stop(s, 0x31cef8, GH_ACTOR_MOTION_UNSUPPORTED);
          fixed_row = (choice & 1u) ? 0x372c : 0x3768;
        }
        uint32_t random=0;
        if (!fixed_row && !(late_wait && dependency == 0x264) && !boss && !r203_partner && !fixed_17f8 &&
            !em52_wait && !r101_em0f && gh_game_mt_next_0030f348(&runtime->entry->b.init->random, &random))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        /* 23BD38/23CB04: one real31CFE0 draw, four authored pairs. */
        if(r303_em78_wait)s->reaction_resource_offset=(uint16_t)(0x2084+8u*(random&3u));
        else if(r704_wait||r700_native_wait)s->reaction_resource_offset=(uint16_t)fixed_row;
        else if(later_recovery)s->reaction_resource_offset=(uint16_t)later_recovery_row(dependency,substate6c,random);
        else if(r400_wait||shield_wait){s->reaction_resource_offset=(uint16_t)((random&1u)?0x13e8:0x13f0);}
        else if(late_wait){
            /* EM60, 23BFB0/23CE38. Both tables use two low bits of one draw. */
            s->reaction_resource_offset=dependency==0x264?0x33b8:
                dependency==0x260?0x31c4+8u*(random&3u):
                substate6c?(random%3u==2?0x2be4:0x2afc+8u*(random%3u)):0x2afc+8u*(random&1u);
        }else if(fixed_17f8){
            s->reaction_resource_offset=0x17f8;
        }else if(r203_partner){
            s->reaction_resource_offset=0x1ea0;
        }else if(em52_wait){
            /* Both 23BC20 and 23C9E8 use 24F4/24F8 without a draw. */
            s->reaction_resource_offset=0x24f4;
        }else if(boss){
            /* EM14 and EM15 share the fixed unarmed 23C92C table entry. */
            s->reaction_resource_offset=0x1a98;
        }else if(em50_recovery){
            /* Dependencies 0250 and 0251 use the same unsigned three-way draw
             * at 23BF50 for 6B and 23CDB0 for 6C. */
            s->reaction_resource_offset=(uint16_t)(0x1a30+8*(random%3u));
        }else if(r203_em0b){
            /* 23BDA0 and 23CC00 both use one low-bit draw. */
            s->reaction_resource_offset=(uint16_t)(0x1e4c+8*(random&1u));
        }else if((r200_recovery||r206_recovery)&&dependency==0x20c){
            /* 43AC78 -> 23BDD8 draws the low bit once. */
            s->reaction_resource_offset=(uint16_t)(0x1f98+8*(random&1u));
        }else if(r200_recovery&&dependency==0x21a){
            /* 23BBF4 and 23C998 both draw once and reverse the row order. */
            s->reaction_resource_offset=(uint16_t)((random&1u)?0x13e8:0x13f0);
        }else if(r101_em0f){
            /* Original dependency 020F uses the fixed F94/F98 pair. */
            s->reaction_resource_offset=0xf94;
        }else if(gate_em0a||arena_em0a||west_em0a||md2_wait){
            const unsigned count=substate6c?6u:9u;
            s->reaction_resource_offset=(uint16_t)(0xb84+8*(random%count));
        }else if(devil){
            /* 43AF58 -> 23CFF0 shares 23C168's low-bit pair. */
            s->reaction_resource_offset=(uint16_t)((random&1u)?0x1d68:0x1d70);
        }else if(substate6c){
            s->reaction_resource_offset=default_6c_rows[random%DEFAULT_6C_COUNT];
            /* 23D100 selects the weapon row after the default draw. */
            if (p[0x2f7] || r200_em29 || r101_held || r102_armed_6c || exchanged_6c || r100_armed_6c || r702_armed_6c ||
                r205_368 || attached_362 || r204_md0_armed)
              s->reaction_resource_offset = 0x3e4;
        }else{
            /* 23C308 overrides the default MT-selected resource when the
             * actor has a weapon. The default dispatch still draws once. */
            s->reaction_resource_offset = (r205_368 || r200_em29 || r101_held || attached_362 ||
                                           r204_carrier || r702_armed_6c || r204_md0_armed)
                                              ? 0x3e4
                                              : default_6b_row(random);
        }
        s->substate67_stage=START_MOTION;
    }
    if(s->substate67_stage==START_MOTION){
        if(registered_devil&&s->reaction_resource_offset!=0x1d68&&s->reaction_resource_offset!=0x1d70)
            return stop(s,0x23c168,GH_ACTOR_MOTION_UNSUPPORTED);
        if ((!r205_368 && !r200_em29 && !r101_held && !r100_armed_6c && !r702_armed_6c && !attached_362 && !r204_carrier && !r204_md0_armed &&
             (word(p + 0x6ec) || (held && !r400_wait && !shield_wait &&
                                  !(r200_recovery && held->weapon && held->weapon->kind == 0x366)))) ||
            (room_weapon && !r102_armed_6c && !exchanged_6c))
          return stop(s, substate6c ? 0x23d0f4 : 0x23c308, GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(exchanged_6c){
            const gh_object_view *r=&runtime->entry->resource;
            if(s->reaction_resource_offset!=0x3e4||r->file_extent<0x3ec||
               (call->active&&(call->current!=motion||call->complete||!call->release_previous||
                call->motion_offset!=word(r->bytes+0x3e4)||call->candidate_offset!=word(r->bytes+0x3e8)||
                call->start_frame_bits||call->blend_frames!=10||call->flags!=2u*p[0x17c3]||
                call->next.model!=motion->b.model||call->next.work!=work||call->next.resource!=r->bytes||
                call->next.resource_bytes!=r->file_extent||!own_motion_resource(&call->next))))
                return stop(s,0x23d0f4,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(md2_wait){
            const size_t row=s->reaction_resource_offset;
            const gh_object_view *r=&runtime->entry->resource;
            if(row<0xb84||row>=(substate6c?0xbb4u:0xbccu)||((row-0xb84)&7u)||row+8>r->file_extent||
               (call->active&&(!recovery_call_has_row(s,row)||call->complete||!call->release_previous||
                call->start_frame_bits||call->blend_frames!=10||call->flags!=2u*p[0x17c3]||
                call->next.model!=motion->b.model||call->next.work!=work||
                call->next.resource_bytes!=r->file_extent||!own_motion_resource(&call->next))))
                return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(!call->active){
            const uint8_t *row=runtime->entry->resource.bytes+s->reaction_resource_offset;
            gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
                call, motion, &motion->b, word(row),
                word(row + (later_recovery && !substate6c && p[0x2f7] == 1 &&
                                    gh_r301_em70_after_shot_row(&motion->b) == s->reaction_resource_offset
                                ? 8
                                : 4)),
                0, 10, p[0x17c3] ? 2 : 0,
                /* Arena EM03 and the twins (43AF28/2C -> 23C92C) reach
                 * 23D134 with t1=0. 2A85B8 releases the old SEQ. */
                /* 23C348 and23D13C both pass t1=0 for dep0250/0251. */
                /* EM11's 23C348 and 23D138 also pass t1=0. The old SEQ
                 * must be released before installing F94 in both wait states. */
                /*23C348 and23D138 both pass raw t1=0 for every
                 * R506 EM13 recovery: run the actual old-SEQ release. */
                /* Original20F's23C344/348 and23D134/138 pass t1=0.
                 * R101's older special-case boolean must not suppress the
                 * same native old-SEQ release proved by the fixedF94 row. */
                /*23D134's native21A call passes raw t1=0 as well. */
                r500_wait || gh_r301_em0c_jump_resource(&motion->b) || gh_r301_em71_wait_resource(&motion->b) || r205_plain_wait || r200_em29 ||
                    (r200_recovery && (dependency == 0x21a ||
                                       ((dependency == 0x200 && gh_r200_creep05_resource(&motion->b)) ||
                                        (dependency == 0x202 && gh_r200_square_resource(&motion->b))))) ||
                    (work->room == 0x101 && r101_arena_em0f(enemy)) ||
                    (later_recovery && gh_r506_native_resource(&motion->b)) ||
                    (later_recovery && dependency == 0x211 && gh_r605_em11_resource(&motion->b)) ||
                    r700_native_wait || r303_em78_wait || r204_md0_wait || r704_wait ||
                    (!(later_recovery &&
                       gh_enemy_mixed_is_cem00_entry(&runtime->entry->request, work->room)) &&
                     (em50_recovery || boss || (arena && r103_arena_em03(runtime->entry)) || unarmed_em00 ||
                      em0c_6c || devil || md2_wait || exchanged_6c ||
                      !(r200_recovery || r204_carrier || common_6b || r101_em00_recovery || r101_em02_6b ||
                        r101_em0f || r101_side_unarmed_6c || r101_em03_recovery || r102_em00_6b ||
                        r102_em03_6b || em50_recovery || em27_recovery || gate_em0a || r105 || stamp8_6c ||
                        r102_em00_6c || r102_armed_6c || r102_area11_6c || arena || west_step))));
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,1);
        p[0x2f6]=1;
        s->substate67_stage=TURN_TO_PLAYER;
    }
    if(s->substate67_stage==TURN_TO_PLAYER){
        float from[3],to[3],turn;
        const float yaw=number(word(p+0x104)),actor_rate=number(word(p+0x5a8));
        const float frame_rate=number(word((const uint8_t *)work+0x55c));
        fenv_t env;
        if(!position(actor,from)||!position(s->player,to)||!isfinite(actor_rate)||
            !isfinite(frame_rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(actor_rate,number(0x3e490fdb)),frame_rate);
        gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            from,to,yaw,cap,&turn,&pc);
        float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(next));
        s->substate67_stage=STEP_MOTION;
    }
    if(s->substate67_stage==STEP_MOTION){
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?SELECT_AFTER:ROOT_ROTATION;
    }
    if(s->substate67_stage==SELECT_AFTER){
        gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):
            choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROOT_ROTATION;
    }
    if(s->substate67_stage==ROOT_ROTATION){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ROOT_TRANSLATION;
    }
    if(s->substate67_stage==ROOT_TRANSLATION){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=CUE;
    }
    if(s->substate67_stage==CUE){
        if((half(p+0x3ac)&3u)&&word(p+0x5f0)){
            put(p+0x5f0,0);
            s->substate67_stage=CUE_SOUND;
        }else s->substate67_stage=5;
    }
    if(s->substate67_stage==CUE_SOUND){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_motion_sound_request *request=&s->reaction_sound;
        if(!request->model){
            uint32_t random=0;
            const int fixed_late=late_wait&&dependency==0x256&&(half(p+0x3ac)&2u);
            if(!fixed_late&&gh_game_mt_next_0030f348(&runtime->entry->b.init->random,&random))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 4474B8 -> 274750 draws once from the five original EM50 cues. */
            static const uint8_t em03_cues[]={0x0a,0x0b,0x0e,0x0f,0x10};
            /* 447380[9] -> 27455C selects the first four using a low-bit mask. */
            static const uint8_t em56_cues[]={11,14,15,16,17};
            static const uint8_t em65_cues[] = {10, 11, 14, 15};
            unsigned cue = r704_wait   ? em65_cues[random & 3u]
                           : late_wait ? (dependency == 0x260   ? em03_cues[random % 5u]
                                          : dependency == 0x264 ? (random & 1u ? 10u : 11u)
                                          : fixed_late          ? 11u
                                                                : em56_cues[random % 5u])
                           : r203_em0b ? em03_cues[random & 3u]
                           : (em50_recovery || em52_wait) ? em03_cues[random % 5u]
                                                          : (random & 1u ? 10u : 11u);
            const uint16_t program=(uint16_t)(word(p+0x424)+cue);
            *request=(gh_motion_sound_request){.model=motion->b.model,.actor=actor,.bank=1};
            memcpy(&request->program,&program,sizeof(program));
        }
        uint32_t handle;
        /*The original23C5F4/23D3E4 direct cue is synchronous for every
         *admitted recovery owner. Publish this exact Move while sound
         *captures its native resource epoch; a room list must not omit
         *R701 and turn an authenticated finite cue into a legacy voice. */
        const int recovery_sound_context =
            r500_wait || gh_r403_em06_resource(&motion->b, 0x20b) || street_wait ||
            gh_actor_motion_r203_em08_binding(&motion->b) ||
            (md2_wait && gh_r700_em0d25_owner(&motion->b)) || gh_r205_carrier_resource(&motion->b) ||
            r301_368 || r205_recovery || gh_r200_em1a_group_resource(&motion->b) ||
            r408_em1d_movement_owner(s, p) || r303_em78_wait || r204_md0_wait || r704_wait || r400_wait ||
            shield_wait || fixed_17f8 || late_wait || later_recovery;
        if (recovery_sound_context) {
          if (runtime->entry->reaction_move)
            return stop(s, 0x2cba48, GH_ACTOR_MOTION_BUSY);
          runtime->entry->reaction_move = s;
        }
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,request,&handle,&pc);
        if(recovery_sound_context)runtime->entry->reaction_move=NULL;
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
