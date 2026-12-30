/* R203 EM06 app12 variant1, original23FA88 phase0..5. The two
 * dependencies select their own rows; phase2/4 deliberately pass NULLSEQ. */
static int r203_arrival_owner(const gh_enemy202_move*s,const uint8_t*p)
{
  if (s && s->enemy && s->runtime.motion == &s->enemy->motion.motion &&
      (gh_r403_em06_resource(&s->runtime.motion->b, 0x208) ||
       gh_r403_em06_resource(&s->runtime.motion->b, 0x21c)) &&
      s->runtime.entry == &s->enemy->entry && p == s->enemy->entry.object.view.bytes &&
      registered_stage6_owner(s, p))
    return 1;
  const gh_enemy_actor *a = s->enemy;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  return e && e->object.view.bytes == p && e->b.work && e->b.work->room == 0x203 &&
         gh_enemy_stage2_is_cem00_entry(&e->request, 0x203) && e->request.appearance == 12 &&
         (e->request.dependency_kind == 0x208 || e->request.dependency_kind == 0x21c) &&
         gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) &&
         registered_motion(&s->runtime) && p[0x17c3] <= 1 && word(p + 0x564) == e->request.dependency_kind;
}
static int r203_held_shield(const gh_enemy202_move *s,const uint8_t *p)
{
  if (word(p + 0x564) != 0x21c || half(p + 0x640) != 2)
    return 0;
  const gh_enemy_entry *e = s->enemy ? &s->enemy->entry : NULL;
  const int mixed = e && e->b.work->room == 0x803 && gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) &&
                    registered_stage6_owner(s, p);
  if (!r203_arrival_owner(s, p) && !mixed)
    return 0;
  const gh_enemy_timers *t = &s->enemy->timers;
  return !word(p + 0x6f0) && !t->loose && !t->room_weapon_handle &&
         gh_enemy_entry_model_requests_weapon(s->runtime.motion->b.model, 0x366) &&
         gh_registered_equipment_owner(&s->enemy->entry, gh_enemy_timers_held_weapon(t), 0x366);
}
/*213C74 and213E48 return the same issued EM1C approach to2705D8.
 * 435568 ->2137F0 selects EM06's10C0/10C4. The left
 * shield does not select the nonnull right-hand4B8 override. The first
 * choice can publish idle before the second call in this same Move. */
static int r203_shield_approach_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return s->pending_ai_pc == 0x213710 && (s->substate67_stage == 78 || s->substate67_stage == 79) &&
         r203_held_shield(s, p) && positive_hp(p) && !word(p + 0x6ec) && !p[0x2f7] && p[0x1864] <= 1 &&
         ((half(p + 0x2f4) == 0x600 && p[0x2f6] == 1) ||
          (s->substate67_stage == 79 && !p[0x2f6] &&
           (half(p + 0x2f4) == 0 || half(p + 0x2f4) == 0x800 || half(p + 0x2f4) == 0x1300 ||
            half(p + 0x2f4) == 0x8900 || half(p + 0x2f4) == 0x6c00))) &&
         registered_own_motion_resource(s) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         bound_recovery_row(s, 0x10c0) && completed_interval_sample(m, p, 0) && !m->step_stage &&
         !m->sequence_stage && !m->sequence_pending;
}
/*439E28 ->23537C: EM1C's left-hand366 selects1544/1548|154C.
 * Typed shield ownership represents the nonnull original+6F0; +6EC stays empty. */
static int r203_shield_grab_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 /* Original23537C selects1544, then2353C8 tests the actual left
  * weapon. The live R803 owner has a typed366 despite zero raw aliases. */
 if(s->pending_ai_pc!=0x234d30||!r203_held_shield(s,p)||!positive_hp(p)||
    !registered_own_motion_resource(s)||word(p+0x6ec)||p[0x2f7])return 0;
 const gh_enemy_weapon_init*held=gh_enemy_timers_held_weapon(&s->enemy->timers);
 gh_object_view shield_resource;if(!gh_registered_equipment_resource(held->weapon,&shield_resource))return 0;
 const unsigned stage=s->substate67_stage;
 if(stage==179&&word(p+0x2f4)==0x5700)return completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&bound_attack_pair(s,(const uint16_t[]){0x1544},1);
 if(half(p+0x2f4)!=0x4b00||p[0x2f6]>1){
  return ((stage>=174&&stage<=180)||(stage>=5&&stage<=32))&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&bound_attack_pair(s,(const uint16_t[]){0x1544},1);
 }
 if(!p[0x2f6]){
  const gh_actor_motion_call*c=&s->substate67_motion;
  if(stage==170&&c->active&&
     (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x1544,0x1548,0,10,2u*p[0x17c3],1)||
      gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x1544,0x154c,0,10,2u*p[0x17c3],1)))return 1;
  /*R803's211C08/262AA8 can select4B while retaining either
   *issued10CC/10D4 turn.235670 installs1544 after this admission.
   *The typed366/resource proof above is unchanged. */
  if (gh_r803_shield_binding(&s->runtime.motion->b) &&
      completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0x10cc) || bound_recovery_row(s, 0x10d4)))
    return 1;
  /* 262AA8 is called by both213E58 and211C08. The original
   * EM1C can select4B from its own10A8/10B0 idle, retaining that
   * preceding completed C1 until235670 installs1544. */
  return (s->runtime.motion->original_call.flags==0||s->runtime.motion->original_call.flags==2)&&
   completed_registered_motion_call(s,0,10,s->runtime.motion->original_call.flags)&&
   (bound_recovery_row(s,0x10c0)||bound_recovery_row(s,0x10a8)||bound_recovery_row(s,0x10b0)||
    (gh_r803_shield_binding(&s->runtime.motion->b)&&bound_recovery_row(s,0x44c)));
 }
 return completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&bound_attack_pair(s,(const uint16_t[]){0x1544},1);
}
static int r203_shield_grab_return(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->substate67_stage==174&&word(p+0x2f4)==0x14b00&&r203_shield_grab_owner(s,p)&&
  s->runtime.motion->motion.frames&&card_attack_ended(s->runtime.motion,p,s->runtime.motion->motion.frames,0);
}

#include "game_enemy_r203_shield_wait.h"
/* 43ACB8/43AF48 select one original low-bit draw and13E8/13F0.
 * These are the shield's own MD0 recovery rows, independent of EM08. */
