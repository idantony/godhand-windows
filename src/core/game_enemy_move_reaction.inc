#include "game_actor_motion_r103_md0_strong.h"

static gh_actor_motion_status triangle_recovery_00274238(gh_enemy202_move *s,uint8_t *p)
{
    const int transform=registered_devil_retained_reaction(s);
    if(!s->enemy&&!transform)return stop(s,0x274238,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_enemy_entry *entry=s->enemy?&s->enemy->entry:s->runtime.entry;
    uint32_t pc=0;
    gh_actor_motion_status status=gh_enemy_counter_duration_00274238(entry,heat_category(s),&pc);
    if(status)return stop(s,pc,status);
    enemy_decision(p,0,0x69,0);
    s->state1_phase=17;
    return GH_ACTOR_MOTION_OK;
}

/* 24DA80 tests the zero wait before root delta. Keep committed MT
 * decisions across a paused 262AA8, and preserve its original early return. */
/* Original 273C38 checks a six-unit rearward segment in the actor's world matrix. */
static gh_actor_motion_status triangle_rear_clear_00273c38(gh_enemy202_move *s,
    const uint8_t *p,int *clear)
{
    const uint32_t dependency=word(p+0x564);
    *clear=0;
    if(dependency>=0x220&&dependency<=0x222)return GH_ACTOR_MOTION_OK;
    float matrix[16];
    memcpy(matrix,p+0x80,sizeof matrix);
    const float local_from[3]={0,0.5f,0},local_to[3]={0,0.5f,-6};
    gh_scene_ray_request ray={.segmented=1};
    uint32_t pc=0;
    int hit;
    if(gh_scene_at_apply_world_001508d8(matrix,local_from,ray.from)||
       gh_scene_at_apply_world_001508d8(matrix,local_to,ray.to))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->enemy->b.actors||gh_scene_ray_query_00131e10(s->enemy->b.actors,&ray,&hit,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    *clear=hit!=1;
    return GH_ACTOR_MOTION_OK;
}

/* 263454 calls the same routine as 23DC1C, 24CEC8 and 24E438. A forced
 * call skips the initial facing check and uses the caller's staged MT.
 * Ordinary callers retain a completed lottery across a suspended ray. */
static gh_actor_motion_status recovery_00268068(gh_enemy202_move *s, uint8_t *p, gh_game_mt *random,
                                                int forced, int *chosen)
{
  const uint32_t dep = word(p + 0x564), route = word(p + 0x16d4);
  const float distance = number(word(p + 0x618)), face = number(word(p + 0x760));
  const float limit = number(0x3fa78d36);
  *chosen = 0;
  if (dep == 0x26a)
    return GH_ACTOR_MOTION_OK;
  if (!isfinite(distance) || !isfinite(face))
    return stop(s, 0x268068, GH_ACTOR_MOTION_UNSUPPORTED);
  if ((!forced && face < limit) || !(word(p + 0x16d0) & 0x200000u) || !(route & 0x08000000u))
    return GH_ACTOR_MOTION_OK;

  int probe = !forced && s->selector_rear_pending;
  if (!probe) {
    unsigned heat = heat_category(s);
    if (!heat)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t draw;
    if (heat < 5) {
      int turn = 0;
      if (dep >= 0x220 && dep <= 0x222) {
        if (gh_game_mt_next_0030f348(random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        if (draw & 1u)
          return GH_ACTOR_MOTION_OK;
      } else if (dep == 0x264) {
        turn = face > limit && distance > 49;
      } else if (dep == 0x265 && (route & 0x20000000u)) {
        return GH_ACTOR_MOTION_OK;
      } else if (face > limit) {
        if (gh_game_mt_next_0030f348(random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        turn = draw & 1u;
      }
      if (turn) {
        put(p + 0x16d4, route | 1u);
        enemy_decision(p, 0, 8, 1);
        *chosen = 1;
        return GH_ACTOR_MOTION_OK;
      }
    }
    if (p[0x17b9] >= 2 && p[0x17b9] < 4 && distance < 6.25f) {
      /* 2682E8 performs the extra draw even if the first already succeeded. */
      const unsigned rolls = dep == 0x252 || dep == 0x256 || dep == 0x27e ? 2 : 1;
      for (unsigned i = 0; i < rolls; ++i) {
        if (gh_game_mt_next_0030f348(random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        probe |= (draw & 3u) == 1;
      }
    }
  }
  if (probe) {
    int clear;
    if (!forced)
      s->selector_rear_pending = 1;
    gh_actor_motion_status status = triangle_rear_clear_00273c38(s, p, &clear);
    if (status)
      return status;
    if (!forced)
      s->selector_rear_pending = 0;
    if (clear) {
      enemy_decision(p, 0, 10, 1);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
  }
  if (distance > (dep == 0x264 ? 49.0f : 4.0f) || (route & 0x10380u))
    return GH_ACTOR_MOTION_OK;

  uint32_t target;
  if (!dependency_target(s->elf, s->elf_bytes, dep, 0x209, 0x76, 0x444e20, 0x2683ec, &target))
    return stop(s, 0x2683a4, GH_ACTOR_MOTION_BOUNDS);
  switch (target) {
  case 0x2683ec:
    return GH_ACTOR_MOTION_OK;
  case 0x2683b0:
    enemy_decision(p, 0, 0x45, 0);
    break;
  case 0x2683c4:
    s->enemy->b.entry.init->enemies[0x541] = 150; /* 586A31 */
    enemy_decision(p, 0, 0x27, 0);
    break;
  default:
    return stop(s, 0x2683a8, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  *chosen = 1;
  return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status forced_recovery_00268068(gh_enemy202_move *s, uint8_t *p, gh_game_mt *random,
                                                       int *chosen)
{
  return recovery_00268068(s, p, random, 1, chosen);
}

/* 2631E8 routes by the runtime dependency. Both attack callers reach
 * this point after authenticating the live actor and checking height. */
gh_actor_motion_status gh_enemy_rear_choice_002631e8(gh_enemy202_move *s, float turn, int *chosen)
{
  if (!s || !chosen || !s->enemy || !s->enemy->b.entry.init || s->runtime.entry != &s->enemy->entry)
    return GH_ACTOR_MOTION_ARGUMENT;
  *chosen = 0;
  const gh_title_player_view *view = &s->enemy->entry.object.view;
  uint8_t *p = view->bytes;
  if (!p || view->size <= 0x17b9)
    return stop(s, 0x2631e8, GH_ACTOR_MOTION_BOUNDS);
  const float distance = number(word(p + 0x618));
  if (!isfinite(turn) || !isfinite(distance) || distance < 0)
    return stop(s, 0x2631e8, GH_ACTOR_MOTION_BOUNDS);
  gh_game_mt *random = &s->enemy->b.entry.init->random;
  if (s->selector_rear_pending)
    return recovery_00268068(s, p, random, 0, chosen);

  uint32_t target;
  if (!dependency_target(s->elf, s->elf_bytes, word(p + 0x564), 0x209, 0x71, 0x444140, 0x263450, &target))
    return stop(s, 0x263208, GH_ACTOR_MOTION_BOUNDS);
  uint8_t action = 0;
  switch (target) {
  case 0x263450:
    break;
  case 0x26325c:
  case 0x263214:
    if ((target == 0x263214 || !(word(p + 0x16d4) & 0x100000u)) && rear_strike(distance, turn))
      action = 0x44;
    break;
  case 0x2632b8:
  case 0x26334c: {
    const float timer = number(word(p + 0x16e4));
    if (!isfinite(timer))
      return stop(s, target, GH_ACTOR_MOTION_UNSUPPORTED);
    if (timer > 0 || ordered_abs(turn) <= number(0x3f060a92) || distance >= 25)
      break;
    if (target == 0x26334c && (word(p + 0x16d4) & 0x20000000u)) {
      if (distance < 12.25f) {
        put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
        action = 0x9e;
      }
    } else {
      gh_game_mt staged = *random;
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&staged, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      /* 27DD00 requires the native owner of the optional +740 attachment. */
      if (target == 0x2632b8 && !(draw & 3u) && word(p + 0x740))
        return stop(s, 0x27dd00, GH_ACTOR_MOTION_UNSUPPORTED);
      *random = staged;
      action = target == 0x26334c && !(draw & 3u) ? 0x2f : 0x44;
    }
    break;
  }
  default:
    return stop(s, 0x26320c, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  if (!action)
    return recovery_00268068(s, p, random, 0, chosen);
  enemy_decision(p, 0, action, 0);
  *chosen = 1;
  return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status r104_frontal_recovery_0024cec8(gh_enemy202_move *s,uint8_t *p)
{
    gh_game_init_state *init=s->enemy->b.entry.init;
    const float distance=number(word(p+0x618)),cooldown=number(word(p+0x1740));
    if(!isfinite(distance)||!isfinite(cooldown)||!isfinite(number(word(p+0x760))))
        return stop(s,0x24cec8,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_game_mt random=init->random;
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!(draw&3u)&&distance<25.0f&&!init->heat[0x10]){
        int chosen;
        const gh_actor_motion_status status=forced_recovery_00268068(s,p,&random,&chosen);
        if(status)return status;
        if(chosen){
            init->random=random;
            s->state1_phase=17;
            return GH_ACTOR_MOTION_OK;
        }
    }
    if(gh_game_mt_next_0030f348(&random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    init->random=random;
    s->state1_phase=(draw%12u==0&&distance<9.0f&&!init->heat[0x10]&&
        p[0x17bb]&&cooldown<=0)?27:26;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status triangle_zero_wait(gh_enemy202_move *s,uint8_t *p)
{
    gh_game_init_state *init=s->runtime.entry->b.init;
    if(s->state1_phase==23)return triangle_recovery_00274238(s,p);
    if(s->state1_phase==20){
        const float distance=number(word(p+0x618)),cooldown=number(word(p+0x1740));
        if(!isfinite(distance)||!isfinite(cooldown))
            return stop(s,0x24e340,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t draw;
        if(p[0x17bb]&&cooldown<=0&&half(p+0x568)){
            /* dep0250 takes the additional forced-choice draw at 24E3F8. */
            if(s->enemy&&gh_enemy203_is_r104_entry(&s->enemy->entry.request,s->enemy->entry.b.work->room)&&
               distance<25.0f&&!init->heat[0x10]){
                gh_game_mt random=init->random;
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw&1u){
                    int chosen;
                    const gh_actor_motion_status status=forced_recovery_00268068(s,p,&random,&chosen);
                    if(status)return status;
                    if(chosen){
                        init->random=random;
                        s->state1_phase=17;
                        return GH_ACTOR_MOTION_OK;
                    }
                }
                init->random=random;
            }
            if(gh_game_mt_next_0030f348(&init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(draw%12==0&&distance<9&&!init->heat[0x10]){
                s->state1_phase=23;
                return triangle_recovery_00274238(s,p);
            }
        }
        s->state1_phase=21;
    }
    if(s->state1_phase==21){
        const float distance=number(word(p+0x618)),cooldown=number(word(p+0x1740));
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw%12==0&&distance<9&&!init->heat[0x10]&&p[0x17bb]&&cooldown<=0){
            s->state1_phase=23;
            return triangle_recovery_00274238(s,p);
        }
        if(p[0x17b9]){
            if(gh_game_mt_next_0030f348(&init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->state1_phase=(draw&3u)?22:24;
        }else s->state1_phase=22;
    }
    if(s->state1_phase==24){
        int clear;
        gh_actor_motion_status status=triangle_rear_clear_00273c38(s,p,&clear);
        if(status)return status;
        if(clear){
            enemy_decision(p,0,10,1);
            s->state1_phase=17;
            return GH_ACTOR_MOTION_OK;
        }
        s->state1_phase=22;
    }
    int chosen;
    gh_actor_motion_status status=s->enemy?attack_choice_00262aa8(s,p,&chosen):
        devil_near_choice_00262aa8(s,p,0,&chosen);
    if(status)return status;
    s->state1_phase=chosen?17:14;
    return GH_ACTOR_MOTION_OK;
}

static int md2_rear_dispatch(const gh_enemy202_move *s)
{
 const uint8_t *steps=elf_span(s->elf,s->elf_bytes,0x43dfc8,8);
 const uint8_t *p = s->runtime.entry->object.view.bytes;
 const unsigned leaf =
     gh_enemy_switch_target(s->elf, s->elf_bytes, 0x43e2f0, 0x7f, word(p + 0x564) - 0x200u, 0);
 return steps && word(steps) == 0x24e6f4 && word(steps + 4) == 0x24eb58 && leaf == 0x24e75c;
}

static int registered_md2_square_input(const gh_enemy202_move *,const uint8_t *,int);

/* The original sample owns the Take until C1. 24DB6C sets step 2 only
 * after the angle test. The rear 43E318 leaf has no row-selection draw. */
static int arena_md2_hit_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
 const int continuation=s->state1_phase==6&&p[0x2f6]==3;
 const int rear_phase=s->state1_phase>=30&&s->state1_phase<=40;
 const int tail=s->state1_phase==17||s->state1_phase==18;
 const int rear=continuation||rear_phase||(tail&&s->reaction_resource_offset==0x9f0);
 if(!arena_md2_recovery_actor(s,p,rear?0x9f8:0x9e0)||
    invalid_registered_motion_witness(s)||s->runtime.motion->b.borrowed_resource_snapshot_known||
    s->runtime.hitareas!=&s->enemy->hitareas||p[0x17c3]||
    (s->state1_phase>=6&&s->pending_ai_pc!=0x24da80)||
    (!rear&&s->state1_phase<=10&&word(p+0x2f4)!=0x101u))return 0;
 const size_t row=continuation?0x9f0:s->reaction_resource_offset;
 if(rear){
    /* Once 24E980 has replaced the incoming motion, both the doubled
     * Square and the unamplified Triangle retain the same 9F0 C1. */
    const unsigned power=word(p+0x17b4);
    if(!md2_rear_dispatch(s)||row!=0x9f0||(power!=6&&power!=12)||
       word(p+0x17ac)!=half(p+0x54a)+power||
       (s->state1_phase>=30&&s->state1_phase<=32&&word(p+0x2f4)!=0x20101u)||
       ((continuation||s->state1_phase==33)&&word(p+0x2f4)!=0x30101u))return 0;
 }else{
    const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,0x43e0d8,4);
    if(!leaf||word(leaf)!=0x24dd3c||s->state1_phase>18)return 0;
    if(s->state1_phase<=6)return !row&&registered_md2_square_input(s,p,1);
    if(row!=0x9d0&&row!=0x9d8)return 0;
 }
 const uint16_t flags=rear?0x40:0;
 if(s->state1_phase==(rear?30:7)){
    const gh_actor_motion_call *call=&s->substate67_motion;
    if(!call->active)return !rear&&registered_md2_square_input(s,p,1);
    return recovery_call_has_row(s,row)&&call->next.model==s->runtime.motion->b.model&&
        call->next.work==s->runtime.entry->b.work&&call->next.resource_bytes==s->runtime.entry->resource.file_extent&&
        !call->start_frame_bits&&call->blend_frames==2&&call->flags==flags&&call->release_previous;
 }
 return completed_registered_motion_call(s,0,2,flags)&&bound_recovery_row(s,row);
}

/* Ordinary4B/SEQ100 and a positive-stun ADC both let player Give7 select
 * 0101. That selector shares24DA80/43E0D8 with Triangle. Authenticate the
 * committed Take and distinct issued receipts, not the player's next AI. */
static int registered_md2_square_input(const gh_enemy202_move *s,const uint8_t *p,int arena)
{
  if (!arena && s && s->enemy && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
      !invalid_registered_motion_witness(s) && s->damage.phase == 12 && s->damage.reacted && !p[0x2f6] &&
      gh_enemy_r102_md4_square_recoil(s->enemy, s->player))
    return 1;
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      (!arena && !registered_md2_stun_context_owner(s)) || invalid_registered_motion_witness(s) ||
      s->runtime.motion->b.borrowed_resource_snapshot_known || !positive_hp(p) ||
      half(p + 0x2f4) != 0x0101 || p[0x2f6] || p[0x2f7] || p[0x17c3])
    return 0;
  /* 20A4CC doubles the final six-point Square as well. The retained
  * Give, not an independent power list, determines the reaction. */
  if (gh_enemy_md2_heat_reaction(s->enemy, s->player))
    return 1;
  if (!arena && word(p + 0x17b4) == 5 && gh_enemy_heat_exhaustion_post(s->enemy, p, s->player))
    return 1;
  if (arena) {
    if(half(p+0x3ac)==0x900)return gh_enemy_r103_md2_amplified_square_move(s->enemy,s->player);
    if(half(p+0x3ac)||word(p+0x16d0)!=0x04200082u||word(p+0x16d4)!=0x08000000u||
       !isfinite(number(word(p+0x17cc)))||!(number(word(p+0x17cc))>0)||
       s->enemy->timers.held||s->enemy->timers.room_weapon_handle||s->enemy->timers.room_weapon_stage)return 0;
 }
 /* The interrupted 21A538 attack still owns C1 at 24C0F0. Only
  * the sampled early overlap of SEQ8000, 800 and 100 is amplified. */
 if(!arena&&half(p+0x3ac)==0x8900&&gh_enemy_r105_md2_amplified_square_move(s->enemy,s->player))return 1;
 const int amplified=(half(p+0x3ac)&0x100u)&&completed_registered_motion_call(s,0,10,0)&&
    bound_recovery_row(s,0xc5c);
 const int stunned=!(half(p+0x3ac)&0x100u)&&isfinite(number(word(p+0x17cc)))&&
    number(word(p+0x17cc))>0&&(word(p+0x16d0)&0x80u)&&
    completed_registered_motion_call(s,0,3,0)&&bound_recovery_row(s,0xadc);
 /* A fresh ordinary combo can re-enter0101 while the preceding front
  * clip9D0/9D8 is still bound; it does not recreate the stun ADC call. */
 const int repeated=!half(p+0x3ac)&&completed_registered_motion_call(s,0,2,0)&&
    (bound_recovery_row(s,0x9d0)||bound_recovery_row(s,0x9d8));
 if(!amplified&&!stunned&&!repeated)return 0;
 const gh_hitarea_object *body=&s->runtime.hitareas->units[0];const gh_title_player_view *source=NULL;
 gh_title_player_view *owner=NULL;const gh_title_player_view *player=s->player;
 if(!s->runtime.hitareas->created[0]||!body->bytes||body->size<0x64||body->fallback||body->group!=2||
    body->state!=s->runtime.entry->b.init||body->state->heat[0x10]||
    gh_hitarea_object_actor(body,&owner)||owner!=&s->runtime.entry->object.view||
    gh_hitarea_object_last_hit_actor(body,&source)||source!=player||!player||!player->bytes||player->size<0x15f8||
    player->original_vtable214!=0x41d220||word(player->bytes+0x214)!=0x41d220||half(player->bytes+0x2fe)!=0x100||
    word(player->bytes+0x5fc)||word(body->bytes+0x40)||word(body->bytes+0x60)!=3||half(body->bytes+0x46)!=7)return 0;
 const uint32_t power=word(body->bytes+0x4c),program=half(body->bytes+0x44);
 return (((power==3||power==4)&&program==100)||(power==6&&program==10))&&
    word(p+0x17b4)==power*(amplified?2u:1u)&&
    word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4);
}

static int registered_md2_square_front(const gh_enemy202_move *s,const uint8_t *p)
{
 if(s->enemy&&s->runtime.entry->request.object_kind==0x204)
    return word(p+0x2f4)==0x101u&&arena_md2_hit_reaction(s,p);
 return registered_md2_square_input(s,p,0);
}

/* The registered EM0A front leaf at43E0D8 uses the existing9D0/9D8
 * rows. Admit a new contact only after the original source-angle test; later
 * frames retain authority through the actually bound model/resource/row. */
/* At 24DB6C the incoming attack still owns C1. Validate the Take
 * without preselecting a direction. After the angle test only the
 * pending or issued 24E75C call can own a rear response. */
static int registered_md2_strong_contact(const gh_enemy202_move *s, const uint8_t *p)
{
  return s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.hitareas == &s->enemy->hitareas &&
         p == s->runtime.entry->object.view.bytes && word(p + 0x2f4) == 0x101 && word(p + 0x564) == 0x20a &&
         positive_hp(p) && s->damage.phase == 12 && s->damage.reacted && md2_rear_dispatch(s) &&
         gh_enemy_unarmed_skill_entry(s->enemy, s->player, s->damage.effect, 0x101);
}

static int registered_md2_rear_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const int tail = s->state1_phase == 17 || s->state1_phase == 18;
  if (!s->enemy || e != &s->enemy->entry || m != &s->enemy->motion.motion || p != e->object.view.bytes ||
      !positive_hp(p) || p[0x17c3] > 1 || word(p + 0x6ec) ||
      (!gh_enemy_paid_hit(p, 10) && !gh_enemy_paid_hit(p, 20)) ||
      !gh_actor_motion_registered_em0a_resource(&m->b) ||
      !gh_enemy_entry_model_has_registered_resource(m->b.model) || invalid_registered_motion_witness(s) ||
      !md2_rear_dispatch(s))
    return 0;
  const unsigned flags = 0x40u | (2u * p[0x17c3]);
  if (s->state1_phase >= 7 &&
      (s->pending_ai_pc != 0x24da80 || s->reaction_resource_offset != 0x9f0 || !same_wait_resource(s, e)))
    return 0;
  if (s->state1_phase == 30)
    return word(p + 0x2f4) == 0x20101 && gh_actor_motion_matches_pending_enemy_call(
                                             e, &s->substate67_motion, m, 0x9f0, 0x9f4, 0, 2, flags, 1);
  const unsigned state = s->state1_phase == 31 || s->state1_phase == 32 ? 0x20101 : 0x30101;
  return (tail || word(p + 0x2f4) == state) && gh_enemy_md2_issued_rear(s->enemy);
}

static int registered_em0a_front_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(!s->enemy||entry!=&s->enemy->entry||motion!=&s->enemy->motion.motion||
       !gh_enemy_entry_model_is_registered(&entry->initialize.model.model)||
       entry->object.view.bytes!=p||entry->request.object_kind!=0x202||
       entry->request.dependency_kind!=0x20a||word(p+0x564)!=0x20a||
       half(p+0x2f4)!=0x0101||p[0x2f6]>1||p[0x2f7]||p[0x17c3]>1||
       word(p+0x6ec)||s->enemy->timers.held||s->enemy->timers.room_weapon_handle||
       s->enemy->timers.room_weapon_stage)return 0;
    const gh_object_view *resource=&entry->resource;
    if(resource->kind!=0x202||!resource->bytes||!resource->file_extent_known||
       resource->file_extent<0x9e0||resource->file_extent>resource->size||
       motion->b.model!=&entry->initialize.model.model||motion->b.work!=entry->b.work||
       motion->b.resource!=resource->bytes||motion->b.resource_bytes!=resource->file_extent)return 0;
    const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,0x43e0d8,4);
    if(!leaf||word(leaf)!=0x24dd3c)return 0;
    if(entry->b.work&&entry->b.work->room==0x101&&word(p+0x17b4)==5&&positive_hp(p)&&
       word(p+0x17ac)==half(p+0x54a)+5u&&word(p+0x17ac)<=half(p+0x548)){
        if(!p[0x2f6])return s->damage.phase==12&&s->damage.reacted&&s->damage.effect==0x2a&&
            (gh_enemy_md2_activation_reaction(s->enemy,s->player)||
             (entry->request.appearance==6&&gh_enemy_heat_exhaustion_post(s->enemy,p,s->player)));
        return !half(p+0x3ac)&&completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&
            (bound_recovery_row(s,0x9d0)||bound_recovery_row(s,0x9d8));
    }
    /* 24DD3C consumes a committed front reaction regardless of the
     * attacker's next skill. After C1 the issued hurt pair owns both
     * mirrors. Never derive its side from the interrupted attack. */
    const int skill = !p[0x2f6] && s->damage.phase == 12 && s->damage.reacted &&
                      gh_enemy_unarmed_skill_entry(s->enemy, s->player, s->damage.effect, 0x101);
    if (p[0x2f6] && positive_hp(p) && gh_enemy_paid_hit(p, word(p + 0x17b4)) &&
        gh_actor_motion_registered_em0a_resource(&motion->b) &&
        completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) &&
        (bound_recovery_row(s, 0x9d0) || bound_recovery_row(s, 0x9d8)) && !half(p + 0x3ac) &&
        completed_interval_sample(motion, p, 0))
      return 1;
    /* 24E020 retains the mirror chosen by 259C08. The outgoing
     * flip owns the first Take, then the completed hurt call owns it. */
    if(!skill&&p[0x17c3]&&!gh_enemy_r102_md4_square_recoil(s->enemy,s->player)){
        if(!entry->b.work||!positive_hp(p)||word(p+0x17b4)!=12)return 0;
        const int north=entry->b.work->room==0x101&&entry->request.entry_number==20&&
            entry->b.init&&!entry->b.init->heat[0x10];
        const int street=entry->b.work->room==0x105&&entry->b.init&&!entry->b.init->heat[0x10]&&
            heat_category(s)==2&&word(p+0x17ac)==half(p+0x54a)+12u;
        if((!north&&entry->b.work->room!=0x105)||
           word(p+0x17ac)!=half(p+0x54a)+(north||street?12u:24u)||
           word(p+0x17ac)>half(p+0x548)||!gh_actor_motion_registered_em0a_resource(&motion->b)||
           !gh_enemy_entry_model_has_registered_resource(motion->b.model))return 0;
        /* 232FA0 preserves the mirror through the 8F0 windup.
         * The 8F8 interval at +41C precedes the 100 window. */
        const int wide=north&&!p[0x2f6]&&half(p+0x3ac)==0x800&&
            motion->motion.frames==51&&motion->sequence_time>=0&&motion->sequence_time<51&&
            completed_registered_motion_call(s,0,10,2)&&completed_interval_sample(motion,p,4)&&
            motion->motion.offset==word(resource->bytes+0x8f0)&&motion->sequence_offset==word(resource->bytes+0x8f8);
        /* 214298 and 2147D0 choose a side before 0101 replaces the
         * selector. Both pairs have empty SEQ tracks, with different blends. */
        const int step=street&&!p[0x2f6]&&!half(p+0x3ac)&&
            motion->sequence_time>=0&&motion->sequence_time<motion->motion.frames&&
            completed_interval_sample(motion,p,0)&&
            ((registered_em0a_locomotion_call(s,0x214298,2)&&motion->motion.frames==31)||
             (registered_em0a_locomotion_call(s,0x2147d0,2)&&
              motion->motion.frames==(bound_recovery_row(s,0x84c)?51:53)));
        const int flip=!north&&!street&&!p[0x2f6]&&half(p+0x3ac)==0x10&&completed_registered_motion_call(s,0,3,2)&&
            bound_recovery_row(s,0xb2c)&&gh_actor_motion_arena_md2_flip_sample(motion,p);
        const int recoil=!half(p+0x3ac)&&completed_registered_motion_call(s,0,2,2)&&
            (bound_recovery_row(s,0x9d0)||bound_recovery_row(s,0x9d8));
        /* A kick during recovery can replace 1500 with 0101 before
         * 21FC4C runs. Keep the issued melee pair through the SEQ10 edge. */
        const int melee=street&&!p[0x2f6]&&!(half(p+0x3ac)&~0x10u)&&
            completed_registered_motion_call(s,0,10,2)&&completed_md2_melee_sample(s,p);
        if(!wide&&!flip&&!step&&!recoil&&!melee)return 0;
    }
    if(!p[0x2f6]){
        const gh_title_player_view *source=NULL;
        if((!skill&&!gh_enemy_em0a_triangle_take(s->enemy,p)&&!registered_md2_square_front(s,p))||
           gh_hitarea_object_last_hit_actor(&s->enemy->hitareas.units[0],&source)||source!=s->player)return 0;
        float own[3],from[3],angle;uint32_t pc=0;
        return position(&entry->object.view,own)&&position(source,from)&&
           !gh_player_target_angle_002da038(s->elf,s->elf_bytes,own,from,
              number(word(p+0x104)),number(0x40490fdb),&angle,&pc)&&
           isfinite(angle)&&ordered_abs(angle)<=2.3561945f;
    }
    if(!motion->bound||!motion->complete||!motion->sequence_valid||
       motion->motion.bytes!=resource->bytes||motion->motion.size!=resource->file_extent)return 0;
    return (motion->motion.offset==word(resource->bytes+0x9d0)&&motion->sequence_offset==word(resource->bytes+0x9d4))||
           (motion->motion.offset==word(resource->bytes+0x9d8)&&motion->sequence_offset==word(resource->bytes+0x9dc));
}

/* EM04 owns both twins' front and stun clips. Check the issued MD and
 * EMS generation independently of the selector 270C78 may have replaced. */
static int registered_boss_reaction_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    return entry&&entry->b.work&&registered_arena_boss_owner(s,p)&&
        word(p+0x564)==0x214u+entry->request.entry_number&&
        !p[0x2f7]&&p[0x17c3]<=1&&!word(p+0x6ec)&&
        !motion->b.borrowed_resource_snapshot_known&&!invalid_registered_motion_witness(s)&&
        motion->b.model->motion_owner==motion&&motion->b.resource_bytes==entry->resource.file_extent;
}

static int registered_boss_stun_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return positive_hp(p)&&registered_boss_reaction_owner(s,p);
}

static int registered_boss_front_stun_motion(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!registered_boss_reaction_owner(s,p)||!completed_registered_motion_call(s,0,2,p[0x17c3]?2:0))return 0;
    const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,0x43e100+4u*s->runtime.entry->request.entry_number,4);
    if(!leaf||word(leaf)!=0x24dd10)return 0;
    /* 24DD10 selects 1248/124C on an odd draw, else 1250/1254. */
    return bound_recovery_row(s,0x1248)||bound_recovery_row(s,0x1250);
}

/* 24DA80 still owns this call after270C78 selects010F. Authenticate the
 * completed own-MD2 front invocation rather than that mutable selector. */
static int registered_md2_front_stun_motion(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||s->pending_ai_pc!=0x24da80||s->state1_phase<11||p[0x2f7]||p[0x17c3]>1||
       s->runtime.entry!=&s->enemy->entry||s->runtime.entry->object.view.bytes!=p||
       s->runtime.motion!=&s->enemy->motion.motion)return 0;
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_actor_motion_bindings *b=&motion->b;
    const gh_actor_motion_invocation *call=&motion->original_call;
    /* 24DA80 also binds 9D0/9D8 on the R104 EM03. A paid Give19 can
     * fill the stun gauge. Keep 24E330's wait countdown on the last
     * frame even when 270C78 has just selected the next action. */
    const int em03 = gh_actor_motion_r104_wall_call(motion, 2) && word(p + 0x17b4) == 10 &&
                     word(p + 0x17ac) == half(p + 0x54a) + 10u && word(p + 0x17ac) <= half(p + 0x548) &&
                     (word(p + 0x2f4) == 0x10101u || word(p + 0x2f4) == 0xf01u);
    if(b->model!=&s->runtime.entry->initialize.model.model||b->model->motion_owner!=motion||
       b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
       b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||
       (!em03&&!gh_actor_motion_registered_em0a_resource(b)&&!arena_md2_recovery_actor(s,p,0x9e0))||!motion->complete||
       motion->motion.size!=b->resource_bytes||!call->complete||!call->release_previous||
       call->model!=b->model||call->work!=b->work||call->resource!=b->resource||
       call->resource_bytes!=b->resource_bytes||call->motion_offset!=motion->motion.offset||
       call->candidate_offset!=motion->sequence_offset||call->start_frame_bits||motion->start_frame_bits||
       call->blend_frames!=2||motion->blend_frames!=2||call->flags!=2u*p[0x17c3]||motion->flags!=call->flags)return 0;
    return bound_recovery_row(s,0x9d0)||bound_recovery_row(s,0x9d8);
}

/* Matched2580B8's20A leaves use ADC/AE0 and828/82C. Authenticate the
 * same issued own-MD2, independently of placement and room. */
static int registered_md2_stun_resource(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->enemy&&s->runtime.entry==&s->enemy->entry&&
        s->runtime.motion==&s->enemy->motion.motion&&s->runtime.entry->object.view.bytes==p&&
        registered_md2_stun_context_owner(s)&&positive_hp(p)&&
        (!p[0x17c3]||(p[0x17c3]==1&&gate_md2_recovery(s,p)))&&
        !word(p+0x6ec)&&!s->enemy->timers.held&&!s->enemy->timers.room_weapon_handle&&
        !s->enemy->timers.room_weapon_stage;
}

static int r102_gate_rear_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    if(!s->enemy||entry!=&s->enemy->entry||!entry->b.work||
       !r102_gate_em0a(entry->b.work,p)||half(p+0x2f4)!=0x0101||p[0x2f7])return 0;
    const gh_actor_motion *motion=s->runtime.motion;
    if(motion!=&s->enemy->motion.motion||motion->b.model!=&entry->initialize.model.model||
       !gh_enemy_entry_model_is_registered(motion->b.model))return 0;
    if(!p[0x2f6]||p[0x2f6]==2){
        const gh_title_player_view *source=NULL;
        return !gh_hitarea_object_last_hit_actor(&s->enemy->hitareas.units[0],&source)&&
            gh_enemy_r102_om338_take(s->enemy,source);
    }
    /* The four-frame Give can expire before the rear clip finishes. */
    const gh_object_view *resource=&entry->resource;
    return p[0x2f6]==3&&resource->bytes&&resource->file_extent_known&&
        resource->file_extent>=0x9f8&&resource->file_extent<=resource->size&&
        motion->b.resource==resource->bytes&&motion->b.resource_bytes==resource->file_extent&&
        motion->bound&&motion->complete&&motion->sequence_valid&&
        motion->motion.bytes==resource->bytes&&motion->motion.offset==word(resource->bytes+0x9f0)&&
        motion->sequence_offset==word(resource->bytes+0x9f4);
}

/* The 24D0F0 Square and 24DA80 Triangle rear reactions use distinct clips
 * and wait draws, followed by the same stun, attack-choice and root steps. */
static int registered_twin_square_rear(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_arena_boss_owner(s,p)&&positive_hp(p)&&word(p+0x17b4)==6&&
        word(p+0x17ac)==half(p+0x54a)+6u&&word(p+0x17ac)<=half(p+0x548)&&
        !word(p+0x6ec)&&p[0x17c3]<=1;
}

static int em56_short_rear_reaction(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || p != s->enemy->entry.object.view.bytes ||
      s->pending_ai_pc != 0x24c3c8 || !gh_r406_ranged_binding(&s->runtime.motion->b) ||
      s->runtime.entry->b.work->room != 0x806 || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || p[0x17c3] > 1 ||
      (word(p + 0x17b4) != 3 && word(p + 0x17b4) != 4) ||
      word(p + 0x17ac) != half(p + 0x54a) + word(p + 0x17b4) || word(p + 0x17ac) > half(p + 0x548))
    return 0;
  if (gh_em56_short_rear_call(s->runtime.motion))
    return 1;
  if (half(p + 0x2f4) != 1 || p[0x2f7] || p[0x2f6] > 2)
    return 0;
  if (s->state1_phase == 31 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, 0x2bec, 0x2bf0, word(p + 0x608), 2,
                                                      0x40u | 2u * p[0x17c3], 1);
  return gh_late_square_call(s->runtime.motion);
}
static gh_actor_motion_status advance_short_rear_reaction(gh_enemy202_move *s,uint8_t *p,int gate_rear)
{
    enum { PREPARE=30, BIND, VOICE, RECOVERY_CUE, DELAY, STEP_EFFECT, SAMPLE,
        CHOOSE, RESISTANCE, WAIT, ATTACK, ROTATE, TRANSLATE, RECOVERY_DECIDE, OPEN_VOICE, OPEN_OFFSET };
    gh_enemy_entry *owner = s->runtime.entry;
    gh_actor_motion *motion = s->runtime.motion;
    gh_game_init_state *init = owner->b.init;
    gh_title_player_view *actor = &owner->object.view;
    if (!s->enemy && !registered_devil_square_rear(s, p))
      return stop(s, 0x24d0f0, GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    const int triangle=s->pending_ai_pc==0x24da80;
    const int r104=gh_enemy203_is_r104_entry(&owner->request,owner->b.work->room);
    /* Both twins select 24D394 on rear Square. Keep 24D3B8's draw
     * and starting offset even though Triangle shares the 1268 clip. */
    const int twin_square=!triangle&&r103_arena_boss(owner);
    if(twin_square&&!registered_twin_square_rear(s,p))
        return stop(s,0x24d394,GH_ACTOR_MOTION_UNSUPPORTED);
    const int em56_rear=em56_short_rear_reaction(s,p);
    const size_t row_offset=em56_rear?0x2becu:(r104||gate_rear)?0x9f0u:(triangle||twin_square)?0x1268u:0x540u;
    if(s->state1_phase==PREPARE){
        const gh_object_view *resource=&owner->resource;
        const uint32_t dependency=word(p+0x564);
        const uint32_t selection=triangle?0x43e2f0+(dependency-0x200)*4u:r104?0x43dec0:0x43dd80+(dependency-0x200)*4u;
        /* The 0202 Square leaf 24D14C loads the same 540/544 pair as 24D12C. */
        const uint32_t entry=registered_devil_square_rear(s,p)?0x24d374:gate_rear?0x24e75c:triangle?(r104?0x24e76c:0x24e938):
            twin_square?0x24d394:em56_rear?0x24d13c:r104?0x24d16c:(dependency==0x202||dependency==0x203)?0x24d14c:0x24d12c;
        const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,selection,4);
        if(!leaf||word(leaf)!=entry||word(p+0x6ec)||
            !resource->bytes||!resource->file_extent_known||resource->file_extent<row_offset+8||
            resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!triangle&&!r104){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x608,(draw&3u)?0x41200000u:0);
        }
        s->state1_phase=r104?OPEN_VOICE:BIND;
    }
    if(s->state1_phase==OPEN_VOICE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)(half(p+0x424)+0x23u)};
        uint32_t handle;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->state1_phase=triangle?BIND:OPEN_OFFSET;
    }
    if(s->state1_phase==OPEN_OFFSET){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x608,(draw&3u)?0x41200000u:0);
        s->state1_phase=BIND;
    }
    if(s->state1_phase==BIND){
        const uint8_t *row=(*owner).resource.bytes+row_offset;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            /* Both 24D3FC and 24E980 pass t1=0 to release the previous SEQ. */
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(row),word(row+4),triangle?0:word(p+0x608),2,
                p[0x17c3]?0x42:0x40,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->state1_phase=VOICE;
    }
    if(s->state1_phase==VOICE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)half(p+0x424)};
        uint32_t handle;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->state1_phase=DELAY;
        if((int32_t)word(p+0x5b4)>=200){
            put(p+0x5b4,0);
            put(p+0x17cc,0x43160000u);
            s->state1_phase=RECOVERY_CUE;
        }
    }
    if(s->state1_phase==RECOVERY_CUE){
        const gh_motion_sound_request request={.model=motion->b.model,.actor=actor,
            .bank=0,.program=0x8c};
        uint32_t handle;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        p[0x621]=0;
        s->state1_phase=DELAY;
    }
    if(s->state1_phase==DELAY){
        const unsigned heat=heat_category(s);
        if(heat<1||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_game_mt next=init->random;
        uint32_t delay,jitter;
        if(gh_game_mt_next_0030f348(&next,&delay))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        unsigned wait=delay%45u+60u-15u*(heat>4?3:heat-1);
        if(triangle&&heat<=2){
            uint32_t short_wait;
            if(gh_game_mt_next_0030f348(&next,&short_wait))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(short_wait%(heat==1?8u:6u)==0)wait=15;
        }
        if(gh_game_mt_next_0030f348(&next,&jitter))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const float yaw=number(word(p+0x104));
        fenv_t env;
        if(!isfinite(yaw)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x24d4fc,GH_ACTOR_MOTION_UNSUPPORTED);
        float turned=add(yaw,mul(number(gh_frame_jitter_bits_0031d020_word(jitter)),number(0x3f060a92)));
        if(fesetenv(&env)||gh_id_angle_reference_001f7d48(turned,&turned))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        init->random=next;
        put(p+0x104,bits(turned));
        put(p+0x5f4,wait);
        put(p+0x600,0x41200000u);
        put(p+0x604,0x40000000u);
        p[0x2f6]=3;
        s->state1_phase=triangle?SAMPLE:STEP_EFFECT;
    }
    const float rate=number(word(p+0x5a8));
    if(!isfinite(rate))return stop(s,0x24d550,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->state1_phase==STEP_EFFECT){
        const float active=number(word(p+0x608));
        if(!isfinite(active))return stop(s,0x24d550,GH_ACTOR_MOTION_UNSUPPORTED);
        if(active>0){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24d55c,GH_ACTOR_MOTION_CALLEE);
            const float remaining=sub(active,rate);
            if(fesetenv(&env))return stop(s,0x24d55c,GH_ACTOR_MOTION_CALLEE);
            put(p+0x16d0,word(p+0x16d0)|0x00800000u);
            put(p+0x608,bits(remaining));
        }
        s->state1_phase=SAMPLE;
    }
    if(s->state1_phase==SAMPLE){
        int ended;
        if(!s->runtime.bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *s->runtime.bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended&&number(word(p+0x17cc))>0){
            enemy_decision(p,1,0x0f,0);
            s->state1_phase=RESISTANCE;
        }else s->state1_phase=ended?CHOOSE:RESISTANCE;
        if(triangle&&s->state1_phase==RESISTANCE&&p[0x2f7])s->state1_phase=17;
    }
    if(s->state1_phase==CHOOSE){
        const gh_actor_motion_status status=s->enemy?choose_after_substate_002705d8(s,p):
            choose_devil_002705d8(s,p);
        if(status)return status;
        s->state1_phase=RESISTANCE;
    }
    if(s->state1_phase==RESISTANCE){
        if(!p[0x2f7]&&number(word(p+0x17cc))>0){
            const float timer=number(word(p+0x600));
            fenv_t env;
            if(!isfinite(timer)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x24d604,GH_ACTOR_MOTION_UNSUPPORTED);
            const float remaining=sub(timer,rate);
            if(fesetenv(&env))return stop(s,0x24d604,GH_ACTOR_MOTION_CALLEE);
            put(p+0x600,bits(remaining));
            if(remaining<=0)enemy_decision(p,1,0x0f,0);
        }
        s->state1_phase=WAIT;
    }
    if(s->state1_phase==WAIT){
        const unsigned wait=(half(p+0x3ac)&0x10)?0:word(p+0x5f4);
        if(wait)put(p+0x5f4,wait-1);
        else put(p+0x5f4,0);
        s->state1_phase=ROTATE;
        if(!wait&&!(number(word(p+0x17cc))>0)){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(draw%12u==0&&number(word(p+0x618))<9&&!init->heat[0x10]&&p[0x17bb]&&
                number(word(p+0x1740))<=0){
                s->state1_phase=RECOVERY_DECIDE;
            }else s->state1_phase=ATTACK;
        }
    }
    if(s->state1_phase==RECOVERY_DECIDE)return triangle_recovery_00274238(s,p);
    if(s->state1_phase==ATTACK){
        int chosen;
        const gh_actor_motion_status status=s->enemy?attack_choice_00262aa8(s,p,&chosen):
            devil_near_choice_00262aa8(s,p,0,&chosen);
        if(status)return status;
        s->state1_phase=chosen?17:ROTATE;
    }
    if(s->state1_phase==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,owner->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=TRANSLATE;
    }
    if(s->state1_phase==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,owner->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        const float timer=number(word(p+0x604));
        if(timer>0&&!init->heat[0x10]){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24d770,GH_ACTOR_MOTION_CALLEE);
            const float remaining=sub(timer,rate);
            if(fesetenv(&env))return stop(s,0x24d770,GH_ACTOR_MOTION_CALLEE);
            put(p+0x604,bits(remaining));
        }
        s->state1_phase=17;
    }
    return GH_ACTOR_MOTION_OK;
}

