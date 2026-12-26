/* 20D45C tests the completed +41C sample for SEQ100. The 22FC4C
 * thrust can counter before contact or in its clear recovery. The
 * 21F658 jab retains SEQ40 when SEQ10 starts during recovery. */
static int boss_counter_strike_sample(const gh_actor_motion *m,const uint8_t *p,unsigned rank,int paired)
{
    /* 22FAE0 selects either a thrust or the shorter paired strike.
     * 230CE0 binds the adjacent SEQ on both short variants. */
    const uint8_t *r=m->b.resource;
    if(!r||m->b.resource_bytes<0x1b4c)return 0;
    if(paired&&m->motion.offset!=word(r+0x1b40))return gh_twin_sweep_row(m,p)!=0;
    const size_t row=paired?0x1b40:0x144;
    uint16_t count,flags;
    const uint8_t *interval=gh_twin_sample_intervals(m,p,1,&count,&flags);
    const unsigned frames=paired?61:43;
    /* 22FC4C can finish at 60 or cross it from a fractional SEQ10
     * sample. The counter still needs the motion that produced it. */
    const int ended=interval&&paired&&gh_twin_terminal_sample(m,p,rank==5);
    if(!interval||m->motion.offset!=word(r+row)||
       m->sequence_offset!=word(r+row+(rank==5?8:4))||
       m->motion.frames!=frames||(!ended&&(p[0x436]||m->sequence_time>=frames-1)))return 0;
    static const uint16_t lunge[][3]={{23,29,1},{18,29,0x100},{8,29,0x800},{58,61,0x10}};
    static const uint16_t jab[][3]={{22,23,1},{0,43,0x40},{18,23,0x100},{33,43,0x10},{0,22,0x800}};
    const uint16_t (*gates)[3]=paired?lunge:jab;
    if(count!=(paired?4:5))return 0;
    unsigned active=0;
    for(unsigned i=0;i<count;i++,interval+=8){
        if(half(interval)!=gates[i][0]||half(interval+2)!=gates[i][1]||word(interval+4)!=gates[i][2])return 0;
        if(m->sequence_time>=gates[i][0]&&m->sequence_time<=gates[i][1])active|=gates[i][2];
    }
    return flags==active&&(ended?flags==0x10:(paired?(flags==0||flags==0x800):flags==0x50));
}

/* Take has changed the pending action to 7000. Authenticate the last
 * completed sample of the interrupted C1, before the counter binds. */
