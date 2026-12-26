/* Published PL00 Give7 -> native Take -> original24DA80 first frame only. */
typedef struct {gh_actor_model *model;const gh_title_player_view *actor;unsigned attempts,paused;} md2_square_first_sound;
static gh_actor_motion_status md2_square_first_cue(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 md2_square_first_sound *p=opaque;CHECK(r->model==p->model&&r->actor&&r->actor->bytes==p->actor->bytes);
 if(r->sequence_owner){gh_sequence_sound_proof proof;CHECK(gh_actor_motion_sequence_sound_proof(r,&proof));}
 else CHECK(r->bank==1&&r->program==(int16_t)death_half(p->actor->bytes+0x424)&&!r->part&&!r->other_actor);
 ++p->attempts;*handle=0;*pc=0x2cba48;if(p->paused)return GH_ACTOR_MOTION_CALLEE;
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_registered_md2_square_first_frame(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_room_state *room,gh_disc *disc,
 const gh_bundle *room_bundle,const gh_scene_nearcheck *navigation,unsigned power,unsigned program,int amplified,int repeated)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=entry->b.init;uint8_t *a=entry->object.view.bytes;
 const size_t bytes=entry->object.view.size,part_bytes=0x220u*model->parts_allocated;
 uint8_t *saved=malloc(bytes),*parts=malloc(part_bytes),*before=malloc(bytes);CHECK(saved&&parts&&before);
 memcpy(saved,a,bytes);for(unsigned i=0;i<model->parts_allocated;++i)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_actor_motion original=*motion;const gh_actor_model saved_model=*model;
 const gh_enemy_actor_bindings saved_bindings=enemy->b;const gh_object_view resource=entry->resource;
 gh_game_mt random=init->random;const gh_game_mt original_random=init->random;const gh_boot_work work=*entry->b.work;
 uint8_t heat[sizeof(init->heat)],packet[0x70],manager[sizeof(init->enemies)],hit_bytes[6][0x70];
 memcpy(heat,init->heat,sizeof(heat));memcpy(manager,init->enemies,sizeof(manager));
 for(unsigned i=0;i<6;++i){CHECK(enemy->hitareas.created[i]&&enemy->hitareas.units[i].size<=0x70);memcpy(hit_bytes[i],enemy->hitareas.units[i].bytes,enemy->hitareas.units[i].size);}
 uint8_t *solid_flags[64];uint32_t solid_words[64];unsigned solid_count=0;
 for(gh_collision_solid_unit *u=enemy->b.solids->native_units;u;u=u->next)if(u->object->bytes==a)
  for(gh_collision_native_sphere *q=u->spheres;q;q=q->next){CHECK(solid_count<64);solid_flags[solid_count]=(uint8_t*)q->allocation.pointer+8;solid_words[solid_count]=word(solid_flags[solid_count]);++solid_count;}
 gh_hitarea_object *body=&enemy->hitareas.units[0];CHECK(body->size<=sizeof(packet));memcpy(packet,body->bytes,body->size);
 const gh_core_save_view original_save=entry->b.save;uint8_t save[GH_CORE_SAVE_BYTES]={0};entry->b.save=(gh_core_save_view){save,sizeof(save)};
 const uint8_t wait=init->enemies[0x53e];const uint32_t defeats=word(room->active+0x1610);
 const gh_game_camera *active=init->active_camera;const gh_game_camera identity=init->camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 float eye[4];memcpy(eye,entry->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 const float rate=1;enemy->b.canonical_rate=&rate;
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,room_bundle));
 gh_effect_create_bindings effect={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
  .work=entry->b.work,.random=&init->random,.atan_coeff=enemy->b.atan_coeff};
 effect.storage.actor_match=gh_effect_create_actor_match;effect.storage.context=effects;
 original_motion_release_fixture release={&effect,&entry->object.view,0,0,0};
 md2_square_first_sound sound={model,&entry->object.view,0,0};
 motion->b.effect=original_motion_release;motion->b.context=&release;
 motion->b.sound=md2_square_first_cue;motion->b.sound_context=&sound;
 const size_t prior_row=amplified?0xc5c:repeated==2?0x9d8:repeated?0x9d0:0xadc;const unsigned prior_blend=amplified?10:repeated?2:3;
 const unsigned mirror=amplified==2?1u:0u;
 const unsigned hp_before=amplified?54:repeated?22:25,damage=power*(amplified?2u:1u);
 CHECK(death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==power&&death_half(body->bytes+0x44)==program&&
  !word(body->bytes+0x40)&&word(body->bytes+0x60)==3);
 memcpy(a+0x2f4,&(uint32_t){amplified?0x4b00u:0x0f01u},4);a[0x17c3]=(uint8_t)mirror;
 gh_actor_motion_call prior={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&prior,motion,&motion->b,
  word(resource.bytes+prior_row),word(resource.bytes+prior_row+4),0,prior_blend,(uint16_t)(2u*mirror),1)&&!gh_actor_motion_call_step_002a8578(&prior));
 const unsigned target_frame=amplified?28:repeated?14:19;
 for(unsigned sample=0;sample<32;++sample){float current;memcpy(&current,a+0x430,4);if(current==(float)target_frame)break;
  int ended;uint32_t pc=0;CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));}
 float sample;memcpy(&sample,a+0x430,4);CHECK(sample==(float)target_frame&&
  (amplified?(death_half(a+0x3ac)&0x7fffu)==0x900:!death_half(a+0x3ac)));
 memcpy(a+0x2f4,&(uint32_t){amplified?0x00014b00u:repeated?0x00010101u:0x00010f01u},4);memcpy(a+0x54a,&(uint16_t){(uint16_t)hp_before},2);
 memcpy(a+0x16d0,&(uint32_t){mirror?0x04a00002u:amplified?0x04200002u:0x04200082u},4);
 memcpy(a+0x16d4,&(uint32_t){amplified?0x08000400u:0x08000000u},4);
 memcpy(a+0x17cc,&(float){amplified?0.f:150.f},4);memset(a+0x54c,0,4);memset(a+0x1734,0,4);
 memset(a+0x1740,0,4);memset(a+0x1704,0,4);memset(a+0x17ca,0,2);memset(a+0x5b4,0,4);
 memset(a+0x770,0,4);memset(init->enemies+0x514,0,4);init->heat[0x10]=0;memset(init->heat+4,0,4);
 init->enemies[0x518]=0;
 if(!amplified&&!repeated){gh_effect_create_call stun={0};effect.model=model;
  CHECK(!gh_effect_create_registered_em0a_stun_part4_00306900(&stun,&entry->object.view,model)&&
   !gh_game_effect_create_00306528(&stun,&effect)&&stun.complete);}
 random=init->random;uint32_t pc=0;gh_enemy202_hit_call hit={0};
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,mirror?2:1,&pc);
 if(status)fprintf(stderr,"MD2_SQUARE_FIRST_TAKE amp%d power%u status%u pc%X phase%u\n",amplified,power,status,pc,hit.phase);
 CHECK(!status&&hit.phase==5&&hit.reacted&&word(a+0x2f4)==0x101&&death_half(a+0x54a)==hp_before-damage&&
  word(a+0x17ac)==hp_before&&word(a+0x17b4)==damage&&!memcmp(&random,&init->random,sizeof(random)));
 CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!memcmp(&random,&init->random,sizeof(random)));
 CHECK(!gh_enemy202_hit_rank_001fa280(enemy,elf+0x3bf160-0xff000,&pc));
 hit.phase=9;CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player->view,&pc)&&hit.phase==10);
 /* This fixture enters Move at its already-selected stage8. The real
  * caller retains this very Take through impact/direct-hit sound and
  * sets phase12 before TIMERS/TEXTURES/AI. Preserve the paid transaction
  * on positive AND refusal attempts, rather than testing a zeroed caller
  * whose missing receipt alone would reject every mirrored sample. */
 /* This fixture starts at AI stage 8. Apply the same status mask as
  * tick_timers between the rank-2 impact and Move; the full replay
  * separately executes the intervening timer and collision stages. */
 if (mirror) {
   CHECK(word(a + 0x16d4) == 0x08000400u && word(a + 0x16d0) == 0x04200002u);
   const uint32_t after_timers = word(a + 0x16d4) & 0xffb1dbbbu;
   memcpy(a + 0x16d4, &after_timers, 4);
 }
 gh_enemy202_hit_call dispatched = hit;
 dispatched.phase = 12;
 CHECK(dispatched.reacted && dispatched.effect == hit.effect);
 random=init->random;uint8_t *post=malloc(bytes),*post_parts=malloc(part_bytes);CHECK(post&&post_parts);
 memcpy(post,a,bytes);for(unsigned i=0;i<model->parts_allocated;++i)memcpy(post_parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_actor_motion selected=*motion;
 for(unsigned bad=0;bad<16;++bad){
  memcpy(a,post,bytes);memcpy(body->bytes,packet,body->size);*motion=selected;entry->resource=resource;
  if(bad==0)motion->original_call.release_previous=0;if(bad==1)motion->original_call.blend_frames++;
  if(bad==2)motion->original_call.candidate_offset++;if(bad==3)motion->original_call.model=NULL;
  if(bad==4)entry->resource.source.generation++;if(bad==5)motion->b.resource_bytes--;
  if(bad==6)memcpy(body->bytes+0x44,&(uint16_t){99},2);if(bad==7)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(bad==8)memcpy(body->bytes+0x4c,&(uint32_t){2},4);if(bad==9)a[0x2f7]=1;
  if(bad==10)memcpy(a+0x17ac,&(uint32_t){hp_before+1},4);if(bad==11)memcpy(a+0x17b4,&(uint32_t){damage+1},4);
  if(bad==12)memset(a+0x54a,0,2);if(bad==13)motion->b.borrowed_resource_handle=1;
  if(bad==15)a[0x17c3]^=1;
  gh_title_player_view fake=player->view;const gh_title_player_view *source=bad==14?&fake:&player->view;
  memcpy(before,a,bytes);const gh_actor_motion untouched=*motion;gh_enemy202_move denied={.stage=8,.damage=dispatched};
  status=gh_enemy202_move_00208be0(&denied,enemy,source,elf,elf_size);
  if(!status||denied.frontier!=0x24c0f0||denied.state1_phase||memcmp(before,a,bytes)||memcmp(&untouched,motion,sizeof(untouched)))
   fprintf(stderr,"MD2_SQUARE_FIRST_DENY amp%d power%u bad%u status%u pc%X phase%u raw%d motion%d\n",amplified,power,bad,status,denied.frontier,denied.state1_phase,!memcmp(before,a,bytes),!memcmp(&untouched,motion,sizeof(untouched)));
  CHECK(status&&denied.frontier==0x24c0f0&&!denied.state1_phase&&!memcmp(before,a,bytes)&&
   !memcmp(&untouched,motion,sizeof(untouched))&&!memcmp(&random,&init->random,sizeof(random)));
 }
 uint32_t seeds[2]={0};int found[2]={0};for(uint32_t seed=0;seed<1024&&(!found[0]||!found[1]);++seed){
  gh_game_mt r;uint32_t draw;gh_game_mt_seed_0030f2b0(&r,seed);CHECK(!gh_game_mt_next_0030f348(&r,&draw));
  if(!found[draw&1u]){seeds[draw&1u]=seed;found[draw&1u]=1;}}
 CHECK(found[0]&&found[1]);
 for(unsigned branch=0;branch<2;++branch){
  memcpy(a,post,bytes);memcpy(body->bytes,packet,body->size);*motion=selected;entry->resource=resource;
  for(unsigned i=0;i<model->parts_allocated;++i)memcpy(model->parts[i].bytes,post_parts+i*0x220u,0x220);
  gh_game_mt_seed_0030f2b0(&init->random,seeds[branch]);gh_game_mt one=init->random;uint32_t draw;
  CHECK(!gh_game_mt_next_0030f348(&one,&draw)&&(draw&1u)==branch);const size_t row=branch?0x9d0:0x9d8;
  sound.paused=1;sound.attempts=0;gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
  gh_enemy202_move move={.stage=8,.damage=dispatched,.impact_bindings=effect,.grab_buttons=&buttons,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_navigation(&move,navigation)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(move.frontier!=0x2cba48)fprintf(stderr,"MD2_SQUARE_FIRST_BIND amp%d power%u status%u pc%X phase%u row%zX\n",amplified,power,status,move.frontier,move.state1_phase,(size_t)move.reaction_resource_offset);
  CHECK(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48&&move.state1_phase==8&&move.reaction_resource_offset==row&&
   motion->original_call.complete&&motion->original_call.release_previous&&motion->original_call.blend_frames==2&&
   motion->original_call.flags==2u*mirror&&!motion->original_call.start_frame_bits&&sound.attempts==1&&!memcmp(&one,&init->random,sizeof(one)));
  const gh_object_source_witness source=entry->resource.source;const gh_actor_motion bound=*motion;memcpy(before,a,bytes);
  entry->resource.source.generation++;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x24c0f0&&
   !memcmp(before,a,bytes)&&!memcmp(&bound,motion,sizeof(bound))&&sound.attempts==1&&!memcmp(&one,&init->random,sizeof(one)));
  entry->resource.source=source;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&
   move.frontier==0x2cba48&&sound.attempts==2&&!memcmp(&one,&init->random,sizeof(one)));
  sound.paused=0;enemy->b.canonical_rate=NULL;
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  gh_game_mt expected=one;uint32_t delay,short_wait;CHECK(!gh_game_mt_next_0030f348(&expected,&delay)&&!gh_game_mt_next_0030f348(&expected,&short_wait));
  CHECK(status&&move.frontier==0x157c18&&move.state1_phase==12&&a[0x2f6]==1&&
   !memcmp(&expected,&init->random,sizeof(expected))&&word(a+0x600)==0x41700000u);
  const unsigned calls=sound.attempts;const uint32_t tracking=word(a+0x5f0);memcpy(before,a,bytes);
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x157c18&&
   sound.attempts==calls&&word(a+0x5f0)==tracking&&!memcmp(before,a,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
  enemy->b.canonical_rate=&rate;status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(status)fprintf(stderr,"MD2_SQUARE_FIRST_RETURN amp%d power%u status%u pc%X phase%u tail%u\n",amplified,power,status,move.frontier,move.state1_phase,move.substate67_stage);
  CHECK(!status&&move.original_returned);
  CHECK(death_half(a+0x54a)==hp_before-damage&&word(a+0x17b4)==damage&&!memcmp(&expected,&init->random,sizeof(expected))&&
   motion->motion.offset==word(resource.bytes+row)&&motion->sequence_offset==word(resource.bytes+row+4));
  if(repeated){
   /* square52: the same published power4 packet catches0101 at HP3.
    * Keep the genuinely bound9D0/9D8 C1 from the preceding full Move. */
   memcpy(a+0x2f4,&(uint32_t){0x00010101},4);memcpy(a+0x54a,&(uint16_t){3},2);
   memcpy(a+0x16d0,&(uint32_t){0x04200082},4);memcpy(a+0x16d4,&(uint32_t){0x08000000},4);
   memset(a+0x3ac,0,2);memset(a+0x54c,0,4);memset(a+0x17cc,0,4);a[0x17bd]=1;
   memcpy(body->bytes,packet,body->size);const gh_game_mt lethal_mt=init->random;
   uint8_t *lethal_actor=malloc(bytes);CHECK(lethal_actor);memcpy(lethal_actor,a,bytes);
   for(unsigned bad=0;bad<2;++bad){
    memcpy(a,lethal_actor,bytes);memcpy(body->bytes,packet,body->size);
    if(!bad)memcpy(body->bytes+0x44,&(uint16_t){10},2);
    else memcpy(body->bytes+0x60,&(uint32_t){1},4);
    gh_enemy202_hit_call refused={0};uint32_t refused_pc=0;
    CHECK(gh_enemy202_hit_0020a178(&refused,enemy,&player->view,1,&refused_pc)||word(a+0x2f4)!=2);
    CHECK(!memcmp(&lethal_mt,&init->random,sizeof(lethal_mt)));
   }
   memcpy(a,lethal_actor,bytes);memcpy(body->bytes,packet,body->size);free(lethal_actor);
   gh_enemy202_hit_call lethal={0};uint32_t lethal_pc=0;
   CHECK(!gh_enemy202_hit_0020a178(&lethal,enemy,&player->view,1,&lethal_pc)&&lethal.phase==5&&lethal.reacted&&
    !death_half(a+0x54a)&&word(a+0x2f4)==2&&word(a+0x17ac)==3&&word(a+0x17b4)==4&&
    !memcmp(&lethal_mt,&init->random,sizeof(lethal_mt)));
   CHECK(!gh_enemy202_hit_0020a178(&lethal,enemy,&player->view,1,&lethal_pc)&&
    !memcmp(&lethal_mt,&init->random,sizeof(lethal_mt)));
  }
  CHECK(init->enemies[0x53e]==wait&&word(room->active+0x1610)==defeats);
 }
 free(post_parts);free(post);gh_effect_create_forget_on_owner_destroy(effects);free(esp);free(emit);free(effects);free(core);
 *motion=original;*model=saved_model;memcpy(a,saved,bytes);enemy->b=saved_bindings;entry->resource=resource;
 for(unsigned i=0;i<model->parts_allocated;++i)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 entry->b.save=original_save;memcpy(init->heat,heat,sizeof(heat));memcpy(body->bytes,packet,body->size);
 *entry->b.work=work;init->random=original_random;init->camera=identity;init->active_camera=(gh_game_camera*)active;
 memcpy(init->enemies,manager,sizeof(manager));for(unsigned i=0;i<6;++i)memcpy(enemy->hitareas.units[i].bytes,hit_bytes[i],enemy->hitareas.units[i].size);
 for(unsigned i=0;i<solid_count;++i)memcpy(solid_flags[i],solid_words+i,4);free(before);free(parts);free(saved);
 printf(
     "PASS registered MD2 Square first frame room%X prior%zX power%u/%u amp%d: actual Take HP%u->%u, both9D0/9D8 C1/mix2, exact3-MT prefix,16 guards and cue/rate/source retries; 24CCF0 returned; voice contract only\n",
     work.room, prior_row, power, program, amplified, hp_before, hp_before - damage);
 return 0;
}
