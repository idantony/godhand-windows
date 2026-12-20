/* Real registered PL00 ledger and MD2 resource; sample the issued fall
 * before a new Take overwrites the preceding savedHP/power. */
typedef struct {const gh_actor_model *model;unsigned core,local;} md2_rank3_ground_cue;
static gh_actor_motion_status md2_rank3_ground_sound(void *context,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 md2_rank3_ground_cue *cue=context;
 CHECK(r->model==cue->model&&r->actor&&r->actor->bytes==cue->model->root.bytes);
 unsigned *count=r->bank?&cue->local:&cue->core;
 CHECK(r->bank?(r->bank==1&&(uint16_t)r->program==(uint16_t)(word(r->actor->bytes+0x424)+0x14u)):
       r->program==0xf7);
 ++*count;if(*count==1){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_registered_md2_rank3_ground(gh_enemy_actor *enemy,gh_game_title_player *player)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *m=&enemy->motion.motion;gh_game_init_state *init=entry->b.init;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t *a=entry->object.view.bytes;
 const size_t size=entry->object.view.size,part_bytes=0x220u*model->parts_allocated;
 uint8_t *saved=malloc(size),*before=malloc(size),*parts=malloc(part_bytes);CHECK(saved&&before&&parts);
 memcpy(saved,a,size);for(unsigned i=0;i<model->parts_allocated;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_actor_motion original=*m;const gh_actor_model old_model=*model;const gh_object_view resource=entry->resource;
 const gh_game_mt random=init->random;uint8_t heat[sizeof(init->heat)],packet[0x70];
 CHECK(body->size<=sizeof(packet));memcpy(packet,body->bytes,body->size);memcpy(heat,init->heat,sizeof(heat));
 const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
  death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&death_half(body->bytes+0x44)==10);
 for(unsigned sample=0;sample<2;sample++)for(unsigned mirror=0;mirror<2;mirror++)for(unsigned trial=0;trial<12;trial++){
  memcpy(a,saved,size);*m=original;*model=old_model;entry->resource=resource;
  memcpy(body->bytes,packet,body->size);memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  registered_md2_getup_release release={.actor=&model->root};m->b.effect=registered_md2_getup_release_probe;m->b.context=&release;
  const size_t row=mirror?0xac4:0xabc;gh_actor_motion_call bind={0};uint32_t pc=0;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),word(resource.bytes+row+4),
        0,5,2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind));
  memcpy(a+0x2f4,&(uint32_t){0x10701},4);a[0x17c3]=(uint8_t)mirror;
  memcpy(a+0x430,&(float){sample?48:51},4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&death_half(a+0x3ac)==0x218);
  const float next=m->sequence_time+1;memcpy(a+0x430,&next,4);
  const unsigned hp=sample?16:28,prior=sample?28:40;
  memcpy(a+0x54a,&(uint16_t){(uint16_t)hp},2);memcpy(a+0x17ac,&prior,4);memcpy(a+0x17b4,&(uint32_t){12},4);
  memcpy(a+0x16d0,&(uint32_t){0x04201082},4);memcpy(a+0x16d4,&(uint32_t){sample?0x08000000:0x08000001},4);
  memcpy(a+0x17cc,&(float){sample?99:50},4);memset(a+0x54c,0,4);memset(a+0x770,0,4);memset(a+0x1734,0,4);memset(a+0x1740,0,4);
  memset(a+0x17ca,0,2);memset(a+0x17b9,0,4);a[0x17bb]=a[0x17bd]=1;
  memcpy(a+0x16e8,&(uint32_t){trial==1?190:0},4);memset(a+0x16ec,0,4);
  md2_rank3_ground_cue cue={.model=model};m->b.sound=md2_rank3_ground_sound;m->b.sound_context=&cue;
  gh_game_mt expected;uint32_t draw;
  /* Force a successful recovery roll. Positive stun must still prevent refund. */
  for(unsigned seed=1;;seed++){
   CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
   if(draw%3u==0)break;
  }
  const gh_game_mt untouched=init->random;
  if(trial==2)m->original_call.release_previous=0;
  if(trial==3)m->original_call.candidate_offset+=4;
  if(trial==4)m->b.borrowed_resource_handle=1;
  if(trial==5)entry->resource.source.generation++;
  if(trial==6)a[0x17c3]^=1;
  if(trial==7)a[0x41c]^=1;
  if(trial==8)memcpy(a+0x17cc,&(uint32_t){0x7fc00000},4);
  if(trial==9)memset(a+0x17cc,0,4);
  if(trial==10)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  gh_title_player_view fake=player->view;const gh_title_player_view *consumer=trial==11?&fake:&player->view;
  memcpy(before,a,size);gh_enemy202_hit_call hit={0};
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,consumer,3,&pc);
  if(trial>=2){
   if(!status||hit.phase||memcmp(before,a,size)||memcmp(&untouched,&init->random,sizeof(untouched)))
    fprintf(stderr,"MD2 ground negative trial%u mirror%u sample%u status%u pc%X phase%u\n",trial,mirror,sample,status,pc,hit.phase);
   CHECK(status&&!hit.phase&&!memcmp(before,a,size)&&!memcmp(&untouched,&init->random,sizeof(untouched)));
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,consumer,3,&pc)&&!hit.phase&&!memcmp(before,a,size)&&
     !memcmp(&untouched,&init->random,sizeof(untouched)));continue;
  }
  if(trial==1){
   CHECK(status&&pc==0x2cba48&&death_half(a+0x54a)==hp-12&&word(a+0x17ac)==hp&&word(a+0x16e8)==210&&
     cue.core==1&&!cue.local&&!memcmp(&untouched,&init->random,sizeof(untouched)));
   status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc);
   CHECK(status&&pc==0x2cba48&&cue.core==2&&cue.local==1&&death_half(a+0x54a)==hp-12&&
     word(a+0x16e8)==210&&!memcmp(&untouched,&init->random,sizeof(untouched)));
   status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc);
   CHECK(cue.core==2&&cue.local==2&&!word(a+0x16e8)&&word(a+0x16ec)==300);
  }else CHECK(!cue.core&&!cue.local&&word(a+0x16e8)==20);
  if(status)fprintf(stderr,"rank3 grounded sample%u mirror%u trial%u status%u pc%X phase%u\n",sample,mirror,trial,status,pc,hit.phase);
  CHECK(!status&&hit.phase==5&&hit.reacted&&word(a+0x2f4)==0x701&&death_half(a+0x54a)==hp-12&&
    word(a+0x17ac)==hp&&word(a+0x17b4)==12&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(before,a,size);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&!memcmp(before,a,size)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 }
 memcpy(a,saved,size);*m=original;*model=old_model;entry->resource=resource;
 memcpy(body->bytes,packet,body->size);memcpy(init->heat,heat,sizeof(heat));init->random=random;
 for(unsigned i=0;i<model->parts_allocated;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 free(parts);free(before);free(saved);
 puts("PASS rank3 MD2 stunned ABC/AC4 SEQ218: retained prior HP overwritten, two recovery draws without refund, pressure voice retries,10 preflight refusals");return 0;
}