static int r203_shield_wait_pair(const gh_enemy202_move*s,size_t row)
{
 const gh_actor_motion*m=s->runtime.motion;const uint8_t*p=s->runtime.entry->object.view.bytes;
 return bound_recovery_row(s,row)&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
   gh_actor_motion_matches_enemy_call(s->runtime.entry,m,2,1,0);
}
static int registered_r203_shield_wait(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!r203_held_shield(s,p)||!positive_hp(p)||!registered_motion(&s->runtime)||
    invalid_registered_motion_witness(s)||!registered_own_motion_resource(s)||p[0x2f7]||
    (s->pending_ai_pc!=0x23b968&&s->pending_ai_pc!=0x23c620))return 0;
 const unsigned stage=s->substate67_stage;
 if(s->substate67_phase==(s->pending_ai_pc==0x23b968?0x6b:0x6c)&&
    ((stage>=106&&stage<=109)||(stage>=5&&stage<=32)))
  return r203_shield_wait_pair(s,0x13e8)||r203_shield_wait_pair(s,0x13f0);
 if(half(p+0x2f4)!=(s->pending_ai_pc==0x23b968?0x6b00:0x6c00)||p[0x2f6]>1)return 0;
 if(p[0x2f6])return r203_shield_wait_pair(s,0x13e8)||r203_shield_wait_pair(s,0x13f0);
 if(s->substate67_motion.active)return
  (s->reaction_resource_offset==0x13e8||s->reaction_resource_offset==0x13f0)&&
  gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,&s->substate67_motion,s->runtime.motion,
    s->reaction_resource_offset,s->reaction_resource_offset+4,0,10,2u*p[0x17c3],1);
 const gh_actor_motion*m=s->runtime.motion;
 /* 2705D8 may publish 6C after the short-blend EM44 combination
  * reaches its terminal sample with SEQ10 still set. */
 if (gh_r803_shield_binding(&m->b) && bound_recovery_row(s, 0x1200) &&
     gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 1, 0) && m->blend_frames == 3 &&
     m->flags == 2u * p[0x17c3] && m->motion.frames && card_attack_ended(m, p, m->motion.frames, 0x10))
   return 1;
 if(bound_recovery_row(s,0x1550)&&gh_actor_motion_matches_enemy_call(s->runtime.entry,m,0,1,0)&&
    !m->blend_frames&&m->motion.frames==71&&card_attack_ended(m,p,71,0))return 1;
 /* R803232500's completed wide-kick can publish6C before recovery
  * replaces its original1134/1158 normal or high-heat SEQ. */
 if (gh_r803_shield_binding(&m->b) && !p[0x2f6] && m->blend_frames == 10 && m->flags == 2u * p[0x17c3] &&
     gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 1, 0) && m->motion.frames &&
     card_attack_ended(m, p, m->motion.frames, 0x10)) {
   const uint8_t *r = s->runtime.entry->resource.bytes;
   static const unsigned rows[] = {0x1134, 0x1158};
   for (unsigned i = 0; i < 2; i++)
     if (m->motion.offset == word(r + rows[i]) &&
         (m->sequence_offset == word(r + rows[i] + 4) || m->sequence_offset == word(r + rows[i] + 8)))
       return 1;
 }
 /* 2705D8 can publish6C while the completed16/43 C1 remains bound.
  * Preserve the authored terminal10 on the issued combination pair. */
 if (gh_r203_shield_combo_pair(m) && m->motion.frames &&
     card_attack_ended(m,p,m->motion.frames,0x10))return 1;
 static const struct {
   uint16_t row;
   uint8_t blend, flags;
 } ended[] = {{0x1188, 10, 0x10}, {0x11a8, 10, 0x10},
              {0x1194, 10, 0x10}, {0x114c, 10, 0x10}, {0x1158, 10, 0x10}, {0x1164, 10, 0x10},
              {0x1218, 10, 0},    {0x1228, 3, 0}};
 for (unsigned i = 0; i < sizeof(ended) / sizeof(ended[0]); i++)
   if (bound_recovery_row(s, ended[i].row) &&
       gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 1, 0) &&
       m->blend_frames == ended[i].blend && m->flags == 2u * p[0x17c3] && m->motion.frames &&
       card_attack_ended(m, p, m->motion.frames, ended[i].flags))
     return 1;
 return r203_shield_wait_pair(s,0x10a8)||r203_shield_wait_pair(s,0x10b0)||r203_shield_wait_pair(s,0x10c0)||
    r203_shield_wait_pair(s,0x13e8)||r203_shield_wait_pair(s,0x13f0);
}
int gh_enemy_r203_em08_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || m->native_identity != m || !m->enemy_entry || !m->enemy_entry->reaction_move ||
      !m->motion_owner)
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  const uint8_t *p = m->root.bytes;
  return s->enemy && s->runtime.entry == m->enemy_entry && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == m->motion_owner && gh_actor_motion_r203_em08_owner(&m->motion_owner->b) &&
         (s->pending_ai_pc == 0x23b968 || s->pending_ai_pc == 0x23c620) && s->substate67_stage == 109 &&
         bound_recovery_row(s, 0x1ea0) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         p[0x17c3] <= 1 && q == &s->reaction_sound && q->model == m &&
         q->actor == &m->enemy_entry->object.view && q->bank == 1 && !word(p + 0x424) &&
         (q->program == 10 || q->program == 11) && !q->other_actor && !q->part && !q->argument7 &&
         !q->argument8 && !q->sequence_owner && !q->sequence_record_index && !q->sequence_surface &&
         !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
/*27455C: original20B recovery chooses10/11/14/15 by one low-two-bit
 *draw. This synchronous witness expires when the real callback returns. */
int gh_enemy_r403_em0b_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || m->native_identity != m || !m->enemy_entry || !m->enemy_entry->reaction_move ||
      !m->motion_owner || !gh_r403_em06_resource(&m->motion_owner->b, 0x20b))
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  const uint8_t *p = m->root.bytes;
  return s->enemy && s->runtime.entry == m->enemy_entry && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == m->motion_owner && s->runtime.timers == &s->enemy->timers &&
         (s->pending_ai_pc == 0x23b968 || s->pending_ai_pc == 0x23c620) && s->substate67_stage == 109 &&
         (bound_recovery_row(s, 0x1e4c) || bound_recovery_row(s, 0x1e54)) &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && q == &s->reaction_sound &&
         q->model == m && q->actor == &m->enemy_entry->object.view && q->bank == 1 && !word(p + 0x424) &&
         (q->program == 10 || q->program == 11 || q->program == 14 || q->program == 15) && !q->part &&
         !q->other_actor && !q->argument7 && !q->argument8 && !q->sequence_owner &&
         !q->sequence_record_index && !q->sequence_surface &&
         !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
