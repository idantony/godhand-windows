#include "../core/game_actor_motion_r301_em0c_grab.h"
#include "../core/game_actor_motion_r602_em64_grab.h"
#include "../core/game_actor_motion_r301_em71_grab.h"
static gh_actor_motion_status player_grab_00129718(void *context,const gh_enemy_actor *enemy,unsigned argument,uint32_t *frontier)
{
 gh_game_services*s=context;
 uint8_t*p=s->title_player.view.bytes;
 const int em27=original_em27_grab_attacker(s,enemy);
 /* Original2359EC writes4F00 then invokes129718 with arg4. Keep the
  * actual caught EMS/model and retained FEC/FF0 C1, not the old4B action. */
 const gh_actor_model *em71_model = enemy ? &enemy->entry.initialize.model.model : NULL;
 gh_enemy_ems_live em71_live = {0};
 const int em71_grab =
     argument == 4 && enemy && enemy->stage == 13 && enemy->entry.published && enemy->entry.handle &&
     enemy->entry.object.view.bytes && enemy->entry.object.view.size >= 0x1978 && s->b.work &&
     enemy->entry.b.work == s->b.work && enemy->entry.b.init == s->b.init && s->b.work->room == 0x301 &&
     enemy->motion.motion.b.model == em71_model &&
     em71_model->root.bytes == enemy->entry.object.view.bytes &&
     u32(enemy->entry.object.view.bytes + 0x2f4) == 0x4f00u &&
     (u32(enemy->entry.object.view.bytes + 0x3ac) & 1u) && gh_r301_em71_grab_row(&enemy->motion.motion) &&
     !gh_enemy_ems_live_at(s->enemies, enemy->entry.handle, &em71_live) && em71_live.enemy202 == enemy &&
     !em71_live.devil && em71_live.model == em71_model && em71_live.actor == &enemy->entry.object &&
     em71_live.move202 && em71_live.move202->runtime.entry == &enemy->entry &&
     em71_live.move202->runtime.motion == &enemy->motion.motion;
 const int balcony=enemy&&enemy->entry.b.init==s->b.init&&enemy->entry.b.work==s->b.work&&
     gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model);
 const int em27_escape=argument==0x1d&&(em27||balcony)&&(s->b.work->room==0x101||
     (enemy->entry.handle==s->player_grab_attacker&&enemy->entry.b.work==s->b.work&&
      (balcony||gh_enemy_entry_model_is_r105_em27(&enemy->entry.initialize.model.model))));
 const int r102_em00=r102_em00_grab_attacker(s,enemy);
 const int east_em00=r102_east_grab_attacker(s,enemy);
 const int west_em00=r102_area11_short_grab_attacker(s,enemy);
 const int canonical_short=enemy&&registered_short_grab_owner(s,enemy)&&
     gh_enemy_ems_default_short_grab_model(s->enemies,&enemy->entry.object.view)==&enemy->entry.initialize.model.model;
 const uint8_t *short_actor=canonical_short?enemy->entry.object.view.bytes:NULL;
 const int owned_escape=argument==0x1d&&canonical_short&&s->player_grab_attacker==enemy->entry.handle&&
     u32(short_actor+0x2f4)==0x01001d01u&&(int16_t)(u32(short_actor+0x568)&0xffffu)<1&&
     (u32(short_actor+0x3ac)&0x10u);
 const int owned_short =
     argument == 2 && registered_short_grab_owner(s, enemy) &&
     u32(enemy->entry.object.view.bytes + 0x2f4) == 0x4d00 &&
     (((s->b.work->room == 0x200 || s->b.work->room == 0x201) &&
       gh_r200_em00_short_catch_bound(&enemy->motion.motion)) ||
      (s->b.work->room != 0x200 && s->b.work->room != 0x201 && s->b.work->room != 0x402 && s->b.work->room != 0x408 &&
       s->b.work->room != 0x700 && s->b.work->room != 0x701 && s->b.work->room != 0x802) ||
      (s->b.work->room != 0x200 && s->b.work->room != 0x201 &&
       gh_actor_motion_matches_enemy_call(&enemy->entry, &enemy->motion.motion, 0, 1, 0) &&
       enemy->motion.motion.blend_frames == 10 && !enemy->motion.motion.flags &&
       enemy->motion.motion.motion.offset == u32(enemy->entry.resource.bytes + 0x50c) &&
       (enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x510) ||
        enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x514))));
 const int west_stamp31=r100_west_em00_grab_attacker(s,enemy);
