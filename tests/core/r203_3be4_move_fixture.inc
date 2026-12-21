#include "r203_core36_fixture.inc"
/* Actual26BEF0/1BB7C8 issued objects, kept independent of the shooter's
 * later C1. No empty effect succeeds: the third tick reaches real CORE36. */
static void verify_r203_3be4_move(gh_om_factory*factory,gh_om_object*o,const gh_enemy_actor_bindings*b,
 const gh_object_opacity_environment*opacity,const void*elf,size_t elf_size,gh_disc*disc,const gh_bundle*room)
{
 gh_om3be_state*s=(gh_om3be_state*)o->initialization;uint8_t*p=o->view.bytes;uint32_t pc=0;
 const gh_game_mt mt=b->entry.init->random;gh_om_frame_state frame={0};
 /* Independent real FX owner keeps the other component's canonical globals
  * binding untouched. Resources come from the same userISO and real room. */
 size_t core_bytes=0;uint8_t*core=load(disc,"etc/core.dat",&core_bytes);gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_bytes,room));
 r203_core36_probe probe={.bindings={.storage={effects,esp,emitters,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=b->entry.work,.random=&b->entry.init->random,.model=&s->common.model,.atan_coeff=b->atan_coeff}};
 gh_om_frame_runtime runtime={.init=b->entry.init,.canonical_rate=b->canonical_rate,.solids=b->solids,
   .scene_tables=b->actors,.create_effect=r203_core36_create,.context=&probe};
 const gh_object_move_request request={.handle=o->handle,.original_entry=0x1b92f0,.actor=o->view};
 C(gh_om3be_em0b_registered_owner(&s->common.model,NULL)==o&&s->stage==9);
 C(!gh_om_frame_bind_environment(&frame,opacity)&&!gh_om_frame_bind_runtime(&frame,&runtime));
 const uint8_t*resource=o->resource.bytes;o->resource.bytes=resource+16;
 C(gh_om_frame_move(&frame,factory,&request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x1b92f0);
 o->resource.bytes=resource;
 float initial[3],velocity[3],rate;memcpy(initial,o->view.alias_f0,12);memcpy(velocity,p+0x580,12);
 memcpy(&rate,b->entry.init->enemies+0x548,4);rate*=*b->canonical_rate;
 for(unsigned step=1;step<=3;step++){
  const gh_object_step_status moved=gh_om_frame_move(&frame,factory,&request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(moved)fprintf(stderr,"3be4 step%u e%d pc%X phase%u special%u state%u count%u\n",step,moved,pc,frame.phase,frame.special_phase,p[0x2f4],word(p+0x61c));
  if(step<3){C(!moved&&frame.complete&&!p[0x2f4]&&word(s->attack.bytes+0x4c)==40&&
    (word(s->attack.bytes+0x44)>>16)==0x41);
   C(gh_om3be_em0b_give(factory->bindings.pools,b->entry.work,&o->view));
   gh_title_player_view copy=o->view;
   C(!gh_om3be_em0b_give(factory->bindings.pools,b->entry.work,&copy));
   s->attack.bytes[0x4c]^=1;
   C(!gh_om3be_em0b_give(factory->bindings.pools,b->entry.work,&o->view));
   s->attack.bytes[0x4c]^=1;
   for(unsigned k=0;k<3;k++){volatile float delta=velocity[k]*rate,next=initial[k]+delta;initial[k]=next;float actual;memcpy(&actual,o->view.alias_f0+4*k,4);C(actual==initial[k]);}
   C(!memcmp(&mt,&b->entry.init->random,sizeof(mt))&&!gh_om_frame_next_call(&frame));
  }else{
   C(moved==GH_OBJSTEP_UNSUPPORTED&&pc==0x306838&&frame.special_phase==11&&!frame.complete&&word(p+0x61c)==10);
   uint8_t saved[0x630];memcpy(saved,p,sizeof(saved));
   C(gh_om_frame_move(&frame,factory,&request,b->entry.work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&
     pc==0x306838&&!memcmp(saved,p,sizeof(saved))&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
  }
 }
 verify_r203_core36_continue(&frame,factory,&request,b,opacity,&probe,elf,elf_size);
 C(!gh_effect_create_begin_native_shutdown(effects));free(effects);free(esp);free(emitters);free(core);
 puts("PASS actualEM0B OM3BE4: registered resource mutation denied, 2 full scaled flight/40 Give41 frames, authentic third-frame floor/CORE36 dependency pause without repeated movement/count/MT");
}
