#include "game_om309.h"
#include "game_om_frame.h"
#include "frame_state.h"
#include "game_om307.h"
#include "game_om322.h"
#include "game_om323.h"
#include "game_om346.h"
#include "game_om35d.h"
#include "game_om_sub.h"
#include "game_effect_node.h"
#include "game_om324.h"
#include "game_om310.h"
#include "game_actor_model_nodes.h"
#include <math.h>
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
#include "om_sub_motion_fixture.inc"
typedef struct {gh_effect_create_bindings bindings;unsigned enabled,calls,sound_enabled,sound_calls,stop_calls,allow_stop;const gh_motion_sound_request *sound_key;} activation_effect_fixture;
static gh_object_step_status stop_activation(void *context,uint32_t handle,uint32_t *frontier){
 activation_effect_fixture *fixture=context;
 C(handle==123);*frontier=0x2cbba0;
 if(!fixture->allow_stop)return GH_OBJSTEP_UNSUPPORTED;
 fixture->stop_calls++;*frontier=0;return GH_OBJSTEP_OK;
}
static gh_actor_motion_status activation_sound(void *context,const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier){
 activation_effect_fixture *fixture=context;*frontier=0x2cba48;
 C(request==fixture->sound_key&&!request->bank&&request->program==(fixture->sound_calls?0x107:0x106)&&request->actor->bytes==request->model->root.bytes);
 if(!fixture->sound_enabled)return GH_ACTOR_MOTION_UNSUPPORTED;
 fixture->sound_calls++;*handle=123;*frontier=0;return GH_ACTOR_MOTION_OK;
}
static gh_object_step_status activation_effect(void *context,gh_effect_create_call *call,
 const gh_actor_model *model,uint32_t *frontier){
 activation_effect_fixture *fixture=context;
 C(call->request.bank==0&&call->request.index==(fixture->calls?0x50:0x4a)&&call->request.mode==-1&&
   call->request.selector==-1&&call->request.actor->bytes==model->root.bytes);
 if(!fixture->enabled){*frontier=0x306528;return GH_OBJSTEP_UNSUPPORTED;}
 fixture->calls++;fixture->bindings.model=model;
 gh_effect_status status=gh_game_effect_create_00306528(call,&fixture->bindings);
 *frontier=call->frontier;
 if(status)fprintf(stderr,"CORE%02X status%d pc%08X stage%u row%u\n",call->request.index,status,*frontier,call->stage,call->row);
 return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}