/* The delayed EM04s keep their acquired MD0 after TXE0 selects 227.
 * C1 invalidates the interrupted receipt before releasing its effects.
 * Authenticate the fresh Take, pending replacement and issued rear clip
 * separately. A later frame need not retain the previous Move object. */
static int reinforcement_triangle_rear_owner(gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_actor_motion_call *c=&s->substate67_motion;
 if(!registered_balcony_unarmed(s,p)||invalid_registered_motion_witness(s)||
    !positive_hp(p)||word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a)+12u||
    word(p+0x17ac)>half(p+0x548)||p[0x17c3]>1||word(p+0x16d0)!=0x04200002u||
    word(p+0x16d4)!=0x08000000u||p[0x17b8]!=2||p[0x17b9]!=2||p[0x17ba]!=2||
    p[0x17bb]!=1||p[0x17bc]!=2||p[0x17bd]!=2||
    !isfinite(number(word(p+0x17cc)))||number(word(p+0x17cc))>0||
    !same_wait_resource(s,e)||e->resource.file_extent<0x548)return 0;
 const unsigned flags=0x40u|2u*p[0x17c3];
 if(s->state1_phase==30){
  if(word(p+0x2f4)!=0x20101u)return 0;
  if(c->active)return s->wait_resource.owner&&s->reaction_resource_offset==0x540&&
    gh_actor_motion_matches_pending_enemy_call(e,c,m,0x540,0x544,0,2,flags,1);
  if(!gh_enemy_balcony_strike_post(s->enemy,s->player))return 0;
  /* The cooldown at 20A178 can clear SEQ100 after sampling. */
  const int short_attack=half(p+0x3ac)==0x840&&bound_recovery_row(s,0x144)&&
    completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
    (completed_interval_sample(m,p,5)||(half(p+0x17ca)==10&&completed_interval_with_mask(m,p,5,0x100)));
  const int flourish=m->motion.frames==176&&gh_enemy_em27_ordinary_sweep_flags(half(p+0x3ac))&&
    e->resource.file_extent>=0x6c4&&
    m->motion.offset==word(e->resource.bytes+0x6b8)&&m->sequence_offset==word(e->resource.bytes+0x6c0)&&
    completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&completed_interval_sample(m,p,6);
  const int recoil=(half(p+0x3ac)==0||half(p+0x3ac)==0x10)&&
    (((bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8))&&
      completed_registered_motion_call(s,0,2,2u*p[0x17c3]))||
     (bound_recovery_row(s,0x540)&&completed_registered_motion_call(s,0,2,flags)))&&
    completed_interval_sample(m,p,1);
  if(!short_attack&&!flourish&&!recoil)return 0;
 }else if(!registered_em27_triangle_rear_call(s,p))return 0;
 s->reaction_resource_offset=0x540;s->wait_resource=e->resource.source;
 return 1;
}

