#include "game_actor_motion_r301_armed47.h"
gh_actor_motion_status gh_enemy_attack_area_00260b30(gh_enemy202_move *s)
{
    if(!s||!s->runtime.entry||!s->runtime.entry->object.view.bytes||
       s->runtime.entry->object.view.size<0x1898||!s->runtime.entry->b.work||
       !s->runtime.entry->b.pools||!s->runtime.entry->b.init||
       !s->runtime.hitareas||!s->runtime.motion||
       !s->runtime.hitareas->b.pairs||!s->runtime.hitareas->b.math)
        return GH_ACTOR_MOTION_ARGUMENT;
    s->frontier=0;
    uint8_t *p=s->runtime.entry->object.view.bytes;
    const unsigned hit_flags=half(p+0x3ac)&3u;
    if(!hit_flags)return GH_ACTOR_MOTION_OK;
    const unsigned params=hit_flags&2u?0x1884:0x1870;
    const unsigned profile=word(p+params);
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_move_actor *runtime=&s->runtime;
    /* 260B30 consumes the active Give. Validate its published clip
     * and the actual hand, also for a direct call outside Move. */
    const int md1_weapon_swing =
        registered_armed_md1(s, p) && equipped_resource_matches(s) && p[0x17c3] <= 1 &&
        gh_actor_motion_matches_enemy_call(runtime->entry, runtime->motion, 2, 1, 0) &&
        ((s->pending_ai_pc == 0x21fd50 &&
          gh_armed_combo_give_matches(runtime->motion->b.model, word(p + params + 8), 0x111)) ||
         (s->pending_ai_pc == 0x233738 &&
          gh_armed_sweep_give_matches(runtime->motion->b.model, word(p + params + 8), 0x140)));
    const int r102_weapon_swing=enemy&&(r102_armed_em00(enemy,p)||
        (r102_armed_em27(enemy,p)&&(s->pending_ai_pc==0x21fd50||
         (s->pending_ai_pc==0x233738&&gh_om363_sweep_give_matches(
             &enemy->entry.initialize.model.model,word(p+params+8))))))&&
        ((profile==0x12&&s->pending_ai_pc==0x233738)||
         ((profile==0x12||profile==0x13)&&s->pending_ai_pc==0x21fd50));
    const uint16_t cue=half(p+params+16);
    const unsigned em64_row=r602_em64_attack_owner(s,p,1)?gh_r602_em64_attack_row(runtime->motion):0;
    const int em64_box=em64_row&&profile==(em64_row==0x328c?0x33u:0x36u)&&
      word(p+params+4)==80&&word(p+params+8)==0x3e&&word(p+params+12)==UINT32_MAX&&!cue;
    const unsigned em64_reverse_row =
        r602_reverse44_owner(s, p, 1) ? gh_r602_em64_reverse_row(runtime->motion) : 0;
    const unsigned em64_reverse_count =
        (em64_reverse_row == 0x32c4 || em64_reverse_row == 0x32d0)
            ? 2u
            : (em64_reverse_row == 0x32f4 &&
                       runtime->motion->sequence_offset == word(runtime->motion->b.resource + 0x32fc)
                   ? 0u
                   : 1u);
    const int em64_reverse_box =
        em64_reverse_row &&
        profile == ((em64_reverse_row == 0x32c4 || em64_reverse_row == 0x32d0) ? 0x35u : 0x34u) &&
        word(p + params + 4) == 60 && word(p + params + 8) == 0x3e && word(p + params + 12) == UINT32_MAX &&
        !cue && completed_interval_sample(runtime->motion, p, em64_reverse_count);
    const int native276_give=r700_native15_give(s,p,params)||r700_native16_give(s,p,params);
    const int native276_fist=native276_give&&(profile==0x26||profile==0x27||profile==0x28||profile==0x2a);
    const unsigned equipped=enemy&&registered_em02_equipped_owner(s,p)&&equipped_resource_matches(s)?
        gh_enemy_timers_weapon_kind(&enemy->timers):0;
    const int r100_weapon_swing=equipped&&
        (((profile==0x12||profile==0x13)&&s->pending_ai_pc==0x21fd50&&cue==(equipped==0x368?0x111:equipped==0x362?0x112:0x11d))||
         (profile==0x12&&s->pending_ai_pc==0x233738&&cue==(equipped==0x362?0x141:0x142)));
    const int r702_weapon_swing =
        s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 186 && r702_armed_owner(s, p) &&
        half(p + 0x2f4) == 0x1600 && !p[0x2f7] && (p[0x2f6] == 3 || p[0x2f6] == 5 || p[0x2f6] == 7) &&
        cue == 0x111 && !word(p + params + 12) &&
        ((profile == 0x13 && word(p + params + 4) == 20 && word(p + params + 8) == 0x3a) ||
         (profile == 0x12 && word(p + params + 4) == 40 && word(p + params + 8) == 0x3b)) &&
        completed_registered_motion_call(s, 0, p[0x2f6] == 3 ? 5 : 2, 2u * p[0x17c3]) &&
        gh_r702_native_parameters(&runtime->motion->b, runtime->motion->motion.offset,
                                  runtime->motion->sequence_offset, 0, p[0x2f6] == 3 ? 5 : 2,
                                  2u * p[0x17c3]);
    const int r702_weapon_sweep =
        s->pending_ai_pc == 0x233738 && s->substate67_stage == 186 && r702_armed_owner(s, p) &&
        word(p + 0x2f4) == 0x14700u && profile == 0x12 && cue == 0x140 && !word(p + params + 12) &&
        completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
        ((bound_recovery_row(s, 0x474) && word(p + params + 4) == 60 && word(p + params + 8) == 0x3b) ||
         (bound_recovery_row(s, 0x4a4) && word(p + params + 4) == 40 && word(p + params + 8) == 0x3a));
    const int r804_side_weapon=s->pending_ai_pc==0x2349f8&&s->substate67_stage==219&&
      word(p+0x2f4)==0x14a00u&&gh_r804_side4a_pair(runtime->motion)&&profile==0x12&&
      word(p+params+4)==40&&word(p+params+8)==0x3a&&!word(p+params+12)&&cue==0x112;
    /* The same443FF0[12/13] box leaves consume R204's real3B7
     *20/40 combination or60/40 exchange. Keep both parameter slots exact. */
    const int r204_armed_owner = enemy && runtime->entry == &enemy->entry &&
                                 runtime->motion == &enemy->motion.motion && s->substate67_stage == 186 &&
                                 (gh_r204_3b7_armed_bound(runtime->motion)||
                                  gh_r607_3b7_row(runtime->motion)) && !word(p + params + 12);
    const int r204_combination = r204_armed_owner && s->pending_ai_pc == 0x21fd50 &&
                                 half(p + 0x2f4) == 0x1600 &&
                                 (p[0x2f6] == 3 || p[0x2f6] == 5 || p[0x2f6] == 7) && cue == 0x11d &&
                                 ((params == 0x1870 && profile == 0x13 && word(p + params + 4) == 20 &&
                                   word(p + params + 8) == 0x3a) ||
                                  (params == 0x1884 && profile == 0x12 && word(p + params + 4) == 40 &&
                                   word(p + params + 8) == 0x3b));
    const int r204_exchange =
        r204_armed_owner && s->pending_ai_pc == 0x233738 && half(p + 0x2f4) == 0x4700 && p[0x2f6] == 1 &&
        profile == 0x12 && cue == 0x142 &&
        ((bound_recovery_row(s, 0x474) && word(p + params + 4) == 60 && word(p + params + 8) == 0x3b) ||
         (bound_recovery_row(s, 0x4a4) && word(p + params + 4) == 40 && word(p + params + 8) == 0x3a));
    /*233830's real368 sweep uses443FF0[13]->261824: the same
     *688 box path, offset(0,1/scale,.75),size(2,.3,2). */
    const int r301_368_sweep =
        enemy && s->pending_ai_pc == 0x233738 && s->substate67_stage == 186 &&
        runtime->entry == &enemy->entry && runtime->motion == &enemy->motion.motion &&
        runtime->timers == &enemy->timers && gh_r301_armed47_bound(runtime->motion) &&
        word(p + 0x2f4) == 0x14700u && !p[0x17c3] && profile == 0x13 && cue == 0x111 &&
        word(p + params + 4) == 60 && word(p + params + 8) == 0x3b && !word(p + params + 12) &&
        !memcmp(p + 0x1870, p + 0x1884, 18) && completed_interval_sample(runtime->motion, p, 4);
    const int weapon_swing = r301_368_sweep || r100_weapon_swing || md1_weapon_swing ||
                             r102_weapon_swing || r702_weapon_swing || r702_weapon_sweep ||
                             r804_side_weapon || r204_combination || r204_exchange;
    const int opening_em0a=runtime->entry->b.work->room==0x100&&word(p+0x564)==0x20a&&
        !half(p+0x640)&&p[0x1650]==3;
    const int em0a_long_kick=(opening_em0a||r102_gate_em0a(runtime->entry->b.work,p)||
        r103_arena_em0a(runtime->entry)||(profile==12&&!cue&&registered_md2_long_kick(s,p)))&&
        p[0x2f5]==0x15&&word(p+params+4)==15&&word(p+params+8)==0x37;
    const int boss_long_kick=s->pending_ai_pc==0x22fae0&&r103_arena_boss(runtime->entry)&&
        p[0x2f5]==0x17&&p[0x2f7]<=1&&word(p+params+4)==20&&word(p+params+8)==0x3e&&!cue;
    const int long_kick=profile==12&&!p[0x2f4]&&p[0x2f6]==1&&
        word(p+params+12)==UINT32_MAX&&(em0a_long_kick||boss_long_kick);
    const int arena_slide=profile==10&&s->pending_ai_pc==0x2236e8&&
        (r103_arena_em0a(runtime->entry)||em0a_slide_motion_owner(s,p))&&word(p+params+4)==40&&word(p+params+8)==0x41&&
        !word(p+params+12)&&half(p+params+16)==0xf5;
    const int charge=profile==10&&s->pending_ai_pc==0x224090&&
        charge_owner_00224090(runtime->entry,p)&&
        word(p+params+4)==40&&word(p+params+8)==0x42&&
        !word(p+params+12)&&cue==0xf5;
    const int em56_paired_charge =
        profile == 10 && s->pending_ai_pc == 0x22fae0 && gh_r406_ranged_binding(&runtime->motion->b) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && p[0x2f5] == 0x17 &&
        p[0x2f6] == 1 && word(p + params + 4) == 60 && word(p + params + 8) == 0x3e &&
        word(p + params + 12) == UINT32_MAX && !cue && bound_recovery_row(s, 0x2670) &&
        completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]);
    const int em79_pair = s->pending_ai_pc == 0x22fae0 && gh_r804_entry_binding(&runtime->motion->b) &&
                          registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
                          word(p + 0x2f4) == 0x11700u &&
                          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
                          !word(p + params + 12) && cue == 0xf5 && word(p + params + 4) == 40;
    const int em79_charge =
        em79_pair && profile == 10 &&
        ((bound_attack_pair(s, (const uint16_t[]){0x203c}, 1) && word(p + params + 8) == 0x43) ||
         (bound_attack_pair(s, (const uint16_t[]){0x2048}, 1) && word(p + params + 8) == 0x3e));
    /*The same strict row/descriptor/interval proof as15, with17's
     *own authored40/60 combinations and both issued SEQ alternatives. */
    const int native276_pair=r700_native17_give(s,p,params);
    const int em60_charge = profile == 50 && s->pending_ai_pc == 0x224090 &&
                            gh_em60_charge1a_bound(runtime->motion) && half(p + 0x2f4) == 0x1a00 &&
                            !p[0x2f7] && word(p + params + 4) == 60 && word(p + params + 8) == 0x43 &&
                            !word(p + params + 12) && cue == 0xf5;
    /*2261C8's40/0A/3E/0/F5 is the original26125C box. The
     * issued candidate survives changes in the player's Heat category. */
    int r104_20 = 0;
    if (enemy && profile == 10 && s->pending_ai_pc == 0x2261c8 && runtime->entry == &enemy->entry &&
        runtime->motion == &enemy->motion.motion && runtime->hitareas == &enemy->hitareas &&
        runtime->timers == &enemy->timers && word(p + 0x2f4) == 0x01012000u && positive_hp(p) &&
        p[0x17c3] <= 1 && gh_actor_motion_r104_wall_resource(&runtime->motion->b) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        runtime->motion->motion.frames == 79 && completed_interval_sample(runtime->motion, p, 5) &&
        !word(p + 0x6ec) && !gh_enemy_timers_weapon_kind(&enemy->timers) &&
        !memcmp(p + 0x1870, p + 0x1884, 18) && word(p + 0x1870) == 10 && word(p + 0x1874) == 40 &&
        word(p + 0x1878) == 0x3e && !word(p + 0x187c) && half(p + 0x1880) == 0xf5) {
      const gh_actor_motion *m = runtime->motion;
      const gh_object_view *r = &runtime->entry->resource;
      if (r->file_extent >= 0x19a0 && m->motion.offset == word(r->bytes + 0x1990) &&
          m->motion.offset == 0x2cef40 && m->sequence_offset <= m->b.resource_bytes &&
          m->b.resource_bytes - m->sequence_offset >= 0x20) {
        const unsigned last = m->sequence_offset == word(r->bytes + 0x199c);
        const uint8_t *h = m->b.resource + m->sequence_offset;
        r104_20 = (m->sequence_offset == word(r->bytes + 0x1994) ||
                   m->sequence_offset == word(r->bytes + 0x1998) || last) &&
                  !memcmp(h, "SEQ\0", 4) && word(h + 8) == (last ? 0x30020u : 0x10020u) &&
                  half(h + 0xc) == (last ? 0x38u : 0x28u) && half(h + 0xe) == 6 &&
                  half(h + 0x10) == (last ? 0x80u : 0x70u) && half(h + 0x12) == 5 &&
                  half(h + 0x14) == (last ? 0xa8u : 0x98u) && half(h + 0x16) == 1 &&
                  word(h + 0x18) == 0x01010101u && word(h + 0x1c) == 0xefefef01u;
      }
    }
    const int randomized_charge =
        r104_20 || ((native276_pair||native276_give) && profile == 10) || em60_charge || arena_slide || charge || em56_paired_charge || em79_charge;
    if(randomized_charge&&!enemy)return GH_ACTOR_MOTION_ARGUMENT;
    const int em60_melee = em08_em60_attack_owner(s, p, 0) == 0x260 && p[0x2f6] == 1 &&
                           gh_em08_em60_melee_row(&runtime->motion->b, runtime->motion->motion.offset,
                                                  runtime->motion->sequence_offset) &&
                           word(p + params + 4) == 70 && word(p + params + 12) == 1 && cue == 40;
    const int em60_heavy=em60_heavy22_owner(s,p,1)&&
     ((params==0x1870&&profile==0x1f)||(params==0x1884&&profile==0x20))&&
     word(p+params+4)==70&&word(p+params+8)==0x3e&&word(p+params+12)==UINT32_MAX&&!cue;
    const int em60_box = em60_melee && (profile == 0x30 || profile == 0x31) &&
                         (word(p + params + 8) == 0x37 || word(p + params + 8) == 0x3e);
    const int em60_wide = em60_melee && profile == 0x1b && word(p + params + 8) == 0x45;
    const int r104_wide =
        em60_wide ||
        (em79_pair && profile == 0x1b && word(p + params + 8) == 0x3e &&
         bound_attack_pair(s, (const uint16_t[]){0x2054}, 1)) ||
        (profile == 0x1b && s->pending_ai_pc == 0x232500 &&
         gh_enemy203_is_r104_entry(&runtime->entry->request, runtime->entry->b.work->room) &&
         word(p + params + 4) == 50 && word(p + params + 8) == 0x45 &&
         word(p + params + 12) == UINT32_MAX && !cue);
    const int wide_kick = profile == 0x29 && s->pending_ai_pc == 0x232500 &&
                          (registered_em0a_wide_owner(runtime, p) || r702_md2_wide_owner(s, p) ||
                           r102_gate_em0a(runtime->entry->b.work, p) || r103_arena_em0a(runtime->entry)) &&
                          word(p + params + 4) == 20 && word(p + params + 8) == 0x42 &&
                          !word(p + params + 12) && half(p + params + 16) == 0xf6;
    const int boss_attack=s->pending_ai_pc==0x21a538&&r103_arena_boss(runtime->entry);
    /*443FF0[3]->26112C's profile3 box is shared by2289B8's real second clip.
     * Require the issued directory pair and both original Give descriptors. */
    int escort_combo_box = profile == 3 && s->pending_ai_pc == 0x2289b8 && (half(p + 0x2f4) == 0x2b00) &&
                           p[0x2f6] == 3 && !p[0x2f7] && escort_combo_clip(s, p, 1) &&
                           word(p + params + 4) == 20 && word(p + params + 8) == 0x37 &&
                           word(p + params + 12) == UINT32_MAX && !cue;
    const int em08_rush_box =
        profile == 3 && s->pending_ai_pc == 0x2284c8 && s->substate67_stage == 186 &&
        s->substate67_phase == 3 && r203_em08_shared_owner(s, p) && half(p + 0x2f4) == 0x2a00 &&
        p[0x2f6] >= 3 && p[0x2f6] <= 4 && !p[0x2f7] && completed_registered_motion_call(s, 0, 3, 0) &&
        bound_attack_pair(s, (const uint16_t[]){0x1e8c}, 1) && word(p + params + 4) == 20 &&
        word(p + params + 8) == 0x37 && word(p + params + 12) == UINT32_MAX && !cue;
    const int em56_counter_box = profile == 3 && s->pending_ai_pc == 0x23e6b0 &&
                                 s->substate67_stage == 116 && gh_em56_counter70_clip(runtime->motion) &&
                                 word(p + params + 4) == 20 && word(p + params + 8) == 0x44 &&
                                 word(p + params + 12) == UINT32_MAX && !cue;
    const int escort29 = em56_counter_box || (native276_pair && profile == 3) || escort_combo_box ||
                         em08_rush_box ||
                         (profile == 3 && s->pending_ai_pc == 0x2282b8 && escort29_pair(s, p));
    const int shield_combo_box =
        profile == 0x14 && s->pending_ai_pc == 0x21fd50 && r203_held_shield(s, p) &&
        gh_r203_shield_combo_pair(runtime->motion) == 0x117c && word(p + 0x2f4) == 0x00011600u &&
        word(p + params + 4) == (params == 0x1870 ? 10u : 20u) &&
        word(p + params + 8) == (params == 0x1870 ? 0x3du : 0x3eu) && !word(p + params + 12) && cue == 0xf5;
    const int shield48=r203_shield48_give(s,p,params,profile);
    const int shield_box=shield_combo_box||(shield48&&profile==0x14),shield_wide=shield48&&profile==0x15;
    const int em14_special=profile==0x11&&boss_attack&&word(p+0x564)==0x214&&
        word(p+params+4)==20&&word(p+params+8)==0x4e&&word(p+params+12)==UINT32_MAX&&!cue;
    const int formation_capture=profile==0xf&&s->pending_ai_pc==0x223470&&
        (registered_em02_capture(s,p,1)||(word(p+0x564)==0x202&&
          (r100_at2_formation(runtime->entry->b.work,p)||r100_at2_enemy(runtime->entry->b.work,p)||
           r100_at3_enemy(runtime->entry->b.work,p)))||
         (runtime->entry->b.work->room==0x100&&word(p+0x564)==0x203&&half(p+0x640)==19&&!p[0x1650]))&&
        !word(p+params+4)&&
        word(p+params+8)==0x4a&&word(p+params+12)==UINT32_MAX&&!cue;
    const unsigned devil222_row=s->pending_ai_pc==0x21a538?gh_r301_devil222_attack_row(runtime->motion):0;
    const int devil222_close=devil222_row==0x1c70&&profile==0x22&&
        word(p+params+4)==30&&word(p+params+8)==0x37&&!word(p+params+12)&&cue==0xf0;
    const int devil_melee = profile == 0xd && s->pending_ai_pc == 0x21a538 &&
                            (runtime->entry->b.work->room == 0x100 || registered_devil_attack_motion(s)) &&
                            ((word(p + 0x564) == 0x220 && word(p + params + 4) == 40) ||
                             (devil222_row == 0x1c44 && word(p + params + 4) == 60)) &&
                            half(p + 0x2fe) == 0x220 && half(p + 0x640) == 0xff &&
                            word(p + params + 8) == 0x3e && word(p + params + 12) == UINT32_MAX && !cue;
    const int em50_heavy=profile==0x1e&&s->pending_ai_pc==0x2266f0&&params==0x1870&&
        gh_r202_em50_row(runtime->motion,0x19ac)&&word(p+params+4)==80&&word(p+params+8)==0x3e&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int em08_guard=profile==0x10&&s->pending_ai_pc==0x229268&&s->substate67_stage==216&&
        r203_em08_guard_clip(s,p)&&!word(p+params+4)&&word(p+params+8)==0x4c&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int r104_brace=profile==0x10&&s->pending_ai_pc==0x226450&&
        (gh_enemy203_is_r104_entry(&runtime->entry->request,runtime->entry->b.work->room)||
         gh_actor_motion_bound_r202_brace(runtime->motion))&&
        !word(p+params+4)&&word(p+params+8)==0x4b&&word(p+params+12)==UINT32_MAX&&!cue;
    /* Original row 144 raises phase-1 Give37 with the shared profile 1. */
    const int wave4_short=profile==1&&s->pending_ai_pc==0x21a538&&
        r101_arena_em27(runtime->entry->b.work,p)&&half(p+0x2f4)==0x1500&&
        p[0x2f6]==1&&!p[0x2f7]&&word(p+params+4)==20&&word(p+params+8)==0x37;
    /*21A860's default144 keeps the original profile1/260FF0 box.
     *Authenticate the real R600201/228 C1, never just the numeric profile. */
    const int r600_short =
        profile == 1 && r600_em01_attack_owner(s, p) && s->substate67_stage == 166 &&
        word(p + 0x2f4) == 0x00011500u && completed_registered_motion_call(s, 0, 10, 0) &&
        bound_attack_pair(s, (const uint16_t[]){0x144}, 1) && word(p + params + 4) == 20 &&
        word(p + params + 8) == 0x37 && word(p + params + 12) == UINT32_MAX && !cue;
    const int r200_wave_far=profile==1&&s->pending_ai_pc==0x21a538&&
        word(p+0x564)==0x201&&(half(p+0x640)==6||half(p+0x640)==7)&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,runtime->entry->b.work->room)&&
        word(p+0x2f4)==0x00011500u&&
        word(p+params+4)==20&&word(p+params+8)==0x37&&word(p+params+12)==UINT32_MAX&&!cue;
    const uint32_t dependency=word(p+0x564);
    const gh_actor_model *owned_model=&runtime->entry->initialize.model.model;
    const int alias_attack =
        (((dependency == 0x227 || dependency == 0x228) && gh_enemy_entry_model_is_r200(owned_model)) ||
         gh_r702_plain_binding(&runtime->motion->b)) &&
        s->pending_ai_pc == 0x21a538 && half(p + 0x2f4) == 0x1500 && p[0x2f6] == 1 &&
        runtime->motion->b.model == owned_model &&
        runtime->motion->b.resource == runtime->entry->resource.bytes && word(p + params + 4) == 20 &&
        word(p + params + 8) == 0x37 && word(p + params + 12) == UINT32_MAX && !cue;
    const uint8_t *r101_short_record=NULL;
    /* The entered R101 exchanged factory uses the same original row144
     * profile1 Give as its authenticated four-row short trail. */
    const int r101_card_short=profile==1&&
        gh_effect_r101_em27_attack_owner(owned_model,&runtime->entry->object.view)&&
        s->pending_ai_pc==0x21a538&&runtime->motion==owned_model->motion_owner&&
        (r101_short_record=gh_effect_registered_em27_short_source(owned_model,&runtime->entry->object.view))&&
        (r101_short_record[8]==0x2c||r101_short_record[8]==0x5a)&&
        word(p+params+4)==20&&word(p+params+8)==0x37&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int balcony_short=profile==1&&s->pending_ai_pc==0x21a538&&
        registered_em27_attack_sample(s,p)&&runtime->motion->motion.offset==word(runtime->entry->resource.bytes+0x144)&&
        word(p+params+4)==20&&word(p+params+8)==0x37&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int alias_short=alias_attack&&profile==1&&
        (s->reaction_resource_offset==0x144||
         (gh_r702_plain_binding(&runtime->motion->b)&&bound_recovery_row(s,0x144)));
    const int alias_node_kick=alias_attack&&(dependency==0x228||gh_r702_plain_binding(&runtime->motion->b))&&profile==7&&
        (s->reaction_resource_offset==0x1fc||
         (gh_r702_plain_binding(&runtime->motion->b)&&bound_recovery_row(s,0x1fc)));
    /*230B90 selected Give38/39 independently of the existing30 action.
     * Profile38 keeps262558; profile39 uses2625C8's wide688 box. */
    const unsigned r704_pair_row = (word(p + 0x16d4) & 0x20000000u) ? 0x3908 : 0x380c;
    const int r704_pair_box =
        s->pending_ai_pc == 0x22fae0 && s->substate67_stage == 207 &&
        gh_enemy_r704_model(runtime->motion->b.model) && word(p + 0x2f4) == 0x11700u && !p[0x17c3] &&
        profile == (r704_pair_row == 0x3908 ? 0x38u : 0x39u) && word(p + params + 4) == 80 &&
        word(p + params + 8) == 0x3e && !word(p + params + 12) &&
        cue == (r704_pair_row == 0x3908 ? 0x123u : 0xf0u) &&
        registered_motion_invocation(s, 0, 3, 0, 1, 1) &&
        runtime->motion->motion.offset == word(runtime->entry->resource.bytes + r704_pair_row) &&
        (runtime->motion->sequence_offset == word(runtime->entry->resource.bytes + r704_pair_row + 4) ||
         runtime->motion->sequence_offset == word(runtime->entry->resource.bytes + r704_pair_row + 8));
    int r704_melee_box = 0;
    if ((profile == 0x38 || profile == 0x39) && s->pending_ai_pc == 0x21a538 &&
        s->substate67_stage == 166 && word(p + 0x2f4) == 0x11500u && !word(p + params + 12) &&
        cue == 0xf0 && original_em65_attack_owner(s, p, 0)) {
      for (unsigned i = 0; i < 6; i++) {
        const em65_melee_row *row = &em65_melee[i];
        if (params == 0x1884 && row->motion == 0x37dc)
          row = &em65_second_37dc;
        if (row->profile == profile && row->power == word(p + params + 4) &&
            row->effect == word(p + params + 8) && bound_attack_pair(s, &row->motion, 1)) {
          r704_melee_box = 1;
          break;
        }
      }
    }
    const int r704_box =
        r704_pair_box || r704_melee_box ||
        (profile == 0x38 && s->pending_ai_pc == 0x229d08 && s->substate67_stage == 236 &&
         gh_enemy_r704_model(runtime->motion->b.model) && half(p + 0x2f4) == 0x3000 &&
         (p[0x2f6] == 3 || p[0x2f6] == 10) && !p[0x2f7] && !p[0x17c3] && !word(p + 0x744) &&
         word(p + params + 4) == 40 && word(p + params + 8) == 0x3e && !word(p + params + 12) &&
         cue == 240 && registered_motion_invocation(s, 0, 3, 0, 1, 1) &&
         runtime->motion->motion.offset == word(runtime->entry->resource.bytes + 0x37ac) &&
         (runtime->motion->sequence_offset == word(runtime->entry->resource.bytes + 0x37b0) ||
          runtime->motion->sequence_offset == word(runtime->entry->resource.bytes + 0x37b4)));
    const int r702_em24_kick =
        profile == 8 && half(p + 0x2f4) == 0x1500 && p[0x2f6] == 1 && !p[0x2f7] &&
        r702_em24_attack_pair(s, p) &&
        runtime->motion->motion.offset == word(runtime->motion->b.resource + 0x1610) &&
        word(p + params + 4) == 20 && word(p + params + 8) == 0x37 && word(p + params + 12) == UINT32_MAX &&
        !cue;
    /*443FF0[9]->260F80: original EM1C reverse kick uses node14,
     *1/scale height and the same1.5,1,1.5 box as profile8. */
    const int r803_reverse_node =
        profile == 9 && s->pending_ai_pc == 0x231ac0 && params == 0x1870 &&
        runtime->entry->b.work->room == 0x803 && word(p + 0x2f4) == 0x14400u && !p[0x17c3] &&
        gh_enemy_mixed_matches_runtime(&runtime->entry->request, 0x803, 0x21c) &&
        gh_enemy_entry_model_has_registered_resource(runtime->motion->b.model) &&
        registered_stage6_owner(s, p) && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) && runtime->entry->resource.file_extent == 5387008u &&
        bound_attack_pair(s, (const uint16_t[]){0x1200}, 1) &&
        registered_motion_invocation(s, 0, 3, 0, 1, 1) && word(p + params + 4) == 20 &&
        word(p + params + 8) == 0x3e && word(p + params + 12) == UINT32_MAX && !cue;
    const int node_kick = r702_em24_kick || r803_reverse_node;
    const int em1f_give=r703_em1f_give_is_bound(s,p,params);
    const int em26_32_box = profile == 0x23 && s->pending_ai_pc == 0x22a3f8 && s->substate67_stage == 216 &&
                            gh_em26_32_bound(runtime->motion) && word(p + params + 4) == 5 &&
                            word(p + params + 8) == 0x3d && !word(p + params + 12) && cue == 0xf0;
    if ((profile > 2 && !em64_reverse_box && !em64_box && !native276_give && !em26_32_box && !em60_heavy && !r704_box && !node_kick &&
         !em1f_give && !em60_box && !escort29 && !weapon_swing && !long_kick && !wide_kick &&
         !randomized_charge && !em14_special && !formation_capture && !devil_melee && !devil222_close && !em50_heavy &&
         !em08_guard && !r104_brace && !r104_wide && !alias_node_kick && !shield_box && !shield_wide) ||
        (profile == 1 && word(p + 0x564) != 0x200 && !r105_exchanged_enemy(runtime->entry->b.work, p) &&
         !r102_east_em27(runtime->entry->b.work, p) && !boss_attack && !wave4_short && !r200_wave_far &&
         !r600_short && !alias_short && !r101_card_short && !balcony_short && !r402_md0_attack_owner(s, p)))
      return stop(s, 0x260b30, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_hitarea_object *give=&runtime->hitareas->units[1];
    const uint8_t *node;
    gh_collision_pair_shape shapes[4];
    for(unsigned i=0;i<4;i++){
        gh_title_player_view *actor;
        if(!runtime->hitareas->created[i+1]||give[i].fallback||
           gh_hitarea_object_actor(&give[i],&actor)||actor!=&runtime->entry->object.view||
           gh_hitarea_node_at(&give[i],0,&node,&shapes[i]))
            return stop(s,0x260b30,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(word(shapes[3].record+0xe0)!=4||word(shapes[3].record+0x1e0)!=0x44bb20)
        return stop(s,0x1fd820,GH_ACTOR_MOTION_UNSUPPORTED);
    float node_local[2][3];
    if(alias_node_kick){
        if(!p[0x17c3]){
            gh_actor_motion_status status=r200_attack_node_local_00260a10(s,0x14,node_local[0]);
            if(status)return status;
        }
        gh_actor_motion_status status=r200_attack_node_local_00260a10(s,0x18,node_local[1]);
        if(status)return status;
        node_local[0][1]=node_local[1][1]=0;
    }
    if (node_kick) {
      gh_actor_motion_status status = r200_attack_node_local_00260a10(s, r803_reverse_node?0x14:0x18, node_local[1]);
      if (status)
        return status;
    }
    float euler[3],rotation[16];
    uint32_t pc=0;
    if(profile!=1&&!long_kick&&!wide_kick&&!native276_fist&&!r104_20){
        memcpy(euler,p+0x100,sizeof(euler));
        if(randomized_charge){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float angle=number(em60_charge?0x3f060a92:0x3e860a92);
            const float yaw=draw&1u?add(euler[1],angle):sub(euler[1],angle);
            if(gh_id_angle_reference_001f7d48(yaw,euler+1))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(gh_actor_matrix_rotation_00147728(euler,0,rotation,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x1fd338,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    fenv_t env;
    const float scale=number(word(p+0x114)),power_rate=number(word(p+0x76c));
    if((profile!=1&&!alias_node_kick&&!native276_fist&&(!isfinite(scale)||scale==0))||!isfinite(power_rate)||!set_round(&env,FE_TOWARDZERO))
        return stop(s,0x260b30,GH_ACTOR_MOTION_UNSUPPORTED);
    int32_t power=(int32_t)word(p+params+4);
    if((r104_20||em50_heavy||(charge&&(word(p+0x564)==0x250||word(p+0x564)==0x251)))&&(word(p+0x16d4)&0x10u))power+=power/2;
    if(word(p+0x16ec))power+=power/2;
    const float scaled_power=mul((float)power,power_rate);
    volatile float reciprocal=profile==1||alias_node_kick||native276_fist?1.0f:1.0f/scale;
    const float height_scale=(em1f_give&&profile==0x17)?0.5f:shield_wide?0.5f:profile==0x12?0.5f:long_kick?0.6f:
        profile==2?0.7f:1.0f;
    const float height=mul(reciprocal,height_scale);
    const uint8_t *work=(const uint8_t *)runtime->entry->b.work;
    if(!isfinite(scaled_power)||scaled_power < -2147483648.0f||scaled_power >= 2147483648.0f){
        (void)fesetenv(&env);
        return stop(s,0x260b30,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    power=(int32_t)scaled_power;
    if(word(work+0x594)&0x800u)power=(int32_t)mul((float)power,0.8f);
    if(fesetenv(&env)||!isfinite(height))return stop(s,0x260b30,GH_ACTOR_MOTION_UNSUPPORTED);
    if (devil222_close) {
      /*443FF0[22] ->261C0C/26265C: existing680 cylinder/node684,
         * radius scalar1.5 and747B00 zero direction; no688 box substitute.*/
      const gh_game_math_globals *math = runtime->hitareas->b.math;
      if (!math || !math->initialized)
        return stop(s, 0x1fd308, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x16d0, word(p + 0x16d0) | 0x100000u);
      for (unsigned i = 0; i < 4; i++) {
        put(give[i].bytes + 0x40, word(p + params + 12));
        put_half(give[i].bytes + 0x44, half(p + params + 16));
      }
      put_half(give[2].bytes + 0x46, 0x37);
      if (gh_hitarea_object_set_node_scalar_001fd7b0(&give[2], (int16_t)half(p + 0x684), 0x3fc00000u, &pc))
        return stop(s, pc ? pc : 0x1fd7b0, GH_ACTOR_MOTION_UNSUPPORTED);
      put(give[2].bytes + 0x4c, (uint32_t)power);
      if (gh_hitarea_object_set_active_001fd668(&give[2], 1, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(give[2].bytes + 0x10, math->zero_vector, 12);
      return GH_ACTOR_MOTION_OK;
    }
    const float front[]={0,1.3f,0.75f},side[]={0.75f,1.3f,0},base[]={0,1.3f,0};
    /* 444068 -> 2615D0 supplies a forward box at local (0,0,1.5). */
    const float box[] = {0,
                         ((em1f_give && profile == 0x1a) || (em60_box && profile == 0x31) || escort29 ||
                          em50_heavy || randomized_charge || r104_20 || shield_box)
                             ? 0.0f
                             : height,
                         (em1f_give && profile == 0x18)                              ? 2.0f
                         : shield_wide                                               ? 2.0f
                         : (em50_heavy || shield_box || (em1f_give && profile != 0)) ? 1.5f
                         : devil_melee                                               ? 2.0f
                         : (long_kick || wide_kick)                                  ? 0.0f
                                                                                     : 0.75f};
    if(gh_collision_pair_shape_offset_002bb258(&shapes[3],base,&pc)||
       gh_collision_pair_shape_offset_002bb258(&shapes[0],front,&pc)||
       gh_collision_pair_shape_offset_002bb258(&shapes[1],(wide_kick||native276_give)?side:front,&pc)||
       (profile!=1&&!formation_capture&&!alias_node_kick&&!node_kick&&!native276_fist&&gh_collision_pair_shape_offset_002bb258(&shapes[3],box,&pc)))
        return stop(s,pc?pc:0x1fd888,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x16d0,word(p+0x16d0)|0x100000u);
    for(unsigned i=0;i<4;i++){
        put(give[i].bytes+0x40,word(p+params+12));
        put_half(give[i].bytes+0x44,half(p+params+16));
    }
    if (r104_20) {
      /*26125C..261350: the common prelude has set(0,0,.75) and
       * bank/program. Give publication precedes this leaf's MT draw. */
      put_half(give[3].bytes + 0x46, (uint16_t)word(p + params + 8));
      put(give[3].bytes + 0x4c, (uint32_t)power);
      if (gh_hitarea_object_set_active_001fd668(&give[3], 1, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(euler, p + 0x100, sizeof(euler));
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      const float angle = number(0x3e860a92);
      const float yaw = draw & 1u ? add(euler[1], angle) : sub(euler[1], angle);
      if (gh_id_angle_reference_001f7d48(yaw, euler + 1))
        return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_actor_matrix_rotation_00147728(euler, 0, rotation, GH_STATIC_BINARY32_REFERENCE, &pc))
        return stop(s, pc ? pc : 0x1fd338, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(give[3].bytes + 0x10, rotation + 8, 12);
      const float size[] = {0.7f, 2.0f, 1.0f};
      if (gh_collision_pair_box_size_002baaa8(&shapes[3], size, &pc))
        return stop(s, pc ? pc : 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
      return GH_ACTOR_MOTION_OK;
    }
    if (node_kick) {
      /*443FF0[8/9] ->260F10/260F80: node18 local X/Z, Y=1/scale. */
      const float size[] = {1.5f, 1.0f, 1.5f};
      node_local[1][1] = height;
      if (gh_collision_pair_shape_offset_002bb258(&shapes[3], node_local[1], &pc))
        return stop(s, pc ? pc : 0x1fd888, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(give[3].bytes + 0x46, (uint16_t)word(p + params + 8));
      put(give[3].bytes + 0x4c, (uint32_t)power);
      if (gh_hitarea_object_set_active_001fd668(&give[3], 1, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(give[3].bytes + 0x10, rotation + 8, 12);
      if (gh_collision_pair_box_size_002baaa8(&shapes[3], size, &pc))
        return stop(s, pc ? pc : 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
      return GH_ACTOR_MOTION_OK;
    }
    if(alias_node_kick){
        /* 443FDC/260D80 mirrors7->6. Otherwise26118C first writes node14,
         * then falls through2611FC to node18 on the SAME688 Give box. */
        const float size[]={1.5f,1.0f,1.5f};
        for(unsigned index=p[0x17c3]?1u:0u;index<2;index++){
            if(gh_collision_pair_shape_offset_002bb258(&shapes[3],node_local[index],&pc))
                return stop(s,pc?pc:0x1fd888,GH_ACTOR_MOTION_UNSUPPORTED);
            put_half(give[3].bytes+0x46,(uint16_t)word(p+params+8));
            put(give[3].bytes+0x4c,(uint32_t)power);
            if(gh_hitarea_object_set_active_001fd668(&give[3],1,&pc))
                return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(give[3].bytes+0x10,rotation+8,12);
            if(gh_collision_pair_box_size_002baaa8(&shapes[3],size,&pc))
                return stop(s,pc?pc:0x1fd820,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        return GH_ACTOR_MOTION_OK;
    }
    if (native276_fist) {
      /*443FF0[26/27/28/2A] ->261D6C/261DE8/261E6C/261F44.
       * These four arms use747B00, not actor-forward or a borrowed node. */
      const gh_game_math_globals *math = runtime->hitareas->b.math;
      if (!math || !math->initialized)
        return stop(s, 0x1fd308, GH_ACTOR_MOTION_UNSUPPORTED);
      const float offset[3] = {profile == 0x26   ? .5f
                               : profile == 0x27 ? -.5f
                                                 : 0,
                               0, profile == 0x2a ? 0 : 1};
      const float size[3] = {profile == 0x2a   ? 2.2f
                             : profile == 0x28 ? 1.0f
                                               : .5f,
                             2, profile == 0x2a ? 2.2f : 1.0f};
      if (gh_collision_pair_shape_offset_002bb258(&shapes[3], offset, &pc))
        return stop(s, pc ? pc : 0x1fd888, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(give[3].bytes + 0x46, (uint16_t)word(p + params + 8));
      put(give[3].bytes + 0x4c, (uint32_t)power);
      if (gh_hitarea_object_set_active_001fd668(&give[3], 1, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(give[3].bytes + 0x10, math->zero_vector, 12);
      if (gh_collision_pair_box_size_002baaa8(&shapes[3], size, &pc))
        return stop(s, pc ? pc : 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
      return GH_ACTOR_MOTION_OK;
    }
    if (em64_reverse_box) {
      /*443FF0[34/35] ->2623B0/262400: real part5 local X/Z. */
      float offset[3];
      gh_actor_motion_status z = r200_attack_node_local_00260a10(s, 5, offset);
      if (z)
        return z;
      offset[1] = profile == 0x34 ? height : 0;
      const float size[] = {2, 2, 2};
      if (gh_collision_pair_shape_offset_002bb258(&shapes[3], offset, &pc))
        return stop(s, pc ? pc : 0x1fd888, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(give[3].bytes + 0x46, 0x3e);
      put(give[3].bytes + 0x4c, (uint32_t)power);
      if (gh_hitarea_object_set_active_001fd668(&give[3], 1, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(give[3].bytes + 0x10, rotation + 8, 12);
      if (gh_collision_pair_box_size_002baaa8(&shapes[3], size, &pc))
        return stop(s, pc ? pc : 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
      return GH_ACTOR_MOTION_OK;
    }
    if (em64_box) {
      /*443FF0[33/36] ->262558/262470: original688 actor-local boxes. */
      const float offset[] = {profile == 0x36 ? 1.0f : 0.0f, 0, profile == 0x36 ? 1.0f : 2.0f};
      const float size[] = {1, 2, profile == 0x36 ? 1.5f : 1.0f};
      if (gh_collision_pair_shape_offset_002bb258(&shapes[3], offset, &pc))
        return stop(s, pc ? pc : 0x1fd888, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(give[3].bytes + 0x46, 0x3e);
      put(give[3].bytes + 0x4c, (uint32_t)power);
      if (gh_hitarea_object_set_active_001fd668(&give[3], 1, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(give[3].bytes + 0x10, rotation + 8, 12);
      if (gh_collision_pair_box_size_002baaa8(&shapes[3], size, &pc))
        return stop(s, pc ? pc : 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
      return GH_ACTOR_MOTION_OK;
    }
    if (em60_heavy) {
      /*443FF0[1F/20] ->26163C/2616A4, original688 actor-local box.*/
      const float z = number(profile == 0x1f ? 0x3f666666u : 0x3fa66666u);
      const float offset[3] = {0, 0, z}, size[3] = {2, 2, z};
      if (gh_collision_pair_shape_offset_002bb258(&shapes[3], offset, &pc))
        return stop(s, pc ? pc : 0x1fd888, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(give[3].bytes + 0x46, (uint16_t)word(p + params + 8));
      put(give[3].bytes + 0x4c, (uint32_t)power);
      if (gh_hitarea_object_set_active_001fd668(&give[3], 1, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(give[3].bytes + 0x10, rotation + 8, 12);
      if (gh_collision_pair_box_size_002baaa8(&shapes[3], size, &pc))
        return stop(s, pc ? pc : 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
      return GH_ACTOR_MOTION_OK;
    }
    if (em26_32_box) {
      /*443FF0[23] ->261C1C:688 box offset(0,1/scale,0),
       * size(2,1,2), original747B00 zero direction, not actor forward. */
      const gh_game_math_globals *math = runtime->hitareas->b.math;
      const float offset[3] = {0, height, 0}, size[3] = {2, 1, 2};
      if (!math || !math->initialized)
        return stop(s, 0x1fd308, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_collision_pair_shape_offset_002bb258(&shapes[3], offset, &pc))
        return stop(s, pc ? pc : 0x1fd888, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(give[3].bytes + 0x46, (uint16_t)word(p + params + 8));
      put(give[3].bytes + 0x4c, (uint32_t)power);
      if (gh_hitarea_object_set_active_001fd668(&give[3], 1, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(give[3].bytes + 0x10, math->zero_vector, 12);
      if (gh_collision_pair_box_size_002baaa8(&shapes[3], size, &pc))
        return stop(s, pc ? pc : 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
      return GH_ACTOR_MOTION_OK;
    }
    if (r704_box) {
      /*443FF0[38]->262558:688 box offset(0,0,2),size(1,2,1).
         * This arm never substitutes an actor node or scales its offset. */
      const int wide=(r704_pair_box||r704_melee_box)&&profile==0x39;
      const float offset[3]={0,wide?height:0,2},size[3]={wide?4.0f:1.0f,2,wide?2.0f:1.0f};
      if (gh_collision_pair_shape_offset_002bb258(&shapes[3], offset, &pc))
        return stop(s, pc ? pc : 0x1fd888, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(give[3].bytes + 0x46, (uint16_t)word(p + params + 8));
      put(give[3].bytes + 0x4c, (uint32_t)power);
      if (gh_hitarea_object_set_active_001fd668(&give[3], 1, &pc))
        return stop(s, pc ? pc : 0x1fd668, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(give[3].bytes + 0x10, rotation + 8, 12);
      if (gh_collision_pair_box_size_002baaa8(&shapes[3], size, &pc))
        return stop(s, pc ? pc : 0x1fd820, GH_ACTOR_MOTION_UNSUPPORTED);
      return GH_ACTOR_MOTION_OK;
    }
    if(r104_wide){
        /* Profile 1B activates the 680 sphere using its existing local offset. */
        const gh_game_math_globals *math=runtime->hitareas->b.math;
        if(!math||!math->initialized)return stop(s,0x1fd308,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(give[2].bytes+0x46,0x45);
        if(gh_hitarea_object_set_node_scalar_001fd7b0(&give[2],(int16_t)half(p+0x684),0x40000000u,&pc))
            return stop(s,pc?pc:0x1fd7b0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(give[2].bytes+0x4c,(uint32_t)power);
        if(gh_hitarea_object_set_active_001fd668(&give[2],1,&pc))
            return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(give[2].bytes+0x10,math->zero_vector,12);
        return GH_ACTOR_MOTION_OK;
    }
    if(formation_capture){
        const float capture[]={0,0.3f,0.75f};
        gh_hitarea_object *cylinder=&give[1];
        if(gh_collision_pair_shape_offset_002bb258(&shapes[1],capture,&pc))
            return stop(s,pc?pc:0x1fd888,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(cylinder->bytes+0x46,0x4a);
        if(gh_hitarea_object_set_node_scalar_001fd7b0(cylinder,
            (int16_t)half(p+0x67c),0x3f333333u,&pc))
            return stop(s,pc?pc:0x1fd7b0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(cylinder->bytes+0x4c,0);
        if(gh_hitarea_object_set_active_001fd668(cylinder,1,&pc))
            return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(cylinder->bytes+0x10,rotation+8,12);
        return GH_ACTOR_MOTION_OK;
    }
    if(em14_special||r104_brace||em08_guard){
        /* Original profiles 11 and 10 use the 670 and 678 spheres respectively. */
        const unsigned slot=(r104_brace||em08_guard)?1u:0u;
        const float offset[]={0,0.3f,0.75f};
        if(gh_collision_pair_shape_offset_002bb258(&shapes[slot],offset,&pc))
            return stop(s,pc?pc:0x1fd888,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(give[slot].bytes+0x46,(uint16_t)word(p+params+8));
        if(gh_hitarea_object_set_node_scalar_001fd7b0(&give[slot],(int16_t)half(p+0x674+8*slot),
            (r104_brace||em08_guard)?0x3f800000u:0x3f000000u,&pc))
            return stop(s,pc?pc:0x1fd7b0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(give[slot].bytes+0x4c,(uint32_t)power);
        if(gh_hitarea_object_set_active_001fd668(&give[slot],1,&pc))
            return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(give[slot].bytes+0x10,rotation+8,12);
        return GH_ACTOR_MOTION_OK;
    }
    if(gh_hitarea_object_set_active_001fd668(&give[3],1,&pc))
        return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
    put_half(give[3].bytes+0x46,(uint16_t)word(p+params+8));
    put(give[3].bytes+0x4c,(uint32_t)power);
    if(profile==1||long_kick||wide_kick){
        const gh_game_math_globals *math=runtime->hitareas->b.math;
        if(!math||!math->initialized)return stop(s,0x1fd308,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(give[3].bytes+0x10,math->zero_vector,12);
    }else memcpy(give[3].bytes+0x10,rotation+8,12);
    const int short_box=profile==1||long_kick;
    const float size[] = {(em1f_give && (profile == 0x16 || profile == 0x17))   ? 2.0f
                          : (em1f_give && (profile == 0x18 || profile == 0x1a)) ? .5f
                          : shield_wide                                         ? 2.5f
                          : (em60_box || em60_charge)                           ? 1.5f
                          : (escort29 || shield_box)                            ? 0.5f
                          : wide_kick                                           ? 2.2f
                          : (em50_heavy || profile == 0x13)                     ? 2.0f
                          : weapon_swing                                        ? 0.3f
                          : devil_melee                                         ? 0.5f
                          : short_box                                           ? 1.0f
                                                                                : 0.7f,
                          (em1f_give && profile == 0x1a)             ? 2.0f
                          : profile == 0x13                          ? 0.3f
                          : em60_charge                             ? 1.0f
                          : (em50_heavy || randomized_charge)        ? 2.0f
                          : (short_box || shield_box || shield_wide) ? 0.5f
                                                                     : 1.0f,
                          (em1f_give && profile == 0x18)                ? 4.0f
                          : (em1f_give && profile != 0)                 ? 2.5f
                          : em60_box                                    ? 1.5f
                          : em50_heavy                                  ? 3.0f
                          : wide_kick                                   ? 2.2f
                          : shield_wide                                 ? 2.5f
                          : (weapon_swing || devil_melee || shield_box) ? 2.0f
                                                                        : 1.0f};
    if(gh_collision_pair_box_size_002baaa8(&shapes[3],size,&pc))
        return stop(s,pc?pc:0x1fd820,GH_ACTOR_MOTION_UNSUPPORTED);
    return GH_ACTOR_MOTION_OK;
}
