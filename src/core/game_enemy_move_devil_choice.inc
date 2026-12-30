/* Shared own-resource EM20 invocation, independent of placement. The
 * constructor owns MD0/TM3 and its captured issued source after the parent
 * retires. Each consumer checks its own original motion call. */
static int registered_devil_resource(const gh_enemy202_move *s)
{
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 return !s->enemy&&e&&m&&same_wait_resource(s,e)&&gh_enemy_entry_has_registered_transform_resource(e)&&
    registered_motion(&s->runtime)&&m->b.model->motion_owner==m&&
    m->b.resource_bytes==e->resource.file_extent&&!m->b.borrowed_resource_owner&&
    !m->b.borrowed_resource_entry&&!m->b.borrowed_resource_pools&&
    !m->b.borrowed_resource_handle&&!m->b.borrowed_resource_snapshot_known;
}
/* 43DBC0/C4/C8 and43E130/134/138 share the original EM20
 * front-reaction leaves for220/221/222. The issued resource belongs
 * to the transformed child, independently of the interrupted action. */
static int registered_devil_reaction_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !p || !registered_devil_resource(s))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const unsigned dep = e->request.dependency_kind;
  return dep >= 0x220 && dep <= 0x222 && e->object.view.bytes == p && e->request.object_kind == 0x220 &&
         half(p + 0x2fe) == 0x220 && e->request.entry_number == 0xff && half(p + 0x640) == 0xff &&
         word(p + 0x564) == dep && p[0x17c3] <= 1;
}
/*43DE00/04 select24D374 for registered220/221 rear Square.
 * Keep the real paid debit independently of the interrupted own C1. */
static int registered_devil_square_rear(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!registered_devil_reaction_owner(s, p) || s->enemy ||
      (s->runtime.entry->request.dependency_kind != 0x220 &&
       s->runtime.entry->request.dependency_kind != 0x221) ||
      (s->pending_ai_pc && s->pending_ai_pc != 0x24c3c8) || half(p + 0x2f4) != 1 ||
      /* The angle probe sees phase zero before it sets the rear phase to two. */
      (p[0x2f6] != 0 && p[0x2f6] != 2 && p[0x2f6] != 3) || p[0x2f7] || !positive_hp(p) || word(p + 0x6ec) ||
      (word(p + 0x17b4) != 3 && word(p + 0x17b4) != 4) ||
      word(p + 0x17ac) != half(p + 0x54a) + word(p + 0x17b4) || word(p + 0x17ac) > half(p + 0x548))
    return 0;
  const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x43dd80 + 4u * (word(p + 0x564) - 0x200), 4);
  return leaf && word(leaf) == 0x24d374;
}

/* One issued reaction survives the caller's AI changes. 24E974 binds
 * rear540;24ECDC/24ECEC then call274238/262AA8 without another C1.
 * Authenticate that source once for recovery, chooser, stun and body tail.
 * Return1 for front,2 for rear. This is NOT a new-hit/packed-state gate. */