/* 24E9BC's critical deferred-MD0 caller owns540, not the unrelated
 * 25BCC0/530 counter. The live Take can expire once this C1 is issued. */
static int reinforcement_critical_rear_stun(gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_entry *e=s->runtime.entry;
 if(!registered_balcony_unarmed(s,p)||invalid_registered_motion_witness(s)||
    !registered_own_motion_resource(s)||!same_wait_resource(s,e)||!positive_hp(p)||
    word(p+0x17b4)!=24||word(p+0x17ac)!=half(p+0x54a)+24u||
    word(p+0x17ac)>half(p+0x548)||p[0x622]||p[0x17c3]>1||p[0x621]>1||
    half(p+0x2f4)!=0x101||(p[0x2f6]!=2&&p[0x2f6]!=3)||p[0x2f7]||
    (word(p+0x16d0)&~0x80u)!=0x04200002u||word(p+0x16d4)!=0x08000000u||
    p[0x17b8]!=2||p[0x17b9]!=2||p[0x17ba]!=2||p[0x17bb]!=1||p[0x17bc]!=2||p[0x17bd]!=2||
    !isfinite(number(word(p+0x17cc)))||number(word(p+0x17cc))>150||
    ((word(p+0x16d0)&0x80u)&&!(number(word(p+0x17cc))>0))||
    !registered_em27_triangle_rear_call(s,p)||
    s->runtime.motion->flags!=(0x40u|2u*p[0x17c3])||
    (p[0x2f6]==2&&half(p+0x3ac)!=0x940)||
    (s->recovery.phase&&(!s->wait_resource.owner||word(p+0x5b4)||word(p+0x17cc)!=0x43160000u)))return 0;
 s->reaction_resource_offset=0x540;s->wait_resource=e->resource.source;
 return 1;
}

#include "game_actor_motion_r700_em0d_hurt.h"
static gh_actor_motion_status advance_triangle_rear_0024e95c(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *owner=runtime->entry;
    gh_game_init_state *init=owner->b.init;
    gh_actor_motion *motion=runtime->motion;
    uint32_t pc=0;
    const int devil=registered_devil_reaction_owner(s,p)&&
        !p[0x1650]&&!word(p+0x16c4)&&positive_hp(p)&&!p[0x2f7]&&
        half(p+0x2f4)==0x0101&&(p[0x2f6]==2||p[0x2f6]==3);
    if(!s->enemy&&!devil)return stop(s,0x24e95c,GH_ACTOR_MOTION_UNSUPPORTED);
    const int native_rear=r700_native_rear_take_owner(s,p);
    const int critical_domain=s->enemy&&owner->request.object_kind==0x204&&
        owner->request.dependency_kind==0x200&&owner->request.dependency_flags==1&&
        owner->request.appearance==10&&word(p+0x17b4)==24&&
        (s->state1_phase>=31||p[0x2f6]==3);
    int critical_rear=critical_domain&&reinforcement_critical_rear_stun(s,p);
    if(critical_domain&&!critical_rear)return stop(s,0x24da80,GH_ACTOR_MOTION_UNSUPPORTED);
    /* Normal12 still authenticates its separate fresh/pending/bound call.
     * Critical24 uses the issued540 receipt before and after26F120. */
    if(s->enemy&&owner->request.object_kind==0x204&&owner->request.dependency_kind==0x200&&
       owner->request.dependency_flags==1&&owner->request.appearance==10&&
       owner->request.entry_number>=8&&owner->request.entry_number<=9&&
       ((word(p+0x17b4)!=24&&word(p+0x17b4)!=5)||
        (!critical_rear&&s->reaction_resource_offset==0x540&&s->wait_resource.owner))&&
       !reinforcement_triangle_rear_owner(s,p))
        return stop(s,0x24da80,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->state1_phase==30){
        if(devil){
            /* The original dependency0220 rear table selects 24E918/row540. */
            const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,0x43e370,4);
            if(!leaf||word(leaf)!=0x24e918)return stop(s,0x24e918,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            /* EM03 uses the live EM02 motion directory after the TXE exchange. */
            const gh_object_view *resource=&owner->resource;
            size_t offset=native_rear?0x236cu:0x540u;
            if(native_rear||owner->request.dependency_kind==0x20f||
               gh_r103_md0_strong_paid(&motion->b))s->reaction_resource_offset=offset;
            if(gh_r700_em0d_hurt_paid(&motion->b)){offset=gh_r700_em24_recovery_binding(&motion->b)?0x16a8u:0x9f0u;s->reaction_resource_offset=offset;}
            if (r103_arena_em0a(owner) ||
                (s->reaction_resource_offset == 0x9f0 &&
                 gh_actor_motion_registered_em0a_resource(&motion->b) && same_wait_resource(s, owner))) {
              if (!md2_rear_dispatch(s))
                return stop(s, 0x24e75c, GH_ACTOR_MOTION_UNSUPPORTED);
              offset = 0x9f0;
              s->reaction_resource_offset = offset;
            }
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+8||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x24e95c,GH_ACTOR_MOTION_BOUNDS);
            const uint8_t *row=resource->bytes+offset;
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                /* 24E974 raw t1=0; the C flag has the inverse meaning. */
                motion,&motion->b,word(row),word(row+4),0,2,0x40u|(p[0x17c3]?2u:0u),1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->state1_phase=31;
        /* In an uninterrupted call the new C1 first exists here. */
        if(s->enemy&&owner->request.object_kind==0x204&&owner->request.dependency_kind==0x200&&
           owner->request.dependency_flags==1&&owner->request.appearance==10&&word(p+0x17b4)==24){
            critical_rear=reinforcement_critical_rear_stun(s,p);
            if(!critical_rear)return stop(s,0x24da80,GH_ACTOR_MOTION_UNSUPPORTED);
        }
    }
    if(s->state1_phase==31){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=&owner->object.view,
            .bank=1,.program=(int16_t)half(p+0x424)};
        uint32_t handle;
        const int em0d_voice=gh_r700_em0d_hurt_paid(&motion->b);
        const gh_enemy202_move *previous=owner->reaction_move;
        if(em0d_voice)s->runtime.entry->reaction_move=s;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(em0d_voice)s->runtime.entry->reaction_move=previous;
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->state1_phase=32;
    }
    if(s->state1_phase==32){
        if(critical_rear||native_rear||gh_r700_em0d_hurt_paid(&motion->b)){
            int triggered;
            const int em0d_voice=gh_r700_em0d_hurt_paid(&motion->b);
            const gh_enemy202_move *previous=owner->reaction_move;
            if(em0d_voice)s->runtime.entry->reaction_move=s;
            const gh_actor_motion_status status=gh_enemy_recovery_0026f120(&s->recovery,
                &owner->object.view,motion->b.model,motion->b.sound,motion->b.sound_context,
                &init->random,&triggered,&pc);
            if(em0d_voice)s->runtime.entry->reaction_move=previous;
            if(status)return stop(s,pc?pc:0x26f120,status);
        }else if((int32_t)word(p+0x5b4)>199)return stop(s,0x26f120,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned rank=heat_category(s);
        if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t delay,short_wait,yaw_draw;
        gh_game_mt next=init->random;
        if(gh_game_mt_next_0030f348(&next,&delay)||gh_game_mt_next_0030f348(&next,&short_wait)||
           gh_game_mt_next_0030f348(&next,&yaw_draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned divisor=rank==1?8u:rank==2?6u:4u;
        const unsigned wait=short_wait%divisor?delay%45u+60u-15u*(rank>4?3u:rank-1u):15u;
        fenv_t env;
        const float yaw=number(word(p+0x104));
        if(!isfinite(yaw)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x24eb08,GH_ACTOR_MOTION_UNSUPPORTED);
        const float jitter=number(gh_frame_jitter_bits_0031d020_word(yaw_draw));
        float turned=add(yaw,mul(jitter,0.5235988f));
        if(fesetenv(&env)||gh_id_angle_reference_001f7d48(turned,&turned))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        init->random=next;
        put(p+0x5f4,wait);
        put(p+0x604,0x40000000);
        put(p+0x600,0x41200000);
        put(p+0x104,bits(turned));
        p[0x2f6]=3;
        s->state1_phase=33;
    }
    if(s->state1_phase==33){
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state1_phase=ended?34:35;
    }
    if(s->state1_phase==34){
        if(number(word(p+0x17cc))>0){
            if(!critical_rear&&!native_rear)return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 270C78's265/279 special cases do not apply to227. */
            enemy_decision(p,1,0x0f,0);
        }else{
            const gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):choose_after_substate_002705d8(s,p);
            if(status)return status;
        }
        s->state1_phase=35;
    }
    if(s->state1_phase==35){
        if(p[0x2f7]){s->state1_phase=17;return GH_ACTOR_MOTION_OK;}
        const float resistance=number(word(p+0x17cc));
        if(!isfinite(resistance))return stop(s,0x24ebd0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(resistance>0){
            if(!critical_rear&&!native_rear)return stop(s,0x24ebd0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));
            fenv_t env;
            if(!isfinite(timer)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x24ebd8,GH_ACTOR_MOTION_UNSUPPORTED);
            const float remaining=sub(timer,rate);
            if(fesetenv(&env))return stop(s,0x24ebd8,GH_ACTOR_MOTION_CALLEE);
            put(p+0x600,bits(remaining));
            if(remaining<=0)enemy_decision(p,1,0x0f,0);
        }
        const uint32_t wait=(half(p+0x3ac)&0x10u)?0:word(p+0x5f4);
        if(wait){
            put(p+0x5f4,wait-1);
            s->state1_phase=38;
        }else if(resistance>0){
            /* 24EC54 does not draw an attack while26F1D8 is positive. */
            put(p+0x5f4,0);s->state1_phase=38;
        }else{
            const float distance=number(word(p+0x618)),cooldown=number(word(p+0x1740));
            uint32_t draw;
            if(!isfinite(distance)||!isfinite(cooldown))return stop(s,0x24ec60,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_game_mt_next_0030f348(&init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f4,0);
            s->state1_phase=draw%12u==0&&distance<9&&!init->heat[0x10]&&p[0x17bb]&&cooldown<=0?36:37;
        }
    }
    if(s->state1_phase==36){
        const gh_actor_motion_status status=triangle_recovery_00274238(s,p);
        if(status)return status;
        s->state1_phase=17;
        return GH_ACTOR_MOTION_OK;
    }
    if(s->state1_phase==37){
        int chosen;
        const gh_actor_motion_status status=devil?devil_near_choice_00262aa8(s,p,0,&chosen):
            attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->state1_phase=chosen?17:38;
    }
    if(s->state1_phase==38){
        if(gh_player_root_rotation_0014f9f0(&owner->object.view,owner->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=39;
    }
    if(s->state1_phase==39){
        if(gh_player_root_translation_0014f928(&owner->object.view,owner->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=40;
    }
    if(s->state1_phase==40){
        const float timer=number(word(p+0x604)),rate=number(word(p+0x5a8));
        if(!isfinite(timer)||!isfinite(rate))return stop(s,0x24ed38,GH_ACTOR_MOTION_UNSUPPORTED);
        if(timer>0&&!init->heat[0x10]){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24ed38,GH_ACTOR_MOTION_CALLEE);
            const float remaining=sub(timer,rate);
            if(fesetenv(&env)||!isfinite(remaining))return stop(s,0x24ed38,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x604,bits(remaining));
        }
        s->state1_phase=17;
    }
    return GH_ACTOR_MOTION_OK;
}

static int registered_released_triangle_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->enemy&&registered_released_formation_owner(s,p)&&positive_hp(p)&&
        p[0x2f4]==1&&p[0x2f5]==1&&p[0x2f6]<=1&&!p[0x2f7]&&word(p+0x17b4)==12;
}

/* Registered EM00/EM03 retain the same original hurt lifecycle. Their
 * dependency selects the actual resource rows below, independently of room.
 * Retained power survives the per-frame Take ledger clear. */
#include "game_actor_motion_r201_small_hurt.h"
static int r205_registered_small_hurt(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !registered_motion(&s->runtime) ||
      invalid_registered_motion_witness(s) || !gh_r205_carrier_small_paid(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_r205_carrier_small_bound(m))
    return 1;
 if(!p[0x2f6]&&s->state1_phase<=7&&gh_r205_carrier_amplified_receipt(&m->b)&&gh_r205_carrier_combat_sample(m))return 1;
  const unsigned base = s->runtime.entry->request.entry_number ? 0x2d0u : 0x774u,
                 row = (unsigned)s->reaction_resource_offset;
  if (s->state1_phase == 7 && s->substate67_motion.active && !s->substate67_motion.complete &&
      (row == base || row == base + 8))
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + 4, 0, 2, 0, 1);
  if (p[0x2f6] || s->state1_phase > 7)
    return 0;
  return (completed_registered_motion_call(s, 0, 10, 0) &&
          (bound_recovery_row(s, 0x98) || bound_recovery_row(s, 0xb0) || bound_recovery_row(s, 0x648) ||
           bound_recovery_row(s, 0x650) || bound_recovery_row(s, 0x3e4) || bound_recovery_row(s, 0x3c4) ||
           bound_recovery_row(s, 0x3cc) || bound_recovery_row(s, 0x3d4) || bound_recovery_row(s, 0x3dc) ||
           bound_recovery_row(s, 0x3ec))) ||
         (completed_registered_motion_call(s, 0, 0, 0) && bound_recovery_row(s, 0x98));
}
int gh_enemy_r205_carrier_small_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || s->runtime.entry != e || s->runtime.motion != m->motion_owner ||
      s->pending_ai_pc != 0x24c3c8 || !gh_r205_carrier_small_bound(m->motion_owner) || q->model != m ||
      q->actor != &e->object.view || q->other_actor || q->part || q->argument7 || q->argument8 ||
      q->sequence_owner || q->sequence_record_index || q->sequence_surface ||
      memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  if (s->state1_phase == 8)
    return q == &s->reaction_sound && q->bank == 1 && !q->program && !half(m->root.bytes + 0x424);
  return (s->state1_phase == 9 || s->state1_phase == 10) && s->recovery.phase == 1 &&
         q == &s->recovery.sound && !q->bank && q->program == 0x8c;
}

static int r201_registered_small_hurt(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !registered_motion(&s->runtime) ||
      invalid_registered_motion_witness(s) || !gh_r201_small_hurt_resource(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_r201_small_hurt_bound(m))
    return 1;
  const unsigned base = word(p + 0x564) == 0x200 ? 0x2d0u : 0x774u,
                 row = (unsigned)s->reaction_resource_offset;
  if (s->state1_phase == 7 && s->substate67_motion.active && !s->substate67_motion.complete &&
      (row == base || row == base + 8))
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + 4, 0, 2, 0, 1);
  if (p[0x2f6] || s->state1_phase > 7)
    return 0;
  if (gh_r201_guard_attack_row(m))
    return 1;
  return (completed_registered_motion_call(s, 0, 10, 0) &&
          (bound_recovery_row(s, 0x98) || bound_recovery_row(s, 0x650) || bound_recovery_row(s, 0x3c4) ||
           bound_recovery_row(s, 0x3cc) || bound_recovery_row(s, 0x3d4) || bound_recovery_row(s, 0x3dc) ||
           bound_recovery_row(s, 0x3ec))) ||
         (completed_registered_motion_call(s, 0, 0, 0) && bound_recovery_row(s, 0x98));
}
int gh_enemy_r201_small_hurt_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || s->runtime.entry != e || s->runtime.motion != m->motion_owner ||
      s->pending_ai_pc != 0x24c3c8 || !gh_r201_small_hurt_bound(m->motion_owner) || q->model != m ||
      q->actor != &e->object.view || q->other_actor || q->part || q->argument7 || q->argument8 ||
      q->sequence_owner || q->sequence_record_index || q->sequence_surface ||
      memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  if (s->state1_phase == 8)
    return q->bank == 1 && !q->program && !half(m->root.bytes + 0x424);
  return (s->state1_phase == 9 || s->state1_phase == 10) && s->recovery.phase == 1 &&
         q == &s->recovery.sound && !q->bank && q->program == 0x8c;
}

static int registered_default_square_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
    if(r205_registered_small_hurt(s,p)||r201_registered_small_hurt(s,p))return 1;
    if(!s->enemy||!s->runtime.entry||!s->runtime.motion)return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_model *model=&entry->initialize.model.model;
    const uint32_t power=word(p+0x17b4),dependency=entry->request.dependency_kind;
    return gh_enemy_entry_model_is_default_counter(model)&&s->runtime.motion->b.model==model&&
        model->root.bytes==p&&(dependency==0x200||dependency==0x202||dependency==0x203)&&
        (dependency!=0x202||gh_enemy_entry_model_has_registered_resource(model))&&
        !entry->request.dependency_flags&&!word(p+0x6ec)&&p[0x17b9]==(dependency==0x200?1:0)&&p[0x17ba]==1&&
        p[0x17bb]==1&&p[0x17bc]==1&&p[0x17bd]==1&&positive_hp(p)&&
        half(p+0x2f4)==1&&p[0x2f6]<=3&&!p[0x2f7]&&(power==3||power==4||power==6);
}

/* 24DCD8 selects 784/78C for the unarmed 202 and 203 pair.
 * 24E74C selects the common 540 for a rear hit. Keep the interrupted
 * melee binding only until the reaction installs its own pair. */
static int registered_default_fall_call(const gh_enemy202_move *,const uint8_t *);

static int unarmed_md4_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_actor *enemy=s->enemy;
    if(!enemy||s->runtime.entry!=&enemy->entry||s->runtime.motion!=&enemy->motion.motion||
       s->runtime.timers!=&enemy->timers||enemy->entry.initialize.model.occurrence!=4||
       !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model)||
       enemy->timers.held||enemy->timers.loose||enemy->timers.room_weapon_factory||
       enemy->timers.room_weapon_handle||enemy->timers.room_weapon_stage||enemy->timers.room_weapon_drop_stage||
       p[0x2f7]||p[0x17c3]||word(p+0x17b4)!=12||word(p+0x17ac)>half(p+0x548))return 0;
    /* The unarmed 202 arm of 253DE8 reaches the same 5E0 call as
     * 203. After release only the new fall can witness the transition. */
    if(!half(p+0x54a)&&half(p+0x2f4)==0x701&&p[0x2f6]<=1){
        if(word(p+0x17ac)>12&&!gh_enemy_md4_heat_debit(enemy))return 0;
        if(p[0x2f6]||s->state1_phase>=7)return registered_default_fall_call(s,p);
        return (word(p+0x17ac)||half(p+0x3ac)==0x208)&&gh_enemy_md4_interrupted_sample(enemy);
    }
    if(!positive_hp(p)||half(p+0x2f4)!=0x101||
       (word(p+0x17ac)!=half(p+0x54a)+12u&&!gh_enemy_md4_heat_debit(enemy)))return 0;
    if(p[0x2f6]==1)return completed_registered_motion_call(s,0,2,0)&&
        (bound_recovery_row(s,0x784)||bound_recovery_row(s,0x78c));
    if(p[0x2f6]==3)return completed_registered_motion_call(s,0,2,0x40)&&bound_recovery_row(s,0x540);
    return (p[0x2f6]==0||p[0x2f6]==2)&&gh_enemy_md4_interrupted_sample(enemy);
}

