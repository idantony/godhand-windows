static uint32_t ground_retirement_clock(void *context)
{
 uint32_t *clock=context;
 return (*clock)++;
}
typedef struct {unsigned packets,retries;int reject;} registered_ground_packets;
static gh_effect_status registered_ground_emit(void *opaque,const gh_effect_trans_packet *packet)
{
 registered_ground_packets *p=opaque;
 CHECK(packet->kind==GH_EFFECT_PASS_SPRITE&&packet->original_callee==0x2fec38);
 if(p->reject){p->reject=0;p->retries++;return GH_EFFECT_UNSUPPORTED;}
 p->packets++;return GH_EFFECT_OK;
}
/* Genuine factory owner at birth; original manager unlink is represented
 * explicitly by published=0 only after the source emitter has finished. */
static int verify_registered_ground_retirement(gh_disc *disc,const gh_bundle *room,
 gh_enemy_actor *enemy,const gh_title_player_view *player,const gh_effect_create_bindings *source,
 const uint8_t *elf,size_t elf_size)
{
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 uint8_t *actor=enemy->entry.object.view.bytes,saved[0x1978];memcpy(saved,actor,sizeof(saved));
 const uint8_t published=enemy->entry.published;gh_actor_model *identity=model->native_identity;
 gh_game_init_state *init=enemy->entry.b.init;const gh_game_mt random=init->random;
 uint8_t camera_state[sizeof(init->camera)];memcpy(camera_state,&init->camera,sizeof(camera_state));
 gh_game_camera *saved_camera=init->active_camera;
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 gh_game_effects *owner=calloc(1,sizeof(*owner));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&owner&&esp&&emit&&!gh_game_effects_initialize_00305a68(owner,esp,0x100180,emit,0x26060,core,core_bytes,room));
 gh_game_effects *previous=enemy->entry.b.effects;
 enemy->entry.b.effects=owner;
 gh_effect_create_bindings producer=*source;
 producer.model=model;producer.storage=(gh_effect_release_bindings){.effects=owner,.esp=esp,.emitters=emit,.esp_bytes=0x100180,.emitter_bytes=0x26060};
 memcpy(actor+0x2f4,&(uint32_t){0x00020202},4);memset(actor+0x54a,0,2);
 memcpy(actor+0x16c4,&(uint32_t){6},4);memcpy(actor+0x250,&(uint32_t){0x00210020},4);
 memcpy(actor+0x24c,&(float){.5f},4);actor[0x2b6]=255;actor[0x2b7]=128;actor[0x2bc]=200;
 CHECK(gh_enemy_entry_model_has_registered_resource(model));
 gh_effect_create_call create={0};
 CHECK(!gh_effect_create_enemy_death_part0_00306900(&create,&enemy->entry.object.view,-1)&&
   !gh_game_effect_create_00306528(&create,&producer)&&create.complete&&create.count==1);
 gh_effect_emitter_view emitter;CHECK(!gh_effect_create_emitter_at(owner,create.slot,&emitter));
 const uint32_t serial=emitter.serial;gh_effect_view est;
 CHECK(!gh_effect_est_at_00306030(owner,0x58,2,&est)&&est.bytes&&word(est.bytes+4)==1);
 gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};uint32_t clock=0,pc=0;
 CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 const gh_effects_frame_bindings update={.storage=producer.storage,.work=source->work,.init=init,
   .current_player=player,.globals=&globals,.profile=&profile,.clock=ground_retirement_clock,
   .clock_context=&clock,.atan_coeff=source->atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=enemy->b.actors};
 gh_game_effects_frame frame={0};unsigned age=0;
 for(;age<120;age++){
  const gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(status)fprintf(stderr,"ground effect age%u status%d pc%X stage%u\n",age,status,frame.frontier,frame.stage);
  CHECK(!status);
  if(!(word(emit+0x26000+(create.slot>>5)*4)&(0x80000000u>>(create.slot&31))))break;
 }
 CHECK(age<120);unsigned slots[1024],live=0;
 for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view v;
  if(gh_effect_create_esp_at(owner,slot,&v))continue;
  CHECK(v.initialized&&v.type==0x1a&&v.actor==&enemy->entry.object.view&&v.selector==v.actor&&
    v.emitter_slot==create.slot&&v.emitter_serial==serial&&v.target120_known_null&&
    v.parent_emitter==-1&&v.previous==-1&&v.next==-1&&!word(v.payload+4)&&!word(v.payload+0x120)&&
    word(v.payload+0x23a)==0x00020058u&&v.record.bytes==est.bytes+16);
  slots[live++]=slot;
 }
 CHECK(live>0);gh_effect_create_call other={0};const uint32_t position[3]={0,0,0};
 CHECK(!gh_effect_create_om_sparkle_begin_00306838(&other,position)&&
   !gh_game_effect_create_00306528(&other,&producer)&&other.complete);
 CHECK(!gh_effect_create_emitter_at(owner,create.slot,&emitter)&&emitter.serial!=serial&&emitter.record.bytes!=est.bytes+16);
 memcpy(actor+0x2f4,&(uint32_t){0x00040202},4);memcpy(actor+0x250,&(uint32_t){0xe0210020},4);
 enemy->entry.published=0;CHECK(!gh_enemy_entry_model_is_registered(model));
 const gh_game_mt retained_random=init->random;
 const uint32_t runtime=word(actor+0x564);
 if(runtime==0x20a||runtime==0x227){
  /* A slot reused with a different dependency is not the original owner. */
  memcpy(actor+0x564,&(uint32_t){0x200},4);
  int borrowed=0;CHECK(!gh_effect_create_prepare_actor_retirement(owner,&enemy->entry.object.view)&&
    !gh_effect_create_actor_has_live_refs(owner,&enemy->entry.object.view,&borrowed)&&borrowed&&
    !memcmp(&retained_random,&init->random,sizeof(retained_random)));
  memcpy(actor+0x564,&runtime,4);
 }
 for(unsigned bad=0;bad<3;bad++){
  const unsigned offset=bad==0?4:bad==1?0x120:0x11c;uint32_t prior[1024];
  for(unsigned i=0;i<live;i++){uint8_t *p=esp+(size_t)slots[i]*0x400;prior[i]=word(p+offset);
   memcpy(p+offset,&(uint32_t){prior[i]|(bad==2?0x80u:1u)},4);}
  int borrowed=0;CHECK(!gh_effect_create_prepare_actor_retirement(owner,&enemy->entry.object.view)&&
    !gh_effect_create_actor_has_live_refs(owner,&enemy->entry.object.view,&borrowed)&&borrowed&&
    !memcmp(&retained_random,&init->random,sizeof(retained_random)));
  for(unsigned i=0;i<live;i++)memcpy(esp+(size_t)slots[i]*0x400+offset,&prior[i],4);
 }
 uint8_t *before=malloc(0x100180);CHECK(before);memcpy(before,esp,0x100180);int borrowed=1;
 CHECK(!gh_effect_create_prepare_actor_retirement(owner,&enemy->entry.object.view)&&
   !gh_effect_create_actor_has_live_refs(owner,&enemy->entry.object.view,&borrowed)&&!borrowed&&
   !memcmp(before,esp,0x100180)&&!memcmp(&retained_random,&init->random,sizeof(retained_random)));
 memset(actor,0xa5,sizeof(saved));model->native_identity=NULL;
 for(unsigned i=0;i<live;i++){gh_effect_esp_view v;float alpha=0;
  CHECK(!gh_effect_create_esp_at(owner,slots[i],&v)&&!v.actor&&!v.selector&&v.retired_actor.valid&&
    v.retired_actor.flags==0xe0210020&&v.retired_actor.tint_alpha==.5f&&
    gh_effect_knockdown_esp_is_bound(owner,&v)&&
    !gh_effect_actor_sprite_alpha_002fec38(owner,&v,128,1,&alpha,&pc)&&alpha>25&&alpha<26);
 }
 gh_display_state display={0};gh_game_pl_camera camera={0};
 CHECK(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff)&&
   !gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 /* Aim at the detached sprite, even when the fixture's original pose
  * lies outside the view of a camera aimed at the world origin. */
 gh_effect_esp_view focus;float world[16];
 CHECK(!gh_effect_create_esp_at(owner,slots[0],&focus)&&
   !gh_effect_node_world_matrix_native(owner,0,slots[0],focus.serial,world,GH_STATIC_BINARY32_REFERENCE,&pc));
 memcpy(camera.fields+0x200,world+12,12);
 memcpy(camera.fields+0x210,(float[]){world[12]+2,world[13]+2,world[14]+5},12);
 const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 CHECK(!gh_game_camera_project_00138740(&camera,&projection,&pc));init->active_camera=camera.identity;
 gh_stage_textures *textures=NULL;CHECK(!gh_stage_textures_create(&textures));
 registered_ground_packets packets={.reject=1};const gh_effects_trans_bindings draw={.storage=producer.storage,.work=source->work,
   .globals=&globals,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,
   .emit=registered_ground_emit,.context=&packets,.camera=&camera,.init=init,.textures=textures};
 unsigned pending=0,hidden=0;
 for(age=0;age<160;age++){
  gh_game_effects_trans trans={0};gh_effect_status status=gh_game_effects_trans_002fb310(&trans,&draw);
  if(status)CHECK(packets.retries==1&&trans.pending&&!gh_game_effects_trans_002fb310(&trans,&draw));
  frame=(gh_game_effects_frame){.b=update,.stage=4,.bound=1};frame.identity=&frame;
  CHECK(trans.complete&&!gh_game_effects_frame_update_0030f228(&frame,&update));
  unsigned remaining=0;for(unsigned i=0;i<32;i++){remaining|=word(esp+0x100000+4*i);pending|=word(esp+0x100080+4*i);hidden|=word(esp+0x100100+4*i);}
  if(!remaining)break;
 }
 CHECK(age<160&&pending&&hidden&&packets.packets&&packets.retries==1&&!memcmp(&retained_random,&init->random,sizeof(retained_random)));
 enemy->entry.b.effects=previous;
 gh_stage_textures_destroy(textures);gh_effect_create_forget_on_owner_destroy(owner);
 free(before);free(owner);free(esp);free(emit);free(core);
 memcpy(actor,saved,sizeof(saved));model->native_identity=identity;enemy->entry.published=published;init->random=random;
 memcpy(&init->camera,camera_state,sizeof(camera_state));init->active_camera=saved_camera;
 printf("PASS canonical formation dep%X 58:02 live birth -> emitter slot reuse -> unpublished owner,3 pointer/link negatives, immutable actor snapshot/noESPwrite/noMT, poisoned actor/model, real camera Draw retry and natural sprite destruction\n",word(actor+0x564));
 return 0;
}
