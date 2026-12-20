typedef struct {unsigned count,reject;gh_effect_trans_packet packets[8];} r201_359_trans_capture;
static gh_effect_status r201_359_trans_emit(void *raw,const gh_effect_trans_packet *packet)
{
 r201_359_trans_capture *c=raw;
 if(c->reject){--c->reject;return GH_EFFECT_UNSUPPORTED;}
 C(c->count<8&&packet->kind==GH_EFFECT_PASS_SPRITE&&packet->material&&packet->material->rgba_gs&&packet->quad_count==1);
 c->packets[c->count++]=*packet;return GH_EFFECT_OK;
}
static void check_r201_359_trans(gh_game_effects *effects,const gh_effect_release_bindings *storage,
 gh_boot_work *work,gh_game_init_state *init,gh_game_pl_camera *camera,gh_game_scene_tables *tables,
 gh_effects_frame_globals *globals,gh_actor_model *model,const uint8_t *elf,size_t elf_size,const uint8_t *core,size_t core_size)
{
 gh_display_state display={0};uint32_t pc=0;
 C(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};

 gh_stage_textures *textures=NULL;C(!gh_stage_textures_create(&textures)&&!gh_stage_core_textures(textures,core,core_size));
 gh_effect_esp_view shadow;C(!gh_effect_create_esp_at(effects,0,&shadow)&&shadow.type==0x26);
 const uint32_t alpha=w(shadow.payload+0x194);const gh_game_mt before=init->random;
 float position[3];C(!gh_effect_create_esp26_draw_source_002f9e80(effects,0,shadow.serial,position,&pc));
 /* A genuine canonical camera view aimed at the actual recovered foot. */
 const float target[3]={position[0],0,position[2]},eye[3]={position[0]+3,4,position[2]+3};
 memcpy(camera->fields+0x200,target,12);memcpy(camera->fields+0x210,eye,12);
 C(!gh_game_camera_project_00138740(camera,&projection,&pc));
 for(unsigned neg=0;neg<3;neg++){
  if(neg==0)model->native_identity=NULL;
  if(neg==1)shadow.payload[0x2b4]^=1;
  if(neg==2)shadow.payload[0xf0]^=1;
  float unchanged[3]={123,456,789};C(gh_effect_create_esp26_draw_source_002f9e80(effects,0,shadow.serial,unchanged,&pc)==GH_EFFECT_UNSUPPORTED&&pc==0x2f9e80&&unchanged[0]==123&&unchanged[1]==456&&unchanged[2]==789);
  if(neg==0)model->native_identity=model;
  if(neg==1)shadow.payload[0x2b4]^=1;
  if(neg==2)shadow.payload[0xf0]^=1;
 }
 gh_effects_trans_bindings b={.storage=*storage,.work=work,.globals=globals,.display=&display,
  .policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.camera=camera,.init=init};
 gh_game_effects_trans trans={0};C(!gh_effects_trans_begin_002fb310(&trans));
 C(gh_game_effects_trans_002fb310(&trans,&b)==GH_EFFECT_ARGUMENT&&trans.frontier==0x131e10&&!trans.pending&&!trans.enqueued&&w(shadow.payload+0x194)==alpha);
 b.scene_tables=tables;
 C(gh_game_effects_trans_002fb310(&trans,&b)==GH_EFFECT_ARGUMENT&&trans.frontier==0x151398&&trans.shadow_prepared&&trans.call_stage==1&&w(shadow.payload+0x194)==alpha);
 const uint64_t traced_once=tables->ray.native_queries;b.textures=textures;
 gh_effect_status e=gh_game_effects_trans_002fb310(&trans,&b);
 C(tables->ray.native_queries==traced_once&&trans.shadow_factor==0.9f);
 if(e!=GH_EFFECT_UNSUPPORTED||!trans.pending)fprintf(stderr,"359Trans status%u pc%X slot%u type%u call%u pending%u flags%X parent%d pos%g/%g/%g\n",e,trans.frontier,trans.esp_index,shadow.type,trans.call_stage,trans.pending,w(shadow.payload+0x11c),shadow.parent_emitter,position[0],position[1],position[2]);
 C(e==GH_EFFECT_UNSUPPORTED&&trans.pending&&w(shadow.payload+0x194)==alpha);
 const gh_effect_trans_packet pending=trans.packet;C(pending.slot==0);const uint64_t queries=tables->ray.native_queries;
 r201_359_trans_capture output={.reject=1};b.emit=r201_359_trans_emit;b.context=&output;
 C(gh_game_effects_trans_002fb310(&trans,&b)==GH_EFFECT_UNSUPPORTED&&!output.count&&trans.pending&&
   !memcmp(&pending,&trans.packet,sizeof(pending))&&tables->ray.native_queries==queries&&w(shadow.payload+0x194)==alpha);
 e=gh_game_effects_trans_002fb310(&trans,&b);
 if(e)fprintf(stderr,"359Trans resume status%u pc%X slot%u call%u pending%u count%u\n",e,trans.frontier,trans.esp_index,trans.call_stage,trans.pending,output.count);
 C(!e&&trans.complete&&output.count&&trans.enqueued==output.count&&!memcmp(&pending,output.packets,sizeof(pending))&&
   tables->ray.native_queries==queries&&w(shadow.payload+0x194)==alpha&&!memcmp(&before,&init->random,sizeof(before)));
 C(pending.original_callee==0x2fec38&&pending.kind==GH_EFFECT_PASS_SPRITE&&pending.material&&pending.writes_tex0&&
   pending.inherited_sampler&&pending.restores_scene_target);
 const unsigned submitted=output.count;C(!gh_game_effects_trans_002fb310(&trans,&b)&&output.count==submitted);
 gh_stage_textures_destroy(textures);
 puts("PASS R201 real359 ESP38 ground shadow Trans: actualbone/ray/material/spritepacket,threeproducer refusals,missingcollision retry,queuedprovider refusal/retry no duplicate or MT,alpha restored; no GPUclaim");
}
