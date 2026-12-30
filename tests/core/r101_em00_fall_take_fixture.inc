/* A real R101 230F20 Give sampled inside 1B8's contact. The separate
 * shared fixture covers source handoff and rejects a forged Take. */
static void r101_em00_fall_take(gh_enemy_ems *owner,const gh_enemy_actor_bindings *b,
 const uint8_t *elf,size_t elf_bytes)
{
 gh_game_init_state *init=b->entry.init;
 gh_game_title_player *actor=NULL;uint32_t handle=0,pc=0;
 gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(init,12,&actor)&&actor&&
   !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&
   live.enemy202&&live.model==gh_enemy_ems_unarmed_em00_take_model(owner,&actor->view));
 gh_enemy_actor *enemy=live.enemy202;uint8_t *p=actor->view.bytes;
 C(gh_enemy_ems_short_grab_lender(owner, &actor->view) == live.model);
 const uint16_t room = enemy->entry.entry_room;
 enemy->entry.entry_room ^= 1;
 C(!gh_enemy_ems_short_grab_lender(owner, &actor->view));
 enemy->entry.entry_room = room;
 const size_t extent = enemy->entry.resource.file_extent;
 enemy->entry.resource.file_extent = 0x527;
 C(!gh_enemy_ems_short_grab_lender(owner, &actor->view));
 enemy->entry.resource.file_extent = extent;
 C(gh_enemy_ems_short_grab_lender(owner, &actor->view) == live.model);
 gh_actor_motion *motion=&enemy->motion.motion;const gh_actor_motion original=*motion;
 const gh_actor_motion *owner_motion=live.model->motion_owner;
 const gh_motion_ik_globals *old_blend=live.model->blend_globals;
 const gh_object_view r=enemy->entry.resource;
 uint8_t *saved=malloc(actor->view.size);
 C(saved&&r.file_extent>=0x1c0);memcpy(saved,p,actor->view.size);
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(player.view.alias_f0,actor->view.alias_f0,16);
 put(p+0x2f4,0x14200);put(p+0x17a0,0);put(p+0x5f4,1);put(p+0x76c,0x3f800000);
 put(p+0x5a8,0x3f800000);put(p+0x760,0x3f800000);
 turn_release_probe release={0};
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 const gh_actor_motion_bindings mb={.model=live.model,.work=b->entry.work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
 *motion=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=motion;
 gh_actor_motion_call bind={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&mb,word(r.bytes+0x1b8),
    word(r.bytes+0x1bc),0,5,p[0x17c3]?2:0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 put(p+0x430,0x41d00000); /* sample 26 */
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x230f20,.substate67_stage=232};
 gh_actor_motion_status result=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_bytes);
 C(result==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&
   word(p+0x2f4)==0x14200&&(word(p+0x3ac)&0xffff)==0x921&&word(p+0x1870)==2&&
   word(p+0x1874)==30&&word(p+0x1878)==0x3e&&word(enemy->hitareas.units[4].bytes+0x4c)==30);
 gh_hitarea_object take;int present,index;
 C(!gh_hitarea_object_create_001fe218(init,&player.view,0,&take,&present,&pc)&&present);
 float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
 memcpy(matrix+12,actor->view.alias_f0,12);
 C(!gh_hitarea_add_sphere_001fdaf0(&take,&b->shapes,(const uint8_t*)matrix,(uint32_t[3]){0},0x41200000,&index,&pc)&&
   !gh_hitarea_object_set_active_001fd668(&take,1,&pc)&&
   !gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 uint32_t pause[2];C(!gh_hitarea_pause_words_from_elf(elf,elf_bytes,pause));
 gh_hitarea_frame ledger={0};
 gh_hitarea_frame_bindings lb={.tables=b->actors,.boot_elf=elf,.boot_elf_size=elf_bytes,
   .current_player=&player.view,.player_pause_words=pause};
 put((uint8_t*)b->entry.work+0xac,0);put((uint8_t*)b->entry.work+0xb0,0);
 C(!gh_frame_counter_advance(b->entry.work)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;
 C(!gh_hitarea_object_last_hit_actor(&take,&source)&&source==&actor->view&&word(take.bytes+0x40)==UINT32_MAX&&
   word(take.bytes+0x44)==0x003e0000&&word(take.bytes+0x4c)==30&&word(take.bytes+0x60)==3);
 uint8_t old_heat[sizeof(init->heat)],old_save[GH_CORE_SAVE_BYTES];const int old_continues=init->continue_count;
 memcpy(old_heat,init->heat,sizeof(old_heat));memcpy(old_save,b->entry.save.bytes,sizeof(old_save));
 const gh_game_mt rng=init->random;
 for(unsigned lethal=0;lethal<2;++lethal){
  init->continue_count=0;memset(init->heat,0,sizeof(init->heat));memcpy(init->heat,&(float){100},4);
  memcpy(b->entry.save.bytes+0x1c,&(uint16_t){900},2);b->entry.save.bytes[0x1f]=1;
  put(raw+0x548,((lethal?9u:28u)<<16)|100u);put(raw+0x54c,0);
  put(raw+0x2f4,0x10b00);put(raw+0x15f4,0x520);put(raw+0x5f4,0);put(raw+0x5f8,0);
  em00_take_probe probe={.split=1,.program=0x6e};
  gh_sound_control sound={.flags_ac=0x400000,.flags_b0=0x400000,.initialized=1};
  gh_player_frame_bindings pb={.player=&player,.work=b->entry.work,.init=init,.save=b->entry.save,
    .elf=elf,.elf_bytes=elf_bytes,.take_binding_known=1,.take_object=&take,.enemies=owner,.model=live.model,
    .damage_abort=arena_take_abort,.damage_context=&sound,.damage_sound=em00_take_sound,.damage_sound_context=&probe};
  gh_game_player_frame frame={.bound=1,.stage=10,.damage_stage=3,.b=pb};
  C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cba48&&
    frame.pending_damage==23&&word(raw+0x160c)==7&&frame.damage_stage==6&&probe.sounds==1&&
    (word(raw+0x548)>>16)==(lethal?0:18));
  for(unsigned retry=0;retry<2;++retry){
   gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&pb);
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x1351d8&&frame.damage_stage==7&&frame.stage==11&&
     word(raw+0x2f4)==(lethal?0x102u:0x301u)&&probe.sounds==2&&probe.successful_sounds==1&&
     word(raw+0x5f4)==(lethal?0:100)&&word(raw+0x5f8)==(lethal?0:150)&&
     (word(raw+0x548)>>16)==(lethal?0:18)&&word(raw+0x160c)==7&&!memcmp(&init->random,&rng,sizeof(rng)));
  }
 }
 C(!gh_hitarea_object_clear_shapes_001fd580(&take,&present,&pc)&&
   !gh_hitarea_object_release_empty_001fe278(&take,&pc)&&!gh_hitarea_forget_actor_native(init,&player.view));
 memcpy(p,saved,actor->view.size);free(saved);*motion=original;live.model->motion_owner=owner_motion;
 live.model->blend_globals=old_blend;
 init->continue_count=old_continues;memcpy(init->heat,old_heat,sizeof(old_heat));memcpy(b->entry.save.bytes,old_save,sizeof(old_save));
 puts("PASS R101 EM00 230F20 1B8/921 Give3E 30 -> Take23+7 -> CORE6E once, ELF living/dead exits");
}
