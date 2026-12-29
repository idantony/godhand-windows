#include "game_enemy_md2_take.h"
typedef struct {gh_enemy_entry *entry;gh_game_effects *effects;unsigned pause,release,sequence,direct,lethal,death;} timed_fall_probe;
static gh_actor_motion_status timed_fall_release(void *context,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{
 timed_fall_probe *p=context;CHECK(actor->bytes==p->entry->object.view.bytes);
 if(p->pause){CHECK(kind==0&&mode==2);if(!p->release++){*pc=0x306200;return GH_ACTOR_MOTION_CALLEE;}}
 return r103_md2_release(p->effects,actor,kind,mode,pc);
}
static gh_actor_motion_status timed_fall_sound(void *context,const gh_motion_sound_request *cue,uint32_t *handle,uint32_t *pc)
{
 timed_fall_probe *p=context;CHECK(cue->model==&p->entry->initialize.model.model&&cue->actor->bytes==p->entry->object.view.bytes);
 if(cue->sequence_owner){
  /* The later 8E4 contact also plays both local cues before the fall. */
  const unsigned record=cue->sequence_record_index;
  CHECK((!cue->bank&&cue->program==0xb4&&!record)||
        (cue->bank==1&&((cue->program==6&&record==1)||
         (cue->program==0x2c&&!record)||(cue->program==0x11&&record==3))));
  p->sequence++;
 }
 else if(p->lethal&&cue->bank==1&&cue->program==(int16_t)(word(cue->actor->bytes+0x424)+8u)){p->death++;}
 else{CHECK(cue->actor==&p->entry->object.view&&cue->bank==1&&cue->program==(int16_t)word(cue->actor->bytes+0x424));p->direct++;}
 *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
/* Retained PL00 packet is a component input. Execute actual EMS stamp4
 * Take/stun/impact, the complete fall caller and original landing/handoff. */
static int check_r103_md2_timed_fall(gh_enemy_ems *owner,gh_game_init_state *init,const uint8_t *elf,size_t elf_size,gh_disc *disc)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,4,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
  !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 gh_actor_model *model=live.model;gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t *a=actor->view.bytes;
 const gh_actor_motion original=*m;const gh_actor_model old_model=*model;const gh_object_view resource=e->resource;
 const gh_game_mt random=init->random;const uint32_t old_score=word(e->b.save.bytes+0x1c),manager=word(init->enemies+0x514);
 const gh_game_camera old_camera=init->camera;gh_game_camera *active_camera=init->active_camera;
 uint8_t *saved=malloc(actor->view.size),*parts=malloc(model->part_count*0x220u),packet[0x64],heat[sizeof(init->heat)],raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(saved&&parts&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,a,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old_source=*source;
 size_t core_size,room_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*rd=load(disc,"st1/r103.dat",&room_size);gh_bundle room;
 CHECK(core&&rd&&!gh_bundle_open(rd,room_size,&room));
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 for(unsigned variant=0;variant<7;variant++)for(unsigned recover=0;recover<2;recover++){
  const unsigned hot=variant==1||variant==2;
  static const unsigned boundary[]={1,23,24,25};
  const unsigned incoming_hp=variant<3?148u:boundary[variant-3],lethal=incoming_hp<=24u;
  const unsigned hp=hot?100u:incoming_hp>24u?incoming_hp-24u:0u,sample_end=variant<3?11u:13u;
  if(lethal&&recover)continue;
  memcpy(a,saved,actor->view.size);*model=old_model;*m=original;e->resource=resource;
  for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
  memcpy(body->bytes,packet,sizeof(packet));memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint32_t){0x12000a},4);
  memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
  memset(raw+0x5fc,0,4);memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);
  memcpy(raw+0x5e8,&(uint32_t){29},4);memcpy(raw+0x15f4,&(uint32_t){hot?16:0},4);memcpy(player.view.alias_f0,(float[]){0,0,2},12);
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=(uint8_t)hot;init->random=random;memset(init->enemies+0x514,0,4);
  memcpy(e->b.save.bytes+0x1c,&(uint32_t){3048},4);memcpy(a+0x548,&(uint32_t){(incoming_hp<<16)|148u},4);memcpy(a+0x2f4,&(uint32_t){0x1500},4);
  memcpy(a+0x16d0,&(uint32_t){0x04200002},4);memcpy(a+0x16d4,&(uint32_t){0x08000400},4);
  memset(a+0x54c,0,4);memset(a+0x17a4,0,20);memset(a+0x17b4,0,4);memset(a+0x17ca,0,2);memset(a+0x17cc,0,4);
  memset(a+0x1734,0,4);memset(a+0x1740,0,4);memset(a+0x16e8,0,8);memset(a+0x5b4,0,8);memset(a+0x6e4,0,16);
  memset(a+0x6f0,0,4);memset(a+0x700,0,16);memset(a+0x730,0,4);memset(a+0x738,0,4);a[0x622]=a[0x17c3]=0;
  a[0x17b8]=a[0x17bb]=a[0x17bd]=1;a[0x17b9]=a[0x17ba]=a[0x17bc]=0;
  memset(actor->view.alias_f0,0,12);memset(a+0x104,0,4);memcpy(a+0x5a8,&(float){1},4);
  uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
  CHECK(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
  timed_fall_probe probe={.entry=e,.effects=effects,.lethal=lethal};m->b.effect=timed_fall_release;m->b.context=&probe;m->b.sound=timed_fall_sound;m->b.sound_context=&probe;
  const gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
   .work=e->b.work,.random=&init->random,.model=model,.atan_coeff=enemy->b.atan_coeff};
  gh_actor_motion_call bind={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,
   word(resource.bytes+0x8e4),word(resource.bytes+0x8e8),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  a[0x2f6]=1;memcpy(a+0x444,&(float){1},4);memcpy(a+0x3a8,&(float){1},4);int ended=0;
  for(unsigned sample=0;sample<=sample_end;sample++)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  CHECK(m->sequence_time==(float)sample_end&&(word(a+0x3ac)&0xffffu)==0x8900&&probe.sequence==(sample_end==13?3u:1u));
  uint8_t *incoming=malloc(actor->view.size);CHECK(incoming);memcpy(incoming,a,actor->view.size);const gh_actor_motion sampled=*m;
  uint8_t incoming_heat[sizeof(heat)];memcpy(incoming_heat,init->heat,sizeof(heat));const uint32_t incoming_score=word(e->b.save.bytes+0x1c);
  for(unsigned bad=0;bad<6;bad++){
   gh_title_player_view copied=player.view;if(!bad)m->original_call.release_previous=0;if(bad==1)m->original_call.candidate_offset++;
   if(bad==2)body->bytes[0x4c]++;if(bad==3)*source=&copied;if(bad==4)raw[0x5fc]=1;
   if(bad==5){init->heat[0x10]=1;memset(raw+0x15f4,0,4);}
   uint8_t input_heat[sizeof(heat)];memcpy(input_heat,init->heat,sizeof(heat));gh_enemy202_hit_call denied={0};
   CHECK(gh_enemy202_hit_0020a178(&denied,enemy,&player.view,3,&pc)&&!denied.phase&&!memcmp(incoming,a,actor->view.size)&&
    !memcmp(input_heat,init->heat,sizeof(heat))&&word(e->b.save.bytes+0x1c)==incoming_score&&!memcmp(&random,&init->random,sizeof(random)));
   *m=sampled;memcpy(init->heat,incoming_heat,sizeof(heat));memcpy(body->bytes+0x4c,&(uint32_t){12},4);*source=&player.view;
   memset(raw+0x5fc,0,4);memcpy(raw+0x15f4,&(uint32_t){hot?16:0},4);
  }
  if(lethal){
   /* Unimplemented timed26ECD0 crossing must fail before any debit. */
   memcpy(a+0x16e8,&(uint32_t){181},4);
   uint8_t *untouched=malloc(actor->view.size);CHECK(untouched);memcpy(untouched,a,actor->view.size);
   gh_enemy202_hit_call denied={0};
   CHECK(gh_enemy202_hit_0020a178(&denied,enemy,&player.view,3,&pc)&&pc==0x20a4e8&&!denied.phase&&
     !memcmp(untouched,a,actor->view.size)&&!memcmp(incoming_heat,init->heat,sizeof(heat))&&
     incoming_score==word(e->b.save.bytes+0x1c)&&!memcmp(&random,&init->random,sizeof(random)));
   free(untouched);memset(a+0x16e8,0,4);
   if(incoming_hp==1)memcpy(a+0x16e8,&(uint32_t){180},4); /* Exactly200 emits no cue. */
   if(incoming_hp==24){memcpy(a+0x16e8,&(uint32_t){181},4);memcpy(a+0x16ec,&(uint32_t){1},4);}
  }
  free(incoming);
  gh_enemy202_hit_call take={0};CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player.view,3,&pc)&&take.phase==5&&take.reacted&&
   word(a+0x2f4)==0x701u&&(word(a+0x548)>>16)==hp&&word(a+0x17ac)==incoming_hp&&word(a+0x17b4)==24&&
   gh_enemy_md2_heat_critical_post(model)&&!memcmp(&random,&init->random,sizeof(random)));
  if(lethal){
   const gh_actor_motion valid_motion=*m;const gh_object_view valid_resource=e->resource;
   uint8_t *committed=malloc(actor->view.size);CHECK(committed);memcpy(committed,a,actor->view.size);
   const gh_game_mt before_refusals=init->random;
   for(unsigned bad=0;bad<11;bad++){
    gh_title_player_view clone=player.view;
    if(bad==0)memset(a+0x17ac,0,4);
    if(bad==1)memcpy(a+0x17ac,&(uint32_t){25},4);
    if(bad==2)a[0x17b4]=23;
    if(bad==3)m->original_call.release_previous=0;
    if(bad==4)m->original_call.candidate_offset++;
    if(bad==5)e->resource.source.generation++;
    if(bad==6)body->bytes[0x4c]=11;
    if(bad==7)*source=&clone;
    if(bad==8)body->bytes[0x44]=11;
    if(bad==9)init->heat[0x10]=1;
    if(bad==10)a[0x54a]=1;
    gh_enemy202_hit_call invalid=take;invalid.phase=9;
    /* Impact receives the player separately. Stun reads only the
     * recorded source, so a cloned view needs an invalid PL00 identity. */
    CHECK(gh_enemy202_impact_00271810(&invalid,enemy,&player.view,&pc)&&invalid.phase==9);
    if(bad==7)clone.original_vtable214=0;
    CHECK(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
      !memcmp(&before_refusals,&init->random,sizeof(before_refusals)));
    memcpy(a,committed,actor->view.size);*m=valid_motion;e->resource=valid_resource;
    body->bytes[0x4c]=12;body->bytes[0x44]=10;*source=&player.view;init->heat[0x10]=0;
   }
   free(committed);
  }
  uint8_t after_heat[sizeof(heat)];memcpy(after_heat,init->heat,sizeof(heat));
  CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player.view,3,&pc)&&word(a+0x17ac)==incoming_hp&&
   !memcmp(after_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
  gh_game_mt expected=init->random;uint32_t draw;for(unsigned n=0;n<4;n++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc));take.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&take,enemy,&player.view,&pc)&&take.phase==10&&take.impact.heat_after_critical&&
   take.impact.bank==0x58&&take.impact.index==0x12&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(lethal){
   /* Real CORE01/121 PCM is accepted while 8E4 owns the critical.
    * Submission remains valid after ABC replaces that producer C1. */
   r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
   CHECK(!gh_se_voice_bind_external_adx(rig.voices,disc,&rig.control,elf,elf_size));
   linked_voice_environment environment={0};linked_voice_random draws={0};uint32_t voices[2]={0};
   for(unsigned cue=0;cue<2;cue++){
    const int program=cue?0x121:1;const gh_actor_motion active=*m;
    m->original_call.release_previous=0;
    CHECK(gh_se_voice_request_attached(rig.voices,&rig,voices+cue,model,-1,0,program,0,0,
      linked_voice_probe,&environment,linked_voice_draw,&draws,voices+cue)&&!voices[cue]);
    CHECK(!gh_se_voice_abort_attached_request(rig.voices,&rig,voices+cue));*m=active;
    gh_voice_status status=gh_se_voice_request_attached(rig.voices,&rig,voices+cue,model,-1,0,program,0,0,
      linked_voice_probe,&environment,linked_voice_draw,&draws,voices+cue);
    if(status)fprintf(stderr,"critical cue %d status %d pc%x post%d\n",program,status,gh_se_voice_frontier(rig.voices),gh_enemy_md2_heat_critical_post(model));
    CHECK(!status&&voices[cue]);
   }
   /* No transform/manager wait branch is asserted for this component. */
   const uint8_t old_manager53e=init->enemies[0x53e];init->enemies[0x53e]=0;
   for(unsigned sample=0;sample<=35;sample++){
    gh_enemy202_move fall={.stage=3,.player_aux_698_known=1,.impact_bindings=fx};
    CHECK(!gh_enemy202_move_bind_opacity(&fall,&opacity));
    CHECK(!gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size)&&fall.original_returned&&
      m->motion.offset==word(resource.bytes+0xabc)&&m->sequence_time==(float)sample&&
      !(word(a+0x548)>>16)&&word(a+0x17ac)==incoming_hp&&word(a+0x17b4)==24&&
      !memcmp(&expected,&init->random,sizeof(expected)));
    if(!sample){
     e->resource.source.generation++;CHECK(gh_se_voice_update(rig.voices));e->resource=resource;
     CHECK(!gh_se_voice_update(rig.voices));
     for(unsigned cue=0;cue<2;cue++){gh_se_voice_info info;CHECK(!gh_se_voice_query(rig.voices,voices[cue],&info)&&info.native_voice&&!info.pending);}
     CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig)&&!model->sound_borrowers&&!r103_md2_voice_close(&rig));
    }
   }
   CHECK(word(a+0x2f4)==0x0102u&&(word(a+0x3ac)&0xffffu)==0x218u&&word(a+0x5f0)==1&&
     probe.sequence==(sample_end==13?4u:2u)&&probe.direct==1); /* Zero HP skips the 2543C4 recovery draw. */
   unsigned death_samples=0;
   for(;death_samples<128&&word(a+0x2f4)!=0x202u;death_samples++){
    gh_enemy202_move death={.stage=8,.player_aux_698_known=1,.impact_bindings=fx};
    CHECK(!gh_enemy202_move_bind_opacity(&death,&opacity));
    CHECK(!gh_enemy202_move_00208be0(&death,enemy,&player.view,elf,elf_size)&&death.original_returned&&
      m->motion.offset==word(resource.bytes+0xb44)&&!(word(a+0x548)>>16)&&
      word(a+0x17ac)==incoming_hp&&word(a+0x17b4)==24&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   CHECK(word(a+0x2f4)==0x202u&&probe.death==1&&probe.sequence==5&&death_samples==61);
   init->enemies[0x53e]=old_manager53e;
  }else{
  for(unsigned sample=0;sample<=12;sample++){
   if(sample==12){if(variant==2)init->heat[0x10]=0;
    for(unsigned seed=0;seed<100;seed++){gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if((draw&1u)==recover)break;}}
   gh_enemy202_move fall={.stage=3,.player_aux_698_known=1,.impact_bindings=fx};CHECK(!gh_enemy202_move_bind_opacity(&fall,&opacity));
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size);
   if(status)fprintf(stderr,"timed fall hot%u sample%u status%u pc%08X phase%u stage%u\n",hot,sample,status,fall.frontier,fall.state1_phase,fall.stage);
   CHECK(!status&&fall.original_returned&&m->motion.offset==word(resource.bytes+0xabc)&&m->sequence_time==sample&&
    (word(a+0x548)>>16)==hp&&word(a+0x17ac)==incoming_hp&&word(a+0x17b4)==24);
  }
  CHECK((word(a+0x3ac)&0xffffu)==0x20c&&!word(a+0x5f0)&&word(a+0x2f4)==(recover?0x1401u:0x10701u)&&
   !memcmp(&expected,&init->random,sizeof(expected))&&probe.sequence==(sample_end==13?4u:2u)&&probe.direct==1);
  if(recover){
   const gh_actor_motion outgoing=*m;const uint32_t ledger=word(a+0x17ac);
   for(unsigned bad=0;bad<9;bad++){
    if(!bad)m->original_call.release_previous=0;if(bad==1)m->original_call.candidate_offset++;
    if(bad==2)m->b.borrowed_resource_handle=1;if(bad==3)e->resource.source.generation++;
    if(bad==4)m->sequence_time++;if(bad==5)a[0x17ac]++;if(bad==6)a[0x17b4]++;
    if(bad==7)a[0x17b8]=2;if(bad==8)memcpy(a+0x3ac,&(uint16_t){0x218},2);
    gh_enemy202_move denied={.stage=8,.player_aux_698_known=1,.impact_bindings=fx};
    CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     denied.frontier==0x24c0f0&&!denied.state1_phase&&!memcmp(&expected,&init->random,sizeof(expected)));
    *m=outgoing;e->resource=resource;memcpy(a+0x17ac,&ledger,4);memcpy(a+0x17b4,&(uint32_t){24},4);a[0x17b8]=1;memcpy(a+0x3ac,&(uint16_t){0x20c},2);
   }
   probe.pause=1;gh_enemy202_move flip={.stage=8,.player_aux_698_known=1,.impact_bindings=fx};
   CHECK(!gh_enemy202_move_bind_opacity(&flip,&opacity)&&!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(gh_enemy202_move_00208be0(&flip,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&
    flip.frontier==0x306200&&flip.substate67_motion.active&&!flip.substate67_motion.complete&&probe.release==1&&
    a[0x17c3]==(draw&1u)&&!memcmp(&expected,&init->random,sizeof(expected)));
   gh_actor_motion_call *pending_call=&flip.substate67_motion;const gh_actor_motion_call held=*pending_call;
   uint8_t *pending_raw=malloc(actor->view.size),pending_heat[sizeof(init->heat)];CHECK(pending_raw);
   memcpy(pending_heat,init->heat,sizeof(pending_heat));const uint32_t pending_score=word(e->b.save.bytes+0x1c);
   CHECK(gh_actor_motion_matches_pending_enemy_call(e,pending_call,m,0xb2c,0xb30,0,3,2u*a[0x17c3],1));
   for(unsigned bad=0;bad<15;bad++){
    if(!bad)pending_call->candidate_offset++;
    if(bad==1)pending_call->current=NULL;
    if(bad==2)pending_call->next.resource_bytes--;
    if(bad==3)pending_call->start_frame_bits=1;
    if(bad==4)pending_call->blend_frames++;
    if(bad==5)pending_call->flags^=2;
    if(bad==6)pending_call->release_previous=0;
    if(bad==7)pending_call->next.borrowed_resource_snapshot_known=1;
    if(bad==8)e->resource.source.generation++;
    if(bad==9)pending_call->complete=1;
    if(bad==10)pending_call->next.resource++;
    if(bad==11)m->b.borrowed_resource_handle=1;
    if(bad==12)m->original_call.complete=1;
    if(bad==13)pending_call->stage=4;
    if(bad==14)pending_call->next.ik_globals=NULL;
    uint8_t invalid_motion[sizeof(*m)],invalid_call[sizeof(*pending_call)];memcpy(pending_raw,a,actor->view.size);
    memcpy(invalid_motion,m,sizeof(invalid_motion));memcpy(invalid_call,pending_call,sizeof(invalid_call));
    CHECK(!gh_actor_motion_matches_pending_enemy_call(e,pending_call,m,0xb2c,0xb30,0,3,2u*a[0x17c3],1)&&
     gh_enemy202_move_00208be0(&flip,enemy,&player.view,elf,elf_size)&&flip.frontier==0x259a88&&
     probe.release==1&&!memcmp(&expected,&init->random,sizeof(expected))&&
     !memcmp(pending_raw,a,actor->view.size)&&!memcmp(pending_heat,init->heat,sizeof(pending_heat))&&
     word(e->b.save.bytes+0x1c)==pending_score&&!memcmp(invalid_motion,m,sizeof(invalid_motion))&&
     !memcmp(invalid_call,pending_call,sizeof(invalid_call)));
    *pending_call=held;e->resource=resource;m->b.borrowed_resource_handle=0;m->original_call.complete=0;
   }
   free(pending_raw);
   CHECK(gh_actor_motion_matches_pending_enemy_call(e,pending_call,m,0xb2c,0xb30,0,3,2u*a[0x17c3],1));
   CHECK(!gh_enemy202_move_00208be0(&flip,enemy,&player.view,elf,elf_size)&&flip.original_returned&&probe.release==2&&
    word(a+0x2f4)==0x11401u&&m->motion.offset==word(resource.bytes+0xb2c)&&m->blend_frames==3&&m->original_call.release_previous&&
    m->original_call.flags==2u*a[0x17c3]&&m->sequence_time==0&&!memcmp(&expected,&init->random,sizeof(expected)));
   gh_enemy202_move next={.stage=8,.player_aux_698_known=1,.impact_bindings=fx};CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity));
   CHECK(!gh_enemy202_move_00208be0(&next,enemy,&player.view,elf,elf_size)&&next.original_returned&&word(a+0x41c)==0x3ffffff6u&&
    (word(a+0x548)>>16)==hp&&word(a+0x17ac)==incoming_hp&&word(a+0x17b4)==24&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  }
  gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);
 }
 *source=old_source;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));init->random=random;
 memcpy(e->b.save.bytes+0x1c,&old_score,4);memcpy(init->enemies+0x514,&manager,4);init->active_camera=active_camera;init->camera=old_camera;
 memcpy(a,saved,actor->view.size);*model=old_model;*m=original;e->resource=resource;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 free(core);free(rd);free(parts);free(saved);
 puts("PASS actual R103 stamp4 timed8E4 lethal1/23/24 +25->1, CORE01/121 PCM,ABC->B44->0202; critical148->100/124 retained24,ABC12/20C landing0/1,Heat-ended48,B2C C1 release retry,one mirror draw,36 incoming and27 handoff guards");return 0;
}

