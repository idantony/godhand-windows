#include "game_enemy_r400_wake.h"
/* R400's authored seven EM10 actors. Init's texture exchange changes
 * runtime emNo without lending a different DAT or MD occurrence. */
static int registered_r400_wake_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
  s->runtime.timers!=&s->enemy->timers||!registered_motion(&s->runtime)||invalid_registered_motion_witness(s)||
  !registered_own_motion_resource(s))return 0;
 const gh_enemy_entry*e=s->runtime.entry;const gh_actor_model*m=&e->initialize.model.model;
 if(!e->b.work||e->b.work->room!=0x400||e->request.object_kind!=0x210||
  e->object.view.bytes!=p||
  m->native_identity!=m||!m->ready||!m->parts_ready||!m->part_count||m->part_count!=m->parts_allocated||
  m->root.bytes!=p||m->root.size<0x1898||!gh_enemy_entry_model_has_registered_resource(m))return 0;
 const unsigned stamp=e->request.entry_number;unsigned model;
 if(!gh_enemy_r400_em10_model(&e->request,word(p+0x564),&model)||e->initialize.model.occurrence!=model||
  half(p+0x640)!=stamp||p[0x1650]||p[0x1651]!=stamp||p[0x17c3]>1||!positive_hp(p)||
  word(p+0x1644)!=e->request.flags||word(p+0x1648)!=e->request.dependency_kind||
  word(p+0x164c)!=e->request.dependency_flags||word(p+0x6ec)||word(p+0x6f0))return 0;
 const gh_enemy_timers*t=&s->enemy->timers;
 if(t->loose||t->room_weapon_handle||t->room_weapon_factory||t->room_weapon_stage||t->room_weapon_drop_stage)return 0;
 return stamp==2||stamp==3?gh_registered_equipment_owner(e,gh_enemy_timers_held_weapon(t),0x366):!t->held;
}
/* EM10/MD1 front hit. 43DB40[248-200] and [252-200] both enter
 * 24C62C. Keep the R400 source checks separate from EM52's. */
/* Both original front families use the same local0 cue and registered
 * EM10/MD1 owner: weak24C3C8 ->1238/1240, strong24DA80 ->1248/1250. */
static int r400_square_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
  const unsigned power = word(p + 0x17b4);
  const int strong = power == 10;
  if (!registered_r400_wake_owner(s, p) || s->runtime.entry->request.entry_number ||
      word(p + 0x564) != 0x248 || (power != 3 && !strong) || word(p + 0x17ac) != half(p + 0x54a) + power ||
      p[0x17c3] || p[0x2f7] || half(p + 0x424) ||
      (s->pending_ai_pc && s->pending_ai_pc != (strong ? 0x24da80u : 0x24c3c8u)))
    return 0;
  const unsigned mode = strong ? 0x101u : 1u, base = strong ? 0x1248u : 0x1238u;
  if ((half(p + 0x2f4) != mode || p[0x2f6] > 1) && !(half(p + 0x2f4) == 0 && s->state1_phase >= 17))
    return 0;
  if (s->state1_phase == 7 && s->substate67_motion.active && !s->substate67_motion.complete) {
    const size_t row = s->reaction_resource_offset;
    return (row == base || row == base + 8) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, row, row + 4, 0, 2, 0, 1);
  }
  if (p[0x2f6] || s->state1_phase >= 8)
    return completed_registered_motion_call(s, 0, 2, 0) &&
           (bound_recovery_row(s, base) || bound_recovery_row(s, base + 8));
  if (!strong)
    return completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0x13f0);
  return (completed_registered_motion_call(s, 0, 0, 0) && bound_recovery_row(s, 0x10a8)) ||
         (completed_registered_motion_call(s, 0, 2, 0) &&
          (bound_recovery_row(s, 0x1248) || bound_recovery_row(s, 0x1250)));
}