static int boss_counter_interrupted_motion(const gh_enemy202_move *s,const uint8_t *p,unsigned rank)
{
    const gh_actor_motion *m=s->runtime.motion;
    const gh_object_view *r=&s->runtime.entry->resource;
    /* 22C4FC/22CCD8 bind the paired stride with flags0/release0.
     * D398 refunds HP without replacing that C0. 209040 clears status4
     * before this selector. Keep its fast10C8 separate from C1 approach. */
    if(r->bytes&&r->file_extent>=0x10cc&&m->motion.offset==word(r->bytes+0x10c0)&&
       m->sequence_offset==word(r->bytes+0x10c8)){
        return (rank==3||rank==5)&&p[0x17c3]<=1&&word(p+0x16d4)==0x08001000u&&
            gh_twin_recovery_flags(m,p,word(p+0x16d0),0x04200002u)&&
            registered_motion_invocation(s,0,10,0,1,0)&&m->motion.frames==36&&m->motion.flags==1&&!p[0x436]&&
            completed_interval_sample(m,p,0)&&gh_actor_motion_fast_cursor(m,p,36);
    }
    /* Both 438EBC/C0 enter 22FBA0. The thrust at 22FC4C uses 1B44
     * (1B48 at rank five), with the original blend of three at 230CF8. */
    const int thrust=m->blend_frames==3,turn=m->blend_frames==5;
    if(!completed_registered_motion_call(s,0,thrust?3:turn?5:10,p[0x17c3]?2:0)||p[0x17c3]>1||
       m->step_stage||m->sequence_stage||m->sequence_pending||
       memcmp(p+0x41c,&m->sequence_time,4)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
    if(turn){
        /* 214298 can be interrupted mid-turn or after 2146E8 has
         * chosen a successor. Only the latter clamps the next cursor. */
        if((!bound_recovery_row(s,0x10cc)&&!bound_recovery_row(s,0x10d4))||
           m->motion.frames!=16||(m->motion.flags&1u)||m->sequence_time>15||
           !isfinite(m->step_dt)||m->step_dt<=0||!completed_interval_sample(m,p,0))return 0;
        const float next=m->sequence_time+m->step_dt;
        return next>15?p[0x436]==1&&word(p+0x430)==0x41700000u:
            !p[0x436]&&word(p+0x430)==bits(next);
    }
    /* 213A58 uses the adjacent SEQ on approach. 439090[214-20A]
     * and [215-20A] both lead to 231214. If 20D398 interrupts the
     * formation recipient, 231254's 1C0/1C4 still owns the sample. */
    const int partner=!thrust&&bound_recovery_row(s,0x1c0);
    if(partner||(!thrust&&bound_recovery_row(s,0x10c0))){
        const unsigned frames=partner?51u:36u;
        return m->motion.frames==frames&&!p[0x436]&&m->sequence_time<frames-1&&
            isfinite(m->step_dt)&&m->step_dt>0&&m->sequence_time+m->step_dt<=frames-1&&
            word(p+0x430)==bits(m->sequence_time+m->step_dt)&&completed_interval_sample(m,p,0);
    }
    if(thrust||half(p+0x3ac)==0x50)return boss_counter_strike_sample(m,p,rank,thrust);
    /* Between Take and this selector 2090C4 clears bit 400. */
    if(p[0x436]&&!s->damage.cleared_amplification&&word(p+0x16d4)==0x08001000u&&
       gh_twin_combo_end(m,p,half(p+0x640)))return 1;
    /* 20D45C tests SEQ100 on the completed sample. After contact,
     * 21F658 may retain SEQ40/80 even though 800 and 100 have ended. */
    /* A repeat Take can clear only bit 100. Reconstruct the sampled
     * mask without changing the flags actually consumed by 20D45C. */
    const unsigned cleared=s->damage.cleared_amplification?0x100u:0;
    if(cleared&&(word(p+0x2f4)!=0x7000||s->damage.effect!=0x12||
       s->damage.phase!=5||s->damage.reacted||!half(p+0x17ca)||half(p+0x17ca)>10))return 0;
    unsigned variant;
    const gh_em27_short_attack *short_attack=gh_twin_interrupted_strike(m,p,&variant);
    if(short_attack)return variant==(rank==5)&&!p[0x436]&&m->sequence_time<m->motion.frames-1&&
        !(half(p+0x3ac)&0x12cu)&&!(cleared&&short_attack->row==0x1b18)&&
        completed_interval_with_mask(m,p,short_attack->intervals,cleared);
    /* 2148F4 selects 10E4/10EC by direction XOR mirror. 214BD8 binds
     * the adjacent SEQ at every rank. Neither clip has flag intervals. */
    const int sidestep=bound_recovery_row(s,0x10e4)||bound_recovery_row(s,0x10ec);
    const int recovery=bound_recovery_row(s,0x1a98);
    /* Both 439E08/0C enter 235338. The 23566C grab C1 uses 1B50 except
     * at rank five (1B54). The 23C92C recovery has a fixed SEQ. */
    /* 4379D0/D4 select 220388 (EM14) and 21FF40 (EM15).
     * Both retain their rank-specific pair through 221718. */
    const unsigned stamp=half(p+0x640);
    const size_t pair=stamp?0x138:0x1b24;
    const int combo=stamp<2&&r->file_extent>=pair+12&&m->motion.offset==word(r->bytes+pair);
    const int grab_active=!combo&&!sidestep&&!recovery&&word(p+0x2f4)==0x7000&&
        half(p+0x3ac)==1&&m->sequence_time>=26&&m->sequence_time<=30;
    if(!combo&&half(p+0x3ac)&&!grab_active)return 0;
    if(!recovery&&!sidestep){
        const size_t row=combo?pair:0x1b4c;
        if(r->file_extent<row+12||m->motion.offset!=word(r->bytes+row))return 0;
        /* 23566C chose the SEQ before the player's rank dropped.
         * The old 1B54 sample keeps its fast step until 23E6B0. */
        if(m->sequence_offset!=word(r->bytes+row+(rank==5?8:4))&&
           (combo||rank!=3||m->sequence_offset!=word(r->bytes+0x1b54)||
            m->motion.frames!=66||p[0x436]||!gh_twin_fast_sample(m)||
            !completed_interval_sample(m,p,2)))return 0;
    }
    const size_t o=m->sequence_offset,n=r->file_extent;
    const unsigned count=combo?(stamp?8:6):sidestep?0:recovery?1:2;
    if(o>n||n-o<0x20||memcmp(r->bytes+o,"SEQ\0",4)||r->bytes[o+0x1b]!=1||
       half(r->bytes+o+0x12)!=count)return 0;
    const size_t table=half(r->bytes+o+0x10);
    if(table<0x20||table>n-o||n-o-table<count*8u)return 0;
    if(sidestep)return !p[0x436]&&m->motion.frames==26&&m->sequence_time<25;
    const uint8_t *interval=r->bytes+o+table;
    if(combo){
        /* 20D45C reads the completed sample at +41C. Before SEQ100
         * starts at 13, 1B24 carries 800 and 138 additionally carries
         * C0. At rank five the cursor may already have crossed 13. */
        float next;
        if(p[0x436]||m->motion.frames!=(stamp?96:78)||m->sequence_time>=m->motion.frames-1||
           (stamp&&rank==5&&(!gh_twin_next_cursor(m,&next)||next>95)))return 0;
        if(half(p+0x3ac))
            return !(half(p+0x3ac)&0x12cu)&&completed_interval_with_mask(m,p,count,cleared);
        /* Recovery begins after all overlapping flags have cleared. */
        int recovered=0;
        for(unsigned i=0;i<count;i++,interval+=8){
            const unsigned first=half(interval),last=half(interval+2);
            if(first>last||(m->sequence_time>=first&&m->sequence_time<=last))return 0;
            if(word(interval+4)==0x100&&m->sequence_time>last)recovered=1;
        }
        return recovered;
    }
    /* 20D398 may also select the counter after 23566C enters its
     * active grab interval. Test the completed sample, not +430. */
    if(!recovery&&word(p+0x2f4)==0x7000&&(grab_active||m->sequence_time>30))
        return !p[0x436]&&m->motion.frames==66&&m->sequence_time<55&&
            half(interval)==26&&half(interval+2)==30&&word(interval+4)==1&&
            half(interval+8)==55&&half(interval+10)==66&&word(interval+12)==0x10;
    return half(interval)<=half(interval+2)&&half(interval+4)==1&&
        (recovery?m->sequence_time>half(interval+2):m->sequence_time<half(interval));
}

static int registered_boss_front_stun_motion(const gh_enemy202_move *,const uint8_t *);

/* 24DD10 selects either hurt clip. During 0101 the completed SEQ
 * switches on 0x10 at sample 41 or 34. Take can preempt either side. */
static int boss_counter_front_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    if(m->blend_frames!=2||!registered_boss_front_stun_motion(s,p))return 0;
    uint16_t count,flags;
    const uint8_t *interval=gh_twin_sample_intervals(m,p,1,&count,&flags);
    const unsigned start=bound_recovery_row(s,0x1248)?41:34;
    return interval&&count==1&&!p[0x436]&&m->sequence_time>=0&&m->sequence_time<m->motion.frames-1&&
           half(interval)==start&&half(interval+2)==m->motion.frames&&word(interval+4)==0x10&&
           flags==(m->sequence_time>=start?0x10:0);
}

