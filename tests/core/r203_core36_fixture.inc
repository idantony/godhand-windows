#pragma clang diagnostic push
#pragma clang diagnostic error "-Wshadow"
#include "game_effects_frame.h"
typedef struct{gh_effect_create_bindings bindings;unsigned allow,calls;}r203_core36_probe;
static gh_object_step_status r203_core36_create(void*opaque,gh_effect_create_call*call,const gh_actor_model*model,uint32_t*pc)
{
 r203_core36_probe*probe=opaque;C(model==probe->bindings.model&&gh_om3be_em0b_trail_request(model,call));
 if(!probe->allow){*pc=0x306838;return GH_OBJSTEP_UNSUPPORTED;}
 const gh_effect_status status=gh_game_effect_create_00306528(call,&probe->bindings);
 if(status){*pc=call->frontier;return GH_OBJSTEP_UNSUPPORTED;}
 C(call->complete&&call->count==2&&call->original_return);probe->calls++;*pc=0;return GH_OBJSTEP_OK;
}
static uint32_t r203_core36_clock(void*opaque){return ++*(uint32_t*)opaque;}
static gh_effect_status r203_core36_update_fx(gh_game_effects_frame*frame,const gh_effects_frame_bindings*bindings)
{
 /* Scope out independent room ambient only during this FX component's
  * Update; every projectile Move keeps the original room Work flags. */
 uint8_t*work=(uint8_t*)bindings->work;const uint32_t flags=word(work+0x5e4);put(work+0x5e4,flags|0x20000000u);
 const gh_effect_status status=gh_game_effects_frame_update_0030f228(frame,bindings);put(work+0x5e4,flags);return status;
}