int gh_enemy_r203_shield_recovery_sound_request(const gh_actor_model*m,const gh_motion_sound_request*q)
{
 if(!m||!q||m->native_identity!=m||!m->enemy_entry||!m->enemy_entry->reaction_move)return 0;
 const gh_enemy202_move*s=m->enemy_entry->reaction_move;const uint8_t*p=m->root.bytes;
 return s->runtime.entry==m->enemy_entry&&s->runtime.motion==m->motion_owner&&registered_r203_shield_wait(s,p)&&
    r203_shield_wait_pair(s,0x13e8)&&s->substate67_stage==109&&q==&s->reaction_sound&&q->model==m&&
    q->actor==&m->enemy_entry->object.view&&q->bank==1&&!q->other_actor&&!q->part&&!q->argument7&&!q->argument8&&
    !q->sequence_owner&&!q->sequence_record_index&&!q->sequence_surface&&!memcmp(q->sequence_record,(const uint8_t[12]){0},12)&&
    !word(p+0x424)&&(q->program==10||q->program==11);
}

/* 444770[8] -> 265808. 444BD0[3] -> 267538 does not use
 * EM0B's facing check before its first draw. The phase-zero guard
 * requires the original empty +700 slot, including on a retry. */
static gh_actor_motion_status r203_em08_choice(gh_enemy202_move *s,uint8_t *p,float d,unsigned heat,int *chosen)
{
 if(!gh_actor_motion_r203_em08_owner(&s->runtime.motion->b)||word(p+0x700))
    return stop(s,0x265808,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_game_mt *mt=&s->enemy->b.entry.init->random,random=*mt;
 uint32_t draw;
 if(d<(heat<2?4.0f:6.25f)){
    if(number(word(p+0x16e4))<=0){
        if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(draw&3u)){
            *mt=random;put(p+0x16e4,0x43960000);enemy_decision(p,0,0x2d,0);*chosen=1;
            return GH_ACTOR_MOTION_OK;
        }
    }
    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!(draw&3u)){
        *mt=random;enemy_decision(p,0,0x0a,1);*chosen=1;return GH_ACTOR_MOTION_OK;
    }
    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    return commit_attack_0026ee40(s,p,random,heat,(draw&1u)?0x2b:0x15,100,0,chosen);
 }
 if(word(p+0x16e0)||d<=6.25f||d>=225)return GH_ACTOR_MOTION_OK;
 if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
 const uint32_t route=word(p+0x16d4);
 if(!(draw&1u)||(route&0x800u)){
    /* At 2675F4 the 0E alternative needs a non-null companion.
     * Its preceding draw is consumed even when the slot is empty. */
    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x16d4,route&~0x800u);
    if(d<16)return commit_attack_0026ee40(s,p,random,heat,0x2a,100,0,chosen);
 }
 *mt=random;put(p+0x16e0,30);return GH_ACTOR_MOTION_OK;
}
/* EM1C skips the player-facing timer. Its authored left-hand item
 * matters at 265638 and 267BCC, even though the right hand is empty. */
static gh_actor_motion_status r203_shield_choice(gh_enemy202_move *s,uint8_t *p,float d,unsigned heat,int *chosen)
{
 if(!r203_held_shield(s,p))return stop(s,0x26368c,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_enemy_actor *enemy=s->enemy;
 if(!(word(p+0x16d0)&0x80000u)&&(int32_t)word(p+0x16ec)<=0&&
    (int16_t)half(p+0x54a)<(int16_t)half(p+0x548)/3&&d>16&&d<64){
    float origin[3];const gh_title_player_view *actor=&enemy->entry.object.view;
    if(!position(actor,origin)||s->targets.pools!=enemy->b.entry.pools||
       s->targets.actors!=enemy->b.actors||s->targets.player!=s->player)
        return stop(s,0x291010,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_player_target peer={0};uint32_t pc=0;
    gh_player_target_status status=gh_enemy_target_from_00291010(&s->targets,enemy->b.entry.init,
        origin,number(word(p+0x104)),8,number(0x40490fdb),actor,&peer,&pc);
    if(status)return stop(s,pc?pc:0x291010,status==GH_PLAYER_TARGET_UNSUPPORTED?
        GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
    if(!peer.handle){
        put(p+0x16d0,word(p+0x16d0)|0x80000u);
        return commit_attack_0026ee40(s,p,enemy->b.entry.init->random,heat,0x43,0,300,chosen);
    }
 }
 gh_game_mt random=enemy->b.entry.init->random;uint32_t draw;
 if(d<(heat<2?4.0f:6.25f)){
    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!(draw&3u))return commit_attack_0026ee40(s,p,random,heat,0x16,100,0,chosen);
    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    return commit_attack_0026ee40(s,p,random,heat,draw%3u?0x15:0x4b,100,0,chosen);
 }
 if(word(p+0x16e0)||d>=20.25f)return GH_ACTOR_MOTION_OK;
 if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!(draw%3u)&&(int16_t)half(p+0x54a)<(int16_t)half(p+0x548)/2)
    return commit_attack_0026ee40(s,p,random,heat,0x16,100,0,chosen);
 if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
 return commit_attack_0026ee40(s,p,random,heat,draw%3u?0x48:0x4b,100,draw%3u?30:0,chosen);
}
/* 241500 can hand off only from the app12 waiter's own C1. The
 * subsequent samples must keep the correct airborne or landing pair. */
static int r203_jump75_owner(const gh_enemy202_move *s,const uint8_t *p)
{
  if (s->pending_ai_pc == 0x240548 && half(p + 0x2f4) == 0x7500 && p[0x2f6] <= 3 && !p[0x2f7] &&
      gh_r403_em06_resource(&s->runtime.motion->b, 0) && registered_stage6_owner(s, p)) {
    const unsigned base = gh_r403_em06_jump_base(&s->runtime.motion->b), phase = p[0x2f6];
    const gh_actor_motion_call *call = &s->substate67_motion;
    if (call->active &&
        ((!phase && s->substate67_stage == 60) || (phase == 2 && s->substate67_stage == 67))) {
      const unsigned row = base + (phase ? 8 : 0);
      return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, call, s->runtime.motion, row,
                                                        row + 4, 0, 3, 2u * p[0x17c3], 1);
    }
    if (!phase) {
      const unsigned dep = word(p + 0x564), row = dep == 0x20b ? 0x828 : dep == 0x208 ? 0x1560 : 0x10a8;
      return completed_registered_motion_call(s, 0, dep == 0x21c ? 10 : 0, 2u * p[0x17c3]) &&
             bound_recovery_row(s, row);
    }
    return completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
           bound_recovery_row(s, base + (phase == 3 ? 8 : 0));
  }
 if(s->pending_ai_pc!=0x240548||half(p+0x2f4)!=0x7500||p[0x2f6]>3||p[0x2f7]||
    !r203_arrival_owner(s,p))return 0;
 const int first=word(p+0x564)==0x208;
 const unsigned flags=p[0x17c3]?2:0;
 const size_t base=first?0x15bc:0x110c;
 const gh_actor_motion_call *c=&s->substate67_motion;
 if(c->active&&((!p[0x2f6]&&s->substate67_stage==60)||(p[0x2f6]==2&&s->substate67_stage==67))){
    const size_t row=base+(p[0x2f6]?8u:0u);
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,
        row,row+4,0,3,(uint16_t)flags,1);
 }
 if(!p[0x2f6])return completed_registered_motion_call(s,0,10,(uint16_t)flags)&&
    bound_recovery_row(s,first?0x1560:0x10a8);
 return completed_registered_motion_call(s,0,3,(uint16_t)flags)&&
    bound_recovery_row(s,base+(p[0x2f6]==3?8u:0u));
}
/* 43BC70, 43BE50 and 43C030 select the takeoff, flight and
 * landing pairs. Unlike appearance 12, the wall jump keeps the
 * authored sequence through all three phases. */
