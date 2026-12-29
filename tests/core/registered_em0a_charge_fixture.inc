/* Same actual R100 room request/factory as the wide-kick fixture. */
static void check_registered_em0a_charge(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_object_opacity_environment *opacity,gh_game_pl_camera *camera,gh_heap *heap,const gh_bundle *room,
 const void *core,size_t core_size,const uint8_t *elf,size_t elf_size,unsigned mirror)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_game_init_state *init=entry->b.init;uint8_t *raw=entry->object.view.bytes;
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,room));
 gh_effect_create_bindings bindings={.storage={.effects=effects,.esp=esp,.emitters=emit,
   .esp_bytes=0x100180,.emitter_bytes=0x26060},.work=entry->b.work,.model=model,.random=&init->random};
 put(raw+0x2f4,0x1a00);raw[0x17c3]=(uint8_t)mirror;put(raw+0x6ec,0);put(raw+0x5fc,0);
 C(gh_effect_registered_em0a_charge_owner(model,&entry->object.view));
 gh_effects_frame_globals globals={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 gh_esp_create_bindings cb={.storage=bindings.storage,.globals=&globals,.work=entry->b.work,
   .random=&init->random,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=camera,
   .active_camera=init->active_camera,.atan_coeff=enemy->b.atan_coeff,.actors=enemy->b.actors};
 const struct {unsigned member,phase;int mode;} effects_to_check[]={
  {0x1a,0,-1},{0x1b,3,0},{0x23,3,0},{0x1c,4,-1}};
 unsigned effect_slots[4],particle_slots[4];
 for(unsigned i=0;i<4;++i){
  put(raw+0x2f4,0x1a00u|(effects_to_check[i].phase<<16));
  gh_effect_create_request request={.bank=0x58,.index=effects_to_check[i].member,
    .actor=&entry->object.view,.mode=effects_to_check[i].mode,.selector=-1};
  gh_effect_create_call effect={0};
  C(!gh_effect_create_actor_sequence_model_0014fb48(&effect,&request,word(raw+0x114),model));
  C(!gh_game_effect_create_00306528(&effect,&bindings)&&effect.complete);
  gh_effect_emitter_view emitter;C(!gh_effect_create_emitter_at(effects,effect.slot,&emitter)&&
    gh_effect_em03_emitter_is_bound(effects,&emitter));
  gh_esp_create_call particle={0};C(!gh_esp_create_begin_00300e30(&particle,effect.slot,emitter.serial));
  gh_effect_status status=gh_game_esp_create_00300e30(&particle,&cb);
  fprintf(stderr,"CHARGE_ESP member%X status%d pc%08X complete%u allocated%u\n",request.index,status,particle.frontier,particle.complete,particle.allocated);
  C(!status&&particle.complete&&particle.allocated);
  effect_slots[i]=effect.slot;particle_slots[i]=particle.slot;
 }
 put(raw+0x2f4,0x1a00);
 for(unsigned bad=0;bad<5;++bad){
  gh_actor_model clone=*model;gh_title_player_view view=entry->object.view;
  gh_effect_create_request request={.bank=0x58,.index=0x1a,.mode=-1,.selector=-1,.actor=&entry->object.view};
  const gh_actor_model *provider=model;uint32_t scale=word(raw+0x114);
  if(bad==0)request.mode=3;if(bad==1)request.actor=&view;
  if(bad==2)scale^=1;if(bad==3)provider=&clone;if(bad==4)raw[0x2f6]=2;
  gh_effect_create_call rejected={0};const gh_game_mt before=init->random;
  C(gh_effect_create_actor_sequence_model_0014fb48(&rejected,&request,scale,provider)!=GH_EFFECT_OK&&
    !rejected.active&&!memcmp(&before,&init->random,sizeof(before)));
  put(raw+0x2f4,0x1a00);
 }
 for(unsigned bad=0;bad<12;++bad){
  const gh_enemy_request request=entry->request;const gh_object_view resource=entry->resource;
  const gh_actor_motion_bindings mb=enemy->motion.motion.b;
  const uint32_t published=entry->published;const void *identity=model->native_identity;
  if(bad==0)entry->request.dependency_kind=0x20b;
  if(bad==1)entry->published=0;
  if(bad==2)model->native_identity=NULL;
  if(bad==3)entry->resource.file_extent_known=0;
  if(bad==4)entry->resource.kind=0x203;
  if(bad==5)enemy->motion.motion.b.resource++;
  if(bad==6)put(raw+0x6ec,1);
  if(bad==7)raw[0x2f7]=1;
  if(bad==8)raw[0x17c3]=2;
  if(bad==9)raw[0x2f6]=6;
  if(bad==10)enemy->timers.room_weapon_handle=1;
  if(bad==11)enemy->timers.room_weapon_stage=1;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x224090};
  const gh_game_mt before=init->random;const uint32_t state=word(raw+0x2f4),flags=word(raw+0x16d4);
  for(unsigned retry=0;retry<2;++retry){
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
     !move.substate67_motion.active&&!move.death_effect_create.active&&
     state==word(raw+0x2f4)&&flags==word(raw+0x16d4)&&!memcmp(&before,&init->random,sizeof(before)));
  }
  entry->request=request;entry->resource=resource;entry->published=(uint8_t)published;
  model->native_identity=(gh_actor_model*)identity;enemy->motion.motion.b=mb;
  put(raw+0x2f4,0x1a00);raw[0x17c3]=(uint8_t)mirror;put(raw+0x6ec,0);
  enemy->timers.room_weapon_handle=0;enemy->timers.room_weapon_stage=0;
 }
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x224090,.player_aux_698_known=1,.impact_bindings=bindings};
 C(!gh_enemy202_move_bind_opacity(&move,opacity));
 move.impact_bindings.work=NULL;const gh_game_mt start=init->random;
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
 fprintf(stderr,"CHARGE_PAUSE status%d pc%08X cursor%u motion%zX seq%zX\n",status,move.frontier,move.substate67_stage,move.substate67_motion.motion_offset,move.substate67_motion.candidate_offset);
 C(status&&move.frontier==0x306528&&move.death_effect_create.active&&!move.death_effect_create.complete&&
   move.substate67_motion.complete&&move.substate67_motion.flags==2u*mirror&&
   move.substate67_motion.motion_offset==word(entry->resource.bytes+0x950)&&
   move.substate67_motion.candidate_offset==word(entry->resource.bytes+0x954)&&
   !memcmp(&start,&init->random,sizeof(start)));
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==status&&
   move.frontier==0x306528&&!memcmp(&start,&init->random,sizeof(start)));
 move.impact_bindings=bindings;
 status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
 fprintf(stderr,"CHARGE_OPEN status%d pc%08X state%08X\n",status,move.frontier,word(raw+0x2f4));
 C(!status&&raw[0x2f6]==1&&move.death_effect_create.complete&&
   word(raw+0x1870)==10&&word(raw+0x1874)==40&&word(raw+0x1878)==0x42);
 unsigned phases=1u<<raw[0x2f6],frames=0,body_frames=0;
 while(frames++<350&&(word(raw+0x2f4)&0xffffu)==0x1a00){
  C(!gh_frame_counter_advance(entry->b.work));
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x224090,.player_aux_698_known=1,.impact_bindings=bindings};
  C(!gh_enemy202_move_bind_opacity(&move,opacity));
  status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  phases|=1u<<raw[0x2f6];
  if(status)break;
  if(raw[0x2f6]==3){
   C(enemy->motion.motion.flags==2u*mirror);
   const gh_hitarea_object *body=&enemy->hitareas.units[5];gh_title_player_view *owner;
   C(!gh_hitarea_object_actor(body,&owner)&&owner->bytes==raw&&
     word(body->bytes+0x4c)==20&&(word(body->bytes+0x44)>>16)==0x2f&&
     word(raw+0x1870)==10&&word(raw+0x1874)==40&&word(raw+0x1878)==0x42);
   ++body_frames;
  }
 }
 fprintf(stderr,"CHARGE_END frames%u status%d pc%08X state%08X phases%X\n",frames,status,move.frontier,word(raw+0x2f4),phases);
 C(!status&&(word(raw+0x2f4)&0xffffu)!=0x1a00&&(phases&0x0a)==0x0a&&body_frames);
 for(unsigned i=0;i<4;++i){
  gh_effect_emitter_view retained;gh_effect_esp_view particle;
  C(!gh_effect_create_emitter_at(effects,effect_slots[i],&retained)&&
    gh_effect_em03_emitter_is_bound(effects,&retained)&&
    !gh_effect_create_esp_at(effects,particle_slots[i],&particle)&&
    gh_effect_em03_esp_is_bound(effects,&particle));
  gh_effect_view good=retained.record;uint8_t clone[0x2f0];memcpy(clone,good.bytes,sizeof(clone));
  retained.record.bytes=clone;C(!gh_effect_em03_emitter_is_bound(effects,&retained));
 }
 /* Independently exercise the authored recovery branch, without replacing
  * the real MT-selected 66 successor above. */
 put(raw+0x2f4,0x00041a00);put(raw+0x5fc,0);put(raw+0x3ac,0);frames=0;
 while(frames++<120&&(word(raw+0x2f4)&0xffffu)==0x1a00){
  C(!gh_frame_counter_advance(entry->b.work));
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x224090,.player_aux_698_known=1,.impact_bindings=bindings};
  C(!gh_enemy202_move_bind_opacity(&move,opacity));
  status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(status)break;
 }
 fprintf(stderr,"CHARGE_RECOVERY frames%u status%d pc%08X state%08X\n",frames,status,move.frontier,word(raw+0x2f4));
 C(!status&&(word(raw+0x2f4)&0xffffu)!=0x1a00);
 (void)heap;
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emit);
 puts("PASS registered EM0A charge: actual factory, authored motion/Give/effects, prefix retry and owner failures");
}