/* A 235338 grab retains 50C and its rank-specific SEQ. The early 800 interval is
 * clear of the 100 gate at 20D45C until sample 20. Use the recorded
 * Step delta: at sample 12 the rank-five 514 advances by 1.5. */
static int em00_wave_counter_sample(const gh_enemy202_move *s,const uint8_t *p,unsigned rank)
{
    const gh_actor_motion *m=s->runtime.motion;
    if(m->blend_frames==2)return em00_front_recoil_sample(s,p);
    const unsigned room=s->runtime.entry->b.work->room;
    /* 20D398 can replace 23C340 during its ordinary unarmed step.
     * Both streets use the same five empty SEQ rows, excluding 3E4.
     * R102 also retains 3D4 for a tick after the final sample. */
    if((room==0x101||room==0x102)&&word(p+0x16d0)==0x04008000u&&
       word(p+0x16d4)==0x08000000u&&p[0x17c3]<=1&&
       completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
       !half(p+0x3ac)&&completed_interval_sample(m,p,0)){
        if(p[0x436])return room==0x102&&p[0x436]==1&&bound_recovery_row(s,0x3d4)&&
            m->motion.frames==51&&m->sequence_time==50&&number(word(p+0x430))==50;
        if(m->sequence_time>=0&&m->sequence_time<m->motion.frames-1&&
           m->step_dt>0&&isfinite(m->step_dt)&&number(word(p+0x430))==m->sequence_time+m->step_dt){
            for(unsigned i=0;i<DEFAULT_6C_COUNT-1;++i)
                if(bound_recovery_row(s,default_6b_row(i)))return 1;
        }
    }
    if(room==0x105||room==0x102||room==0x103)
        return gh_enemy_em00_attack_counter_sample(s->enemy,p);
    if(room!=0x101)return 0;
    if(s->runtime.entry->request.appearance==6&&gh_enemy_em00_attack_counter_sample(s->enemy,p))return 1;
    const gh_object_view *r=&s->runtime.entry->resource;
    uint16_t count,flags;
    const uint8_t *a=gh_twin_sample_intervals(m,p,1,&count,&flags);
    if(!a||p[0x436]||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames-1)||
       !(m->step_dt>0&&isfinite(m->step_dt))||number(word(p+0x430))!=m->sequence_time+m->step_dt)return 0;
    static const uint16_t grab[][4]={{25,27,1,0},{44,61,0x10,0},{20,25,0x100,0},{10,25,0x800,0}};
    return count==4&&r->file_extent>=0x518&&m->motion.offset==word(r->bytes+0x50c)&&
        m->sequence_offset==word(r->bytes+(rank==5?0x514:0x510))&&m->motion.frames==61&&
        completed_registered_motion_call(s,0,10,p[0x17c3]?2:0)&&!memcmp(a,grab,sizeof(grab))&&
        m->sequence_time<20&&flags==(m->sequence_time>=10?0x800:0);
}