static unsigned r206_jump74_row(const gh_enemy202_move *s, const uint8_t *p)
{
  /* Native R600 MD0 uses the same original201 takeoff/flight/landing
   * dispatch as R206, with its own registered EM0D resource. */
  if (s->pending_ai_pc == 0x23fa88 && word(p + 0x564) == 0x201 && r600_reinforcement_owner(s, p) &&
      gh_r600_reinforcement_binding(&s->runtime.motion->b) && !p[0x17c3] && !p[0x2f7] && positive_hp(p) &&
      !s->runtime.timers->loose && !word(p + 0x6f0))
    return 0xf4;
  /* 43BC70[205 - 205] shares the MD2 flight. Appearance 6 keeps
   * the takeoff and landing sequences when returning to the wall. */
  if (s->pending_ai_pc == 0x23fa88 && !p[0x2f7] && r206_landed_em05(s, p))
    return 0x15ac;
  /*43BC70[21A-205] uses the shared10FC/1104/1114 jump74 rows.
   * Native left366 does not populate the original right-hand6EC. */
  if(s->pending_ai_pc==0x23fa88&&!p[0x2f7]&&r206_shield_owner(s,p))return 0x10fc;
  if (s->pending_ai_pc != 0x23fa88 || !r206_initial_owner(s, p) || p[0x2f7] || !positive_hp(p) ||
      word(p + 0x6f0) || s->runtime.timers->loose)
    return 0;
  const unsigned dep = word(p + 0x564);
  return dep == 0x201 ? 0xf4 : dep == 0x20c ? 0x874 : 0;
}
static int r206_jump74_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const unsigned row = r206_jump74_row(s, p);
  return row && s->substate67_stage == 107 && word(p + 0x2f4) == 0x57400 &&
         registered_motion_invocation(s, 0, 3, 0, 1, 1) && bound_recovery_row(s, row + 24) &&
         s->runtime.motion->motion.frames &&
         card_attack_ended(s->runtime.motion, p, s->runtime.motion->motion.frames, 0);
}
static gh_actor_motion_status advance_jump74_0023fa88(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 100, LAUNCH, SAMPLE, FLIGHT, ROTATE, TRANSLATE, LAND, CHOOSE };
  const unsigned jump = r206_jump74_row(s, p);
  if ((!jump && (!r203_arrival_owner(s, p) || p[0x2f7] != 1)) ||
      ((half(p + 0x2f4) != 0x7400 || p[0x2f6] > 5) &&
       !(jump && (s->substate67_stage == ROTATE || s->substate67_stage == TRANSLATE) &&
         s->substate67_phase == 5 && registered_motion_invocation(s, 0, 3, 0, 1, 1) &&
         bound_recovery_row(s, jump + 24))))
    return stop(s, 0x23fa88, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = &a->motion.motion;
  gh_title_player_view *v = &a->entry.object.view;
  const gh_object_view *r = &a->entry.resource;
  const size_t base = jump ? jump : word(p + 0x564) == 0x208 ? 0x15ac : 0x10fc;
  uint32_t pc = 0;
  if (!a->b.canonical_rate || r->file_extent < base + 32)
    return stop(s, 0x23fa88, GH_ACTOR_MOTION_ARGUMENT);
  if (!s->substate67_stage) {
    if (!jump)
      put(p + 0x54c, 0x40400000);
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = (p[0x2f6] & 1) ? SAMPLE : BIND;
  }
  if (s->substate67_stage == BIND) {
    const unsigned phase = s->substate67_phase;
    const size_t row = base + (phase == 2 ? 8 : phase == 4 ? 24 : 0);
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      gh_actor_motion_status e = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(r->bytes + row), phase && !jump ? SIZE_MAX : word(r->bytes + row + 4), 0, 3,
          p[0x17c3] ? 2 : 0, 1);
      if (e)return stop(s,c->frontier?c->frontier:0x2a8578,e);
    }
  gh_actor_motion_status e=gh_actor_motion_call_step_002a8578(c);if(e)return stop(s,c->frontier?c->frontier:0x2a8578,e);
  p[0x2f6]++;s->substate67_stage=phase==2?LAUNCH:SAMPLE;
 }
 if(s->substate67_stage==LAUNCH){
  const float yaw=number(word(p+0x6e0));float sine,cosine,delta[3],gravity,velocity;
  if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
  fenv_t env;if(!set_round(&env,FE_TONEAREST))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
  const float local=number(0xbf99999au),offset[3]={mul(sine,local),0,mul(cosine,local)};
  for(unsigned k=0;k<3;k++)delta[k]=sub(add(number(word(p+0x6d0+4*k)),offset[k]),number(word(v->alias_f0+4*k)));
  if(fesetenv(&env)||!set_round(&env,FE_TOWARDZERO))return stop(s,0x23fda0,GH_ACTOR_MOTION_CALLEE);
  gravity=mul(add(delta[1],.5f),number(0x3bf0f0f1u));velocity=mul(gravity,16);
  if(fesetenv(&env)||!isfinite(gravity)||!isfinite(velocity))return stop(s,0x23fda0,GH_ACTOR_MOTION_UNSUPPORTED);
  delta[1]=0;memcpy(p+0x590,delta,12);put(p+0x600,bits(gravity));put(p+0x604,bits(velocity));put(p+0x104,word(p+0x6e0));s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){const unsigned phase=p[0x2f6];const size_t row=base+(phase==3?8:phase==5?24:0);
  const gh_actor_motion_invocation*c=&m->original_call;
  if(!c->complete||!c->release_previous||c->model!=m->b.model||c->resource!=r->bytes||c->resource_bytes!=r->file_extent||
     c->motion_offset!=word(r->bytes+row)||c->candidate_offset!=(phase==1||jump?word(r->bytes+row+4):SIZE_MAX)||
     c->start_frame_bits||c->blend_frames!=3||c->flags!=(p[0x17c3]?2u:0u)||m->motion.offset!=word(r->bytes+row)||
     (jump&&!bound_recovery_row(s,row))||(!jump&&phase!=1&&m->sequence_valid))return stop(s,0x23fa88,GH_ACTOR_MOTION_UNSUPPORTED);
  if(phase==1)p[0x617]=1;else if(phase==3||!jump)put(p+0x16d0,word(p+0x16d0)|0x31000u);
  int ended;gh_actor_motion_status e=gh_actor_motion_step_00157c18(m,*a->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(e)return stop(s,pc?pc:0x157c18,e);
  if (phase == 5 && ended && !jump) {
    enemy_decision(p, 0, 0x78, 0);
    s->substate67_stage = 5;
    return advance_state0_tail(s, p);
  }
  if (phase == 1 && ended)
    ++p[0x2f6];
  s->substate67_stage = phase == 3 ? FLIGHT : phase == 5 && ended ? CHOOSE : ROTATE;
 }
 if (s->substate67_stage == CHOOSE) {
   gh_actor_motion_status status = choose_after_substate_002705d8(s, p);
   if (status)
     return status;
   s->substate67_stage = ROTATE;
 }
 if(s->substate67_stage==FLIGHT){const float rate=number(word(p+0x5a8));float y,velocity,move[3],next[3],remaining[3];fenv_t env;
  if(!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))return stop(s,0x23fe10,GH_ACTOR_MOTION_CALLEE);
  y=add(number(word(v->alias_f0+4)),mul(number(word(p+0x604)),rate));velocity=sub(number(word(p+0x604)),mul(number(word(p+0x600)),rate));
  if(fesetenv(&env)||!set_round(&env,FE_TONEAREST))return stop(s,0x23fe58,GH_ACTOR_MOTION_CALLEE);
  for(unsigned k=0;k<3;k++){move[k]=mul(mul(number(word(p+0x590+4*k)),number(0x3dcccccdu)),rate);next[k]=add(k==1?y:number(word(v->alias_f0+4*k)),move[k]);remaining[k]=sub(number(word(p+0x590+4*k)),move[k]);}
  if(fesetenv(&env)||!isfinite(y)||!isfinite(velocity))return stop(s,0x23fe58,GH_ACTOR_MOTION_UNSUPPORTED);
  memcpy(v->alias_f0,next,12);memcpy(p+0x590,remaining,12);put(p+0x604,bits(velocity));s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_0014f9f0(v,a->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_scaled_0014f928(v,a->entry.b.work,p[0x2f6]==3?number(0x3f99999a):1,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=LAND;}
 if(s->substate67_stage==LAND){if(p[0x2f6]==3){if(number(word(p+0x604))>0)p[0x617]=1;
     else if (jump) {
       gh_actor_motion_status status = jump_floor_contact(s, p, 4);
       if (status)
         return status;
     } else if (number(word(v->alias_f0 + 4)) < number(word(p + 0x6d4))) {
       put(v->alias_f0 + 4, word(p + 0x6d4));
       p[0x2f6] = 4;
     }
   }
  s->substate67_stage=5;}
 return advance_state0_tail(s,p);
}

/* 241500: the two EM06 arrivals keep the real leader's HP/StartAction wait. */
static gh_actor_motion_status advance_r203_arrival_wait_00241500(gh_enemy202_move*s,uint8_t*p)
{
 enum{BIND=100,SAMPLE,ROTATE,TRANSLATE,WAIT};
 if(!r203_arrival_owner(s,p)||half(p+0x2f4)!=0x7800||p[0x2f7]||p[0x2f6]>3)return stop(s,0x241500,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_enemy_actor*a=s->enemy;gh_actor_motion*m=&a->motion.motion;const gh_object_view*r=&a->entry.resource;uint32_t pc=0;
 const size_t row=word(p+0x564)==0x208?0x1560:0x10a8;
 if(!s->substate67_stage){if(p[0x2f6]==2){put(p+0x600,0x42700000);p[0x2f6]=3;}s->substate67_stage=p[0x2f6]?SAMPLE:BIND;}
 if(s->substate67_stage==BIND){gh_actor_motion_call*c=&s->substate67_motion;
  if(!c->active){gh_actor_motion_status e=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,word(r->bytes+row),word(r->bytes+row+4),0,10,p[0x17c3]?2:0,1);if(e)return stop(s,c->frontier?c->frontier:0x2a8578,e);}
  gh_actor_motion_status e=gh_actor_motion_call_step_002a8578(c);if(e)return stop(s,c->frontier?c->frontier:0x2a8578,e);p[0x2f6]=1;s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){const gh_actor_motion_invocation*c=&m->original_call;
  if(!c->complete||!c->release_previous||c->resource!=r->bytes||c->motion_offset!=word(r->bytes+row)||c->candidate_offset!=word(r->bytes+row+4)||c->start_frame_bits||c->blend_frames!=10||c->flags!=(p[0x17c3]?2u:0u))return stop(s,0x241500,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x30000u);put(p+0x54c,0x40400000);p[0x617]=1;int ended;
  gh_actor_motion_status e=gh_actor_motion_step_00157c18(m,*a->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(e)return stop(s,pc?pc:0x157c18,e);s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_0014f9f0(&a->entry.object.view,a->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(&a->entry.object.view,a->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=WAIT;}
 if(s->substate67_stage==WAIT){
  if(p[0x2f6]==1){int wake=!!(word(p+0x16d0)&0x20000000u);gh_game_title_player*peer=a->entry.b.init->enemy_r203_boss[word(p+0x564)==0x208?1:0];
   if(!peer)wake=1;else{const gh_room_pools*pools=a->entry.b.pools;const gh_enemy_entry*e=NULL;
    for(size_t i=0;i<pools->object_slots;i++){const gh_room_object_binding*b=pools->objects+i;if(b->object==peer&&b->kind==GH_ROOM_OBJECT_ENEMY&&b->owner){e=b->owner;break;}}
    if(!e||&e->object!=peer||e->b.init!=a->entry.b.init||e->b.work!=a->entry.b.work||!gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model))return stop(s,0x290868,GH_ACTOR_MOTION_UNSUPPORTED);
    if((int16_t)half(peer->view.bytes+0x54a)<=0)wake=1;}
   if(wake)p[0x2f6]=2;
  }else if(p[0x2f6]==3){fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24187c,GH_ACTOR_MOTION_CALLEE);const float timer=sub(number(word(p+0x600)),number(word(p+0x5a8)));if(fesetenv(&env))return stop(s,0x24187c,GH_ACTOR_MOTION_CALLEE);put(p+0x600,bits(timer));
   if(timer<=0){memcpy(p+0x6d0,a->entry.object.view.alias_f0,12);put(p+0x6e0,word(p+0x104));enemy_decision(p,0,0x75,0);}}
  s->substate67_stage=5;
 }
 return advance_state0_tail(s,p);
}

/* EM0B's 1B opens with a tracking wind-up. 4384C0 chooses the
 * tracking interval, independently of the animation's end sample. */
static gh_actor_motion_status advance_r203_windup_00224a28(gh_enemy202_move *s,uint8_t *p)
{
    enum { OPEN=72, TRACK, TURN, SAMPLE, ROTATE, TRANSLATE, CONTACT, CHASE, BODY, GRAB, WALL, CAPTURE,
        FINISH_OPEN, FINISH_EFFECT, DISABLE_SOLID, FINISH_CHOOSE };
    gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_boot_work *work=entry->b.work;
    gh_actor_motion *motion=s->runtime.motion;
    if(!enemy||entry!=&enemy->entry||work->room!=0x203||!enemy->b.canonical_rate||
       !gh_actor_motion_r203_charge_owner(&motion->b)||
       !gh_enemy_stage2_is_cem00_entry(&entry->request,work->room)||
       !registered_motion(&s->runtime)||!registered_own_motion_resource(s)||
       word(p+0x6ec)||enemy->timers.held||
       enemy->timers.room_weapon_handle||half(p+0x2f4)!=0x1b00||p[0x2f7])
        return stop(s,0x224a28,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(!s->substate67_stage&&p[0x2f6]>=4){
        if(p[0x2f6]>7)return stop(s,0x224a28,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned row=p[0x2f6]<6?0x96c:0x1e2c;
        if(row+8>motion->b.resource_bytes)return stop(s,0x224f38,GH_ACTOR_MOTION_BOUNDS);
        if((p[0x2f6]&1)&&(!completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)||
           motion->motion.offset!=word(motion->b.resource+row)||
           motion->sequence_offset!=word(motion->b.resource+row+4)))
            return stop(s,0x224a28,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        s->substate67_phase=p[0x2f6]>>1;
        s->substate67_stage=(p[0x2f6]&1)?(p[0x2f6]==7?DISABLE_SOLID:SAMPLE):FINISH_OPEN;
    }
    if(!s->substate67_stage){
        const uint16_t prior=p[0x2f6]==3?0x1e20:0x1e14;
        if(p[0x2f6]&&(!completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)||
                      !bound_attack_pair(s,&prior,1)))
            return stop(s,0x224bf8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_phase=p[0x2f6]>>1;
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        s->substate67_stage=(p[0x2f6]&1)?(s->substate67_phase?CHASE:TRACK):OPEN;
    }
    if(s->substate67_stage==OPEN){
        static const float duration[]={15,20,25,30,30};
        const unsigned heat=heat_category(s);
        if(heat<1||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        const size_t row=s->substate67_phase?0x1e20:0x1e14;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&entry->resource;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+12||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x224b1c,GH_ACTOR_MOTION_BOUNDS);
            if(!s->substate67_phase)p[0x1864]=0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+(heat==5?8:4)),
                0,3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(s->substate67_phase){
            put(p+0x5f0,8);
            s->substate67_stage=CHASE;
        }else{
            put(p+0x5fc,0);
            put(p+0x600,bits(duration[heat-1]));
            s->substate67_stage=TRACK;
        }
        ++p[0x2f6];
    }
    /* 224F38 and 224FD8 share the landing burst. Only a successful
     * capture disables the solid and goes directly to the 6C recovery. */
    if(s->substate67_stage==FINISH_OPEN){
        const unsigned row=s->substate67_phase==3?0x1e2c:0x96c;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(motion->b.resource+row),word(motion->b.resource+row+4),
                0,3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->substate67_stage=FINISH_EFFECT;
    }
    if(s->substate67_stage==FINISH_EFFECT){
        gh_effect_create_call *call=&s->death_effect_create;
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=motion->b.model;
        if(!call->active){
            const gh_effect_create_request request={.bank=0x58,.index=0x1c,
                .actor=&entry->object.view,.mode=-1,.selector=-1};
            if(gh_effect_create_actor_sequence_model_0014fb48(call,&request,word(p+0x114),bindings.model))
                return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(gh_game_effect_create_00306528(call,&bindings)||!call->complete)
            return stop(s,call->frontier?call->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        ++p[0x2f6];
        s->substate67_stage=s->substate67_phase==3?DISABLE_SOLID:SAMPLE;
    }
    if(s->substate67_stage==DISABLE_SOLID){
        put(p+0x16e8,0);
        put(p+0x16ec,2);
        put(p+0x54c,0x40000000u);
        if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,&enemy->entry.object.view,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==CHASE){
        float origin[3],target[3],angle;
        if(!position(&entry->object.view,origin)||!position(s->player,target)||
           gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,
               number(word(p+0x104)),number(0x40490fdb),&angle,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x800000u);
        put(p+0x16ec,2);
        put(p+0x16e8,0);
        const float distance=number(word(p+0x618));
        if(ordered_abs(angle)<number(0x3f060a92)&&distance>16){
            static const uint32_t turn[]={0x3c490fdb,0x3cc90fdb,0x3d490fdb,0x3dc90fdb,0x3dc90fdb};
            const unsigned heat=heat_category(s);
            if(heat<1||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_actor_motion_status status=turn_toward_point_002a7498(s,p,target,number(turn[heat-1]));
            if(status)return status;
        }
        if(distance<16&&(int32_t)word(p+0x5f0)>=3)put(p+0x5f0,2);
        if(enemy->b.entry.init->enemies[0x53c]||enemy->b.entry.init->enemies[0x53d])p[0x2f6]=4;
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==TRACK){
        const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));
        if(!isfinite(timer)||!isfinite(rate))return stop(s,0x224bf8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16ec,2);
        put(p+0x16e8,0);
        put(p+0x16d0,word(p+0x16d0)|0x800000u);
        if(timer>0){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x224c28,GH_ACTOR_MOTION_CALLEE);
            const float next=sub(timer,rate);
            if(fesetenv(&env))return stop(s,0x224c28,GH_ACTOR_MOTION_CALLEE);
            put(p+0x600,bits(next));
        }
        s->substate67_stage=timer>0?TURN:SAMPLE;
    }
    if(s->substate67_stage==TURN){
        float target[3];
        if(!position(s->player,target))return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=turn_toward_point_002a7498(s,p,target,number(0x3dc90fdb));
        if(status)return status;
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(s->substate67_phase>=2){
            if(ended&&s->substate67_phase==3)put(p+0x2f4,0x6c00);
            s->substate67_stage=ended&&s->substate67_phase==2?FINISH_CHOOSE:ROTATE;
        }else if(ended&&s->substate67_phase){
            uint32_t remaining=word(p+0x5f0)-1;
            put(p+0x5f0,remaining);
            if((int32_t)remaining<=0)p[0x2f6]=4;
        }else if(ended)++p[0x2f6];
        if(s->substate67_phase<2)s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==FINISH_CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(&entry->object.view,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(&entry->object.view,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=s->substate67_phase==1?BODY:CONTACT;
    }
    if(s->substate67_stage==BODY){
        gh_actor_motion_status status=body_give_00262750(s,p,1);
        if(status)return status;
        s->substate67_stage=GRAB;
    }
    if(s->substate67_stage==GRAB){
        if(half(p+0x3ac)&1u){
            int reached;
            gh_actor_motion_status status=grab_reach_00270db0(s,p,&reached);
            if(status)return status;
            if(reached){
                /* 224F00 changes phase before calling PL00. If PL00 pauses
                 * at a callee, resume without repeating the reach test. */
                p[0x2f6]=6;
                s->substate67_stage=CAPTURE;
            }
        }
        if(s->substate67_stage==GRAB)s->substate67_stage=WALL;
    }
    if(s->substate67_stage==CAPTURE){
        if(p[0x2f6]!=6||!s->player_grab)return stop(s,0x129718,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=s->player_grab(s->player_grab_context,enemy,10,&pc);
        if(status)return stop(s,pc?pc:0x129718,status);
        /* 224F10 branches to the return, skipping the wall and contact updates. */
        s->substate67_stage=5;
    }
    if(s->substate67_stage==WALL){
        int wall;
        gh_actor_motion_status status=enemy_wall_00275888(s,p,2.0f,&wall);
        if(status)return status;
        if(wall)p[0x2f6]=4;
        s->substate67_stage=CONTACT;
    }
    if(s->substate67_stage==CONTACT){
        if(half(p+0x3ac)&3u){
            put(p+0x16f8,10);
            put(p+0x5fc,1);
            put(p+0x16d0,word(p+0x16d0)|0x1000u);
        }
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 225E30 uses both authored C1 pairs; a later Heat change does not
 * replace the sequence selected by the completed 2A8578 call. */
static int registered_r203_far_pair(const gh_enemy202_move*s,const uint8_t*p)
{
 return gh_actor_motion_r203_em0b_owner(&s->runtime.motion->b)&&p[0x1864]<=1&&
    completed_registered_motion_call(s,0,10,p[0x17c3]?2:0)&&
    bound_attack_pair(s,(const uint16_t[]){0x1de4,0x1df0},2);
}
static gh_actor_motion_status r203_far_wait(gh_enemy202_move*s,unsigned base,uint32_t*out)
{
 const unsigned heat=heat_category(s);static const float factor[]={.75f,.8f,.9f,.9f,1};
 if(!heat||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
 fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x225fb8,GH_ACTOR_MOTION_CALLEE);
 const float duration=mul((float)base,factor[heat-1]);*out=(uint32_t)duration;
 if(fesetenv(&env))return stop(s,0x226008,GH_ACTOR_MOTION_CALLEE);
 return GH_ACTOR_MOTION_OK;
}
/* 2609A8 writes both Give descriptors. EM0B uses t0=0 and t1=111
 * for these melee rows as well as the start of 225E30. */
static void r203_give_parameters(uint8_t *p,unsigned power,unsigned kind)
{
    stamp19_attack_parameters(p,power,0,kind);
    for(unsigned o=0x1870;o<=0x1884;o+=0x14){
        put(p+o+12,0);
        put_half(p+o+16,0x111);
    }
}

static int r203_melee_rows(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!completed_registered_motion_call(s,0,10,p[0x17c3]?2:0))return 0;
    const uint16_t row=0x1dfc;
    const uint16_t normal[]={0x1db4,0x1e08};
    if(word(p+0x5f4)==1)return bound_attack_pair(s,&row,1);
    return !word(p+0x5f4)&&bound_attack_pair(s,normal,2);
}

static int r203_melee_pair(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->runtime.motion&&gh_actor_motion_r203_em0b_owner(&s->runtime.motion->b)&&r203_melee_rows(s,p);
}

/* The same interrupted melee hands off to 24C658 or 25E8D4. On
 * later frames the incoming Take may be gone, verify the newly bound
 * reaction and its saved, clamped damage instead. */
static int r203_em0b_square_response(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    if(!s->enemy||!m||word(p+0x564)!=0x20b||m!=&s->enemy->motion.motion||
       s->runtime.entry!=&s->enemy->entry||p!=s->enemy->entry.object.view.bytes||
       !gh_actor_motion_r203_em0b_binding(&m->b)||p[0x17c3]>1||
       p[0x2f6]>1||p[0x2f7]||word(p+0x17b4)!=3)return 0;
    const unsigned before=word(p+0x17ac),hp=half(p+0x54a);
    if(!before||before>=0x8000||hp!=(before>3?before-3:0)||
       half(p+0x2f4)!=(hp?1:2))return 0;
    if(!p[0x2f6]&&r203_melee_rows(s,p))return 1;
    /* Give07 interrupted225E30's own C1 before the death bind. The
     * positive-HP attack owner can no longer match, so retain its actual
     * native resource, completed invocation, sampled intervals and debit. */
    if (!p[0x2f6] && word(p + 0x17c4) == 1 && half(p + 0x17c8) == 0x2a &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        ((bound_attack_pair(s, (const uint16_t[]){0x1de4}, 1) && completed_interval_sample(m, p, 5)) ||
         (bound_attack_pair(s, (const uint16_t[]){0x1df0}, 1) && completed_interval_sample(m, p, 9))))
      return 1;
    /* A Take can replace 6B/6C before the Move pass. Until the new
     * call binds, verify the issued 23BDA0/23CC00 recovery and ledger. */
    if (!p[0x2f6] && word(p + 0x17c4) == 1 && half(p + 0x17c8) == 0x2a &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        (bound_recovery_row(s, 0x1e4c) || bound_recovery_row(s, 0x1e54)) &&
        completed_interval_sample(m, p, 1))
      return 1;
    return gh_actor_motion_matches_enemy_call(s->runtime.entry,m,2,1,0)&&
        gh_actor_motion_parameters_supported(&m->b,m->motion.offset,m->sequence_offset,
            m->start_frame_bits,m->blend_frames,m->flags);
}

/* 437150[9]. Only the closer pair draws an MT word. Pick the SEQ
 * from the original Heat category and retain it over a pending bind. */
static gh_actor_motion_status r203_select_melee_0021d8d0(gh_enemy202_move *s,uint8_t *p)
{
    const float distance=number(word(p+0x618));
    const unsigned heat=heat_category(s);
    if(!isfinite(distance)||distance<0||!heat||heat>5)return stop(s,0x21d8d0,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_game_mt random=s->runtime.entry->b.init->random;
    uint32_t draw=0,ticks;
    const int close=distance<number(0x4038f5c3);
    if(close&&gh_game_mt_next_0030f348(&random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int timed=(int)(draw&1u);
    gh_actor_motion_status status=r203_far_wait(s,close?(timed?40:25):45,&ticks);
    if(status)return status;
    if(close)s->runtime.entry->b.init->random=random;
    p[0x1864]=0;
    set_melee_tracking(p, ticks, (uint32_t)timed, 0, 0x3f800000);
    r203_give_parameters(p,timed?10:20,close?(timed?0x37:0x3e):0x3c);
    s->reaction_resource_offset=close?(timed?0x1dfc:0x1db4):0x1e08;
    s->substate67_phase=(uint8_t)(heat==5?8:4);
    return GH_ACTOR_MOTION_OK;
}

/* 445640[4] ->26C1E8: unlike selectors2/3, this shot uses actor yaw
 * and (0,.3,.3), with subtype4's own attached sound in1BB548. */
static gh_actor_motion_status launch_r203_em0b_projectile_0026bef0(gh_enemy202_move*s,uint8_t*p)
{
 gh_om_factory*f=s->projectile_factory;if(!f)return stop(s,0x26bef0,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_om_object*o=NULL;gh_scene_placement_status e=gh_om_factory_create_r203_em0b_3be(f,&s->projectile_create[0],s->runtime.entry,&o);
 if(e)return stop(s,f->frontier?f->frontier:0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!o)return GH_ACTOR_MOTION_OK;
 e=gh_om_factory_initialize_runtime_3be(f,o);if(e)return stop(s,f->frontier?f->frontier:0x1b90d0,GH_ACTOR_MOTION_UNSUPPORTED);
 float matrix[16],origin[4],sine,cosine;memcpy(matrix,p+0x80,sizeof(matrix));uint32_t pc=0;
 if(gh_scene_at_apply_world_001508d8(matrix,(float[]){0,.3f,.3f},origin))return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
 if(gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p+0x104)),&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
 const unsigned heat=heat_category(s);if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
 fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x26c230,GH_ACTOR_MOTION_CALLEE);
 const float speed=heat==5?.8f:.5f,velocity[3]={mul(sine,speed),0,mul(cosine,speed)};
 if(fesetenv(&env))return stop(s,0x26c230,GH_ACTOR_MOTION_CALLEE);
 gh_om3be_state*shot=(gh_om3be_state*)o->initialization;
 e=gh_om3be_launch_em0b_001bb548(shot,s->runtime.entry,origin,velocity,heat,s->runtime.motion->b.sound,s->runtime.motion->b.sound_context);
 return e?stop(s,shot->common.frontier?shot->common.frontier:0x1bb548,GH_ACTOR_MOTION_UNSUPPORTED):GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status advance_r203_far_attack_00225e30(gh_enemy202_move*s,uint8_t*p)
{
 enum { BIND=201, WAIT, TRACK, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, GIVE, PROJECTILE, MARKERS };
 gh_enemy_actor*e=s->enemy;gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!e||s->runtime.entry!=&e->entry||m!=&e->motion.motion||!e->b.canonical_rate||
    !gh_actor_motion_r203_em0b_owner(&m->b)||!registered_motion(&s->runtime)||
    !registered_own_motion_resource(s)||e->timers.held||e->timers.loose||e->timers.room_weapon_handle)
  return stop(s,0x225e30,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  if(half(p+0x2f4)!=0x1f00||p[0x2f6]>1||p[0x2f7]||
     (p[0x2f6]&&!registered_r203_far_pair(s,p)))return stop(s,0x225e30,GH_ACTOR_MOTION_UNSUPPORTED);
  p[0x186a]=2;put(p+0x16d4,word(p+0x16d4)|0x400u);
  gh_actor_motion_status status=enemy_attack_record_contact_00262a10(s,p);if(status)return status;
  if(p[0x2f6])s->substate67_stage=TRACK;
  else{
   const unsigned heat=heat_category(s);uint32_t draw=0;
   if(!heat||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
   p[0x1864]=0;r203_give_parameters(p,40,0x3e);
   if(heat>=2&&gh_game_mt_next_0030f348(&e->entry.b.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
   s->reaction_resource_offset=(draw&1u)?0x1df0:0x1de4;s->substate67_phase=(uint8_t)(heat==5?8:4);
   put(p+0x5f4,(draw&1u)?102:44);put(p+0x5fc,0);s->substate67_stage=BIND;
  }
 }
 if(s->substate67_stage==BIND){
  gh_actor_motion_call*c=&s->substate67_motion;const uint8_t*r=e->entry.resource.bytes+s->reaction_resource_offset;
  if(!c->active){gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,
    word(r),word(r+s->substate67_phase),0,10,p[0x17c3]?2:0,1);
   if(status)return stop(s,c->frontier?c->frontier:0x2a8578,status);}
  gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(c);if(status)return stop(s,c->frontier?c->frontier:0x2a8578,status);
  s->substate67_stage=WAIT;
 }
 if(s->substate67_stage==WAIT){uint32_t ticks;gh_actor_motion_status status=r203_far_wait(s,44,&ticks);if(status)return status;
  put(p+0x5f0,ticks);put(p+0x5f8,0);++p[0x2f6];s->substate67_stage=TRACK;}
 if(s->substate67_stage==TRACK){
  if(word(p+0x5f0)){put(p+0x5f0,word(p+0x5f0)-1);s->substate67_stage=TURN;}
  else s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==TURN){
  float target[3];if(!position(s->player,target))return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
  gh_actor_motion_status status=turn_toward_point_002a7498(s,p,target,number(0x3e490fdb));if(status)return status;
  s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){int ended;gh_actor_motion_status status=gh_actor_motion_step_00157c18(m,*e->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(status)return stop(s,pc?pc:0x157c18,status);
  s->state71_exit=(uint8_t)(ended!=0);s->substate67_stage=ended?CHOOSE:ROTATE;}
 if(s->substate67_stage==CHOOSE){gh_actor_motion_status status=choose_after_substate_002705d8(s,p);if(status)return status;s->substate67_stage=ROTATE;}
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_0014f9f0(&e->entry.object.view,e->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(&e->entry.object.view,e->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=GIVE;}
 if(s->substate67_stage==GIVE){if(half(p+0x3ac)&1u){gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);if(status)return status;}
  if((half(p+0x3ac)&2u)&&!word(p+0x5f8)){put(p+0x5f8,1);s->substate67_stage=PROJECTILE;}else s->substate67_stage=MARKERS;}
 /* 26BEF0(4,0) creates the EM0B projectile. Other implemented projectile
  * classes are not interchangeable. Retain its pre-call latch on retry. */
 if(s->substate67_stage==PROJECTILE){gh_actor_motion_status status=launch_r203_em0b_projectile_0026bef0(s,p);if(status)return status;s->substate67_stage=MARKERS;}
 if(s->substate67_stage==MARKERS){if(half(p+0x3ac)&2u){uint32_t ticks;gh_actor_motion_status status=r203_far_wait(s,30,&ticks);if(status)return status;put(p+0x5f0,ticks);}else put(p+0x5f8,0);
  if(half(p+0x3ac)&3u)put(p+0x5fc,1);
  if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);s->substate67_stage=5;}
 return advance_state0_tail(s,p);
}
