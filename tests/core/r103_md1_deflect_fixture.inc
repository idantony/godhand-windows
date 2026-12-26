/* R103 EMS deflects, default MD0/MD1 at 23D860 and MD2 at 23D8A0. */
typedef struct {
 const gh_enemy_entry *entry;unsigned calls;int blocked;
 gh_se_voice_engine *voices;linked_voice_environment env;uint32_t voice;
} r103_md1_deflect_probe;
static gh_actor_motion_status r103_md1_deflect_cue(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 r103_md1_deflect_probe *p=opaque;++p->calls;
 CHECK(r->model==&p->entry->initialize.model.model&&r->actor==&p->entry->object.view&&!r->bank&&r->program==0xf6);
 *handle=0;*pc=p->blocked?0x2cba48:0;
 if(p->blocked)return GH_ACTOR_MOTION_CALLEE;
 CHECK(!p->voice&&!gh_se_voice_request_attached(p->voices,p,&p->voice,r->model,-1,r->bank,r->program,
    0,0,linked_voice_probe,&p->env,NULL,NULL,&p->voice)&&p->voice);
 *handle=p->voice;return GH_ACTOR_MOTION_OK;
}
static int check_r103_md1_deflect(gh_disc *disc,gh_enemy_ems *owner,const gh_enemy_actor_bindings *b,const uint8_t *elf,size_t elf_size,
 const gh_effect_create_bindings *effects)
{
 gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;int32_t native;
 CHECK(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
  !gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0));
 gh_se_mix mix;CHECK(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 gh_game_init_state *init=b->entry.init;
 const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_effect_view impact;CHECK(!gh_effect_est_at_00306030(effects->storage.effects,0x58,0x11,&impact)&&impact.size>=16);
 const uint32_t rows=word(impact.bytes+4);CHECK(rows&&rows<=(impact.size-16)/0x2f0);
 const uint32_t saved_score=word(b->entry.save.bytes+0x1c);
 /* Same canonical EMS owner: MD0 first wave, then MD2/MD1 wave
  * families, then exchanged balcony. No new asset or synthetic model. */
 for(unsigned pass=2;pass<=11;++pass){
  /* Actual ac5982 guard13/C0 keeps HP128/128/12. Rank5 reaches
   * both the level-height grab and 23DD7C's ordinary138 selector. */
  const unsigned stamp=pass>9?8:pass;const int top=pass>9,top_attack=pass==11;
  const int native_md0 = stamp == 2 || stamp == 3;
  const int md2 = stamp == 4 || stamp == 5, balcony = stamp >= 8;
  const size_t row = md2 ? 0xb64 : 0x3bc;
  memcpy(b->entry.save.bytes + 0x1c,
         &(uint16_t){top                                              ? 4382
                     : stamp == 9                                     ? 3000
                     : (md2 || balcony || (native_md0 && stamp == 3)) ? 1000
                                                                      : 0},
         2);
  gh_game_title_player *actor=NULL;uint32_t handle;gh_enemy_ems_live live={0};
  CHECK(!gh_enemy_manager_get_00290868(b->entry.init,stamp,&actor)&&actor&&
   !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
  gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
  uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);CHECK(saved);memcpy(saved,p,actor->view.size);
  const gh_actor_motion old_motion=*m;const gh_game_mt random=init->random;
  const gh_actor_model old_model=*live.model;
  uint8_t *parts=malloc(old_model.parts_allocated*0x220u);CHECK(parts);
  for(unsigned i=0;i<old_model.parts_allocated;++i)memcpy(parts+0x220u*i,old_model.parts[i].bytes,0x220);
  const gh_enemy_request request=e->request;const gh_object_view resource=e->resource;
  const unsigned occurrence=e->initialize.model.occurrence;
  gh_hitarea_object *body=&enemy->hitareas.units[0],*give=&enemy->hitareas.units[3];
  gh_title_player_view *old_source=b->entry.init->hitarea_native->last_hit_actors[body->index];
  uint8_t old_give[0x70],old_body[0x70];
  CHECK(give->size<=sizeof(old_give)&&body->size<=sizeof(old_body));
  memcpy(old_give,give->bytes,give->size);memcpy(old_body,body->bytes,body->size);
  const uint8_t *record;gh_collision_pair_shape shape;uint32_t pc=0;
  CHECK(!gh_hitarea_node_at(give,0,&record,&shape));
  const uint8_t *scalar=shape.record+0xe0;
  const uint32_t old_scalar=word(scalar+(word(scalar)?0x114:0x110));
  gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memcpy(raw+0x2fe,&(uint16_t){0x100},2);float to[3]={0,0,1};memcpy(player.view.alias_f0,to,12);
  memcpy(p+0x2f4,&(uint32_t){0x6f00},4);memcpy(p+0x548,&(uint32_t){0x001a004a},4);
  memset(p+0x6ec,0,4);memset(p+0x6f0,0,4);memset(p+0x708,0,4);memset(p+0x3ac,0,4);CHECK(p[0x2b4]>=5);p[0x17c3]=(uint8_t)(!(stamp&1u));
  if(balcony||native_md0){
   gh_actor_motion_call guard={0};int ended;
   CHECK(native_md0 ? gh_actor_motion_registered_arena_md0_counter(&m->b)
                    : gh_enemy_entry_model_is_r103_balcony(live.model));
   if (native_md0) {
     CHECK(gh_actor_motion_arena_default_deflect(&m->b) &&
           !gh_actor_motion_registered_arena_deflect(&m->b)); /* MD1 air stays separate. */
     memset(p + 0x17b9, 1, 5);
   }
   m->b.effect=r103_md2_release;m->b.context=e->b.effects;
   memcpy(p+0x2f4,&(uint32_t){0x01006900},4);
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&guard,m,&m->b,word(resource.bytes+0x39c),
    word(resource.bytes+0x3a0),0,3,2u*p[0x17c3],1)&&!gh_actor_motion_call_step_002a8578(&guard)&&guard.complete);
   p[0x2f6]=1;memcpy(p+0x430,&(float){13},4);
   memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    (word(p+0x3ac)&0xffff)==0xc0);
   memcpy(p+0x2f4,&(uint32_t){0x6f00},4);
   const unsigned hp=native_md0?26u:top?128u:274u;
   memcpy(p+0x548,&(uint32_t){(hp<<16)|(native_md0?74u:322u)},4);
   memcpy(p+0x17ac,&hp,4);memcpy(p+0x17b4,&(uint32_t){native_md0?3u:12u},4);
  }
  memset(actor->view.alias_f0,0,12);memset(p+0x104,0,4);memcpy(p+0x5a8,&(uint32_t){0x3f800000},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  b->entry.init->hitarea_native->last_hit_actors[body->index]=&player.view;
  r103_md1_deflect_probe cue={.entry=e,.blocked=1};m->b.sound=r103_md1_deflect_cue;m->b.sound_context=&cue;
  const size_t bytes=actor->view.size;
  uint8_t *initial=malloc(bytes),*before=malloc(bytes);CHECK(initial&&before);memcpy(initial,p,bytes);
  const gh_actor_motion_bindings binding=m->b;
  const gh_actor_motion guard=*m;
  for(unsigned bad=0;bad<((balcony||native_md0)?15u:11u);++bad){
   *m=guard;
   memcpy(p,initial,bytes);e->request=request;e->resource=resource;e->initialize.model.occurrence=occurrence;m->b=binding;
   if(bad==0)e->request.dependency_kind=(balcony||native_md0)?0x203:0x200;if(bad==1)e->initialize.model.occurrence=occurrence+1;
   if(bad==11)m->original_call.candidate_offset++;if(bad==12)m->original_call.release_previous=0;
   if(bad==13)m->original_call.flags^=2;if(bad==14)p[0x3ac]^=0x40;
   if(bad==2)m->b.resource++;if(bad==3)m->b.borrowed_resource_handle=1;
   if(bad==4)p[0x2f7]=1;if(bad==5)p[0x2f6]=2;if(bad==6)memcpy(p+0x6ec,&(uint32_t){1},4);
   if(bad==7)e->resource.source.generation++;
   if(bad==8)p[0x2f6]=1;if(bad==9)p[0x17c3]=2;if(bad==10)m->b.resource_bytes--;
   memcpy(before,p,bytes);
   gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x23d7d0};
   const gh_actor_motion_status denial =
       gh_enemy202_move_00208be0(&denied, enemy, &player.view, elf, elf_size);
   if (!denial || denied.substate67_stage || memcmp(before, p, bytes) ||
       memcmp(&random, &init->random, sizeof(random)) || cue.calls)
     fprintf(
         stderr,
         "R103_DEFLECT_DENIAL stamp=%u pass=%u bad=%u status=%u pc=%08X stage=%u actor_changed=%u rng_changed=%u cue_calls=%u\n",
         stamp, pass, bad, (unsigned)denial, denied.frontier, denied.substate67_stage,
         (unsigned)(memcmp(before, p, bytes) != 0),
         (unsigned)(memcmp(&random, &init->random, sizeof(random)) != 0), cue.calls);
   CHECK(denial && !denied.substate67_stage && !memcmp(before, p, bytes) &&
         !memcmp(&random, &init->random, sizeof(random)) && !cue.calls);
  }
  *m=guard;
  memcpy(p,initial,bytes);e->request=request;e->resource=resource;e->initialize.model.occurrence=occurrence;m->b=binding;
  if(!(stamp&1u)){
   const size_t clip=word(resource.bytes+row),sequence=word(resource.bytes+row+4);
   CHECK(gh_actor_motion_parameters_supported(&m->b,clip,sequence,0,1,2)&&
    !gh_actor_motion_parameters_supported(&m->b,clip+4,sequence,0,1,2)&&
    !gh_actor_motion_parameters_supported(&m->b,clip,sequence+4,0,1,2)&&
    !gh_actor_motion_parameters_supported(&m->b,clip,sequence,0,2,2));
  }
  gh_game_mt expected=random;uint32_t draw;
  for(unsigned i=0;i<rows;++i)if(!impact.bytes[16+i*0x2f0+0x28e])CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x20fa64,.impact_bindings=*effects};
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x2cba48&&cue.calls==1&&
   m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==1&&m->original_call.flags==2u*p[0x17c3]&&
   !m->original_call.start_frame_bits&&m->motion.offset==word(resource.bytes+row)&&m->sequence_offset==word(resource.bytes+row+4));
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x2cba48&&cue.calls==2&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  gh_se_voice_engine *voices=NULL;
  CHECK(!gh_se_voice_create(registry,output,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
  const gh_actor_motion issued=*m;
  memcpy(before,p,bytes);
  for(unsigned bad=0;bad<8;++bad){
   if(bad==0)m->original_call.release_previous=0;if(bad==1)m->original_call.blend_frames=2;
   if(bad==2)m->original_call.candidate_offset++;if(bad==3)m->original_call.flags^=2;
   if(bad==4)m->original_call.start_frame_bits=1;if(bad==5)m->sequence_offset++;
   if(bad==6)m->original_call.model=NULL;if(bad==7)m->b.borrowed_resource_snapshot_known=1;
   uint32_t rejected=0;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.substate67_stage==103&&
    cue.calls==2&&!memcmp(before,p,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
   const int voice_denial =
       gh_se_voice_request_attached(voices, &cue, &rejected, m->b.model, -1, 0, 0xf6, 0, 0,
                                    linked_voice_probe, &cue.env, NULL, NULL, &rejected);
   if (voice_denial != GH_VOICE_UNSUPPORTED || rejected || live.model->sound_borrowers)
     fprintf(stderr, "R103_DEFLECT_VOICE_DENIAL stamp=%u pass=%u bad=%u status=%d voice=%u borrowers=%u\n",
             stamp, pass, bad, voice_denial, rejected, live.model->sound_borrowers);
   CHECK(voice_denial == GH_VOICE_UNSUPPORTED && !rejected && !live.model->sound_borrowers);
   *m=issued;
  }
  /* Same manager and bytes with a genuinely renewed registration. The
   * private holder lets us revert without invalidating the other EMS actors. */
  if(stamp==6){
   gh_stage_slots slots={0};gh_game_objects *holder=NULL,*room=e->b.room_objects;int added;
   CHECK(!gh_game_objects_create(&slots,1,&holder)&&!gh_stage_slots_reset(&slots,b->entry.room_heap));
   e->b.room_objects=holder;
   uint32_t pending=0;
   for(unsigned pass=0;pass<2;++pass){
    const gh_object_view previous=e->resource;
    CHECK(!gh_game_objects_add_pinned_001fece0(holder,0x204,resource.bytes,resource.size,&added)&&added&&
     !gh_game_objects_set_file_extent(holder,0x204,resource.bytes,resource.file_extent)&&
     !gh_game_objects_find(holder,0x204,&e->resource)&&gh_enemy_entry_model_has_registered_resource(live.model));
    if(!pass){
     CHECK(!gh_se_voice_request_attached(voices,&cue,&pending,m->b.model,-1,0,0xf6,0,0,linked_voice_probe,&cue.env,NULL,NULL,&pending)&&pending);
    }else{
     CHECK(e->resource.source.generation!=previous.source.generation&&
      gh_game_objects_validate_source(holder,&previous.source,previous.bytes,previous.file_extent)&&
      gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cbf78);
     CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&cue.calls==2&&
      !memcmp(before,p,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
    }
   }
   CHECK(!gh_se_voice_abort_attached_owner(voices,&cue)&&!live.model->sound_borrowers);
   e->b.room_objects=room;e->resource=resource;gh_game_objects_destroy(holder);
  }
  cue.voices=voices;cue.blocked=0;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
  CHECK(status&&move.frontier==0x26ef60&&move.substate67_stage==8&&cue.calls==3&&cue.voice);
  const uint32_t voice=cue.voice;
  gh_se_voice_info info;CHECK(!gh_se_voice_query(voices,voice,&info)&&info.pending&&!info.native_voice&&info.program==0xf6&&info.sample_slot==120&&info.rate==18000);
  const int16_t *pcm;size_t frames;CHECK(!gh_se_voice_pcm_view(voices,voice,&pcm,&frames)&&frames);
  uint64_t hash=UINT64_C(14695981039346656037);for(size_t i=0;i<frames;++i){uint16_t v=(uint16_t)pcm[i];hash=(hash^(v&255))*UINT64_C(1099511628211);hash=(hash^(v>>8))*UINT64_C(1099511628211);}
  CHECK(frames==34870&&hash==UINT64_C(0x0735246600bb4a5b));
  uint32_t wrong_phase=0;
  CHECK(p[0x2f6]==1&&gh_se_voice_request_attached(voices,&cue,&wrong_phase,m->b.model,-1,0,0xf6,
   0,0,linked_voice_probe,&cue.env,NULL,NULL,&wrong_phase)==GH_VOICE_UNSUPPORTED&&!wrong_phase);
  e->resource.source.generation++;
  CHECK(gh_se_voice_update(voices)&&gh_se_voice_frontier(voices)==0x2cbf78);e->resource=resource;
  CHECK(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,voice,&info)&&info.native_voice&&!info.pending);
  CHECK(!gh_se_voice_abort_attached_owner(voices,&cue)&&!live.model->sound_borrowers);
  gh_object_opacity_environment opacity={init,&camera,&player.view,1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
  CHECK(!status&&move.original_returned&&cue.calls==3&&p[0x2f6]==1&&word(p+0x5f0)==9&&((unsigned)give->bytes[0x46]|(unsigned)give->bytes[0x47]<<8)==0x49&&
   !word(give->bytes+0x4c)&&word(give->bytes+0x40)==UINT32_MAX&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!verify_registered_unarmed_take(owner,b,elf,elf_size,stamp,0,0,0x49,UINT32_MAX,0,0x3f800000,0,100));
  p[0x17b9]=balcony?2:0;memset(p+0x760,0,4);memcpy(p+0x618,&(float){md2?5:1},4);
  /* MD1 is outside the 45 table and MD2 is out of range. For the
   * exchanged 227, take the two ranked draws then the same grab. */
  uint32_t dodge,grab;unsigned seed=0;
  for(;seed<1024;++seed){
   gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&dodge));
   if(balcony||(native_md0&&stamp==3)){
    uint32_t evade,attack;
    CHECK(!gh_game_mt_next_0030f348(&expected,&evade));
    if(top){
     /* 23DD18 skips the lower-rank attack roll. At equal height
      * a grab succeeds before the extra DD7C roll; at >0.1 it
      * cannot succeed, and a nonzero sixth remainder selects16. */
     CHECK(!gh_game_mt_next_0030f348(&expected,&grab));
     if(!top_attack){if((dodge&3u)&&evade%6u&&!(grab&7u))break;}
     else{
      CHECK(!gh_game_mt_next_0030f348(&expected,&attack));
      if((dodge&3u)&&evade%6u&&attack%6u)break;
     }
    }else{
     CHECK(!gh_game_mt_next_0030f348(&expected,&attack)&&!gh_game_mt_next_0030f348(&expected,&grab));
     if((dodge&3u)&&evade%6u&&(attack&3u)&&!(grab&7u))break;
    }
    continue;
   }
   CHECK(!gh_game_mt_next_0030f348(&expected,&grab));
   if(!(dodge&3u)&&!(grab&7u))break;
  }
  CHECK(seed<1024);const gh_game_mt pre_choice=init->random;
  for(unsigned tick=2;tick<=11;++tick){
   move=(gh_enemy202_move){.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x20fa64,.impact_bindings=*effects};
   if (native_md0) {
     /* Every frame has a fresh native Move. The original HitArea frame
     * has cleared its ephemeral source, while the own3BC C1 survives. */
     CHECK(!move.wait_resource.owner && p[0x2f6] == 1 && gh_actor_motion_bound_deflect(m, 0x3bc));
     init->hitarea_native->last_hit_actors[body->index] = NULL;
   }
   if(tick==11){
    /* The body tail applies gravity to the EMS actor. Supply PL00's
     * height at the decision, on either side of 270D00's 0.1 cutoff. */
    float y;memcpy(&y,actor->view.alias_f0+4,4);if((stamp&1u)||top_attack)y+=0.2f;
    memcpy(player.view.alias_f0+4,&y,4);
    CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x26ef60&&
     move.substate67_stage==8&&move.substate67_phase==0x6f&&!memcmp(&expected,&init->random,sizeof(expected)));
    memcpy(before,p,bytes);
    CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x26ef60&&
     !memcmp(before,p,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
   CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.original_returned&&cue.calls==3&&
    word(p+0x5f0)==(tick<10?10-tick:0)&&!memcmp(tick==11?&expected:&pre_choice,&init->random,sizeof(expected)));
   CHECK(word(p+0x2f4)==(tick<11?0x16f00u:top_attack?0x1600u:!(stamp&1u)?0x4b00u:0x1500u));
  }
  CHECK(word(p+0x430)==0x41300000u&&(word(p+0x17ca)&0xffff)==30&&!word(p+0x16dc));
  if(top)CHECK((word(p+0x548)>>16)==128&&word(p+0x17ac)==128&&word(p+0x17b4)==12);
  gh_se_voice_destroy(voices);free(initial);free(before);
  init->random=random;*live.model=old_model;*m=old_motion;
  for(unsigned i=0;i<old_model.parts_allocated;++i)memcpy(old_model.parts[i].bytes,parts+0x220u*i,0x220);
  memcpy(p,saved,bytes);memcpy(give->bytes,old_give,give->size);memcpy(body->bytes,old_body,body->size);
  CHECK(!gh_hitarea_object_set_node_scalar_001fd7b0(give,(int16_t)word(p+0x684),old_scalar,&pc));
  init->hitarea_native->last_hit_actors[body->index]=old_source;free(saved);free(parts);
 }
 memcpy(b->entry.save.bytes+0x1c,&saved_score,4);
 init->active_camera=active;init->camera=identity;
 gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
 puts(
     "PASS R103 MD0/1/2 23D7D0 stamps2..9 plus rank5 balcony128/128/12, MD0 rank1/2 phase0 and fresh phase1 after packet clear, 11 Move returns each, both B64/3BC mirrors, EST58:11, CORE F6 PCM, Give49, rank1/2/3/5 draws, height4B/15 and rank5 16, camera and ownership retries");
 return 0;
}