static int r400_wake_pair(const gh_enemy202_move*s,size_t row,unsigned blend)
{return bound_recovery_row(s,row)&&completed_registered_motion_call(s,0,blend,2u*s->runtime.entry->object.view.bytes[0x17c3]);}
static int registered_r400_wait(const gh_enemy202_move*s,const uint8_t*p)
{
  /* 43AC50/43AEE0[21D-202] select 23BBF4/23C998. R408 MD3
  * shares the 13E8/13F0 selector and its single original MT draw. */
  const int md3 = r408_em1d_movement_owner(s, p);
  if ((!md3 && !registered_r400_wake_owner(s, p)) || p[0x2f7] ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620))
    return 0;
  const unsigned stage = s->substate67_stage;
  if (s->substate67_phase == (s->pending_ai_pc == 0x23b968 ? 0x6b : 0x6c) &&
      ((stage >= 106 && stage <= 109) || (stage >= 5 && stage <= 32)))
    return r400_wake_pair(s, 0x13e8, 10) || r400_wake_pair(s, 0x13f0, 10);
  if (half(p + 0x2f4) != (s->pending_ai_pc == 0x23b968 ? 0x6b00 : 0x6c00) || p[0x2f6] > 1)
    return 0;
  if (p[0x2f6])
    return r400_wake_pair(s, 0x13e8, 10) || r400_wake_pair(s, 0x13f0, 10);
  if (s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(
               s->runtime.entry, &s->substate67_motion, s->runtime.motion, s->reaction_resource_offset,
               s->reaction_resource_offset + 4, 0, 10, 2u * p[0x17c3], 1) &&
           (s->reaction_resource_offset == 0x13e8 || s->reaction_resource_offset == 0x13f0);
  if (s->pending_ai_pc == 0x23c620 && p[0x436] && r400_strike_pair(s, p))
    return 1;
  if (md3)
    return r400_wake_pair(s, 0x10a8, 0) || r400_wake_pair(s, 0x10a8, 10) || r400_wake_pair(s, 0x10b0, 10) ||
           r400_wake_pair(s, 0x1420, 10);
  return r400_wake_pair(s, 0x10a8, 0) || r400_wake_pair(s, 0x10a8, 10) || r400_wake_pair(s, 0x10b0, 10) ||
         r400_wake_pair(s, 0x10c0, 10);
}
static int registered_r400_approach(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!registered_r400_wake_owner(s,p)||s->pending_ai_pc!=0x213710||p[0x2f7])return 0;
 if(s->substate67_stage>=78&&s->substate67_stage<=81)return r400_wake_pair(s,0x10c0,10);
 if(half(p+0x2f4)!=0x600||p[0x2f6]>1)return 0;
 if(p[0x2f6])return r400_wake_pair(s,0x10c0,10);
 if(s->substate67_motion.active)return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,&s->substate67_motion,
  s->runtime.motion,0x10c0,0x10c4,0,10,2u*p[0x17c3],1);
 return r400_wake_pair(s,0x10a8,10)||r400_wake_pair(s,0x10b0,10)||r400_wake_pair(s,0x13e8,10)||r400_wake_pair(s,0x13f0,10);
}
/* 213EA8 uses the same walk for the end, distance check and attack
 * selection. The distance check may leave before the final frame. */
static int r400_chase_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  const size_t row = gh_enemy_chase_motion_row_00213ea8(word(p + 0x564));
  return row && half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1 && r400_wake_pair(s, row, 10);
}
/* 435D60[dep - 202] selects 10E4/10EC, mirrored after the optional
 * random draw. 435F60[dep - 214] then returns at 214DC0 for these EM10 entries. */