static int registered_devil_retained_reaction(const gh_enemy202_move *s)
{
  if (!s || !s->runtime.entry || !s->runtime.motion)
    return 0;
  const uint8_t *p = s->runtime.entry->object.view.bytes;
  if (!registered_devil_reaction_owner(s, p))
    return 0;
  uint32_t caller = s->pending_ai_pc;
  /* A fresh Move has not selected its original state1 callee yet. */
  if (!caller) {
    if (half(p + 0x2f4) == 1)
      caller = 0x24c3c8;
    else if (half(p + 0x2f4) == 0x101)
      caller = 0x24da80;
  }
  if (caller != 0x24c3c8 && caller != 0x24da80)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned mirror = 2u * p[0x17c3], start = m->start_frame_bits;
  if (!runtime_motion_invocation(s, start, 2, m->flags, 1, 1))
    return 0;
  if (m->flags == (0x40u | mirror) && (!start || start == 0x41200000u) && bound_recovery_row(s, 0x540))
    return 2;
  if (start || m->flags != mirror)
    return 0;
  if (caller == 0x24da80)
    return bound_recovery_row(s, 0x1d08) ? 1 : 0;
  return (bound_recovery_row(s, 0x1cf8) || bound_recovery_row(s, 0x1d00)) ? 1 : 0;
}
static int registered_devil_rear_pair(const gh_enemy202_move *s,const uint8_t *p)
{
 return s&&s->runtime.entry&&s->runtime.entry->object.view.bytes==p&&
    registered_devil_retained_reaction(s)==2;
}
/* Both real23AFD8 C1 invocations, retained through their sampler/chooser. */
static int registered_devil_counter_pair(const gh_enemy202_move *s)
{
 if(!registered_devil_resource(s))return 0;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_object_view *r=&e->resource;const gh_actor_motion_invocation *c=&m->original_call;
 if(r->file_extent<0x1d60||!m->bound||!m->complete||!m->sequence_valid||
    m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||!c->complete||!c->release_previous||
    c->model!=m->b.model||c->work!=e->b.work||c->resource!=r->bytes||c->resource_bytes!=r->file_extent||
    c->motion_offset!=m->motion.offset||c->candidate_offset!=m->sequence_offset||
    c->start_frame_bits||m->start_frame_bits||c->blend_frames!=m->blend_frames||
    c->flags!=(e->object.view.bytes[0x17c3]?2u:0u)||m->flags!=c->flags)return 0;
 const size_t row=c->blend_frames==3?0x1d50:c->blend_frames==10?0x1d58:SIZE_MAX;
 const uint8_t *p=e->object.view.bytes;
 if(half(p+0x2f4)==0x6900&&((p[0x2f6]<=1&&row!=0x1d50)||(p[0x2f6]==3&&row!=0x1d58)))return 0;
 return row!=SIZE_MAX&&c->motion_offset==word(r->bytes+row)&&c->candidate_offset==word(r->bytes+row+4);
}
static int registered_devil_counter_motion(const gh_enemy202_move *s)
{
 return s->pending_ai_pc==0x23afd8&&registered_devil_counter_pair(s);
}
static unsigned registered_devil_ranged_index(const gh_enemy202_move *s)
{
    return s->pending_ai_pc==0x2269f0&&registered_devil_resource(s)?
        gh_actor_motion_transform_ranged_effect(s->runtime.motion):0;
}

/* 211C08 idle and 213EA8 chase have the same C1/start0/mix10 contract.
 * 2140D0 uses a single pair, unlike the two idle rows. */
static int registered_devil_locomotion(const gh_enemy202_move *s,uint32_t pc)
{
 if(s->pending_ai_pc!=pc||!registered_devil_resource(s))return 0;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_object_view *r=&e->resource;const gh_actor_motion_invocation *call=&m->original_call;
 if(r->file_extent<0x1bd0||!m->bound||!m->complete||!m->sequence_valid||
    m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||!call->complete||!call->release_previous||
    call->model!=m->b.model||call->work!=e->b.work||call->resource!=r->bytes||call->resource_bytes!=r->file_extent||
    call->motion_offset!=m->motion.offset||call->candidate_offset!=m->sequence_offset||
    call->start_frame_bits||m->start_frame_bits||call->blend_frames!=10||m->blend_frames!=10||
    call->flags!=(m->b.model->root.bytes[0x17c3]?2u:0u)||m->flags!=call->flags)return 0;
 if(pc==0x213ea8)return bound_recovery_row(s,0x1c00);
 return pc==0x211c08&&(bound_recovery_row(s,0x1bc0)||bound_recovery_row(s,0x1bc8));
}

static int registered_devil_idle_motion(const gh_enemy202_move *s)
{
 return registered_devil_locomotion(s,0x211c08);
}

/* 218AF8 calls262AA8 after the selector12 holding motion (C1), not
 * the idle211C08 C1. Authenticate that actual completed invocation. */