/* Registered default owners share 24DA80's frontal 01/01 entry. */
#include "game_enemy_r402_short_grab.h"
/* Original43E0B0[240-200] ->24DC38 selects2E0/2E8 with one
 * MT draw. The C1 release replaces the interrupted3D4 wait. */
static int r402_registered_combo19_front(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || s->runtime.entry != e || m != &a->motion.motion || s->runtime.timers != &a->timers ||
      s->runtime.hitareas != &a->hitareas || e->object.view.bytes != p || !e->b.work ||
      e->b.work->room != 0x402 || !gh_r402_short_lender(m->b.model) || !positive_hp(p) ||
      half(p + 0x2f4) != 0x101 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] || word(p + 0x17b4) != 10 ||
      word(p + 0x17ac) != half(p + 0x54a) + 10u || word(p + 0x17ac) > 148 ||
      memcmp(p + 0x17b8, (const uint8_t[]){1, 1, 1, 1, 1, 1}, 6) || a->timers.held || a->timers.loose ||
      a->timers.room_weapon_handle || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  const gh_actor_motion_call *call = &s->substate67_motion;
  if (call->active && !call->complete) {
    const unsigned row = (unsigned)s->reaction_resource_offset;
    return s->state1_phase == 7 && (row == 0x2e0 || row == 0x2e8) &&
           gh_actor_motion_matches_pending_enemy_call(e, call, m, row, row + 4, 0, 2, 0, 1);
  }
  if (!p[0x2f6] && s->state1_phase <= 6)
    return (completed_registered_motion_call(s, 0, 10, 0) &&
            (bound_recovery_row(s, 0x3d4) || bound_recovery_row(s, 0x98))) ||
           (completed_registered_motion_call(s, 0, 2, 0) &&
            (bound_recovery_row(s, 0x2e0) || bound_recovery_row(s, 0x2e8)));
  return completed_registered_motion_call(s, 0, 2, 0) &&
         (bound_recovery_row(s, 0x2e0) || bound_recovery_row(s, 0x2e8));
}

static int r400_registered_combo19_front(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  unsigned md = 0;
  if (!e || s->runtime.entry != e || m != &a->motion.motion || s->runtime.timers != &a->timers ||
      s->runtime.hitareas != &a->hitareas || e->object.view.bytes != p || !e->b.work ||
      e->b.work->room != 0x400 || !gh_enemy_entry_model_has_registered_resource(m->b.model) ||
      m->b.model != &e->initialize.model.model ||
      !gh_enemy_r400_em10_model(&e->request, word(p + 0x564), &md) || md != 1 || word(p + 0x564) != 0x248 ||
      e->request.flags || e->resource.file_extent != 3634176u || e->request.object_kind != 0x210 ||
      e->initialize.model.occurrence != 1 || !positive_hp(p) || half(p + 0x2f4) != 0x101 || p[0x2f6] > 1 ||
      p[0x2f7] || p[0x17c3] || word(p + 0x17b4) != 10 || word(p + 0x17ac) != half(p + 0x54a) + 10u ||
      word(p + 0x17ac) > 148 || memcmp(p + 0x17b8, (const uint8_t[]){1, 1, 0, 1, 0, 1}, 6) ||
      a->timers.held || a->timers.loose || a->timers.room_weapon_handle || word(p + 0x6ec) ||
      word(p + 0x6f0))
    return 0;
  const gh_actor_motion_call *call = &s->substate67_motion;
  if (call->active && !call->complete) {
    const unsigned row = (unsigned)s->reaction_resource_offset;
    return s->state1_phase == 7 && (row == 0x1248 || row == 0x1250) &&
           gh_actor_motion_matches_pending_enemy_call(e, call, m, row, row + 4, 0, 2, 0, 1);
  }
  if (!p[0x2f6] && s->state1_phase <= 6)
    return (completed_registered_motion_call(s, 0, 0, 0) && bound_recovery_row(s, 0x10a8)) ||
           (completed_registered_motion_call(s, 0, 2, 0) &&
            (bound_recovery_row(s, 0x1248) || bound_recovery_row(s, 0x1250)));
  return completed_registered_motion_call(s, 0, 2, 0) &&
         (bound_recovery_row(s, 0x1248) || bound_recovery_row(s, 0x1250));
}

static int registered_default_reaction_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(r402_registered_combo19_front(s,p)||r400_registered_combo19_front(s,p))return 1;
    if(!s->enemy||!s->runtime.entry||!registered_motion(&s->runtime))return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_model *model=&entry->initialize.model.model;
    const unsigned dep=entry->request.dependency_kind;
    return gh_enemy_entry_model_is_default_counter(model)&&model->root.bytes==p&&
        (dep==0x200||dep==0x203||(dep==0x202&&unarmed_md4_reaction(s,p)))&&!entry->request.dependency_flags&&
        !word(p+0x6e4)&&!word(p+0x6e8)&&!word(p+0x6ec)&&
        p[0x17b9]==(dep==0x200?1:0)&&p[0x17ba]==1&&p[0x17bb]==1&&
        p[0x17bc]==1&&p[0x17bd]==1;
}

static int registered_default_standing_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 return registered_default_reaction_owner(s,p)&&positive_hp(p)&&half(p+0x2f4)==0x0101;
}

static int room_pickup_pending(const gh_enemy_timers *t)
{
 return t&&(t->room_weapon_factory||t->room_weapon_handle||t->room_weapon_stage||t->room_weapon_drop_stage);
}

/* 440328 and 440508 select EM0F's own two 253DE8 fall pairs. */
/* Opening C1 invalidates the interrupted invocation before the outgoing
 * effects have necessarily been released. A retry owns the pending pair. */
static int pending_em0f_reaction(const gh_enemy202_move *s,size_t row,unsigned blend,unsigned flags)
{
 const gh_actor_motion_call *c=&s->substate67_motion;
 const gh_enemy_entry *e=s->runtime.entry;
 return c->active&&!c->complete&&s->reaction_resource_offset==row&&
    e->resource.file_extent>=row+8&&recovery_call_has_row(s,row)&&
    c->next.model==s->runtime.motion->b.model&&c->next.work==e->b.work&&
    c->next.resource_bytes==e->resource.file_extent&&!c->start_frame_bits&&
    c->blend_frames==blend&&c->flags==flags&&c->release_previous==1;
}

static int registered_em0f_fall(const gh_enemy202_move *s,const uint8_t *p)
{
 const unsigned hp=half(p+0x54a),prior=word(p+0x17ac),power=word(p+0x17b4);
 const int lethal=!hp&&power==12&&prior<=12;
 const int paid=hp&&(power==12||power==24)&&prior==hp+power&&prior<=half(p+0x548);
 if(word(p+0x564)!=0x20f||!r101_arena_em0f(s->enemy)||half(p+0x2f4)!=0x701||
    p[0x2f6]>1||p[0x2f7]||p[0x17c3]>1||(!lethal&&!paid)||
    word(p+0x6ec)||s->enemy->timers.held||
    s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
    s->runtime.hitareas!=&s->enemy->hitareas||s->enemy->entry.object.view.bytes!=p||
    !registered_motion(&s->runtime)||invalid_registered_motion_witness(s))return 0;
 const unsigned mirror=p[0x17c3];
 const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,mirror?0x440508:0x440328,4);
 if(!leaf||word(leaf)!=(mirror?0x254128u:0x253facu))return 0;
 if(!p[0x2f6]&&s->state1_phase==7&&s->substate67_motion.active)
    return pending_em0f_reaction(s,mirror?0xf04:0xefc,5,2u*mirror);
 if(!p[0x2f6]&&s->state1_phase<=6)return gh_enemy_r101_em0f_kick_post(s->enemy,s->player);
 return bound_recovery_row(s,mirror?0xf04:0xefc)&&completed_registered_motion_call(s,0,5,2u*mirror);
}

static int registered_default_zero_hp_fall(const gh_enemy202_move *s,const uint8_t *p)
{
 if(word(p+0x564)==0x20f)return registered_em0f_fall(s,p);
 return registered_default_reaction_owner(s,p)&&!room_pickup_pending(&s->enemy->timers)&&
    !half(p+0x54a)&&half(p+0x2f4)==0x0701&&
    p[0x2f6]<=1&&!p[0x2f7]&&!p[0x17c3];
}

/* Original 253DE8's live MD0 landing. The first invocation still owns the
 * attack clip and Take. Later invocations own 5E0 and may have dropped
 * the pickup. Never infer an empty hand from the guest pointer alone. */
static int registered_room363_fall(const gh_enemy202_move *s,const uint8_t *p)
{
 const uint32_t power=word(p+0x17b4),prior=word(p+0x17ac);
 if(word(p+0x564)==0x227){
    if(half(p+0x2f4)!=0x701||p[0x2f6]>1||p[0x2f7]||p[0x17c3]>1||(power!=24&&power!=12)||
       !half(p+0x54a)||prior!=half(p+0x54a)+power||prior>half(p+0x548)||
       !registered_exchanged_pickup_owner(s,p)||!r102_armed_em27(s->enemy,p)||
       invalid_registered_motion_witness(s))return 0;
    if(!p[0x2f6])return gh_enemy_em27_room363_kick_post(s->enemy,p,s->player);
    return bound_recovery_row(s,p[0x17c3]?0x5e8:0x5e0)&&
        completed_registered_motion_call(s,0,5,2u*p[0x17c3]);
 }
 if(!s->enemy||half(p+0x2f4)!=0x0701||p[0x2f6]>1||p[0x2f7]||p[0x17c3]||
    /* 20B988 can publish another hit after HP reached zero. Only
     * an already installed 5E0 may retain a zero snapshot. */
    (!prior&&(!p[0x2f6]||power!=12))||prior>0x7fffu||(power!=24&&power!=12)||
    half(p+0x54a)!=(prior>power?prior-power:0)||
    s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
    word(p+0x564)!=0x200||!s->runtime.entry->b.work||s->runtime.entry->b.work->room!=0x102||
    !registered_default_reaction_owner(s,p)||invalid_registered_motion_witness(s)||
    !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model))return 0;
 const gh_enemy_timers *t=&s->enemy->timers;
 if(t->held||t->room_weapon_drop_stage)return 0;
 if(!p[0x2f6]){
    const gh_title_player_view *source=NULL;
    /* An ordinary second kick can exhaust the last HP during
     * 24DC38. 253DE8 still sees the issued front recoil at entry. */
    const int lethal_retake=power==12&&!half(p+0x54a)&&em00_front_recoil_sample(s,p);
    return (power==24||(half(p+0x3ac)&8u)||lethal_retake)&&gh_enemy_room363_triangle_take(s->enemy,p)&&
       !gh_hitarea_object_last_hit_actor(&s->enemy->hitareas.units[0],&source)&&source==s->player;
 }
 return ((!t->room_weapon_factory&&!t->room_weapon_handle&&!t->room_weapon_stage)||
         gh_enemy_room363_attached(s->enemy))&&
        bound_recovery_row(s,0x5e0)&&completed_registered_motion_call(s,0,5,0);
}

static int registered_em27_strong_front(const gh_enemy202_move *s,const uint8_t *p)
{
 const uint32_t power=word(p+0x17b4);
 if(half(p+0x2f4)!=0x101||p[0x2f6]>1||p[0x2f7]||!positive_hp(p)||
    (power!=6&&power!=8&&power!=12&&power!=24&&
      !((power==3||power==4)&&word(p+0x564)==0x227&&s->runtime.entry&&
        gh_enemy_entry_model_is_r105_em27(&s->runtime.entry->initialize.model.model)&&
        number(word(p+0x17cc))>0&&word(p+0x16d0)==0x04200082))||!gh_enemy_front_combo_debit(
        s->runtime.entry,word(p+0x17ac),half(p+0x54a),power,p[0x2f6])||
    !s->enemy||s->runtime.motion!=&s->enemy->motion.motion||s->runtime.entry!=&s->enemy->entry||
    invalid_registered_motion_witness(s))return 0;
 if(registered_balcony_unarmed(s,p)){
    if(power==6){
        const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
        const gh_actor_motion_call *c=&s->substate67_motion;
        if(word(p+0x16d0)!=0x04200002u||(word(p+0x16d4)&~0x400u)!=0x08000000u||
           !isfinite(number(word(p+0x17cc)))||number(word(p+0x17cc))>0||
           word(p+0x17ac)>half(p+0x548)||p[0x17c3]>1)return 0;
        if(!p[0x2f6]&&s->state1_phase<=7){
            if(s->state1_phase==7&&c->active){
                const size_t row=s->reaction_resource_offset;
                return (row==0x2e0||row==0x2e8)&&
                    gh_actor_motion_matches_pending_enemy_call(e,c,m,row,row+4,0,2,2u*p[0x17c3],1);
            }
            return gh_enemy_r103_grab_square_post(s->enemy,s->player);
        }
        /* C1 invalidates the old grab receipt. The bound recoil owns later
         * calls, even after the player Take expires or a Move object ends. */
        return (bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8))&&
            completed_registered_motion_call(s,0,2,2u*p[0x17c3]);
    }
    if(power!=12&&power!=24)return 0;
    if(!p[0x2f6])return power==12?gh_enemy_balcony_strike_post(s->enemy,s->player):
        gh_enemy_em27_critical_post(s->runtime.motion->b.model)&&gh_enemy_em27_triangle_take(s->enemy,p);
 }else if(power==24)return 0;
 else if(gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)){
    if(!gh_enemy_entry_has_exchange_item(s->runtime.entry)||!registered_unarmed16_owner(s,p))return 0;
    if(!p[0x2f6])return gh_enemy_r105_strong_square_post(s->enemy,s->player);
 }else{
    if(!r102_armed_em27(s->enemy,p))return 0;
    if(!p[0x2f6])return gh_enemy_em27_room363_square_post(s->enemy,p,s->player)||
       (power==12&&gh_enemy_em27_room363_kick_post(s->enemy,p,s->player));
 }
 return (bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8))&&
    completed_registered_motion_call(s,0,2,p[0x17c3]?2:0);
}

/* Give07 at 20A574 doubles the power-three contact. After 24E020
 * the incoming hit ledger can expire while the front stun is live.
 * Give2A on 5F0 re-enters the same wait with the old timer. */
static int card_front_stun_hit(const gh_enemy202_move *s,const uint8_t *p)
{
 const unsigned power=word(p+0x17b4);
 if((power==3||power==4||power==6)&&s->enemy&&s->runtime.entry==&s->enemy->entry&&
    s->runtime.motion==&s->enemy->motion.motion&&
    gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)&&
    gh_enemy_entry_has_exchange_item(s->runtime.entry)&&
    (half(p+0x2f4)==0x101||(word(p+0x2f4)==0xf01&&(bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8)))))
    return word(p+0x17ac)==half(p+0x54a)+power&&word(p+0x17ac)<=half(p+0x548)&&
       (word(p+0x16d0)&0x80u);
 if(power==5&&s->enemy&&s->runtime.entry==&s->enemy->entry&&
    s->runtime.motion==&s->enemy->motion.motion&&s->runtime.entry->b.work->room==0x101&&
    gh_enemy_entry_model_is_placed_em27(s->runtime.motion->b.model)&&gh_enemy_entry_has_exchange_item(s->runtime.entry))
    return word(p+0x17ac)==half(p+0x54a)+5u&&word(p+0x17ac)<=half(p+0x548);
 const int interrupted=power==5&&((word(p+0x16d0)&0x80u)||
    (half(p+0x2f4)==0xf01&&p[0x2f6]>=8));
 return (power==6||interrupted)&&word(p+0x560)==0x3e3&&s->enemy&&
    s->runtime.entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
    gh_effect_registered_r101_em27_short_owner(s->runtime.motion->b.model,&s->enemy->entry.object.view);
}

/* 24DC38 and 2581FC both preserve 276468's mirror on registered MD0.
 * The 268508 effect marker is set later than the first 24E2C4 timer test. */
static int exchanged_stun_target(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.timers!=&s->enemy->timers||
    !s->runtime.entry->b.work||s->runtime.entry->b.work->room!=0x102||
    word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a)+12u||
    !registered_exchanged_pickup_owner(s,p))return 0;
 const gh_enemy_timers *t=&s->enemy->timers;
 if(t->held||word(p+0x6ec))return 0;
 if(r102_armed_em27(s->enemy,p))return 1;
 if((word(p+0x2f4)==0x101||word(p+0x2f4)==0x10101)&&word(p+0x16d4)==0x08000000&&
    gh_enemy_em27_unarmed_exchange(s->enemy))return 1;
 if(word(p+0x2f4)==0x10d01&&(word(p+0x16d4)&~1u)==0x08000000&&
    gh_enemy_em27_unarmed_exchange(s->enemy)&&registered_em00_getup_owner(s,p))return 1;
 if(half(p+0x2f4)!=0x0f01||p[0x2f7])return 0;
 if(t->room_weapon_drop_stage)return t->room_weapon_drop_stage==3&&t->room_weapon_drop_enemy==s->runtime.entry;
 return !t->room_weapon_handle&&!t->room_weapon_factory&&!t->room_weapon_stage;
}
static int registered_em27_stun_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const int balcony=registered_balcony_unarmed(s,p);
 const int room_stun=exchanged_stun_target(s,p);
 if(word(p+0x564)!=0x227||p[0x622]||p[0x17c3]>1||p[0x17b8]!=2||
    !positive_hp(p)||word(p+0x17ac)>half(p+0x548)||
    (!balcony&&!room_stun&&(!registered_unarmed16_owner(s,p)||
        !gh_enemy_em27_knockdown_owner(s->runtime.motion->b.model)))||
    !same_wait_resource(s,s->runtime.entry)||!own_motion_resource(&s->runtime.motion->b)||
    invalid_registered_motion_witness(s))return 0;
 const uint32_t loss=word(p+0x17ac)-half(p+0x54a);
 const uint32_t power=word(p+0x17b4);
 if(balcony){
    if((power!=12&&power!=24)||(loss!=power&&!heated_kick_loss(p)))return 0;
 }else if(power==12){
    if(loss!=12&&!(loss==24&&(word(p+0x560)==0x3e3||registered_r101_reaction_exchange(s,p))))return 0;
 }else if(card_front_stun_hit(s,p)){
    if(loss!=power)return 0;
 }else if((power!=3&&power!=4&&power!=6)||loss!=power||
          !gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)||
          !gh_enemy_entry_has_exchange_item(s->runtime.entry))return 0;
 return isfinite(number(word(p+0x17cc)))&&
    isfinite(number(word(p+0x600)))&&isfinite(number(word(p+0x5a8)))&&number(word(p+0x5a8))>0;
}

/* Only the strong front and get-up paths accept the 12-point contact. */
static int registered_card_stun_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 return (word(p+0x17b4)==12||word(p+0x17b4)==24)&&registered_em27_stun_owner(s,p);
}

static int registered_front_stun_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 return card_front_stun_hit(s,p)?registered_em27_stun_owner(s,p):registered_card_stun_owner(s,p);
}

static int r105_square_stun_clip(const gh_enemy202_move *s,const uint8_t *p)
{
 return word(p+0x17b4)!=12&&registered_em27_stun_owner(s,p)&&!card_front_stun_hit(s,p)&&
    completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&
    (bound_recovery_row(s,0x2d0)||bound_recovery_row(s,0x2d8));
}

static int registered_card_front_clip(const gh_enemy202_move *s,const uint8_t *p)
{
 const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,0x43e14c,4);
 return leaf&&word(leaf)==0x24dc38&&completed_registered_motion_call(s,0,2,p[0x17c3]?2u:0u)&&
    (bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8));
}

/* A paused 24E020 release leaves the previous receipt invalid. Verify
 * the pending call until the new receipt exists, then use that receipt. */
static int registered_card_stun_opening(const gh_enemy202_move *s,const uint8_t *p)
{
 const size_t row=s->reaction_resource_offset;
 if(!registered_front_stun_owner(s,p)||word(p+0x2f4)!=0x101||
    (row!=0x2e0&&row!=0x2e8)||s->runtime.motion->b.resource_bytes<row+8)return 0;
 if(s->state1_phase!=7)return registered_card_front_clip(s,p)&&bound_recovery_row(s,row);
 const gh_actor_motion_call *call=&s->substate67_motion;
 return !call->active||(recovery_call_has_row(s,row)&&call->release_previous&&!call->start_frame_bits&&
    call->blend_frames==2&&call->flags==2u*p[0x17c3]&&own_motion_resource(&call->next)&&
    call->next.model==s->runtime.motion->b.model&&call->next.work==s->runtime.entry->b.work&&
    call->next.resource_bytes==s->runtime.motion->b.resource_bytes);
}

static int registered_em27_front_kick(const gh_enemy202_move *s,const uint8_t *p)
{
 const int balcony=(word(p+0x17b4)==5||heated_kick_loss(p))&&registered_balcony_unarmed(s,p);
 if(!s->enemy||!positive_hp(p)||half(p+0x2f4)!=0x0101||p[0x2f6]>1||p[0x2f7]||
    (word(p+0x17b4)!=12&&word(p+0x17b4)!=5)||
    (!balcony&&!registered_unarmed16_owner(s,p))||s->runtime.motion!=&s->enemy->motion.motion||
    (word(p+0x17b4)==5&&!balcony&&!registered_exchanged_grab_owner(s,p)&&
     !(registered_r101_reaction_exchange(s,p)&&gh_enemy_entry_model_is_r101_wave4(s->runtime.motion->b.model))&&
     !(word(p+0x560)==0x3e3&&!p[0x622]&&gh_effect_registered_r101_em27_short_owner(
        s->runtime.motion->b.model,&s->enemy->entry.object.view))))return 0;
 /* 28FCB0 doubles the loss during Heat but retains Give12 in 17B4.
  * The gauge and contact may expire before 24E330 tests the timer. */
 const uint32_t loss=word(p+0x17ac)-half(p+0x54a);
 if(loss!=word(p+0x17b4)&&!(loss==24&&word(p+0x17b4)==12&&!p[0x622]&&
    (p[0x2f6]||s->enemy->entry.b.init->heat[0x10]==1)&&
    (balcony||registered_r101_reaction_exchange(s,p)||(word(p+0x560)==0x3e3&&gh_effect_registered_r101_em27_short_owner(
        s->runtime.motion->b.model,&s->enemy->entry.object.view)))))return 0;
 if(!p[0x2f6]){
    const gh_title_player_view *source=NULL;
    return (word(p+0x17b4)==5?(gh_enemy_heat_exhaustion_post(s->enemy,p,s->player)||
        gh_enemy_em27_activation_take(s->enemy,p,s->player)):
        gh_enemy_em27_triangle_take(s->enemy,p))&&
        !gh_hitarea_object_last_hit_actor(&s->enemy->hitareas.units[0],&source)&&source==s->player;
 }
 if(word(p+0x17b4)==12&&(p[0x17c3]||number(word(p+0x17cc))>0))
    return registered_card_stun_owner(s,p)&&registered_card_front_clip(s,p);
 return completed_registered_motion_call(s,0,2,p[0x17c3]?2u:0u)&&
    (bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8));
}

