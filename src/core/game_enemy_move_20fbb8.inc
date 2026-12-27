static gh_actor_motion_status advance_substate1_0020fbb8(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_title_player_view *actor=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_boot_work *work=enemy->b.entry.work;
    const unsigned dependency=word(p+0x564);
    const unsigned appearance=p[0x1650];
    const unsigned weapon=gh_enemy_timers_weapon_kind(&enemy->timers);
    const int stage2=gh_enemy_stage2_is_cem00_entry(&enemy->entry.request,work->room)&&
        (dependency!=0x20c||gh_enemy_entry_model_is_em0c(&enemy->entry.initialize.model.model));
    /* The original 21058C tests +6EC. OM366 is retained in +6F0. */
    const int stage3=gh_enemy_stage3_is_cem00_entry(&enemy->entry.request,work->room);
    const int stage4=gh_enemy_stage4_is_cem00_entry(&enemy->entry.request,work->room);
    const int stage5=gh_enemy_stage5_is_cem00_entry(&enemy->entry.request,work->room);
    /* R600/R601 ordinary EM01/EM1A 433170[0] wait. The real EMS,
     * own motion resource and original left-hand attachment certify it. */
    const int r701_wait = !gh_r607_lighter_resource(&motion->b) && (work->room == 0x607 || work->room == 0x701 ||
                           ((work->room==0x702||work->room==0x604)&&appearance==24) ||
                           gh_enemy_stage8_is_cem00_entry(&enemy->entry.request, work->room) ||
                           gh_enemy_mixed_is_cem00_entry(&enemy->entry.request, work->room)) &&
                          (appearance == 0 || appearance == 1 || appearance == 4 || appearance == 24 ||
                           (work->room==0x301&&dependency==0x229&&appearance==27&&enemy->entry.request.entry_number==9)) &&
                          registered_stage6_owner(s, p);
    const int stage6=(appearance==0||appearance==4||appearance==5||appearance==25||r701_wait||
        (enemy->entry.request.object_kind==0x225&&(appearance==1||appearance==9)))&&registered_stage6_owner(s,p);
    const int stage5_368=stage5 && weapon==0x368 && gh_r501_deck_native_binding(&motion->b) && registered_stage6_owner(s,p);
    const int stage5_shield =
        stage5 && weapon == 0x366 &&
        gh_enemy_entry_model_requests_weapon(&enemy->entry.initialize.model.model, 0x366) &&
        gh_registered_equipment_owner(&enemy->entry, gh_enemy_timers_held_weapon(&enemy->timers), 0x366);
    const int held =
        weapon != 0 && !((stage2 || stage3 || stage4 || stage6) && weapon == 0x366) && !stage5_shield;
    const int periodic=((word((const uint8_t *)work+0x210)^word(p+0x17d0))&7u)==0;
    const float distance=number(word(p+0x618));
    uint32_t pc=0;
    const int r105_exchange=r105_exchanged_enemy(work,p);
    const unsigned stamp=half(p+0x640);
    /* Original 20FBB8 selects these unarmed MD2 rows by appearance and
     * dependency. Registration supplies the resource owner in every room. */
    const int em0a_entry=dependency==0x20a&&
        appearance==enemy->entry.request.appearance&&
        (appearance==0||appearance==1||appearance==5)&&
        ((registered_motion(&s->runtime)&&gh_actor_motion_registered_em0a_resource(&motion->b))||
         (stage2&&!appearance&&gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model)&&
          motion->b.model==&enemy->entry.initialize.model.model&&
          motion->b.resource==enemy->entry.resource.bytes&&enemy->entry.request.dependency_kind==dependency));
    uint32_t expected=enemy->entry.request.dependency_kind;
    unsigned exchange=0;
    if(stage3||stage4||stage5||stage6)gh_enemy_texture_exchange_selection_002082c0(expected,enemy->entry.request.dependency_flags,
        &exchange,&expected);
    const int stage4_tool=stage4&&weapon==0x379&&
        gh_enemy_entry_model_requests_weapon(&enemy->entry.initialize.model.model,0x379)&&
        gh_registered_equipment_owner(&enemy->entry,gh_enemy_timers_held_weapon(&enemy->timers),0x379);
    const int em0b=(stage3||stage4||stage5||stage6)&&appearance==enemy->entry.request.appearance&&
        stamp==enemy->entry.request.entry_number&&expected==dependency&&(!held||stage6||stage4_tool||stage5_368)&&
        registered_motion(&s->runtime)&&motion->b.model==&enemy->entry.initialize.model.model&&
        gh_enemy_entry_model_has_registered_resource(motion->b.model);
    if(enemy->entry.request.object_kind==0x20b&&!em0b)
        return stop(s,0x20fbb8,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_late_boss *late=gh_late_boss_placement(&enemy->entry.request,work->room);
    const int later_wait=late&&late->state==1&&dependency==late->dependency&&!appearance&&
        stamp==late->stamp&&!held&&p[0x2f6]<=1&&registered_motion(&s->runtime)&&
        motion->b.model==&enemy->entry.initialize.model.model&&
        gh_enemy_entry_model_has_registered_resource(motion->b.model);
    const int r302_em52=dependency==0x252&&!held&&registered_r302_em52_owner(&s->runtime);
    if(dependency==0x252&&(!r302_em52||p[0x2f6]>1))
        return stop(s,p[0x2f6]>1?0x210a58:0x20fbb8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r303_em78=registered_r303_em78_owner(&s->runtime);
    if(dependency==0x278&&(!r303_em78||p[0x2f6]>1))
        return stop(s,p[0x2f6]>1?0x210a58:0x20fbb8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int em0a_appearance5=dependency==0x20a&&appearance==5;
    const int em0f_appearance0=dependency==0x20f&&appearance==0;
    const int em27_appearance0=dependency==0x227&&appearance==0;
    const int common_appearance1=appearance==1&&(dependency==0x200||dependency==0x203);
    const int appearance1_em03=dependency==0x203&&appearance==1&&
        ((work->room==0x105&&stamp==6)||(work->room==0x101&&stamp==0));
    const int r101_appearance4=work->room==0x101&&appearance==4&&
        ((stamp==5&&dependency==0x202)||((stamp==9||stamp==10||stamp==11)&&dependency==0x227)||
         (stamp==12&&dependency==0x200));
    const int registered_entry=((dependency==0x202&&!appearance)||(dependency==0x200&&appearance==4))&&
        registered_default_entry_0020fbb8(s,p);
    const int appearance4_entry=r101_appearance4||(registered_entry&&appearance==4);
    const int r105_entry=r105_exchange||appearance1_em03||appearance4_entry;
    const int r105_stamp8=work->room==0x105&&stamp==8&&dependency==0x202&&appearance==0;
    const int unarmed_em02=dependency==0x202&&appearance==0&&
        ((work->room==0x100&&(stamp==29||stamp==32))||
         (work->room==0x102&&(stamp==23||stamp==25)));
    const int r102_armed_em00=work->room==0x102&&stamp==0x0a&&dependency==0x200&&appearance==9;
    const int r104_boss=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    /* 433170[appearance0]->20FC7C,4331E0[204-202]->20FCA8.
     * Only the real unarmed R604 owner and its own resource are recovered. */
    const int r604_entry=gh_enemy225_is_r604_entry(&enemy->entry.request,work->room)&&
        dependency==0x204&&!appearance&&!stamp&&!held&&!weapon&&
        registered_motion(&s->runtime)&&motion->b.model==&enemy->entry.initialize.model.model&&
        gh_enemy_entry_model_has_registered_resource(motion->b.model)&&
        motion->b.resource==enemy->entry.resource.bytes&&
        motion->b.resource_bytes==enemy->entry.resource.file_extent&&
        !motion->b.borrowed_resource_owner&&!motion->b.borrowed_resource_snapshot_known;
    if(gh_enemy225_is_r604_entry(&enemy->entry.request,work->room)&&(!r604_entry||(p[0x2f6]>1&&!r604_entry_goto_return(s,p))))
        return stop(s,p[0x2f6]>1?0x210a58:0x20fbb8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r202_escort=r202_escort_owner(s,p);
    if(gh_enemy203_is_r202_entry(&enemy->entry.request,work->room)&&enemy->entry.request.entry_number&&
       (!r202_escort||(p[0x2f6]>1&&!r202_escort_entry_return(s,p))))return stop(s,0x20fbb8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r103_minion=appearance==24&&stamp>=2&&
        gh_enemy204_is_r103_entry(&enemy->entry.request,work->room);
    if(dependency==0x20a&&(appearance==0||appearance==1||appearance==5)&&!em0a_entry)
        return stop(s,0x20fbb8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        if((r105_stamp8||unarmed_em02||r103_minion||r104_boss)&&held)return stop(s,0x210590,GH_ACTOR_MOTION_UNSUPPORTED);
        if(r105_entry&&(p[0x2f6]>1||held))
            return stop(s,p[0x2f6]>1?0x210a58:0x210590,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(((appearance==0||appearance==5)&&(dependency==0x200||dependency==0x203))||
            ((appearance==9&&dependency==0x202)||r102_armed_em00)||em0a_appearance5||em0f_appearance0||em27_appearance0||
            common_appearance1||em0a_entry||registered_entry||r105_entry||r105_stamp8||unarmed_em02||r103_minion||r104_boss||r604_entry||r202_escort||stage2||em0b||r303_em78||r302_em52||later_wait))
            return stop(s,0x20fbb8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        switch(p[0x2f6]){
        case 0:
            put(p+0x16d0,word(p+0x16d0)|0x8000u);
            s->substate67_stage=62;
            break;
        case 1:s->substate67_stage=63;break;
        case 2:{
            uint32_t flags=word(p+0x16d0)&~0x8000u;
            if(!(flags&0x20000000u)&&number(word(p+0x16c0))<=0)flags|=2u;
            put(p+0x16d0,flags);
            s->substate67_stage=72;
            break;
        }
        case 3:s->substate67_stage=73;break;
        default:s->substate67_stage=5;
        }
    }
    if(s->substate67_stage==62||s->substate67_stage==72){
        const int enter=s->substate67_stage==62;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(enter&&word(p+0x6ec)&&!(r102_armed_em00&&held))
                return stop(s,0x210590,GH_ACTOR_MOTION_UNSUPPORTED);
            if(enter&&!position(actor,s->path_target))
                return stop(s,0x2105e0,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_object_view *resource=&enemy->entry.resource;
            unsigned offset,sequence;
            uint32_t start=0;
            if (gh_enemy_r704_model(motion->b.model)) {
              /*4331E0[265-202]->2104F8;433E70 ->210D54.
               * The optional 744 actor invokes27EA50 before the own pair. */
              if (word(p + 0x744))
                return stop(s, 0x27ea50, GH_ACTOR_MOTION_UNSUPPORTED);
              offset = 0x3724;
              sequence = 0x3728;
            } else if (r701_wait) {
              if (r701_wait_rows(dependency, appearance, enter, &offset, &sequence))
                return stop(s, 0x20fbb8, GH_ACTOR_MOTION_UNSUPPORTED);
              if (enter && appearance == 24)
                start = bits((float)(7u - (stamp & 7u))); /*4333E0 ->20FE94/A4.*/
            } else if (later_wait) {
              /* R504 20FD48 changes the opening pair only. */
              offset = dependency == 0x250 ? 0x1a48 : late->first;
              sequence = offset + 4;
            } else if (r302_em52) {
              /* 4331E0[252-202] ->20FD08, shared 210584 motion call. */
              offset = 0x24ec;
              sequence = 0x24f0;
            } else if (r303_em78) {
              /* 4331E0[278-202] ->20FD28, before the shared210584 call. */
              offset = 0x1fb0;
              sequence = 0x1fb4;
            } else if (r202_escort) {
              /* 4331E0[3]->20FDB4;433E70[3]->210B84. */
              offset = enter ? 0x1560 : 0x1808;
              sequence = offset + 4;
            } else if (r104_boss) {
              offset = 0x18f0;
              sequence = 0x18f4;
            } else if (stage5) {
              /* Original4331E0 ->20FCB8 pairsMOT648 withSEQ9C;
                 * the Init's64C sequence is a different original argument.
                 * Exit433E70 ->210B14/210B34 returns7B4/7B8 or414/418. */
              const int em03 = dependency == 0x202 || dependency == 0x203 || dependency == 0x216 ||
                               dependency == 0x229 || dependency == 0x22a || dependency == 0x24b ||
                               (dependency == 0x217 && gh_r501_em17_binding(&motion->b));
              const int tall =
                  dependency == 0x21b || dependency == 0x22d || dependency == 0x248 || dependency == 0x24c;
              if (appearance == 24 && enter) {
                offset = gh_enemy_appearance24_offset_0020fec8(dependency);
                start = bits((float)(7u - (stamp & 7u)));
                sequence = offset + 4;
              } else {
                if (appearance && appearance != 24)
                  return stop(s, 0x20fbb8, GH_ACTOR_MOTION_UNSUPPORTED);
                offset = enter ? (em03                                           ? 0x648
                                  : tall                                         ? 0x10a8
                                  : dependency == 0x205                          ? 0x1560
                                  : (dependency == 0x201 || dependency == 0x228) ? 0x98
                                  : (dependency == 0x242 || dependency == 0x243) ? 0x35cc
                                                                                 : 0x828)
                               : (em03                                           ? 0x7b4
                                  : tall                                         ? 0x1420
                                  : dependency == 0x205                          ? 0x1808
                                  : (dependency == 0x242 || dependency == 0x243) ? 0x7b4
                                                                                 : 0x414);
                sequence = enter && em03 ? 0x9c : offset + 4;
              }
            } else if (stage6) {
              /* Original433170 appearance and4331E0/433E70 dependency
                 * rows. App25 uses433620 (index dep-205), not the Init row. */
              const int tall =
                  dependency == 0x21a || dependency == 0x22c || dependency == 0x225 || dependency == 0x24d;
              if (appearance == 1)
                offset = enter ? 0x3fc : 0x404; /* EM01: 21037C and 210BEC. */
              else if (!enter)
                offset = appearance == 5                                ? 0x42c
                         : (dependency == 0x209 || dependency == 0x21f)                          ? 0x3418
                         : dependency == 0x210                          ? 0xfcc
                         : (dependency == 0x206 || dependency == 0x224) ? 0x1808
                         : tall                                         ? 0x1420
                                                                        : 0x414;
              else if (appearance == 25) {
                static const unsigned samples[] = {0, 30, 15, 45, 10, 40, 20, 25};
                offset = tall                  ? 0x1458
                         : (dependency == 0x209 || dependency == 0x21f) ? 0x3418
                         : dependency == 0x210 ? 0xf94
                         : dependency == 0x206 ? 0x1890
                                               : 0x43c;
                start = bits((float)samples[stamp & 7u]);
              } else if (appearance == 4)
                offset = tall ? 0x1418 : 0x40c;
              else if (appearance == 5)
                offset = 0x424; /*R600 actual228,210478.*/
              else
                offset = dependency == 0x247                            ? 0x828 /* 20FD18 */
                         : (dependency == 0x209 || dependency == 0x21f)                          ? 0x3418
                         : dependency == 0x210                          ? 0xcf8
                         : (dependency == 0x206 || dependency == 0x224) ? 0x1560
                         : (dependency == 0x225 || dependency == 0x24d) ? 0x3c88
                         : tall                                         ? 0x10a8
                                                                        : 0x98;
              sequence = offset + 4;
              if (enter && held) {
                offset = 0x44c;
                sequence = 0x450;
                p[0x2f7] = 0;
              } /*21058C override.*/
            } else if (em0b) {
              /* 433170 dispatches on appearance, then the live post-TXE
                 * dependency. EM05 appearance 5 does not reuse its Init pair. */
              const int tall = dependency == 0x21e || dependency == 0x22f || dependency == 0x249 ||
                               dependency == 0x24e || dependency == 0x21a || dependency == 0x248 ||
                               dependency == 0x24c || dependency == 0x21d || dependency == 0x22c ||
                               dependency == 0x22e;
              if (!enter) {
                /* 434070, 434270 and the shared 433E70 exit table. */
                if (appearance == 1)
                  offset = 0xbe0;
                else if (appearance == 5)
                  offset = dependency == 0x205 ? 0x1818 : 0x1440;
                else
                  offset = tall ? 0x1420 : dependency == 0x205 ? 0x1808 : 0x414;
              } else if (appearance == 24) {
                offset = tall ? 0x13f8 : dependency == 0x245 ? 0xbcc : 0x3f4;
                start = bits((float)(7u - (stamp & 7u)));
              } else if (appearance == 25) {
                offset = 0x43c;
                start = bits(stamp == 7 ? 25.0f : 0.0f); /* 433600[7,0] */
              } else if (appearance == 5)
                offset = dependency == 0x205 ? 0x1810 : 0x1438;
              else if (appearance == 4)
                offset = 0x1418;
              else if (appearance == 1)
                offset = 0xbd8;
              else
                offset = tall ? 0x10a8 : dependency == 0x205 ? 0x1560 : dependency == 0x245 ? 0x828 : 0x98;
              sequence = offset + 4;
              if (enter && stage4_tool) {
                offset = 0x44c;
                sequence = 0x450;
                p[0x2f7] = 0;
              } /* Original21058C. */
            } else if (stage2) {
              /* Appearance 0 uses 4331E0 on entry and 433E70 on phase 2. */
              if (enter) {
                offset = 0x98;
                switch (dependency) {
                case 0x202:
                  offset = 0x648;
                  break;
                case 0x21a:
                  offset = 0x10a8;
                  break;
                case 0x20c:
                  offset = 0x1eac;
                  break;
                case 0x206:
                  offset = 0x1560;
                  break; /* 20FDB4 */
                case 0x20a:
                case 0x20b:
                  offset = 0x828;
                  break; /* 4331E0[dep-202] -> 20FD18 */
                }
                sequence = dependency == 0x202 ? 0x9c : offset + 4;
              } else {
                /* 433E70[20B-202] also uses the common 210B34 pair. */
                offset = dependency == 0x202   ? 0x7b4
                         : dependency == 0x21a ? 0x1420
                         : dependency == 0x206 ? 0x1808
                                               : 0x414;
                sequence = offset + 4;
              }
            } else if (!enter) {
              if (em0a_entry)
                offset = appearance == 0 ? 0x414 : 0xbe0;
              else if (common_appearance1)
                offset = 0x404;
              else if (em0a_appearance5)
                offset = 0xbe0;
              else if (em0f_appearance0)
                offset = 0xfcc;
              else if (appearance == 5)
                offset = dependency == 0x203 ? 0x7bc : 0x42c;
              else if (r103_minion)
                offset = dependency == 0x203 ? 0x7b4 : 0x414;
              else
                offset = dependency == 0x200 || em27_appearance0 ? 0x414 : 0x7b4;
              sequence = offset + 4;
            } else if (held) {
              offset = appearance == 9 ? 0x490 : 0x44c;
              sequence = offset + 4;
              p[0x2f7] = 0;
            } else if (appearance == 5) {
              /* The 20A row selects its own pair in the appearance-5 table. */
              offset = em0a_appearance5 ? 0xbd8 : 0x424;
              sequence = offset + 4;
            } else if (em0f_appearance0) {
              /* The initial 20F row uses the ordinary pair unless bit 21
                 * selects the shared-motion branch at 21000C. */
              if (word(p + 0x1644) & 0x200000u)
                return stop(s, 0x21000c, GH_ACTOR_MOTION_UNSUPPORTED);
              offset = 0xcf8;
              sequence = 0xcfc;
            } else if (em0a_entry) {
              /* Appearance 0:20FD18; appearance 1:2103BC. */
              offset = appearance == 0 ? 0x828 : 0xbd8;
              sequence = offset + 4;
            } else if (appearance4_entry) {
              /* Original 20FBB8 appearance 4 entry rows. */
              offset = 0x40c;
              sequence = 0x410;
            } else if (common_appearance1) {
              /* Dependencies 200 and 203 share the appearance-1 entry pair. */
              offset = 0x3fc;
              sequence = 0x400;
            } else if (r103_minion) {
              offset = dependency == 0x20a ? 0xbcc : 0x3f4;
              sequence = offset + 4;
              start = bits((float)(7u - (stamp & 7u)));
            } else {
              /* Original 227 uses 20FCA8's ordinary entry pair as well. */
              offset = dependency == 0x200 || em27_appearance0 || r604_entry ? 0x98 : 0x648;
              sequence = 0x9c;
            }
            /*21058C treats the typed native attachment as the original +6EC. */
            if(enter && stage5_368){offset=0x44c;sequence=0x450;p[0x2f7]=0;}
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+4||
                resource->file_extent<sequence+4||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+offset),word(resource->bytes+sequence),
                start,enter?0:10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(enter){
            memcpy(p+0x5c0,s->path_target,12);
            put(p+0x5f0,30);
        }
        p[0x2f6]++;
        s->substate67_stage=enter?63:73;
    }
    if(s->substate67_stage==63||s->substate67_stage==73){
        const int waiting=s->substate67_stage==63;
        uint32_t flags=word(p+0x16d0);
        if(appearance==5)flags|=0x20000u;
        if(waiting&&(word(p+0x1644)&0x100000u))flags|=0x10000u;
        put(p+0x16d0,flags);
        if(waiting&&number(word(p+0x24c))<=0)s->substate67_stage=67;
        else{
            if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
            int ended;
            gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
                *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
            if(status)return stop(s,pc?pc:0x157c18,status);
            s->substate67_stage=waiting?64:ended?74:75;
        }
    }
    if(s->substate67_stage==74){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(draw&1u)||number(word(p+0x16c0))>0||(int32_t)word(p+0x16ec)>0)
            s->substate67_stage=77;
        else{
            p[0x2f4]=0;p[0x2f5]=0x6b;p[0x2f6]=p[0x2f7]=0;
            s->substate67_stage=75;
        }
    }
    if(s->substate67_stage==77){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=75;
    }
    if(s->substate67_stage==64||s->substate67_stage==75){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        ++s->substate67_stage;
    }
    if(s->substate67_stage==65||s->substate67_stage==76){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=s->substate67_stage==65?66:5;
    }
    if(s->substate67_stage==66){
        float current[3];
        if(!position(actor,current))return stop(s,0x2106d0,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2106d0,GH_ACTOR_MOTION_CALLEE);
        for(unsigned axis=0;axis<=2;axis+=2)
            current[axis]=add(mul(current[axis],0.995f),mul(number(word(p+0x5c0+axis*4)),0.005f));
        if(fesetenv(&env)||!isfinite(current[0])||!isfinite(current[2]))
            return stop(s,0x2106d0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(actor->alias_f0,bits(current[0]));
        put(actor->alias_f0+8,bits(current[2]));
        s->substate67_stage=67;
    }
    if(s->substate67_stage==67){
        if(periodic&&distance<64){
            float origin[3],target[3];
            if(!position(actor,origin)||!position(s->player,target))
                return stop(s,0x26f328,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_actor_motion_status status=target_line_of_sight(s,p,origin,target);
            if(status)return status;
        }
        s->substate67_stage=68;
    }
    if(s->substate67_stage==68){
        const uint32_t spawn_flags=word(p+0x1644);
        const uint32_t cooldown=word(p+0x5f0);
        if(spawn_flags&0x10008000u){
            if(spawn_flags&0x10000000u){
                if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
                    return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x16d0,word(p+0x16d0)|0x1000u);
            }
            if((appearance==9||(spawn_flags&0x8000u))&&word(p+0x16ec))p[0x2f6]=2;
            s->substate67_stage=71;
        }else if(cooldown){
            put(p+0x5f0,cooldown-1u);
            s->substate67_stage=70;
        }else if(word(p+0x16d0)&0x200000u){
            if(distance<64&&periodic){
                if(!position(s->player,s->path_target))
                    return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x16d4,word(p+0x16d4)&~0x08000000u);
                s->route=(gh_enemy_route_call){0};
                s->substate67_stage=69;
            }else{
                if(distance<9)p[0x2f6]=2;
                s->substate67_stage=70;
            }
        }else s->substate67_stage=70;
    }
    if(s->substate67_stage==69){
        float origin[3];
        if(!position(actor,origin))return stop(s,0x2a74e0,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=route_clear_002a74e0(s,p,origin);
        if(status)return status;
        s->pending_ai_pc=0x20fbb8;
        if(number(word(p+0x510))<8||distance<9)p[0x2f6]=2;
        s->substate67_stage=70;
    }
    if(s->substate67_stage==70){
        if(periodic&&(word(p+0x16d0)&0x200000u)){
            int near;
            gh_actor_motion_status status=gh_enemy_active_near_002919f8(enemy->b.entry.init,actor,4,&near,&pc);
            if(status)return stop(s,pc?pc:0x2919f8,status);
            if(near)p[0x2f6]=2;
            status=gh_enemy_other_near_00291ac8(enemy->b.entry.init,actor,actor,3,&near,&pc);
            if(status)return stop(s,pc?pc:0x291ac8,status);
            if(near)p[0x2f6]=2;
        }
        if(word(p+0x16ec))p[0x2f6]=2;
        s->substate67_stage=71;
    }
    if(s->substate67_stage==71){
        if((word(p+0x16d0)&0x20000000u)||number(word(p+0x16c0))>0)p[0x2f6]=2;
        if(p[0x2f6]==2){
            s->substate67_stage=78;
        }else s->substate67_stage=5;
    }
    if(s->substate67_stage==78){
        if(!s->room_state)return stop(s,0x295498,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_enemy_clear_set_flags_002736f8(actor,s->room_state,&pc);
        if(status)return stop(s,pc?pc:0x295498,status);
        s->substate67_stage=appearance==5?5:92;
    }
    if(s->substate67_stage==92){
        if(appearance==9){
            if(word(p+0x16d0)&0x20000000u){
                p[0x2f4]=0;p[0x2f5]=held?0x47:0x15;p[0x2f6]=0;p[0x2f7]=(uint8_t)held;
                s->substate67_stage=5;
            }else s->substate67_stage=93;
        }else{
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if((draw&1u)&&number(word(p+0x16c0))<=0&&(int32_t)word(p+0x16ec)<=0){
                p[0x2f4]=0;p[0x2f5]=0x6b;p[0x2f6]=p[0x2f7]=0;
                s->substate67_stage=5;
            }else s->substate67_stage=93;
        }
    }
    if(s->substate67_stage==93){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