static int registered_devil_retreat_motion(const gh_enemy202_move *s)
{
 if(s->pending_ai_pc!=0x217980||!registered_devil_resource(s))return 0;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const uint8_t *p=e->object.view.bytes;const gh_object_view *r=&e->resource;
 const gh_actor_motion_invocation *call=&m->original_call;
 const unsigned mirror=p[0x17c3]?2u:0u;
 return half(p+0x2f4)==0x1200&&p[0x2f6]==7&&r->file_extent>=0x1bc8&&
    m->bound&&m->complete&&m->sequence_valid&&m->motion.bytes==r->bytes&&
    m->motion.size==r->file_extent&&call->complete&&call->release_previous&&
    call->model==m->b.model&&call->work==e->b.work&&call->resource==r->bytes&&
    call->resource_bytes==r->file_extent&&call->motion_offset==word(r->bytes+0x1bc0)&&
    call->candidate_offset==word(r->bytes+0x1bc4)&&call->motion_offset==m->motion.offset&&
    call->candidate_offset==m->sequence_offset&&!call->start_frame_bits&&!m->start_frame_bits&&
    call->blend_frames==10&&m->blend_frames==10&&call->flags==mirror&&m->flags==mirror;
}

/* 23566C opens EM20 1D90 with mix10. 236CE4 binds the paired hold
 * at 1D98 with zero blend and flags. Both use C1/start0.
 * This is a native owner certificate, never an enemy-wrapper cast. */
static int registered_devil_grab_motion(const gh_enemy202_move *s)
{
 const int hold=s->pending_ai_pc==0x236c60;
 if((!hold&&s->pending_ai_pc!=0x234d30)||!registered_devil_resource(s))return 0;
 const uint32_t row=hold?0x1d98:0x1d90,blend=hold?0:10;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_object_view *r=&e->resource;const gh_actor_motion_invocation *c=&m->original_call;
 return r->file_extent>=row+8&&m->bound&&m->complete&&m->sequence_valid&&
    m->motion.bytes==r->bytes&&m->motion.size==r->file_extent&&c->complete&&c->release_previous&&
    c->model==m->b.model&&c->work==e->b.work&&c->resource==r->bytes&&c->resource_bytes==r->file_extent&&
    c->motion_offset==word(r->bytes+row)&&c->candidate_offset==word(r->bytes+row+4)&&
    c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
    !c->start_frame_bits&&!m->start_frame_bits&&c->blend_frames==blend&&m->blend_frames==blend&&
    c->flags==m->flags&&(hold?!c->flags:!(c->flags&~2u));
}

/* 21F5A4 opens the authored EM20 attack row with start0/blend10/C1.
 * The original selector is shared across rooms; authenticate its actual own
 * resource and completed call rather than a placement or legacy wrapper. */
static int registered_devil_attack_motion(const gh_enemy202_move *s)
{
 if(s->pending_ai_pc!=0x21a538||!registered_devil_resource(s))return 0;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_object_view *r=&e->resource;const gh_actor_motion_invocation *c=&m->original_call;
 if(r->file_extent<0x1c4c||!m->bound||!m->complete||!m->sequence_valid||
    m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||!c->complete||!c->release_previous||
    c->model!=m->b.model||c->work!=e->b.work||c->resource!=r->bytes||c->resource_bytes!=r->file_extent||
    c->motion_offset!=m->motion.offset||c->candidate_offset!=m->sequence_offset||
    c->start_frame_bits||m->start_frame_bits||c->blend_frames!=10||m->blend_frames!=10||
    c->flags!=m->flags||(c->flags&~2u))return 0;
 if(e->request.dependency_kind==0x222)return gh_r301_devil222_attack_row(m)!=0;
 if(e->request.dependency_kind==0x221){
    unsigned effect;
    return gh_actor_motion_street_melee(m,&effect);
 }
 return (c->motion_offset==word(r->bytes+0x1c30)&&
          (c->candidate_offset==word(r->bytes+0x1c34)||c->candidate_offset==word(r->bytes+0x1c38)))||
        (c->motion_offset==word(r->bytes+0x1c44)&&c->candidate_offset==word(r->bytes+0x1c48));
}