/* 24DB98 tests the live hand before the hurt selection. MD1 and MD4
 * both fall through 24DBD0. Keep the drop's issued owner until the
 * detach finishes, then verify the actual loose object. */
static int registered_weapon_reaction(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || !registered_motion(&s->runtime))
    return 0;
  const gh_enemy_timers *t = s->runtime.timers;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_model *model = &e->initialize.model.model;
  const int detaching = t->held && !t->loose && s->state1_phase == 28 && t->room_weapon_drop_stage == 3 &&
                        t->room_weapon_drop_enemy == e;
  return model->root.bytes == p &&
         (e->request.dependency_kind == 0x202 ||
          (e->request.dependency_kind == 0x203 && s->pending_ai_pc == 0x24da80)) &&
         !e->request.dependency_flags && !t->room_weapon_factory && !t->room_weapon_handle &&
         !t->room_weapon_stage &&
         (detaching || (((t->held && !t->loose) || (!t->held && t->loose && !t->room_weapon_drop_stage)) &&
                        gh_enemy_recovery_hand(e, t))) &&
         gh_enemy_entry_model_has_registered_resource(model) && !p[0x17b9] && p[0x17ba] == 1 &&
         p[0x17bb] == 1 && p[0x17bc] == 1 && p[0x17bd] == 1;
}

/* The 43E0EC entry selects 24DCD8, with the ordinary 784/78C pair.
 * Validate the interrupted attack up to C1. After replacement, keep
 * checking the actual hurt clip even after the Take has been released. */
static int registered_em0f_kick_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
 if(word(p+0x564)!=0x20f||!r101_arena_em0f(s->enemy)||half(p+0x2f4)!=0x101||
    p[0x2f6]>3||p[0x2f7]||p[0x17c3]>1||!positive_hp(p)||
    (word(p+0x17b4)!=12&&word(p+0x17b4)!=24)||
    word(p+0x17ac)!=half(p+0x54a)+word(p+0x17b4)||word(p+0x17ac)>half(p+0x548)||
    s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
    s->runtime.hitareas!=&s->enemy->hitareas||s->enemy->entry.object.view.bytes!=p||
    !registered_motion(&s->runtime)||invalid_registered_motion_witness(s))return 0;
 const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,0x43e0ec,4);
 if(!leaf||word(leaf)!=0x24dcd8)return 0;
 const uint8_t *rear=elf_span(s->elf,s->elf_bytes,0x43e32c,4);
 if(!rear||word(rear)!=0x24e74c)return 0;
 if(p[0x2f6]>=2){
    if(p[0x2f6]==2&&s->state1_phase==30&&s->substate67_motion.active)
       return pending_em0f_reaction(s,0x540,2,0x40u|2u*p[0x17c3]);
    if(p[0x2f6]==2&&s->state1_phase<=30)
       return gh_enemy_r101_em0f_kick_post(s->enemy,s->player);
    return completed_registered_motion_call(s,0,2,0x40u|2u*p[0x17c3])&&bound_recovery_row(s,0x540);
 }
 if(!p[0x2f6]&&s->state1_phase==7&&s->substate67_motion.active){
    const size_t row=s->reaction_resource_offset;
    return (row==0x784||row==0x78c)&&pending_em0f_reaction(s,row,2,2u*p[0x17c3]);
 }
 if(!p[0x2f6]&&s->state1_phase<=7)
    return gh_enemy_r101_em0f_kick_post(s->enemy,s->player);
 return completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&
    (bound_recovery_row(s,0x784)||bound_recovery_row(s,0x78c));
}

/* Retain the real amplified20 Take until C1 is issued, then authenticate
 * the bound1248/1250 call independently of the expired contact ledger. */
static int registered_r803_surviving19_front(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.hitareas != &s->enemy->hitareas || s->runtime.entry->object.view.bytes != p ||
      !positive_hp(p) || half(p + 0x2f4) != 0x101 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] != 1 ||
      (word(p + 0x17b4) != 10 && word(p + 0x17b4) != 20) || !gh_r803_em2c_take19_binding(&s->runtime.motion->b) ||
      invalid_registered_motion_witness(s) || s->enemy->timers.held ||
      room_pickup_pending(&s->enemy->timers) || word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) ||
      word(p + 0x6f0) || word(p + 0x700) || word(p + 0x704) || word(p + 0x708))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_enemy_entry *e = s->runtime.entry;
  const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x43e0b0 + (0x22c - 0x200) * 4, 4);
  if (!leaf || word(leaf) != 0x24dd10)
    return 0;
  if (!p[0x2f6] && s->state1_phase <= 7) {
    if (s->state1_phase == 7 && s->substate67_motion.active) {
      const size_t row = s->reaction_resource_offset;
      return (row == 0x1248 || row == 0x1250) && gh_actor_motion_matches_pending_enemy_call(
                                                     e, &s->substate67_motion, m, row, row + 4, 0, 2, 2, 1);
    }
    const unsigned power = word(p + 0x17b4);
    return ((power == 20 && (half(p + 0x3ac) & 0x100u)) || (power == 10 && !(half(p + 0x3ac) & 0x12cu))) &&
           word(p + 0x17ac) == half(p + 0x54a) + power && word(p + 0x17ac) <= half(p + 0x548) &&
           gh_r803_em2c_take19_pair(m, NULL) &&
           (completed_registered_motion_call(s, 0, 10, 2) ||
            (completed_registered_motion_call(s, 0, 2, 2) &&
             (bound_recovery_row(s, 0x1248) || bound_recovery_row(s, 0x1250))));
  }
  return same_wait_resource(s, e) && completed_registered_motion_call(s, 0, 2, 2) &&
         (bound_recovery_row(s, 0x1248) || bound_recovery_row(s, 0x1250));
}
/* The original receiver and paid Take survive the current C1 family.
 * Phase zero retains the actual incoming own call; later frames retain
 * exactly the native9D0/9D8 front or9F0 rear invocation. */
static int registered_r700_em0d_hurt_call(const gh_enemy202_move *s)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         gh_r700_em0d_hurt_row(s->runtime.motion) && !s->enemy->timers.held && !s->enemy->timers.loose &&
         !s->enemy->timers.room_weapon_handle && !s->enemy->timers.room_weapon_factory &&
         !s->enemy->timers.room_weapon_stage && !s->enemy->timers.room_weapon_drop_stage &&
         !invalid_registered_motion_witness(s);
}
static int registered_r700_em0d_hurt(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_r700_em0d_hurt_paid(&s->runtime.motion->b) || half(p + 0x2f4) != 0x101u || p[0x2f6] > 3 ||
      p[0x2f7] || s->enemy->timers.held || s->enemy->timers.loose || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_factory || s->enemy->timers.room_weapon_stage ||
      s->enemy->timers.room_weapon_drop_stage)
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const unsigned row = s->reaction_resource_offset;
    const int rear = s->state1_phase == 30;
    const int em24=gh_r700_em24_recovery_binding(&s->runtime.motion->b);
    return (rear ? row == (em24?0x16a8u:0x9f0u) :
            (s->state1_phase == 7 && (em24?row==0x1690u:(row==0x9d0u||row==0x9d8u)))) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row, row + 4,
                                                      0, 2, (rear ? 0x40u : 0u) | 2u * p[0x17c3], 1);
  }
  if (invalid_registered_motion_witness(s))
    return 0;
  if ((p[0x2f6] == 0 || p[0x2f6] == 2) && s->state1_phase <= 6)
    return s->damage.phase == 12 && s->damage.reacted && s->damage.effect == 0x19 &&
           gh_actor_motion_matches_enemy_call(s->runtime.entry, s->runtime.motion, 0x42u, 1, 0);
  return gh_r700_em0d_hurt_row(s->runtime.motion) != 0;
}
int gh_enemy_r700_em0d_hurt_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || s->pending_ai_pc != 0x24da80 || s->runtime.entry != e ||
      s->runtime.motion != m->motion_owner || !registered_r700_em0d_hurt(s, m->root.bytes) ||
      q->model != m || q->actor != &e->object.view || q->other_actor || q->part || q->argument7 ||
      q->argument8 || q->sequence_owner || q->sequence_record_index || q->sequence_surface)
    return 0;
  for (unsigned i = 0; i < sizeof(q->sequence_record); i++)
    if (q->sequence_record[i])
      return 0;
  if (s->state1_phase == 8 || s->state1_phase == 31)
    return q->bank == 1 && q->program == (int16_t)half(m->root.bytes + 0x424);
  return (s->state1_phase == 9 || s->state1_phase == 32) && !q->bank && q->program == 0x8c &&
         q == &s->recovery.sound;
}
/* Same24DA80 default front/rear leaves for the actual R103 MD0.
 * A pending invocation owns its new call; a fresh frame owns its complete
 *2E0/2E8 or540, never an already released attack or expired Take packet. */
static int r103_md0_strong_reaction(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || m != &s->enemy->motion.motion ||
      s->runtime.hitareas != &s->enemy->hitareas || s->runtime.entry->object.view.bytes != p ||
      !gh_r103_md0_strong_paid(&m->b) || half(p + 0x2f4) != 0x101 || p[0x2f6] > 3 || p[0x2f7] ||
      s->enemy->timers.held || s->enemy->timers.loose || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_factory || s->enemy->timers.room_weapon_stage ||
      !same_wait_resource(s, s->runtime.entry))
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const size_t row = s->reaction_resource_offset;
    const int rear = s->state1_phase == 30;
    return (rear ? row == 0x540 : (s->state1_phase == 7 && (row == 0x2e0 || row == 0x2e8))) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, row, row + 4, 0, 2,
                                                      (rear ? 0x40u : 0u) | 2u * p[0x17c3], 1);
  }
  if ((p[0x2f6] == 0 || p[0x2f6] == 2) && s->state1_phase <= 6) {
    const gh_em27_short_attack *row =
        gh_em27_short_pair(m->b.resource, m->b.resource_bytes, m->motion.offset, m->sequence_offset, NULL);
    return row && row->frames == m->motion.frames && (half(p + 0x3ac) & 0x100u) &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           completed_interval_sample(m, p, row->intervals);
  }
  const unsigned row = gh_r103_md0_strong_row(m);
  return p[0x2f6] >= 2 ? row == 0x540 : (row == 0x2e0 || row == 0x2e8);
}

static int registered_default_standing_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
 /* 24DA80 also receives amplified Give07 from a held 21FD50 combo.
  * After the ledger is cleared, the saved HP and power survive a drop. */
 const unsigned power=word(p+0x17b4);
 const int strong_square=(power==6||power==8)&&word(p+0x17ac)==half(p+0x54a)+power&&
    word(p+0x17ac)<=INT16_MAX;
 const int equipped=positive_hp(p)&&half(p+0x2f4)==0x0101&&(power==12||strong_square)&&
    registered_weapon_reaction(s,p);
 return r103_md0_strong_reaction(s,p)||registered_r700_em0d_hurt(s,p)||registered_r803_surviving19_front(s,p)||
    ((registered_default_standing_owner(s,p)||equipped)&&p[0x2f6]<=1&&!p[0x2f7])||
    registered_em27_front_kick(s,p)||(p[0x2f6]<=1&&registered_em0f_kick_reaction(s,p));
}

/* 24E498 reaches 262AA8 only after the delay and the recovery draw.
 * Validate the issued C1 and the live owner. The earlier Take may already
 * have expired and the weapon may now belong to the floor. */
static int registered_front_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x24da80 || s->state1_phase != 22 || word(p + 0x2f4) != 0x10101u || !s->enemy ||
      s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || s->runtime.entry->object.view.bytes != p ||
      !registered_motion(&s->runtime) || !positive_hp(p) || word(p + 0x5f4) || p[0x17c3] > 1 ||
      !completed_interval_track(s->runtime.motion, p, NULL, 0) ||
      !completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]))
    return 0;
  const unsigned power = word(p + 0x17b4);
  if (!power || power > INT16_MAX || word(p + 0x17ac) != half(p + 0x54a) + power ||
      word(p + 0x17ac) > half(p + 0x548) || !registered_default_standing_reaction(s, p))
    return 0;
  const gh_enemy_front_clips clips =
      gh_enemy_front_rows(s->elf, s->elf_bytes, word(p + 0x564), word(p + 0x16d4));
  const int held = gh_enemy_timers_held_weapon(s->runtime.timers) != NULL;
  if (held && !registered_weapon_reaction(s, p))
    return 0;
  for (unsigned i = 0; i < clips.count; i++)
    if (bound_recovery_row(s, gh_enemy_front_row(clips, i, held)))
      return 1;
  return 0;
}

static int registered_default_triangle_rear(const gh_enemy202_move *s,const uint8_t *p)
{
 const int em27_entry=positive_hp(p)&&half(p+0x2f4)==0x0101&&
    p[0x2f6]>=2&&p[0x2f6]<=3&&(registered_unarmed16_owner(s,p)||registered_balcony_unarmed(s,p));
 const int em27_continuation=(s->state1_phase==17||
    (s->state1_phase>=30&&s->state1_phase<=40))&&registered_em27_triangle_rear_call(s,p);
 return r103_md0_strong_reaction(s,p)||registered_r700_em0d_hurt(s,p)||((registered_default_standing_owner(s,p)||em27_entry)&&p[0x2f6]<=3&&!p[0x2f7])||
    em27_continuation||((!p[0x2f6]||p[0x2f6]>=2)&&registered_em0f_kick_reaction(s,p));
}

static int arena_md2_front(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *motion=s->runtime.motion;
    const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,0x43db68,4);
    if(!leaf||word(leaf)!=0x24c658||invalid_registered_motion_witness(s)||
       !gh_actor_motion_registered_arena_md2_front(&motion->b)||
       motion->b.model->motion_owner!=motion||s->runtime.hitareas!=&s->enemy->hitareas||
       s->enemy->timers.held||s->enemy->timers.room_weapon_handle||s->enemy->timers.room_weapon_stage)return 0;
    /* Before C1 the incoming clip belongs to the previous action. On
     * continuation only the three original 24C658 motion/SEQ pairs qualify. */
    if(!p[0x2f6]&&s->state1_phase<=7){
        if(s->state1_phase==6){
            const gh_actor_motion_invocation *prior=&motion->original_call;
            return motion->bound&&motion->complete&&motion->sequence_valid&&prior->complete&&
                prior->model==motion->b.model&&prior->work==motion->b.work&&
                prior->resource==motion->b.resource&&prior->resource_bytes==motion->b.resource_bytes&&
                motion->motion.bytes==motion->b.resource&&motion->motion.size==motion->b.resource_bytes&&
                prior->motion_offset==motion->motion.offset&&prior->candidate_offset==motion->sequence_offset&&
                prior->start_frame_bits==motion->start_frame_bits&&prior->blend_frames==motion->blend_frames&&
                prior->flags==motion->flags;
        }
        const size_t row=s->reaction_resource_offset;
        const gh_actor_motion_call *call=&s->substate67_motion;
        return (row==0x9b0||row==0x9b8||row==0x9c0)&&
            (!call->active||(recovery_call_has_row(s,row)&&!call->start_frame_bits&&
             call->blend_frames==2&&!call->flags&&call->release_previous));
    }
    return completed_registered_motion_call(s,0,2,0)&&
        (bound_recovery_row(s,0x9b0)||bound_recovery_row(s,0x9b8)||bound_recovery_row(s,0x9c0));
}

/* 20C264 writes variant one. 24F098 toggles it once on the mirrored
 * actor. Validate the interrupted sidestep or windup until 24F358. */
static int twin_evade_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *e=s->runtime.entry;
    const unsigned mirror=p[0x17c3],stamp=half(p+0x640),phase=s->state1_phase;
    if(!registered_arena_boss_owner(s,p)||mirror>1||stamp>1||!positive_hp(p)||
       !same_wait_resource(s,e)||e->initialize.model.occurrence!=3u+stamp||
       word(p+0x17b4)!=8||word(p+0x17ac)!=half(p+0x54a)+8u||word(p+0x6ec)||
       e->resource.file_extent<0x1268||invalid_registered_motion_witness(s))return 0;
    const uint8_t *leaf=elf_span(s->elf,s->elf_bytes,0x43e5a0+stamp*4,4);
    if(!leaf||word(leaf)!=0x24f2dc)return 0;
    const size_t row=mirror?0x1258:0x1260;
    if(phase>=7&&s->reaction_resource_offset!=row)return 0;
    if(phase<13&&(half(p+0x2f4)!=0x201||p[0x2f6]>1||
       p[0x2f7]!=((phase<7&&!p[0x2f6])?1u:1u-mirror)))return 0;
    if(phase>=8||p[0x2f6])
        return bound_recovery_row(s,row)&&completed_registered_motion_call(s,0,2,mirror*2);
    if(s->damage.effect!=0x18||!s->damage.reacted||s->damage.phase!=12)return 0;
    const gh_actor_motion_call *call=&s->substate67_motion;
    if(call->active)return phase==7&&recovery_call_has_row(s,row)&&
        call->next.model==s->runtime.motion->b.model&&call->next.work==e->b.work&&
        call->next.resource_bytes==e->resource.file_extent&&!call->start_frame_bits&&
        call->blend_frames==2&&call->flags==2*mirror&&call->release_previous;
    if(!completed_registered_motion_call(s,0,10,mirror*2))return 0;
    if(half(p+0x3ac))return gh_actor_motion_twin_attack_window(s->runtime.motion,p,0,0);
    return bound_recovery_row(s,0x10e4)||bound_recovery_row(s,0x10ec);
}

/* 43DB40 maps runtime EM27 and EM00 to 24C574. At entry the
 * interrupted combo is still live. After C1 the new 2D0/2D8 row
 * supplies the identity, even while the attached sound is pending. */
static int em27_combo_front(const gh_enemy202_move *s,const uint8_t *p)
{
 const unsigned power=word(p+0x17b4);
 if(half(p+0x2f4)!=1||p[0x2f6]>1||p[0x2f7]||!positive_hp(p)||
    (power!=3&&power!=4&&power!=6)||!gh_enemy_front_combo_debit(
        s->runtime.entry,word(p+0x17ac),half(p+0x54a),power,p[0x2f6]))return 0;
 if(registered_balcony_unarmed(s,p)){
    if(!p[0x2f6]&&s->state1_phase<8)return gh_enemy_balcony_strike_post(s->enemy,s->player);
    return (bound_recovery_row(s,0x2d0)||bound_recovery_row(s,0x2d8))&&
        completed_registered_motion_call(s,0,2,p[0x17c3]?2:0);
 }
 const gh_enemy_entry *e=s->runtime.entry;
 if(!s->enemy||e!=&s->enemy->entry||!e->b.work||e->b.work->room!=0x105||
    !registered_motion(&s->runtime)||!gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)||
    !gh_enemy_entry_has_exchange_item(e)||word(p+0x6ec))return 0;
 if(p[0x2f6]||s->state1_phase>=8)
    return bound_recovery_row(s,0x2d0)||bound_recovery_row(s,0x2d8);
 return gh_enemy_r105_combo_sample(s->enemy);
}

#include "game_enemy_move_r602_hurt.inc"

static int em56_front_reaction(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || !m || s->runtime.entry != &s->enemy->entry || m != &s->enemy->motion.motion ||
      !gh_r406_ranged_binding(&m->b) || m->b.work->room != 0x806 || m->b.model->root.bytes != p ||
      !positive_hp(p) || (word(p+0x17b4)!=3&&word(p+0x17b4)!=4&&word(p+0x17b4)!=10&&word(p+0x17b4)!=6)||
      word(p+0x17ac)!=half(p+0x54a)+word(p+0x17b4)||
      (half(p + 0x2f4) != 1 && half(p + 0x2f4) != 0x101) || p[0x2f7] || p[0x2f6] > 1)
    return 0;
  if (!p[0x2f6])
    return gh_late_square_post(m);
  return completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) &&
         gh_em56_front_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                  m->blend_frames, m->flags);
}

/* Native appearance6 unarmed MD0 rows16..19 share24CD6C and
 * 2581FC/25886C. Keep armed wave-four's exchanged227 path separate. */
