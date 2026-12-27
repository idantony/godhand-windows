#include "registered_stun_offer_cases.inc"
/* Real EM04 twins, 24DD10 front choice through 26F120 and 270C78. */
typedef struct {
 gh_enemy_entry *entry;
 unsigned cues;
} r103_stun_audio;

static gh_actor_motion_status r103_stun_cue(void *context,const gh_motion_sound_request *request,
 uint32_t *voice,uint32_t *pc)
{
 r103_stun_audio *audio=context;
 const unsigned i=audio->cues;
 CHECK(request->model==&audio->entry->initialize.model.model&&i<4&&
       request->bank==(!i)&&request->program==(!i?(int16_t)word(audio->entry->object.view.bytes+0x424):i==1?0x8c:0xaa));
 if(i<2)CHECK(request->actor==&audio->entry->object.view&&!request->sequence_owner);
 else CHECK(request->actor==&request->model->root&&request->sequence_owner==request->model->motion_owner);
 *voice=++audio->cues;*pc=0;return GH_ACTOR_MOTION_OK;
}

static uint32_t boss_stun_clock(void *context)
{
 return (*(uint32_t *)context)++;
}

/* R103 CORE 0:4 trail at frame 7. 2FD610's lookahead reaches 40490E78
 * on X and Z: cosine BF800001, signed VSQRT magnitude 3A000000. */