static void fragment_frames(gh_om_factory*f,gh_boot_work*work,gh_game_init_state*init,const gh_title_player_view*player,gh_disc *disc,const gh_bundle *room){
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_bytes,room));
 activation_effect_fixture fixture={.bindings={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060},.work=work,.random=&init->random}};
 init->active_camera=NULL;gh_game_mt_seed_0030f2b0(&init->random,123);float one=1;memcpy(init->enemies+0x548,&one,4);unsigned count=0;
 for(size_t i=0;i<f->count;i++){gh_om_object*o=f->objects+i;if(o->source.type!=0x35d)continue;count++;gh_om35d_state*c=(gh_om35d_state*)o->initialization;check_sub_part0(&c->common.model);uint8_t*p=o->view.bytes;float pos[3];memcpy(pos,o->view.alias_f0,12);pos[1]+=100;memcpy(player->alias_f0,pos,12);
 gh_object_opacity_environment env={init,NULL,player,1};gh_om_frame_runtime runtime={.init=init,.canonical_rate=&one,.solids=c->common.bindings->solids,.context=&fixture,.create_effect=activation_effect,.break_sound=activation_sound,.stop_sound=stop_activation};gh_om_frame_state state={0};fixture.sound_key=&state.break_sound;gh_object_move_request q={.handle=o->handle,.original_entry=0x1aedb0,.actor=o->view};uint32_t pc=0;int rounding=fegetround(),flags=fetestexcept(FE_ALL_EXCEPT);gh_game_mt random=init->random;
 C(!gh_om_frame_bind_environment(&state,&env)&&!gh_om_frame_bind_runtime(&state,&runtime));gh_object_step_status e=gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);if(e)fprintf(stderr,"35D status%d pc%08X phase%u special%u\n",e,pc,state.phase,state.special_phase);C(!e&&state.complete&&p[0x2f6]==1&&!memcmp(&random,&init->random,sizeof(random)));C(fegetround()==rounding&&fetestexcept(FE_ALL_EXCEPT)==flags);C(w(p+0x5a8)==0x3f800000&&w(p+0x444)==0x3f800000);C(!memcmp(p+0x490,o->view.alias_f0,12));uint8_t before[0xb00];memcpy(before,p,sizeof(before));C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&!memcmp(before,p,sizeof(before)));C(!gh_om_frame_next_call(&state));p[0x2f5]=1;C(gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x1af630);p[0x2f5]=0;
 /* Genuine close-player branch consumes exactly one SAME MT word. */
 memcpy(player->alias_f0,o->view.alias_f0,12);p[0x2f6]=0;gh_game_mt expected=init->random;uint32_t raw;C(!gh_game_mt_next_0030f348(&expected,&raw));uint32_t ub=gh_frame_unit_bits_0030f518_word(raw);float unit;memcpy(&unit,&ub,4);unsigned selected=unit<=.33f?1:unit<=.66f?2:3;
 C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&state.complete&&p[0x2f6]==2&&w(p+0x980)==selected&&!memcmp(&expected,&init->random,sizeof(expected)));C(!gh_om_frame_next_call(&state));
 /* Same registered descriptor serves the original countdown in any room. */
 const int16_t rooms[]={0x100,0x101,0x200};const int16_t saved_room=work->room;
 for(unsigned room=0;room<3;room++){
  work->room=rooms[room];
  for(unsigned boundary=0;boundary<3;boundary++){
   float at[3];memcpy(at,o->view.alias_f0,12);at[boundary==2?1:0]+=boundary==0?4.999f:5.0f;
   memcpy(player->alias_f0,at,12);p[0x2f6]=2;p[0x2f7]=7;
   memcpy(p+0x984,&(uint16_t){300},2);
   C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&state.complete&&
     p[0x2f6]==(boundary==0?2:1)&&p[0x2f7]==(boundary==0?7:0)&&
     (w(p+0x984)&0xffffu)==299&&w(p+0x980)==selected&&!memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(before,p,sizeof(before));C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&!memcmp(before,p,sizeof(before)));
   C(!gh_om_frame_next_call(&state));
  }
 }
 work->room=saved_room;memcpy(player->alias_f0,o->view.alias_f0,12);p[0x2f6]=2;
 memcpy(p+0x984,&(uint16_t){1},2);
 C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&state.complete&&!(w(p+0x984)&0xffffu));
 C(!gh_om_frame_next_call(&state));
 for(unsigned retry=0;retry<2;retry++){
  C(gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x306528&&
    state.om35d_activation_stage==4&&state.sub_motion.stage==2&&state.sub_motion.part_index==0&&
    p[0x2f6]==2&&!(w(p+0x984)&0xffffu)&&!p[0xaf0]&&!w(p+0xaf4)&&!memcmp(&expected,&init->random,sizeof(expected)));
  C(w(p+0x9c0)==0x42a00000&&w(p+0xa24)==0x4019999a&&w(p+0xac0)==0x3e4ccccd&&!w(p+0xac4)&&p[0x993]==9);
  if(!retry)memcpy(before,p,sizeof(before));else C(!memcmp(before,p,sizeof(before)));
 }
 fixture.enabled=1;float target_x;memcpy(&target_x,player->alias_f0,4);target_x+=1;memcpy(player->alias_f0,&target_x,4);
 for(unsigned retry=0;retry<2;retry++){
  gh_object_step_status activation_status=gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);if(activation_status!=GH_OBJSTEP_UNSUPPORTED||pc!=0x2cba48)fprintf(stderr,"activation status%d pc%08X stage%u\n",activation_status,pc,state.om35d_activation_stage);C(activation_status==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48);
  C(state.activation_effect.complete&&state.activation_effect.row==5&&state.activation_effect.count==5&&
    state.om35d_activation_stage==7&&fixture.calls==1&&p[0xaf0]==1&&p[0x2f6]==2&&!w(p+0xaf4));
  C((w(emitters+0x26000)&0xf8000000u)==0xf8000000u&&!(w(emitters+0x26000)&0x07ffffffu));
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  if(!retry)memcpy(before,p,sizeof(before));else C(!memcmp(before,p,sizeof(before)));
 }
 unsigned object_emitters=0;
 for(unsigned slot=0;slot<256;slot++){
  gh_effect_emitter_view view;if(gh_effect_create_emitter_at(effects,slot,&view))continue;
  C(gh_effect_registered_object_emitter_is_bound(effects,&view));object_emitters++;
  const uint32_t serial=view.serial;view.serial++;C(!gh_effect_registered_object_emitter_is_bound(effects,&view));view.serial=serial;
  const gh_actor_part *part=view.part;view.part=(const gh_actor_part *)(uintptr_t)1;C(!gh_effect_registered_object_emitter_is_bound(effects,&view));view.part=part;
  const uint8_t *record=view.record.bytes;view.record.bytes=(const uint8_t *)(uintptr_t)1;C(!gh_effect_registered_object_emitter_is_bound(effects,&view));view.record.bytes=record;view.record.bytes++;C(!gh_effect_registered_object_emitter_is_bound(effects,&view));view.record.bytes=record;
 }
 C(object_emitters==5);
 /* A second CORE4A set lets the exit test retire the original
  * attachments without consuming the stale-handle fixture below. */
 {
  gh_game_effects *exit_fx=calloc(1,sizeof(*exit_fx));
  uint8_t *exit_esp=calloc(1,0x100180),*exit_emit=calloc(1,0x26060);
  C(exit_fx&&exit_esp&&exit_emit&&!gh_game_effects_initialize_00305a68(exit_fx,exit_esp,
      0x100180,exit_emit,0x26060,core,core_bytes,room));
  gh_effect_create_bindings b=fixture.bindings;
  b.storage=(gh_effect_release_bindings){.effects=exit_fx,.esp=exit_esp,.esp_bytes=0x100180,
      .emitters=exit_emit,.emitter_bytes=0x26060};
  gh_game_mt copy=init->random;b.random=&copy;
  gh_effect_create_call request={0};
  C(!gh_effect_create_begin(&request,&state.activation_effect.request)&&
    !gh_game_effect_create_00306528(&request,&b)&&request.complete&&request.count==5);
  gh_effect_create_call down={0};
  gh_effect_create_request second=state.activation_effect.request;second.index=0x50;
  C(!gh_effect_create_begin(&down,&second)&&!gh_game_effect_create_00306528(&down,&b)&&down.complete&&down.count==2);
  uint32_t old=w(p+0x250),retiring=old|0xe0000000u;
  C(gh_effect_create_quiesce_actor_room_exit(exit_fx,&o->view)==GH_EFFECT_ARGUMENT);
  memcpy(p+0x250,&retiring,4);
  for(unsigned i=0;i<7;i++){
   C(gh_effect_create_quiesce_actor_room_exit(exit_fx,&o->view)==GH_EFFECT_UNSUPPORTED);
   gh_effect_emitter_view live;C(!gh_effect_create_emitter_at(exit_fx,0,&live)&&
     gh_effect_registered_object_emitter_is_bound(exit_fx,&live));
   uint8_t *stop=exit_emit+0x260*i+0x114;uint32_t flags=w(stop)|0x40000000u;
   memcpy(stop,&flags,4);
  }
  int borrowed=1;
  gh_title_player_view short_view=o->view;short_view.size=0xaff;
  C(gh_effect_create_quiesce_actor_room_exit(exit_fx,&short_view)==GH_EFFECT_ARGUMENT);
  C(!gh_effect_create_quiesce_actor_room_exit(exit_fx,&o->view)&&
    !gh_effect_create_quiesce_actor_room_exit(exit_fx,&o->view)&&
    !gh_effect_create_actor_has_live_refs(exit_fx,&o->view,&borrowed)&&!borrowed);
  memcpy(p+0x250,&old,4);gh_effect_create_forget_on_owner_destroy(exit_fx);
  free(exit_fx);free(exit_esp);free(exit_emit);
  puts("PASS OM35D exit requires all seven stopped CORE4A/50 emitters before releasing any actor borrow");
 }
 unsigned child_slot;uint32_t child_serial,child_pc;int allocated;
 gh_effect_emitter_view first_emitter;C(!gh_effect_create_emitter_at(effects,0,&first_emitter));
 C(!gh_effect_create_esp_allocate_002faa88(&fixture.bindings.storage,0,first_emitter.serial,&child_slot,&child_serial,&allocated,&child_pc)&&allocated);
 gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,child_slot,&child)&&gh_effect_registered_object_esp_is_bound(effects,&child));
 child.serial++;C(!gh_effect_registered_object_esp_is_bound(effects,&child));
 fixture.sound_enabled=1;memcpy(player->alias_f0,o->view.alias_f0,12);
 float farther;memcpy(&farther,player->alias_f0,4);farther+=3;memcpy(player->alias_f0,&farther,4);
 C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&state.complete);
 C(p[0x2f6]==3&&w(p+0xaf4)==123&&state.om35d_activation_stage==9&&fixture.sound_calls==1&&fixture.calls==1);
 C(w(p+0x988)==w(p+0x108));
 C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&fixture.sound_calls==1);
 puts("PASS original activation tail: one sound call, angle getter, step3, outside-radius prompt and complete Move; retry idempotent");
 C((w(p+0x984)&0xffffu)==0xffffu&&(w(p+0x608)&0xffffu)==30);
 expected=init->random;
 for(unsigned visit=1;visit<=81;visit++){
  gh_om_frame_state run={0};
  C(!gh_om_frame_bind_environment(&run,&env)&&!gh_om_frame_bind_runtime(&run,&runtime));
  if(visit==1){
   c->travel.record++;
   C(gh_om_frame_move(&run,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&
     pc==0x1c3f38&&(w(p+0x608)&0xffffu)==30&&!memcmp(&expected,&init->random,sizeof(expected)));
   c->travel.record--;
  }
  C(!gh_game_mt_next_0030f348(&expected,&raw)&&!gh_game_mt_next_0030f348(&expected,&raw));
  gh_object_step_status status=gh_om_frame_move(&run,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(visit==81){
   C(status==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cbba0&&p[0x2f6]==3&&w(p+0xaf4)==123&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   fixture.allow_stop=1;
   status=gh_om_frame_move(&run,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
  }
  if(status)fprintf(stderr,"OM35D rise visit%u pc%X result%u stage%u\n",visit,pc,status,run.om35d_activation_stage);
  C(!status&&run.complete&&!memcmp(&expected,&init->random,sizeof(expected))&&
    (w(p+0x608)&0xffffu)==(visit<30?30-visit:0)&&p[0x2f6]==(visit==81?4:3)&&
    fixture.calls==1&&fixture.sound_calls==1&&fixture.stop_calls==(visit==81));
  if(visit>=30)C(c->common.model.motion_owner==&c->motion&&c->motion.motion.offset==w(o->resource.bytes+12));
  C(!gh_om_frame_move(&run,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    !memcmp(&expected,&init->random,sizeof(expected))&&fixture.stop_calls==(visit==81));
 }
 C(!w(p+0xaf4)&&!gh_om_frame_next_call(&state));
 C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    p[0x2f5]==1&&p[0x2f6]==0&&(w(p+0x984)&65535u)==600);
 for(unsigned visit=0;visit<=600;visit++){
  C(!gh_om_frame_next_call(&state));
  C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    (w(p+0x984)&65535u)==(uint16_t)(599-visit)&&p[0x2f5]==(visit<600?1:2)&&
    !memcmp(&expected,&init->random,sizeof(expected))&&fixture.stop_calls==1);
 }
 puts("PASS OM35D 81 rise visits, clip on countdown expiry, one stop after retry, 600 wait ticks and signed zero");
 /* 1AF680 arrives after the signed wait. No early step or repeated
  * activation on retry at either of the two system calls. */
 C(!gh_om_frame_next_call(&state));
 fixture.enabled=fixture.sound_enabled=fixture.allow_stop=0;
 const size_t prior=c->motion.motion.offset;
 c->motion.motion.offset++;
 C(gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   pc==0x1af680&&!p[0x2f6]&&c->travel.count==80&&!memcmp(&expected,&init->random,sizeof(expected)));
 c->motion.motion.offset=prior;
 gh_object_step_status descent=gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
 if(pc!=0x306528)fprintf(stderr,"descent setup pc%08X rc%d stage%u\n",pc,descent,state.om35d_activation_stage);
 C(descent==GH_OBJSTEP_UNSUPPORTED&&pc==0x306528&&p[0x2f6]==1&&p[0xaf0]&&c->travel.count==210&&
   c->motion.motion.offset==w(o->resource.bytes+16)&&c->motion.original_call.release_previous&&
   c->travel.offset_bits[1]==0xc019999a&&w(p+0xad0)==0x40a00000&&!w(p+0xad4)&&w(p+0xad8)==0x40800000&&
   w(p+0xadc)==0x40000000&&!w(p+0xae0)&&!memcmp(&expected,&init->random,sizeof(expected)));
 fixture.enabled=1;
 C(gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   pc==0x2cba48&&fixture.calls==2&&fixture.sound_calls==1&&state.activation_effect.count==2);
 expected=init->random;fixture.sound_enabled=1;
 C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&state.complete&&
    fixture.calls==2&&fixture.sound_calls==2&&w(p+0xaf4)==123&&!memcmp(&expected,&init->random,sizeof(expected)));
 unsigned loops=0;
 for(unsigned visit=1;visit<=211;visit++){
  const uint32_t time=w(p+0x430);
  C(!gh_om_frame_next_call(&state));
  C(!gh_game_mt_next_0030f348(&expected,&raw)&&!gh_game_mt_next_0030f348(&expected,&raw));
  descent=gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(visit==211){
   C(descent==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cbba0&&!p[0xaf0]&&w(p+0xaf4)==123&&
     (w(p+0x250)&2)&&(w(p+0x5b8)&0x2000)&&!memcmp(&expected,&init->random,sizeof(expected)));
   fixture.allow_stop=1;
   descent=gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
  }
  if(descent)fprintf(stderr,"OM35D descent visit%u pc%X result%u stage%u\n",visit,pc,descent,state.om35d_activation_stage);
  C(!descent&&state.complete&&c->motion.motion.offset==w(o->resource.bytes+16)&&
    !memcmp(&expected,&init->random,sizeof(expected))&&fixture.stop_calls==1+(visit==211)&&
    p[0x2f6]==(visit==211?2:1)&&fixture.sound_calls==2&&fixture.calls==2);
  loops+=w(p+0x430)<time;
 }
 C(loops>1&&!p[0xaf0]&&!w(p+0xaf4)&&!gh_om_frame_next_call(&state));
 C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&state.complete&&
   fixture.stop_calls==2&&!memcmp(&expected,&init->random,sizeof(expected)));
 puts("PASS OM35D signed wait, CORE50/107 retries, 211 descent visits with repeated C1 and stopped motion");
 const uint32_t old_object_handle=o->handle;
 C(!gh_room_object_unregister(f->bindings.pools,o->handle,f));o->registered=0;
 C(gh_effect_create_emitter_at(effects,0,&first_emitter)==GH_EFFECT_UNSUPPORTED&&gh_effect_create_esp_at(effects,child_slot,&child)==GH_EFFECT_UNSUPPORTED);
 C(!gh_room_object_register(f->bindings.pools,o,f,GH_ROOM_OBJECT_OM,9,&o->handle));o->registered=1;
 C(o->handle!=old_object_handle&&gh_effect_create_emitter_at(effects,0,&first_emitter)==GH_EFFECT_UNSUPPORTED&&gh_effect_create_esp_at(effects,child_slot,&child)==GH_EFFECT_UNSUPPORTED);
 puts("PASS original five CORE4A rows: retained registered owner/part/EST proofs, real ESP1A allocation and stale/reused-handle rejection before model access");
 printf("PASS registered OM35D descriptor countdown3rooms/full3D boundary25,one decrement/idempotent/noMT,1->0 then originalpart0/80/vibration/hitarea prefix, strictSetEffect4A retry\n");
 }C(count==1);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);
}

