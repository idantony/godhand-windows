/* R704's genuine zero-HP Give12 fall. Keep the interrupted or pending C1 receipt. */
static int registered_r704_zero_hp_fall(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.entry || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || !gh_enemy_r704_model(s->runtime.motion->b.model) ||
      half(p + 0x2f4) != 0x701 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] || half(p + 0x54a) ||
      !word(p + 0x17ac) || word(p + 0x17ac) > 12 || word(p + 0x17b4) != 12 ||
      !(word(p + 0x16d4) & 0x20000000u) || word(p + 0x6ec) || invalid_registered_motion_witness(s))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, 0x3818, 0x381c, 0, 5, 0, 1))
    return 1;
  return m->bound && m->complete && m->sequence_valid && !m->flags &&
         gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) &&
         ((m->blend_frames == 3 && bound_recovery_row(s, 0x3778)) ||
          (m->blend_frames == 10 && bound_recovery_row(s, 0x38b8)) ||
          (m->blend_frames == 5 && bound_recovery_row(s, 0x3818)));
}

int gh_enemy_r704_knockdown_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && s->state1_phase == 9 && s->pending_ai_pc == 0x253de8 &&
         s->runtime.motion == m->motion_owner && registered_r704_zero_hp_fall(s, m->root.bytes) &&
         m->motion_owner->blend_frames == 5 && bound_recovery_row(s, 0x3818) && q == &s->reaction_sound &&
         q->model == m && q->actor == &e->object.view && !q->other_actor && !q->part && q->bank == 1 &&
         !q->program && !half(m->root.bytes + 0x424) && !q->argument7 && !q->argument8 &&
         !q->sequence_owner;
}

static int registered_unarmed_fall(const gh_enemy202_move *,const uint8_t *);

/* 20B798 restarts a fall after landing. Only the original 25EDF4
 * row is available until 253DE8 replaces it. */
static int north_restarted_fall(const gh_enemy202_move *s,const uint8_t *p)
{
    const unsigned flags=half(p+0x3ac);
    const size_t row=flags==8?0x370:0x380;
    return (flags==8||flags==0x208)&&(bound_recovery_row(s,row)||bound_recovery_row(s,row+8))&&
        completed_registered_motion_call(s,0,5,2u*p[0x17c3])&&completed_interval_sample(s->runtime.motion,p,1);
}

/* A second Give12 can be lethal while 253DE8 already owns 5E0/5E8.
 * The fall continues on its issued clip with the new HP snapshot. */
static int north_lethal_fall(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    return s->enemy&&entry==&s->enemy->entry&&entry->b.work&&entry->b.work->room==0x101&&
        half(p+0x2f4)==0x701&&p[0x2f6]<=1&&!p[0x2f7]&&!half(p+0x54a)&&!p[0x622]&&p[0x17b8]==2&&p[0x17c3]<=1&&
        word(p+0x17b4)==12&&word(p+0x17ac)<=12&&word(p+0x17ac)<=half(p+0x548)&&
        !word(p+0x6f0)&&!word(p+0x708)&&s->runtime.motion==&s->enemy->motion.motion&&
        registered_unarmed16_owner(s,p)&&same_wait_resource(s,entry)&&
        gh_enemy_entry_model_is_placed_em27(s->runtime.motion->b.model)&&gh_enemy_entry_has_exchange_item(entry)&&
        (p[0x2f6]?registered_default_fall_call(s,p):
         !word(p+0x17ac)&&(s->state1_phase>=7?registered_default_fall_call(s,p):north_restarted_fall(s,p)));
}

/* Original 253DE8 and 254450 use the same lethal landing selection. */
static gh_actor_motion_status select_death_after_landing(gh_enemy202_move *s,uint8_t *p)
{
    unsigned substate=2;
    const int exhausted=md2_exhaustion_landed(s,p);
    const int take19_landed=registered_take19_landing(s,p);
    const int wall_landed = registered_take19_wall_transform(s, p);
    /* 254F64/25500C reach25FE30 for the same own MD3 EBC.
     * 25FE98 consumes the manager wait BEFORE testing dep/transform;
     * 25FEA8 tests raw1644 bit08000000, not00800000.
     * If no transform bit200 remains,25FED0 also returns false.
     * The caller commits death substate1 for either false result. */
    if (s->enemy && s->pending_ai_pc == 0x254450 && !s->pending_transform_resource &&
        s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
        half(p + 0x2f4) == 0x801 && p[0x2f6] == 3 && (p[0x2f7] == 1 || p[0x2f7] == 2) && !half(p + 0x54a) &&
        !(word(p + 0x16d4) & 0x1100000u) && !(word(p + 0x1644) & 0x08000000u) &&
        ((take19_landed && gh_r301_em70_square_air_row(s->runtime.motion)==0xebc) ||
         (word(p + 0x17b4) == 3 && gh_r101_md3_square_air_row(s->runtime.motion) == 0xebc) ||
         (p[0x2f7] == 2 && word(p + 0x17b4) == 50 && word(p + 0x17ac) > 0 && word(p + 0x17ac) <= 50 &&
          gh_r101_em0f_getup_resource(&s->runtime.motion->b) && bound_recovery_row(s, 0xebc) &&
          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]))) &&
        !invalid_registered_motion_witness(s)) {
      const int waiting = gh_enemy_manager_consume_wait_00294998(s->enemy->entry.b.init);
      if (waiting || !(word(p + 0x16d0) & 0x200u)) {
        enemy_decision(p, 2, 1, 0);
        return GH_ACTOR_MOTION_OK;
      }
    }

    /* 25FE98 consumes one wait before testing the dependent kind or
     * transformation bit. The original caller resumes at death substate 1. */
    if (take19_landed && !s->pending_transform_resource && !(word(p + 0x16d4) & 0x1100000u) &&
        !(word(p + 0x1644) & 0x800000u) && gh_enemy_manager_consume_wait_00294998(s->enemy->entry.b.init)) {
      enemy_decision(p, 2, 1, 0);
      return GH_ACTOR_MOTION_OK;
    }
    /* 254264 and 254308 both enter 25FE30. A nonzero manager wait
     * returns zero at 25FEB0 before transform choice or factory work.
     * The caller advances to phase 14 before the next suspendible step. */
    if (s->pending_ai_pc == 0x2508d8 && !s->pending_transform_resource && half(p + 0x2f4) == 0x401 &&
        p[0x2f6] == 5 && !half(p + 0x54a) && !(word(p + 0x16d4) & 0x1100000u) &&
        !(word(p + 0x1644) & 0x8000000u) &&
        (registered_late19_wall(s, p) || registered_r702_take19_wall(s,p)) &&
        gh_enemy_manager_consume_wait_00294998(s->enemy->entry.b.init)) {
      enemy_decision(p, 2, 1, 0);
      return GH_ACTOR_MOTION_OK;
    }
    if(s->pending_ai_pc==0x253de8&&!s->pending_transform_resource&&
       !(word(p+0x16d4)&0x1100000u)&&!(word(p+0x1644)&0x800000u)&&
       !half(p+0x54a)&&p[0x2f6]==1&&
       /* 25FE98 has no dependency test. The issued 5E0/5E8 owns
        * a lethal MD0/MD1 landing after its Give packet has expired. */
       (registered_em0f_fall(s,p)||registered_md2_knockdown(s,p)||registered_combo_fall(s,p)||registered_room363_fall(s,p)||
        (s->wait_resource.owner&&(registered_unarmed_fall(s,p)||north_lethal_fall(s,p)))||
        (registered_default_zero_hp_fall(s,p)&&registered_default_fall_call(s,p)))&&
       gh_enemy_manager_consume_wait_00294998(s->enemy->entry.b.init)){
        enemy_decision(p,2,1,0);
        return GH_ACTOR_MOTION_OK;
    }
    if(s->pending_transform_resource||((s->pending_ai_pc==0x253de8||exhausted||wall_landed||take19_landed)&&
       !(word(p+0x16d4)&0x100000u)&&!(word(p+0x1644)&0x800000u)&&(word(p+0x16d0)&0x200u))){
        int selected;
        const gh_actor_motion_status status=registered_transform(s,p,0x01000000,&selected);
        if(status)return status;
        substate=selected?2:1;
        s->pending_transform_resource=0;
        s->transform_submit_stage=0;
    }else if(!(word(p+0x16d4)&0x100000u)){
        if(word(p+0x1644)&0x800000u)substate=3;
        else {
            uint8_t *manager=s->enemy->entry.b.init->enemies;
            const gh_boot_work *work=s->enemy->entry.b.work;
            const int west=r100_at2_formation(work,p)||r100_at2_enemy(work,p)||
                (r100_west_em00_patrol(work,p)&&word(p+0x17b4)==80);
            if((word(p+0x16d4)&0x1000000u)||(word(p+0x16d0)&0x200u)||(manager[0x53e]&&!west)){
                return stop(s,0x25fe30,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            /* 294998 calls 2949C8 before the ordinary no-transform bit test. */
            (void)gh_enemy_manager_consume_wait_00294998(s->enemy->entry.b.init);
            substate=1;
        }
    }
    enemy_decision(p,2,substate,0);
    return GH_ACTOR_MOTION_OK;
}

/* 274E98 and 274150 both return zero in the rooms using this profile. */
/* The 220 table entries at 44036C and 44054C use the ordinary
 * 5E0/5E8 landing pair. The wait clip belongs to the first call only. */
static int registered_transform_wait_hit(const gh_enemy202_move *s,const uint8_t *p)
{
    /* The interrupted 257E90 invocation is still live after either
     * 20B630 outcome. Re-entry after 5E0 can change the wait row. */
    return runtime_motion_invocation(s,0,3,0,1,1)&&
        ((half(p+0x3ac)==8&&bound_recovery_row(s,0x1cf0))||
         (half(p+0x3ac)==0x208&&(bound_recovery_row(s,0x1ce8)||
          bound_recovery_row(s,0x1d48)||bound_recovery_row(s,0x1d40))));
}

static int registered_transform_fall(const gh_enemy202_move *s,const uint8_t *p)
{
  /* 253DE8 selects by the live dependency, side and276468. Placement
     * flags do not select its fall: keep the registered child/resource
     * identity and exact paid Take instead of an initializer-flag list. */
  if (!registered_devil_reaction_owner(s, p) || !positive_hp(p) ||
      word(p + 0x1644) != s->runtime.entry->request.flags ||
      (s->pending_ai_pc && s->pending_ai_pc != 0x253de8))
    return 0;
  if (s->state1_phase <= 10 && (half(p + 0x2f4) != 0x0701 || p[0x2f7] || p[0x2f6] > 1))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned flags = 2u * p[0x17c3];
  const unsigned row = (p[0x2f7] ^ p[0x17c3]) ? 0x5e8u : 0x5e0u;
  if (s->state1_phase == 7 && s->substate67_motion.active)
    return s->reaction_resource_offset == row &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + 4, 0, 5, flags, 1);
  if (s->state1_phase >= 8 || p[0x2f6])
    return gh_actor_motion_bound_transform_fall(m);
  const gh_title_player_view *source = NULL;
  /* 20BA3C and 20BFFC share the 5E0 knockdown. */
  if (gh_enemy_transform_critical_fall(m->b.model))
    return !gh_hitarea_object_last_hit_actor(&s->runtime.hitareas->units[0], &source) &&
           source == s->player;
  const int wait = registered_transform_wait_hit(s, p);
  const int landed = gh_actor_motion_bound_transform_fall(m);
  return (wait || landed) && (half(p + 0x3ac) & 8u) && word(p + 0x17b4) == 12 &&
         word(p + 0x17ac) == half(p + 0x54a) + 12u && word(p + 0x17ac) <= half(p + 0x548) &&
         !gh_hitarea_object_last_hit_actor(&s->runtime.hitareas->units[0], &source) && source == s->player;
}

static gh_actor_motion_status choose_after_knockdown_00274fe8(gh_enemy202_move *s,uint8_t *p)
{
    const float override=number(word(p+0x1734)),timer=number(word(p+0x17cc));
    /* 274E98 and 274150 exclude 220 before their respective AT queries.
     * 2750CC selects 26F1D8, never the generic 17C1/distance draw. */
    if(!s->enemy){
        const int landing=s->pending_ai_pc==0x24f638&&gh_actor_motion_bound_transform_recoil(s->runtime.motion,1);
        const int wall=s->pending_ai_pc==0x2508d8&&gh_actor_motion_bound_transform_wall(s->runtime.motion,1);
        const int fall=s->pending_ai_pc==0x253de8&&registered_transform_fall(s,p);
        if((!landing&&!wall&&!fall)||
           !positive_hp(p)||!isfinite(override)||!isfinite(timer))
            return stop(s,0x274fe8,GH_ACTOR_MOTION_UNSUPPORTED);
        enemy_decision(p,1,override>0?0x14:timer>0?0xd:0xe,0);
        if(override>0)put(p+0x54c,0x40a00000);
        return GH_ACTOR_MOTION_OK;
    }
    const float distance=number(word(p+0x618));
    if(!isfinite(override)||!isfinite(timer)||!isfinite(distance))
        return stop(s,0x274fe8,GH_ACTOR_MOTION_UNSUPPORTED);
    /*274FE8 calls274E98 before the override/17C1 test. The native
     * R700 MD2 wave uses the same real type12 units as2705D8. */
    if ((s->pending_ai_pc == 0x234d30 && s->substate67_stage == 174 &&
         gh_r700_wave_walk_binding(&s->runtime.motion->b) && word(p + 0x564) == 0x20f) ||
        /*24F638 calls the same274E98 before274FE8's live-HP choice.
         * The finished own E54/E5C, paid ledger and native Move stage
         * authenticate this original landing caller for both wave MDs. */
        (s->pending_ai_pc == 0x24f638 && s->state1_phase == 17 && word(p + 0x2f4) == 0x30301u &&
         positive_hp(p) && gh_r700_live_recoil19(&s->runtime.motion->b) &&
         gh_r702_19_bound_recoil(s->runtime.motion))) {
      gh_scene_at_manager *at = s->scene_jump_at;
      float point[3];
      if (!at || !at->ready || !position(&s->enemy->entry.object.view, point))
        return stop(s, 0x2c2638, GH_ACTOR_MOTION_UNSUPPORTED);
      gh_at_native_unit unit;
      if (gh_scene_at_first_unit_002c30c0(at, &unit))
        return stop(s, 0x2c30c0, GH_ACTOR_MOTION_UNSUPPORTED);
      size_t remaining = gh_scene_at_native_unit_count(at);
      while (unit.bytes) {
        const uint8_t *region = unit.bytes;
        if (!remaining-- || unit.size != 0x9c)
          return stop(s, 0x2c30c8, GH_ACTOR_MOTION_UNSUPPORTED);
        if ((region[0x34] & 1u) && region[0x35] == 12) {
          int inside = 0;
          if (word(region + 0x48))
            return stop(s, 0x2c1d68, GH_ACTOR_MOTION_UNSUPPORTED);
          if (gh_scene_at_region_contains_001f83e8(region + 4, point, &inside))
            return stop(s, 0x1f83e8, GH_ACTOR_MOTION_UNSUPPORTED);
          if (inside) {
            float center[3];
            if (gh_scene_at_center_002c0e78(unit, center))
              return stop(s, 0x2c0e78, GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(p + 0x580, center, sizeof(center));
            memcpy(p + 0x598, region + 0x10, 4);
            p[0x2f4] = p[0x2f6] = p[0x2f7] = 0;
            p[0x2f5] = 0x88;
            return GH_ACTOR_MOTION_OK;
          }
        }
        if (gh_scene_at_next_unit_002c30c8(at, unit, &unit))
          return stop(s, 0x2c30c8, GH_ACTOR_MOTION_UNSUPPORTED);
      }
    }
    int flip=override>0;
    if(!flip&&p[0x17c1]&&timer<=0&&distance<6.25f){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&s->enemy->entry.b.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        flip=(draw&3u)!=0;
    }
    enemy_decision(p,1,flip?0x14:0xd,0);
    if(flip)put(p+0x54c,0x40a00000);
    return GH_ACTOR_MOTION_OK;
}

/* A zero-HP Give12 on the already-issued landed death clip still calls
 * 24C0F0/253DE8. Take preserved zero in17AC, so a nonzero saved-HP test is
 * inappropriate here. Authenticate that exact prior C1 and published source;
 * 253F14/254090 then open ABC/AC4. Heat may have crossed a rank
 * boundary during Take, so use the outgoing B3C/B44 and its own side. */
static int registered_md2_zero_hp_restart(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||
    s->runtime.motion!=&s->enemy->motion.motion||
    !gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b)||
    !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model)||
    half(p+0x2f4)!=0x0701||p[0x2f6]||p[0x2f7]||p[0x17c3]>1||
    (p[0x17c3]&&(!s->runtime.entry->b.work||(!r102_gate_em0a(s->runtime.entry->b.work,p)&&
      !(s->runtime.entry->b.work->room==0x105&&half(p+0x3ac)==0x208))))||
    half(p+0x54a)||word(p+0x17ac)||word(p+0x17b4)!=12||
    (half(p+0x3ac)&0x12cu)!=8||
    (word(p+0x16d0)&0x80e020u)||(word(p+0x16d4)&0x180040u)||
    !gh_enemy_em0a_triangle_take(s->enemy,p))return 0;
 const gh_actor_motion *m=s->runtime.motion;const gh_object_view *r=&s->runtime.entry->resource;
 const gh_actor_motion_invocation *c=&m->original_call;
 const gh_title_player_view *source=NULL;
 const size_t row=(half(p+0x3ac)&0x200u)?0xb44:0xb3c;
 return r->file_extent>=0xb4c&&m->bound&&m->complete&&m->sequence_valid&&m->b.model->motion_owner==m&&
    !m->b.borrowed_resource_owner&&!m->b.borrowed_resource_entry&&!m->b.borrowed_resource_pools&&
    !m->b.borrowed_resource_handle&&!m->b.borrowed_resource_snapshot_known&&
    m->motion.bytes==r->bytes&&m->motion.size==r->file_extent&&
    m->motion.offset==word(r->bytes+row)&&m->sequence_offset==word(r->bytes+row+4)&&
    c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&
    c->resource==r->bytes&&c->resource_bytes==r->file_extent&&c->motion_offset==m->motion.offset&&
    c->candidate_offset==m->sequence_offset&&!c->start_frame_bits&&!m->start_frame_bits&&
    c->blend_frames==5&&m->blend_frames==5&&c->flags==2u*p[0x17c3]&&m->flags==c->flags&&
    (!p[0x17c3]||completed_interval_sample(m,p,1))&&
    !gh_hitarea_object_last_hit_actor(&s->enemy->hitareas.units[0],&source)&&source==s->player;
}