static int r101_arena_md0_square_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const uint32_t power = word(p + 0x17b4);
  return s->enemy && e == &s->enemy->entry && m == &s->enemy->motion.motion &&
         ((r101_arena_airborne(s->enemy) && e->request.dependency_kind == 0x200 &&
           !e->request.dependency_flags && e->request.entry_number >= 0x16 &&
           e->request.entry_number <= 0x19) ||
          gh_r103_md0_stun_paid(&m->b)) &&
         half(p + 0x640) == e->request.entry_number && word(p + 0x564) == 0x200 &&
         e->object.view.bytes == p && m->b.model == &e->initialize.model.model &&
         gh_enemy_entry_model_has_registered_resource(m->b.model) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && positive_hp(p) && !p[0x2f7] && p[0x17c3] <= 1 &&
         (power == 3 || power == 4 || power == 6) && word(p + 0x17ac) == half(p + 0x54a) + power &&
         word(p + 0x17ac) <= half(p + 0x548) && !word(p + 0x6ec) && !word(p + 0x708) &&
         !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_factory &&
         !s->enemy->timers.room_weapon_handle && !s->enemy->timers.room_weapon_stage;
}
static int r101_arena_md0_square_clip(const gh_enemy202_move *s, const uint8_t *p)
{
  return r101_arena_md0_square_owner(s, p) && word(p + 0x2f4) == 0x10001u &&
         completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0x2d0) || bound_recovery_row(s, 0x2d8));
}
static int r101_arena_md0_square_stun_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r101_arena_md0_square_owner(s, p) || half(p + 0x2f4) != 0x0f01)
    return 0;
  const unsigned phase = p[0x2f6];
  if (!phase)
    return number(word(p + 0x17cc)) > 0 && (p[0x436] || number(word(p + 0x600)) <= 0) &&
           completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) &&
           ((bound_recovery_row(s, 0x2d0) || bound_recovery_row(s, 0x2d8)) ||
            (gh_r103_md0_stun_paid(&s->runtime.motion->b) &&
             (bound_recovery_row(s, 0x2e0) || bound_recovery_row(s, 0x2e8))));
  return (phase == 1 || phase == 8 || phase == 9) &&
         completed_registered_motion_call(s, 0, phase == 9 ? 10 : 3, 2u * p[0x17c3]) &&
         bound_recovery_row(s, phase == 9 ? 0x98 : 0x5f0);
}