static int r400_sidestep(const gh_enemy202_move *s, const uint8_t *p)
{
  /* 435DCC selects the same 10E4/10EC side pair for the exact R408 MD3
   * registration. 435F84 returns before the rank/attack tail, as for the
   * existing EM10 capability; the end-of-Step 2705D8 remains unchanged. */
  if (s->pending_ai_pc != 0x2147d0 ||
      (!registered_r400_wake_owner(s, p) && !r408_em1d_movement_owner(s, p)))
    return 0;
  const unsigned dep = word(p + 0x564), variant = p[0x2f7];
  if ((dep != 0x248 && dep != 0x24c && dep != 0x21d && dep != 0x22c) || half(p + 0x2f4) != 0x900 ||
      variant > 2 || p[0x2f6] > 1)
    return 0;
  if (!p[0x2f6])
    return !s->substate67_stage;
  if (s->substate67_stage == 106 && (variant == 2 || p[0x436] != 1))
    return 0;
  return r400_wake_pair(s, gh_enemy_sidestep_row(dep, (variant == 1) ^ p[0x17c3], 0), 10) ||
         (variant == 2 && r400_wake_pair(s, gh_enemy_sidestep_row(dep, 1 ^ p[0x17c3], 0), 10));
}
static int registered_r400_choice(const gh_enemy202_move*s,const uint8_t*p)
{
  /* ActualR40821D/MD3 shares2653CC and267818, while retaining
  * an independent exact registered actor/resource capability. */
  if (r408_em1d_movement_owner(s, p)) {
    if ((s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46) ||
        (s->pending_ai_pc == 0x214298 &&
         (s->substate67_stage == 56 || s->substate67_stage == 59 || s->substate67_stage == 61)))
      return r408_em1d_movement_return(s, p);
    if (s->pending_ai_pc == 0x21a538 && s->substate67_stage == 166 && word(p + 0x2f4) == 0x11500u &&
        r400_strike_pair(s, p)) {
      const gh_actor_motion *m = s->runtime.motion;
      const size_t off = m->sequence_offset, n = m->b.resource_bytes;
      if (off > n || n - off < 32)
        return 0;
      return !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
             completed_interval_sample(m, p, half(m->b.resource + off + 18));
    }
    return 0;
  }
 if(!registered_r400_wake_owner(s,p))return 0;
 if(s->pending_ai_pc==0x24c3c8&&word(p+0x2f4)==0x10001&&
    s->state1_phase==26&&r400_square_reaction(s,p))return 1;
 if(s->pending_ai_pc==0x211c08&&s->substate67_stage==46&&half(p+0x2f4)==0&&p[0x2f6]<=3&&!p[0x2f7])
  return r400_wake_pair(s,p[0x2f6]==1||p[0x2f6]==2?0x10a8:0x10b0,10);
 if(s->pending_ai_pc==0x213ea8&&s->substate67_stage==209)return r400_chase_sample(s,p);
 if(s->pending_ai_pc==0x2130c8)return registered_creep_attack(s,p);
 if(s->pending_ai_pc==0x213710&&s->substate67_stage==79)return registered_r400_approach(s,p);
 return s->pending_ai_pc==0x214298&&(s->substate67_stage==56||s->substate67_stage==59||s->substate67_stage==61)&&
  (r400_wake_pair(s,0x10cc,5)||r400_wake_pair(s,0x10d4,5));
}
static int registered_r400_return(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!registered_r400_wake_owner(s,p)&&!r408_em1d_movement_owner(s,p)&&
    !((s->pending_ai_pc==0x23b968||s->pending_ai_pc==0x23c620)&&
      s->substate67_stage==105&&r408_em1d_movement_owner(s,p)))return 0;
 if (s->pending_ai_pc == 0x21a538 && s->substate67_stage == 166 && s->state71_exit &&
     word(p + 0x2f4) == 0x11500 && p[0x436])
   return r400_strike_pair(s, p);
 if (s->pending_ai_pc == 0x213ea8 && (s->substate67_stage == 203 || s->substate67_stage == 207))
   return r400_chase_sample(s, p);
 if(s->pending_ai_pc==0x20fbb8&&s->substate67_stage==93&&word(p+0x2f4)==0x20100)
   return r400_wake_pair(s,0x10a8,0);
 if(s->pending_ai_pc==0x2147d0&&s->substate67_stage==106)return r400_sidestep(s,p);
 if(s->pending_ai_pc==0x213710&&(s->substate67_stage==78||s->substate67_stage==79))return registered_r400_approach(s,p);
 if(s->pending_ai_pc==0x214298&&s->substate67_stage==60)return r400_wake_pair(s,0x10cc,5)||r400_wake_pair(s,0x10d4,5);
 return (s->pending_ai_pc==0x23b968||s->pending_ai_pc==0x23c620)&&s->substate67_stage==105&&p[0x436]&&
  registered_r400_wait(s,p)&&((r400_wake_pair(s,0x13e8,10)&&completed_interval_sample(s->runtime.motion,p,1))||
   (r400_wake_pair(s,0x13f0,10)&&completed_interval_sample(s->runtime.motion,p,0)));
}
/* 2653CC, shared by the four EM10 placements' runtime types. The
 * exchanged 22C has one extra chance to start the stronger attack. */