static int check_stun_trail_wave(gh_game_effects *effects,unsigned slot,const gh_effect_esp_view *v)
{
 uint8_t saved[0x400],sample[0x400],*p=v->payload;
 CHECK(v->payload_size==sizeof(saved)&&word(p+0x23a)==0x40000&&gh_effect_esp_trail_is_bound(effects,v));
 memcpy(saved,p,sizeof(saved));
 memcpy(p+0x22e,(uint16_t[]){7,6},4);
 memcpy(p+0x260,(uint32_t[]){0x40290e78,0x3f921cef,0x40290e78,0x3f87ae14,0x3c23d70a},20);
 memcpy(sample,p,sizeof(sample));
 const int modes[]={FE_TONEAREST,FE_TOWARDZERO,FE_DOWNWARD,FE_UPWARD};
 const int rounding=fegetround();
 for(unsigned i=0;i<4;i++){
  uint32_t pc=0;
  CHECK(!fesetround(modes[i]));
  CHECK(!gh_esp14_position_move_002fd610(effects,slot,v,1,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
        !pc&&fegetround()==modes[i]&&word(p+0x260)==0x40390e78&&word(p+0x26c)==0x3f88f5c2&&
        word(p+0x280)==0xbd588010&&word(p+0x288)==0xbc0dd720);
  memcpy(p,sample,sizeof(sample));
  /* Original1F7EF0 evaluates beyond pi. This one-ULP case has an
   * exact binary32 polynomial result, independently of caller rounding. */
  float outside, sv = 9, cv = 9, only_cos = 9;
  memcpy(&outside, &(uint32_t){0x40490fdc}, 4);
  CHECK(!gh_id_sincos_reference(outside, &sv, &cv) && !gh_id_cos_reference_001f7fb8(outside, &only_cos) &&
        fegetround() == modes[i]);
  uint32_t sb, cb, ob;
  memcpy(&sb, &sv, 4);
  memcpy(&cb, &cv, 4);
  memcpy(&ob, &only_cos, 4);
  CHECK(sb == 0 && cb == 0xbf800000u && ob == cb);
  /* Finite polynomial overflow and NaN remain unsupported; neither
   * may partially commit the X or Z wave before the failure. */
  const uint32_t bad = i & 1 ? 0x7fc00000 : 0x7f7fffff;
  memcpy(p+0x260+(i>>1)*8,&bad,4);
  uint8_t rejected[0x400];memcpy(rejected,p,sizeof(rejected));
  CHECK(gh_esp14_position_move_002fd610(effects,slot,v,1,1,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_EFFECT_UNSUPPORTED&&
        pc==(i<2?0x1f7ef0u:0x1f7fb8u)&&fegetround()==modes[i]&&!memcmp(rejected,p,sizeof(rejected)));
  memcpy(p,sample,sizeof(sample));
 }
 CHECK(!fesetround(rounding));memcpy(p,saved,sizeof(saved));
 return 0;
}

static int check_boss_stun(gh_enemy_ems *owner,gh_game_init_state *init,const uint8_t *elf,
 size_t elf_size,const uint8_t *core,size_t core_size,const gh_bundle *room,unsigned stamp,unsigned odd,unsigned mirror)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
       !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion old=*m;
 const gh_actor_model model=*live.model;const gh_object_view resource=entry->resource;
 CHECK(word(actor->view.bytes+0x564)==0x214+stamp&&gh_enemy_entry_model_has_registered_resource(live.model));
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 gh_title_player_view *last=init->hitarea_native->last_hit_actors[body->index];
 const size_t n=actor->view.size;uint8_t *p=actor->view.bytes,*saved=malloc(n),*bound=malloc(n);
 uint8_t *parts=malloc((size_t)model.part_count*0x220);CHECK(saved&&bound&&parts);
 memcpy(saved,p,n);const gh_game_mt random=init->random;
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+i*0x220,model.parts[i].bytes,0x220);
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));init->heat[0x10]=0;
 const uint32_t score=word(entry->b.save.bytes+0x1c);memset(entry->b.save.bytes+0x1c,0,2);
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(player.view.alias_f0,(float[]){0,0,2},12);
 const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 r103_stun_audio audio={.entry=entry};m->b.sound=r103_stun_cue;m->b.sound_context=&audio;
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *provider=calloc(1,sizeof(*provider));
 CHECK(esp&&emit&&provider&&!gh_game_effects_initialize_00305a68(provider,esp,0x100180,emit,0x26060,core,core_size,room));
 const gh_effect_create_bindings effects={.storage={provider,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,provider},
   .work=entry->b.work,.random=&init->random,.model=live.model,.atan_coeff=enemy->b.atan_coeff};
 m->b.effect=r103_md2_release;m->b.context=provider;
 memcpy(p+0x2f4,&(uint32_t){0x0101},4);p[0x17c3]=(uint8_t)mirror;
 memset(actor->view.alias_f0,0,12);memset(p+0x104,0,4);
 memcpy(p+0x548,&(uint32_t){409u<<16|621},4);memcpy(p+0x5a8,&(float){1},4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
 memcpy(p+0x17b4,&(uint32_t){12},4);memset(p+0x17cc,0,4);
 memcpy(p+0x5b4,&(uint32_t){200},4);memcpy(p+0x568,&(uint16_t){1},2);
 init->hitarea_native->last_hit_actors[body->index]=&player.view;
 unsigned seed;uint32_t draw,delay,short_wait;gh_game_mt expected;
 for(seed=1;seed<128;seed++){
  gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&delay)&&
        !gh_game_mt_next_0030f348(&expected,&short_wait));
  if((draw&1u)==odd&&short_wait%3u==0)break;
 }
 CHECK(seed<128);
 unsigned row=odd?0x1248:0x1250;
 CHECK(entry->initialize.model.occurrence==3+stamp&&word(resource.bytes+row)==(odd?0x45abc0:0x45cf80)&&
       word(resource.bytes+row+4)==(odd?0x45cf00:0x45ecc0));
 /* Isolate the reaction before 2714E8. No spring pivot is provided, so
  * each invocation must stop there after both root services and opacity. */
 for(unsigned tick=0;tick<15;tick++){
  if(tick==1){
   const gh_actor_motion front=*m;memcpy(bound,p,n);
   for(unsigned bad=0;bad<12;bad++){
    gh_enemy202_move probe={.stage=8,.player_aux_698_known=1};
    switch(bad){
     case 0:m->original_call.release_previous=0;break;
     case 1:m->original_call.blend_frames=3;break;
     case 2:m->original_call.candidate_offset+=4;break;
     case 3:entry->resource.source.generation++;break;
     case 4:entry->initialize.model.occurrence=4-stamp;break;
     case 5:p[0x17c3]^=1;break;
     case 6:p[0x568]=1;break;
     case 7:p[0x2f7]=1;break;
     case 8:m->b.borrowed_resource_snapshot_known=1;break;
     case 9:m->original_call.motion_offset=m->motion.offset=word(resource.bytes+0x1238);break;
     case 10:m->original_call.flags=m->flags=(uint16_t)(mirror?0:2);break;
     case 11:m->original_call.start_frame_bits=m->start_frame_bits=0x3f800000;break;
    }
    gh_actor_motion_status result=gh_enemy202_move_00208be0(&probe,enemy,&player.view,elf,elf_size);
    if(probe.frontier!=0x24da80)fprintf(stderr,"BOSS bad%u pc%08X\n",bad,probe.frontier);
    CHECK(result==GH_ACTOR_MOTION_UNSUPPORTED&&probe.frontier==0x24da80&&audio.cues==2&&
        !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x430)==word(bound+0x430)&&
        word(p+0x5f0)==word(bound+0x5f0)&&word(p+0x5f4)==word(bound+0x5f4)&&word(p+0x600)==word(bound+0x600));
    memcpy(p,bound,n);*m=front;entry->resource=resource;entry->initialize.model.occurrence=3+stamp;
   }
   /* At zero wait 24E498 must skip the counter draw even when close. */
   if(odd){memset(p+0x5f4,0,4);memset(p+0x1740,0,4);p[0x17bb]=1;memset(p+0x618,0,4);}
  }
  gh_enemy202_move move={.stage=8,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,&effects));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
  if(move.frontier!=0x2714e8)fprintf(stderr,"BOSS stamp%u tick%u result%u pc%08X phase%u state%X\n",
    stamp,tick,status,move.frontier,move.state1_phase,word(p+0x2f4));
  CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&move.state1_phase==18&&
     move.pending_ai_pc==0x24da80&&word(p+0x2f4)==(tick==14?0x0f01u:0x00010101u)&&
     word(p+0x17cc)==0x43160000u&&!word(p+0x5b4)&&!p[0x621]&&!(word(p+0x568)&0xffffu)&&
     word(p+0x5f4)==(tick&&odd?0u:delay%45+59-tick)&&!memcmp(p+0x600,&(float){14-tick},4)&&
     word(p+0x604)==(tick?0u:0x3f800000u)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(m->original_call.complete&&m->original_call.release_previous&&m->motion.offset==word(resource.bytes+row)&&
     m->sequence_offset==word(resource.bytes+row+4)&&m->flags==2*mirror&&!m->start_frame_bits&&m->blend_frames==2);
  if(tick==14){
   gh_effect_create_call probe={0};gh_title_player_view copy=entry->object.view;
   CHECK(gh_effect_create_registered_boss_stun_part4_00306900(&probe,&copy,live.model)==GH_EFFECT_UNSUPPORTED&&!probe.active);
   for(unsigned bad=0;bad<7;bad++){
    gh_effect_create_call denied={0};
    CHECK(!gh_effect_create_registered_boss_stun_part4_00306900(&denied,&entry->object.view,live.model));
    switch(bad){
     case 0:entry->resource.source.generation++;break;
     case 1:denied.request.mode=2;break;
     case 2:denied.request.bank=1;break;
     case 3:denied.request.index=3;break;
     case 4:denied.request.selector=0;break;
     case 5:denied.configuration_model=NULL;break;
     case 6:denied.request.actor=&copy;break;
    }
    CHECK(gh_game_effect_create_00306528(&denied,&effects)==GH_EFFECT_UNSUPPORTED&&
          denied.frontier==0x303a30&&!denied.stage&&!word(emit+0x26000)&&!memcmp(&expected,&init->random,sizeof(expected)));
    entry->resource=resource;
   }
   gh_cloth_templates templates={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
   CHECK(!gh_cloth_templates_from_elf(&templates,elf,elf_size)&&!gh_cloth_templates_initialize_00100fb8(&templates,1,0xffff)&&
         !gh_cloth_runtime_from_elf(&globals,elf,elf_size)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&
         !gh_player_shared_vector_from_elf(&pivot,elf,elf_size));
   gh_cloth_step_bindings cloth={.templates=&templates,.globals=&globals,.random=&init->random,
    .actors=enemy->b.actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
   CHECK(enemy->tail.spring_records.pointer&&!gh_enemy204_move_bind_springs(&move,&cloth,&pivot));
   uint8_t springs[0x1b80];memcpy(springs,enemy->tail.spring_records.pointer,sizeof(springs));
   status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
   CHECK(!status&&move.original_returned);
   CHECK(!registered_stun_offer_cases(enemy,&player,elf,elf_size,1));
   CHECK(move.stun_effect_create.complete&&move.stun_effect_create.count==2&&(word(p+0x16d0)&0x80u));
   memcpy(enemy->tail.spring_records.pointer,springs,sizeof(springs));
   const gh_game_mt created=init->random;
   CHECK(!gh_game_effect_create_00306528(&move.stun_effect_create,&effects)&&!memcmp(&created,&init->random,sizeof(created)));
   unsigned serial[2];
   for(unsigned i=0;i<2;i++){
    gh_effect_emitter_view view;
    CHECK(!gh_effect_create_emitter_at(provider,i,&view)&&view.initialized&&view.actor==&entry->object.view&&
       view.part==live.model->parts+4&&word(view.payload+0x18c)==0x40000&&word(view.payload+0x110)==3&&
       gh_effect_player_attachment_emitter_is_bound(&view));
    serial[i]=view.serial;
    entry->resource.source.generation++;
    CHECK(!gh_effect_player_attachment_emitter_is_bound(&view));entry->resource=resource;
   }
   gh_effects_frame_globals frame_globals={0};gh_game_scene_aux profile={0};gh_game_effects_frame frame={0};
   CHECK(!gh_effect_create_bind_trail_pools(provider,entry->b.pools)&&!gh_effects_frame_globals_from_elf(&frame_globals,elf,elf_size));
   uint32_t clock=0;
   const gh_effects_frame_bindings update={.storage=effects.storage,.work=effects.work,.init=init,.current_player=&player.view,
     .globals=&frame_globals,.profile=&profile,.clock=boss_stun_clock,.clock_context=&clock,.atan_coeff=enemy->b.atan_coeff,
     .policy=GH_STATIC_BINARY32_REFERENCE,.actors=enemy->b.actors};
   unsigned children=0,checked_trail=0;
   for(unsigned age=0;age<12;age++){
    gh_effect_status result=gh_game_effects_frame_update_0030f228(&frame,&update);
    if(result)fprintf(stderr,"BOSS EST age%u pc%08X status%u\\n",age,frame.frontier,result);
    CHECK(!result);
    for(unsigned i=0;i<1024;i++){
     gh_effect_esp_view child;
     if(!gh_effect_create_esp_at(provider,i,&child)){
      CHECK(child.actor==&entry->object.view&&gh_effect_player_attachment_esp_is_bound(provider,&child));children++;
      if(child.type==9&&!checked_trail){
       CHECK(!check_stun_trail_wave(provider,i,&child));checked_trail=1;
      }
     }
    }
   }
   CHECK(children&&checked_trail);
   /* Enter through the actual 270C78 choice. Stage 8 follows the timer
    * sweep, so supply the expiry boundary at step 2. Run all 15 recovery
    * samples and let 268508 release the emitters at the transition. */
   CHECK(word(resource.bytes+0x5f0)==0x2a4740&&word(resource.bytes+0x5f4)==0x2a6880&&
         word(resource.bytes+0x10a8)==0x413a80&&word(resource.bytes+0x10ac)==0x4167c0);
   p[0x1866]=7;p[0x1867]=3;
   gh_game_mt before_stun=init->random;
   for(unsigned step=0;step<18;step++){
    if(step==1)p[0x1867]=3;
    if(step==2)memset(p+0x17cc,0,4);
    if(step<5){
     const gh_actor_motion issued=*m;memcpy(bound,p,n);
     for(unsigned bad=0;bad<9;bad++){
      gh_enemy202_move denied={.stage=8,.player_aux_698_known=1};
      switch(bad){
       case 0:m->original_call.release_previous=0;break;
       case 1:m->original_call.blend_frames=m->blend_frames=4;break;
       case 2:m->original_call.candidate_offset+=4;break;
       case 3:entry->resource.source.generation++;break;
       case 4:entry->initialize.model.occurrence=4-stamp;break;
       case 5:p[0x17c3]^=1;break;
       case 6:m->original_call.motion_offset=m->motion.offset=word(resource.bytes+0x1238);break;
       case 7:p[0x2f7]=1;break;
       case 8:m->b.borrowed_resource_snapshot_known=1;break;
      }
      const uint32_t submitted=word(p+0x2f4);
      CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
            denied.frontier==0x24c0f0&&word(p+0x2f4)==submitted&&word(p+0x430)==word(bound+0x430)&&
            word(p+0x600)==word(bound+0x600)&&!memcmp(&before_stun,&init->random,sizeof(before_stun)));
      memcpy(p,bound,n);*m=issued;entry->resource=resource;entry->initialize.model.occurrence=3+stamp;
     }
    }
    if(step==0||step==3){
     const unsigned offset=step?0x10a8:0x5f0;
     const gh_actor_motion_invocation receipt=m->original_call;
     gh_enemy202_move retry={.stage=8,.player_aux_698_known=1,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x2580b8,
         .state1_phase=6,.wait_resource=entry->resource.source};
     CHECK(!gh_actor_motion_call_open_parameters_002a8578(&retry.substate67_motion,m,&m->b,
        word(resource.bytes+offset),word(resource.bytes+offset+4),0,step?10:3,0,1));
     retry.wait_resource.generation++;
     CHECK(gh_enemy202_move_00208be0(&retry,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
           retry.frontier==0x24c0f0&&!retry.substate67_motion.complete);
     retry.wait_resource=entry->resource.source;retry.substate67_motion.release_previous=0;
     CHECK(gh_enemy202_move_00208be0(&retry,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
           retry.frontier==0x2580b8&&!retry.substate67_motion.complete&&!memcmp(&before_stun,&init->random,sizeof(before_stun)));
     /* Opening the discarded call invalidated the previous receipt. */
     m->original_call=receipt;
    }
    gh_enemy202_move stun={.stage=8,.player_aux_698_known=1};
    CHECK(!gh_enemy202_move_bind_opacity(&stun,&opacity)&&!gh_enemy202_move_bind_impact(&stun,&effects));
    status=gh_enemy202_move_00208be0(&stun,enemy,&player.view,elf,elf_size);
    const unsigned clip=step<3?0x5f0:0x10a8;
    CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&stun.frontier==0x2714e8&&stun.pending_ai_pc==0x2580b8&&
          word(p+0x2f4)==(step<2?0x10f01u:step==2?0x80f01u:step<17?0x90f01u:0u)&&
          p[0x1866]==7&&p[0x1867]==(step?3:0)&&!memcmp(&before_stun,&init->random,sizeof(before_stun)));
    CHECK(m->original_call.complete&&m->original_call.release_previous&&m->flags==2*mirror&&!m->start_frame_bits&&
          m->motion.offset==word(resource.bytes+clip)&&m->sequence_offset==word(resource.bytes+clip+4)&&
          m->blend_frames==(step<3?3u:10u)&&!memcmp(p+0x600,&(float){step<3?0:17-step},4));
    if(!step)CHECK(word(p+0x5f0)==1&&!word(p+0x16ec));
    if(step==2){
     CHECK((word(p+0x16d0)&0x80u)&&!gh_enemy204_move_bind_springs(&stun,&cloth,&pivot));
     CHECK(!gh_enemy202_move_00208be0(&stun,enemy,&player.view,elf,elf_size)&&stun.original_returned&&!(word(p+0x16d0)&0x80u));
     uint32_t tail_draw;
     CHECK(!gh_game_mt_next_0030f348(&before_stun,&tail_draw)&&!memcmp(&before_stun,&init->random,sizeof(before_stun)));
     memcpy(enemy->tail.spring_records.pointer,springs,sizeof(springs));
    }
   }
   CHECK(!word(p+0x16dc));
   printf("PASS R103 boss%u 2580B8 5F0/10A8 C1, phases 0/1/8/9, 306200 release, 15 recovery frames, 45 entry and 4 retry refusals\n",stamp);
   for(unsigned age=0;age<80;age++)CHECK(!gh_game_effects_frame_update_0030f228(&frame,&update));
   for(unsigned i=0;i<2;i++){gh_effect_emitter_view gone;CHECK(gh_effect_create_emitter_at(provider,i,&gone)||gone.serial!=serial[i]);}
   for(unsigned i=0;i<1024;i++){gh_effect_esp_view gone;CHECK(gh_effect_create_esp_at(provider,i,&gone));}
  }
  if(!tick)CHECK(move.reaction_resource_offset==row&&audio.cues==2&&word(p+0x430)==0x3f800000);
 }
 CHECK(audio.cues==(odd?2u:4u));
 init->active_camera=active;init->camera=identity;
 memcpy(entry->b.save.bytes+0x1c,&score,4);memcpy(p,saved,n);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+i*0x220,0x220);
 init->hitarea_native->last_hit_actors[body->index]=last;
 init->random=random;memcpy(init->heat,heat,sizeof(heat));
 gh_effect_create_forget_on_owner_destroy(provider);free(provider);free(esp);free(emit);
 free(saved);free(bound);free(parts);
 printf("PASS R103 boss%u 24DA80 row%X C1, 26F120 stun, 15 countdown frames to 0F01, 3 MT and 12 refusals before spring, 268508 CORE4 two emitters, ESP update and retirement\n",stamp,row);
 return 0;
}