static size_t devil_combo_row(unsigned phase)
{
 return phase==2?0x1c7c:phase==4?0x1c90:0x1ca4;
}

/* 21FD50 retains the last issued call until 3/5/7 advances. Rank
 * five selects +8, so compare the actual pair even on the next tick. */
static int registered_devil_combo_motion(const gh_enemy202_move *s,const uint8_t *p)
{
 if(s->pending_ai_pc!=0x21fd50||!registered_devil_resource(s)||p[0x17c3]>1||
    half(p+0x2f4)!=0x1600||p[0x2f7]||p[0x2f6]<3||p[0x2f6]>7)return 0;
 const gh_actor_motion *m=s->runtime.motion;
 const unsigned phase=(p[0x2f6]-1u)&~1u;
 const size_t row=devil_combo_row(phase);
 const uint8_t *r=m->b.resource;
 return m->b.resource_bytes>=row+12&&m->motion.offset==word(r+row)&&
    (m->sequence_offset==word(r+row+4)||m->sequence_offset==word(r+row+8))&&
    runtime_motion_invocation(s,0,phase==2?5:2,2u*p[0x17c3],1,1);
}

static int devil_combo_admission(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!registered_devil_resource(s)||p[0x17c3]>1)return 0;
 const gh_enemy_entry *entry=s->runtime.entry;
 const int standing=gh_enemy_entry_standing_transform(entry);
 const int street=entry->request.dependency_kind==0x221;
 if(entry->b.work->room!=0x105&&!standing&&!street)return 0;
 if(s->substate67_stage)return 1;
 if(word(p+0x2f4)==0x1600u){
    if(street)return (bound_recovery_row(s,0x1bc0)||bound_recovery_row(s,0x1bc8))&&
        runtime_motion_invocation(s,0,10,2u*p[0x17c3],1,1);
    /* 23D7D0 can choose 16 on the deflect clip's first SEQ10.
     * Keep the exact 1D60 call until the opening 21FD50 bind. */
    if(standing&&gh_actor_motion_bound_deflect(s->runtime.motion,0x1d60))
        return (half(p+0x3ac)&0x10u)&&runtime_motion_invocation(s,0,1,2u*p[0x17c3],1,1);
    /* 262AA8 can replace 24DA80 without an intervening idle.
     * The original 1D08 call remains bound until the first combo C1. */
    if(gh_actor_motion_bound_transform_front(s->runtime.motion,1))
        return runtime_motion_invocation(s,0,2,2u*p[0x17c3],1,1);
    /* 23AFD8 can also choose 16 before replacing its counter clip.
     * Its dispatch PC has changed. The recorded call has not. */
    if(registered_devil_counter_pair(s))return 1;
    return (bound_recovery_row(s,0x1bc0)||bound_recovery_row(s,0x1bc8))&&
        runtime_motion_invocation(s,0,10,2u*p[0x17c3],1,1);
 }
 return registered_devil_combo_motion(s,p);
}

static int registered_devil_air_landing(const gh_enemy202_move *s)
{
    const uint8_t *p=s->runtime.entry->object.view.bytes;
    return s->pending_ai_pc==0x2557f8&&registered_devil_resource(s)&&p[0x17c3]<=1&&
        gh_actor_motion_bound_transform_air(s->runtime.motion,1);
}

/* Devil 0220 within the rank >= 3 idle radius. Attack choice at 262AA8
 * consumes the rear reaction and melee or ranged draws before 212670. */
