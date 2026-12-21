#include "game_effect_event_ev14.h"
#include "game_effects_trans.h"
typedef struct {unsigned count,attempts,fail_left;gh_effect_trans_packet packets[2];} ev14_warp_capture;
static gh_effect_status ev14_warp_emit(void*context,const gh_effect_trans_packet*p)
{
 ev14_warp_capture*c=context;c->attempts++;
 if(c->count==1&&c->fail_left){c->fail_left--;return GH_EFFECT_UNSUPPORTED;}
 CHECK(c->count<2);c->packets[c->count++]=*p;return GH_EFFECT_OK;
}
static void check_ev14_warp_draw(const gh_effect_release_bindings*storage,gh_boot_work*work,
 gh_effects_frame_globals*globals,const gh_display_state*display,gh_game_pl_camera*camera,
 gh_game_init_state*init,const gh_effect_esp_view*atlas,unsigned slot)
{
 const gh_game_mt random=init->random;
 gh_effects_trans_bindings tb={.storage=*storage,.work=work,.globals=globals,.display=display,.camera=camera,.init=init,
  .policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE};
 gh_game_effects_trans rejected={0};storage->effects->event_registered_41c=0;
 for(unsigned retry=0;retry<2;retry++)CHECK(gh_game_effects_trans_002fb310(&rejected,&tb)==GH_EFFECT_UNSUPPORTED&&rejected.frontier==0x2f02b8&&!rejected.enqueued&&!memcmp(&random,&init->random,sizeof(random)));
 storage->effects->event_registered_41c=1;
 gh_game_effects_trans call={0};const uint8_t constructed=camera->constructed;camera->constructed=0;
 CHECK(gh_game_effects_trans_002fb310(&call,&tb)==GH_EFFECT_ARGUMENT&&call.frontier==0x147528&&!call.enqueued);camera->constructed=constructed;
 ev14_warp_capture output={.fail_left=2};tb.emit=ev14_warp_emit;tb.context=&output;
 gh_effect_status status=gh_game_effects_trans_002fb310(&call,&tb);
 if(!status){
  gh_effect_sprite_camera cb={camera,init,display,GH_STATIC_BINARY32_REFERENCE,GH_FRAME_CHOP_REFERENCE};gh_effect_sprite_projection projection={0};uint32_t pc=0;
  CHECK(call.complete&&!call.enqueued&&!output.count&&!gh_effect_sprite_project_002fe0d8(storage->effects,slot,atlas->serial,&cb,&projection,&pc)&&!projection.visible&&!memcmp(&random,&init->random,sizeof(random)));
  fprintf(stderr,"PASS EV14 real world warp slot%u original camera clipping/depth%d,actual depthBias%g,no fake capture\n",slot,projection.original_depth,(double)*(float*)(atlas->payload+0x254));return;
 }
 if(status!=GH_EFFECT_UNSUPPORTED||call.frontier!=0x2fa620)fprintf(stderr,"EV14 warp draw%d pc%X pending%u count%u stage%u\n",status,call.frontier,call.pending,output.count,call.call_stage);
 CHECK(status==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2fa620&&call.pending&&call.enqueued==1&&output.count==1&&output.attempts==2);
 const gh_effect_trans_packet pending=call.packet;
 CHECK(gh_game_effects_trans_002fb310(&call,&tb)==status&&call.frontier==0x2fa620&&call.pending&&call.enqueued==1&&output.count==1&&output.attempts==3&&!memcmp(&pending,&call.packet,sizeof(pending)));
 gh_game_effects_trans copied=call;CHECK(gh_game_effects_trans_002fb310(&copied,&tb)==GH_EFFECT_ARGUMENT);
 CHECK(!gh_game_effects_trans_002fb310(&call,&tb)&&call.complete&&call.enqueued==2&&output.count==2&&output.attempts==4&&!memcmp(&pending,&output.packets[1],sizeof(pending)));
 const gh_effect_trans_packet*p=output.packets;
 CHECK(p[0].original_callee==0x2f02b8&&p[0].slot==slot&&p[0].serial==atlas->serial&&p[0].order.bank==2&&p[0].order.depth>0&&p[0].order.depth<=1020&&p[0].prim==0x5d&&p[0].quad_count==1&&p[0].quads[0].vertex_count==6);
 CHECK(p[0].kind==GH_EFFECT_PASS_SCENE_WARP&&p[0].source==GH_EFFECT_SURFACE_3C00&&p[0].destination==GH_EFFECT_SURFACE_SCENE_COLOR&&p[0].tex0==UINT64_C(0x2000000620113c00)&&p[0].alpha==UINT64_C(0x8000000044));
 CHECK(p[1].original_callee==0x2fa620&&p[1].kind==GH_EFFECT_PASS_SCENE_CAPTURE&&p[1].destination==GH_EFFECT_SURFACE_3C00);
 for(unsigned j=0;j<6;j++){const gh_effect_trans_vertex*v=p[0].quads[0].vertices+j;CHECK(isfinite(v->q)&&v->q>0&&isfinite(v->s)&&isfinite(v->t));}
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned i=0;i<4;i++){
  ev14_warp_capture again={0};tb.context=&again;gh_game_effects_trans retry={0};
  CHECK(!fesetround(modes[i])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  CHECK(!gh_game_effects_trans_002fb310(&retry,&tb)&&retry.complete&&again.count==2&&!memcmp(output.packets,again.packets,sizeof(output.packets))&&fegetround()==modes[i]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
 }
 CHECK(!fesetround(FE_TONEAREST)&&!memcmp(&random,&init->random,sizeof(random)));
 fprintf(stderr,"PASS EV14 real world warp slot%u bank2 depth%u fan6/capture2,actual depthBias%g,provider+registry/pending/copy/FEnv\n",slot,p[0].order.depth,(double)*(float*)(atlas->payload+0x254));
}

/* All seven original EV14 attached atlas descriptors, on real EL15/EL16.
 * Other cut rows use original bit26 freeze; their effects are not claimed. */
static void check_ev14_world12(const uint8_t*core,size_t core_bytes,gh_event_actor_factory*actors,unsigned count,
 const gh_event_actor_create*creation,gh_boot_work*work,const gh_bundle*room,const uint8_t*elf,size_t elf_bytes,
 gh_event_actor_play*play,const gh_event_actor_play_bindings*pb,gh_event_component_view env,const gh_event_data_prefix*data)
{
 static const unsigned indices[]={6,9},ordinals[]={1,1};
 const float old_rate=work->canonical_rate574;work->canonical_rate574=1;
 const uint32_t old_flags=word((uint8_t*)work+0x5e4);put_word((uint8_t*)work+0x5e4,old_flags|0x20000000u);
 uint8_t old_env[0x44];memcpy(old_env,env.bytes,sizeof(old_env));gh_event_component_view cc;CHECK(!gh_event_component_at((gh_event_components*)data->components,1,&cc));uint8_t old_camera[0x18];memcpy(old_camera,cc.bytes,sizeof(old_camera));
 for(unsigned test=0;test<2;test++){
  const unsigned index=indices[test],row=ordinals[test];
  gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);CHECK(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,room));
  const size_t eo=word(data->data+0x1c);CHECK(eo&&eo<data->bytes&&!gh_game_effects_register_event_002fa0b0(effects,data->data+eo,data->bytes-eo));
  gh_effect_view est;CHECK(!gh_effect_est_at_00306030(effects,6,index,&est)&&est.bytes&&row<word(est.bytes+4));uint8_t*r=(uint8_t*)est.bytes+16+row*0x2f0;CHECK(r[0x133]==0x12);
  put_word(env.bytes+0x10,index-1);put_word(env.bytes+0x14,0);put_word(env.bytes+0x28,word(env.bytes+0x28)|1u);uint32_t pc=0;CHECK(!gh_event_actor_play_move_000014c8(play,pb,&pc));
  gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
  gh_effects_frame_globals globals={0};gh_game_scene_tables scene={0};gh_camera_envelope envelope={0};CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes)&&!gh_scene_actors_0012e670(&scene,room)&&!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc));
  const gh_effect_release_bindings storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects};shake_event_actors lookup={actors,count,creation};
  const gh_effect_create_bindings producer={.storage=storage,.work=work,.random=&init->random,.event_actor=shake_event_actor,.event_actor_context=&lookup,.atan_coeff=envelope.atan_coeff};
  gh_effect_create_call start={0};CHECK(!gh_effect_create_event_cut_begin_002fa158(&start,index-1));gh_effect_status created=gh_game_effect_create_00306528(&start,&producer);if(created)fprintf(stderr,"EV14 08 create%d pc%X cut%u row%u\n",created,start.frontier,index,start.row);CHECK(!created&&start.complete);
  unsigned target_slot=UINT_MAX;uint32_t target_serial=0;
  for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,i,&v))continue;if(v.record.bytes!=r)put_word(v.payload+0x114,word(v.payload+0x114)|0x04000000u);else{CHECK(target_slot==UINT_MAX);target_slot=i;target_serial=v.serial;}}
  CHECK(target_slot!=UINT_MAX);
  gh_display_state display={0};gh_game_motion_camera camera={0};CHECK(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff)&&!gh_game_motion_camera_construct_00138be8(&camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&!gh_event_camera_init_play_00004bd8((gh_event_components*)data->components,init,&camera,&pc));
  const gh_camera_projection_display cd={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};gh_event_camera_cut cut;gh_event_camera_track track={.apply_motion=1};CHECK(!gh_event_camera_cut_at(data,index-1,&cut)&&cut.primary&&!gh_motion_open_mtb3(data->data,data->bytes,cut.primary_offset,&track.track));
  gh_game_scene_aux profile={0};uint32_t clock=0;gh_effects_frame_bindings b={.storage=storage,.work=work,.init=init,.globals=&globals,.profile=&profile,.clock=ev09_fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.actors=&scene,.camera=&camera.camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
  gh_effect_esp_view atlas={0};unsigned atlas_slot=0,born=0,paused=0;
  if(!test)effects->event_registered_41c=0;
  for(unsigned frame=0;frame<180&&!born;frame++){
   track.frame=(float)(frame<track.track.frames?frame:track.track.frames-1);CHECK(!gh_game_motion_camera_set_001390b8(&camera,&track)&&!gh_game_motion_camera_move_00138600(&camera,init,work,&cd,&pc));
   gh_game_effects_frame call={0};gh_effect_status e=gh_game_effects_frame_update_0030f228(&call,&b);
   if(e){
    if(test||paused||e!=GH_EFFECT_UNSUPPORTED||call.frontier!=0x301648)fprintf(stderr,"EV14 12 cut%u row%u frame%u e%d pc%X stage%u\n",index,row,frame,e,call.frontier,call.esp_call.stage);
    CHECK(!test&&!paused&&e==GH_EFFECT_UNSUPPORTED&&call.frontier==0x301648);
    const gh_game_mt before=init->random;const gh_esp_create_call pending=call.esp_call;uint8_t payload[0x260];memcpy(payload,emit+target_slot*0x260,sizeof(payload));
    for(unsigned retry=0;retry<2;retry++)CHECK(gh_game_effects_frame_update_0030f228(&call,&b)==e&&call.frontier==0x301648&&!memcmp(&before,&init->random,sizeof(before))&&!memcmp(payload,emit+target_slot*0x260,sizeof(payload))&&!memcmp(&pending,&call.esp_call,sizeof(pending)));
    effects->event_registered_41c=1;r[0x18f]=1;
    CHECK(gh_game_effects_frame_update_0030f228(&call,&b)==e&&call.frontier==0x301648&&!memcmp(&before,&init->random,sizeof(before)));r[0x18f]=0;
    CHECK(!gh_game_effects_frame_update_0030f228(&call,&b));paused=1;
   }

   for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(!gh_effect_create_esp_at(effects,i,&v)&&v.record.bytes==r){CHECK(v.type==0x12&&v.initialized);atlas=v;atlas_slot=i;born=1;break;}}
  }
  CHECK(born&&!atlas.actor&&!atlas.selector&&gh_effect_event_ev14_warp_bound(effects,&atlas)&&(test||paused));
  CHECK(word(atlas.payload+0xf0)==0x44eb70&&atlas.payload[0x140]==1&&(word(atlas.payload+0x11c)&0x400000u)&&!word(atlas.payload+0x2b0)&&!word(atlas.payload+0x2b4)&&!word(atlas.payload+0x2c8)&&!word(atlas.payload+0x2cc)&&!word(atlas.payload+0x2dc)&&atlas.payload[0x2e2]==1);
  const gh_game_mt after=init->random;
  gh_esp_update_bindings ub={.storage=storage,.work=work,.globals=&globals,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera.camera,.active_camera=init->active_camera,.random=&init->random};
  for(unsigned bad=0;bad<14;bad++){gh_effect_esp_view wrong=atlas;uint8_t copy[0x2f0];memcpy(copy,r,sizeof(copy));
   if(!bad)wrong.record.bytes=copy;if(bad==1)wrong.serial++;if(bad==2)wrong.emitter_serial++;if(bad==3)wrong.creator_identity++;if(bad==4)wrong.actor=atlas.actor==&actors[0].object.view?NULL:&actors[0].object.view;if(bad==5)effects->event_registered_41c=0;if(bad==6)wrong.emitter_slot++;if(bad==7)wrong.selector=&actors[0].object.view;if(bad==8)wrong.type=0;if(bad==9)r[0x18f]=1;if(bad==10)wrong.payload=copy;if(bad==11)wrong.parent_emitter++;if(bad==12)wrong.parent_serial++;if(bad==13)wrong.initialized^=1;
   CHECK(!gh_effect_event_ev14_warp_bound(effects,&wrong)&&!memcmp(&after,&init->random,sizeof(after)));
   if(bad==5||bad==9){
    gh_esp_update_call paused_update={0};CHECK(gh_game_esp_update_002fbed0(&paused_update,&ub,atlas_slot,atlas.serial)==GH_EFFECT_UNSUPPORTED&&paused_update.frontier==0x2fd078&&paused_update.stage==9);
    uint8_t payload[0x400];memcpy(payload,atlas.payload,sizeof(payload));
    for(unsigned retry=0;retry<2;retry++)CHECK(gh_game_esp_update_002fbed0(&paused_update,&ub,atlas_slot,atlas.serial)==GH_EFFECT_UNSUPPORTED&&paused_update.frontier==0x2fd078&&!memcmp(payload,atlas.payload,sizeof(payload))&&!memcmp(&after,&init->random,sizeof(after)));
    effects->event_registered_41c=1;r[0x18f]=0;CHECK(!gh_game_esp_update_002fbed0(&paused_update,&ub,atlas_slot,atlas.serial)&&paused_update.complete);
   }
   effects->event_registered_41c=1;r[0x18f]=0;
  }
  gh_esp_update_call update={0};CHECK(!gh_game_esp_update_002fbed0(&update,&ub,atlas_slot,atlas.serial)&&update.complete&&!memcmp(&after,&init->random,sizeof(after)));
  check_ev14_warp_draw(&storage,work,&globals,&display,&camera.camera,init,&atlas,atlas_slot);
  gh_effect_emitter_view issuing;CHECK(!gh_effect_create_emitter_at(effects,target_slot,&issuing));put_word(issuing.payload+0x114,word(issuing.payload+0x114)|0x04000000u);
  const uint32_t scale_before=word(atlas.payload+0x20);
  for(unsigned moved=0;moved<8;moved++){gh_game_effects_frame frame={0};gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&b);if(status)fprintf(stderr,"EV14 12 extraMove%d pc%X\n",status,frame.frontier);CHECK(!status);}
  CHECK(word(atlas.payload+0x20)!=scale_before&&!memcmp(&after,&init->random,sizeof(after)));
  put_word(issuing.payload+0x114,word(issuing.payload+0x114)&~0x04000000u);
  unsigned next=0;CHECK(!gh_game_effect_sweep_003062a8(&storage,&next,2,-1,0,&pc));unsigned drained=0;
  for(;drained<260;drained++){gh_game_effects_frame frame={0};gh_effect_status e=gh_game_effects_frame_update_0030f228(&frame,&b);if(e)fprintf(stderr,"EV14 08 drain%d pc%X\n",e,frame.frontier);CHECK(!e);gh_effect_emitter_view owner;int live=!gh_effect_create_emitter_at(effects,target_slot,&owner)&&owner.serial==target_serial;for(unsigned i=0;i<1024;i++){gh_effect_esp_view child;if(!gh_effect_create_esp_at(effects,i,&child)&&child.record.bytes==r)live=1;}if(!live)break;}
  CHECK(drained<260);gh_effect_create_forget_on_owner_destroy(effects);CHECK(!gh_scene_actors_reset_0012e800(&scene));free(init);free(effects);free(esp);free(emit);
  fprintf(stderr,"PASS EV14 world12 cut%u row%u parentless world Init/curve/Move/drain%u,14 provenance refusals,stable registry/descriptor retry,real projected warp/capture\n",index,row,drained);
 }
 memcpy(env.bytes,old_env,sizeof(old_env));memcpy(cc.bytes,old_camera,sizeof(old_camera));work->canonical_rate574=old_rate;put_word((uint8_t*)work+0x5e4,old_flags);
}
