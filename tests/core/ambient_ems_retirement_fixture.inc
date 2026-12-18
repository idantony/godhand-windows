/* A genuine EMS actor is destroyed by the enclosing MODE3 fixture. */
static unsigned ambient_retirement_slots[2];
static uint32_t ambient_retirement_serials[2];
static uint32_t ambient_retirement_clock(void *context){(void)context;return 0;}
static void ambient_ems_retirement_frame(gh_game_effects *effects,
 gh_effect_release_bindings *storage,gh_boot_work *work,gh_game_init_state *init,
 const void *elf,size_t elf_bytes)
{
 C(storage->effects==effects);
 gh_effects_frame_globals globals={0};gh_game_scene_aux profile={0};
 gh_camera_envelope envelope={0};uint32_t pc=0;
 C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc));
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));
 gh_effects_frame_bindings b={.storage=*storage,.work=work,.init=init,
  .globals=&globals,.profile=&profile,.clock=ambient_retirement_clock,
  .atan_coeff=envelope.atan_coeff,
  .policy=GH_STATIC_BINARY32_REFERENCE};
 gh_game_effects_frame frame={0};
 gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&b);
 if(status)fprintf(stderr,"ambient EMS frame status%u pc%08X emitter%u\n",status,frame.frontier,frame.emitter_index);
 C(!status);
}
static void ambient_ems_retirement_begin(gh_game_effects *effects,
 gh_effect_release_bindings *storage,gh_enemy_actor *enemy,const void *elf,size_t elf_bytes,int pause_only)
{
 C(gh_effect_enemy_ambient_member(&enemy->entry.initialize.model.model,&enemy->entry.object.view)==0xb);
 gh_effect_create_call call={0};
 const gh_effect_create_request request={.bank=0x58,.index=0xb,
  .actor=&enemy->entry.object.view,.mode=4,.selector=-1};
 gh_effect_create_bindings b={.storage=*storage,.work=enemy->entry.b.work,
  .model=&enemy->entry.initialize.model.model,.random=&enemy->entry.b.init->random};
 C(!gh_effect_create_begin(&call,&request));
 call.configuration_nested_scale=word(request.actor->bytes+0x114);
 C(!gh_game_effect_create_00306528(&call,&b)&&call.complete&&call.row==2);
 unsigned count=0;
 for(unsigned i=0;i<256;++i){gh_effect_emitter_view v;
  if(gh_effect_create_emitter_at(effects,i,&v)||v.actor!=request.actor)continue;
  C(count<2&&!v.cleanup_only&&gh_effect_enemy_light_emitter_is_bound(effects,&v));
  ambient_retirement_slots[count]=i;ambient_retirement_serials[count++]=v.serial;
 }
 C(count==2);
 storage->actor_match=gh_effect_create_actor_match;storage->context=effects;
 /* Original emitter Move observes the already-marked real actor and
  * requests its own stop; no synthetic final-destroy mask is injected. */
 C(word(request.actor->bytes+0x250)&0x80000000u);
 const gh_game_mt random=enemy->entry.b.init->random;
 ambient_ems_retirement_frame(effects,storage,enemy->entry.b.work,enemy->entry.b.init,elf,elf_bytes);
 if(!pause_only)ambient_ems_retirement_frame(effects,storage,enemy->entry.b.work,enemy->entry.b.init,elf,elf_bytes);
 for(unsigned j=0;j<2;++j){const unsigned i=ambient_retirement_slots[j];
  const uint32_t mask=UINT32_C(0x80000000)>>(i&31);
  C(word(storage->emitters+0x26020+(i>>5)*4)&mask);
  C(!!(word(storage->emitters+0x26040+(i>>5)*4)&mask)==!pause_only);
 }
 C(!memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
}
static void ambient_ems_retirement_finish(gh_game_effects *effects,
 gh_effect_release_bindings *storage,gh_boot_work *work,gh_game_init_state *init,
 const void *elf,size_t elf_bytes,int paused_at_release)
{
 const gh_game_mt random=init->random;
 for(unsigned j=0;j<2;++j){gh_effect_emitter_view v;const unsigned i=ambient_retirement_slots[j];
  gh_effect_status status=gh_effect_create_emitter_at(effects,i,&v);
  fprintf(stderr,"ambient EMS backing freed view slot%u status%u\n",i,status);
  C(!status&&v.cleanup_only&&v.serial==ambient_retirement_serials[j]&&!v.actor&&!v.selector&&!v.model&&!v.part);
  const unsigned off=(i>>5)*4;const uint32_t mask=UINT32_C(0x80000000)>>(i&31);
  const uint32_t final=word(storage->emitters+0x26040+off);
  const uint32_t pause=word(storage->emitters+0x26020+off);
  if(paused_at_release)put(storage->emitters+0x26020+off,pause&~mask);
  put(storage->emitters+0x26040+off,final&~mask);
  gh_effect_emitter_view invalid;
  C(gh_effect_create_emitter_at(effects,i,&invalid)==GH_EFFECT_UNSUPPORTED);
  put(storage->emitters+0x26040+off,final);
  put(storage->emitters+0x26020+off,pause);
  float matrix[16];uint32_t pc=0;
  C(gh_effect_node_world_matrix_native(effects,1,i,v.serial,matrix,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_EFFECT_UNSUPPORTED);
 }
 ambient_ems_retirement_frame(effects,storage,work,init,elf,elf_bytes);
 for(unsigned j=0;j<2;++j){const unsigned i=ambient_retirement_slots[j];gh_effect_emitter_view v;
  C(!(word(storage->emitters+0x26000+(i>>5)*4)&(UINT32_C(0x80000000)>>(i&31)))&&
    gh_effect_create_emitter_at(effects,i,&v)==GH_EFFECT_UNSUPPORTED);
 }
 C(!memcmp(&random,&init->random,sizeof(random)));
 puts("PASS ambient genuine EMS unlink/MODE3/model+actor+registry release followed by original final emitter destroy; no part consumption or MT after free");
}