/* The original selector publishes 58:20 from MD2 8E4 on its first sample. */
static int check_r103_md2_timed(gh_enemy_ems *owner,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_size,const gh_effect_create_bindings *effects,gh_disc *disc)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle=0;
 CHECK(!gh_enemy_manager_get_00290868(init,5,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=live.model;
 const gh_object_view resource=entry->resource;
 const gh_actor_model old_model=*model;const gh_game_mt saved_random=init->random;
 const gh_actor_motion original=*m;
 uint8_t *p=actor->view.bytes,*before=malloc(actor->view.size),*parts=malloc((size_t)model->part_count*0x220);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};uint8_t *score=entry->b.save.bytes+0x1c;const uint32_t old_score=word(score);
 CHECK(before&&parts&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(before,p,actor->view.size);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+0x220*i,model->parts[i].bytes,0x220);
 CHECK(model->motion_owner==m&&entry->initialize.model.occurrence==2&&gh_enemy_entry_model_has_registered_resource(model));
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(player.view.alias_f0,(float[]){0,0,2},12);
 memcpy(score,&(uint16_t){1631},2);memcpy(p+0x2f4,&(uint32_t){0x1500},4);p[0x17c3]=0;
 memcpy(p+0x548,&(uint32_t){0x00940094},4);memcpy(p+0x618,&(float){2},4);
 memcpy(p+0x5a8,&(float){1},4);memset(actor->view.alias_f0,0,12);memset(p+0x104,0,4);memset(p+0x760,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 /* At rank two this distance and seed select 8E4 after two draws. */
 gh_game_mt expected;uint32_t draw;
 gh_game_mt_seed_0030f2b0(&init->random,1);expected=init->random;
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u));
 gh_enemy202_move move={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x21a538,.impact_bindings=*effects};
 /* Stop at the camera between the real 0 -> 1 sample and its queued effects. */
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
  move.frontier==0x26ef60&&move.substate67_stage==8&&move.pending_ai_pc==0x21a538&&
  move.reaction_resource_offset==0x8e4&&word(p+0x2f4)==0x00011500u&&!p[0x17c3]&&
  word(p+0x430)==0x3f800000&&!p[0x436]&&!memcmp(&expected,&init->random,sizeof(expected)));
 const gh_actor_motion_invocation *issued=&m->original_call;
 CHECK(resource.file_extent>=0x344a40+0xac+12&&m->motion.offset==0x342840&&m->sequence_offset==0x344a40&&
  issued->complete&&issued->release_previous&&!issued->start_frame_bits&&!issued->flags&&issued->blend_frames==10&&
  issued->motion_offset==word(resource.bytes+0x8e4)&&issued->candidate_offset==word(resource.bytes+0x8e8));
 const uint8_t *seq=resource.bytes+m->sequence_offset,*record=seq+0xac;
 gh_title_player_view clone=actor->view;
 CHECK(word(seq+0x14)==0x000100ac&&seq[0x1c]==1&&!word(record)&&word(record+4)==0x58000000&&
  word(record+8)==0x0007ff20&&gh_effect_registered_md2_attack_record(model,&actor->view,0)==record&&
  !gh_effect_registered_md2_attack_record(model,&clone,0));
 CHECK((word(p+0x3ac)>>16)==1&&word(p+0x3b0)==0x2058&&!word(p+0x3b4)&&word(p+0x3b8)==0x7ff);
 gh_actor_motion bound=*m;
 uint8_t packet[14],mask[32];const uint8_t *slots=effects->storage.emitters+0x26000;
 memcpy(packet,p+0x3ae,sizeof(packet));memcpy(mask,slots,sizeof(mask));
 for(unsigned bad=0;bad<20;bad++){
  gh_enemy202_move probe=move;
  switch(bad){
   case 0:p[0x3ae]=2;break;
   case 1:p[0x3b0]++;break;
   case 2:p[0x3b1]=0x1e;break;
   case 3:p[0x3b4]=1;break;
   case 4:p[0x3b8]=0;break;
   case 5:p[0x3b9]^=0x80;break;
   case 6:probe.reaction_resource_offset=0x8d8;break;
   case 7:probe.runtime.motion=&bound;break;
   case 8:m->motion.offset++;break;
   case 9:m->sequence_offset=word(resource.bytes+0x8ec);m->original_call.candidate_offset=m->sequence_offset;break;
   case 10:m->original_call.release_previous=0;break;
   case 11:m->original_call.blend_frames--;break;
   case 12:m->original_call.flags=2;break;
   case 13:m->original_call.start_frame_bits=0x3f800000;break;
   case 14:m->original_call.candidate_offset++;break;
   case 15:m->b.borrowed_resource_handle=1;break;
   case 16:entry->resource.source.generation++;break;
   case 17:entry->initialize.model.occurrence=1;break;
   case 18:p[0x2f7]=1;break;
   case 19:p[0x17c3]=1;break;
  }
  const gh_actor_motion_status rejected=gh_enemy_sequence_effects_0014fb48(&probe);
  if(rejected!=GH_ACTOR_MOTION_UNSUPPORTED||probe.frontier!=0x14fb48)
   fprintf(stderr,"MD2 timed negative %u status%u pc%X\n",bad,rejected,probe.frontier);
  CHECK(rejected==GH_ACTOR_MOTION_UNSUPPORTED&&probe.frontier==0x14fb48&&!probe.death_effect_cursor&&
   !probe.death_effect_create.active&&!memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(p+0x3ae,packet,sizeof(packet));*m=bound;entry->resource=resource;
  entry->initialize.model.occurrence=2;p[0x2f7]=p[0x17c3]=0;
 }
 gh_enemy202_move skip=move;p[0x436]=1;
 CHECK(!gh_enemy_sequence_effects_0014fb48(&skip)&&skip.death_effect_cursor==1&&
  !skip.death_effect_create.active&&!memcmp(mask,slots,sizeof(mask)));
 p[0x436]=0;
 /* Suspend before allocation and revalidate the issued C1 on retry. */
 gh_effect_create_call *call=&move.death_effect_create;
 move.impact_bindings.work=NULL;
 CHECK(gh_enemy_sequence_effects_0014fb48(&move)&&move.frontier==0x306528&&call->active&&
  !call->complete&&!move.death_effect_cursor&&call->configuration_model==model&&call->request.actor==&actor->view&&
  call->request.bank==0x58&&call->request.index==0x20&&!call->request.mode&&call->request.selector==-1);
 move.impact_bindings.work=effects->work;m->original_call.release_previous=0;
 CHECK(gh_enemy_sequence_effects_0014fb48(&move)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x14fb48&&
  !move.death_effect_cursor&&!memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_effect_create_bindings factory=*effects;factory.model=model;
 CHECK(gh_game_effect_create_00306528(call,&factory)==GH_EFFECT_UNSUPPORTED&&call->frontier==0x303a30&&
  !call->complete&&!memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
 m->original_call.release_previous=1;
 call->request.mode=1;
 CHECK(gh_game_effect_create_00306528(call,&factory)==GH_EFFECT_UNSUPPORTED&&call->frontier==0x303a30&&
  !call->complete&&!memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
 call->request.mode=0;
 const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
 const gh_actor_motion_status resumed=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
 if(resumed)fprintf(stderr,"MD2 timed resume status%u pc%X stage%u row%u count%u cursor%u\n",
  resumed,move.frontier,call->stage,call->row,call->count,move.death_effect_cursor);
 CHECK(!resumed&&move.original_returned&&move.death_effect_cursor==1&&call->complete&&call->count==4&&call->row==4);
 init->active_camera=active;init->camera=identity;
 gh_effect_view est;CHECK(!gh_effect_est_at_00306030(effects->storage.effects,0x58,0x20,&est)&&
  word(est.bytes+4)==4&&est.size>=16+4*0x2f0);
 unsigned created=0;
 for(unsigned slot=0;slot<256;slot++){
  const uint32_t bit=0x80000000u>>(slot&31),offset=4*(slot>>5);
  if(!((word(mask+offset)^word(slots+offset))&bit))continue;
  gh_effect_emitter_view v;
  CHECK(created<4&&!gh_effect_create_emitter_at(effects->storage.effects,slot,&v)&&v.initialized&&
   v.model==model&&v.actor==&actor->view&&v.part==model->parts+(created<2?16:10)&&
   v.record.bytes==est.bytes+16+created*0x2f0&&v.record.bytes[0x133]==(created&1?0x12:9)&&
   word(v.payload+0x18c)==0x00200058u&&gh_effect_em00_attack_emitter_is_bound(&v));
  created++;
 }
 memcpy(mask,slots,sizeof(mask));
 CHECK(created==4&&!gh_enemy_sequence_effects_0014fb48(&move)&&move.death_effect_cursor==1&&
  !memcmp(mask,slots,sizeof(mask))&&!memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(!check_r103_md2_strike_voice(enemy,disc,0x8e4,1)&&!memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(!check_r103_md2_timed_fall(owner,init,elf,elf_size,disc));
 *model=old_model;*m=original;memcpy(p,before,actor->view.size);
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+0x220*i,0x220);
 memcpy(score,&old_score,4);init->random=saved_random;free(before);free(parts);
 puts("PASS R103 MD2 stamp5 real 8E4 C1 frame-zero 58:20, four EST rows, 2 MT, loop skip, 20 dispatch rejects and two factory retry rejects");
 return 0;
}
