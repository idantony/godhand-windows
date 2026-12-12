/* Called with the actual zero-HP Take/stun/rank/impact output, not a replaced
 * packed state. Private original effect storage and real camera/scene services. */
typedef struct {gh_actor_model *model;const gh_title_player_view *actor;unsigned attempts,accepted;} md2_zero_move_sound;
static gh_actor_motion_status md2_zero_move_cue(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 md2_zero_move_sound *p=opaque;
 CHECK(r->model==p->model&&r->actor&&r->actor->bytes==p->actor->bytes);
 if(r->sequence_owner){gh_sequence_sound_proof proof;CHECK(gh_actor_motion_sequence_sound_proof(r,&proof));}
 else CHECK(r->bank==1&&r->program==(int16_t)death_half(p->actor->bytes+0x424)&&!r->part&&!r->other_actor);
 ++p->attempts;*handle=0;*pc=0x2cba48;
 if(p->attempts==1)return GH_ACTOR_MOTION_CALLEE;
 ++p->accepted;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_registered_md2_zero_hp_move(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_room_state *room,gh_disc *disc,
 const gh_bundle *room_bundle,const gh_scene_nearcheck *navigation,unsigned arm)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=entry->b.init;uint8_t *a=entry->object.view.bytes;
 const size_t bytes=entry->object.view.size,part_bytes=0x220u*model->parts_allocated;
 CHECK(word(a+0x2f4)==0x701&&!death_half(a+0x54a)&&!word(a+0x17ac)&&word(a+0x17b4)==12&&
  (death_half(a+0x3ac)&0x12cu)==8&&motion->motion.offset==word(entry->resource.bytes+(arm==1?0xb44:0xb3c)));
 uint8_t *saved=malloc(bytes),*parts=malloc(part_bytes),*before=malloc(bytes);CHECK(saved&&parts&&before);
 memcpy(saved,a,bytes);for(unsigned i=0;i<model->parts_allocated;++i)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_actor_motion original=*motion;const gh_actor_model saved_model=*model;
 const gh_enemy_actor_bindings saved_bindings=enemy->b;const gh_object_view resource=entry->resource;
 const gh_game_mt random=init->random;const gh_boot_work work=*entry->b.work;
 const uint8_t ambient=init->enemies[0x518];
 const uint8_t wait=init->enemies[0x53e];const uint32_t defeats=word(room->active+0x1610);
 const gh_game_camera *active=init->active_camera;const gh_game_camera identity=init->camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 float eye[4];memcpy(eye,entry->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 const float rate=1;enemy->b.canonical_rate=&rate;
 for(unsigned bad=0;bad<12;++bad){
  memcpy(a,saved,bytes);*motion=original;*model=saved_model;entry->resource=resource;
  if(bad==0)motion->original_call.release_previous=0;
  if(bad==1)motion->original_call.blend_frames=3;
  if(bad==2)++motion->original_call.candidate_offset;
  if(bad==3)motion->original_call.model=NULL;
  if(bad==4)motion->b.resource_bytes--;
  if(bad==5)memcpy(a+0x17b4,&(uint32_t){11},4);
  if(bad==6)a[0x2f7]=1;
  if(bad==7)a[0x17c3]=1;
  if(bad==8)memcpy(a+0x3ac,&(uint16_t){4},2);
  if(bad==9)entry->resource.source.generation++;
  if(bad==10)motion->b.borrowed_resource_handle=1;
  gh_title_player_view fake=player->view;const gh_title_player_view *source=bad==11?&fake:&player->view;
  memcpy(before,a,bytes);const gh_actor_motion untouched=*motion;
  gh_enemy202_move move={.stage=8};
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,source,elf,elf_size);
  if(!status||move.frontier!=0x24c0f0||move.state1_phase||memcmp(before,a,bytes)||memcmp(&untouched,motion,sizeof(untouched))||memcmp(&random,&init->random,sizeof(random)))
   fprintf(stderr,"MD2_ZERO_DENY arm%u bad%u status%u pc%08X phase%u raw%d motion%d MT%d\n",arm,bad,status,move.frontier,move.state1_phase,!memcmp(before,a,bytes),!memcmp(&untouched,motion,sizeof(untouched)),!memcmp(&random,&init->random,sizeof(random)));
  CHECK(status&&move.frontier==0x24c0f0&&!move.state1_phase&&!memcmp(before,a,bytes)&&
   !memcmp(&untouched,motion,sizeof(untouched))&&!memcmp(&random,&init->random,sizeof(random)));
 }
 memcpy(a,saved,bytes);*motion=original;*model=saved_model;entry->resource=resource;
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,room_bundle));
 gh_effect_create_bindings effect={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
  .work=entry->b.work,.random=&init->random,.atan_coeff=enemy->b.atan_coeff};
 effect.storage.actor_match=gh_effect_create_actor_match;effect.storage.context=effects;
 original_motion_release_fixture release={&effect,&entry->object.view,0,0,0};
 md2_zero_move_sound sound={model,&entry->object.view,0,0};
 motion->b.effect=original_motion_release;motion->b.context=&release;
 motion->b.sound=md2_zero_move_cue;motion->b.sound_context=&sound;
 init->enemies[0x53e]=5;unsigned frames=0,created=0;
 do{
  gh_enemy202_move move={.stage=8,.impact_bindings=effect};
  if(!frames)move.impact_bindings.storage.effects=NULL;
  CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(!frames){
   if(move.frontier!=0x2a8608)fprintf(stderr,"MD2_ZERO_BIND arm%u status%u pc%08X phase%u row%zX releaseCalls%u\n",arm,status,move.frontier,move.state1_phase,(size_t)move.reaction_resource_offset,release.attempts);
   CHECK(status&&move.frontier==0x2a8608&&move.state1_phase==8&&move.substate67_motion.complete&&
    move.substate67_motion.release_previous&&move.substate67_motion.motion_offset==word(resource.bytes+0xabc)&&
    move.substate67_motion.candidate_offset==word(resource.bytes+0xac0)&&
    !move.substate67_motion.start_frame_bits&&move.substate67_motion.blend_frames==5&&!move.substate67_motion.flags&&
    !sound.attempts&&!memcmp(&random,&init->random,sizeof(random)));
   const gh_object_source_witness source=entry->resource.source;
   const gh_actor_motion paused=*motion;memcpy(before,a,bytes);
   const unsigned released=release.attempts;entry->resource.source.generation++;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x24c0f0&&
    !memcmp(before,a,bytes)&&!memcmp(&paused,motion,sizeof(paused))&&release.attempts==released);
   entry->resource.source=source;
   const gh_actor_motion bound=*motion;memcpy(before,a,bytes);
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x2a8608&&
    !memcmp(before,a,bytes)&&!memcmp(&bound,motion,sizeof(bound)));
   move.impact_bindings=effect;
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   CHECK(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48&&move.state1_phase==9&&
    move.death_effect_create.complete&&sound.attempts==1);++created;
   const gh_game_mt after_effect=init->random;const unsigned effects_row=move.death_effect_create.row;
   const gh_effect_release_bindings retained_storage=move.impact_bindings.storage;
   move.impact_bindings.storage.effects=NULL;
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   CHECK(move.death_effect_create.row==effects_row&&!memcmp(&after_effect,&init->random,sizeof(after_effect)));
   /* A missing release owner remains retryable before clearing retained100. */
   CHECK(status&&move.frontier==0x306200&&move.substate67_stage==19&&
    !init->enemies[0x518]&&(word(a+0x16d0)&0x100u));
   memcpy(before,a,bytes);const gh_game_mt paused_rng=init->random;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x306200&&
    !memcmp(before,a,bytes)&&!memcmp(&paused_rng,&init->random,sizeof(paused_rng)));
   init->enemies[0x518]=1;
   move.impact_bindings.storage=retained_storage;
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  }
  if(status)fprintf(stderr,"MD2_ZERO_MOVE arm%u frame%u status%u pc%08X phase%u state%08X sample%08X\n",arm,frames,status,move.frontier,move.state1_phase,word(a+0x2f4),word(a+0x430));
  CHECK(!status&&move.original_returned&&!death_half(a+0x54a)&&word(a+0x17b4)==12&&
   motion->motion.offset==word(resource.bytes+0xabc)&&motion->sequence_offset==word(resource.bytes+0xac0));
  const gh_game_mt completed=init->random;memcpy(before,a,bytes);
  CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
   !memcmp(before,a,bytes)&&!memcmp(&completed,&init->random,sizeof(completed)));
  ++frames;
 }while(death_half(a+0x2f4)==0x0701&&frames<160);
 CHECK(frames>1&&frames<160&&word(a+0x2f4)==0x102&&init->enemies[0x53e]==4&&created==1&&sound.accepted&&
  word(room->active+0x1610)==defeats);
 gh_effect_create_forget_on_owner_destroy(effects);free(esp);free(emit);free(effects);free(core);
 *motion=original;*model=saved_model;memcpy(a,saved,bytes);enemy->b=saved_bindings;entry->resource=resource;
 for(unsigned i=0;i<model->parts_allocated;++i)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 *entry->b.work=work;init->random=random;init->enemies[0x518]=ambient;init->enemies[0x53e]=wait;init->camera=identity;init->active_camera=(gh_game_camera*)active;
 free(before);free(parts);free(saved);
 printf("PASS zero-HP MD2 B%02X Take-to-Move: %u continuous ABC C1 frames, original effect and landing wait, C1/effect/sound retries,12 refusals, no early room count; sound contract only\n",arm==1?0x44:0x3c,frames);
 return 0;
}
