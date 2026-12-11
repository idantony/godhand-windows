static gh_effect_status md2_stun_draw_packet(void *context,const gh_effect_trans_packet *packet)
{unsigned *count=context;if(packet->original_callee!=0x2fec38&&packet->original_callee!=0x2edf70&&packet->original_callee!=0x2ec398)return GH_EFFECT_UNSUPPORTED;++*count;return GH_EFFECT_OK;}
/* Genuine entered MD2, original CORE4 rows and native update/release. */
static int check_registered_md2_stun_effect(gh_enemy_actor *enemy,gh_game_title_player *player,
 gh_disc *disc,const gh_bundle *room,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 const gh_game_mt game_random=entry->b.init->random;
 const gh_object_view resource=entry->resource;
 CHECK(gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b));
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));CHECK(esp&&emit&&effects&&
  !gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,room));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,73);const gh_game_mt original_random=random;
 gh_effect_create_bindings b={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
  .work=entry->b.work,.random=&random,.model=model,.atan_coeff=enemy->b.atan_coeff};
 const gh_actor_model original_model=*model;
 for(unsigned bad=0;bad<7;++bad){
  gh_effect_create_call denied={0};gh_title_player_view alias=entry->object.view;
  if(bad==0)model->native_identity=NULL;if(bad==1)entry->resource.source.generation++;
  if(bad==2)model->script.bytes++;if(bad==3)entry->resource.file_extent_known=0;
  if(bad==4)entry->request.dependency_kind=0x200;if(bad==5)entry->initialize.model.occurrence=1;
  CHECK(gh_effect_create_registered_em0a_stun_part4_00306900(&denied,bad==6?&alias:&entry->object.view,model)==GH_EFFECT_UNSUPPORTED&&
   !denied.active&&!memcmp(&random,&original_random,sizeof(random)));
  *model=original_model;entry->resource=resource;entry->request.dependency_kind=0x20a;entry->initialize.model.occurrence=2;
 }
 gh_effect_create_call create={0};CHECK(!gh_effect_create_registered_em0a_stun_part4_00306900(&create,&entry->object.view,model));
 entry->resource.source.generation++;
 CHECK(gh_game_effect_create_00306528(&create,&b)==GH_EFFECT_UNSUPPORTED&&create.frontier==0x303a30&&!create.stage);
 entry->resource=resource;const gh_effect_status created_status=gh_game_effect_create_00306528(&create,&b);
 fprintf(stderr,"MD2 STUN create status%u pc%X stage%u row%u count%u\n",created_status,create.frontier,create.stage,create.row,create.count);
 CHECK(!created_status&&create.complete&&create.count==2);
 const gh_game_mt created=random;unsigned serial[2];
 for(unsigned i=0;i<2;++i){gh_effect_emitter_view v;CHECK(!gh_effect_create_emitter_at(effects,i,&v)&&
  v.initialized&&v.actor==&entry->object.view&&v.part==model->parts+4&&
  word(v.payload+0x18c)==0x00040000&&word(v.payload+0x110)==3&&gh_effect_player_attachment_emitter_is_bound(&v));serial[i]=v.serial;}
 CHECK(!gh_game_effect_create_00306528(&create,&b)&&!memcmp(&random,&created,sizeof(random)));
 gh_effect_emitter_view v;CHECK(!gh_effect_create_emitter_at(effects,0,&v));entry->resource.source.generation++;
 CHECK(!gh_effect_player_attachment_emitter_is_bound(&v));entry->resource=resource;
 CHECK(!gh_effect_create_bind_trail_pools(effects,entry->b.pools));
 gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};gh_game_effects_frame frame={0};uint32_t clock=0;
 CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 const gh_effects_frame_bindings fx={.storage=b.storage,.work=b.work,.init=entry->b.init,.current_player=&player->view,
  .globals=&globals,.profile=&profile,.clock=rise_clock,.clock_context=&clock,.atan_coeff=enemy->b.atan_coeff,
  .policy=GH_STATIC_BINARY32_REFERENCE,.actors=enemy->b.actors};
 unsigned children=0;
 for(unsigned age=0;age<12;++age){gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&fx);
  if(status)fprintf(stderr,"MD2 STUN age%u status%u pc%X stage%u esp%u\n",age,status,frame.frontier,frame.stage,frame.esp_stage);
  CHECK(!status);
  for(unsigned i=0;i<1024;++i){gh_effect_esp_view child;if(!gh_effect_create_esp_at(effects,i,&child)){
   CHECK(child.actor==&entry->object.view&&gh_effect_player_attachment_esp_is_bound(effects,&child));++children;}}
 }
 CHECK(children);unsigned slot=0;uint32_t pc=0;
 gh_game_pl_camera camera={0};gh_display_state display={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&entry->b.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&
  !gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 float target[3],eye[3];memcpy(target,entry->object.view.alias_f0,12);target[1]+=1;
 memcpy(eye,target,12);eye[0]+=2;eye[1]+=2;eye[2]+=7;
 memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
 const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,
  &display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};CHECK(!gh_game_camera_project_00138740(&camera,&projection,&pc));
 gh_stage_textures *textures=NULL;CHECK(!gh_stage_textures_create(&textures)&&!gh_stage_core_textures(textures,core,core_size));
 gh_game_camera *saved_camera=entry->b.init->active_camera;entry->b.init->active_camera=camera.identity;
 unsigned packets=0;gh_game_effects_trans draw={0};CHECK(!gh_effects_trans_begin_002fb310(&draw));
 const gh_effects_trans_bindings drawing={.storage=b.storage,.work=b.work,.globals=&globals,.display=&display,
  .policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=md2_stun_draw_packet,.context=&packets,
  .camera=&camera,.init=entry->b.init,.textures=textures};
 const gh_effect_status drawn=gh_game_effects_trans_002fb310(&draw,&drawing);
 if(drawn)fprintf(stderr,"MD2 STUN draw status%u pc%X packets%u\n",drawn,draw.frontier,packets);
 CHECK(!drawn&&draw.complete&&packets);entry->b.init->active_camera=saved_camera;gh_stage_textures_destroy(textures);

 CHECK(!gh_game_effect_release_00306200(&b.storage,&entry->object.view,3,2,&pc,&slot));
 for(unsigned age=0;age<80;++age)CHECK(!gh_game_effects_frame_update_0030f228(&frame,&fx));
 for(unsigned i=0;i<2;++i){gh_effect_emitter_view gone;CHECK(gh_effect_create_emitter_at(effects,i,&gone)||gone.serial!=serial[i]);}
 for(unsigned i=0;i<1024;++i){gh_effect_esp_view gone;CHECK(gh_effect_create_esp_at(effects,i,&gone));}
 entry->b.init->random=game_random;
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);free(core);
 puts("PASS registered MD2 original268508 CORE4/mode3 part4 stun: real two-row creation, exact-once retry, revoked resource refusal, native children/update/stop/full retirement");return 0;
}