/* 20D398 restores HP and returns false to Take. 23E6B0 must consume
 * that invocation once, then follow the issued C1 across later ticks. */
static int wave_counter_entry(const gh_enemy202_move *s,const uint8_t *p,unsigned rank,int em00,int card)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_hitarea_object *body=&s->enemy->hitareas.units[0];
    const gh_title_player_view *source=NULL;gh_title_player_view *owner=NULL;
    if(rank<2||(!card&&word(p+0x564)!=entry->request.dependency_kind)||half(p+0x640)!=entry->request.entry_number||
       s->damage.phase!=5||s->damage.reacted||s->damage.effect!=0x12||
       word(p+0x17ac)!=half(p+0x54a)||word(p+0x17b4)!=12||
       word(p+0x17c4)!=UINT32_MAX||half(p+0x17c8)||(half(p+0x3ac)&0x12c)||
       !s->enemy->hitareas.created[0]||body->fallback||body->group!=2||
       body->state!=entry->b.init||!body->bytes||body->size<0x64||
       gh_hitarea_object_actor(body,&owner)||owner!=&entry->object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!source||source!=s->player||!source->bytes||source->size<0x300||
       source->original_vtable214!=0x41d220||word(source->bytes+0x214)!=0x41d220||
       half(source->bytes+0x2fe)!=0x100||
       word(body->bytes+0x40)||half(body->bytes+0x44)!=10||half(body->bytes+0x46)!=0x12||
       word(body->bytes+0x4c)!=12||word(body->bytes+0x60)!=3)return 0;
    /* Opening a C1 clears the previous original_call before its effects
     * are released. The BIND retry validates the outstanding call instead. */
    if(card){
        if(r102_armed_em27(s->enemy,p)&&registered_exchanged_pickup_owner(s,p)){
            if((rank!=2&&rank!=3)||entry->b.init->heat[0x10])return 0;
            if(s->substate67_motion.active)return 1;
            if(word(p+0x16d4)!=0x08000000u||p[0x17c3]>1)return 0;
            const gh_actor_motion *m=s->runtime.motion;
            if(!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
            if(m->blend_frames==3)return !(half(p+0x3ac)&~0x810u)&&
                completed_registered_motion_call(s,0,3,2u*p[0x17c3])&&
                ((bound_recovery_row(s,0x474)&&completed_interval_sample(m,p,3))||
                 (bound_recovery_row(s,0x4a4)&&completed_interval_sample(m,p,4)));
            if(half(p+0x3ac)&~0x10u)return 0;
            if(m->blend_frames==5)return gh_om363_combo_motion_matches(&entry->initialize.model.model)&&
                completed_interval_sample(m,p,0);
            if(bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8))
                return completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&completed_interval_sample(m,p,1);
            if(half(p+0x3ac))return 0;
            if(bound_recovery_row(s,0x454)||(rank==2&&bound_recovery_row(s,0x3e4)))return
                completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&completed_interval_sample(m,p,0);
            return bound_recovery_row(s,0x4e0)&&completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&
                completed_interval_sample(m,p,3);
        }
        /* 20D398 can interrupt the newly bound 24DA80 recoil. The
         * refund restores the saved HP but leaves the same Give12. */
        if(registered_balcony_unarmed(s,p)){
            if((rank!=2&&rank!=3&&rank!=5)||entry->b.init->heat[0x10]||!gh_enemy_em27_triangle_take(s->enemy,p))return 0;
            return s->substate67_motion.active||gh_enemy_em27_counter_sample(s->enemy,p)||
                ((bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8))&&
                completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&completed_interval_sample(s->runtime.motion,p,1));
        }
        const int street=(rank==3||rank==5)&&entry->b.work->room==0x101&&
            gh_enemy_em27_wave_counter_owner(&entry->initialize.model.model);
        const int released=rank==3&&gh_enemy_em27_unarmed_exchange(s->enemy);
        if((rank!=2&&!street&&!released)||entry->b.init->heat[0x10])return 0;
        return s->substate67_motion.active?gh_enemy_em27_triangle_take(s->enemy,p):
            gh_enemy_em27_counter_sample(s->enemy,p);
    }
    if(s->substate67_motion.active)return 1;
    if(em00)return em00_wave_counter_sample(s,p,rank);
    /* A rear evade can start before the previous 26ECD0 timer
     * expires. A new counter still uses the interrupted EC sample. */
    if(s->runtime.motion->flags&0x40u)
        return gh_twin_recovery_flags(s->runtime.motion,p,word(p+0x16d0),0x04200002u)&&
            word(p+0x16d4)==0x08001000u&&
            completed_registered_motion_call(s,0,3,0x40u|2u*p[0x17c3])&&
            gh_twin_rear_evade_sample(s->runtime.motion,p);
    /* The previous C1 can also be 10A8 idle or the 24DD10 front recoil. */
    return (p[0x17c3]<=1&&bound_recovery_row(s,0x10a8)&&
            completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
            s->runtime.motion->motion.frames==121&&!p[0x436]&&
            s->runtime.motion->sequence_time>=0&&s->runtime.motion->sequence_time<120&&
            !half(p+0x3ac)&&completed_interval_sample(s->runtime.motion,p,0))||
           boss_counter_front_recoil(s,p)||
           boss_counter_interrupted_motion(s,p,rank);
}