/* Matched20BEF4's stun probe selects07 for a published Give12 even
 * without SEQ100. The front, stun and landed reactions share the ABC row.
 * Retain the actual HP delta and issued C1, not a room/HP-specific exception. */
static int registered_md2_stunned_fall(const gh_enemy202_move *s,const uint8_t *p)
{
 const int grounded=half(p+0x3ac)==0x218;
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
    half(p+0x2f4)!=0x0701||p[0x2f6]||p[0x2f7]||p[0x17c3]>1||!positive_hp(p)||
    word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a)+12u||
    !isfinite(number(word(p+0x17cc)))||!(number(word(p+0x17cc))>0)||
    !(word(p+0x16d0)&0x80u)||(word(p+0x16d0)&0x80e020u)||
    (word(p+0x16d4)&0x180040u)||(!grounded&&(half(p+0x3ac)&0x12cu))||
    !gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b)||
    !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model)||
    !gh_enemy_em0a_triangle_take(s->enemy,p))return 0;
 const gh_actor_motion *m=s->runtime.motion;const gh_title_player_view *source=NULL;
 const unsigned mirror=p[0x17c3];
 const int prior=grounded?
    (bound_recovery_row(s,mirror?0xac4:0xabc)&&completed_registered_motion_call(s,0,5,2u*mirror)):
    (((bound_recovery_row(s,0x9d0)||bound_recovery_row(s,0x9d8))&&completed_registered_motion_call(s,0,2,2u*mirror))||
     ((!mirror||gate_md2_recovery(s,p))&&bound_recovery_row(s,0xadc)&&completed_registered_motion_call(s,0,3,2u*mirror)));
 return prior&&!m->b.borrowed_resource_owner&&!m->b.borrowed_resource_entry&&!m->b.borrowed_resource_pools&&
    !m->b.borrowed_resource_handle&&!m->b.borrowed_resource_snapshot_known&&
    !gh_hitarea_object_last_hit_actor(&s->enemy->hitareas.units[0],&source)&&source==s->player;
}

/* The ordinary lethal attack still owns its original sampled C1 until
 * 253DE8 replaces it. After open clears that receipt, authenticate the
 * pending AC4 invocation; later frames own the completed AC4 instead. */
static int registered_arena_md2_lethal_fall(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 if(!s->enemy||e!=&s->enemy->entry||m!=&s->enemy->motion.motion||e->object.view.bytes!=p||
    !r103_arena_em0a(e)||!own_motion_resource(&m->b)||
    !gh_effect_registered_em0a_charge_owner(m->b.model,&e->object.view)||
    invalid_registered_motion_witness(s)||!same_wait_resource(s,e))return 0;
 const uint8_t *descriptor=elf_span(s->elf,s->elf_bytes,0x3bf770,8);
 const uint8_t *back=elf_span(s->elf,s->elf_bytes,0x4404f4,4);
 if(!descriptor||half(descriptor)||half(descriptor+2)!=0xffff||word(descriptor+4)!=0x253de8||
    !back||word(back)!=0x254090)return 0;
 /* Phase1 never re-reads the first Take. A later 20A524 may replace
  * 17AC with zero while the same AC4 keeps playing; its completed C1
  * remains the authority after binding, including the direct-cue retry. */
 if(p[0x2f6]||s->state1_phase>=8)
  return half(p+0x2f4)==0x0701&&p[0x2f6]<=1&&!p[0x2f7]&&p[0x17c3]==1&&!half(p+0x54a)&&
    completed_registered_motion_call(s,0,5,2)&&bound_recovery_row(s,0xac4);
 /* Fresh and still-pending replacement calls retain their existing
  * positive-saved-HP/full-power admission; the native C1 gate is unchanged. */
 if(!gh_actor_motion_registered_arena_md2_lethal_fall(&m->b))return 0;
 const gh_actor_motion_call *call=&s->substate67_motion;
 if(s->state1_phase==7&&call->active&&!p[0x2f6])
  return s->reaction_resource_offset==0xac4&&
    gh_actor_motion_matches_pending_enemy_call(e,call,m,0xac4,0xac8,0,5,2,1);
 const gh_hitarea_object *body=&s->enemy->hitareas.units[0];
 const gh_title_player_view *source=NULL;gh_title_player_view *receiver=NULL;
 if(!s->enemy->hitareas.created[0]||!body->bytes||body->size<0x64||body->fallback||body->group!=2||
    body->state!=e->b.init||gh_hitarea_object_actor(body,&receiver)||receiver!=&e->object.view||
    gh_hitarea_object_last_hit_actor(body,&source)||source!=s->player||!source||!source->bytes||source->size<0x15f8||
    source->original_vtable214!=0x41d220||word(source->bytes+0x214)!=0x41d220||half(source->bytes+0x2fe)!=0x100||
    word(body->bytes+0x40)||half(body->bytes+0x44)!=10||half(body->bytes+0x46)!=0x12||
    word(body->bytes+0x4c)!=12||word(body->bytes+0x60)!=3||(half(p+0x3ac)&0x100u)||
    p[0x436]||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames)||
    !completed_registered_motion_call(s,0,10,2))return 0;
 return (bound_recovery_row(s,0x8cc)&&completed_interval_sample(m,p,5))||
        (bound_recovery_row(s,0x8e4)&&completed_interval_sample(m,p,7));
}

/* The registered own-MD2 Triangle receiver reaches selector07. The user's
 * ELF maps dep20A through440300/4404E0 to ABC/AC4; this is not the B4C
 * scenery fall. The north MD2 can be interrupted on either side. */
static int registered_md2_knockdown(const gh_enemy202_move *s,const uint8_t *p)
{
    if(registered_arena_md2_lethal_fall(s,p))return 1;
    if(!s->enemy||s->runtime.entry!=&s->enemy->entry||
       s->runtime.motion!=&s->enemy->motion.motion||
       !gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b)||
       half(p+0x2f4)!=0x0701||p[0x2f6]>1||p[0x2f7]||p[0x17c3]>1)return 0;
    const int mirrored=p[0x17c3]!=0;
    const int side=s->runtime.entry->request.appearance==6&&
        gh_enemy_entry_model_is_r101_slide_owner(&s->runtime.entry->initialize.model.model);
    if(mirrored){
        const gh_enemy_entry *owner=s->runtime.entry;
        if(!owner->b.work||owner->resource.file_extent<0xacc)return 0;
        const int north=owner->b.work->room==0x101&&owner->request.entry_number==20&&positive_hp(p);
        const int street=owner->b.work->room==0x105&&heat_category(s)==2&&
            (p[0x2f6]||gh_enemy_r105_md2_interrupted_melee(s->enemy)||
             (positive_hp(p)&&registered_md2_stunned_fall(s,p))||
             /* The outgoing get-up also owns a lethal 28FB88 debit.
              * Check the saved HP and the Triangle source below. */
             gh_enemy_md2_grounded_getup(s->enemy,2)||
             (s->pending_ai_pc==0x253de8&&s->state1_phase>=8&&s->reaction_resource_offset==0xac4&&
              bound_recovery_row(s,0xac4)&&completed_registered_motion_call(s,0,5,2)));
        const int gate=gate_md2_recovery(s,p)&&(p[0x2f6]||registered_md2_stunned_fall(s,p)||
            (word(p+0x17b4)==24&&half(p+0x3ac)==0x900&&bound_recovery_row(s,0x8fc)&&
             completed_registered_motion_call(s,0,3,2)&&completed_interval_sample(s->runtime.motion,p,4)));
        /* The first lethal rank2 R102 catch can still own a mirrored
         *918 attack or an idle C1.253EC0 reads17C3 before254090 installs
         *AC4; requiring an already-bound AC4 here would be circular. */
        const int gate_lethal = gate_md2_recovery_owner(s, p) && heat_category(s) == 2 && !p[0x2f6] &&
                                !half(p + 0x54a) && !half(p + 0x3ac) && word(p + 0x17ac) > 0 &&
                                word(p + 0x17ac) <= 12 && word(p + 0x17ac) <= half(p + 0x548) &&
                                word(p + 0x17b4) == 12 && !p[0x622] &&
                                gh_enemy_em0a_triangle_take(s->enemy, p);
        if (!north && !street && !gate && !gate_lethal && !side && !registered_md2_zero_hp_restart(s, p))
          return 0;
    }
    const uint8_t *descriptor=elf_span(s->elf,s->elf_bytes,0x3bf770,8);
    const uint8_t *front=elf_span(s->elf,s->elf_bytes,0x440314,4);
    const uint8_t *back=elf_span(s->elf,s->elf_bytes,0x4404f4,4);
    if(!descriptor||half(descriptor)||half(descriptor+2)!=0xffff||word(descriptor+4)!=0x253de8||
       !front||word(front)!=0x253f14||!back||word(back)!=0x254090)return 0;
    if(!p[0x2f6]){
        const gh_title_player_view *source=NULL;
        /* 28FB88 clamps HP at zero but preserves the full selected
         * power. A living interrupted get-up preserves the unscaled debit. */
        const uint32_t saved=word(p+0x17ac),power=word(p+0x17b4);
        const int amplified=positive_hp(p)&&
            ((power==24&&saved==half(p+0x54a)+24u)||
             ((power==24||power==12)&&gh_enemy_md2_heat_reaction(s->enemy,s->player)));
        const int lethal=!half(p+0x54a)&&power==12&&saved<=power&&
            (saved||registered_md2_zero_hp_restart(s,p));
        const int rise=positive_hp(p)&&power==12&&saved==half(p+0x54a)+12u&&
            saved<=half(p+0x548)&&gh_enemy_md2_grounded_getup(s->enemy,heat_category(s));
        /* A declined 20B630 leaves the old falling call and its
         * sampled SEQ218 alive until 253DE8 issues the restart. */
        const int retake=side&&half(p+0x3ac)==0x218&&power==12&&saved&&saved<=half(p+0x548)&&
            half(p+0x54a)==(saved>12?saved-12:0)&&word(p+0x16d0)==0x24200002u&&
            word(p+0x16d4)==0x08000000u&&bound_recovery_row(s,mirrored?0xac4:0xabc)&&
            completed_registered_motion_call(s,0,5,2u*mirrored)&&completed_fall_sample(s->runtime.motion,p);
        /* After 20B630 declines the recovery, 208BE0 clears the attack
         * latch. Until 253DE8 starts ABC, the previous grounded sample
         * can belong to either the charge landing or the last fall. */
        const gh_enemy_entry *e = s->runtime.entry;
        const int opening =
            !mirrored && e->b.work && e->b.work->room == 0x100 && !e->request.entry_number &&
            e->request.appearance == 3 && heat_category(s) == 1 && !half(p + 0x640) && p[0x1650] == 3 &&
            positive_hp(p) && power == 12 && saved == half(p + 0x54a) + 12u && saved <= half(p + 0x548) &&
            word(p + 0x16d0) == 0x04200002u && word(p + 0x16d4) == 0x08000000u &&
            ((half(p + 0x3ac) == 8 && bound_recovery_row(s, 0xc20) &&
              completed_registered_motion_call(s, 0, 3, 0) &&
              completed_interval_sample(s->runtime.motion, p, 2)) ||
             (half(p + 0x3ac) == 0x218 && bound_recovery_row(s, 0xabc) &&
              completed_registered_motion_call(s, 0, 5, 0) && completed_fall_sample(s->runtime.motion, p)));
        return (amplified || lethal || rise || retake || opening || gate_md2_retake(s, p, 0x218, 12) ||
                registered_md2_stunned_fall(s, p)) &&
               gh_enemy_em0a_triangle_take(s->enemy, p) &&
               !gh_hitarea_object_last_hit_actor(&s->enemy->hitareas.units[0], &source) &&
               source == s->player;
    }
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_object_view *resource=&s->runtime.entry->resource;
    return motion->bound&&motion->complete&&motion->sequence_valid&&
        motion->motion.bytes==resource->bytes&&motion->motion.size==resource->file_extent&&
        motion->motion.offset==word(resource->bytes+(mirrored?0xac4:0xabc))&&
        motion->sequence_offset==word(resource->bytes+(mirrored?0xac8:0xac0))&&
        (!mirrored||completed_registered_motion_call(s,0,5,2));
}

/* 254028 and 2541A4 release the interrupted swing before the EST
 * and voice. A retry at or beyond that point belongs to the issued
 * fall rather than the old Take packet. */
static int registered_default_fall_call(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const unsigned mirror=p[0x17c3],row=mirror?0x5e8:0x5e0,flags=mirror?2:0;
    if(s->state1_phase==8&&s->death_effect_create.active){
        const gh_effect_create_call *fx=&s->death_effect_create;
        const gh_effect_create_request *r=&fx->request;
        if(r->actor!=&entry->object.view||r->bank!=0x58||r->index!=0x2fu+mirror||
           r->mode||r->selector!=-1||fx->configuration_death_part_zero!=2||
           fx->configuration_nested_flags!=(mirror?0x80u:0))return 0;
    }
    if(p[0x2f6]||(s->state1_phase>=8&&s->state1_phase<=16))
        return bound_recovery_row(s,row)&&completed_registered_motion_call(s,0,5,flags);
    const gh_actor_motion_call *call=&s->substate67_motion;
    return s->state1_phase==7&&call->active&&recovery_call_has_row(s,row)&&
        call->release_previous&&!call->start_frame_bits&&call->blend_frames==5&&
        call->flags==flags&&call->next.model==s->runtime.motion->b.model&&
        call->next.work==entry->b.work&&own_motion_resource(&call->next)&&
        call->next.resource_bytes==entry->resource.file_extent;
}

/* 253E38 skips the drop draw with no attachment. Both MD0 and MD1
 * use 5E0/5E8. The original Take owns the opening, the pending or
 * completed fall call owns subsequent steps even after the Give expires. */
static int registered_unarmed_fall(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!registered_unarmed_recovery(s,p))return 0;
    const int selected=s->pending_ai_pc==0x253de8&&s->state1_phase>=11&&!p[0x2f6]&&
        (half(p+0x2f4)==0x0d01||half(p+0x2f4)==0x1401);
    if(!selected&&half(p+0x2f4)!=0x0701&&!registered_landing_selected(s,p))return 0;
    if(p[0x2f6]||s->state1_phase>=7)return registered_default_fall_call(s,p);
    return s->runtime.entry->request.dependency_kind==0x200?
        gh_enemy_em00_unarmed_knockdown(s->enemy,s->player):
        gh_enemy_em03_unarmed_knockdown(s->enemy,s->player);
}

/* 253DE8 and 25E630 retain the same owner across release, rebind
 * and detach. A suspended detach is validated by the drop operation. */
static int registered_combo_recovery(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_entry *entry=s->runtime.entry;
    if (!enemy || entry != &enemy->entry)
      return 0;
    /* Revalidate the actual model generation. The binding for an
     * issued 361 can be older than the current placement flags. */
    const unsigned dep = entry->request.dependency_kind;
    const int owner = dep == 0x203 ? gh_registered_em03_owner361(entry)
                                   : dep == 0x202 && !half(p + 0x54a) && !p[0x17c3] &&
                                         gh_registered_plain_pickup_owner(entry, s->runtime.motion);
    return owner && s->runtime.motion == &enemy->motion.motion && s->runtime.timers == &enemy->timers &&
           entry->object.view.bytes == p && p[0x17c3] <= 1 && !invalid_registered_motion_witness(s) &&
           same_wait_resource(s, entry) && p[0x2f6] <= 1 && !p[0x2f7] && !word(p + 0x6ec) &&
           !word(p + 0x6f0) && !word(p + 0x708);
}

/* Both 202 and 203 are below the switch bounds at 253E40 and 253ED8.
 * A live attachment takes the same one-in-four drop probe, then the
 * same 5E0/5E8 selection regardless of whether the weapon dropped. */
static int registered_combo_fall(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *enemy = s->enemy;
  const gh_enemy_entry *entry = s->runtime.entry;
  if (!enemy || entry != &enemy->entry || entry->resource.file_extent < 0x5f0)
    return 0;
  const int md4 = entry->request.dependency_kind == 0x202;
  if (!registered_combo_recovery(s, p))
    return 0;
  const unsigned hp = half(p + 0x54a), prior = word(p + 0x17ac), power = word(p + 0x17b4);
  /* 20A524 snapshots the current HP, including zero during a
     * subsequent hit on the death clip. The live Take and the issued
     * 25EDF4 sample below must both identify that second contact. */
  if (prior > half(p + 0x548) ||
      (hp ? (!positive_hp(p) || (power != 24 && power != 12) || prior != hp + power)
          : (power != 12 || prior > 12 || p[0x17c3])))
    return 0;
  const int selected =
      s->pending_ai_pc == 0x253de8 && s->state1_phase >= 11 && !p[0x2f6] &&
      (hp ? (half(p + 0x2f4) == 0x0d01 || half(p + 0x2f4) == 0x1401) : half(p + 0x2f4) == 0x0102);
  if (half(p + 0x2f4) != 0x0701 && !selected)
    return 0;
  const gh_enemy_timers *t = &enemy->timers;
  if (t->room_weapon_handle || t->room_weapon_factory || t->room_weapon_stage ||
      (t->room_weapon_drop_stage && s->state1_phase != 18))
    return 0;
  const int attached =
      md4 ? t->held && !t->loose && gh_registered_em02_held363(entry, gh_enemy_timers_held_weapon(t))
          : registered_md1_attached(entry, t);
  if (s->state1_phase == 18)
    return attached ||
           (t->room_weapon_drop_stage == 3 && t->room_weapon_drop_enemy == entry && t->held && !t->loose);
  if (!attached) {
    const gh_enemy_weapon_init *loose = gh_enemy_timers_loose_weapon_runtime(t);
    if (t->held ||
        !(md4 ? gh_registered_em02_loose363(entry, loose) : gh_registered_em03_loose361(entry, loose)))
      return 0;
  }
  if (!p[0x2f6] && s->state1_phase <= 6)
    return (attached ? prior != 0 : md4 && !prior) && s->damage.phase == 12 && s->damage.reacted &&
           s->damage.effect == 0x12 && s->runtime.hitareas == &enemy->hitareas &&
           gh_enemy_attached_combo_knockdown(enemy, s->player);
  if (s->state1_phase == 19)
    return !p[0x2f6];
  return registered_default_fall_call(s, p);
}