static gh_actor_motion_status r400_wake_attack_choice(gh_enemy202_move*s,uint8_t*p,float d,unsigned heat,int*chosen)
{
 if(!registered_r400_choice(s,p))return stop(s,0x26368c,GH_ACTOR_MOTION_UNSUPPORTED);
 *chosen=0;
 /* 2663A8 -> 267818. The close branch alone sets the shared
  * attack timers. A failed distance roll starts a local delay. */
 if (d >= (heat < 2 ? 4.0f : 6.25f)) {
   if (word(p + 0x16e0) || d >= 25.0f)
     return GH_ACTOR_MOTION_OK;
   if (word(p + 0x564) == 0x22c && d > 6.25f && d < 12.25f && heat >= 2) {
     enemy_decision(p, 0, 0x17, 0);
     *chosen = 1;
     return GH_ACTOR_MOTION_OK;
   }
   /* registered_r400_wake_owner has already excluded a right-hand item. */
   if (p[0x186b] < 4 || d <= 9.0f)
     return GH_ACTOR_MOTION_OK;
   gh_game_mt rng = s->enemy->entry.b.init->random;
   uint32_t draw;
   if (gh_game_mt_next_0030f348(&rng, &draw))
     return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
   if (draw & 3u) {
     put(p + 0x16e0, 30);
   } else {
     float from[3], to[3];
     fenv_t env;
     if (!position(s->player, from) || !position(&s->enemy->entry.object.view, to) ||
         !set_round(&env, FE_TOWARDZERO))
       return stop(s, 0x270d00, GH_ACTOR_MOTION_UNSUPPORTED);
     const float height = ordered_abs(sub(from[1], to[1]));
     if (fesetenv(&env) || !isfinite(height))
       return stop(s, 0x270d00, GH_ACTOR_MOTION_CALLEE);
     if (height <= number(0x3dcccccdu)) {
       put(p + 0x16e0, 300);
       enemy_decision(p, 0, 0x4b, 0);
       *chosen = 1;
     }
   }
   s->enemy->entry.b.init->random = rng;
   return GH_ACTOR_MOTION_OK;
 }
 if (!s->player || !s->player->bytes || s->player->size < 0x2f6)
   return stop(s, 0x12c4f0, GH_ACTOR_MOTION_ARGUMENT);
 gh_game_mt random = s->enemy->entry.b.init->random;
 uint32_t draw;
 if (word(p + 0x564) == 0x22c) {
   if (gh_game_mt_next_0030f348(&random, &draw))
     return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
   if (draw & 1u)
     return commit_attack_0026ee40(s, p, random, heat, 0x16, 100, 0, chosen);
 }
 if (gh_game_mt_next_0030f348(&random, &draw))
   return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
 const uint16_t player_mode = half(s->player->bytes + 0x2f4);
 int check_grab = !(draw & 7u) || player_mode == 0x501 || player_mode == 0x601;
 if (!check_grab && player_mode == 0x700) {
   if (gh_game_mt_next_0030f348(&random, &draw))
     return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
   check_grab = !!(draw & 1u);
 }
 if (check_grab) {
   float from[3], to[3];
   fenv_t env;
   if (!position(s->player, from) || !position(&s->enemy->entry.object.view, to) ||
       !set_round(&env, FE_TOWARDZERO))
     return stop(s, 0x270d00, GH_ACTOR_MOTION_UNSUPPORTED);
   const float distance = ordered_abs(sub(from[1], to[1]));
   if (fesetenv(&env) || !isfinite(distance))
     return stop(s, 0x270d00, GH_ACTOR_MOTION_CALLEE);
   if (distance <= number(0x3dcccccdu))
     return commit_attack_0026ee40(s, p, random, heat, 0x4b, 100, 0, chosen);
 }
 return commit_attack_0026ee40(s, p, random, heat, 0x15, 100, 0, chosen);
}

/* Original23C5F4 ->2744E0 follows the interval1 cue on13E8.
 * Bind this exact native request only while its shared callback is active. */
int gh_enemy_r400_recovery_sound_request(const gh_actor_model*m,const gh_motion_sound_request*q)
{
 if(!m||!q||m->native_identity!=m||!m->enemy_entry||!m->enemy_entry->reaction_move)return 0;
 const gh_enemy202_move*s=m->enemy_entry->reaction_move;const uint8_t*p=m->root.bytes;
 return s->runtime.entry==m->enemy_entry&&s->runtime.motion==m->motion_owner&&registered_r400_wait(s,p)&&
  r400_wake_pair(s,0x13e8,10)&&s->substate67_stage==109&&q==&s->reaction_sound&&q->model==m&&
  q->actor==&m->enemy_entry->object.view&&q->bank==1&&!q->other_actor&&!q->part&&!q->argument7&&!q->argument8&&
  !q->sequence_owner&&!q->sequence_record_index&&!q->sequence_surface&&!memcmp(q->sequence_record,(const uint8_t[12]){0},12)&&
  !word(p+0x424)&&(q->program==10||q->program==11);
}