/* The two 235670 SEQ choices stay bound after a rank change. Check
 * the motion and the published sample before 235D04 or a counter. */
static int arena_rank_grab_sample(const gh_enemy202_move *s,const uint8_t *p,size_t row,unsigned frames)
{
 const gh_actor_motion *m=s->runtime.motion;
 return p[0x17c3]<=1&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
    m->b.resource_bytes>=row+12&&m->motion.frames==frames&&
    m->motion.offset==word(m->b.resource+row)&&
    (m->sequence_offset==word(m->b.resource+row+4)||m->sequence_offset==word(m->b.resource+row+8))&&
    completed_interval_sample(m,p,2);
}

/* 20D398 can refund Give12 during the 23D134 recovery. 23E7F0
 * still consumes the completed 6C row before replacing the motion. */
static int md1_recovery_counter(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 /* Arena EM03 takes the same 6C recovery on the shared EM04 model. */
 const int arena=arena_unarmed_pair_owner(s,p,1);
 if((!registered_md1_walk_owner(s,p,0)&&!arena)||
    word(p+0x2f4)!=0x7000||p[0x17c3]>1||
    word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a)||word(p+0x17ac)>half(p+0x548)||
    word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 /* 223470 publishes the three-frame blend and either rank's 6E8
  * sequence. At 10..19 only 800 is active. 20D398 can refund the kick
  * before the capture's 2 and critical 100 windows open. */
 if(arena&&m->motion.frames==59&&m->sequence_time<20&&!p[0x436]&&
    (half(p+0x3ac)==0||half(p+0x3ac)==0x800)&&
    registered_em02_capture(s,p,1)&&completed_interval_sample(m,p,5))return 1;
 if(half(p+0x3ac))return 0;
 if(arena&&arena_rank_grab_sample(s,p,0x7cc,61))return 1;
 if(!completed_registered_motion_call(s,0,10,2u*p[0x17c3])||!completed_interval_sample(m,p,0))return 0;
 for(unsigned i=0;i<DEFAULT_6C_COUNT;i++)if(bound_recovery_row(s,default_6c_rows[i]))return 1;
 return 0;
}

