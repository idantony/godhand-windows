/* The original selector publishes 58:20 from MD2 8E4 on its first sample. */
static int check_r103_md2_timed(gh_enemy_ems *owner,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_size,const gh_effect_create_bindings *effects,gh_disc *disc)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle=0;
 CHECK(!gh_enemy_manager_get_00290868(init,5,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=live.model;
 const gh_object_view resource=entry->resource;
 const gh_actor_model old_model=*model;const gh_game_mt saved_random=init->random;
 const gh_actor_motion original=*m;
 uint8_t *p=actor->view.bytes,*before=malloc(actor->view.size),*parts=malloc((size_t)model->part_count*0x220);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};uint8_t *score=entry->b.save.bytes+0x1c;const uint32_t old_score=word(score);
 CHECK(before&&parts&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(before,p,actor->view.size);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+0x220*i,model->parts[i].bytes,0x220);
 CHECK(model->motion_owner==m&&entry->initialize.model.occurrence==2&&gh_enemy_entry_model_has_registered_resource(model));
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(player.view.alias_f0,(float[]){0,0,2},12);
 memcpy(score,&(uint16_t){1631},2);memcpy(p+0x2f4,&(uint32_t){0x1500},4);p[0x17c3]=0;
 memcpy(p+0x548,&(uint32_t){0x00940094},4);memcpy(p+0x618,&(float){2},4);
 memcpy(p+0x5a8,&(float){1},4);memset(actor->view.alias_f0,0,12);memset(p+0x104,0,4);memset(p+0x760,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 /* At rank two this distance and seed select 8E4 after two draws. */
 gh_game_mt expected;uint32_t draw;
 gh_game_mt_seed_0030f2b0(&init->random,1);expected=init->random;
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u));
 gh_enemy202_move move={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x21a538,.impact_bindings=*effects};
 /* Stop at the camera between the real 0 -> 1 sample and its queued effects. */
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
  move.frontier==0x26ef60&&move.substate67_stage==8&&move.pending_ai_pc==0x21a538&&
  move.reaction_resource_offset==0x8e4&&word(p+0x2f4)==0x00011500u&&!p[0x17c3]&&
  word(p+0x430)==0x3f800000&&!p[0x436]&&!memcmp(&expected,&init->random,sizeof(expected)));
 const gh_actor_motion_invocation *issued=&m->original_call;
 CHECK(resource.file_extent>=0x344a40+0xac+12&&m->motion.offset==0x342840&&m->sequence_offset==0x344a40&&
  issued->complete&&issued->release_previous&&!issued->start_frame_bits&&!issued->flags&&issued->blend_frames==10&&
  issued->motion_offset==word(resource.bytes+0x8e4)&&issued->candidate_offset==word(resource.bytes+0x8e8));
 const uint8_t *seq=resource.bytes+m->sequence_offset,*record=seq+0xac;
 gh_title_player_view clone=actor->view;
 CHECK(word(seq+0x14)==0x000100ac&&seq[0x1c]==1&&!word(record)&&word(record+4)==0x58000000&&
  word(record+8)==0x0007ff20&&gh_effect_registered_em0a_timed_record(model,&actor->view)==record&&
  !gh_effect_registered_em0a_timed_record(model,&clone));
 CHECK((word(p+0x3ac)>>16)==1&&word(p+0x3b0)==0x2058&&!word(p+0x3b4)&&word(p+0x3b8)==0x7ff);
 gh_actor_motion bound=*m;
 uint8_t packet[14],mask[32];const uint8_t *slots=effects->storage.emitters+0x26000;
 memcpy(packet,p+0x3ae,sizeof(packet));memcpy(mask,slots,sizeof(mask));
 for(unsigned bad=0;bad<20;bad++){
  gh_enemy202_move probe=move;
  switch(bad){
   case 0:p[0x3ae]=2;break;
   case 1:p[0x3b0]++;break;
   case 2:p[0x3b1]=0x1e;break;
   case 3:p[0x3b4]=1;break;
   case 4:p[0x3b8]=0;break;
   case 5:p[0x3b9]^=0x80;break;
   case 6:probe.reaction_resource_offset=0x8d8;break;
   case 7:probe.runtime.motion=&bound;break;
   case 8:m->motion.offset++;break;
   case 9:m->sequence_offset=word(resource.bytes+0x8ec);m->original_call.candidate_offset=m->sequence_offset;break;
   case 10:m->original_call.release_previous=0;break;
   case 11:m->original_call.blend_frames--;break;
   case 12:m->original_call.flags=2;break;
   case 13:m->original_call.start_frame_bits=0x3f800000;break;
   case 14:m->original_call.candidate_offset++;break;
   case 15:m->b.borrowed_resource_handle=1;break;
   case 16:entry->resource.source.generation++;break;
   case 17:entry->initialize.model.occurrence=1;break;
   case 18:p[0x2f7]=1;break;
   case 19:p[0x17c3]=1;break;
  }
  const gh_actor_motion_status rejected=gh_enemy_sequence_effects_0014fb48(&probe);
  if(rejected!=GH_ACTOR_MOTION_UNSUPPORTED||probe.frontier!=0x14fb48)
   fprintf(stderr,"MD2 timed negative %u status%u pc%X\n",bad,rejected,probe.frontier);
  CHECK(rejected==GH_ACTOR_MOTION_UNSUPPORTED&&probe.frontier==0x14fb48&&!probe.death_effect_cursor&&
   !probe.death_effect_create.active&&!memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(p+0x3ae,packet,sizeof(packet));*m=bound;entry->resource=resource;
  entry->initialize.model.occurrence=2;p[0x2f7]=p[0x17c3]=0;
 }
 gh_enemy202_move skip=move;p[0x436]=1;
 CHECK(!gh_enemy_sequence_effects_0014fb48(&skip)&&skip.death_effect_cursor==1&&
  !skip.death_effect_create.active&&!memcmp(mask,slots,sizeof(mask)));
 p[0x436]=0;
 /* Suspend before allocation and revalidate the issued C1 on retry. */
 gh_effect_create_call *call=&move.death_effect_create;
 move.impact_bindings.work=NULL;
 CHECK(gh_enemy_sequence_effects_0014fb48(&move)&&move.frontier==0x306528&&call->active&&
  !call->complete&&!move.death_effect_cursor&&call->configuration_model==model&&call->request.actor==&actor->view&&
  call->request.bank==0x58&&call->request.index==0x20&&!call->request.mode&&call->request.selector==-1);
 move.impact_bindings.work=effects->work;m->original_call.release_previous=0;
 CHECK(gh_enemy_sequence_effects_0014fb48(&move)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x14fb48&&
  !move.death_effect_cursor&&!memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_effect_create_bindings factory=*effects;factory.model=model;
 CHECK(gh_game_effect_create_00306528(call,&factory)==GH_EFFECT_UNSUPPORTED&&call->frontier==0x303a30&&
  !call->complete&&!memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
 m->original_call.release_previous=1;
 call->request.mode=1;
 CHECK(gh_game_effect_create_00306528(call,&factory)==GH_EFFECT_UNSUPPORTED&&call->frontier==0x303a30&&
  !call->complete&&!memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
 call->request.mode=0;
 const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
 const gh_actor_motion_status resumed=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
 if(resumed)fprintf(stderr,"MD2 timed resume status%u pc%X stage%u row%u count%u cursor%u\n",
  resumed,move.frontier,call->stage,call->row,call->count,move.death_effect_cursor);
 CHECK(!resumed&&move.original_returned&&move.death_effect_cursor==1&&call->complete&&call->count==4&&call->row==4);
 init->active_camera=active;init->camera=identity;
 gh_effect_view est;CHECK(!gh_effect_est_at_00306030(effects->storage.effects,0x58,0x20,&est)&&
  word(est.bytes+4)==4&&est.size>=16+4*0x2f0);
 unsigned created=0;
 for(unsigned slot=0;slot<256;slot++){
  const uint32_t bit=0x80000000u>>(slot&31),offset=4*(slot>>5);
  if(!((word(mask+offset)^word(slots+offset))&bit))continue;
  gh_effect_emitter_view v;
  CHECK(created<4&&!gh_effect_create_emitter_at(effects->storage.effects,slot,&v)&&v.initialized&&
   v.model==model&&v.actor==&actor->view&&v.part==model->parts+(created<2?16:10)&&
   v.record.bytes==est.bytes+16+created*0x2f0&&v.record.bytes[0x133]==(created&1?0x12:9)&&
   word(v.payload+0x18c)==0x00200058u&&gh_effect_em00_attack_emitter_is_bound(&v));
  created++;
 }
 memcpy(mask,slots,sizeof(mask));
 CHECK(created==4&&!gh_enemy_sequence_effects_0014fb48(&move)&&move.death_effect_cursor==1&&
  !memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(!check_r103_md2_strike_voice(enemy,disc,0x8e4,1)&&!memcmp(&expected,&init->random,sizeof(expected)));
 *model=old_model;*m=original;memcpy(p,before,actor->view.size);
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+0x220*i,0x220);
 memcpy(score,&old_score,4);init->random=saved_random;free(before);free(parts);
 puts("PASS R103 MD2 stamp5 real 8E4 C1 frame-zero 58:20, four EST rows, 2 MT, loop skip, 20 dispatch rejects and two factory retry rejects");
 return 0;
}