/* The interrupted C1 belongs to the hit and initial fall. After the
 * fall has been bound, the damage ledger survives through 25EDF4. */
static int balcony_lethal_ledger(const uint8_t *p)
{
    const unsigned power=word(p+0x17b4),prior=word(p+0x17ac);
    /* Heat can leave a clamped loss of 13..24 with Give12. At
     * entry 701 must prove the heated hit. After the fall binds,
     * the retained motion and death calls can outlive Heat. */
    return !half(p+0x54a)&&prior<=half(p+0x548)&&prior<=24&&
        ((power==12&&(prior<=12||(!p[0x622]&&p[0x17b8]==2)))||(power==24&&prior));
}

/* 253EB8 XORs the zero variant with 17C3. The two dep227 entries
 * select 253F04 or 254080, and 276468 maps the same bit to C1 flag 2.
 * This owner is unarmed, so the drop draw at 253E6C does not run. */
static int registered_card_knockdown(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const int released=gh_enemy_em27_unarmed_exchange(s->enemy)&&
        ((word(p+0x16d4)==0x08000001&&word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)+12u)||
         (word(p+0x16d4)==0x08000000&&
          ((!half(p+0x54a)&&word(p+0x17b4)==12&&word(p+0x17ac)<=12u&&
             (word(p+0x17ac)||word(p+0x2f4)==0x10701||word(p+0x2f4)==0x701))||
           (word(p+0x17b4)==24&&word(p+0x17ac)==half(p+0x54a)+24u)||
           (word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)+12u&&
            (word(p+0x2f4)==0x10701||number(word(p+0x17cc))>0)))));
    if(!s->enemy||word(p+0x564)!=0x227||p[0x17c3]>1||p[0x2f7]||
       (!registered_unarmed16_owner(s,p)&&!registered_balcony_unarmed(s,p))||
       s->runtime.motion!=&s->enemy->motion.motion||
       !same_wait_resource(s,entry)||word(p+0x6f0)||word(p+0x708)||
       (!released&&!gh_enemy_em27_knockdown_owner(&entry->initialize.model.model)))return 0;
    /* 20A178 can replace the damage packet without restarting 253DE8.
     * A fresh Give12 must prove a live stun or grounded get-up.
     * After release the pending or completed fall owns the call. */
    const unsigned power=word(p+0x17b4),before=word(p+0x17ac),hp=half(p+0x54a);
    const int carrier_fall=power==12&&before<=12&&word(p+0x560)==0x3e3&&
        gh_effect_registered_r101_em27_short_owner(&entry->initialize.model.model,&entry->object.view)&&
        ((word(p+0x2f4)==0x10701u&&registered_default_fall_call(s,p))||
         (word(p+0x2f4)==0x701u&&!before));
    const int lethal=!hp&&!p[0x622]&&(carrier_fall||north_lethal_fall(s,p)||(gh_enemy_entry_has_exchange_item(entry)&&
        ((power==12&&before<=12&&(before||word(p+0x2f4)==0x10701||word(p+0x2f4)==0x701)&&
          (released||gh_enemy_entry_model_is_r105_em27(&entry->initialize.model.model)))||
         (registered_balcony_unarmed(s,p)&&balcony_lethal_ledger(p)&&
          ((word(p+0x2f4)==0x10701&&registered_default_fall_call(s,p))||
           word(p+0x2f4)==0x701)))));
    if(!positive_hp(p)&&!lethal)return 0;
    if(lethal&&power==12&&before>12&&word(p+0x2f4)==0x701&&s->state1_phase<=6&&
       !gh_enemy_r105_kick_fall(s->enemy))return 0;
    /* The CORE01 request tests timers 15/10. The same lethal swing
     * reaches 24C0F0 with 14/9 and must validate its motion instead. */
    const int critical=hp&&power==24&&(before==hp+24||before==hp+48);
    /* 28FCB0 doubles the HP loss during Heat. The power in 17B4
     * survives release even when the player has since left Heat. */
    const int heated=heated_kick_loss(p)&&
        (registered_balcony_unarmed(s,p)||registered_r101_reaction_exchange(s,p)||(word(p+0x560)==0x3e3&&
         gh_effect_registered_r101_em27_short_owner(&entry->initialize.model.model,&entry->object.view)));
    const int follow=lethal||(power==12&&before==hp+12)||heated;
    if(before>half(p+0x548)||(!critical&&!follow))return 0;
    const int selected=s->pending_ai_pc==0x253de8&&s->state1_phase>=11&&!p[0x2f6]&&
        (half(p+0x2f4)==0x0d01||half(p+0x2f4)==0x1401);
    const unsigned mirror=p[0x17c3],row=mirror?0x5e8:0x5e0;
    const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,mirror?0x440568:0x440388,4);
    if((half(p+0x2f4)!=0x701&&!selected)||p[0x2f6]>1||!leaf||
       word(leaf)!=(mirror?0x254080:0x253f04)||entry->resource.file_extent<row+8u)return 0;
    if(selected||p[0x2f6])return registered_default_fall_call(s,p);
    if(s->state1_phase>=7&&s->state1_phase<=16){
        const float timer=number(word(p+0x17cc));
        const int street=word(p+0x560)==0x3e3&&power==12&&before==hp+12&&
            gh_effect_registered_r101_em27_short_owner(&entry->initialize.model.model,&entry->object.view);
        const int interrupted=follow&&(heated||street||(lethal&&carrier_fall)||gh_enemy_entry_has_exchange_item(entry))&&isfinite(timer)&&
            !!(word(p+0x16d0)&0x80u)==(timer>0)&&s->reaction_resource_offset==row;
        return (critical||interrupted||(lethal&&power==24&&s->reaction_resource_offset==row))&&
            registered_default_fall_call(s,p);
    }
    const gh_title_player_view *source=NULL;
    /* 20A178 can knock a stunned EM04 out of either front recoil.
     * The next C1 consumes the same 5E0/5E8 pair as a placed EM27. */
    const int interrupted=follow&&registered_balcony_unarmed(s,p)&&
        (word(p+0x16d0)&0x80u)&&number(word(p+0x17cc))>0&&
        gh_enemy_balcony_strike_post(s->enemy,s->player)&&
        (registered_card_front_clip(s,p)||
         (bound_recovery_row(s,0x5f0)&&completed_registered_motion_call(s,0,3,2u*mirror))||
         /* 20BEF4 observes the live26F120 timer on another Give12.
          * 20BFFC selects0701 while the rear540 C1 is still attached. */
         (word(p+0x16d0)==0x04200082u&&word(p+0x16d4)==0x08000000u&&
          isfinite(number(word(p+0x17cc)))&&bound_recovery_row(s,0x540)&&
          completed_registered_motion_call(s,0,2,0x40u|2u*mirror)&&
          s->runtime.motion->motion.frames==39&&!p[0x436]&&!half(p+0x3ac)&&
          completed_interval_sample(s->runtime.motion,p,1)&&gh_actor_motion_fast_cursor(s->runtime.motion,p,32)));
    return s->state1_phase<=6&&(critical?gh_enemy_em27_critical_post(&entry->initialize.model.model):
        interrupted||north_lethal_fall(s,p)||gh_enemy_em27_street_stun_sample(s->enemy,p,1)||
        gh_enemy_r105_kick_fall(s->enemy)||
        (released&&word(p+0x2f4)==0x701&&(word(p+0x16d0)==0x04200082||
          /* 2090C4 clears 16EC on death and retains behavior bit 800. */
          (lethal&&word(p+0x16d0)==0x04200802&&!word(p+0x16ec))||
          (word(p+0x16d0)==0x04200882&&word(p+0x16ec)&&word(p+0x16ec)<=150))&&
         ((lethal&&before&&half(p+0x3ac)==0x8c0&&number(word(p+0x17cc))<=0&&
           bound_recovery_row(s,0x138)&&completed_registered_motion_call(s,0,10,2u*mirror)&&
           completed_interval_sample(s->runtime.motion,p,8))||
          /* 20BB80 also interrupts the 50C grab before the active window.
           * 2090C4 clears the pressure timer before this first Move. */
          (lethal&&before&&number(word(p+0x17cc))<=0&&bound_recovery_row(s,0x50c)&&
           s->runtime.motion->motion.frames==61&&s->runtime.motion->sequence_time>=0&&
           s->runtime.motion->sequence_time<20&&half(p+0x3ac)==(s->runtime.motion->sequence_time<10?0:0x800)&&
           completed_registered_motion_call(s,0,10,2u*mirror)&&completed_interval_sample(s->runtime.motion,p,4))||
          (bound_recovery_row(s,0x358)&&completed_registered_motion_call(s,0,10,2u*mirror)&&
           half(p+0x3ac)==0x208&&completed_interval_sample(s->runtime.motion,p,2))||
          (number(word(p+0x17cc))>0&&bound_recovery_row(s,0x5f0)&&
           completed_registered_motion_call(s,0,3,2u*mirror)&&completed_interval_sample(s->runtime.motion,p,0))))||
        (heated&&entry->b.init->heat[0x10]&&
         ((bound_recovery_row(s,0x5f0)&&completed_registered_motion_call(s,0,3,2u*mirror))||
          ((registered_balcony_unarmed(s,p)||registered_r101_reaction_exchange(s,p))&&half(p+0x3ac)==0x218&&bound_recovery_row(s,row)&&
           completed_registered_motion_call(s,0,5,2u*mirror)))))&&
        gh_enemy_em27_triangle_take(s->enemy,p)&&
        !gh_hitarea_object_last_hit_actor(&s->enemy->hitareas.units[0],&source)&&source==s->player;
}

/* 23566C has already selected the grab SEQ before the lethal hit.
 * Read that binding, since the attacker's rank can change before Move.
 * Both 1B50 and 1B54 open their first contact interval at frame 26. */
static int lethal_twin_grab_windup(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    const gh_object_view *r=&s->runtime.entry->resource;
    if(!gh_twin_grab_intervals(m,p)||r->file_extent<0x1b58||
       m->motion.offset!=word(r->bytes+0x1b4c)||!(m->sequence_time>=0&&m->sequence_time<26)||
       !completed_registered_motion_call(s,0,10,2u*p[0x17c3]))return 0;
    const int fast=m->sequence_offset==word(r->bytes+0x1b54);
    if(fast?!gh_twin_fast_sample(m):
       (m->sequence_offset!=word(r->bytes+0x1b50)||m->step_dt!=1))return 0;
    float next;
    return gh_twin_next_cursor(m,&next)&&word(p+0x430)==bits(next);
}

/* 230EC8 can leave the completed 1A98 recovery on C1 while the next
 * selector changes to 4B00p0. 20B798 replaces only the action by0701;
 * 253DE8 dispatches the same mirror at zero HP. */
static int lethal_twin_pair_recovery(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    uint16_t count,flags;
    const uint8_t *span=gh_twin_sample_intervals(m,p,1,&count,&flags);
    static const uint16_t interval[]={26,27,1,0};
    float next;
    return span&&count==1&&!flags&&!p[0x436]&&m->motion.frames==73&&
        m->sequence_time>27&&m->sequence_time<72&&m->step_dt==1&&
        !memcmp(span,interval,sizeof(interval))&&bound_recovery_row(s,0x1a98)&&
        completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
        gh_twin_next_cursor(m,&next)&&word(p+0x430)==bits(next);
}

/* 21FF40 issues EM14's normal 1B24 combo before its first punch.
 * A lethal Triangle changes only the action to 0701: retain the sampled
 * SEQ800 and the completed original C1 until 253DE8 issues the fall.
 * The fast adjacent SEQ and EM15's different combo remain separate. */
static int lethal_twin_combo_windup(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  const gh_object_view *r = &s->runtime.entry->resource;
  float next;
  return !half(p + 0x640) && half(p + 0x3ac) == 0x800 && r->file_extent >= 0x1b30 &&
         m->sequence_offset == word(r->bytes + 0x1b28) && m->step_dt == 1 &&
         gh_twin_combo_sample(m, p, 0, 0) && gh_twin_next_cursor(m, &next) && word(p + 0x430) == bits(next);
}

/* 253EB8 XORs variant zero with the retained mirror. The two tables
 * select 253F04 (5E0, 58:2F) or 254080 (5E8, 58:30) for both twins.
 * The hit packet belongs to the transition only. Later ticks follow the
 * issued fall, even if the hitarea service has already cleared that packet. */