#ifdef GH_NATIVE_STARTUP_QA
 qa_r100_normal_grab_owner(s,enemy,argument,
     argument==3?registered_default_long_grab_attacker(s,enemy):west_stamp31);
#endif
 if(argument==0x1d&&enemy&&enemy->entry.request.object_kind==0x202&&
    enemy->entry.request.dependency_kind==0x200&&enemy->entry.object.view.bytes&&
    enemy->entry.object.view.size>=0x568&&u32(enemy->entry.object.view.bytes+0x564)==0x200&&
    (enemy->entry.handle||enemy->entry.initialize.model.model.enemy_entry)&&
    !canonical_short&&!r102_em00&&!east_em00&&!west_em00&&!west_stamp31){
  *frontier=0x129718;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const int arena=r103_grab_attacker(s,enemy,0x200);
 const int arena_em03=r103_grab_attacker(s,enemy,0x203);
 const int boss_em14=r103_grab_attacker(s,enemy,0x214);
 const int boss_em15=r103_grab_attacker(s,enemy,0x215);
 const int canonical_long=registered_default_long_grab_attacker(s,enemy);
 const int long_grab=canonical_long||
     r102_area11_grab_attacker(s,enemy)||r101_side_long_grab_attacker(s,enemy);
 if(argument==3&&enemy&&(enemy->entry.request.dependency_kind==0x202||
    (enemy->entry.request.object_kind==0x202&&enemy->entry.request.dependency_kind==0x203))&&
    (enemy->entry.handle||enemy->entry.initialize.model.model.enemy_entry)&&!canonical_long){
  *frontier=0x129718;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 /*439FE0[24F/20C-202]->23593C: argument0 uses PL00 class1/08.
  *The caught actor retains the originalC5C C1 until4C initialization. */
 const int em4f_grab = argument == 0 && enemy && enemy->entry.b.work == s->b.work &&
                       enemy->entry.b.init == s->b.init && enemy->stage == 13 && enemy->entry.published &&
                       (gh_r805_em4f_attack_binding(&enemy->motion.motion.b) ||
                        gh_r702_md2_binding(&enemy->motion.motion.b) ||
                        gh_r506_md2_grab_resource(&enemy->motion.motion.b)) &&
                       u32(enemy->entry.object.view.bytes + 0x2f4) == 0x4c00u &&
                       gh_actor_motion_matches_enemy_call(&enemy->entry, &enemy->motion.motion, 0, 1, 0) &&
                       enemy->motion.motion.blend_frames == 10 &&
                       enemy->motion.motion.motion.offset == u32(enemy->entry.resource.bytes + 0xc5c) &&
                       (enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0xc60) ||
                        enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0xc64));
 const int r301_md2_grab = argument == 0 && enemy && enemy->entry.b.work == s->b.work &&
                           enemy->entry.b.init == s->b.init && enemy->stage == 13 &&
                           enemy->entry.published &&
                           u32(enemy->entry.object.view.bytes + 0x2f4) == 0x4c00u &&
                           gh_r301_em0c_grab_bound(&enemy->motion.motion);
 const int em0a_grab = r301_md2_grab || em4f_grab || r102_gate_em0a_grab_attacker(s, enemy) ||
                       r103_grab_attacker(s, enemy, 0x20a) ||
                       (argument == 0 && enemy && enemy->entry.b.work == s->b.work &&
                        gh_enemy_entry_model_is_md2_grab_lender(&enemy->entry.initialize.model.model) &&
                        u32(enemy->entry.object.view.bytes + 0x2f4) == 0x4c00);
 const int em42_grab = argument == 20 && enemy && enemy->entry.b.work == s->b.work &&
                       s->b.work->room == 0x607 && enemy->entry.request.object_kind == 0x242 &&
                       gh_enemy_stage6_is_cem00_entry(&enemy->entry.request, s->b.work->room) &&
                       gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model) &&
                       enemy->entry.object.view.bytes && enemy->entry.object.view.size >= 0x1944 &&
                       u32(enemy->entry.object.view.bytes + 0x2f4) == 0x5b00 &&
                       (u32(enemy->entry.object.view.bytes + 0x564) == 0x242 ||
                        u32(enemy->entry.object.view.bytes + 0x564) == 0x243) &&
                       enemy->entry.resource.file_extent_known &&
                       enemy->entry.resource.file_extent >= 0x36d0 &&
                       gh_actor_motion_matches_enemy_call(&enemy->entry, &enemy->motion.motion, 0, 1, 0) &&
                       enemy->motion.motion.blend_frames == 10 &&
                       enemy->motion.motion.motion.offset == u32(enemy->entry.resource.bytes + 0x36c4) &&
                       (enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x36c8) ||
                        enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x36cc));
 /*235994 passes21 after the real33C0 catch sampled its flag1 window.
  *41CE10[21] selects129854, PL00 class1/mode1D. This publishes only
  *the original receiver; it does not borrow a different hold controller. */
 const int em64_grab = argument == 21 && enemy && enemy->entry.b.work == s->b.work &&
                       enemy->entry.b.init == s->b.init && enemy->stage == 13 && enemy->entry.published &&
                       enemy->entry.object.view.bytes && enemy->entry.object.view.size >= 0x1944 &&
                       enemy->motion.motion.b.model == &enemy->entry.initialize.model.model &&
                       enemy->entry.initialize.model.model.root.bytes == enemy->entry.object.view.bytes &&
                       u32(enemy->entry.object.view.bytes + 0x2f4) == 0x5d00u &&
                       (u32(enemy->entry.object.view.bytes + 0x3ac) & 1u) &&
                       gh_r602_em64_grab_row(&enemy->motion.motion);
 const int em56_grab =
     argument == 19 && enemy && enemy->entry.b.work == s->b.work && enemy->entry.b.init == s->b.init &&
     enemy->entry.published && gh_r406_ranged_binding(&enemy->motion.motion.b) &&
     enemy->entry.object.view.bytes &&
     (u32(enemy->entry.object.view.bytes + 0x2f4) & 0xffffffu) == 0x5a00u &&
     enemy->motion.motion.complete && enemy->motion.motion.sequence_valid &&
     enemy->entry.resource.file_extent >= 0x2be4 &&
     enemy->motion.motion.motion.offset == u32(enemy->entry.resource.bytes + 0x2bd8) &&
     (enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x2bdc) ||
      enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x2be0)) &&
     enemy->entry.object.view.bytes[0x2f7] <= 1;
 /* 439FE0[265-202] -> 2359C0. Verify the same issued 39D0
  * approach before publishing 41CE10[17] -> 12986C (01/1F). */
 const int em65_grab = argument == 0x17 && enemy && enemy->entry.b.work == s->b.work &&
                       enemy->entry.b.init == s->b.init && enemy->entry.published &&
                       enemy->entry.object.view.bytes &&
                       gh_enemy_r704_model(&enemy->entry.initialize.model.model) &&
                       enemy->motion.motion.b.model == &enemy->entry.initialize.model.model &&
                       u32(enemy->entry.object.view.bytes + 0x2f4) == 0x5e00u &&
                       gh_actor_motion_matches_enemy_call(&enemy->entry, &enemy->motion.motion, 0, 1, 0) &&
                       enemy->motion.motion.blend_frames == 10 && !enemy->motion.motion.flags &&
                       enemy->entry.resource.file_extent >= 0x39dc &&
                       enemy->motion.motion.motion.offset == u32(enemy->entry.resource.bytes + 0x39d0) &&
                       (enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x39d4) ||
                        enemy->motion.motion.sequence_offset == u32(enemy->entry.resource.bytes + 0x39d8));
 /*41CE10[8] ->1297B8 selects original PL00 class1/10. Keep the
  * genuine EM76 approach receipt until237078 binds the paired hold. */
 const gh_late_boss *native276_profile =
     enemy ? gh_late_take_profile(&enemy->entry.initialize.model.model) : NULL;
 const int native276_grab =
     argument == 8 && native276_profile && native276_profile->dependency == 0x276 &&
     enemy->entry.b.work == s->b.work && enemy->entry.b.init == s->b.init && enemy->entry.published &&
     enemy->stage == 13 && u32(enemy->entry.object.view.bytes + 0x2f4) == 0x5300u &&
     gh_actor_motion_matches_enemy_call(&enemy->entry, &enemy->motion.motion, 0, 1, 0) &&
     gh_r700_native_grab_parameters(&enemy->motion.motion.b, enemy->motion.motion.motion.offset,
                                    enemy->motion.motion.sequence_offset, 0,
                                    enemy->motion.motion.blend_frames, enemy->motion.motion.flags);
 const int em25_far=r702_far_grab_lender(s,enemy,argument);
 const int r200_pair=r200_em1a_pair_catch(s,enemy,argument);
 const int em26_grab=r701_em26_pair_catch(s,enemy,argument);
 const int em79_grab=r804_grab_lender(s,enemy,argument);
 const int shield=argument==15&&gh_r203_shield_catch(enemy)&&
     enemy->entry.b.init==s->b.init&&enemy->entry.b.work==s->b.work;
 const int charge=argument==10&&r203_charge_grab(s,enemy);
 const int em0f64_grab=r700_em0f64_catch(s,enemy,argument);
 const int r202=enemy&&enemy->entry.b.work==s->b.work&&gh_actor_motion_r202_paired_lender(&enemy->entry.initialize.model.model)&&gh_actor_motion_bound_r202_grab(&enemy->motion.motion);
 const int r104=enemy&&gh_enemy203_is_r104_entry(&enemy->entry.request,s->b.work->room);
 if (!p || s->title_player.view.size < 0x1660 ||
     (s->b.work->room != 0x100 && !em27 && !r102_em00 && !east_em00 && !west_em00 && !owned_short &&
      !owned_escape && !long_grab && !arena && !arena_em03 && !em0a_grab && !boss_em14 && !boss_em15 &&
      !r104 && !r202 && !em42_grab && !em56_grab && !em79_grab && !em25_far && !charge && !shield &&
      !em71_grab && !em26_grab && !em65_grab && !em64_grab && !native276_grab && !em0f64_grab && !r200_pair) ||
     !enemy || enemy->entry.b.init != s->b.init || !enemy->entry.published ||
     (s->b.work->room == 0x100 && enemy->entry.request.entry_number == 31 && !west_stamp31)) {
   *frontier = 0x129718;
   return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const uint8_t*attacker=enemy->entry.object.view.bytes;
 if(!attacker||enemy->entry.object.view.size<0x642||attacker[0x641]){
  *frontier=0x129718;
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 unsigned selector;
 const uint32_t dependency=u32(attacker+0x564);
 if(argument==0&&(dependency==0x20a||em4f_grab||r301_md2_grab)&&enemy->entry.object.view.size>0x1650&&
    (em0a_grab||(!attacker[0x640]&&attacker[0x1650]==3))&&
    !attacker[0x2f4]&&attacker[0x2f5]==0x4c)selector=8;
 /* 41CE10[15] ->1297E8 writes PL00 class1/14, then uses the same
  *126770 abort/cooldown/manager minimum and native attacker handle. */
 else if(shield)selector=0x14;
 /*Original41CE10[4] is129788: class1/0C, not the EM0A9 receiver. */
 else if(em71_grab||em26_grab)selector=0xc;
 /* 41CE10[12,14] ->1297C4,1297DC. */
 else if(em79_grab)selector=argument==14?0x13:0x11;
 /*41CE10[16/17] ->1297F4/129800: native PL00 class1/15 or16. */
 else if(r200_pair)selector=argument==16?0x15u:0x16u;
 else if(em25_far)selector=0x16;
 /*41CE10[19] ->129818: PL00 state01/18;235938 copies variant. */
 else if(native276_grab)selector=0x10;
 else if(em65_grab)selector=0x1f;
 else if(em64_grab)selector=0x1d;
 else if(em56_grab)selector=0x18;
 /* 41CE10[20] ->129824 writes state01/19. */
 else if(em42_grab)selector=0x19;
 /* 41CE10[10] -> 12983C, PL00 state 01/1B. */
 else if(charge)selector=0x1b;
 else if(em0f64_grab)selector=0x1a;
 /* EM03's original 235968 passes argument 1 and selects player state 01/09. */
 else if(argument==1&&((r104&&dependency==0x250)||(r202&&dependency==0x251))&&!attacker[0x2f4]&&attacker[0x2f5]==0x4c&&
         !attacker[0x2f6]&&!attacker[0x2f7])selector=9;
 else if(argument==7&&boss_em15&&!attacker[0x2f4]&&attacker[0x2f5]==0x52&&
         !attacker[0x2f6]&&!attacker[0x2f7])selector=0xf;
 else if(argument==2&&(owned_short||(dependency==0x200&&attacker[0x640]==20)||r102_em00||em27||arena||
         (west_stamp31&&u32(attacker+0x2f4)==0x4d00)||
         ((east_em00||west_em00)&&!attacker[0x2f4]))&&attacker[0x2f5]==0x4d)selector=0xa;
 else if(argument==3&&((dependency==0x203&&attacker[0x640]==19)||
         ((long_grab||arena_em03||r100_wave_em02_grab_attacker(s,enemy))&&!attacker[0x2f4])||
         (boss_em14&&!attacker[0x2f4]&&!attacker[0x2f6]&&!attacker[0x2f7]))&&
         attacker[0x2f5]==0x4e)selector=0xb;
 else if(argument==0x1d&&
         (owned_escape||(!canonical_short&&((dependency==0x200&&(arena||attacker[0x640]==20||
           (west_stamp31&&u32(attacker+0x2f4)==0x01001d01u&&
            (int16_t)(u32(attacker+0x568)&0xffffu)<1&&(u32(attacker+0x3ac)&0x10u))||
           ((r102_em00||east_em00||west_em00)&&attacker[0x2f7]==1)))||
          (em27_escape&&attacker[0x2f7]==1))))&&
         attacker[0x2f4]==1&&attacker[0x2f5]==0x1d&&
         ((p[0x2f4]==1&&p[0x2f5]==0xa)||
          (s->soft_player_abort.active&&p[0x2f4]==0&&p[0x2f5]==0x39)))selector=0x39;
 else{
  *frontier=0x129718;
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 if(em27&&s->b.voices){
  const gh_voice_status voice=gh_se_voice_bind_external_adx(s->b.voices,s->b.assets->dvd->disc,
      s->b.sound_control,s->b.boot_elf,s->b.boot_elf_bytes);
  if(voice){
   *frontier=gh_se_voice_frontier(s->b.voices);
   if(!*frontier)*frontier=0x2ca34c;
   return voice==GH_VOICE_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
  }
 }
 if((owned_escape||em27_escape)&&selector==0x39&&!gh_enemy_ems_begin_em27_escape(s->enemies,enemy->entry.handle,
      &enemy->entry.object.view,&s->title_player.view)){
  *frontier=0x129718;
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 p[0x2f4]=argument==0x1d?0:1;p[0x2f5]=(uint8_t)selector;p[0x2f6]=p[0x2f7]=0;
 gh_soft_event_status status=room_soft_player_abort(s,frontier);
 if(status)return status==GH_SOFT_EVENT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
 const uint32_t cooldown=0x40a00000;
 memcpy(p+0x54c,&cooldown,4);
 /* 126770 already cleared +1620, so the second SeStop sees handle zero. */
 uint8_t*manager=s->b.init->enemies;
 manager[0x53c]=2;
 const int32_t minimum=2;
 int32_t count;
 memcpy(&count,manager+0x514,4);
 if(count<minimum)memcpy(manager+0x514,&minimum,4);
 s->player_grab_attacker=enemy->entry.handle;
 s->player_grab_escape_stamp=selector==0x39?attacker[0x640]:0xff;
 return GH_ACTOR_MOTION_OK;
}