static gh_actor_motion_status advance_first_reaction_0024c3c8(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *owner=runtime->entry;
    const gh_boot_work *work=owner->b.work;
    gh_game_init_state *init=owner->b.init;
    gh_actor_motion *motion=runtime->motion;
    const gh_hitarea_object *body=&runtime->hitareas->units[0];
    uint32_t pc=0;
    const int triangle=s->pending_ai_pc==0x24da80;
    const int native_front_take=triangle&&r700_native_front_take_owner(s,p);
    const int native_rear_take=triangle&&r700_native_rear_take_owner(s,p);
    /* Reject a corrupt issued540 before a false rear predicate can route
     * the same native call to an unrelated historical short-rear gate. */
    if(triangle&&s->enemy&&owner->request.object_kind==0x204&&
       owner->request.dependency_kind==0x200&&owner->request.dependency_flags==1&&
       owner->request.appearance==10&&word(p+0x17b4)==24&&
       ((s->state1_phase>=31&&s->state1_phase<=40)||
        (half(p+0x2f4)==0x101&&p[0x2f6]==3))&&
       !reinforcement_critical_rear_stun(s,p))return stop(s,0x24da80,GH_ACTOR_MOTION_UNSUPPORTED);
    if(triangle&&owner->request.dependency_kind==0x20f&&work->room==0x101&&
       ((s->state1_phase==7||s->state1_phase==30)&&s->substate67_motion.active)&&
       (!registered_em0f_kick_reaction(s,p)||p[0x2f6]!=(s->state1_phase==30?2:0)))
        return stop(s,0x24da80,GH_ACTOR_MOTION_UNSUPPORTED);
    const int strike=s->pending_ai_pc==0x24f050;
    const uint32_t entry=strike?0x24f050:triangle?0x24da80:0x24c3c8;
    if(strike&&(!s->wait_resource.owner||!twin_evade_recoil(s,p)))
        return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned stamp=half(p+0x640),dependency=word(p+0x564);
    /* 43E130/134 both select 24DFB4. Likewise 43DBC0/4 select
     * 24CA20. Only the weak hit draws a motion variant. */
    const int devil=registered_devil_reaction_owner(s,p);
    const int arena_boss=r103_arena_boss(owner);
    const int boss_square=arena_boss&&!triangle&&!strike;
    const int twin_square_rear=boss_square&&registered_twin_square_rear(s,p);
    const int boss_triangle=arena_boss&&triangle;
    /* 43DFE0 enters 24DBEC directly for the exchanged actor. A zero
     * variant keeps the room pickup and skips the weapon-drop draw. */
    const int linked_front=triangle&&((word(p+0x17b4)<=6&&card_front_stun_hit(s,p))||
        ((heated_kick_loss(p)||(word(p+0x17b4)==12&&gh_enemy_entry_model_is_r101_wave4(motion->b.model)))&&
         registered_r101_reaction_exchange(s,p))||
        (word(p+0x17b4)==12&&!p[0x2f7]&&
        (r102_armed_em27(s->enemy,p)||gh_enemy_em27_unarmed_exchange(s->enemy))&&
        registered_exchanged_pickup_owner(s,p))||
        registered_balcony_unarmed(s,p)||(work->room==0x101&&
        ((dependency==0x227&&stamp==9)||(owner->request.entry_number==9&&
          owner->request.dependency_kind==0x200&&owner->request.dependency_flags==1)))||
        (work->room==0x105&&word(p+0x17b4)==12&&gh_enemy_entry_model_is_r105_em27(motion->b.model)));
    if(linked_front&&s->state1_phase>=7&&s->state1_phase<=10&&
       (s->wait_resource.owner||(int32_t)word(p+0x5b4)>=200||s->recovery.phase)&&
       (!s->wait_resource.owner||!registered_card_stun_opening(s,p)))
        return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r104=gh_enemy203_is_r104_entry(&owner->request,work->room);
    const int r202_square=!triangle&&r202_square_reaction(s,p);
    const int escort_hit=r202_square&&dependency==0x205;
    const int em52_reaction=!strike&&r302_square_reaction(s,p);
    const int em52_strong=triangle&&em52_reaction;
    const int em10_square=!triangle&&!strike&&dependency==0x248&&r400_square_reaction(s,p);
    const int front_square=(!triangle&&em52_reaction)||em10_square;
    const int em0b_square=!triangle&&dependency==0x20b&&r203_em0b_square_response(s,p);
    const int em0a_square=!triangle&&(dependency==0x20a||em0b_square);
    const int registered_em0a_square=em0a_square&&s->enemy&&owner==&s->enemy->entry&&
        motion==&s->enemy->motion.motion&&motion->b.model==&owner->initialize.model.model&&
        owner->object.view.bytes==p&&(em0b_square||gh_actor_motion_registered_em0a_resource(&motion->b)||
        (r103_arena_em0a(owner)&&arena_md2_front(s,p)));
    if(em0a_square&&work->room==0x103&&s->state1_phase<=16&&!registered_em0a_square)
        return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r102_em02_short=triangle&&registered_r102_area11_stun_owner(s,p)&&
        positive_hp(p)&&half(p+0x2f4)==0x0101&&p[0x2f6]<=1&&!p[0x2f7]&&word(p+0x17b4)==3;
    const int r102_em03_short=triangle&&registered_r102_em03_context_owner(s,p)&&
        positive_hp(p)&&half(p+0x2f4)==0x0101&&p[0x2f6]<=1&&!p[0x2f7]&&word(p+0x17b4)==3;
    const int opening_triangle=(triangle&&devil&&s->wait_resource.owner)||
        r102_em02_short||r102_em03_short||registered_released_triangle_reaction(s,p)||(work->room==0x100&&
        ((stamp==19&&dependency==0x203)||((stamp==8||stamp==20)&&dependency==0x200)||
         r100_at2_formation(work,p)||r100_at2_enemy(work,p)||r100_at3_enemy(work,p)||
         r100_west_em03_patrol(work,p)||r100_west_em00_patrol(work,p)||devil));
    const int arena_em0a=r103_arena_em0a(owner);
    const int gate_em0a_reaction=triangle&&r102_gate_em0a(work,p);
    const int gate_rear=gate_em0a_reaction&&r102_gate_rear_reaction(s,p);
    const int strong_md2 = triangle && s->state1_phase == 6 && registered_md2_strong_contact(s, p);
    const int ongoing_md2 = triangle && registered_md2_rear_motion(s, p);
    const int em0a_reaction=strong_md2||ongoing_md2||gate_em0a_reaction||(triangle&&arena_em0a)||
        (triangle&&(registered_em0a_front_reaction(s,p)||registered_r700_em0d_hurt(s,p)));
    const int side_heat_finish=triangle&&(s->enemy&&r101_arena_airborne(s->enemy))&&
        ((dependency==0x200&&stamp==0x18)||(dependency==0x203&&stamp==0x28))&&
        word(p+0x17b4)==5&&!init->heat[0x10];
    const int side_heat_start=triangle&&r101_arena_em27(work,p)&&
        word(p+0x17b4)==5&&init->heat[0x10];
    const int r200_em1a=(triangle&&work->room==0x200&&dependency==0x21a&&!stamp&&
        !p[0x1650]&&word(p+0x17b4)==12)||gh_r200_em1a_square_live(&motion->b);
    const int r200=r200_em1a||(triangle&&work->room==0x200&&dependency==0x202&&stamp==1&&
        !p[0x1650]&&(word(p+0x17b4)==24||word(p+0x17b4)==12));
    const int card_amplified_recovery=triangle&&word(p+0x2f4)==0x00010101u&&
        word(p+0x17b4)==6&&registered_motion(runtime)&&
        gh_effect_registered_r101_em27_short_owner(&owner->initialize.model.model,&owner->object.view);
    /* 24DA80 handles amplified Square and ordinary Triangle contacts.
     * After C1 both have the same 2E0/2E8 invocation and wait logic. */
    const int em2c_front=triangle&&registered_r803_surviving19_front(s,p);
    const int strong_front=triangle&&registered_em27_strong_front(s,p);
    /* The pending 24E020 call owns the interrupted grab's six-point
     * loss. Reject a changed receipt before stepping its release again. */
    if(triangle&&s->state1_phase==7&&s->substate67_motion.active&&
       owner->request.dependency_kind==0x200&&owner->request.dependency_flags&&
       gh_enemy204_is_r103_entry(&owner->request,work->room)&&
       (word(p+0x17b4)==6||word(p+0x17ac)==half(p+0x54a)+6u)&&!strong_front)
        return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
    const int triangle_wait =
        native_rear_take || native_front_take || em2c_front || em52_strong || strong_front ||
        (triangle &&
         (registered_default_standing_reaction(s, p) || registered_default_triangle_rear(s, p))) ||
        card_amplified_recovery || em0a_reaction || boss_triangle || r200 || side_heat_finish ||
        side_heat_start || (triangle && (opening_triangle || r104 || r103_arena_jumper(owner)));
    const int gate_guard=(dependency==0x200&&stamp==0x10&&
        work->room==0x102&&!p[0x1650])||gate_em0a_reaction;
    const int r101_card_rear=!triangle&&positive_hp(p)&&!p[0x2f5]&&
        p[0x2f6]<=3&&!p[0x2f7]&&!word(p+0x6ec)&&word(p+0x17b4)==3&&
        registered_motion(runtime)&&gh_effect_registered_r101_em27_short_owner(
            &owner->initialize.model.model,&owner->object.view);
    const int r105_square_rear=!triangle&&((!p[0x2f6]&&em27_combo_front(s,p))||r105_rear_square_call(s,p));
    if(!triangle&&s->state1_phase>=32&&s->state1_phase<=40&&
       gh_enemy_entry_model_is_r105_em27(runtime->motion->b.model)&&!r105_square_rear)
        return stop(s,0x24d0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r102_square_rear=!triangle&&(em56_short_rear_reaction(s,p)||registered_devil_square_rear(s,p)||
        registered_default_square_reaction(s,p)||r102_em00_stamp3(work,p)||
        (registered_motion(runtime)&&(r102_em00_stamp11(work,p)||
        (s->enemy&&r102_area11_em02(work,p)&&owner->request.object_kind==0x202&&
         owner->request.dependency_kind==0x202&&owner->request.entry_number==0x17&&
         !owner->request.appearance&&owner->resource.kind==0x202))));
    const int side_em00=s->enemy&&r101_arena_airborne(s->enemy)&&dependency==0x200&&stamp==0x16;
    /* Actual 24CD7C/88 uses the actor's shared 600/5A8 timer. Admit only
     * the already authenticated R102 EM03 frontal Square owner here. */
    const int r102_em03_stun=r102_em02_short||(!triangle&&registered_r102_area11_stun_owner(s,p)&&
        positive_hp(p)&&half(p+0x2f4)==1&&p[0x2f6]<=1&&!p[0x2f7]&&word(p+0x17b4)==3)||
        r102_em03_short||(!triangle&&r102_em03_stamp8(work,p)&&
        registered_motion(runtime)&&registered_default_square_reaction(s,p));
    const int side_em27_stun=r101_arena_em27(work,p)&&!p[0x2f7]&&
        (word(p+0x17b4)==3||(!triangle&&word(p+0x17b4)==6));
    if(triangle&&s->state1_phase==19)
        return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
    /* Case0 chooses rear only after the original heading test writes step2.
     * Publish the caller's capability before that test, without changing
     * frontal wait eligibility or choosing a row from the current trace. */
    const int em27_rear_probe=triangle&&s->state1_phase==6&&!p[0x2f6]&&
        positive_hp(p)&&half(p+0x2f4)==0x0101&&(registered_unarmed16_owner(s,p)||registered_balcony_unarmed(s,p));
    const int interrupted_md2=triangle&&arena_em0a&&s->state1_phase==6&&!p[0x2f6]&&
        !s->reaction_resource_offset&&arena_md2_recovery_actor(s,p,0x9f8)&&
        !invalid_registered_motion_witness(s)&&s->runtime.hitareas==&s->enemy->hitareas&&
        md2_rear_dispatch(s)&&gh_enemy_r103_md2_triangle_rear_move(s->enemy,s->player);
    const int md2_rear=strong_md2||ongoing_md2||interrupted_md2||(triangle&&arena_em0a&&
        ((s->state1_phase==6&&((!p[0x2f6]&&half(p+0x3ac)==0x900)||p[0x2f6]==3))||s->state1_phase>=30)&&
        arena_md2_hit_reaction(s,p));
    if(triangle&&arena_em0a&&s->state1_phase>=30&&!md2_rear)
        return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
    if(md2_rear&&s->state1_phase==6&&p[0x2f6]==3){
        s->reaction_resource_offset=0x9f0;
        s->wait_resource=owner->resource.source;
    }
    const int rear=triangle&&(native_rear_take||md2_rear||registered_default_triangle_rear(s,p)||em27_rear_probe||
        (dependency==0x203&&r100_at2_enemy(work,p)));
    if(triangle&&s->state1_phase>=30&&s->state1_phase<=40&&
       (registered_em27_resource_owner(s,p)||(s->wait_resource.owner&&s->reaction_resource_offset==0x540))&&!rear)
        return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
    const int devil_rear=devil&&triangle&&(work->room==0x100||gh_enemy_entry_has_registered_transform_resource(owner))&&half(p+0x2fe)==0x220&&
        word(p+0x214)==0x4479c8&&!p[0x1650]&&!word(p+0x16c4)&&positive_hp(p)&&!p[0x2f7];
    if(strike&&s->state1_phase==6){
        if(!p[0x2f6])p[0x2f7]^=p[0x17c3];
        s->reaction_resource_offset=p[0x2f7]?0x1260:0x1258;
        s->state1_phase=p[0x2f6]?11:7;
    }
    if(s->state1_phase==6||s->state1_phase==28){
        if(s->state1_phase==28)goto resume_drop;
        if((boss_triangle||r104||gate_rear||r101_card_rear)&&!p[0x2f7]&&(p[0x2f6]==2||p[0x2f6]==3))
            s->state1_phase=p[0x2f6]==2?30:triangle?36:35;
        else if((r102_square_rear||r105_square_rear||twin_square_rear)&&!p[0x2f7]&&(p[0x2f6]==2||p[0x2f6]==3))
            s->state1_phase=p[0x2f6]==2?30:35;
        else if(p[0x2f6]==1)s->state1_phase=11;
        else if((rear||devil_rear)&&p[0x2f6]==2)s->state1_phase=30;
        else if((rear||devil_rear)&&p[0x2f6]==3)s->state1_phase=33;
        else if(p[0x2f6]!=0||p[0x2f7]||word(p+0x6ec))
            return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
        else{
            const gh_title_player_view *source=NULL;
            if(gh_hitarea_object_last_hit_actor(body,&source))
                return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
            if(source){
                float actor[3],target[3],angle;
                if(!position(&owner->object.view,actor)||!position(source,target)||
                    gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                        number(word(p+0x104)),number(0x40490fdb),&angle,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                if(ordered_abs(angle)>2.3561945f){
                    p[0x2f6]=2;
                    if(!rear&&!devil_rear&&!r102_square_rear&&!r105_square_rear&&!twin_square_rear&&!boss_triangle&&!r104&&!gate_rear&&!r101_card_rear){
                        s->state1_phase=19;
                        return stop(s,triangle?entry:0x24d0f0,GH_ACTOR_MOTION_UNSUPPORTED);
                    }
                    if (interrupted_md2 || strong_md2) {
                      s->wait_resource = owner->resource.source;
                      s->reaction_resource_offset = 0x9f0;
                    }
                    s->state1_phase=30;
                    goto rear_reaction;
                }
            }
        }
resume_drop:
        if(s->state1_phase==6||s->state1_phase==28){
            const gh_object_view *resource=&owner->resource;
            if(em0a_square&&!registered_em0a_square)return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_enemy_front_clips clips = {0};
            size_t minimum = 0;
            if (triangle) {
              clips = gh_enemy_front_rows(s->elf, s->elf_bytes, dependency, word(p + 0x16d4));
              if (!clips.count)
                return stop(s, 0x24dc30, GH_ACTOR_MOTION_UNSUPPORTED);
              /* The two auxiliary callbacks need a live child. Do not
                 * substitute a plain hurt when that child is present. */
              if ((clips.callback == 0x27db08 && word(p + 0x740)) ||
                  (clips.callback == 0x27ea50 && word(p + 0x744)))
                return stop(s, clips.callback, GH_ACTOR_MOTION_UNSUPPORTED);
              for (unsigned i = 0; i < clips.count; i++)
                if (minimum < clips.row[i] + 8u)
                  minimum = clips.row[i] + 8u;
              if (runtime->timers && runtime->timers->held && minimum < 0x78cu)
                minimum = 0x78cu;
            } else
              minimum = escort_hit                                                  ? 0x1690u
                        : devil                                                     ? 0x1d10u
                        : (registered_em0a_square || r104 || r202_square)           ? 0x9c8u
                        : (arena_boss || r200_em1a || em52_reaction || em10_square) ? 0x1248u
                                                                                    : 0x784u;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<minimum||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,entry,GH_ACTOR_MOTION_BOUNDS);
            int equipped=(dependency==0x202||(triangle&&dependency==0x203))&&
                          runtime->timers&&runtime->timers->held;
            if(equipped||s->state1_phase==28){
                if(!equipped||!registered_weapon_reaction(s,p))
                    return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
                if(s->state1_phase==6){
                    uint32_t drop;
                    if(gh_game_mt_next_0030f348(&init->random,&drop))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(!(drop&(triangle?3u:7u)))s->state1_phase=28;
                }
                if(s->state1_phase==28){
                    gh_actor_motion_status dropped=gh_enemy_timers_drop_equipped_0026b1e8(
                        runtime->timers,&s->enemy->entry,s->enemy->b.actors,&pc);
                    if(dropped)return stop(s,pc?pc:0x26b1e8,dropped);
                    equipped=0;
                }
            }
            if(linked_front&&(word(p+0x17b4)==12||word(p+0x17b4)==24||
               card_front_stun_hit(s,p))&&((int32_t)word(p+0x5b4)>=200||
               (word(p+0x17b4)<=6&&number(word(p+0x17cc))>0))){
                if(!registered_em27_stun_owner(s,p))return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
                s->wait_resource=owner->resource.source;
            }
            uint32_t random=0;
            if((!triangle||clips.count>1)&&gh_game_mt_next_0030f348(&init->random,&random))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if (triangle) {
              s->reaction_resource_offset = gh_enemy_front_row(clips, random, equipped);
              if (em2c_front)
                s->wait_resource = owner->resource.source;
            } else {
              /* 24C3C8 consumes a second variant when still equipped. */
              if (equipped && gh_game_mt_next_0030f348(&init->random, &random))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
              if (r602_front_hurt(s, p))
                s->reaction_resource_offset = 0x3300u + 8u * (random % 3u);
              else if (dependency == 0x256 && em56_front_reaction(s, p))
                s->reaction_resource_offset = gh_em56_front_row(0, random);
              else if (devil)
                s->reaction_resource_offset = (random & 1u) ? 0x1cf8 : 0x1d00;
              else if (gh_r200_em1a_square_live(&motion->b))
                s->reaction_resource_offset = (random & 1u) ? 0x1238u : 0x1240u;
              else if (escort_hit)
                s->reaction_resource_offset = (random & 1u) ? 0x1688 : 0x1680;
              else if (registered_em0a_square || r202_square || r104)
                s->reaction_resource_offset = 0x9b0u + (random % 3u) * 8u;
              else if (boss_square || front_square)
                s->reaction_resource_offset = (random & 1u) ? 0x1238 : 0x1240;
              else if ((gh_r205_carrier_small_paid(&motion->b) && dependency == 0x228) ||
                       dependency == 0x200 || r102_east_em27(work, p) || r101_scenery_enemy(work, p) ||
                       r101_arena_em27(work, p) || em27_combo_front(s, p))
                s->reaction_resource_offset = (random & 1u) ? 0x2d0 : 0x2d8;
              else
                s->reaction_resource_offset = (random & 1u) ? 0x774 : 0x77c;
            }
            const int cue = triangle ? clips.callback == 0x2cba48 : r104 || (r202_square && !escort_hit);
            s->state1_phase = cue ? 29 : 7;
        }
    }
rear_reaction:
    if(s->state1_phase>=30){
        const gh_actor_motion_status status=(rear||devil_rear)?advance_triangle_rear_0024e95c(s,p):
            advance_short_rear_reaction(s,p,gate_rear);
        if(status)return status;
    }
    if(s->state1_phase==29){
        /* 24DD9C selects the original second-bank hurt cue before the clip. */
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=&owner->object.view,
            .bank=1,.program=(int16_t)(half(p+0x424)+0x23u)};
        uint32_t handle;
        const gh_actor_motion_status status=r202_square?r202_square_sound(s,&request,&handle,&pc):
            motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->state1_phase=7;
    }
    if(s->state1_phase==7){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint8_t *row=owner->resource.bytes+s->reaction_resource_offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(row),word(row+4),0,2,p[0x17c3]?2:0,
                /* 24C3C8's front24CB40 and24DA80's front24E020 both
                 * pass rawt1=0 (C1), independent of the dependency leaf. */
                strike||triangle||s->pending_ai_pc==0x24c3c8||
                (!r104&&!r200&&dependency!=0x227&&dependency!=0x20f&&!r103_arena_em00(owner)));
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->state1_phase=8;
    }
    if(s->state1_phase==8){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request request={.model=motion->b.model,.actor=&owner->object.view,
            .bank=1,.program=(int16_t)half(p+0x424)};
        uint32_t handle;
        const int em0d_voice=gh_r700_em0d_hurt_paid(&motion->b)||(gh_r205_carrier_small_bound(motion)||gh_r201_small_hurt_bound(motion));
        const gh_enemy202_move *previous=owner->reaction_move;
        if(em0d_voice)s->runtime.entry->reaction_move=s;
        gh_actor_motion_status status;
        if (r602_front_hurt(s, p)) {
          s->reaction_sound = request;
          s->runtime.entry->reaction_move = s;
          status = motion->b.sound(motion->b.sound_context, &s->reaction_sound, &handle, &pc);
          s->runtime.entry->reaction_move = previous;
        } else
          status = r202_square ? r202_square_sound(s, &request, &handle, &pc)
                   : (em52_reaction || (!strike && dependency == 0x248 && r400_square_reaction(s, p)))
                       ? registered_front_hit_sound(s, &request, &handle, &pc)
                       : motion->b.sound(motion->b.sound_context, &request, &handle, &pc);
        if(em0d_voice)s->runtime.entry->reaction_move=previous;
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->state1_phase=9;
    }
    if(s->state1_phase==9||s->state1_phase==10){
        int triggered;
        const int em0d_voice=gh_r700_em0d_hurt_paid(&motion->b)||(gh_r205_carrier_small_bound(motion)||gh_r201_small_hurt_bound(motion));
        const gh_enemy202_move *previous=owner->reaction_move;
        if(em0d_voice)s->runtime.entry->reaction_move=s;
        const gh_actor_motion_status status=gh_enemy_recovery_0026f120(&s->recovery,
            &owner->object.view,motion->b.model,motion->b.sound,motion->b.sound_context,
            &init->random,&triggered,&pc);
        if(em0d_voice)s->runtime.entry->reaction_move=previous;
        if(status)return stop(s,pc?pc:0x26f120,status);
        s->state1_phase=9;
    }
    if(s->state1_phase==9){
        const gh_title_player_view *source=NULL;
        float target[3];
        if(gh_hitarea_object_last_hit_actor(body,&source)||!position(source?source:s->player,target))
            return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
        unsigned rank=heat_category(s);
        if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5f0,source?10:0);
        memcpy(p+0x5d0,target,12);
        if(strike){
            /* 43E750: rank one waits 999 without a draw. */
            uint32_t delay=999;
            if(rank>1){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                delay=draw%15u+(rank==2?20u:rank==5?10u:15u);
            }
            put(p+0x5f4,delay);
        }else if(triangle){
            uint32_t delay,short_wait;
            gh_game_mt next=init->random;
            if(gh_game_mt_next_0030f348(&next,&delay)||gh_game_mt_next_0030f348(&next,&short_wait))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            init->random=next;
            const int short_delay=short_wait%3u==0&&!init->heat[0x10]&&
                !(number(word(p+0x17cc))>0);
            put_half(p+0x568,short_delay?1:0);
            put(p+0x5f4,short_delay?20:delay%45+60-15*(rank>4?3:rank-1));
            put(p+0x600,0x41700000);
        }else{
            put(p+0x5f4,rank<3?15:10);
            put(p+0x600,0x40a00000);
            put(p+0x608,0x41a00000);
        }
        if(!strike)put(p+0x604,0x40000000);
        p[0x2f6]=1;
        s->state1_phase=11;
    }
    /* Reject a stale paused call before turning or advancing its sample.
     * 24E140 clears 568 and 24E168 skips the short wait during stun. */
    const int front_stun=triangle&&s->state1_phase>=11&&s->state1_phase<=16&&number(word(p+0x17cc))>0;
    const int boss_stun=boss_triangle&&front_stun;
    const int native_stun=native_front_take&&front_stun&&
        completed_registered_motion_call(s,0,2,0)&&bound_recovery_row(s,0x2364);
    const int arena_stun=arena_em0a&&front_stun&&(word(p+0x16d0)&0x80u)&&!p[0x17c3];
    const int card_stun=linked_front&&(front_stun||(s->state1_phase==25&&number(word(p+0x17cc))>0));
    const int devil_stun=devil&&triangle&&(front_stun||(s->state1_phase==25&&number(word(p+0x17cc))>0));
    if((native_stun||boss_stun||arena_stun||card_stun||devil_stun)&&(half(p+0x568)||
       !(native_stun?1:devil_stun?registered_devil_retained_reaction(s):
         card_stun?registered_front_stun_owner(s,p)&&registered_card_front_clip(s,p):
         arena_stun?registered_md2_front_stun_motion(s,p):registered_boss_front_stun_motion(s,p))||
       (word(p+0x2f4)!=0x00010101u&&(s->state1_phase<14||word(p+0x2f4)!=0x0f01u))))
        return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->state1_phase==11){
        uint32_t turn_frames=word(p+0x5f0);
        if(turn_frames){
            float actor[3],target[3],turn;
            memcpy(target,p+0x5d0,12);
            fenv_t env;
            const float yaw=number(word(p+0x104)),actor_rate=number(word(p+0x5a8));
            const float turn_rate=number(word((const uint8_t*)work+0x55c));
            if(!position(&owner->object.view,actor)||!isfinite(actor_rate)||!isfinite(turn_rate)||
                !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float base_cap=mul(actor_rate,0.3926991f);
            const float cap=triangle?base_cap:mul(base_cap,turn_rate);
            gh_player_target_status result=gh_player_target_angle_002da038(
                s->elf,s->elf_bytes,actor,target,yaw,cap,&turn,&pc);
            float next=result?0:add(yaw,turn);
            if(fesetenv(&env)||result)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,turn_frames-1);
            put(p+0x104,bits(next));
        }
        if(!triangle&&!strike)put_half(p+0x434,half(p+0x434)|8u);
        s->state1_phase=12;
    }
    if(s->state1_phase==12){
        if(!runtime->bindings->canonical_rate||(!strike&&p[0x2f7]))
            return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status){
#ifdef GH_NATIVE_STARTUP_QA
            if(!triangle&&r100_stamp8_square_front(s,p)){
                fprintf(stderr,"QA_R100_STAMP8_SQUARE_SAMPLE {\"clock\":%u,\"state\":%u,"
                    "\"flags434\":%u,\"begin_flags\":%u,\"mirror17c3\":%u,"
                    "\"step_stage\":%u,\"sequence_stage\":%u,\"sequence_index\":%u,"
                    "\"sequence_pending\":%u,\"sequence_flags\":%u,\"motion_offset\":%zu,"
                    "\"sequence_offset\":%zu,\"frames\":%u,\"tracks\":%u,\"header_flags\":%u,"
                    "\"start_bits\":%u,\"blend_frames\":%u,\"motion_flags\":%u,"
                    "\"canonical_md0\":%u,\"bound\":%u,\"complete\":%u,\"sequence_valid\":%u,"
                    "\"model_ready\":%u,\"parts_ready\":%u,\"part_count\":%u,"
                    "\"rate_bits\":%u,\"actor_rate_bits\":%u,"
                    "\"mt_index\":%u,\"pc\":\"%08X\",\"status\":%u}\n",
                    word((const uint8_t *)work+0x210),word(p+0x2f4),half(p+0x434),
                    gh_actor_motion_begin_flags(&motion->b),p[0x17c3],motion->step_stage,
                    motion->sequence_stage,motion->sequence_index,motion->sequence_pending,half(p+0x3ac),
                    motion->motion.offset,motion->sequence_offset,motion->motion.frames,motion->motion.count,
                    motion->motion.flags,motion->start_frame_bits,motion->blend_frames,motion->flags,1u,
                    motion->bound,motion->complete,motion->sequence_valid,motion->b.model->ready,
                    motion->b.model->parts_ready,motion->b.model->part_count,
                    bits(*runtime->bindings->canonical_rate),word(p+0x5a8),init->random.index,pc,(unsigned)status);
            }
#endif
            return stop(s,pc?pc:0x157c18,status);
        }
        s->state1_phase=ended?13:14;
    }
    /* Authenticate the live front clip again on continuation frames. */
    const int bound_em0a_square=registered_em0a_square&&positive_hp(p)&&!p[0x2f7]&&
        motion->complete&&(bound_recovery_row(s,0x9b0)||bound_recovery_row(s,0x9b8)||
                          bound_recovery_row(s,0x9c0));
    const int bound_md4_square=!triangle&&dependency==0x202&&registered_default_square_reaction(s,p)&&
        motion->complete&&(bound_recovery_row(s,0x774)||bound_recovery_row(s,0x77c));
    /* 24CD6C reaches the same 600 countdown on a short frontal clip.
     * Unlike 24E140, Square never clears or tests the old 568 value. */
    const int r105_square_stun=!triangle&&word(p+0x2f4)==0x10001&&
        number(word(p+0x17cc))>0&&r105_square_stun_clip(s,p);
    /* 24CD6C and 24E2BC both reach the 600 countdown in the second
     * EM04 wave. Check the issued short or long pair after 157C18,
     * when the old attack C1 has already been replaced. */
    const int arena_md1_paid = s->enemy && owner == &s->enemy->entry &&
                               motion == &s->enemy->motion.motion && r103_arena_em03(owner) &&
                               gh_r103_md1_stun_paid(&motion->b) && word(p + 0x17b4) == 3 &&
                               completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]);
    const int arena_md1_square = arena_md1_paid && !triangle && word(p + 0x2f4) == 0x10001u &&
                                 (bound_recovery_row(s, 0x774) || bound_recovery_row(s, 0x77c));
    const int arena_md1_front = arena_md1_paid && triangle && word(p + 0x2f4) == 0x10101u &&
                                (bound_recovery_row(s, 0x784) || bound_recovery_row(s, 0x78c));
    /* 24DA80 selects the long front pair independently of whether
     * the actual retained debit was ordinary3, amplified4 or6. */
    const int arena_md0_front = triangle && r101_arena_md0_square_owner(s, p) &&
                                gh_r103_md0_stun_paid(&motion->b) && word(p + 0x2f4) == 0x10101u &&
                                completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]) &&
                                (bound_recovery_row(s, 0x2e0) || bound_recovery_row(s, 0x2e8));
    const int arena_md0_square=!triangle&&r101_arena_md0_square_clip(s,p);
    const int em1a_square = !triangle && s->enemy && owner == &s->enemy->entry &&
                            motion == &s->enemy->motion.motion && word(p + 0x2f4) == 0x10001u &&
                            gh_r200_em1a_square_front_bound(motion);
    const int square_stun = r105_square_stun || ((em1a_square || arena_md1_square || arena_md0_square) &&
                                                 number(word(p + 0x17cc)) > 0);
    const int common_square_recovery =
        r203_em0b_square_response(s, p) || gh_r205_carrier_small_bound(motion) || em1a_square ||
        arena_md0_square || arena_md1_square || front_square || em56_front_reaction(s, p) || r602_front_hurt(s,p) || escort_hit ||
        boss_square || bound_em0a_square || bound_md4_square ||
        (!triangle && devil && registered_devil_retained_reaction(s));
    /* Matched24DA80 case1: a positive26F1D8 decrements600 before root
     * motion, including the frame270C78 selects010F. The extra positive-
     * resistance counter arm requires568; retain its unsupported boundary. */
    const int bound_front_stun=triangle&&positive_hp(p)&&
        number(word(p+0x17cc))>0&&!half(p+0x568)&&
        (arena_md0_front||arena_md1_front||native_stun||boss_stun||arena_stun||card_stun||devil_stun||registered_md2_front_stun_motion(s,p));
    if(s->state1_phase==13){
        if(number(word(p+0x17cc))>0){
          if (!strike && !gate_guard && !(triangle && arena_em0a) && !side_em00 && !side_em27_stun &&
              !r102_em03_stun && !bound_em0a_square && !square_stun && !bound_front_stun)
            return stop(s, 0x270c78, GH_ACTOR_MOTION_UNSUPPORTED);
          enemy_decision(p, 1, 0x0f, 0);
          s->state1_phase = strike || (triangle && (gate_guard || bound_front_stun)) ? 14 : 17;
        }else{
            const gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):
                choose_after_substate_002705d8(s,p);
            if(status)return status;
            /* At 24E2BC the new variant is read even when 2705D8
             * selected idle. 24E338 still consumes the wait, then
             * 24E578 applies the final root deltas on variant zero. */
            s->state1_phase=strike||((devil||strong_front)&&triangle&&!p[0x2f7])?14:17;
        }
    }
    const int stunned=triangle&&(arena_em0a||side_em27_stun||bound_front_stun)&&number(word(p+0x17cc))>0;
    if(triangle_wait&&!stunned&&s->state1_phase==14&&!word(p+0x5f4)){
        const float resistance=number(word(p+0x17cc));
        if(!isfinite(resistance)||resistance>0)
            return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=20;
    }
    if(triangle&&s->state1_phase>=20&&s->state1_phase<=24){
        gh_actor_motion_status status=triangle_zero_wait(s,p);
        if(status)return status;
    }
    if(!strike&&s->state1_phase==14&&number(word(p+0x17cc))>0){
      if (!gate_guard && !stunned && !side_em00 && !side_em27_stun && !r102_em03_stun &&
          !bound_em0a_square && !square_stun)
        return stop(s, 0x24ccf0, GH_ACTOR_MOTION_UNSUPPORTED);
      if (bound_front_stun || p[0x2f5] != 0x0f) {
        const float timer = number(word(p + 0x600)), rate = number(word(p + 0x5a8));
        fenv_t env;
        if (!isfinite(timer) || !isfinite(rate) || !set_round(&env, FE_TOWARDZERO))
          return stop(s, 0x24cd88, GH_ACTOR_MOTION_UNSUPPORTED);
        const float next = sub(timer, rate);
        if (fesetenv(&env) || !isfinite(next))
          return stop(s, 0x24cd88, GH_ACTOR_MOTION_CALLEE);
        put(p + 0x600, bits(next));
        if (next <= 0)
          enemy_decision(p, 1, 0x0f, 0);
      }
        /* Original24E330 updates waitB before either root service.
         * With 568 zero, 24E36C reaches 24E498. Positive stun then
         * branches to 24E57C without the modulo-12 draw at 24E4A8. */
        if(bound_front_stun&&word(p+0x5f4))put(p+0x5f4,word(p+0x5f4)-1);
        s->state1_phase=25;
    }
    if(s->state1_phase==14||s->state1_phase==25){
        if(gh_player_root_rotation_0014f9f0(&owner->object.view,work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=15;
    }
    if(s->state1_phase==15){
        if(gh_player_root_translation_0014f928(&owner->object.view,work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=16;
    }
    /* 24F550 clears the delay after both root deltas. The zero-wait
     * probe is the ordinary one, with no 604 timer on this path. */
    if(strike&&s->state1_phase==16&&(half(p+0x3ac)&0x10u))put(p+0x5f4,0);
    if((strike||common_square_recovery)&&s->state1_phase==16&&!word(p+0x5f4)){
        /* 20A/20B, 214/215 and 220 take the default arm and one modulo-12 draw. */
        const float resistance=number(word(p+0x17cc)),distance=number(word(p+0x618));
        const float cooldown=number(word(p+0x1740));
        if(!isfinite(resistance)||!isfinite(distance)||!isfinite(cooldown))
            return stop(s,0x24cf10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(resistance<=0){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->state1_phase=(draw%12==0&&distance<9&&!init->heat[0x10]&&
                p[0x17bb]&&cooldown<=0)?27:26;
        }
    }
    if((r104||(r202_square&&!escort_hit))&&!triangle&&s->state1_phase==16&&!word(p+0x5f4)&&
       number(word(p+0x17cc))<=0){
        const gh_actor_motion_status status=r104_frontal_recovery_0024cec8(s,p);
        if(status)return status;
    }
    if(s->state1_phase==27){
        gh_actor_motion_status status=triangle_recovery_00274238(s,p);
        if(status)return status;
    }
    if(s->state1_phase==26){
        int chosen;
        gh_actor_motion_status status=devil?devil_near_choice_00262aa8(s,p,0,&chosen):
            attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->state1_phase=chosen?17:16;
    }
    if(strike&&s->state1_phase==16){
        const uint32_t wait=word(p+0x5f4);
        if(wait)put(p+0x5f4,wait-1);
        s->state1_phase=17;
    }
    if(s->state1_phase==16){
        const uint32_t wait=word(p+0x5f4);
        if(!wait&&!triangle_wait&&!common_square_recovery&&!r104&&!r202_square&&!bound_front_stun)
            return stop(s,triangle?0x24e334:r104?0x24cec8:0x24cf10,GH_ACTOR_MOTION_UNSUPPORTED);
        const float timer=number(word(p+0x604)),rate=number(word(p+0x5a8));
        if(!isfinite(timer)||!isfinite(rate))return stop(s,0x24cfa4,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24cfa4,GH_ACTOR_MOTION_CALLEE);
        const float remaining=timer>0&&!init->heat[0x10]?sub(timer,rate):timer;
        if(fesetenv(&env)||!isfinite(remaining))return stop(s,0x24cfa4,GH_ACTOR_MOTION_UNSUPPORTED);
        if(wait&&!bound_front_stun)put(p+0x5f4,wait-1);
        put(p+0x604,bits(remaining));
        s->state1_phase=17;
    }
    if(rear&&s->state1_phase>=30){
        const gh_actor_motion_status status=advance_triangle_rear_0024e95c(s,p);
        if(status)return status;
    }
    if(s->state1_phase==17){
        /* 24C378 applies the same fade as 257E90's caller. When 26EA50
         * succeeds the original skips the ordinary camera opacity call. */
        s->substate67_stage=5;
        s->state1_phase=18;
    }
    if(s->state1_phase==19)return stop(s,0x24d0f0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(dependency==0x26a&&number(word(p+0x1704))<=0)
        return stop(s,0x276478,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_actor_motion_status fade=advance_fade_opacity(s,p,0);
    return fade?fade:advance_after_mode_handler(s,p);
}

/* 20C784 commits the registered counter-body Take to 1101. Runtime227
 * takes 442AE8 ->258DF8, the own MD0 5F8/600 scenery pair. The live
 * sender/Take certificate is needed only until 25909C replaces that C1. */
static int registered_balcony_body_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_entry *e=s->runtime.entry;
 if(!registered_balcony_unarmed(s,p)||invalid_registered_motion_witness(s)||
    !registered_own_motion_resource(s)||!same_wait_resource(s,e)||!positive_hp(p)||
    p[0x17c3]||p[0x2f7]||
    (s->state1_phase<=11&&(half(p+0x2f4)!=0x1101||p[0x2f6]>1)))return 0;
 const gh_actor_motion_call *call=&s->substate67_motion;
 if(s->state1_phase==7&&call->active&&!call->complete){
    const size_t row=s->reaction_resource_offset;
    return (row==0x5f8||row==0x600)&&s->wait_resource.owner&&
       gh_actor_motion_matches_pending_enemy_call(e,call,s->runtime.motion,row,row+4,0,3,0,1);
 }
 if(p[0x2f6]||s->state1_phase>=8||
    (s->state1_phase==7&&call->active&&call->complete))
    return completed_registered_motion_call(s,0,3,0)&&
       (bound_recovery_row(s,0x5f8)||bound_recovery_row(s,0x600));
 return !p[0x2f6]&&gh_enemy_registered_body_collateral_take(s->enemy);
}

static gh_actor_motion_status advance_scenery_reaction_00258d80(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_enemy_entry *entry=runtime->entry;
    gh_title_player_view *actor=&entry->object.view;
    gh_boot_work *work=entry->b.work;
    gh_actor_motion *motion=runtime->motion;
    uint32_t pc=0;
    if(s->state1_phase==6){
        if(p[0x2f6]){
            if(p[0x2f6]==1)s->state1_phase=10;
            else {s->state1_phase=15;s->substate67_stage=5;}
        }else{
            const gh_object_view *resource=&entry->resource;
            const uint32_t impact_power=word(p+0x17b4);
            const int em0a=word(p+0x564)==0x20a&&
                ((work->room==0x100&&!half(p+0x640)&&p[0x1650]==3&&(impact_power==0||impact_power==20))||
                 (work->room==0x101&&impact_power==10&&gh_enemy_registered_body_collateral_take(s->enemy))||
                 (impact_power==20&&(gh_enemy_devil_projectile_take(s->enemy)||
                  gh_enemy_registered_charge_body_take(s->enemy))));
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<(em0a?0xb04u:0x608u)||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x258d80,GH_ACTOR_MOTION_BOUNDS);
            uint32_t random;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&random))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            /* Original dependency020A dispatches to the AF4/AFC resource pairs. */
            /*442A60[21A-205] ->25904C selects1350/1358. */
            s->reaction_resource_offset=gh_r206_body_binding(&motion->b)?gh_jump_body_row(&motion->b)+((random&1u)?0:8):
                gh_r803_em2c_take19_binding(&motion->b)?((random&1u)?0x1350:0x1358):
                gh_enemy_r700_wave_body_retained(s->enemy)?
                  (word(p+0x564)==0x20d?((random&1u)?0xaf4:0xafc):((random&1u)?0xf24:0xf2c)):
                gh_r403_em06_resource(&motion->b,0x208)?((random&1u)?0x1778:0x1780):
                em0a?((random&1u)?0xaf4:0xafc):((random&1u)?0x5f8:0x600);
            s->state1_phase=7;
        }
    }
    if(s->state1_phase==7){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint8_t *row=entry->resource.bytes+s->reaction_resource_offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(row),word(row+4),0,3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->reaction_sound=(gh_motion_sound_request){.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)half(p+0x424)};
        s->state1_phase=8;
    }
    if(s->state1_phase==8){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t handle;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&s->reaction_sound,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->state1_phase=9;
    }
    if(s->state1_phase==9){
        const gh_hitarea_object *body=&runtime->hitareas->units[0];
        const gh_title_player_view *source=NULL;
        if(!runtime->hitareas->created[0]||word(p+0x698)||
            (!body->fallback&&(gh_hitarea_object_last_hit_actor(body,&source)||
              (!source&&word(body->bytes+0x34)))))
            return stop(s,0x2590c8,GH_ACTOR_MOTION_UNSUPPORTED);
        /* The native body owner and hit ledger represent +698 and body+34. */
        if(source){
            float target[3];
            if(!position(source,target))return stop(s,0x2590f4,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(p+0x5d0,target,12);
        }
        put(p+0x5f0,source?10:0);
        ++p[0x2f6];
        s->state1_phase=10;
    }
    if(s->state1_phase==10){
        const uint32_t turn_frames=word(p+0x5f0);
        if(turn_frames){
            float origin[3],target[3],turn;
            memcpy(target,p+0x5d0,12);
            const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
            const float turn_rate=number(word((const uint8_t *)work+0x55c));
            fenv_t env;
            if(!position(actor,origin)||!isfinite(rate)||!isfinite(turn_rate)||
                !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3ec90fdb)),turn_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(
                s->elf,s->elf_bytes,origin,target,yaw,cap,&turn,&pc);
            float next=status?0:add(yaw,turn);
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,turn_frames-1);
            put(p+0x104,bits(next));
        }
        s->state1_phase=11;
    }
    if(s->state1_phase==11){
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state1_phase=ended?12:13;
    }
    if(s->state1_phase==12){
        gh_actor_motion_status status=s->enemy?choose_after_substate_002705d8(s,p):
            choose_devil_002705d8(s,p);
        if(status)return status;
        s->state1_phase=13;
    }
    if(s->state1_phase==13){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=14;
    }
    if(s->state1_phase==14){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state1_phase=15;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Transport used by the existing fixed-0220 request. The selected dependency
 * is known to be 0220 before entering this host adapter; the draw still occurs. */
/* Both 2508D8 wall landings reach 25FE30 after the manager wait.
 * Keep the wall clip and retained Give19 bound to the same live actor. */
static int registered_take19_wall_transform(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->runtime.entry || !s->runtime.entry->b.work || !s->runtime.motion ||
      s->pending_ai_pc != 0x2508d8 || half(p + 0x2f4) != 0x401 || p[0x2f6] != 5 || half(p + 0x54a))
    return 0;
  if (s->runtime.entry->b.work->room == 0x701 &&
      (word(p + 0x564) == 0x225 || gh_r701_txe22a_wall(&s->runtime.motion->b)))
    return gh_r701_take19_owner(&s->runtime.motion->b) && registered_r702_take19_wall(s, p);
  return word(p + 0x564) == 0x279 && gh_r804_entry_binding(&s->runtime.motion->b) &&
         registered_late19_wall(s, p);
}
static int registered_take19_landing(const gh_enemy202_move *,const uint8_t *);
static int late_death_owner(const gh_enemy202_move *, const uint8_t *);
/*25E790 calls25FE30 after its own death C1, before the death voice.
 *Late authored owners and EM0D's native25E8D4 ACC/AD4 share that call. */
#include "game_actor_motion_r300_md2_square_death.h"
#include "game_actor_motion_r804_weak_square_death.h"
static int registered_native_death_transform(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.entry->object.view.bytes != p || s->dispatch_pc != 0x25e600 ||
      s->pending_ai_pc != 0x25e790 || s->death_phase != 3 || word(p + 0x2f4) != 2 || half(p + 0x54a) ||
      p[0x17c3] > 1 || !registered_motion(&s->runtime) || invalid_registered_motion_witness(s) ||
      !completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]))
    return 0;
  if (late_death_owner(s, p))
    return 1;
  /*443AC0[279-205] ->25E8D4 reaches this probe after the real
   *ACC/AD4 bind. Preserve manager/rank/ready-kind/MT decisions below. */
  if (gh_r804_weak_square_death_bound(s->runtime.motion)) {
    const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x443ac0u + 4u * (0x279u - 0x205u), 4);
    return leaf && word(leaf) == 0x25e8d4;
  }
  const uint32_t exchanged = word(p + 0x564);
  if (gh_r205_carrier_resource(&s->runtime.motion->b) && gh_r200_em28_death_bound(s->runtime.motion) &&
      !s->enemy->timers.held && !s->enemy->timers.room_weapon_handle &&
      (exchanged == 0x229 ? gh_enemy_timers_loose_chain_is_registered(&s->enemy->timers)
                          : !s->enemy->timers.loose)) {
    const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x443ac0u + 4u * (exchanged - 0x205u), 4);
    return leaf && word(leaf) == 0x25e8a0;
  }
  if ((exchanged == 0x229 || exchanged == 0x227) && gh_r200_em28_death_bound(s->runtime.motion) &&
      !s->enemy->timers.held && !s->enemy->timers.room_weapon_handle &&
      (exchanged == 0x229 ? gh_enemy_timers_loose_chain_is_registered(&s->enemy->timers)
                          : !s->enemy->timers.loose && word(p + 0x16c4) == 2)) {
    const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x443ac0u + 4u * (exchanged - 0x205u), 4);
    return leaf && word(leaf) == 0x25e8a0;
  }
  if ((gh_r101_md3_square_death_resource(&s->runtime.motion->b)||gh_em70_paid_death(&s->runtime.motion->b)) &&
      gh_r101_md3_square_death_row(s->runtime.motion)) {
    const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x443ac0u + 4u * (exchanged - 0x205u), 4);
    return leaf && word(leaf) == 0x25eabc;
  }
  /*443ADC[20C-205] ->25E8D4 reaches25FE30 immediately after
   *the genuine ACC/AD4 bind. Do not require its later landing marker
   *or consume another Take; the paid Square and original C1 persist. */
  if (gh_r301_em0c_square_death_paid(&s->runtime.motion->b) &&
      gh_r300_md2_square_death_bound(s->runtime.motion)) {
    const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x443ac0u + 4u * (0x20cu - 0x205u), 4);
    return leaf && word(leaf) == 0x25e8d4;
  }
  const gh_enemy_entry *e = s->runtime.entry;
  /* 443AD4 ->25E8D4 also reaches25FE30 after the R101 key
   * carrier's own ACC/AD4 standing death, not only253DE8/ABC. */
  if (e->request.dependency_kind == 0x20a && word(p + 0x564) == 0x20a &&
      gh_enemy_entry_model_is_r101_md2_carrier(s->runtime.motion->b.model) &&
      gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b) &&
      (word(p + 0x17b4) == 3 || word(p + 0x17b4) == 4 || word(p + 0x17b4) == 6) && word(p + 0x17ac) > 0 &&
      word(p + 0x17ac) <= word(p + 0x17b4) && !s->enemy->timers.held && !s->enemy->timers.loose &&
      !s->enemy->timers.room_weapon_handle && !s->enemy->timers.room_weapon_factory && !word(p + 0x708)) {
    const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x443ad4, 4);
    return leaf && word(leaf) == 0x25e8d4 && (bound_recovery_row(s, 0xacc) || bound_recovery_row(s, 0xad4));
  }
  if (e->request.dependency_kind != 0x20d || word(p + 0x564) != 0x20d ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      e->initialize.model.model.root.bytes != p || e->resource.file_extent < 0xadc ||
      word(p + 0x17b4) != 3 || !word(p + 0x17ac) || word(p + 0x17ac) > 3 || word(p + 0x424) ||
      s->enemy->timers.held || s->enemy->timers.loose || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_factory || word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) ||
      word(p + 0x6f0))
    return 0;
  const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x443ac0 + (0x20d - 0x205) * 4, 4);
  return leaf && word(leaf) == 0x25e8d4 && (bound_recovery_row(s, 0xacc) || bound_recovery_row(s, 0xad4));
}
static gh_actor_motion_status prepare_street_transform(gh_enemy202_move *s,const uint8_t *p,uint32_t flags,unsigned dependency)
{
    gh_enemy_entry *entry=&s->enemy->entry;
    float xyz[3];
    if(!position(&entry->object.view,xyz))return stop(s,0x260014,GH_ACTOR_MOTION_BOUNDS);
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 260054..8C: ordinary chapters >=3 keep all three original
     * remainder choices. The early street override does not apply R400. */
    if (!dependency) {
      const int wall_landed = registered_take19_wall_transform(s, p);
      if (!wall_landed && !registered_take19_landing(s,p) && !registered_native_death_transform(s,p) &&
          (entry->b.work->room != 0x400 || heat_category(s) != 1 || !r400_death_owner(s, p)))
        return stop(s, 0x260014, GH_ACTOR_MOTION_UNSUPPORTED);
      /*260054..8C: the resource remains220; its three MD dependencies
       * come from this one original draw.2600C0 only downgrades222 in
       * chapters below three; R804's native chapter byte is eight. */
      dependency = 0x220u + draw % 3u;
      if(((const uint8_t *)entry->b.work)[0x5b1]<3&&dependency==0x222)dependency=0x221;
    }
    s->death_transform_request=(gh_enemy_request){
        .object_kind=0x220,.dependency_kind=(uint16_t)dependency,.yaw_bits=word(p+0x104),
        .flags=flags,.entry_number=0xff
    };
    memcpy(s->death_transform_request.position_xyz,xyz,sizeof(xyz));
    entry->b.init->enemies[0x53e]=7;
#ifdef GH_NATIVE_STARTUP_QA
    fprintf(stderr,"QA_TRANSFORM_REQUEST {\"caller\":\"%08X\",\"parent\":%u,\"resource\":%u,"
        "\"dependency\":%u,\"flags\":%u,\"xyz_bits\":[%u,%u,%u],\"yaw_bits\":%u,"
        "\"draw\":%u,\"mt_index\":%u,\"manager53e\":%u}\n",
        s->pending_ai_pc,entry->handle,s->death_transform_request.object_kind,
        s->death_transform_request.dependency_kind,flags,word((const uint8_t *)xyz),
        word((const uint8_t *)xyz+4),word((const uint8_t *)xyz+8),s->death_transform_request.yaw_bits,
        draw,entry->b.init->random.index,entry->b.init->enemies[0x53e]);
#endif
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status prepare_fixed_220_request(gh_enemy202_move *s,const uint8_t *p,uint32_t flags)
{
    return prepare_street_transform(s,p,flags,0x220);
}

static gh_actor_motion_status disable_transform_take(gh_enemy202_move *s)
{
    gh_enemy_hitareas *areas=&s->enemy->hitareas;
    uint32_t frontier=0;
    if(!areas->created[0]||gh_hitarea_object_set_active_001fd668(&areas->units[0],0,&frontier))
        return stop(s,frontier?frontier:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
    return GH_ACTOR_MOTION_OK;
}

static int registered_md2_knockdown(const gh_enemy202_move *,const uint8_t *);
static int registered_combo_fall(const gh_enemy202_move *,const uint8_t *);

/* Only the fixed dependency path is bound here. The resource and prepared
 * request belong to the running parent across a suspended factory call. */
/* Both 250654 and the ground marker at 250770 call 25FE30.
 * By then 24F638 has released the previous recoil and bound its landing. */
static int md2_exhaustion_landed(const gh_enemy202_move *s,const uint8_t *p)
{
    /* 251A90 reaches the same decision after the wall landing. */
    if(s->pending_ai_pc==0x2508d8&&p[0x2f6]==5&&word(p+0x17b4)==5&&registered_md2_wall_motion(s,p))
        return (half(p+0x3ac)&0x10u)&&completed_interval_sample(s->runtime.motion,p,2);
    return (!s->pending_ai_pc||s->pending_ai_pc==0x24f638)&&s->enemy&&p[0x2f6]==3&&word(p+0x17b4)==5&&
        s->runtime.entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
        gh_actor_motion_bound_md2_exhaustion(s->runtime.motion);
}

/* 254308 and 250770 reach the same 25FE30 decision. The original
 * Take has expired by the 253DE8 landing marker. Use its own ABC. */
static int carrier_landed(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->pending_ai_pc==0x253de8&&word(p+0x2f4)==0x10701u&&
        !half(p+0x54a)&&word(p+0x17ac)>0&&word(p+0x17ac)<=12&&word(p+0x17b4)==12&&
        (half(p+0x3ac)&0x10u)&&registered_md2_knockdown(s,p)&&
        gh_enemy_entry_model_is_r101_md2_carrier(s->runtime.motion->b.model)&&
        completed_registered_motion_call(s,0,5,0)&&completed_fall_sample(s->runtime.motion,p);
}

/*25FE30 has no EM09 exclusion:25FEC0 excludes only220..223.
 * R702's original EM09 landing retains its real 24F638 Take19 C1. */
static int registered_take19_landing(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s && s->enemy && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
      s->pending_ai_pc == 0x254450 && p[0x2f6] == 3 &&
      gh_r301_em70_square_air_row(s->runtime.motion) == 0xebc && !invalid_registered_motion_witness(s) &&
      completed_interval_sample(s->runtime.motion, p, 2) && (half(p + 0x3ac) & 0x10u))
    return 1;
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
         s->pending_ai_pc == 0x24f638 && word(p + 0x2f4) == 0x30301u &&
         /* EM11's own E54/E5C landing uses two authored intervals.
          * Its original25FE30 wait/transform and F64/F6C death path
          * are the existing retained-Take19 route, including reward3D2. */
         (((gh_r501_em17_resource(&s->runtime.motion->b) || gh_r600_reinforcement_resource(&s->runtime.motion->b) ||
            gh_r605_em11_resource(&s->runtime.motion->b) || gh_r702_em09_binding(&s->runtime.motion->b) ||
            gh_r701_take19_owner(&s->runtime.motion->b) ||
            gh_r805_em4f_attack_binding(&s->runtime.motion->b) ||
            (gh_r803_em1c_take19_binding(&s->runtime.motion->b) ||
             gh_r803_native_take19_binding(&s->runtime.motion->b)) ||
            gh_r802_take19_binding(&s->runtime.motion->b)) &&
           gh_r702_19_bound_recoil(s->runtime.motion)) ||
          (gh_r804_entry_binding(&s->runtime.motion->b) && gh_late19_bound_recoil(s->runtime.motion))) &&
         gh_enemy_late_boss_19_retained(s->enemy, s->player) && !invalid_registered_motion_witness(s) &&
         same_wait_resource(s, s->runtime.entry) && !half(p + 0x54a) &&
         completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
         /* EM09 16C8 and EM79 A10 split the first 0208 interval at frame 12.
          * All five landing clips publish bit 10 through the final interval. */
         completed_interval_sample(s->runtime.motion, p,
                                   /* EM1D's 560, 16C8 and 1288 landing sequences also split an interval. */
                                   ((gh_r501_em17_resource(&s->runtime.motion->b) || gh_r600_reinforcement_resource(&s->runtime.motion->b) ||
                                     gh_r701_take19_owner(&s->runtime.motion->b) ||
                                     (gh_r803_em1c_take19_binding(&s->runtime.motion->b) ||
                                      gh_r803_native_take19_binding(&s->runtime.motion->b)) ||
                                     gh_r802_take19_binding(&s->runtime.motion->b))
                                        ? (bound_recovery_row(s, 0x560) || bound_recovery_row(s, 0x16c8) ||
                                           bound_recovery_row(s, 0x1288))
                                    : word(p + 0x564) == 0x209 ? bound_recovery_row(s, 0x16c8)
                                                               : bound_recovery_row(s, 0xa10))
                                       ? 3
                                       : 2) &&
         (half(p + 0x3ac) & 0x10u);
}

static gh_actor_motion_status registered_transform(gh_enemy202_move *s,uint8_t *p,
    uint32_t caller_flags,int *original_return)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    gh_game_init_state *manager=entry->b.init;
    const int wall_landed = caller_flags == 0x01000000u && registered_take19_wall_transform(s, p);
    const int take19_landed=caller_flags==0x01000000u&&registered_take19_landing(s,p);
    const int native_death=!caller_flags&&registered_native_death_transform(s,p);
    *original_return=0;
    if(!s->pending_transform_resource){
        /* 25FE70..90 allows one live devil through rank two, then two. 25FEC0
         * excludes the devil family, independent of the parent model. */
        const unsigned rank=heat_category(s);
        const int md1=word(p+0x564)==0x203&&caller_flags==0x01000000&&
            s->pending_ai_pc==0x253de8&&p[0x2f6]==1&&!half(p+0x54a)&&
            (half(p+0x3ac)&0x10u)&&registered_combo_fall(s,p)&&completed_fall_sample(s->runtime.motion,p);
        const int md2=word(p+0x564)==0x20a&&caller_flags==0x01000000&&
            entry->b.work&&!half(p+0x54a)&&
            (((entry->b.work->room==0x105||entry->b.work->room==0x101)&&md2_exhaustion_landed(s,p))||
             carrier_landed(s,p)||
             (entry->b.work->room==0x105&&s->pending_ai_pc==0x253de8&&p[0x2f6]==1&&
              registered_md2_knockdown(s,p)&&completed_registered_motion_call(s,0,5,0)));
        if (!s->enemy || entry != &s->enemy->entry || !manager || !entry->b.work ||
            entry->object.view.bytes != p || !entry->published || !registered_motion(&s->runtime) ||
            (entry->request.dependency_kind != word(p + 0x564) &&
         !(native_death && gh_em70_paid_death(&s->runtime.motion->b)) &&
         !(native_death && word(p+0x564)==0x229 && gh_r200_em28_death_bound(s->runtime.motion)) &&
         !(take19_landed && gh_r301_em70_square_air_resource(&s->runtime.motion->b)) &&
         !((take19_landed || wall_landed) && gh_r701_melee_resource(&s->runtime.motion->b,0x22a))) ||
            (word(p + 0x564) != 0x200 && !md2 && !md1 && !wall_landed && !take19_landed &&
             !(caller_flags == 0 && r400_death_owner(s, p)) && !native_death) ||
            !(word(p + 0x16d0) & 0x200u) || (word(p + 0x16d4) & 0x1000000u) || manager->enemies[0x53e] ||
            (rank != 1 && rank != 2 && rank != 3 &&
             !((wall_landed || take19_landed || native_death) && rank >= 1 && rank <= 5) &&
             !(md2 && rank == 5 && entry->b.work->room == 0x101)))
          return stop(s, 0x25fe30, GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t total=0;
        for(uint32_t dep=0x220;dep<=0x223;++dep){
            uint32_t count;
            if(gh_enemy_manager_count_dependency_002919c0(manager,dep,&count))
                return stop(s,0x2919c0,GH_ACTOR_MOTION_UNSUPPORTED);
            total+=count;
        }
        if(total>=(rank>2?2u:1u))return GH_ACTOR_MOTION_OK;
        uint32_t kind,frontier=0;
        if(gh_enemy_transform_ready_kind_0025ff90(entry->b.room_objects,&entry->b.resources,&kind,&frontier))
            return stop(s,frontier,GH_ACTOR_MOTION_UNSUPPORTED);
        if(kind==0xffff)return GH_ACTOR_MOTION_OK;
        s->pending_transform_resource=(uint16_t)kind;
    }
    const uint32_t kind=s->pending_transform_resource;
    if(kind!=0x220)return stop(s,kind==0x223?0x26010c:0x2601ac,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->transform_submit_stage){
        /* 26004C consumes one draw. 2600E0..260108 replaces the random
         * kind with 220 for rooms 101..105 below rank 5. */
        const unsigned rank=heat_category(s);
        const int top=rank==5&&entry->b.work->room==0x101&&
            (md2_exhaustion_landed(s,p)||carrier_landed(s,p));
        if(!wall_landed&&!take19_landed&&!native_death&&!(entry->b.work->room==0x400&&rank==1&&r400_death_owner(s,p))&&
           (entry->b.work->room<0x101||entry->b.work->room>0x105||(rank!=1&&rank!=2&&rank!=3&&!top)))
            return stop(s,0x260014,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t flags=caller_flags;
        if(flags==0x01000000&&(half(p+0x3ac)&0x200))flags=0x02000000;
        const gh_actor_motion_status status = prepare_street_transform(
            s, p, flags,
            /*2600E0 overrides the already-consumed modulo3 draw in
             * R101: rank5 keeps221, all lower ranks keep220. */
            (native_death && entry->b.work->room == 0x101) ? (rank == 5 ? 0x221u : 0x220u)
            : (wall_landed || take19_landed || native_death || entry->b.work->room == 0x400) ? 0u
            : top                                                                            ? 0x221
                                                                                             : 0x220);
        if(status)return status;
        s->transform_submit_stage=1;
    }
    if(s->transform_submit_stage==1){
        uint32_t pc=0;
        if(!s->devil_spawn)return stop(s,0x2905d0,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=s->devil_spawn(s->devil_spawn_context,s->enemy,
            &s->death_transform_request,&pc);
#ifdef GH_NATIVE_STARTUP_QA
        fprintf(stderr,"QA_TRANSFORM_FACTORY_RETURN {\"parent\":%u,\"status\":%u,\"frontier\":\"%08X\"}\n",
            entry->handle,(unsigned)status,pc);
#endif
        if(status)return stop(s,pc?pc:0x2905d0,status);
        s->transform_submit_stage=2;
    }
    if(s->transform_submit_stage==2){
        const gh_actor_motion_status status=disable_transform_take(s);
        if(status)return status;
        put(p+0x16d0,word(p+0x16d0)&~0x200u);
        s->transform_submit_stage=3;
    }
    *original_return=1;
    return GH_ACTOR_MOTION_OK;
}