static int registered_em14_knockdown(const gh_enemy202_move *s,const uint8_t *p)
{
    const unsigned stamp=half(p+0x640),power=word(p+0x17b4);
    const int selected=s->pending_ai_pc==0x253de8&&s->state1_phase>=11&&!p[0x2f6]&&
        (half(p+0x2f4)==0x0d01||half(p+0x2f4)==0x1401);
    if((half(p+0x2f4)!=0x0701&&!selected)||p[0x2f6]>1||stamp>1||
       !registered_boss_reaction_owner(s,p)||s->runtime.entry->initialize.model.occurrence!=3u+stamp||
       !same_wait_resource(s,s->runtime.entry)||
       !(gh_twin_live_fall_damage(p)||gh_twin_lethal_fall_damage(p)))return 0;
    const unsigned mirror=p[0x17c3],row=mirror?0x5e8:0x5e0,flags=mirror?2:0;
    const uint8_t *desc=elf_span(s->elf,s->elf_bytes,0x3bf770,8);
    const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,(mirror?0x44051c:0x44033c)+4u*stamp,4);
    if(!desc||half(desc)||half(desc+2)!=0xffff||word(desc+4)!=0x253de8||
       !leaf||word(leaf)!=(mirror?0x254080:0x253f04))return 0;
    if(p[0x2f6]||(s->state1_phase>=8&&s->state1_phase<=16))
        return bound_recovery_row(s,row)&&completed_registered_motion_call(s,0,5,flags);
    const gh_actor_motion_call *call=&s->substate67_motion;
    if(s->state1_phase==7&&call->active){
        const gh_object_view *r=&s->runtime.entry->resource;
        return r->file_extent>=row+8u&&recovery_call_has_row(s,row)&&
            call->next.model==s->runtime.motion->b.model&&call->next.work==s->runtime.entry->b.work&&
            call->next.resource_bytes==r->file_extent&&
            !call->start_frame_bits&&call->blend_frames==5&&call->flags==flags&&call->release_previous;
    }
    if(!gh_enemy_em14_triangle_contact(s->enemy,s->player))return 0;
    if(!positive_hp(p)){
        /* Death zeros 16EC in 2090C4 before 268788 releases the
         * mode-five effect. Either 24DD10 or 23566C can still own C1. */
        if(word(p+0x16d0)==0x04200802u&&word(p+0x16d4)==0x08001000u)
            return !word(p+0x16ec)&&word(p+0x17ac)&&half(p+0x17ca)>0&&half(p+0x17ca)<=10&&
                (boss_counter_front_recoil(s,p)||lethal_twin_grab_windup(s,p));
        /* Only the interrupted 368 can carry its active stun through
         * this lethal rise. Other lethal predecessors keep their own flags. */
        if(half(p+0x3ac)==0x208&&word(p+0x17ac))
            return word(p+0x16d4)==0x08001000u&&completed_registered_motion_call(s,0,10,flags)&&
                gh_twin_lethal_rise_sample(s->runtime.motion,p,word(p+0x16d0));
        /* 214298's turn leaves status bit0 set and behavior bit1 clear.
         * Take replaces only the action, so the same registered 10CC/10D4
         * C1 certified by the counter path still precedes this lethal fall. */
        /* 24C0F0 sets bit 1 before dispatching to 253DE8. Validate
         * both sides of that transition against the same interrupted turn. */
        const int dispatched = s->state1_phase == 6 && s->pending_ai_pc == 0x253de8;
        if (word(p + 0x16d0) == (dispatched ? 0x04200002u : 0x04200000u) &&
            word(p + 0x16d4) == 0x08001001u && !half(p + 0x3ac) && word(p + 0x17ac) &&
            s->runtime.motion->blend_frames == 5) {
          const gh_actor_motion *m = s->runtime.motion;
          const size_t seq = m->sequence_offset;
          const gh_object_view *r = &s->runtime.entry->resource;
          return !word(p + 0x16ec) && !p[0x436] && r->file_extent >= 40 && seq <= r->file_extent - 40 &&
                 word(r->bytes + seq + 8) == 0x00010020u && half(r->bytes + seq + 32) == 0 &&
                 half(r->bytes + seq + 34) == 16 && word(r->bytes + seq + 36) == bits(m->step_dt) &&
                 boss_counter_interrupted_motion(s, p, 0);
        }
        /* 253EC0 still reads the mirror at zero HP. */
        if(word(p+0x16d4)!=0x08001000u)return 0;
        /* 20B798 restarts the fall after a published hit on 0102p1.
         * At zero prior HP only that interrupted death can start 0701. */
        if(!word(p+0x17ac))return gh_twin_lethal_stun(s->runtime.motion,p,word(p+0x16d0)&~0x1000u)&&
            completed_registered_motion_call(s,0,5,flags)&&gh_actor_motion_twin_death_sample(s->runtime.motion,p);
        if((word(p+0x16d0)&~0x1000u)!=0x04200002u)return 0;
        /* 20B798 can restart the just-interrupted fall at zero HP.
         * The live landed C1 still owns SEQ218 until 253DE8 replaces it. */
        if(half(p+0x3ac)==0x218&&word(p+0x17b4)==12)
            return completed_registered_motion_call(s,0,5,flags)&&
                gh_actor_motion_twin_contact_sample(s->runtime.motion,p,row,1);
        if(s->runtime.motion->blend_frames==2)return boss_counter_front_recoil(s,p);
        /* 20B798 already replaced 0A00. A lethal Give12 can also
         * interrupt 214DE0's variant-one rear evade before frame 16.
         * Recheck its issued EC/F0 and live sample before 253DE8. */
        if(s->runtime.motion->blend_frames==3)
            return !(word(p+0x16d0)&0x1000u)&&!word(p+0x16ec)&&
                completed_registered_motion_call(s,0,3,0x40u|flags)&&
                gh_twin_rear_evade_sample(s->runtime.motion,p);
        if(!half(p+0x3ac))return heat_category(s)&&(lethal_twin_grab_windup(s,p)||lethal_twin_pair_recovery(s,p));
        return completed_registered_motion_call(s,0,10,flags)&&
            (gh_actor_motion_twin_attack_window(s->runtime.motion,p,0,0)||
             gh_actor_motion_twin_attack_window(s->runtime.motion,p,1,0)||
             lethal_twin_combo_windup(s,p));
    }
    if(power==((half(p+0x3ac)&0x100u)?24u:12u)&&(half(p+0x3ac)&0x820u)==0x820u)
        return completed_registered_motion_call(s,0,5,flags)&&
            gh_actor_motion_twin_formation_sample(s->runtime.motion,p);
    if(power==12&&(half(p+0x3ac)&8u)&&gh_twin_pincer_sample(s->runtime.motion,p,1))
        return completed_registered_motion_call(s,0,5,flags);
    if(power==12&&half(p+0x3ac)==0x20&&gh_twin_flank_exit_air(s->runtime.motion,p))
        return registered_motion_invocation(s,0,3,0,1,0);
    if(power==12&&half(p+0x3ac)==0x21&&gh_twin_pincer_sample(s->runtime.motion,p,0))
        return registered_motion_invocation(s,0,0,0,1,0);
    if(power==12&&(half(p+0x3ac)&0x20u))
        return completed_registered_motion_call(s,0,0,0)&&
            gh_actor_motion_twin_flank_sample(s->runtime.motion,p);
    if(power==12&&half(p+0x3ac)==0x218){
        /* 20B798 can restart 0701 from the end of the preceding fall,
         * including 0D01p0 before the first 257948 call. The 20905C
         * timer mask clears 1000 before dispatch; 253E14 sets it again. */
        /* 268508 manages the stagger marker independently. An earlier
         * Heat knockdown can reach the follow-up without creating it. */
        const uint32_t behavior=word(p+0x16d0)&~0x1000u;
        return gh_twin_recovery_flags(s->runtime.motion,p,behavior,
            gh_twin_heat_fall_damage(p)&&!(behavior&0x80u)?0x04200002u:0x04200082u)&&
            word(p+0x16d4)==0x08001000u&&
            isfinite(number(word(p+0x17cc)))&&completed_registered_motion_call(s,0,5,flags)&&
            gh_actor_motion_twin_contact_sample(s->runtime.motion,p,row,1);
    }
    if(power==12&&half(p+0x3ac)==8){
        const uint8_t *rise=elf_span(s->elf,s->elf_bytes,0x442478+4u*stamp,4);
        return rise&&word(rise)==0x2579c0&&word(p+0x16d4)==0x08001000u&&
            (word(p+0x16d0)&~0x1000u)==0x04200002u&&
            completed_registered_motion_call(s,0,10,flags)&&gh_twin_radial_rise_sample(s->runtime.motion,p);
    }
    if(power==12&&half(p+0x3ac)==0x208){
        /* 20B798 -> 20CA90 has already replaced 0D01 by 0701p0.
         * The 358/368 binding still identifies the interrupted get-up. */
        const uint8_t *rise=elf_span(s->elf,s->elf_bytes,0x442478+4u*stamp,4);
        return rise&&word(rise)==0x2579c0&&(word(p+0x16d4)&~1u)==0x08001000u&&
            isfinite(number(word(p+0x17cc)))&&completed_registered_motion_call(s,0,10,flags)&&
            gh_twin_rise_contact(s->runtime.motion,p,word(p+0x16d0)&~0x1000u);
    }
    if(power==12){
        const uint8_t *stun=elf_span(s->elf,s->elf_bytes,0x4426ac+4u*stamp,4);
        const float timer=number(word(p+0x17cc));
        if(!stun||word(stun)!=0x2581fc||half(p+0x3ac)||!isfinite(timer)||timer<=0||
           !(word(p+0x16d0)&0x80u))return 0;
        /* A new player hit can replace 1101 before the second body
         * reaction has run out. 258D80 selected 5F8/600 with blend 3.
         * The previous pressure timer and the stagger can coexist. */
        if(stamp==1&&s->runtime.motion->blend_frames==3&&
           (bound_recovery_row(s,0x5f8)||bound_recovery_row(s,0x600))){
            const gh_actor_motion *m=s->runtime.motion;
            return !p[0x436]&&m->motion.frames==37&&m->sequence_time>=0&&m->sequence_time<36&&
                completed_interval_sample(m,p,0)&&completed_registered_motion_call(s,0,3,flags)&&
                gh_twin_recovery_flags(m,p,word(p+0x16d0),0x04200082u)&&
                word(p+0x16d4)==0x08001000u;
        }
        /* Give12 can interrupt the 24DD10 front clip before 2581FC
         * replaces it with 5F0. Both keep the original 276468 flags. */
        return (bound_recovery_row(s,0x5f0)&&completed_registered_motion_call(s,0,3,flags))||
            /* An interrupted 0800 turn retains bit 0. Neither 254230
             * nor 2542D0 consumes it. Both mask 00100000. */
            (gh_twin_recovery_flags(s->runtime.motion,p,word(p+0x16d0)&~0x1000u,0x04200082u)&&
             (word(p+0x16d4)&~1u)==0x08001000u&&
             registered_boss_front_stun_motion(s,p));
    }
    if(gh_twin_heat_fall_damage(p)&&gh_twin_heat_impact(s->runtime.motion,p))
        return (word(p+0x16d0)&~0x101000u)==0x04200002u&&
            (word(p+0x16d4)&~0x400u)==0x08001000u;
    if(s->runtime.motion->blend_frames==3)
        return gh_twin_recovery_flags(s->runtime.motion,p,word(p+0x16d0)&~0x101000u,0x04200002u)&&
            word(p+0x16d4)==0x08001000u&&
            completed_registered_motion_call(s,0,3,flags)&&gh_twin_amplified_thrust(s->runtime.motion,p);
    if(!gh_twin_recovery_flags(s->runtime.motion,p,word(p+0x16d0)&~0x1000u,0x04200002u)||
       word(p+0x16d4)!=0x08001000u||!completed_registered_motion_call(s,0,10,flags))return 0;
    if(gh_actor_motion_twin_attack_sample(s->runtime.motion,p)||
       gh_actor_motion_twin_attack_window(s->runtime.motion,p,1,1))return 1;
    /* 21FF08 retains 276468's flags for 221718, including EM14's
     * 220394 pair. 253EC0 reads the same mirror to select 5E0/5E8. */
    return gh_twin_amplified_combo(s->runtime.motion,p,stamp);
}

