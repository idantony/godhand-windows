/* Actual typed factory inputs; matrix ranks are component inputs only. */
#include "transform_factory_fixture.h"
static uint32_t th_word(const void *p){uint32_t v;memcpy(&v,p,4);return v;}
static void th_put(void *p,uint32_t v){memcpy(p,&v,4);}
static void registered_transform_hp_hook(gh_enemy_devil_entry *call,
 gh_enemy_entry_tail *tail,void *opaque)
{
 gh_enemy_entry *entry=&call->entry;
 gh_enemy_entry *parent=(gh_enemy_entry *)call->parent;
 gh_enemy_entry_bindings b=entry->b;
 gh_game_cockpit *cockpit=opaque;
 const uint8_t old_bonus=((uint8_t *)b.work)[0x5b1];
 const uint8_t old_difficulty=b.save.bytes[0x1f];
 const uint32_t old_save_flags=th_word(b.save.bytes+0x14);
 C(gh_enemy_devil_continue_002022d0(tail,call,cockpit)==GH_ACTOR_MODEL_UNSUPPORTED&&
   tail->stage==3&&tail->frontier==0x202b88);
 const uint16_t expected[]={330,370,420,460,500,540,580,620};
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 unsigned cases=0;
  uint8_t *actor=entry->object.view.bytes;
  const gh_game_mt random=b.init->random;
  for(unsigned mode=0;mode<4;++mode){
   C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
   for(unsigned rank=0;rank<=9;++rank)for(unsigned difficulty=0;difficulty<3;++difficulty)
   for(unsigned bypass=0;bypass<2;++bypass)for(unsigned bonus=0;bonus<2;++bonus){
    actor[0x186b]=(uint8_t)rank;
    actor[0x17c1]=0;actor[0x622]=0x7f;
    b.save.bytes[0x1f]=(uint8_t)difficulty;
    th_put(b.save.bytes+0x14,bypass?0x04000000:0);
    ((uint8_t *)b.work)[0x5b1]=(uint8_t)bonus;
    unsigned hp=rank>=1&&rank<=8?expected[rank-1]:330;
    if(!bypass&&!difficulty)hp=(unsigned)(((uint64_t)hp*UINT64_C(13421773))>>24);
    else if(!bypass&&difficulty==2)hp+=20;
    const uint32_t timer=0x41234567;th_put(actor+0x54c,timer);
    gh_enemy_hp state={0};
    if(!bypass&&!difficulty){
     C(gh_enemy_hp_initialize_00202b88(&state,tail,GH_EM_NUMERIC_EXACT)==
       GH_ACTOR_MODEL_UNSUPPORTED&&state.frontier==0x20367c&&!state.stage);
    }
    C(gh_enemy_hp_initialize_00202b88(&state,tail,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)==
      GH_ACTOR_MODEL_UNSUPPORTED&&state.stage==1&&state.frontier==0x2036b0&&state.hp==hp);
    uint16_t current,maximum;memcpy(&current,actor+0x548,2);memcpy(&maximum,actor+0x54a,2);
    C(current==hp&&maximum==hp&&actor[0x17c1]==1&&actor[0x622]==1&&
      th_word(actor+0x54c)==timer&&!memcmp(&random,&b.init->random,sizeof(random))&&
      fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
    /* Completed HP does not re-read later rank/difficulty/parent or reset HP. */
    parent->published=0;actor[0x186b]=0xff;actor[0x17c1]=0x5a;actor[0x622]=0x6b;
    b.save.bytes[0x1f]=0xff;th_put(actor+0x548,0x12345678);
    C(gh_enemy_hp_initialize_00202b88(&state,tail,GH_EM_NUMERIC_EXACT)==
      GH_ACTOR_MODEL_UNSUPPORTED&&state.hp==hp&&th_word(actor+0x548)==0x12345678&&
      actor[0x17c1]==0x5a&&actor[0x622]==0x6b&&!memcmp(&random,&b.init->random,sizeof(random)));
    parent->published=1;
    gh_enemy_entry_tail other_tail=*tail;
    C(gh_enemy_hp_initialize_00202b88(&state,&other_tail,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MODEL_BUSY);
    ++cases;
   }
  }
  C(!fesetround(FE_TONEAREST)&&!feclearexcept(FE_ALL_EXCEPT));
  actor[0x186b]=1;b.save.bytes[0x1f]=1;th_put(b.save.bytes+0x14,0);
  gh_enemy_hp completed={0};
  C(gh_enemy_hp_initialize_00202b88(&completed,tail,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MODEL_UNSUPPORTED&&completed.hp==330);
  const gh_object_source_witness source=entry->resource.source;
  const gh_enemy_devil_entry *owner=entry->transform_owner;
  const gh_model_view script=entry->initialize.model.model.script;
  gh_actor_model *identity=entry->initialize.model.model.native_identity;
  const size_t extent=entry->resource.file_extent;
  for(unsigned bad=0;bad<7;++bad){
   if(bad==0)entry->transform_owner=NULL;
   if(bad==1)entry->resource.source.generation++;
   if(bad==2)entry->initialize.model.model.script.bytes++;
   if(bad==3)entry->initialize.model.model.native_identity=NULL;
   if(bad==4)entry->resource.file_extent=0;
   if(bad==5)parent->published=0;
   if(bad==6)entry->published=0;
   gh_enemy_hp denied={0};
   const gh_actor_model_status rejected=gh_enemy_hp_initialize_00202b88(&denied,tail,GH_EM_NUMERIC_EXACT);
   if(rejected!=GH_ACTOR_MODEL_ARGUMENT||denied.stage)
    fprintf(stderr,"TRANSFORM_HP negative%u flags%08X status%u stage%u frontier%08X\n",
      bad,entry->request.flags,rejected,denied.stage,denied.frontier);
   C(rejected==GH_ACTOR_MODEL_ARGUMENT&&!denied.stage);
   entry->transform_owner=owner;entry->resource.source=source;
   entry->initialize.model.model.script=script;entry->initialize.model.model.native_identity=identity;
   entry->resource.file_extent=extent;parent->published=1;entry->published=1;
  }
  C(gh_enemy_hp_initialize_00202b88(&completed,tail,(gh_em_numeric_policy)99)==GH_ACTOR_MODEL_ARGUMENT);
  entry->initialize.model.model.native_identity=NULL;
  C(gh_enemy_hp_initialize_00202b88(&completed,tail,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MODEL_ARGUMENT);
  entry->initialize.model.model.native_identity=identity;
  entry->resource.file_extent--;
  C(gh_enemy_hp_initialize_00202b88(&completed,tail,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MODEL_ARGUMENT);
  entry->resource.file_extent=extent;
  entry->resource.source.generation++;
  C(gh_enemy_hp_initialize_00202b88(&completed,tail,GH_EM_NUMERIC_EXACT)==GH_ACTOR_MODEL_ARGUMENT);
  entry->resource.source=source;

  /* Actual parent unlink/recreation changes its handle while the child's
   * owned MD0/source and the completed HP invocation remain valid. */
  const gh_enemy_request parent_request=parent->request;
  const gh_enemy_entry_bindings parent_bindings=parent->b;
  const uint32_t parent_handle=parent->handle;
  C(!gh_enemy_entry_abort_prefix(parent)&&!gh_enemy_entry_is_registered_transform(entry)&&
    gh_enemy_entry_has_registered_transform_resource(entry));
  C(gh_enemy_hp_initialize_00202b88(&completed,tail,GH_EM_NUMERIC_EXACT)==
    GH_ACTOR_MODEL_UNSUPPORTED&&completed.hp==330);
  int original;
  C(gh_enemy_entry_002905d0(parent,&parent_bindings,&parent_request,0,0,&original)==
    GH_ACTOR_MODEL_UNSUPPORTED&&parent->handle!=parent_handle&&
    !gh_enemy_entry_is_registered_transform(entry)&&gh_enemy_entry_has_registered_transform_resource(entry));
  C(gh_enemy_hp_initialize_00202b88(&completed,tail,GH_EM_NUMERIC_EXACT)==
    GH_ACTOR_MODEL_UNSUPPORTED&&completed.hp==330);

 C(!memcmp(&random,&b.init->random,sizeof(random))&&!gh_enemy_entry_tail_abort(tail));
 ((uint8_t *)b.work)[0x5b1]=old_bonus;b.save.bytes[0x1f]=old_difficulty;
 th_put(b.save.bytes+0x14,old_save_flags);
 printf("PASS typed own220 HP flags%08X %u rank/difficulty/bypass/bonus/FEnv components, owner rejects and completed resume, zero MT; stops2036B0\n",entry->request.flags,cases);
}
static void verify_registered_transform_hp(gh_disc *disc,
 const gh_enemy_entry_bindings *input,gh_game_cockpit *cockpit)
{
 (void)&check_transform_factory;
 check_transform_factory_with_hook(disc,input,registered_transform_hp_hook,cockpit);
}