int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));size_t rn,fn,f3n,f4n,f5n,f7n,fan,fen,f10n,f20n,f22n,f23n,f24n,f3fn,f46n,f54n,f5dn,f9n;uint8_t*raw=load(d,"st1/r100.dat",&rn),*file=load(d,"om/om00.dat",&fn);uint8_t*file3=load(d,"om/om03.dat",&f3n);uint8_t*file4=load(d,"om/om04.dat",&f4n);uint8_t*file5=load(d,"om/om05.dat",&f5n);uint8_t*file7=load(d,"om/om07.dat",&f7n);uint8_t*filea=load(d,"om/om0a.dat",&fan);uint8_t*filee=load(d,"om/om0e.dat",&fen);uint8_t*file10=load(d,"om/om10.dat",&f10n);uint8_t*file20=load(d,"om/om20.dat",&f20n);uint8_t*file22=load(d,"om/om22.dat",&f22n);uint8_t*file23=load(d,"om/om23.dat",&f23n);uint8_t*file24=load(d,"om/om24.dat",&f24n);uint8_t*file3f=load(d,"om/om3f.dat",&f3fn);uint8_t*file46=load(d,"om/om46.dat",&f46n);uint8_t*file54=load(d,"om/om54.dat",&f54n);uint8_t*file5d=load(d,"om/om5d.dat",&f5dn);uint8_t*file9=load(d,"om/om09.dat",&f9n);gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements placement={0};int original;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);gh_om_placement_record first;C(!gh_om_scene_record_at(&placement,0,&first)&&first.type==0x300&&first.bytes[0x2d]==0);gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x100,&state));gh_room_state room_state;C(!gh_room_state_select_002bebc8(&prepare,0x100,0,&room_state));gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));size_t baseline=gh_heap_used(heap);gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;C(!gh_game_objects_add_pinned_001fece0(global,0x300,file,fn,&added)&&!gh_game_objects_set_file_extent(global,0x300,file,fn));C(!gh_game_objects_add_pinned_001fece0(global,0x303,file3,f3n,&added)&&!gh_game_objects_set_file_extent(global,0x303,file3,f3n));C(!gh_game_objects_add_pinned_001fece0(global,0x304,file4,f4n,&added)&&!gh_game_objects_set_file_extent(global,0x304,file4,f4n));C(!gh_game_objects_add_pinned_001fece0(global,0x305,file5,f5n,&added)&&!gh_game_objects_set_file_extent(global,0x305,file5,f5n));C(!gh_game_objects_add_pinned_001fece0(global,0x307,file7,f7n,&added)&&!gh_game_objects_set_file_extent(global,0x307,file7,f7n));C(!gh_game_objects_add_pinned_001fece0(global,0x30a,filea,fan,&added)&&!gh_game_objects_set_file_extent(global,0x30a,filea,fan));C(!gh_game_objects_add_pinned_001fece0(global,0x30e,filee,fen,&added)&&!gh_game_objects_set_file_extent(global,0x30e,filee,fen));C(!gh_game_objects_add_pinned_001fece0(global,0x310,file10,f10n,&added)&&!gh_game_objects_set_file_extent(global,0x310,file10,f10n));C(!gh_game_objects_add_pinned_001fece0(global,0x320,file20,f20n,&added)&&!gh_game_objects_set_file_extent(global,0x320,file20,f20n));C(!gh_game_objects_add_pinned_001fece0(global,0x322,file22,f22n,&added)&&!gh_game_objects_set_file_extent(global,0x322,file22,f22n));C(!gh_game_objects_add_pinned_001fece0(global,0x323,file23,f23n,&added)&&!gh_game_objects_set_file_extent(global,0x323,file23,f23n));C(!gh_game_objects_add_pinned_001fece0(global,0x324,file24,f24n,&added)&&!gh_game_objects_set_file_extent(global,0x324,file24,f24n));C(!gh_game_objects_add_pinned_001fece0(global,0x33f,file3f,f3fn,&added)&&!gh_game_objects_set_file_extent(global,0x33f,file3f,f3fn));C(!gh_game_objects_add_pinned_001fece0(global,0x346,file46,f46n,&added)&&!gh_game_objects_set_file_extent(global,0x346,file46,f46n));C(!gh_game_objects_add_pinned_001fece0(global,0x354,file54,f54n,&added)&&!gh_game_objects_set_file_extent(global,0x354,file54,f54n));C(!gh_game_objects_add_pinned_001fece0(global,0x35d,file5d,f5dn,&added)&&!gh_game_objects_set_file_extent(global,0x35d,file5d,f5dn));C(!gh_game_objects_add_pinned_001fece0(global,0x309,file9,f9n,&added)&&!gh_game_objects_set_file_extent(global,0x309,file9,f9n));gh_boot_work work={0};uint8_t serial=0;uint32_t fog=0x123456;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.elf=elf,.elf_bytes=en};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init};const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,(size_t)en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));baseline=gh_heap_used(heap);gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};uint8_t foreign_raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view foreign_actor;C(!gh_title_player_construct_00107e40(foreign_raw,sizeof(foreign_raw),&foreign_actor));gh_hitarea_object foreign_unit;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&foreign_actor,0,&foreign_unit,&nonnull,&frontier)&&nonnull);uint32_t zero[3]={0};int index;C(!gh_hitarea_add_sphere_001fdaf0(&foreign_unit,&shapes,foreign_raw+0x80,zero,0x3e800000,&index,&frontier)&&index==0);const uint8_t*foreign_node;gh_collision_pair_shape foreign_shape;C(!gh_hitarea_node_at(&foreign_unit,0,&foreign_node,&foreign_shape));gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);gh_collision_solid_unit*foreign_solid;gh_collision_native_sphere*foreign_solid_sphere;C(!gh_collision_solid_create_unit_001346f8(&solids,heap,&foreign_actor,5,0x3e4ccccd,&foreign_solid,&frontier)&&!gh_collision_solid_create_sphere_00134880(&solids,&foreign_actor,foreign_raw+0x80,zero,0x3f000000,&foreign_solid_sphere,&frontier));baseline=gh_heap_used(heap);gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,(size_t)en));

 _Alignas(16)uint8_t constructor[0x9c0];memset(constructor,0xa5,sizeof(constructor));gh_title_player_view constructed;C(gh_om309_construct_0018b290(constructor,sizeof(constructor)-1,&constructed)==GH_PLACE_BOUNDS&&constructor[0]==0xa5);C(!gh_om309_construct_0018b290(constructor,sizeof(constructor),&constructed)&&w(constructor+0x214)==0x4237e8&&(w(constructor+0x5b0)&8));for(unsigned i=0;i<9;i++){uint8_t*p=constructor+0x660+i*0x60;for(unsigned j=0;j<5;j++)C(!w(p+j*16)&&w(p+j*16+12)==0x3f800000);C(!p[0x54]&&p[0x55]==0xa5);}
 for(unsigned mode=0;mode<4;mode++){init.solids=NULL;((uint8_t*)&work)[0x5b1]=(uint8_t)(mode==0?0:mode==1?2:mode==2?5:8);init.player=NULL;init.init=hitstate;init.shapes=&shapes;init.dynamic=&dynamic;init.door_shared=&shared;gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,69));gh_object_resource_bindings resources={0};factory.bindings.resources=&resources;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 gh_om_scene_placements live={0};C(gh_om_scene_bind_native_001c3cb8(&live,&oms,&factory,&original)==GH_PLACE_UNSUPPORTED&&!original&&live.cursor==44&&live.created==44&&live.frontier==0x2db6b0&&factory.count==44);uint32_t factor=0x3fa00000;memcpy(foreign_raw+0x600,&factor,4);init.player=&foreign_actor;C(gh_om_scene_bind_native_001c3cb8(&live,&oms,&factory,&original)==GH_PLACE_UNSUPPORTED&&!original&&live.cursor==66&&live.created==66&&live.frontier==0x1346f8&&factory.count==66);init.solids=&solids;C(!gh_om_scene_bind_native_001c3cb8(&live,&oms,&factory,&original)&&original&&live.cursor==69&&live.created==69&&!live.skipped&&!live.frontier&&factory.count==69);C(!gh_om_scene_bind_native_001c3cb8(&live,&oms,&factory,&original)&&original&&factory.count==69);
 for(size_t mi=0;mi<factory.count;mi++){gh_om_object*mo=factory.objects+mi;gh_actor_model*model=NULL;C(!gh_om_factory_model_at(&factory,mo->handle,&model)&&model&&model->root.bytes==mo->view.bytes&&model->root.size==mo->view.size);gh_actor_model*saved=model;void*identity=model->native_identity;model->native_identity=NULL;C(gh_om_factory_model_at(&factory,mo->handle,&model)==GH_OBJSTEP_UNSUPPORTED&&model==saved);model->native_identity=identity;uint8_t registered=mo->registered;mo->registered=0;C(gh_om_factory_model_at(&factory,mo->handle,&model)==GH_OBJSTEP_ARGUMENT&&model==saved);mo->registered=registered;}

 C(tables.pending_actor_count==5&&solids.unit_count==2&&solids.global_00460d18==2);C(pools.blocks[0].used_count==472&&pools.blocks[1].used_count==137&&pools.vectors[0].count==69&&pools.vectors[3].count==69);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);for(unsigned oi=67;oi<69;oi++){gh_om_object*o=factory.objects+oi;gh_om309_state*st=(gh_om309_state*)o->initialization;uint8_t*p=o->view.bytes;C(st->common.model.part_count==9&&st->common.model.script.mesh_count==2);C(o->source.type==0x309&&o->allocation.bytes==0x9c0&&st->stage==5&&st->common.model.ready&&w(p+0x548)==0x10001&&st->common.hitarea_created);const uint8_t*node,*matrix;gh_collision_pair_shape cylinder;C(!gh_hitarea_node_at(&st->common.hitarea,0,&node,&cylinder)&&!gh_collision_pair_shape_source_matrix(&cylinder,&matrix)&&matrix==p+0x80&&st->common.hitarea.bytes[0x48]==2&&w(cylinder.record+0x1f0)==0x3fa4dd2f&&w(cylinder.record+0x1f4)==0x3f028f5c&&!w(cylinder.record+0x120)&&!w(cylinder.record+0x124)&&!w(cylinder.record+0x128));const gh_actor_node_packets*first,*second;C(!gh_actor_model_packet_at(&st->common.model,0,&first)&&!gh_actor_model_packet_at(&st->common.model,1,&second)&&(w(first->node+0x380)&1)&&!(w(second->node+0x380)&1));for(unsigned i=0;i<st->common.model.part_count;i++)C((w(st->common.model.parts[i].bytes+0x154)&0x18)==((i>0&&i<9)?0x18u:0));C(!memcmp(p+0x490,o->source.bytes,12)&&!memcmp(p+0x100,o->source.bytes+0x10,12));}
 fragment_frames(&factory,&work,hitstate,&foreign_actor,d,&room);gh_om_placement_record next;C(gh_om_scene_record_at(&placement,69,&next)==GH_PLACE_BOUNDS);C(!gh_om_factory_release(&factory)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&!pools.vectors[0].count&&!pools.arenas[2].live_allocations&&gh_heap_used(heap)==baseline&&!tables.pending_actor_head&&!tables.pending_actor_count&&foreign_unit.bytes[0x4a]&&w(foreign_shape.record)==3&&solids.unit_count==1&&solids.native_units==foreign_solid&&solids.global_00460d18==1);}
 /* Numeric leaf is deliberately boundedPCSX2-defaultChopZeroREFERENCE,
 nothardwareproof. Fourcallerroundingmodes mustnotchange111 vsnearest112. */
 for(unsigned m=0;m<4;m++){C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));int32_t value=777;uint32_t pc=0;C(!gh_om310_damage_rz_reference(0x3fb33333,&value,&pc)&&value==111&&!pc);C(!gh_om310_damage_rz_reference(0xbfb33333,&value,&pc)&&value==-111);C(!gh_om310_damage_rz_reference(0x3fa00000,&value,&pc)&&value==100);C(!gh_om310_damage_rz_reference(0x3f800000,&value,&pc)&&value==80);value=777;C(gh_om310_damage_rz_reference(0x49800000,&value,&pc)==GH_PLACE_UNSUPPORTED&&pc==0x18f218&&value==777);C(gh_om310_damage_rz_reference(0x7fc00000,&value,&pc)==GH_PLACE_UNSUPPORTED&&value==777);C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}
 for(unsigned m=0;m<4;m++){C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));for(unsigned selector=0;selector<256;selector++){uint32_t result[3],pc=0;C(!gh_om324_scale_reference((uint8_t)selector,result,&pc)&&!pc);const uint32_t raw[3]={0x40000000,0x3f99999a,0x3e4ccccd};float den[3],num[3],actual[3];memcpy(den,raw,12);memcpy(num,raw,12);memcpy(actual,result,12);if(selector==1){num[0]=1;uint32_t n=0x3fb33333;memcpy(num+1,&n,4);}else if(selector==2){uint32_t n=0x3f666666;memcpy(num,&n,4);memcpy(num+1,&n,4);}fenv_t oracle;C(!feholdexcept(&oracle));for(unsigned k=0;k<3;k++)C(fabsl((long double)actual[k]-(long double)num[k]/den[k])<0.00000006L);C(!fesetenv(&oracle));C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}}
 /* Independent exactbinary64 rational-product oracle for all256originalswitchinputs. */for(unsigned m=0;m<4;m++){C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));const uint32_t factors[]={0x3f800000,0x3f800000,0x3fa66666,0x3fcccccd,0x40000000,0x40133333,0x40266666,0x40400000,0x40533333};for(unsigned level=0;level<256;level++){uint16_t hp;uint32_t pc=0;C(!gh_om35d_hp_chopzero_reference((uint8_t)level,&hp,&pc)&&!pc);uint32_t bits=factors[level<=8?level:0];float f;memcpy(&f,&bits,4);fenv_t oracle;C(!feholdexcept(&oracle));double exact=(double)f*140.0;volatile uint16_t expected=(uint16_t)exact;C(hp==expected);C(!fesetenv(&oracle));C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}uint16_t hp;uint32_t pc=0;C(!gh_om35d_hp_chopzero_reference(2,&hp,&pc)&&hp==181&&!gh_om35d_hp_chopzero_reference(5,&hp,&pc)&&hp==321&&!gh_om35d_hp_chopzero_reference(8,&hp,&pc)&&hp==461);}
 C(!fesetround(FE_TONEAREST));float factor;uint32_t bits=0x3fb33333;memcpy(&factor,&bits,4);volatile float nearest=factor*80.0f;C((int)nearest==112);
 C(!gh_collision_solid_release_unit_001347e8(&solids,&foreign_actor,&frontier)&&gh_collision_solid_units_empty(&solids));C(!gh_hitarea_shapes_abort_object(&foreign_unit,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign_unit,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier));free(hitstate);C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));C(!fesetround(FE_TONEAREST));gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file9);free(file5d);free(file54);free(file46);free(file3f);free(file24);free(file23);free(file22);free(file20);free(file10);free(filee);free(filea);free(file7);free(file5);free(file4);free(file3);free(elf);free(file);free(raw);gh_disc_close(d);puts("PASS actualR100 35D wait and close-player MT selection; real Solid/HP-part/node-scale/UV/hierarchy; FEnv and resume; unknown active state strict");return 0;}