static void verify_r203_core36_continue(gh_om_frame_state*frame,const gh_om_factory*factory,const gh_object_move_request*request,
 const gh_enemy_actor_bindings*b,const gh_object_opacity_environment*opacity,r203_core36_probe*probe,const void*elf,size_t elf_size)
{
 gh_om_object*object=frame->object;gh_om3be_state*state=(gh_om3be_state*)object->initialization;uint8_t*bytes=object->view.bytes;
 gh_game_effects*effects=probe->bindings.storage.effects;gh_effect_create_call*call=&frame->activation_effect;const gh_game_mt mt=b->entry.init->random;
 C(gh_om3be_em0b_trail_request(&state->common.model,call)&&frame->special_phase==11&&call->active&&!call->complete);
 C(b->actors&&b->actors->ray.mask174==2&&b->actors->ray.hit_kind180&&frame->projectile_impact[1]==b->actors->ray.hit_position120[1]);
 fprintf(stderr,"CORE36 originalFloor hitKind%u floorY%X\n",b->actors->ray.hit_kind180,frame->projectile_impact[1]);
 const uint64_t emitters=hash(effects->emitter_storage,effects->emitter_storage_bytes),particles=hash(effects->esp_storage,effects->esp_storage_bytes);
 for(unsigned bad=0;bad<9;bad++){
  const uint32_t timer=word(bytes+0x618),count=word(bytes+0x61c),bank=call->request.bank,index=call->request.index,yaw=call->configuration_positioned_yaw,x=call->configuration_positioned_position[0];
  const int32_t mode=call->request.mode;const unsigned phase=frame->special_phase;const uint8_t positioned=call->configuration_positioned;
  if(!bad)put(bytes+0x618,0x3f800000);if(bad==1)put(bytes+0x61c,0);if(bad==2)call->request.bank=1;if(bad==3)call->request.index=0x35;if(bad==4)call->request.mode=0;if(bad==5)call->configuration_positioned_position[0]^=1;if(bad==6)call->configuration_positioned_yaw=1;if(bad==7)frame->special_phase=10;if(bad==8)call->configuration_positioned=0;
  C(!gh_om3be_em0b_trail_request(&state->common.model,call));
  if(bad!=2&&bad!=3)C(gh_game_effect_create_00306528(call,&probe->bindings)==GH_EFFECT_UNSUPPORTED&&call->frontier==0x306838&&!call->stage);
  put(bytes+0x618,timer);put(bytes+0x61c,count);call->request.bank=bank;call->request.index=index;call->request.mode=mode;call->configuration_positioned_yaw=yaw;call->configuration_positioned_position[0]=x;frame->special_phase=phase;call->configuration_positioned=positioned;
  C(emitters==hash(effects->emitter_storage,effects->emitter_storage_bytes)&&particles==hash(effects->esp_storage,effects->esp_storage_bytes)&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
 }
 gh_effect_create_call copy=*call;C(!gh_om3be_em0b_trail_request(&state->common.model,&copy));
 probe->allow=1;const float*atan=probe->bindings.atan_coeff;probe->bindings.atan_coeff=NULL;uint32_t pc=0;
 C(gh_om_frame_move(frame,factory,request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x147c88&&call->stage==3&&!probe->calls);
 const uint64_t pending_emitters=hash(effects->emitter_storage,effects->emitter_storage_bytes),pending_particles=hash(effects->esp_storage,effects->esp_storage_bytes);uint8_t position[12];memcpy(position,object->view.alias_f0,12);
 C(gh_om_frame_move(frame,factory,request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x147c88&&pending_emitters==hash(effects->emitter_storage,effects->emitter_storage_bytes)&&pending_particles==hash(effects->esp_storage,effects->esp_storage_bytes)&&!memcmp(position,object->view.alias_f0,12)&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
 probe->bindings.atan_coeff=atan;C(!gh_om_frame_move(frame,factory,request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame->complete&&probe->calls==1&&word(bytes+0x61c)==9&&!state->projectile_effect_frame);
 C(!memcmp(position,object->view.alias_f0,12)&&!gh_om3be_em0b_trail_request(&state->common.model,call));
 gh_effects_frame_globals globals={0};gh_display_state display={0};gh_game_scene_aux profile={0};uint32_t clock=0;
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 /* The unrelated tail voice fixture has equal from/look coordinates. Use
  * its actual writable native camera with the real projectile as look target,
  * then restore the complete camera when this isolated FX component ends. */
 gh_game_pl_camera*camera=(gh_game_pl_camera*)opacity->camera;const gh_game_pl_camera saved_camera=*camera;
 memcpy(camera->fields+0x210,object->view.alias_f0,12);C(!gh_game_camera_project_00138740(camera,&screen,&pc));
 gh_effects_frame_bindings update={.storage=probe->bindings.storage,.work=b->entry.work,.init=b->entry.init,.current_player=opacity->current_player,.globals=&globals,.profile=&profile,.clock=r203_core36_clock,.clock_context=&clock,.atan_coeff=atan,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=b->actors,.camera=(gh_game_pl_camera*)opacity->camera,.display=&display};
 gh_effect_view authored={0};C(!gh_effect_est_at_00306030(effects,0,0x36,&authored)&&authored.size==16+2*0x2f0);
 gh_game_effects_frame fx={0};unsigned sprites=0,frames=0,flight=0,born[2]={0};uint32_t seen[1024]={0};
 for(;flight<40&&!bytes[0x2f4];flight++){
  C(!gh_om_frame_next_call(frame));gh_object_step_status moved=gh_om_frame_move(frame,factory,request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(moved)fprintf(stderr,"CORE36 real flight%u e%d pc%X count%u phase%u\n",flight,moved,pc,word(bytes+0x61c),frame->special_phase);C(!moved&&frame->complete);
  gh_effect_status status=r203_core36_update_fx(&fx,&update);if(status)fprintf(stderr,"CORE36 FX flight%u e%d pc%X\n",flight,status,fx.frontier);C(!status);frames++;
  for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view child={0};if(!gh_effect_create_esp_at(effects,slot,&child)){C(!child.actor&&!child.selector&&!child.type&&child.initialized&&word(child.payload+0x23a)==0x360000);if(seen[slot]!=child.serial){seen[slot]=child.serial;sprites++;if(child.record.bytes==authored.bytes+16)born[0]++;else{C(child.record.bytes==authored.bytes+16+0x2f0);born[1]++;}}}}
  C(!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
 }
 unsigned age=0;for(;age<100;age++){
  gh_effect_status status=r203_core36_update_fx(&fx,&update);if(status)fprintf(stderr,"CORE36 drain%u e%d pc%X\n",age,status,fx.frontier);C(!status&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));frames++;
  int live=0;for(unsigned slot=0;slot<256;slot++){gh_effect_emitter_view emitter={0};if(!gh_effect_create_emitter_at(effects,slot,&emitter))live++;}for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view child={0};if(!gh_effect_create_esp_at(effects,slot,&child)){C(!child.actor&&!child.selector&&!child.type);live++;if(seen[slot]!=child.serial){seen[slot]=child.serial;sprites++;if(child.record.bytes==authored.bytes+16)born[0]++;else{C(child.record.bytes==authored.bytes+16+0x2f0);born[1]++;}}}}if(!live)break;
 }
 *camera=saved_camera;
 fprintf(stderr,"CORE36 totals age%u calls%u sprites%u state%u count%u flight%u\n",age,probe->calls,sprites,bytes[0x2f4],word(bytes+0x61c),flight);
 C(age<100&&probe->calls&&sprites==probe->calls*14&&born[0]==probe->calls*2&&born[1]==probe->calls*12&&bytes[0x2f4]==1);fprintf(stderr,"PASS trueEM0B CORE36 calls%u/2emitters-each/sprites%u flight%u FXframes%u/MT0/nativeLifetime/9producer-negatives/atan-pause-resume\n",probe->calls,sprites,flight,frames);
}
#pragma clang diagnostic pop