static gh_actor_motion_status advance_knockdown_reaction_00253de8(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_move_actor *rt=&s->runtime;
    gh_enemy_entry *entry=rt->entry;
    gh_actor_motion *motion=rt->motion;
    gh_title_player_view *actor=&entry->object.view;
    const int devil=!enemy;
    if(devil&&(!registered_transform_fall(s,p)||!s->wait_resource.owner||!rt->bindings->canonical_rate))
        return stop(s,0x253de8,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    const int em03=gh_enemy203_is_r104_entry(&entry->request,entry->b.work->room)&&
        (r104_knockdown_motion(p)||r104_lethal_kick_fall_entry(s,p));
    const int registered=registered_md2_knockdown(s,p);
    if(r103_arena_em0a(entry)&&p[0x17c3]&&!registered)
        return stop(s,0x253de8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(registered&&r103_arena_em0a(entry)&&!s->wait_resource.owner)
        s->wait_resource=entry->resource.source;
    const int card=word(p+0x564)==0x227&&entry->request.dependency_kind==0x200&&
        entry->request.dependency_flags==1;
    const int equipped=card&&entry->b.work->room==0x102&&s->wait_resource.owner&&
        (r102_armed_em27(s->enemy,p)||(s->state1_phase==18&&rt->timers->room_weapon_drop_stage));
    if(card&&!equipped&&(!s->wait_resource.owner||!registered_card_knockdown(s,p)))
        return stop(s,0x253de8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int md0=!card&&s->wait_resource.owner&&entry->request.dependency_kind==0x200&&registered_unarmed_fall(s,p);
    const int pickup=equipped||(!card&&!md0&&s->wait_resource.owner&&entry->request.dependency_kind==0x200&&
        entry->b.work->room==0x102);
    if(!card&&!md0&&!pickup&&s->wait_resource.owner&&entry->request.dependency_kind==0x200)
        return stop(s,0x253de8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int own_md1=s->wait_resource.owner&&entry->request.dependency_kind==0x203&&
        entry->request.object_kind==0x202;
    const int unarmed=md0||(own_md1&&registered_unarmed_fall(s,p));
    const int has_equipment = rt->timers && (rt->timers->held || rt->timers->loose);
    const int equipped_md4 = s->wait_resource.owner && entry->request.dependency_kind == 0x202 &&
                             has_equipment && !half(p + 0x54a);
    const int paired = equipped_md4 || (own_md1 && (unarmed || positive_hp(p) || has_equipment));
    if (paired && !unarmed && !registered_combo_fall(s, p))
      return stop(s, 0x253de8, GH_ACTOR_MOTION_UNSUPPORTED);
    const int em65=registered_r704_zero_hp_fall(s,p);
    const int boss=r103_arena_boss(entry);
    /* 253EB8..253ED0 XORs the selected side before the 440300
     * dispatch. Mirrored 20A takes 254090, preserving 276468 flags. */
    if(entry->request.dependency_kind==0x20f&&entry->b.work->room==0x101&&
       s->state1_phase==7&&s->substate67_motion.active&&
       (p[0x2f6]||!registered_em0f_fall(s,p)))
        return stop(s,0x253de8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int md3=r101_arena_em0f(enemy);
    const int mirror=(devil||em03||boss||card||paired||md0||md3||registered)&&p[0x17c3];
    const unsigned side=p[0x2f7]^mirror;
    if(boss&&!registered_em14_knockdown(s,p))
        return stop(s,0x253de8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(pickup){
        const gh_object_source_witness *a=&s->wait_resource,*b=&entry->resource.source;
        if(a->owner!=b->owner||a->owner_identity!=b->owner_identity||a->generation!=b->generation||
           a->bytes!=b->bytes||a->size!=b->size||a->kind!=b->kind||
           !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)||
           entry!=&enemy->entry||motion!=&enemy->motion.motion||
           (s->state1_phase==6&&!registered_room363_fall(s,p)))
            return stop(s,0x253de8,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(s->state1_phase==6){
        const int arena_em0a=r103_arena_em0a(entry);
        const int arena=r103_arena_em00(entry)||r103_arena_em03(entry)||arena_em0a;
        if((positive_hp(p)&&!devil&&!arena&&!em03&&!registered&&!pickup&&!boss&&!card&&!paired&&!md0&&
            !(md3&&registered_em0f_fall(s,p)))||
           p[0x2f6]>1||p[0x2f7]>1||(p[0x17c3]&&!mirror)||
           word(p+0x6ec)||(!pickup&&!paired&&gh_enemy_timers_weapon_kind(rt->timers)))
            return stop(s,0x253de8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x1000u);
        if(p[0x2f6])s->state1_phase=10;
        else if(pickup||(paired&&!unarmed&&rt->timers->held)){
            /* 253E6C draws exactly once, before changing attachment or yaw. */
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_CALLEE);
            s->state1_phase=(draw&3u)?19:18;
        }else s->state1_phase=19;
    }
    if(s->state1_phase==18){
        if(devil)return stop(s,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(unarmed||(!pickup&&!paired))return stop(s,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status drop=paired?gh_enemy_timers_drop_equipped_0026b1e8(
            rt->timers,entry,rt->bindings->actors,&pc):gh_enemy_timers_drop_room_weapon_0026b1e8(
            rt->timers,entry,rt->bindings->actors,rt->bindings->weapon_scroll,&pc);
        if(drop)return stop(s,pc?pc:0x26b1e8,drop);
        s->state1_phase=19;
    }
    if(s->state1_phase==19){
        const gh_title_player_view *source=NULL;
        if(gh_hitarea_object_last_hit_actor(&rt->hitareas->units[0],&source))
            return stop(s,0x253e8c,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x1710,0);
        if(source){
            float self[3],target[3],turn,angle;
            const float yaw=number(word(p+0x104));
            if(!position(actor,self)||!position(source,target)||
               gh_player_target_angle_002da038(s->elf,s->elf_bytes,self,target,yaw,
                 number(0x40490fdb),&turn,&pc))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t fp;
            if(!set_round(&fp,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_CALLEE);
            angle=add(yaw,turn);
            if(fesetenv(&fp)||gh_id_angle_reference_001f7d48(angle,&angle))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(angle));
        }
        s->reaction_resource_offset=em65?0x3818:md3?(side?0xf04:0xefc):r103_arena_em0a(entry)||em03||registered?(side?0xac4:0xabc):
            (side?0x5e8:0x5e0);
        s->state1_phase=em03?17:7;
    }
    if(s->state1_phase==17){
        /* The original dep0250 jump-table branches submit a voice before the clip. */
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)(word(p+0x424)+0x23)};
        uint32_t handle;
        const gh_actor_motion_status result=motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(result)return stop(s,pc?pc:0x2cba48,result);
        s->state1_phase=7;
    }
    if(s->state1_phase==7){
        const gh_object_view *resource=&entry->resource;
        if(!resource->bytes||!resource->file_extent_known||
           resource->file_extent<s->reaction_resource_offset+8u||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x253de8,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint8_t *row=resource->bytes+s->reaction_resource_offset;
            const gh_actor_motion_status result=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(row),word(row+4),0,5,mirror?2:0,em65||!em03);
            if(result)return stop(s,call->frontier?call->frontier:0x2a8578,result);
        }
        const gh_actor_motion_status result=gh_actor_motion_call_step_002a8578(call);
        if(result){
#ifdef GH_NATIVE_STARTUP_QA
            const char *trace=getenv("GODHAND_TRACE_NATIVE_INPUT");
            if(trace&&!strcmp(trace,"1"))
                gh_effect_create_trace_actor_refs_qa(entry->b.effects,actor,
                    "knockdown-C1-rejected",entry->handle);
#endif
            return stop(s,call->frontier?call->frontier:0x2a8578,result);
        }
        s->state1_phase=8;
    }
    if(s->state1_phase==8){
        gh_effect_create_bindings b=s->impact_bindings;
        if(!b.storage.effects||((devil||card||paired||md0)&&b.storage.effects!=entry->b.effects)||
           b.work!=entry->b.work||b.random!=&entry->b.init->random)
            return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        b.model=motion->b.model;
        gh_effect_create_call *effect=&s->death_effect_create;
        if(!effect->active){
            put(p+0x574,2);
            put_half(p+0x570,0);
            if(gh_effect_create_enemy_knockdown_002a8608(effect,actor,side?0x30:0x2f))
                return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(gh_game_effect_create_00306528(effect,&b)||!effect->complete)
            return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=9;
    }
    if(s->state1_phase==9){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)half(p+0x424)};
        uint32_t handle;
        const gh_motion_sound_request *sound = &request;
        const gh_enemy202_move *previous = entry->reaction_move;
        if (em65) {
          if (previous && previous != s)
            return stop(s, 0x2cba48, GH_ACTOR_MOTION_BUSY);
          if (!s->reaction_sound.model)
            s->reaction_sound = request;
          sound = &s->reaction_sound;
          entry->reaction_move = s;
        }
        const gh_actor_motion_status result = motion->b.sound(motion->b.sound_context, sound, &handle, &pc);
        if (em65)
          entry->reaction_move = previous;
        if(result)return stop(s,pc?pc:0x2cba48,result);
        put(p+0x5f0,1);
        p[0x2f6]=1;
        s->state1_phase=10;
    }
    if(s->state1_phase==10){
        int ended;
        const gh_actor_motion_status result=gh_actor_motion_step_00157c18(motion,
            *rt->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(result)return stop(s,pc?pc:0x157c18,result);
        s->state1_phase=!ended?11:positive_hp(p)?15:13;
    }
    if(s->state1_phase==15){
        if(registered){
            const gh_boot_work *work=entry->b.work;
            /* Original274E98 queries AT only in0700. Original274150
             * queries it only in0200/0204 with no active1734 timer.
             * Preserve those query boundaries; all other rooms return zero
             * before reading the scene or advancing the global MT. */
            if(work->room==0x700)return stop(s,0x274e98,GH_ACTOR_MOTION_UNSUPPORTED);
            if((work->room==0x200||work->room==0x204)&&!(number(word(p+0x1734))>0))
                return stop(s,0x274150,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        const gh_actor_motion_status status=choose_after_knockdown_00274fe8(s,p);
        if(status)return status;
        s->state1_phase=11;
    }
    if(s->state1_phase==11){
        if(gh_player_root_rotation_0014f9f0(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=12;
    }
    if(s->state1_phase==12){
        if(gh_player_root_translation_0014f928(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=(half(p+0x3ac)&0x10u)&&!positive_hp(p)?13:16;
    }
    if(s->state1_phase==16){
        const float timer=number(word(p+0x17cc));
        if(!isfinite(timer))return stop(s,0x26f1d8,GH_ACTOR_MOTION_UNSUPPORTED);
        if((half(p+0x3ac)&8u)&&word(p+0x5f0)&&timer<=0&&positive_hp(p)){
            put(p+0x5f0,0);
            if(heat_category(s)>=2&&(p[0x17b8]==1||p[0x17b8]==2)){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                const int flip=p[0x17b8]==1?(draw&1u)!=0:draw%3u!=0; /* 2543E0 DIVU */
                if(flip){
                    enemy_decision(p,1,0x14,0);
                    put(p+0x54c,0x40a00000);
                }
            }
        }
        s->state1_phase=14;
    }
    if(s->state1_phase==13){
        const gh_actor_motion_status result=select_death_after_landing(s,p);
        if(result)return result;
        s->state1_phase=14;
    }
    s->substate67_stage=s->substate67_stage?s->substate67_stage:7;
    return advance_state0_tail(s,p);
}

/* The matched 0028FB88 TU accepts a direct amount and an optional source.
 * Both callers enable stage scaling. Only player-sourced calls read the
 * attack boost and Heat. The Take-ledger method has a separate contract. */
static gh_actor_motion_status direct_damage_0028fb88(gh_enemy202_move *s,uint8_t *p,
    unsigned amount,int from_player)
{
    const gh_title_player_view *player=s->player;
    const gh_enemy_entry *entry=s->runtime.entry;
    if(!entry||!entry->b.work||entry->object.view.bytes!=p||
       (from_player&&(!s->enemy||entry!=&s->enemy->entry)))
        return stop(s,0x28fb88,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_boot_work *work=entry->b.work;
    const uint32_t vtable=entry->object.view.original_vtable214;
    const uint8_t *method=elf_span(s->elf,s->elf_bytes,vtable+0xa8,8);
    if(vtable!=0x4479c8||word(p+0x214)!=vtable||!method||word(method)!=0||
        word(method+4)!=0x28fb88||(from_player&&(!player||!player->bytes||
        player->size<0x600||half(player->bytes+0x2fe)!=0x100)))
        return stop(s,0x28fb88,GH_ACTOR_MOTION_UNSUPPORTED);
    static const float gains[]={1,1,1.3f,1.6f,2,2.3f,2.6f,3,3.3f};
    const unsigned stage=((const uint8_t *)work)[0x5b1];
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x28fcf8,GH_ACTOR_MOTION_CALLEE);
    float multiplier=stage<sizeof(gains)/sizeof(*gains)?gains[stage]:1;
    if(from_player&&word(player->bytes+0x5fc))multiplier=mul(multiplier,1.5f);
    if(from_player&&s->enemy->b.entry.init->heat[0x10])
        multiplier=p[0x622]==1?mul(multiplier,1.5f):add(multiplier,multiplier);
    const float adjusted=add(mul((float)amount,multiplier),0.5f);
    if(fesetenv(&env)||!isfinite(adjusted)||adjusted<0||adjusted>32000)
        return stop(s,0x28fd14,GH_ACTOR_MOTION_UNSUPPORTED);
    const int hp=(int16_t)(uint16_t)(half(p+0x54a)-(unsigned)adjusted);
    put_half(p+0x54a,(uint16_t)(hp>0?hp:0));
    return GH_ACTOR_MOTION_OK;
}

/* The counter uses the existing Give unit registered at original +690. */
static gh_actor_motion_status body_give_00262750(gh_enemy202_move *s, uint8_t *p,unsigned mode)
{
    gh_enemy_hitareas *areas=s->runtime.hitareas;
    const gh_title_player_view *actor=&s->runtime.entry->object.view;
    const gh_hitarea_object *give=&areas->units[5];
    gh_title_player_view *owner=NULL;
    const uint8_t *record;
    gh_collision_pair_shape shape;
    float position_now[3],delta[3];
    const float offset[]={0,mode==2?-2.0f:mode==4?-0.5f:0,0};
    const float size[]={mode==2?0.3f:mode==4?1.0f:2.0f,
                        mode==2?1.0f:mode==4?1.5f:2.0f,
                        mode==2?0.3f:mode==4?1.0f:2.0f};
    uint32_t pc=0;
    if(!areas->created[5]||gh_hitarea_object_actor(give,&owner)||!owner||
       owner->bytes!=actor->bytes||give->size<0x50||!position(actor,position_now))
        return stop(s,0x262750,GH_ACTOR_MOTION_UNSUPPORTED);
    for(unsigned i=0;i<3;i++){
        delta[i]=sub(position_now[i],number(word(p+0x490+4*i)));
        if(!isfinite(delta[i]))return stop(s,0x1fd308,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(!give->fallback){
        if(gh_hitarea_node_at(give,0,&record,&shape))
            return stop(s,0x1fd820,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint8_t *next;
        gh_collision_pair_shape other;
        if(gh_hitarea_node_at(give,1,&next,&other)!=GH_HITAREA_BOUNDS)
            return stop(s,0x1fd820,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    const int charge=mode==1&&s->pending_ai_pc==0x224090&&charge_owner_00224090(s->runtime.entry,p);
    put_half(give->bytes+0x46,charge?0x2f:0x2e);
    put(give->bytes+0x4c,charge?20:mode==2||mode==4?1:10);
    if(gh_hitarea_object_set_active_001fd668(give,1,&pc))
        return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!give->fallback){
        if(gh_collision_pair_shape_offset_002bb258(&shape,offset,&pc))
            return stop(s,pc?pc:0x1fd888,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_collision_pair_box_size_002baaa8(&shape,size,&pc))
            return stop(s,pc?pc:0x1fd820,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    memcpy(give->bytes+0x10,delta,12);
    put(give->bytes+0x40,UINT32_MAX);
    put_half(give->bytes+0x44,0);
    return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status advance_em00_escape_counter_0025bcc0(gh_enemy202_move *s,uint8_t *p)
{
    enum { ENTER=230, BIND, FOLLOW, HIT, HEAT, SAMPLE, CHOOSE, ROTATE, TRANSLATE, TAIL, GIVE };
    gh_enemy_actor *enemy=s->enemy;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    if(invalid_registered_motion_witness(s))return stop(s,0x25bcc0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int post_sample=(s->substate67_stage>=236&&s->substate67_stage<=240)||
        (s->substate67_stage>=5&&s->substate67_stage<=17)||s->substate67_stage==37||s->substate67_stage==38;
    const int canonical=post_sample?(registered_em00_motion_owner(s,p)||exchanged_escape_motion(s)):
        registered_em00_escape_counter_owner(s,p);
    if(!post_sample&&p[0x2f7]==1&&registered_em00_motion_owner(s,p)&&
       !registered_em00_escape_counter_owner(s,p))return stop(s,0x25bcc0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int opening=work->room==0x100&&word(p+0x564)==0x200&&half(p+0x640)==20;
    const int west=r100_west_short_grab(work,p)&&p[0x2f7]==1&&p[0x2f6]<=1;
    const int card=p[0x2f7]==1&&p[0x2f6]<=1&&
        gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,actor);
    if((!canonical&&!opening&&!west&&!card&&!r103_arena_em00(&enemy->entry)&&!r102_grab_escape_counter(work,p)&&
        !(r101_arena_em27(work,p)&&p[0x2f7]==1))||
       !s->player||!s->player->bytes||s->player->size<0x55c)
        return stop(s,0x25bcc0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage)s->substate67_stage=ENTER;
    if(s->substate67_stage==ENTER){
        if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x54c,0x40400000);
        if(p[0x2f6]>1)return stop(s,0x25bfe4,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]?FOLLOW:BIND;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&enemy->entry.resource;
            if(word(p+0x6ec)||gh_enemy_timers_weapon_kind(&enemy->timers))
                return stop(s,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0x538||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x25bd38,GH_ACTOR_MOTION_BOUNDS);
            const uint16_t hp=half(p+0x54a);
            gh_actor_motion_status status=direct_damage_0028fb88(s,p,50,1);
            if(status)return status;
            const int lethal=!positive_hp(p);
            put_half(p+0x54a,hp);
            const unsigned row=lethal?0x530:0x528;
            status=gh_actor_motion_call_open_parameters_002a8578(
                /* Both 25BD74/25BDA8 set raw t1=0 before 2A8578. */
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),0,0,0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
            put_half(p+0x568,(uint16_t)lethal);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,42);put(p+0x5f4,1);
        put_half(p+0x56e,30);put_half(p+0x56a,15);
        p[0x2f6]=1;
        put(p+0x16ec,0);
        s->substate67_stage=FOLLOW;
    }
    if(s->substate67_stage==FOLLOW){
        const unsigned frames=half(p+0x56e);
        const int grounded=(half(p+0x3ac)&8u)==0;
        if(grounded||frames){
            float next[3],player[3],delta[3];
            if(!position(actor,next)||!position(s->player,player))
                return stop(s,0x25be48,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(delta,s->player->bytes+0x550,12);
            if(grounded)next[1]=sub(player[1],mul(sub(number(word(p+0x114)),1),0.1f));
            for(unsigned i=0;i<3;i++){
                if(frames)next[i]=add(next[i],delta[i]);
                if(!isfinite(next[i]))return stop(s,0x25be48,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            if(grounded)put(p+0x16d0,word(p+0x16d0)|0x10000u);
            if(frames)put_half(p+0x56e,(uint16_t)(frames-1));
            memcpy(actor->alias_f0,next,12);
        }
        s->substate67_stage=(half(p+0x3ac)&2u)&&word(p+0x5f4)?HIT:SAMPLE;
    }
    if(s->substate67_stage==HIT){
        const gh_actor_motion_status status=direct_damage_0028fb88(s,p,50,1);
        if(status)return status;
        put(p+0x5f4,0);
        if(half(p+0x568))put_half(p+0x54a,0);
        s->substate67_stage=HEAT;
    }
    if(s->substate67_stage==HEAT){
        const gh_actor_motion_status status=gh_enemy_counter_heat_002a9978(enemy,&pc);
        if(status)return stop(s,pc?pc:0x2a9978,status);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        if(!positive_hp(p)){
            if(word(p+0x1644)&0x800000u){
                enemy_decision(p,2,3,0);
                s->substate67_stage=5;
                return advance_state0_tail(s,p);
            }
            /* 25BF18 passes 01000000 and ignores 25FE30's return.
             * Consume 294998 once, before quota and factory selection.
             * A suspended factory retains both its draw and its request. */
            if(s->pending_transform_resource||(word(p+0x16d4)&0x1000000u)||
               (word(p+0x16d0)&0x200u)||enemy->entry.b.init->enemies[0x53e]){
                if((word(p+0x16d4)&0x1000000u)||word(p+0x564)!=0x200||
                   word(p+0x2f4)!=0x1011d01||!registered_em00_escape_counter_motion(s))
                    return stop(s,0x25fe30,GH_ACTOR_MOTION_UNSUPPORTED);
                if(s->pending_transform_resource||
                   !gh_enemy_manager_consume_wait_00294998(enemy->entry.b.init)){
                    int selected;
                    const gh_actor_motion_status status=registered_transform(s,p,0x01000000,&selected);
                    if(status)return status;
                    s->pending_transform_resource=0;
                    s->transform_submit_stage=0;
                }
            }
            enemy_decision(p,2,2,0);
            s->substate67_stage=ROTATE;
        }else{
            const gh_actor_motion_status status=choose_after_knockdown_00274fe8(s,p);
            if(status)return status;
            s->substate67_stage=ROTATE;
        }
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TAIL;
    }
    if(s->substate67_stage==TAIL){
        const int16_t remaining=(int16_t)half(p+0x56a);
        if(remaining)put_half(p+0x56a,(uint16_t)(remaining-1));
        else {
            if(p[0x186b]>4&&p[0x2f7]==1)return stop(s,0x25bf80,GH_ACTOR_MOTION_UNSUPPORTED);
            put_half(p+0x56a,999);
        }
        s->substate67_stage=(half(p+0x3ac)&1u)?GIVE:5;
    }
    if(s->substate67_stage==GIVE){
        const gh_actor_motion_status status=body_give_00262750(s,p,0);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* A live wall impact deducts 10 after the projectile's 80.
 * The two original Take words continue to describe the projectile. */
/* 257988 reads 276468 again for 358/368 after either fall. Follow the previous
 * C1 at entry and the new C1 after binding, including a selected AI tail. */
static int registered_twin_recovery(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *e=s->runtime.entry;
    const gh_actor_motion *m=s->runtime.motion;
    const unsigned stamp=half(p+0x640);
    /* The interrupted pincer can land without a new Take (old Heat
     * ledger), or 20B630 can undo the last 12 before the flip. */
    const unsigned hp=half(p+0x54a),prior=word(p+0x17ac);
    const int paired=positive_hp(p)&&word(p+0x17b4)==12&&prior<=half(p+0x548)&&
        ((prior==hp&&half(p+0x2f4)==0x1401)||(prior==hp+18u&&half(p+0x2f4)==0x0d01));
    const int retained_rise=gh_twin_rise_damage(p,0)&&
        (word(p+0x2f4)==0x10d01u||(s->wait_resource.owner&&s->pending_ai_pc==0x257948));
    const int wall=gh_twin_wall_damage(p)&&e->resource.file_extent>=0x628&&
        (half(p+0x2f4)==0x1401||(s->wait_resource.owner&&s->pending_ai_pc==0x259a88));
    /* 20B630 refunds the new Give12 before a flip. The interrupted
     * 360 and its replacement 620 both lack SEQ200. The paired
     * landing takes 618 instead. */
    const int refunded=e->resource.bytes&&e->resource.file_extent>=0x628&&positive_hp(p)&&
        prior==hp&&hp<=half(p+0x548)&&word(p+0x17b4)==12&&
        (half(p+0x2f4)==0x1401||(s->wait_resource.owner&&s->pending_ai_pc==0x259a88))&&
        (bound_recovery_row(s,0x360)||bound_recovery_row(s,0x620)||
         (s->substate67_motion.active&&!s->substate67_motion.complete&&recovery_call_has_row(s,0x620)));
    const int radial=(gh_twin_radial_damage(p)||refunded)&&e->resource.file_extent>=0x628;
    if(stamp>1||(!radial&&!wall&&!paired&&!retained_rise&&!gh_twin_live_fall_damage(p))||
       !registered_arena_boss_owner(s,p)||e->initialize.model.occurrence!=3+stamp||
       invalid_registered_motion_witness(s)||m->b.model->motion_owner!=m||m->b.borrowed_resource_snapshot_known||
       !same_wait_resource(s,e)||e->resource.file_extent<0x620||word(p+0x6ec)||
       gh_enemy_timers_weapon_kind(&s->enemy->timers)||p[0x17c3]>1)return 0;
    const int resuming=s->wait_resource.owner&&s->state1_phase>=6&&
        (s->pending_ai_pc==0x257948||s->pending_ai_pc==0x259a88);
    const int flip=resuming?s->pending_ai_pc==0x259a88:half(p+0x2f4)==0x1401;
    if(!resuming&&(half(p+0x2f4)!=(flip?0x1401:0xd01)||p[0x2f6]>1||p[0x2f7]))return 0;
    const uint8_t *row=elf_span(s->elf,s->elf_bytes,(flip?0x4431ac:0x442478)+4u*stamp,4);
    if(!row||word(row)!=(flip?0x259be0:0x2579c0))return 0;
    if(flip){
        const uint8_t *mode=elf_span(s->elf,s->elf_bytes,0x443014+4u*stamp,4);
        const uint8_t *mirror=elf_span(s->elf,s->elf_bytes,0x446f7c+4u*stamp,4);
        if(!mode||word(mode)!=0x259b50||!mirror||word(mirror)!=0x274138)return 0;
    }
    const unsigned flags=p[0x17c3]?2u:0u,blend=flip?3u:10u;
    const gh_actor_motion_call *call=&s->substate67_motion;
    if(resuming&&call->active&&!call->complete){
        const size_t offset=radial?(flip?0x620:0x360):wall?0x620:flip?0x618:number(word(p+0x17cc))>0?0x358:0x368;
        return recovery_call_has_row(s,offset)&&call->next.model==m->b.model&&call->next.work==e->b.work&&
            !call->next.borrowed_resource_owner&&!call->next.borrowed_resource_handle&&
            !call->next.borrowed_resource_entry&&!call->next.borrowed_resource_pools&&
            !call->next.borrowed_resource_snapshot_known&&
            call->next.resource_bytes==e->resource.file_extent&&!call->start_frame_bits&&
            call->blend_frames==blend&&call->flags==flags&&call->release_previous;
    }
    if(radial){
        if(refunded&&!p[0x2f6]&&(!resuming||!s->substate67_stage))
            return flip&&completed_registered_motion_call(s,0,10,flags)&&gh_twin_radial_rise_sample(m,p);
        if(!p[0x2f6]&&(!resuming||!s->substate67_stage))
            return (half(p+0x3ac)&0x218u)==0x18u&&p[0x436]&&
                bound_recovery_row(s,0x5c0)&&completed_registered_motion_call(s,0,3,flags);
        return bound_recovery_row(s,flip?0x620:0x360)&&completed_registered_motion_call(s,0,blend,flags);
    }
    if(wall){
        if(!flip)return 0;
        if(!p[0x2f6]&&(!resuming||!s->substate67_stage))
            return (half(p+0x3ac)&0x210u)==0x10u&&!half(p+0x56e)&&
                bound_recovery_row(s,0x584)&&completed_registered_motion_call(s,0,3,flags);
        return bound_recovery_row(s,0x620)&&completed_registered_motion_call(s,0,3,flags);
    }
    if(!p[0x2f6]&&(!resuming||!s->substate67_stage))
        return (half(p+0x3ac)&0x200u)&&
            (paired?gh_twin_pincer_sample(m,p,1):bound_recovery_row(s,flags?0x5e8:0x5e0))&&
            completed_registered_motion_call(s,0,5,flags);
    return completed_registered_motion_call(s,0,blend,flags)&&
        (flip?bound_recovery_row(s,0x618):bound_recovery_row(s,0x358)||bound_recovery_row(s,0x368));
}

/* 274FE8 can select 259A88 instead of 257948 from either mirrored
 * fall. 2740D8 may choose a new mirror before binding the flip. */
static int registered_rise_flip_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 if(r100_om307_getup_resource(s,p))return r100_om307_getup_owner(s,p,1);
 if(half(p+0x2f4)!=0x1401||p[0x2f6]>1||p[0x2f7]||p[0x17c3]>1)return 0;
 const int arena=s->enemy&&s->runtime.entry==&s->enemy->entry&&s->runtime.entry->object.view.bytes==p&&
    s->runtime.motion==&s->enemy->motion.motion&&registered_own_motion_resource(s)&&
    gh_actor_motion_arena_landing_flip(&s->runtime.motion->b)&&!invalid_registered_motion_witness(s);
 if(!arena&&!registered_em00_getup_resource(s))return 0;
 const int attached=s->runtime.entry->request.dependency_kind==0x203&&s->enemy->timers.held;
 const int ordinary=!s->runtime.entry->request.dependency_flags&&
    (s->runtime.entry->request.dependency_kind==0x203||s->runtime.entry->request.dependency_kind==0x200);
 const int guard=registered_gate_unarmed(s,p);
 const int north=registered_north_exchange(s,p)||guard;
 /* 26B1E8 can finish the OM363 drop before the landing. Keep the
  * registered exchanged MD0 and require all typed/drop slots clear. */
 const int pickup=!arena&&(r102_armed_em27(s->enemy,p)||
    (registered_exchanged_pickup_owner(s,p)&&gh_enemy_em27_unarmed_exchange(s->enemy)));
 if(!arena&&!attached&&!pickup&&(ordinary?(!registered_unarmed_recovery(s,p)||s->runtime.motion!=&s->enemy->motion.motion):
    (!north&&!gh_enemy_em27_unarmed_exchange(s->enemy)&&
     !gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)&&!registered_balcony_unarmed(s,p))))return 0;
 if(p[0x2f6])
    return (bound_recovery_row(s,0x618)||((arena||attached||!ordinary)&&bound_recovery_row(s,0x620)))&&
        completed_registered_motion_call(s,0,3,2*p[0x17c3]);
 /* 2740D8 may change the mirror before release suspends. The new
  * 618 call owns the side on retry, not the outgoing 358/368. */
 const gh_actor_motion_call *call=&s->substate67_motion;
 if(s->pending_ai_pc==0x259a88&&s->state1_phase==6&&call->active&&!call->complete)
    return same_wait_resource(s,s->runtime.entry)&&s->runtime.entry->resource.file_extent>=0x620&&
       recovery_call_has_row(s,(arena||attached||pickup)&&!(half(p+0x3ac)&0x200u)?0x620:0x618)&&
       call->flags==2u*p[0x17c3]&&call->blend_frames==3&&
       !call->start_frame_bits&&call->release_previous&&call->next.model==s->runtime.motion->b.model&&
       call->next.work==s->runtime.entry->b.work&&own_motion_resource(&call->next)&&
       call->next.resource_bytes==s->runtime.entry->resource.file_extent;
 if(pickup){
    const float cooldown=number(word(p+0x54c));
    if(s->substate67_stage||!(cooldown>0&&cooldown<=5))return 0;
    if(word(p+0x17ac)==half(p+0x54a))return !p[0x1866]&&word(p+0x17c4)==UINT32_MAX&&
        !half(p+0x17c8)&&number(word(p+0x17cc))<=0&&gh_enemy_em27_room363_kick_post(s->enemy,p,s->player);
    /* 254414 selects the flip directly from the previous debit. */
    return !word(p+0x5f0)&&heat_category(s)>=2&&(half(p+0x3ac)&8u)&&
        bound_recovery_row(s,p[0x17c3]?0x5e8:0x5e0)&&completed_registered_motion_call(s,0,5,2u*p[0x17c3])&&
        completed_fall_sample(s->runtime.motion,p);
 }
 if(attached){
    if(s->substate67_stage)return 0;
    if(gh_enemy_em03_attached_rise_flip(s->enemy,s->player))return 1;
    /* 254414 uses the existing debit on landing, without a new Take. */
    const unsigned mirror=p[0x17c3],prior=word(p+0x17ac),power=word(p+0x17b4);
    const float cooldown=number(word(p+0x54c));
    return (power==12||power==24)&&prior==half(p+0x54a)+power&&prior<=half(p+0x548)&&
        !word(p+0x5f0)&&cooldown>0&&cooldown<=5&&p[0x17b8]==1&&heat_category(s)>=2&&
        (half(p+0x3ac)&8u)&&bound_recovery_row(s,mirror?0x5e8:0x5e0)&&
        completed_registered_motion_call(s,0,5,2u*mirror)&&completed_fall_sample(s->runtime.motion,p);
 }
 if(ordinary||arena||north){
    if(s->substate67_stage)return 0;
    if(ordinary&&!arena&&gh_enemy_unarmed_rise_flip(s->enemy,s->player))return 1;
    /* A critical Heat kick keeps power 24 and debits 48. The original
     * landing can choose 259A88 before the next Take replaces this pair. */
    const int amplified=(ordinary&&md0_heat_fall_debit(s->runtime.entry,p))||
        (north&&word(p+0x17b4)==24&&p[0x17b8]==2&&word(p+0x17ac)==half(p+0x54a)+48u);
    /* 2543E0 also admits the guard's normal 24-point kick at
     * the first landing interval, before the 12-point follow-up. */
    const int guard_kick=guard&&word(p+0x17b4)==24&&p[0x17b8]==2&&
        word(p+0x17ac)==half(p+0x54a)+24u&&heat_category(s)>=2;
    if(north&&((word(p+0x17b4)!=12&&!amplified&&!guard_kick)||word(p+0x17ac)>half(p+0x548)))return 0;
    /* 254414 selected a flip directly on landing. Unlike 20B6BC
     * the last Take still carries the HP before the airborne hit. */
    const unsigned mirror=p[0x17c3];
    const float cooldown=number(word(p+0x54c));
    /* 254394 uses the same selector-one landing roll for canonical
     * MD0 and MD1. A retained24/debit24 fall needs no new Take/refund. */
    const int unarmed_kick=ordinary&&!arena&&
        word(p+0x17b4)==24&&word(p+0x17ac)==half(p+0x54a)+24u&&
        p[0x17b8]==1&&heat_category(s)>=2;
    return (unarmed_kick||guard_kick||((arena||s->runtime.entry->request.dependency_kind==0x200)&&
        (amplified||word(p+0x17ac)==half(p+0x54a)+12u)))&&!word(p+0x5f0)&&cooldown>0&&cooldown<=5&&
        (half(p+0x3ac)&8u)&&bound_recovery_row(s,mirror?0x5e8:0x5e0)&&
        completed_registered_motion_call(s,0,5,2u*mirror)&&completed_fall_sample(s->runtime.motion,p);
 }
 if(!s->substate67_stage&&gh_enemy_r105_rise_flip(s->enemy,s->player))return 1;
 /* Only the flip sets the five-frame cooldown. 1FD448 can already
  * have advanced it by the time the next Move runs. */
 if(!s->substate67_stage&&exchanged_escape_end(s,p)){
    const float cooldown=number(word(p+0x54c));
    return cooldown>0&&cooldown<=5;
 }
 const unsigned mirror=s->runtime.motion->original_call.flags;
 return (mirror==0||mirror==2)&&(s->substate67_stage||mirror==2u*p[0x17c3])&&
    (half(p+0x3ac)&8)&&bound_recovery_row(s,mirror?0x5e8:0x5e0)&&
    completed_registered_motion_call(s,0,5,mirror);
}

static int registered_transform_flip(const gh_enemy202_move *s,const uint8_t *p)
{
  /* 259A88 uses the registered child's own row; placement1644 does
     * not select it. Keep the exact live identity and reaction state. */
  if (!registered_devil_reaction_owner(s, p) || word(p + 0x1644) != s->runtime.entry->request.flags ||
      !positive_hp(p) || (s->pending_ai_pc && s->pending_ai_pc != 0x259a88))
    return 0;
  const gh_actor_motion_call *call = &s->substate67_motion;
  if (s->pending_ai_pc && call->active && !call->complete) {
    const gh_object_view *r = &s->runtime.entry->resource;
    return r->file_extent >= 0x620 && call->current == s->runtime.motion &&
           call->motion_offset == word(r->bytes + 0x618) &&
           call->candidate_offset == word(r->bytes + 0x61c) && call->blend_frames == 3 &&
           call->flags == 2u * p[0x17c3] && call->release_previous;
  }
    if(!s->pending_ai_pc||!s->substate67_stage){
        if(half(p+0x2f4)!=0x1401||p[0x2f7]||p[0x2f6]>1)return 0;
    }
    if (!p[0x2f6] && (!s->pending_ai_pc || !call->complete)) {
      /*20B6BC restores the pre-hit HP for either Give12 or Give19.
         *The latter keeps its own published ten-point skill37 packet;
         *the outgoing257E90 C1 still belongs to the same child. */
      int refunded19 = 0;
      if (s->runtime.hitareas && s->runtime.hitareas->created[0] && s->player && s->player->bytes &&
          s->player->size >= 0x600 && s->player->original_vtable214 == 0x41d220 &&
          word(s->player->bytes + 0x214) == 0x41d220 && half(s->player->bytes + 0x2fe) == 0x100 &&
          !word(s->player->bytes + 0x5fc) && !s->runtime.entry->b.init->heat[0x10]) {
        const gh_hitarea_object *body = &s->runtime.hitareas->units[0];
        const gh_title_player_view *source = NULL;
        gh_title_player_view *owner = NULL;
        const float cooldown = number(word(p + 0x54c));
        refunded19 =
            body->bytes && body->size >= 0x64 && !body->fallback && body->group == 2 &&
            body->state == s->runtime.entry->b.init && !gh_hitarea_object_actor(body, &owner) &&
            owner == &s->runtime.entry->object.view && !gh_hitarea_object_last_hit_actor(body, &source) &&
            source == s->player && !word(body->bytes + 0x40) && half(body->bytes + 0x44) == 10 &&
            half(body->bytes + 0x46) == 0x19 && word(body->bytes + 0x4c) == 10 &&
            word(body->bytes + 0x60) == 3 && word(p + 0x17b4) == 10 &&
            word(p + 0x17ac) <= half(p + 0x548) && isfinite(cooldown) && cooldown > 0 && cooldown <= 5;
      }
      /* 2740D8 may already have chosen a NEW17C3 before an opening
       * C1 failure. The old fall retains its issued flags on that retry;
       * validate the original call, not a later mirror-selection byte. */
      const gh_actor_motion *m = s->runtime.motion;
      const int issued_fall = !(m->flags & ~2u) && runtime_motion_invocation(s, 0, 5, m->flags, 1, 1) &&
                              (bound_recovery_row(s, 0x5e0) || bound_recovery_row(s, 0x5e8));
      return issued_fall ||
             (word(p + 0x17ac) == half(p + 0x54a) && (word(p + 0x17b4) == 12 || refunded19) &&
              word(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8) && registered_transform_wait_hit(s, p));
    }
    return runtime_motion_invocation(s,0,3,2u*p[0x17c3],1,1)&&bound_recovery_row(s,0x618);
}

/* 2740D8 already selected the mirror and 2A8578 can suspend while
 * releasing the outgoing fall. Authenticate the pending B2C/B34
 * invocation itself before resuming it, without rolling a second time. */
static int registered_md2_flip_retry(const gh_enemy202_move *s,const uint8_t *p)
{
 if (registered_md2_rise_counter(s, p, 0))
   return 1;
 const gh_enemy_entry *e=s->runtime.entry;
 const gh_actor_motion_call *c=&s->substate67_motion;
 const gh_actor_motion *m=s->runtime.motion;
 const unsigned prior=word(p+0x17ac),hp=half(p+0x54a),flags=half(p+0x3ac);
 const int arena=arena_md2_recovery_actor(s,p,0xb3c)&&word(p+0x17b4)==24&&p[0x17b8]==1&&
    prior<=half(p+0x548)&&(prior==hp+24u||prior==hp+48u)&&(flags==0x20c||flags==0x208);
 if(arena){
  const size_t row=(flags&0x200u)?0xb2c:0xb34;
  return e->object.view.bytes==p&&!invalid_registered_motion_witness(s)&&
     word(p+0x2f4)==0x1401&&s->state1_phase==6&&
     gh_actor_motion_matches_pending_enemy_call(e,c,m,row,row+4,0,3,2u*p[0x17c3],1);
 }
 /* Keep the established R101/R102 pending paths unchanged. */
 return s->enemy&&e==&s->enemy->entry&&m==&s->enemy->motion.motion&&e->object.view.bytes==p&&
    (arena||((e->request.appearance==6&&gh_enemy_entry_model_is_r101_slide_owner(m->b.model))||
     gate_md2_landing_flip(s,p)))&&
    !invalid_registered_motion_witness(s)&&(arena||gh_actor_motion_registered_em0a_resource(&m->b))&&
    word(p+0x2f4)==0x1401&&p[0x17c3]<=1&&positive_hp(p)&&s->state1_phase==6&&
    c->active&&!c->complete&&c->release_previous&&!c->start_frame_bits&&
    c->blend_frames==3&&c->flags==2u*p[0x17c3]&&e->resource.file_extent>=0xb3c&&
    c->next.model==m->b.model&&m->b.model->motion_owner==m&&c->next.work==e->b.work&&
    own_motion_resource(&c->next)&&c->next.resource_bytes==e->resource.file_extent&&
    recovery_call_has_row(s,half(p+0x3ac)&0x200u?0xb2c:0xb34);
}

/* After a successful 2376C0 escape the last 2118 sample selects the
 * backwards rise. 443170[279-205] resolves to 259C08, B2C/B34. */
static int r804_hold_flip(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->enemy->entry.object.view.bytes != p || !gh_r804_entry_binding(&s->runtime.motion->b) ||
      !positive_hp(p) || p[0x17c3] > 1 || word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x700) ||
      word(p + 0x704) || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle)
    return 0;
  if (word(p + 0x2f4) == 0x1401u) {
    if (s->substate67_motion.active && s->pending_ai_pc == 0x259a88) {
      const gh_actor_motion_call *call = &s->substate67_motion;
      const uint8_t *r = s->enemy->entry.resource.bytes;
      const unsigned row = (half(p + 0x3ac) & 0x200u) ? 0xb2c : 0xb34;
      return call->motion_offset == word(r + row) && call->candidate_offset == word(r + row + 4) &&
             call->blend_frames == 3 && call->flags == 2u * p[0x17c3] && !call->start_frame_bits;
    }
    return completed_registered_motion_call(s, 0, 0, 0) && bound_recovery_row(s, 0x2118) &&
           (half(p + 0x3ac) & 8u);
  }
  return word(p + 0x2f4) == 0x11401u && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0xb2c) || bound_recovery_row(s, 0xb34));
}
/*253DE8's real ABC/AC4 remains issued when274FE8 selects1401.
 *Retain its t1=1/no-release receipt until259E70 binds the own flip. */
static int r104_triangle_flip_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r104_triangle_flip_resource(&s->runtime.motion->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      (s->pending_ai_pc && s->pending_ai_pc != 0x259a88) || s->runtime.timers->held ||
      s->runtime.timers->loose || gh_enemy_timers_room_weapon(s->runtime.timers))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_enemy_entry *e = s->runtime.entry;
  const unsigned row = (half(p + 0x3ac) & 0x200u) ? 0xb2cu : 0xb34u;
  if (s->substate67_stage == 230 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, row, row + 4, 0, 3,
                                                      2u * p[0x17c3], 1);
  /* The successful20B630 ground recovery need not wait for ABC's
   * end byte. Its exact refunded218 sample owns this immediate flip. */
  if (!p[0x2f6] && !m->original_call.release_previous && gh_r104_refunded_ground_flip(&m->b))
    return 1;
  /* B2C's SEQ200 expires mid-clip. The selected row remains bound. */
  if (gh_actor_motion_r104_wall_call(m, 3) && ((m->motion.frames == 71 && bound_recovery_row(s, 0xb2c)) ||
                                               (m->motion.frames == 77 && bound_recovery_row(s, 0xb34))))
    return 1;
  return !p[0x2f6] && p[0x436] && m->bound && m->complete && m->sequence_valid && !m->step_stage &&
         !m->sequence_stage && !m->sequence_pending && !m->start_frame_bits && m->blend_frames == 5 &&
         m->flags == 2u * p[0x17c3] && m->motion.frames == 55 &&
         gh_actor_motion_matches_enemy_call(e, m, m->flags, 0, 0) &&
         (bound_recovery_row(s, 0xabc) || bound_recovery_row(s, 0xac4)) &&
         completed_interval_sample(m, p, 3);
}
static gh_actor_motion_status advance_em00_getup_00257948(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=230, WAKE, SAMPLE, CHOOSE, ROTATE, TRANSLATE, ATTACK, SELECT, VOICE, FLIP_SELECT, EM0D_SELECT };
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=s->runtime.entry;
    gh_actor_motion *motion=s->runtime.motion;
    gh_title_player_view *actor=&entry->object.view;
    gh_boot_work *work=entry->b.work;
    const int devil=!enemy;
    if(devil&&(s->pending_ai_pc!=0x259a88||!s->wait_resource.owner||!registered_transform_flip(s,p)))
        return stop(s,0x259a88,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    const int opening=work->room==0x100&&word(p+0x564)==0x200&&half(p+0x640)==20;
    const int registered_getup=!devil&&registered_em0a_getup(s,p);
    const int em56_getup=!devil&&em56_recovery_owner(s,p);
    const int em0d_getup=!devil&&r700_em0d_wall_getup_owner(s,p);
    const int r603_getup=!devil&&r603_pair_getup_owner(s,p);
    const int em0f_getup=!devil&&!em0d_getup&&r700_wave_getup_owner(s,p);
    const int om307_getup=!devil&&r100_om307_getup_owner(s,p,0);
    const int em03_flip = !devil && r104_triangle_flip_owner(s, p);
    const int canonical_getup=!devil&&(em03_flip||r603_getup||em56_getup||em0d_getup||em0f_getup||registered_em00_getup_owner(s,p)||
        (s->pending_ai_pc==0x257948&&registered_em00_getup_motion(s)));
    const int em0a=registered_getup||(r102_gate_em0a(work,p)&&p[0x2f6]<=1&&!p[0x2f7])||
        r103_arena_em0a(entry);
    const int em03_getup=!devil&&s->pending_ai_pc==0x257948&&r104_heavy_recoil_getup(enemy,p);
    const int twin=!devil&&registered_twin_recovery(s,p);
    if(s->wait_resource.owner&&r103_arena_boss(entry)&&!twin)
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    const int boss_getup=!devil&&(r103_heavy_recoil_getup(enemy,p)||em03_getup||twin);
    const int r200=work->room==0x200&&word(p+0x564)==0x21a&&!half(p+0x640)&&
        p[0x2f6]<=1&&!p[0x2f7]&&half(p+0x2f4)==0x0d01;
    /* Dependency 0227 selects the ordinary 2579C0 motion rows. */
    const int card_flip=s->pending_ai_pc==0x259a88&&half(p+0x2f4)==0x1401&&
        p[0x2f6]<=1&&!p[0x2f7]&&gh_effect_registered_r101_em27_short_owner(
            &entry->initialize.model.model,actor);
    const int r200_getup=!devil&&s->pending_ai_pc==0x257948&&gh_r200_square_resource(&motion->b)&&
        half(p+0x2f4)==0xd01&&p[0x2f6]<=1&&!p[0x2f7]&&word(p+0x17b4)==20&&
        word(p+0x17ac)==(uint32_t)half(p+0x54a)+20u;
    const int wave4=!devil&&((r101_arena_em27(work,p)||card_flip||registered_rise_flip_owner(s,p))&&p[0x2f6]<=1&&!p[0x2f7]);
    const int md2_retry=s->substate67_stage==BIND&&s->substate67_motion.active&&
        ((entry->request.appearance==6&&gh_enemy_entry_model_is_r101_slide_owner(motion->b.model))||
         r102_gate_em0a(work,p)||r103_arena_em0a(entry));
    const int arena_flip=!devil&&s->pending_ai_pc==0x259a88&&
        (r804_hold_flip(s,p)||(md2_retry?registered_md2_flip_retry(s,p):arena_md2_flip(s,p,0)));
    const int flip=(devil||wave4||arena_flip||twin||em56_getup||r603_getup||em03_flip)&&s->pending_ai_pc==0x259a88;
    if(s->pending_ai_pc==0x259a88&&!flip)return stop(s,0x259a88,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!devil&&!canonical_getup&&!opening&&!r103_arena_em00(entry)&&!r102_em00_stamp11(work,p)&&!r102_em00_stamp7_grab(work,p)&&
       !em0a&&!arena_flip&&!boss_getup&&!r200&&!r200_getup&&!wave4&&!registered_em00_wall_getup(s,p))
        return stop(s,0x257948,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        if(p[0x2f6]>1)s->substate67_stage=ATTACK;
        else s->substate67_stage=p[0x2f6]?SAMPLE:em0d_getup?EM0D_SELECT:em03_getup?SELECT:flip?FLIP_SELECT:BIND;
    }
    if(s->substate67_stage==FLIP_SELECT){
        /* 2740D8 permits mirroring when these four original object slots are clear. */
        if(!((enemy&&enemy->timers.held)||r102_armed_em27(enemy,p)||word(p+0x6ec)||word(p+0x6f0)||word(p+0x700)||word(p+0x704))){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            p[0x17c3]=(uint8_t)(draw&1u);
        }
        put(p+0x600,p[0x17c1]?0x3fc00000u:0x3f800000u);
        s->substate67_stage = BIND;
    }
    if (s->substate67_stage == EM0D_SELECT) {
      /*257AC4 consumes one parity draw only for bit200; persist the
         * selected row across C1 retry, with no unrelated local23 cue. */
      s->reaction_resource_offset = 0xb0c;
      if (half(p + 0x3ac) & 0x200u) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&entry->b.init->random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        s->reaction_resource_offset = (draw & 1u) ? 0xb04 : 0xb14;
      }
      s->substate67_stage = BIND;
    }
    if(s->substate67_stage==SELECT){
        s->reaction_resource_offset=0xb0c;
        if(half(p+0x3ac)&0x200u){
            uint32_t random;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&random))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->reaction_resource_offset=random&1u?0xb04:0xb14;
        }
        s->substate67_stage=VOICE;
    }
    if(s->substate67_stage==VOICE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,.bank=1,
            .program=(int16_t)(word(p+0x424)+0x23)};
        uint32_t handle;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->substate67_stage=BIND;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_enemy_timers *t=s->runtime.timers;
            const int pickup=!flip&&canonical_getup&&
                ((entry->request.dependency_kind==0x203&&t->held)||gh_enemy_room363_attached(enemy)||r102_armed_em27(enemy,p));
            if(!flip&&(word(p+0x6ec)||(!pickup&&(gh_enemy_timers_weapon_kind(t)||
               t->room_weapon_stage||t->room_weapon_handle||t->room_weapon_factory))))
                return stop(s,0x257d34,GH_ACTOR_MOTION_UNSUPPORTED);
            const float timer=number(word(p+0x17cc));
            if(!isfinite(timer))return stop(s,0x26f1d8,GH_ACTOR_MOTION_UNSUPPORTED);
            unsigned row=!(half(p+0x3ac)&0x200u)?0x360:timer>0?0x358:0x368;
            /* 257D30 replaces the preliminary row for a held +6EC object. */
            if(pickup)row=(half(p+0x3ac)&0x200u)?0x7a4:0x7ac;
             else if(om307_getup)row=gh_r100_om307_getup_row(&motion->b);
             else if (em56_getup && !flip) {
               if (timer > 0)
                 row = half(p + 0x3ac) & 0x200u ? 0x2b98 : 0x360;
               else {
                 row = half(p + 0x3ac) & 0x200u ? 0x2ba0 : 0x262c;
                 stamp19_attack_parameters(p, 30, 0x1b, 0x37);
               }
             } else if (em0d_getup)
               row = s->reaction_resource_offset;
             else if (r700_em24_getup_owner(s, p))
               row = half(p + 0x3ac) & 0x200u ? 0x1788 : 0x1790;
             else if(r603_getup)
               row=flip?(half(p+0x3ac)&0x200u?0xf54:0xf5c):(half(p+0x3ac)&0x200u?0xf34:0xf3c);
             else if (em0f_getup)
               row = half(p + 0x3ac) & 0x200u ? 0xf34 : 0xf3c;
             else if (r200)
               row = half(p + 0x3ac) & 0x200u ? 0x1360 : 0x1368;
             else if (em03_getup)
               row = s->reaction_resource_offset;
             else if(em03_flip)
               row=(half(p+0x3ac)&0x200u)?0xb2c:0xb34;
             /* 443170[220-205] -> 259DB8 chooses 618 on both faces. */
             else if (devil)
               row = 0x618;
             else if (arena_flip)
               row = half(p + 0x3ac) & 0x200u ? 0xb2c : 0xb34;
             else if (flip)
               row = half(p + 0x3ac) & 0x200u ? 0x618 : 0x620;
             else if (em0a) {
               row = 0xb0c;
               if (half(p + 0x3ac) & 0x200u) {
                 uint32_t random;
                 if (gh_game_mt_next_0030f348(&entry->b.init->random, &random))
                   return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
                 row = random & 1u ? 0xb04 : 0xb14;
               }
            }
            const gh_object_view *res=&entry->resource;
            if(!res->bytes||!res->file_extent_known||res->file_extent<row+8||
               res->file_extent>res->size||motion->b.resource!=res->bytes)
                return stop(s,0x257d34,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!flip&&canonical_getup&&bound_recovery_row(s,0x528)&&
               (gh_enemy_entry_model_is_r105_em27(motion->b.model)||gh_enemy_entry_model_is_r103_balcony(motion->b.model)))
                s->wait_resource=res->source;
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(res->bytes+row),word(res->bytes+row+4),0,flip?3:10,p[0x17c3]?2:0,flip?1:!(em03_getup||r200));
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
#ifdef GH_NATIVE_STARTUP_QA
        if(registered_getup)fprintf(stderr,"QA_REGISTERED_EM0A_RECOVERY_BIND {\"tick\":%u,\"call\":%u,\"motion\":%zu,\"sequence\":%zu,\"blend\":%u,\"flags\":%u,\"release\":%u,\"hp\":%u,\"mt_index\":%u}\n",
            word((const uint8_t*)work+0x210),0x257948u,call->motion_offset,call->candidate_offset,
            call->blend_frames,call->flags,call->release_previous,half(p+0x54a),entry->b.init->random.index);
#endif
        s->substate67_stage=WAKE;
    }
    if(s->substate67_stage==WAKE){
        /* 257D88 checks the accumulated stun after C1 has chosen the
         * get-up row. A paused 8C must resume on that row even though
         * 26F120 has already cleared +5B4 and written the new timer. */
        const int card=canonical_getup&&registered_card_stun_owner(s,p)&&
            registered_em00_getup_motion(s)&&motion->flags==2u*p[0x17c3]&&
            (bound_recovery_row(s,0x358)||bound_recovery_row(s,0x368));
        if(s->recovery.phase&&!twin&&!card&&!em0f_getup&&!om307_getup&&!r603_getup)return stop(s,0x26f120,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!flip&&(twin||card||em0f_getup||om307_getup||r603_getup)){
            int triggered;
            const int native24=r700_em24_getup_owner(s,p);
            const gh_enemy202_move *previous=entry->reaction_move;
            if(native24)entry->reaction_move=s;
            const gh_actor_motion_status status=gh_enemy_recovery_0026f120(&s->recovery,actor,motion->b.model,
                motion->b.sound,motion->b.sound_context,&entry->b.init->random,&triggered,&pc);
            if(native24)entry->reaction_move=previous;
            if(status)return stop(s,pc?pc:0x26f120,status);
        }else if(!flip&&(int32_t)word(p+0x5b4)>199)return stop(s,0x26f120,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x2f6]=1;
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        if(!s->runtime.bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*s->runtime.bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        if(!flip&&number(word(p+0x17cc))>0){
            if(!canonical_getup&&!registered_getup&&!twin)return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 270C78 special-cases only dependencies 265 and 279. */
            enemy_decision(p,1,0xf,0);
        }else{
            const gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):choose_after_substate_002705d8(s,p);
            if(status)return status;
        }
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_scaled_0014f928(actor,work,flip?number(word(p+0x600)):1.0f,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        if(flip&&(half(p+0x3ac)&8u))put(p+0x54c,0x40000000u);
        s->substate67_stage=ATTACK;
    }
    if(s->substate67_stage==ATTACK){
        if(em03_getup&&(half(p+0x3ac)&8u))
            put(p+0x16d0,word(p+0x16d0)|0x00800000u);
        if(!flip&&(half(p+0x3ac)&0x10u)){
            int chosen;
            const gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
            if(status)return status;
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
/* 24CCF0/270C78 has already selected0F while an own-MD2 front Square
 * remains issued. 258114 preserves its phase; 446684 selectsADC, then
 * 446880 selects828 for phase8. No room/stamp or fresh Take is consulted. */
static int registered_r103_md1_stun_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r103_md1_stun_paid(&s->runtime.motion->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      half(p + 0x2f4) != 0xf01 || p[0x2f7] || s->runtime.timers->held || s->runtime.timers->loose ||
      s->runtime.timers->room_weapon_factory || s->runtime.timers->room_weapon_handle ||
      s->runtime.timers->room_weapon_stage || s->runtime.timers->room_weapon_drop_stage ||
      !isfinite(number(word(p + 0x17cc))) || !isfinite(number(word(p + 0x600))) ||
      !isfinite(number(word(p + 0x5a8))) || !(number(word(p + 0x5a8)) > 0))
    return 0;
  const unsigned phase = p[0x2f6];
  if (!phase)
    return number(word(p + 0x17cc)) > 0 && (p[0x436] || number(word(p + 0x600)) <= 0) &&
           completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, 0x774) || bound_recovery_row(s, 0x77c) || bound_recovery_row(s, 0x784) ||
            bound_recovery_row(s, 0x78c));
  const unsigned row = gh_r103_md1_stun_row(s->runtime.motion);
  return ((phase == 1 || phase == 8) && row == 0x5f0) || (phase == 9 && row == 0x648);
}
/* 442670[250-205] reaches 25821C, sharing ADC with EM0A.
 * 442860[250-202] reaches 25893C and returns to the EM03 18F0. */
static int r104_stun_resource(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return s->enemy && s->runtime.entry == &s->enemy->entry && s->runtime.entry->object.view.bytes == p &&
         m == &s->enemy->motion.motion && gh_actor_motion_r104_wall_resource(&m->b) && positive_hp(p) &&
         word(p + 0x17b4) == 10 &&
         (word(p + 0x17ac) == half(p + 0x54a) + 10u ||
          ((half(p + 0x2f4) == 0x0d01 || half(p + 0x2f4) == 0xf01) &&
           word(p + 0x17ac) == half(p + 0x54a) + 20u)) &&
         word(p + 0x17ac) <= half(p + 0x548) && !s->enemy->timers.held &&
         !s->enemy->timers.room_weapon_handle && !s->enemy->timers.room_weapon_stage;
}

/* 262CC4 checks remaining stun during B0C's 65..75 interval.
 * The non-releasing get-up still owns C1 after 270C78 installs 0F01. */
static int r104_stun_rise(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return r104_stun_resource(s, p) && !p[0x2f7] &&
         (word(p + 0x2f4) == 0x10d01u || word(p + 0x2f4) == 0xf01u) && word(p + 0x16d0) == 0x24200082u &&
         word(p + 0x16d4) == 0x08001000u && number(word(p + 0x17cc)) > 0 && half(p + 0x3ac) == 0x10 &&
         bound_recovery_row(s, 0xb0c) && m->motion.frames == 76 && m->blend_frames == 10 &&
         m->flags == 2u * p[0x17c3] && m->sequence_time >= 65 && m->sequence_time <= 75 &&
         gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 0, 0) &&
         completed_interval_sample(m, p, 2);
}

static int registered_md2_stun_motion(const gh_enemy202_move *s,const uint8_t *p)
{
 const int r104 = r104_stun_resource(s,p);
 if((!r104 && !registered_md2_stun_resource(s,p))||invalid_registered_motion_witness(s)||
    s->runtime.motion->b.borrowed_resource_snapshot_known||half(p+0x2f4)!=0x0f01||p[0x2f7]||
    !isfinite(number(word(p+0x17cc)))||!isfinite(number(word(p+0x600)))||
    !isfinite(number(word(p+0x5a8)))||!(number(word(p+0x5a8))>0))return 0;
 if (r104 && !p[0x2f6] && bound_recovery_row(s,0xb0c))
   return r104_stun_rise(s,p);
 const unsigned phase=p[0x2f6],flags=2u*p[0x17c3];
 if(!phase)return (number(word(p+0x17cc))>0)&&(word(p+0x16d0)&0x80u)&&
    completed_registered_motion_call(s,0,2,flags)&&
    ((!r104 && (bound_recovery_row(s,0x9b0)||bound_recovery_row(s,0x9b8)||bound_recovery_row(s,0x9c0))) ||
     bound_recovery_row(s,0x9d0)||bound_recovery_row(s,0x9d8));
 if(phase==1||phase==8)return completed_registered_motion_call(s,0,3,flags)&&bound_recovery_row(s,0xadc);
 return phase==9&&completed_registered_motion_call(s,0,10,flags)&&bound_recovery_row(s,r104?0x18f0:0x828);
}

/* 257DA4 takes the 270C78 stun exit when the 358 get-up ends with
 * time left. Unlike 24DD10 front recoil, this C1 uses a ten-frame blend. */
static int getup_stun_interval(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 /* A new stun at 257D88 can leave either actor on the shorter 368.
  * With the manager free 262CC4 can select 0F01 on live SEQ10,
  * before either actor reaches the final frame at 257DBC. */
 const int fresh=bound_recovery_row(s,0x368);
 const unsigned frames=fresh?46u:71u,first=fresh?35u:57u;
 if(!completed_registered_motion_call(s,0,10,p[0x17c3]?2:0)||
    (!fresh&&!bound_recovery_row(s,0x358))||m->motion.frames!=frames||
    !(word(p+0x16d0)&0x80u)||p[0x436]>1||
    /* A live SEQ10 interval can precede the last sample. A completed
     * sample at the clamped last frame must still carry its end flag. */
    (!p[0x436]&&m->sequence_time>=frames-1)||
    (p[0x436]&&word(p+0x430)!=bits((float)(frames-1))))return 0;
 uint16_t count,flags;
 const uint8_t *intervals=gh_twin_sample_intervals(m,p,1,&count,&flags);
 return intervals&&count==2&&flags==0x10&&half(intervals+8)==first&&half(intervals+10)==frames&&
    half(intervals+12)==flags&&m->sequence_time>=first&&m->sequence_time<=frames-1;
}

/* 258114 leaves 214/215 in phase zero. The first dispatch indexes
 * 442670 by dep-205, the phase-eight dispatch indexes 442860 by dep-202. */
static int registered_boss_stun_motion(const gh_enemy202_move *s,const uint8_t *p)
{
 if(half(p+0x2f4)!=0x0f01||!registered_boss_stun_owner(s,p)||
    !isfinite(number(word(p+0x17cc)))||!isfinite(number(word(p+0x600)))||
    !isfinite(number(word(p+0x5a8)))||!(number(word(p+0x5a8))>0))return 0;
 const unsigned stamp=s->runtime.entry->request.entry_number;
 const uint8_t *start=elf_span(s->elf,s->elf_bytes,0x4426ac+stamp*4u,4);
 const uint8_t *recover=elf_span(s->elf,s->elf_bytes,0x4428a8+stamp*4u,4);
 if(!start||word(start)!=0x2581fc||!recover||word(recover)!=0x2588ac)return 0;
 const unsigned phase=p[0x2f6];
 if(!phase)return number(word(p+0x17cc))>0&&(word(p+0x16d0)&0x80u)&&
    (registered_boss_front_stun_motion(s,p)||(gh_twin_getup_damage(p)&&getup_stun_interval(s,p)));
 const uint16_t flags=p[0x17c3]?2:0;
 if(phase==1||phase==8)return completed_registered_motion_call(s,0,3,flags)&&bound_recovery_row(s,0x5f0);
 return phase==9&&completed_registered_motion_call(s,0,10,flags)&&bound_recovery_row(s,0x10a8);
}

static int registered_card_stun_motion(const gh_enemy202_move *s,const uint8_t *p)
{
 if(half(p+0x2f4)!=0x0f01||!registered_em27_stun_owner(s,p))return 0;
 const uint8_t *start=elf_span(s->elf,s->elf_bytes,0x4426f8,4);
 const uint8_t *recover=elf_span(s->elf,s->elf_bytes,0x4428f4,4);
 if(!start||word(start)!=0x2581fc||!recover||word(recover)!=0x25886c)return 0;
 const unsigned phase=p[0x2f6];
 if(!phase&&p[0x436]&&word(p+0x17b4)==12&&exchanged_stun_target(s,p)&&
    (bound_recovery_row(s,0x7a4)||bound_recovery_row(s,0x7ac))){
    const gh_actor_motion *m=s->runtime.motion;
    return !half(p+0x568)&&number(word(p+0x17cc))>0&&(word(p+0x16d0)&0x80u)&&
       !half(p+0x3ac)&&m->motion.frames&&m->sequence_time==m->motion.frames-1&&
       word(p+0x430)==bits(m->sequence_time)&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
       completed_interval_sample(m,p,1);
 }
 /* 24EB84/24EBA4/24EC08 select010F from the issued rear540.
  * 2581FC consumes that invocation, independently of front2E0/get-up. */
 if(!phase&&word(p+0x17b4)==24&&registered_balcony_unarmed(s,p)&&
    number(word(p+0x17cc))>0&&!half(p+0x568)&&
    completed_registered_motion_call(s,0,2,0x40u|2u*p[0x17c3])&&
    bound_recovery_row(s,0x540)&&s->runtime.motion->motion.frames==39&&
    completed_interval_sample(s->runtime.motion,p,1))return 1;
 if(!phase)return number(word(p+0x17cc))>0&&(word(p+0x16d0)&0x80u)&&
    (card_front_stun_hit(s,p)?
        (!half(p+0x568)&&registered_card_front_clip(s,p)):
     (word(p+0x17b4)==12||word(p+0x17b4)==24)?
        (!half(p+0x568)&&(registered_card_front_clip(s,p)||getup_stun_interval(s,p))):
        r105_square_stun_clip(s,p));
 const uint16_t flags=p[0x17c3]?2:0;
 if(phase==1||phase==8)return completed_registered_motion_call(s,0,3,flags)&&bound_recovery_row(s,0x5f0);
 return phase==9&&completed_registered_motion_call(s,0,10,flags)&&bound_recovery_row(s,0x98);
}

static int registered_em26_stun_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_em26_stun_resource(&s->runtime.motion->b) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || half(p + 0x2f4) != 0xf01 || p[0x2f7] ||
      s->runtime.timers != &s->enemy->timers || s->runtime.timers->held || s->runtime.timers->loose ||
      s->runtime.timers->room_weapon_handle || s->runtime.timers->room_weapon_factory ||
      !isfinite(number(word(p + 0x17cc))) || !isfinite(number(word(p + 0x600))) ||
      !isfinite(number(word(p + 0x5a8))) || !(number(word(p + 0x5a8)) > 0))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned phase = p[0x2f6];
  if (!phase)
    return number(word(p + 0x17cc)) > 0 && (word(p + 0x16d0) & 0x80u) && gh_em26_32_row(m) == 0xe1c &&
           m->motion.frames == 110 && p[0x436] && m->sequence_time == 109.0f &&
           word(p + 0x430) == 0x42da0000u && !half(p + 0x3ac) && !m->step_stage && !m->sequence_stage &&
           !m->sequence_pending;
  if (phase == 1 || phase == 8)
    return gh_em26_stun_row(m) == 0xf1c;
  return phase == 9 && gh_em26_stun_row(m) == 0xcf8;
}
static int registered_native276_stun_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r700_native_boss_combat_owner(s, p) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !gh_r700_native19_paid(p) || half(p + 0x2f4) != 0xf01 ||
      p[0x2f7] || p[0x17c3] || !isfinite(number(word(p + 0x17cc))) || !isfinite(number(word(p + 0x600))) ||
      !isfinite(number(word(p + 0x5a8))) || !(number(word(p + 0x5a8)) > 0))
    return 0;
  const unsigned phase = p[0x2f6];
  if (!phase) {
    /* 24E2A8/24E35C can select010F at clip end or at the real
     * fifteen-frame600 expiry. Neither requires an invented end sample. */
    const int front = completed_registered_motion_call(s, 0, 2, 0) && bound_recovery_row(s, 0x2364);
    const int rear = completed_registered_motion_call(s, 0, 2, 0x40) && bound_recovery_row(s, 0x236c);
    return number(word(p + 0x17cc)) > 0 && (word(p + 0x16d0) & 0x80u) && !half(p + 0x568) &&
           (p[0x436] || number(word(p + 0x600)) <= 0) && (front || rear) &&
           !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
           !s->runtime.motion->sequence_pending;
  }
  const unsigned row = gh_r700_native_stun_row(s->runtime.motion);
  return ((phase == 1 || phase == 8) && row == 0x5f0) || (phase == 9 && row == 0x2274);
}
static int registered_r200_em1a_stun_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_r200_em1a_stun_resource(&s->runtime.motion->b) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || half(p + 0x2f4) != 0xf01 || p[0x2f7] ||
      s->runtime.timers != &s->enemy->timers || s->runtime.timers->held || s->runtime.timers->loose ||
      s->runtime.timers->room_weapon_handle || s->runtime.timers->room_weapon_factory ||
      !isfinite(number(word(p + 0x17cc))) || !isfinite(number(word(p + 0x600))) ||
      !isfinite(number(word(p + 0x5a8))) || !(number(word(p + 0x5a8)) > 0))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned phase = p[0x2f6];
  if (!phase)
    return number(word(p + 0x17cc)) > 0 && gh_r200_em1a_stun_prior(m);
  if (phase == 1 || phase == 8)
    return gh_r200_em1a_stun_row(m) == 0x1348;
  return phase == 9 && gh_r200_em1a_stun_row(m) == 0x10a8;
}

static int registered_stun_motion(const gh_enemy202_move *s,const uint8_t *p)
{
  return half(p + 0x2f4) == 0x0f01 &&
         (r101_arena_md0_square_stun_motion(s, p) || registered_r103_md1_stun_motion(s, p) ||
          registered_native276_stun_motion(s, p) || registered_em26_stun_motion(s, p) ||
          registered_r200_em1a_stun_motion(s,p) ||
          registered_md2_stun_motion(s, p) || registered_boss_stun_motion(s, p) ||
          registered_card_stun_motion(s, p));
}

/* 4426DC -> 25825C and 4428D8 -> 2589BC. The child owns these
 * invocations independently of the actor which originally spawned it. */
static int registered_devil_stun_motion(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!registered_transform_stun_owner(s,p)||!registered_devil_resource(s)||
    !positive_hp(p)||half(p+0x2f4)!=0x0f01||p[0x2f7]||word(p+0x6ec)||
    s->runtime.entry->resource.file_extent<0x1bc8)return 0;
 const unsigned phase=p[0x2f6];
 if(!phase)return number(word(p+0x17cc))>0&&(word(p+0x16d0)&0x80u)&&!half(p+0x568)&&
    gh_actor_motion_bound_transform_front(s->runtime.motion,1);
 if(phase!=1&&phase!=8&&phase!=9)return 0;
 return runtime_motion_invocation(s,0,phase==9?10:3,p[0x17c3]?2:0,1,1)&&
    bound_recovery_row(s,phase==9?0x1bc0:0x5f0);
}

/* Original 2580B8 stun motions, followed by the 258834 recovery. */
static gh_actor_motion_status advance_stun_002580b8(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=6, SAMPLE, ROTATE, TRANSLATE, TAIL, CHOOSE, STUN_RETURNED };
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_enemy_entry *entry=runtime->entry;
    gh_actor_motion *motion=runtime->motion;
    const gh_boot_work *work=entry->b.work;
    gh_title_player_view *actor=&entry->object.view;
    const int devil=!s->enemy;
    const int r104 = !devil && r104_stun_resource(s, p);
    const int md2 = !devil && (r104 || registered_md2_stun_resource(s, p));
    if (r104 && (!s->wait_resource.owner || !same_wait_resource(s, entry) ||
                 (s->state1_phase <= TAIL && !(s->state1_phase == BIND && s->substate67_motion.active) &&
                  !registered_md2_stun_motion(s, p))))
      return stop(s, 0x2580b8, GH_ACTOR_MOTION_UNSUPPORTED);
    const int md1=!devil&&gh_r103_md1_stun_resource(&motion->b);
    const int side_md0 = !devil && r101_arena_md0_square_owner(s, p);
    if (side_md0 && s->state1_phase <= TAIL && !(s->state1_phase == BIND && s->substate67_motion.active) &&
        !r101_arena_md0_square_stun_motion(s, p))
      return stop(s, 0x2580b8, GH_ACTOR_MOTION_UNSUPPORTED);
    const int em26=!devil&&gh_em26_stun_resource(&motion->b);
    const int em1a=!devil&&gh_r200_em1a_stun_resource(&motion->b);
    const int native=!devil&&r700_native_boss_combat_owner(s,p)&&gh_r700_native19_paid(p);
    const int boss=!devil&&r103_arena_boss(entry);
    /* Both exchanged MD0 placements dispatch through the same
     * 4426F8 / 4428F4 leaves. Recheck the live resource on retries. */
    const int room_pickup=!devil&&exchanged_stun_target(s,p);
    const int exchanged=room_pickup||gh_enemy_em27_knockdown_owner(motion->b.model);
    if(exchanged&&(!s->wait_resource.owner||!registered_em27_stun_owner(s,p)||
       (s->state1_phase>BIND&&s->state1_phase<=CHOOSE&&!registered_card_stun_motion(s,p))))
        return stop(s,0x2580b8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(boss&&(!s->wait_resource.owner||
       (s->state1_phase>BIND&&s->state1_phase<=TAIL&&!registered_boss_stun_motion(s,p))))
        return stop(s,0x2580b8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(md1&&(!s->wait_resource.owner||!same_wait_resource(s,entry)||
       (s->state1_phase<=TAIL&&!(s->state1_phase==BIND&&s->substate67_motion.active)&&
        !registered_r103_md1_stun_motion(s,p))))return stop(s,0x2580b8,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(devil&&(!s->wait_resource.owner||!registered_devil_resource(s)||
       (s->state1_phase<=TAIL&&!(s->state1_phase==BIND&&s->substate67_motion.active)&&
        !registered_devil_stun_motion(s,p))))return stop(s,0x2580b8,GH_ACTOR_MOTION_UNSUPPORTED);
    if (native && (!s->wait_resource.owner || !same_wait_resource(s, entry) ||
                   (s->state1_phase <= TAIL && !(s->state1_phase == BIND && s->substate67_motion.active) &&
                    !registered_native276_stun_motion(s, p))))
      return stop(s, 0x2580b8, GH_ACTOR_MOTION_UNSUPPORTED);
    if (em26 && (!s->wait_resource.owner || !same_wait_resource(s, entry) ||
                 (s->state1_phase <= TAIL && !(s->state1_phase == BIND && s->substate67_motion.active) &&
                  !registered_em26_stun_motion(s, p))))
      return stop(s, 0x2580b8, GH_ACTOR_MOTION_UNSUPPORTED);
    if(em1a&&(!s->wait_resource.owner||!same_wait_resource(s,entry)||
       (s->state1_phase<=TAIL&&!(s->state1_phase==BIND&&s->substate67_motion.active)&&
        !registered_r200_em1a_stun_motion(s,p))))return stop(s,0x2580b8,GH_ACTOR_MOTION_UNSUPPORTED);
    if (!devil && s->wait_resource.owner && s->pending_ai_pc == 0x2580b8 &&
        ((!side_md0 && !native && !em26 && !em1a && !md2 && !md1 && !boss && !exchanged) ||
         (s->state1_phase == BIND && !s->substate67_motion.active && !registered_stun_motion(s, p))))
      return stop(s, 0x2580b8, GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->state1_phase==BIND){
        const unsigned phase=p[0x2f6];
        if(p[0x2f7]||(phase>1&&phase!=8&&phase!=9))
            return stop(s,0x2581ac,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(phase&1u)){
            /* 0200 and the twins share 2581FC (5F0), then diverge at 258834. */
            const size_t row=em1a?(phase==8?0x10a8u:0x1348u):
                native?(phase==8?0x2274u:0x5f0u):em26?(phase==8?0xcf8u:0xf1cu):
                devil?(phase==8?0x1bc0u:0x5f0u):boss?(phase==8?0x10a8u:0x5f0u):
                md1?(phase==8?0x648u:0x5f0u):r104?(phase==8?0x18f0u:0xadcu):
                (md2||r103_arena_em0a(entry))?
                (phase==8?0x828u:0xadcu):(phase==8?0x98u:0x5f0u);
            const gh_object_view *res=&entry->resource;
            if(!res->bytes||!res->file_extent_known||res->file_extent<row+8||
               res->file_extent>res->size||motion->b.resource!=res->bytes)
                return stop(s,phase==8?0x258a10:0x258288,GH_ACTOR_MOTION_BOUNDS);
            /* 258290 calls 26B1E8 once before the first 5F0 bind. */
            if(room_pickup&&!phase&&runtime->timers->room_weapon_handle){
                const gh_actor_motion_status dropped=gh_enemy_timers_drop_room_weapon_0026b1e8(
                    runtime->timers,entry,s->enemy->b.actors,NULL,&pc);
                if(dropped)return stop(s,pc?pc:0x26b1e8,dropped);
            }
            if(word(p+0x6ec)||gh_enemy_timers_weapon_kind(runtime->timers))
                return stop(s,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_actor_motion_call *call=&s->substate67_motion;
            gh_actor_motion_status status;
            if(!call->active){
                status=gh_actor_motion_call_open_parameters_002a8578(call,motion,&motion->b,
                    word(res->bytes+row),word(res->bytes+row+4),0,phase==8?10:3,p[0x17c3]?2:0,1);
                if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
            }
            if ((r104 || side_md0 || native || em26 || em1a || md1 || boss || exchanged || devil) &&
                (!recovery_call_has_row(s, row) || !call->release_previous || call->start_frame_bits ||
                 call->blend_frames != (phase == 8 ? 10u : 3u) || call->flags != (p[0x17c3] ? 2u : 0u) ||
                 call->next.model != motion->b.model || call->next.work != work ||
                 call->next.resource_bytes != res->file_extent || call->next.borrowed_resource_owner ||
                 call->next.borrowed_resource_entry || call->next.borrowed_resource_handle ||
                 call->next.borrowed_resource_pools || call->next.borrowed_resource_snapshot_known))
              return stop(s, 0x2580b8, GH_ACTOR_MOTION_UNSUPPORTED);
            status=gh_actor_motion_call_step_002a8578(call);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
            if(phase==8)put(p+0x600,0x41700000u);
            else{
                put(p+0x5f0,1);
                put(p+0x16ec,0);
            }
            ++p[0x2f6];
        }
        s->state1_phase=SAMPLE;
    }
    if(s->state1_phase==SAMPLE){
        int ended;
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        (void)ended;
        s->state1_phase=ROTATE;
    }
    if(s->state1_phase==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=TRANSLATE;
    }
    if(s->state1_phase==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=TAIL;
    }
    if(s->state1_phase==TAIL){
        if(p[0x2f6]==1&&number(word(p+0x17cc))<=0.0f)p[0x2f6]=8;
        if(p[0x2f6]==9){
            const float remaining=number(word(p+0x600)),rate=number(word(p+0x5a8));
            fenv_t env;
            if(!isfinite(remaining)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x258a7c,GH_ACTOR_MOTION_UNSUPPORTED);
            const float next=sub(remaining,rate);
            if(fesetenv(&env))return stop(s,0x258a7c,GH_ACTOR_MOTION_CALLEE);
            put(p+0x600,bits(next));
            if(next<=0){
                put(p+0x16dc,0);
                s->state1_phase=CHOOSE;
            }
        }
        if(s->state1_phase==TAIL)s->state1_phase=STUN_RETURNED;
    }
    if(s->state1_phase==CHOOSE){
        const gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->state1_phase=STUN_RETURNED;
    }
    if(s->state1_phase==STUN_RETURNED&&s->substate67_stage<5){
        /* Original274150 returns before AT outside0200/0204. Preserve
         * its unresolved query rather than bypassing the original call. */
        if(md2&&(work->room==0x200||work->room==0x204)&&!(number(word(p+0x1734))>0))
            return stop(s,0x274150,GH_ACTOR_MOTION_UNSUPPORTED);
        if(number(word(p+0x1734))>0)enemy_decision(p,0,0x89,0);
        s->substate67_stage=5;
        s->state1_phase=STUN_RETURNED;
    }
    if(side_md0||native||em26||em1a||md2||md1||boss||exchanged||devil){
        /* 24C0F0 calls stepFadeIn/camera opacity after every state1
         * handler. It does not run23A950's state0 field-clearing tail. */
        const gh_actor_motion_status status=advance_fade_opacity(s,p,0);
        return status?status:advance_after_mode_handler(s,p);
    }
    return advance_state0_tail(s,p);
}