/* The original Take counter opens the dodge clip at sample two,
 * then chooses a fresh attack at its SEQ gate. */
static gh_actor_motion_status advance_wave_counter_0023e6b0(gh_enemy202_move *s,uint8_t *p)
{
    enum { OPEN=110, RETARGET, TURN, SAMPLE, ROTATE, TRANSLATE, GIVE, FINISH, BIND };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=enemy->b.entry.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    uint32_t pc=0;
    const int opening_em03=work->room==0x100&&word(p+0x564)==0x203&&
        half(p+0x640)==19&&!p[0x1650];
    const int north=r100_west_em00_patrol(work,p);
    const int boss=r103_arena_boss(&enemy->entry);
    /* Match the unarmed MD0 seek constraints before 23E790 draws. */
    const int em00=actor->size>=0x1898&&!room_pickup_pending(&enemy->timers)&&
        ((gh_actor_motion_registered_md0_wave_counter(&motion->b)&&registered_unarmed_em00_choice_owner(s,p))||
         (arena_em00_unarmed(s,p)&&gh_actor_motion_registered_arena_md0_counter(&motion->b)));
    /* The TXE changes 200 to 227. 43B5C4 and 43B7CC select the same
     * 23E784 draw and 23EE04 exit as unarmed EM00. */
    const int room_exchange=actor->size>=0x1898&&r102_armed_em27(enemy,p)&&registered_exchanged_pickup_owner(s,p);
    const int card=room_exchange||(actor->size>=0x1898&&(registered_unarmed16_owner(s,p)||registered_balcony_unarmed(s,p))&&
        (work->room==0x102?gh_enemy_em27_unarmed_exchange(enemy):gh_enemy_em27_wave_counter_owner(motion->b.model)));
    /* 23E784 reads +6EC. The typed room attachment leaves the raw
     * guest slot clear and still takes the armed 3AC branch. */
    const int armed=room_exchange||(actor->size>=0x1898&&gh_enemy_room363_attached(enemy)&&
        gh_enemy_timers_weapon_kind(&enemy->timers)==0x363&&
        gh_actor_motion_registered_md0_wave_counter(&motion->b));
    const int registered_counter=boss||em00||card||armed;
    const int em56 = gh_em56_counter70_resource(&motion->b) && registered_own_motion_resource(s) &&
                     !invalid_registered_motion_witness(s) && s->runtime.entry == &enemy->entry &&
                     s->runtime.motion == motion && s->runtime.timers == &enemy->timers && positive_hp(p) &&
                     !enemy->timers.held && !enemy->timers.loose && !room_pickup_pending(&enemy->timers) &&
                     /* 23EA4C selects the pair by variant and heat in either form. */
                     (word(p + 0x16d4) & 0x1000u);
    if (em56) {
      const unsigned stage = s->substate67_stage;
      const int prior = (stage == 0 || stage == OPEN || stage == BIND) && half(p + 0x2f4) == 0x7000 &&
                        !p[0x2f6] && p[0x2f7] <= 1 && word(p + 0x17ac) == half(p + 0x54a) &&
                        (word(p + 0x17b4) == 3 || word(p + 0x17b4) == 4 || word(p + 0x17b4) == 6) &&
       (gh_late_square_call(motion) || gh_em56_front_issued_row(motion));
      const unsigned row = s->reaction_resource_offset;
      const int candidate = row == 0x27d8 || row == 0x27e0 || row == 0x27e8 || row == 0x2ac8;
      const int pending =
          stage == BIND && candidate && s->substate67_motion.active &&
          gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, motion, row,
                                                     row + 4, row == 0x2ac8 ? 0 : 0x40000000u, 2, 2u*p[0x17c3], 1);
      if (!prior && !pending && !gh_em56_counter70_clip(motion))
        return stop(s, 0x23e6b0, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    /* 43B530[202] and [203] both select 23E7F0, start 2, blend 2.
     * 43B730[202-200] selects the same 23EE04 level-dependent exit. */
    const int released=released_em02_action(s,p,0x7000,0x3ac,0x40000000u,2);
    /* 43B530 and 43B534 share the fixed 23E7F0 C1. Neither draws
     * at 23E790. MD4 can counter a second kick during either front row. */
    const int md4=!released&&unarmed_md4_counter_owner(s,p);
    /* 43B534 selects the fixed 3AC row even with the OM361 attached.
     * The held object still changes the exit at 23EFA0. */
    const int attached=actor->size>=0x1898&&enemy->timers.held&&registered_md1_recovery(s,p)&&registered_md1_attached(&enemy->entry,&enemy->timers)&&
        registered_own_motion_resource(s)&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17b4)==12;
    const int fixed=(md4||attached||registered_md1_walk_owner(s,p,0)||arena_unarmed_pair_owner(s,p,1))&&
        positive_hp(p)&&p[0x17c3]<=1&&
        ((half(p+0x2f4)==0x7000&&p[0x2f6]<=1)||
         (s->substate67_stage&&(word(p+0x2f4)==0x1500||word(p+0x2f4)==0x1600)));
    if(fixed){
        const int binding=s->substate67_stage==BIND&&s->substate67_motion.active;
        const int entering=word(p+0x2f4)==0x7000&&(!s->substate67_stage||s->substate67_stage==OPEN);
        /* Only validate the previous C1 until the new bind starts. */
        if(!binding&&(entering?(attached?!gh_enemy_em03_opening_counter(enemy):md4?!gh_enemy_md4_interrupted_sample(enemy):
            (!bound_unarmed_melee_pair(s)&&!bound_md1_front_pair(s,p)&&!md1_recovery_counter(s,p))):
            (!completed_registered_motion_call(s,0x40000000u,2,2u*p[0x17c3])||!bound_recovery_row(s,0x3ac))))
            return stop(s,0x23e6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if((!r100_at2_enemy(work,p)&&!r100_at3_enemy(work,p)&&!opening_em03&&!north&&!registered_counter&&!released&&!fixed&&!em56)||(!em56&&p[0x2f7])||
       word(p+0x6ec)||(!armed&&!(attached&&fixed)&&gh_enemy_timers_weapon_kind(&enemy->timers)))
        return stop(s,0x23e6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(registered_counter){
        const gh_actor_motion_bindings *b=&motion->b;
        const unsigned stage=s->substate67_stage;
        const int opening=!p[0x2f6]&&(!stage||stage==OPEN||stage==BIND);
        const int tail=(stage==ROTATE||stage==TRANSLATE||stage==GIVE||(stage>=5&&stage<=38))&&
            (word(p+0x2f4)==0x1600||word(p+0x2f4)==(armed?0x4700u:0x1500u));
        if(actor->size<0x1898||(boss&&p[0x1650]!=15)||!positive_hp(p)||p[0x2f6]>1||
           (!tail&&half(p+0x2f4)!=0x7000)||b->model!=&enemy->entry.initialize.model.model||
           !gh_enemy_entry_model_has_registered_resource(b->model)||b->model->motion_owner!=motion||
           b->work!=work||b->resource!=enemy->entry.resource.bytes||
           b->resource_bytes!=enemy->entry.resource.file_extent||b->resource_bytes<0x3bc||
           b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
           b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||
           (opening&&((stage!=BIND&&s->substate67_motion.active)||!wave_counter_entry(s,p,heat_category(s),em00||armed,card)||
             (armed&&!room_exchange&&stage!=BIND&&motion->blend_frames!=2&&motion->blend_frames!=3)))||
           (!opening&&(!completed_registered_motion_call(s,0x40000000u,2,p[0x17c3]?2:0)||
              (!bound_recovery_row(s,0x3ac)&&(armed||!bound_recovery_row(s,0x3b4))))))
            return stop(s,0x23e6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        put(p+0x16d4,word(p+0x16d4)|0x40000u);
        s->substate67_stage=p[0x2f6]==0?OPEN:p[0x2f6]==1?TURN:GIVE;
    }
    if(s->substate67_stage==OPEN){
        p[0x1864]=0;
        put(p+0x54c,0x40a00000u);
        stamp19_attack_parameters(p,20,0,0x37);
        s->reaction_resource_offset=0x3ac;
        if(!armed&&((r100_at3_enemy(work,p)&&word(p+0x564)==0x200)||north||registered_counter)){
            /* 43B578/57C send both bosses to EM00's 23E784 draw. At heat category three
             * or higher the even draw selects the alternate and cooldown ten. */
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!(draw&1u)&&heat_category(s)>=3){
                s->reaction_resource_offset=0x3b4;
                put(p+0x54c,0x41200000u);
            }
        }
        if (em56) {
          stamp19_attack_parameters(p, 20, 3, 0x44);
          if (p[0x2f7] || heat_category(s) < 2) {
            uint32_t draw;
            if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            s->reaction_resource_offset = 0x27d8u + 8u * (draw % 3u);
          } else {
            s->reaction_resource_offset = 0x2ac8;
            put(p + 0x54c, 0x41200000u);
          }
        }
        s->substate67_stage=BIND;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&enemy->entry.resource;
        if((registered_counter||fixed)&&call->active){
            const size_t row=s->reaction_resource_offset;
            if((row!=0x3ac&&(fixed||armed||row!=0x3b4))||call->current!=motion||call->complete||!call->release_previous||
               call->next.model!=motion->b.model||call->next.work!=work||
               call->motion_offset!=word(resource->bytes+row)||call->candidate_offset!=word(resource->bytes+row+4)||
               !gh_actor_motion_seek_start_for_motion(&call->next,call->motion_offset,call->candidate_offset,
                  call->start_frame_bits,call->blend_frames,call->flags))
                return stop(s,0x23eca4,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(!call->active){
            const size_t row=s->reaction_resource_offset;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x23eca4,GH_ACTOR_MOTION_BOUNDS);
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                em56&&row==0x2ac8?0:0x40000000u,2,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->substate67_stage=RETARGET;
    }
    if(s->substate67_stage==RETARGET){
        if(word(p+0x6f0))return stop(s,0x1d04d0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x708)){uint32_t at=0;if(gh_enemy_r506_37a_idle_001d05c0(s->enemy,&at))return stop(s,at?at:0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);}
        const gh_hitarea_object *body=&enemy->hitareas.units[0];
        const gh_title_player_view *source=NULL;
        if(!enemy->hitareas.created[0]||word(p+0x698)||
            (!body->fallback&&(gh_hitarea_object_last_hit_actor(body,&source)||
              (!source&&word(body->bytes+0x34)))))
            return stop(s,0x23ed28,GH_ACTOR_MOTION_UNSUPPORTED);
        if(source){
            float target[3];
            if(!position(source,target))return stop(s,0x23ed40,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(p+0x5d0,target,12);
        }
        put(p+0x5f0,source?10:0);
        p[0x2f6]=1;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const uint32_t remaining=word(p+0x5f0);
        if(remaining){
            float origin[3],target[3],delta;
            memcpy(target,p+0x5d0,12);
            const float rate=number(word(p+0x5a8));
            const float work_rate=number(word((const uint8_t *)work+0x55c));
            const float yaw=number(word(p+0x104));
            fenv_t env;
            if(!position(actor,origin)||!isfinite(rate)||!isfinite(work_rate)||
                !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            /*23ED84..98 passes only actor rate times pi/8. */
            const float cap=em56?mul(rate,number(0x3ec90fdb)):
                mul(mul(rate,number(0x3ec90fdb)),work_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                origin,target,yaw,cap,&delta,&pc);
            float next=status?yaw:add(yaw,delta);
            if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,remaining-1u);
            put(p+0x104,bits(next));
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended||(half(p+0x3ac)&0x10u)?FINISH:ROTATE;
    }
    if (s->substate67_stage == FINISH && em56) {
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(p + 0x17ca, 30);
      put(p + 0x16dc, 0);
      enemy_decision(p, 0, (draw & 1u) ? 0x16 : 0x0a, (draw & 1u) ? 0 : 1);
      s->substate67_stage = 5;
      return advance_state0_tail(s, p);
    }
    if(s->substate67_stage==FINISH){
        /* 43B780/784 both dispatch to the 23EE04 rank test. */
        const unsigned rank=heat_category(s);
        if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t draw=1;
        if(rank>=2&&rank<5&&gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(p+0x17ca,30);
        put(p+0x16dc,0);
        const int follow_up=rank==5||!(draw&3u);
        /* 23EFA0 sends armed actors directly to 47. Both 16 and
         * 47 return at 23EFF8, skipping this tick's root/Give tail. */
        const int weapon_exit=armed||attached;
        enemy_decision(p,0,follow_up?0x16:weapon_exit?0x47:0x15,0);
        s->substate67_stage=follow_up||weapon_exit?5:ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        const gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