/* Independent real registered MD2/PL00 ledger: Take selects the state;
 * only the initial HP/timer/pose and matching scene services are component inputs. */
static int check_registered_md2_stunned_fall(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_room_state *room,gh_disc *disc,
 const gh_bundle *room_bundle,const gh_scene_nearcheck *navigation,unsigned hp_before,size_t prior_row)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=entry->b.init;uint8_t *a=entry->object.view.bytes;
 const size_t bytes=entry->object.view.size,part_bytes=0x220u*model->parts_allocated;
 uint8_t *saved=malloc(bytes),*parts=malloc(part_bytes),*before=malloc(bytes);CHECK(saved&&parts&&before);
 memcpy(saved,a,bytes);for(unsigned i=0;i<model->parts_allocated;++i)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_actor_motion original=*motion;const gh_actor_model saved_model=*model;
 const gh_enemy_actor_bindings saved_bindings=enemy->b;const gh_object_view resource=entry->resource;
 gh_game_mt random=init->random;const gh_game_mt original_random=init->random;const gh_boot_work work=*entry->b.work;
 uint8_t heat[sizeof(init->heat)],packet[0x70];memcpy(heat,init->heat,sizeof(heat));
 gh_hitarea_object *body=&enemy->hitareas.units[0];CHECK(body->size<=sizeof(packet));memcpy(packet,body->bytes,body->size);
 const gh_core_save_view original_save=entry->b.save;uint8_t save[GH_CORE_SAVE_BYTES]={0};entry->b.save=(gh_core_save_view){save,sizeof(save)};
 const uint8_t ambient=init->enemies[0x518];
 const uint8_t wait=init->enemies[0x53e];const uint32_t defeats=word(room->active+0x1610);
 const gh_game_camera *active=init->active_camera;const gh_game_camera identity=init->camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 /* Collision publication happens in isolation at (1000,0,1000). The
  * second fall needs an actual floor or 209E10 takes the 50-unit pit
  * death. Place the pair on the fixture's R100 terrain for this trajectory. */
 float player_root[3],player_world[3];
 memcpy(player_root,player->view.alias_f0,12);memcpy(player_world,player->view.bytes+0xb0,12);
 if(hp_before==27){
  const float root[3]={4.38f,0,23.52f},from[3]={5.32f,0,22.88f};
  memcpy(entry->object.view.alias_f0,root,12);memcpy(a+0x490,root,12);memcpy(a+0xb0,root,12);
  memcpy(player->view.alias_f0,from,12);memcpy(player->view.bytes+0xb0,from,12);
 }
 float eye[4];memcpy(eye,entry->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 const float rate=1;enemy->b.canonical_rate=&rate;
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,room_bundle));
 /* Use one owner for both EST row verification and effect allocation. */
 gh_game_effects *saved_effects=entry->b.effects;
 entry->b.effects=effects;enemy->b.entry.effects=effects;
 gh_effect_create_bindings effect={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
  .work=entry->b.work,.random=&init->random,.atan_coeff=enemy->b.atan_coeff};
 effect.storage.actor_match=gh_effect_create_actor_match;effect.storage.context=effects;
 original_motion_release_fixture release={&effect,&entry->object.view,0,0,0};
 md2_zero_move_sound sound={model,&entry->object.view,0,0};
 motion->b.effect=original_motion_release;motion->b.context=&release;
 motion->b.sound=md2_zero_move_cue;motion->b.sound_context=&sound;
 /* Issue and sample the actual prior caller: front9D0/9D8 at3 or original
  * 2580B8 ADC at33. The real Give12 ledger below selects0701. */
 CHECK(prior_row==0x9d0||prior_row==0x9d8||prior_row==0xadc);
 const unsigned prior_blend=prior_row==0xadc?3:2;
 const uint32_t sample_bits=prior_row==0xadc?0x42040000u:0x40400000u;
 memcpy(a+0x2f4,&(uint32_t){prior_row==0xadc?0x0f01u:0x0101u},4);a[0x17c3]=0;
 gh_actor_motion_call prior={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&prior,motion,&motion->b,
  word(resource.bytes+prior_row),word(resource.bytes+prior_row+4),0,prior_blend,0,1)&&!gh_actor_motion_call_step_002a8578(&prior));
 for(unsigned sample=0;sample<80&&word(a+0x430)!=sample_bits;++sample){int ended;uint32_t pc=0;
  sound.attempts=1;CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));}
 CHECK(word(a+0x430)==sample_bits&&!death_half(a+0x3ac));
 memcpy(a+0x2f4,&(uint32_t){prior_row==0xadc?0x00010f01u:0x00010101u},4);memcpy(a+0x54a,&(uint16_t){(uint16_t)hp_before},2);
 memcpy(a+0x16d0,&(uint32_t){0x04200182},4);memcpy(a+0x16d4,&(uint32_t){0x08000000},4);
 memcpy(a+0x17cc,&(float){hp_before==30?1.f:150.f},4);memset(a+0x54c,0,4);memset(a+0x1734,0,4);
 memset(a+0x1740,0,4);a[0x17c1]=0;memset(init->enemies+0x514,0,4);init->heat[0x10]=0;
 /* A real CORE4 attachment accompanies the matching retained stun bit. */
 gh_effect_create_call stun={0};effect.model=model;
 CHECK(!gh_effect_create_registered_em0a_stun_part4_00306900(&stun,&entry->object.view,model)&&
  !gh_game_effect_create_00306528(&stun,&effect)&&stun.complete);
 CHECK(!gh_effect_create_bind_trail_pools(effects,entry->b.pools));
 random=init->random;uint32_t pc=0;gh_enemy202_hit_call hit={0};
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&hit.phase==5&&hit.reacted&&
  word(a+0x2f4)==0x701&&death_half(a+0x54a)==hp_before-12&&word(a+0x17ac)==hp_before&&word(a+0x17b4)==12&&
  !memcmp(&random,&init->random,sizeof(random)));
 gh_game_mt expected=random;uint32_t draw=0;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 const uint32_t prior_stun=word(a+0x5b4);
 const gh_actor_motion_status stun_status=gh_enemy202_hit_stun_0028ed28(enemy,&pc);
 if(stun_status||word(a+0x5b4)!=prior_stun||memcmp(&expected,&init->random,sizeof(expected)))
  fprintf(stderr,"MD2_STUN_POST status%u pc%X old%u new%u MT%u/%u timer%08X\n",stun_status,pc,prior_stun,word(a+0x5b4),init->random.index,expected.index,word(a+0x17cc));
 CHECK(!stun_status&&word(a+0x5b4)==prior_stun&&!memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(!gh_enemy202_hit_rank_001fa280(enemy,elf+0x3bf160-0xff000,&pc));
 hit.phase=9;CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player->view,&pc)&&hit.phase==10);
 random=init->random;sound.attempts=sound.accepted=0;
 uint8_t *post=malloc(bytes);CHECK(post);memcpy(post,a,bytes);const gh_actor_motion selected=*motion;
 for(unsigned bad=0;bad<17;++bad){
  memcpy(a,post,bytes);*motion=selected;entry->resource=resource;
  if(bad==0)motion->original_call.release_previous=0;
  if(bad==1)motion->original_call.blend_frames=prior_row==0xadc?2:3;
  if(bad==2)++motion->original_call.candidate_offset;
  if(bad==3)motion->original_call.model=NULL;
  if(bad==4)motion->b.resource_bytes--;
  if(bad==5)memcpy(a+0x17b4,&(uint32_t){11},4);
  if(bad==6)a[0x2f7]=1;if(bad==7)a[0x17c3]=1;
  if(bad==8)memcpy(a+0x3ac,&(uint16_t){0x100},2);
  if(bad==9)entry->resource.source.generation++;
  if(bad==10)motion->b.borrowed_resource_handle=1;
  if(bad==12)memset(a+0x17cc,0,4);
  if(bad==13)memcpy(a+0x17cc,&(uint32_t){0x7fc00000},4);
  if(bad==14)memcpy(a+0x17ac,&(uint32_t){hp_before+1},4);
  if(bad==15)memcpy(a+0x16d0,&(uint32_t){word(a+0x16d0)&~0x80u},4);
  if(bad==16)memset(a+0x54a,0,2);
  gh_title_player_view fake=player->view;const gh_title_player_view *source=bad==11?&fake:&player->view;
  memcpy(before,a,bytes);const gh_actor_motion untouched=*motion;gh_enemy202_move denied={.stage=8};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&denied,enemy,source,elf,elf_size);
  if(!status||denied.frontier!=0x24c0f0||denied.state1_phase||memcmp(before,a,bytes)||memcmp(&untouched,motion,sizeof(untouched)))
   fprintf(stderr,"MD2_STUN_DENY hp%u bad%u status%u pc%X phase%u raw%d motion%d\n",hp_before,bad,status,denied.frontier,denied.state1_phase,!memcmp(before,a,bytes),!memcmp(&untouched,motion,sizeof(untouched)));
  CHECK(status&&denied.frontier==0x24c0f0&&!denied.state1_phase&&!memcmp(before,a,bytes)&&
   !memcmp(&untouched,motion,sizeof(untouched))&&!memcmp(&random,&init->random,sizeof(random)));
 }
 memcpy(a,post,bytes);*motion=selected;entry->resource=resource;free(post);
 gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};uint32_t clock=0;
 CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 const gh_effects_frame_bindings fx={.storage=effect.storage,.work=effect.work,.init=init,
  .current_player=&player->view,.globals=&globals,.profile=&profile,.clock=stamp19_effect_clock,
  .clock_context=&clock,.atan_coeff=effect.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=enemy->b.actors,.camera=&camera};
 init->enemies[0x53e]=6;unsigned frames=0,created=0,repeated=0;
 gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
 do{
  gh_enemy202_move move={.stage=8,.impact_bindings=effect,.grab_buttons=&buttons};
  if(!frames)move.impact_bindings.storage.effects=NULL;
  CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(!frames){
   if(move.frontier!=0x2a8608)fprintf(stderr,"MD2_STUN_BIND hp%u status%u pc%08X phase%u row%zX releaseCalls%u\n",hp_before,status,move.frontier,move.state1_phase,(size_t)move.reaction_resource_offset,release.attempts);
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
  if(status||!move.original_returned||death_half(a+0x54a)!=hp_before-12*(1+repeated)||word(a+0x17b4)!=12||
     motion->motion.offset!=word(resource.bytes+0xabc)||motion->sequence_offset!=word(resource.bytes+0xac0))
   fprintf(stderr,"MD2_STUN_MOVE hp%u frame%u status%u pc%08X phase%u state%08X sample%08X returned%u remaining%u retained%u clip%zX seq%zX repeated%u\n",
    hp_before,frames,status,move.frontier,move.state1_phase,word(a+0x2f4),word(a+0x430),move.original_returned,
    death_half(a+0x54a),word(a+0x17b4),(size_t)motion->motion.offset,(size_t)motion->sequence_offset,repeated);
  CHECK(!status&&move.original_returned&&death_half(a+0x54a)==hp_before-12*(1+repeated)&&word(a+0x17b4)==12&&
   motion->motion.offset==word(resource.bytes+0xabc)&&motion->sequence_offset==word(resource.bytes+0xac0));
  const gh_game_mt completed=init->random;memcpy(before,a,bytes);
  CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
   !memcmp(before,a,bytes)&&!memcmp(&completed,&init->random,sizeof(completed)));
  /* The scene advances effects after each Move. In particular the first
   * knockdown emitter has to be initialized before the next C1 release. */
  if(hp_before==27){
   gh_game_effects_frame frame={0};const gh_effect_status result=gh_game_effects_frame_update_0030f228(&frame,&fx);
   if(result)fprintf(stderr,"MD2_STUN_FX frame%u status%u pc%08X stage%u emitter%u esp%u\n",
     frames,result,frame.frontier,frame.stage,frame.emitter_stage,frame.esp_stage);
   CHECK(!result);
  }
  if(hp_before==27&&!repeated&&word(a+0x430)==0x42440000u){
   /* Sample 49 of the actual ABC motion has landed but is still state 0701.
    * Start a new contact with elapsed cooldown, outside the frame scheduler. */
   CHECK(death_half(a+0x3ac)==0x218&&death_half(a+0x54a)==15);
   memset(a+0x54c,0,4);memset(a+0x17ca,0,2);
   const unsigned rank=prior_row==0x9d8?2:1;
   gh_enemy202_hit_call again={0};expected=init->random;
   motion->original_call.release_previous=0;memcpy(before,a,bytes);
   CHECK(gh_enemy202_hit_0020a178(&again,enemy,&player->view,rank,&pc)&&!again.phase&&
    !memcmp(before,a,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
   motion->original_call.release_previous=1;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_hit_0020a178(&again,enemy,&player->view,rank,&pc)&&again.phase==5&&again.reacted&&
    word(a+0x2f4)==0x701&&death_half(a+0x54a)==3&&word(a+0x17ac)==15&&word(a+0x17b4)==12&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(before,a,bytes);
   CHECK(!gh_enemy202_hit_0020a178(&again,enemy,&player->view,rank,&pc)&&
    !memcmp(before,a,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_rank_001fa280(enemy,elf+0x3bf160-0xff000,&pc));
   again.phase=9;for(unsigned n=0;n<3;++n)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&again,enemy,&player->view,&pc)&&again.phase==10&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   ++repeated;
  }
  ++frames;
 }while(death_half(a+0x2f4)==0x0701&&frames<160);
 CHECK(repeated==(hp_before==27)&&frames==(repeated?104u:55u)&&word(a+0x2f4)==0x0d01&&init->enemies[0x53e]==6&&created==1&&sound.accepted&&
  word(room->active+0x1610)==defeats);
 memcpy(player->view.alias_f0,player_root,12);memcpy(player->view.bytes+0xb0,player_world,12);
 entry->b.effects=saved_effects;enemy->b.entry.effects=saved_bindings.entry.effects;
 gh_effect_create_forget_on_owner_destroy(effects);free(esp);free(emit);free(effects);free(core);
 *motion=original;*model=saved_model;memcpy(a,saved,bytes);enemy->b=saved_bindings;entry->resource=resource;
 for(unsigned i=0;i<model->parts_allocated;++i)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 entry->b.save=original_save;memcpy(init->heat,heat,sizeof(heat));memcpy(body->bytes,packet,body->size);
 *entry->b.work=work;init->random=original_random;init->enemies[0x518]=ambient;init->enemies[0x53e]=wait;init->camera=identity;init->active_camera=(gh_game_camera*)active;
 free(before);free(parts);free(saved);
 printf("PASS living stunned MD2 HP%u->%u prior%zX sample%08X Give12 Take -> %u ABC C1 frames -> getup0D01, original CORE4/knockdown effects,17 refusals, source/effect/cue/ambient retries and no death accounting; sound contract only\n",hp_before,hp_before-12*(1+repeated),prior_row,sample_bits,frames);
 return 0;
}