static gh_actor_motion_status devil_near_choice_00262aa8(gh_enemy202_move *s,uint8_t *p,
    int idle_caller,int *chosen)
{
    *chosen=0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_boot_work *work=entry->b.work;
    gh_game_init_state *init=entry->b.init;
    const uint8_t *manager=init->enemies;
    const float distance=number(word(p+0x618));
    const uint32_t route=word(p+0x16d4),behavior=word(p+0x16d0);
    const float behind=number(word(p+0x760)),face=number(word(p+0x768));
    const float guard=number(word(p+0x17cc));
    const int registered=idle_caller?registered_devil_idle_motion(s):
        (registered_devil_locomotion(s,0x213ea8)||registered_devil_retreat_motion(s)||registered_devil_attack_motion(s)||
         registered_devil_retained_reaction(s)||
         registered_devil_counter_motion(s)||registered_devil_air_landing(s)||
         registered_devil_combo_motion(s,p));
    if ((entry->transform_owner && !registered) ||
        /* Both 220 and 221 use 263450, 26368C and 272670. */
        (work->room != 0x100 && !registered) ||
        word(p + 0x564) != (registered ? entry->request.dependency_kind : 0x220) || !isfinite(distance) ||
        distance < 0 || !isfinite(behind) || !isfinite(face) || !isfinite(guard) || word(p + 0x6ec) ||
        word(p + 0x16c0) || word(p + 0x1734) || word(p + 0x770) ||
        /* 293750 latches the R103 pair's turn request at 5A5. 29050C
         * publishes 5A2 only while both bosses live. 262BD4 checks 5B5
         * independently, even after the pair leaves the room. */
        /* Native R101 transformed220 reaches this chooser with the
         * unrelated manager53B attack-delay byte still60.274150 only
         * applies in200/204;274F50 returns0 for dep!=21C;26E458/6B0
         * apply only in204/501;445970[220-208] is26E698's zero.
         * None consumes or tests53B on this original invocation. */
        /* This registered invocation does not read53B. Keep the unknown
         * legacy domain stopped without an unrelated room exception. */
        (manager[0x53b] && !registered) ||
        manager[0x53d] || manager[0x5b5] ||
        /*262B44 calls26E258 for the live explosive warning at530.
         *4457B0[220..222-20A] all select26E310's literal zero return:
         *these registered devils do not enter the generic escape arm.
         *Continue their original attack/idle choice with no added MT. */
        ((int32_t)word(manager + 0x530) > 0 && !(registered && entry->request.dependency_kind >= 0x220 &&
                                                 entry->request.dependency_kind <= 0x222)) ||
        (word((const uint8_t *)work + 0x5e4) & 0x01000000u) || s->player->size < 0x69c ||
        !s->player_aux_698_known || s->player_aux_698 || word(s->player->bytes + 0x698))
      return stop(s, 0x262aa8, GH_ACTOR_MOTION_UNSUPPORTED);
    /* 262CA4 calls the signed 293100 grab-counter predicate before attack draws. */
    if((int8_t)manager[0x53c]>0)return GH_ACTOR_MOTION_OK;
    if(manager[0x53c])return stop(s,0x293100,GH_ACTOR_MOTION_UNSUPPORTED);
    if(guard>0)return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 212670's rank >= 3 branch yields a 64 or 144 squared approach
     * radius. Its retreat threshold is at most 9 in this distance band. */
    const unsigned rank=word(p+0x16d8);
    if(idle_caller&&!registered&&rank<3&&distance<=144.0f)
        return stop(s,0x212670,GH_ACTOR_MOTION_UNSUPPORTED);

    const int melee_distance=distance<9.0f;
    /* 272588 returns zero for dependency 0220 before searching for a weapon. */

    gh_game_mt random=init->random;
    uint32_t draw,delay=0,next_route=route;
    if((behavior&0x200000u)&&!p[0x1864]&&!word(p+0x16dc)&&
        (int32_t)word(manager+0x514)<=0&&(word(p+0x16ec)||(int32_t)word(manager+0x510)<=0)){
        float actor[3],player[3],target[3],turn;
        if(!position(&entry->object.view,actor)||!position(s->player,player))
            return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
        const float height=ordered_abs(sub(actor[1],player[1]));
        if(fesetenv(&env)||!isfinite(height))
            return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);

        if(height<=1.5f){
            const unsigned category=heat_category(s);
            if(!category)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(target,p+0x1690,12);
            uint32_t pc=0;
            if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);

            if((route&0x08000000u)&&behind>=1.3089969f){
                draw=0;
                if(category<5&&gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                /* 26826C can still consume the second draw. 273C38
                 * rejects EM20's backward evade before making a ray. */
                if(!(draw&1u)&&p[0x17b9]>=2&&p[0x17b9]<4&&distance<6.25f&&
                   gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            }

            static const float actor_limit[]={0,0.5235988f,1.0471976f,1.2217305f,1.5707964f,2.3561945f};
            if(melee_distance&&ordered_abs(turn)<=actor_limit[category]){
                unsigned selector=0x15;
                if(category>=2){
                    if(gh_game_mt_next_0030f348(&random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(draw%5u==3)selector=0x16; /* 265E2C DIVU */
                }
                init->random=random;
                enemy_decision(p,0,selector,0);
                set_attack_timers_0026ee40(init,p,category,100);
                *chosen=1;
                return GH_ACTOR_MOTION_OK;
            }
            if(distance>16&&distance<225&&!word(p+0x16e0)&&ordered_abs(turn)<=actor_limit[category]){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!(draw&3u)||(route&0x800u)){
                    next_route=route&~0x800u;
                    if(category!=1){
                        init->random=random;
                        put(p+0x16d4,next_route);
                        enemy_decision(p,0,0x23,2);
                        set_attack_timers_0026ee40(init,p,category,100);
                        *chosen=1;
                        return GH_ACTOR_MOTION_OK;
                    }
                }
                delay=30;
            }
        }
    }
    float idle_radius=rank>5?144.0f:64.0f,retreat_radius=9.0f;
    if(registered){
        const unsigned category=heat_category(s);
        if(!category)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(rank<3){
            idle_radius=(!rank||(category==2&&rank<2)||category>=3)?number(0x404f5c28):25.0f;
            if(face>=number(0x3f860a92))idle_radius=0;
        }
        static const unsigned retreat_rank[]={0,1,2,3,3,100};
        if(rank<retreat_rank[category])retreat_radius=0;
    }
    if(idle_caller&&distance<=idle_radius&&gh_game_mt_next_0030f348(&random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    init->random=random;
    if(delay)put(p+0x16e0,delay);
    if(next_route!=route)put(p+0x16d4,next_route);
    if(!idle_caller)return GH_ACTOR_MOTION_OK;

    if(distance>idle_radius){
        /* 212864 decrements only a running clock. Without a clock, 212890
         * starts the Devil approach, variant zero. Neither path draws. */
        const uint32_t timer=word(p+0x5f4);
        if(rank>=3&&timer)put(p+0x5f4,timer-1);
        else{
            if(rank<3)put(p+0x5f4,0);
            enemy_decision(p,0,0x12,0);
            *chosen=1;
        }
        return GH_ACTOR_MOTION_OK;
    }
    put(p+0x5f4,60u+20u*(draw%10u)); /* 2129AC DIVU */
    if((registered?distance<retreat_radius:melee_distance&&(heat_category(s)<5||word(p+0x16d8)>=100))){
        /* Original 212A50 retreats with variant 1 inside the rank's
         * squared 9-unit threshold when the attack choice returned zero. */
        enemy_decision(p,0,0x12,1);
        *chosen=1;
    }
    return GH_ACTOR_MOTION_OK;
}

/* 262AA8's original early decisions for dependency 0220 on the R100
 * far path. 212670 chooses the Devil's approach selector after a zero return. */
static gh_actor_motion_status devil_far_idle_00262aa8(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_boot_work *work=entry->b.work;
    const uint8_t *manager=entry->b.init->enemies;
    const float distance=number(word(p+0x618));
    const float go=number(word(p+0x16c0)),avoid=number(word(p+0x1734));
    const float hold=number(word(p+0x770)),guard=number(word(p+0x17cc));
    const int registered=registered_devil_idle_motion(s);
    if((entry->transform_owner&&!registered)||(work->room!=0x100&&!registered)||
        word(p+0x564)!=(registered?entry->request.dependency_kind:0x220)||!isfinite(distance)||distance<=144.0f||
        !isfinite(go)||!isfinite(avoid)||!isfinite(hold)||!isfinite(guard))
        return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(go>0)enemy_decision(p,0,0x13,0);
    else if(avoid>0)enemy_decision(p,0,0x89,0);
    else if(hold>0)enemy_decision(p,0,0x36,0);
    else if(!(word((const uint8_t *)work+0x5e4)&0x01000000u)){
        if(manager[0x53d])enemy_decision(p,0,0x6c,0);
        else{
            if(guard>0)return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!p[0x1864]&&!word(p+0x16dc)&&(int32_t)word(manager+0x514)<=0&&
                (word(p+0x16ec)||(int32_t)word(manager+0x510)<=0)&&
                (word(p+0x16d0)&0x200000u)){
                int chosen;
                const gh_actor_motion_status status=devil_near_choice_00262aa8(s,p,1,&chosen);
                if(status)return status;
                if(!chosen)s->substate67_stage=54;
                return GH_ACTOR_MOTION_OK;
            }
            const unsigned rank=word(p+0x16d8);
            const uint32_t timer=word(p+0x5f4);
            if(rank>=3&&timer){
                put(p+0x5f4,timer-1);
                s->substate67_stage=54;
                return GH_ACTOR_MOTION_OK;
            }
            if(rank<3)put(p+0x5f4,0);
            enemy_decision(p,0,0x12,0);
        }
    }else{
        /* 262AA8 returns zero while Work inhibits attacks. The movement
         * decision still runs in the original caller. */
        return stop(s,0x212670,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_door_jump_0024bda0(gh_enemy202_move *s,const gh_enemy_entry *entry,
    const void *elf,size_t elf_bytes)
{
    if(!s||!entry||!entry->b.work||!entry->object.view.bytes||entry->object.view.size<0x17d4||
        !entry->object.view.alias_f0)return GH_ACTOR_MOTION_ARGUMENT;
    s->frontier=0;
    uint8_t *p=entry->object.view.bytes;const gh_boot_work *work=entry->b.work;
    const uint32_t dependency=word(p+0x564);
    /* Actual24BDA0 exempts220..222 from staggering, but still excludes100. */
    if(work->room==0x100||((dependency<0x220||dependency>0x222)&&
       ((word((const uint8_t *)work+0x210)^word(p+0x17d0))&7u)!=0))
        return GH_ACTOR_MOTION_OK;

    float origin[3],target[3],turn;
    memcpy(origin,p+0x490,12);
    memcpy(target,p+0x16a0,12);
    const float heading=number(word(p+0x104));
    uint32_t pc=0;
    if(gh_player_target_angle_002da038(elf,elf_bytes,origin,target,
        heading,number(0x40490fdb),&turn,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(ordered_abs(turn)>number(0x3f060a92))return GH_ACTOR_MOTION_OK;

    const gh_title_player_view *actor=&entry->object.view;
    if(!gh_scene_at_owns_room(s->scene_jump_at,work->room,&s->scene_jump_room)||
       !position(actor,origin))
        return stop(s,0x2c2b58,GH_ACTOR_MOTION_UNSUPPORTED);
    float yaw;
    int found;
    if(gh_scene_at_find_jump_002c2b58(s->scene_jump_at,&s->scene_jump_room,(uint16_t)work->room,
        origin,target,&yaw,&found,&pc))return stop(s,pc?pc:0x2c2b58,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!found)return GH_ACTOR_MOTION_OK;

    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2da1f8,GH_ACTOR_MOTION_CALLEE);
    float delta=sub(yaw,heading);
    const float pi=number(0x40490fdb),tau=number(0x40c90fdb);
    if(delta>pi)delta=sub(delta,tau);
    if(delta<-pi)delta=add(delta,tau);
    if(fesetenv(&env)||!isfinite(delta))return stop(s,0x2da1f8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(ordered_abs(delta)<=number(0x3f490fdb)){
        memcpy(p+0x6d0,target,12);
        put(p+0x6e0,bits(yaw));
        enemy_decision(p,0,0x74,0);
    }
    return GH_ACTOR_MOTION_OK;
}
