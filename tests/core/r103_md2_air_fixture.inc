/* R103 stamp4, ABC frame three -> 20DA18 -> 2557F8. */
typedef struct {
 gh_enemy_entry *entry;gh_actor_motion *motion;
 const gh_motion_sound_request *pending;
 unsigned issued,submitted;
 r103_md2_voice_rig *rig;linked_voice_environment environment;
 linked_voice_random random;uint32_t handles[7];
} md2_air_audio;

/* Park each opening request inside the real voice engine, after any
 * variation draw. The same Move must resume it without redrawing. */
static gh_voice_status md2_air_probe(void *context,const float position[4],int update,
 gh_se_attached_environment *env,uint32_t *pc)
{
 md2_air_audio *audio=context;
 if(!update&&audio->issued<4&&!audio->pending){*pc=0x2cba48;return GH_VOICE_UNSUPPORTED;}
 return linked_voice_probe(&audio->environment,position,update,env,pc);
}

static int md2_air_refusals(md2_air_audio *audio,gh_actor_model *model)
{
 gh_enemy_entry *entry=audio->entry;
 uint8_t *p=entry->object.view.bytes;
 gh_actor_motion *m=audio->motion;
 CHECK(m==model->motion_owner);
 const gh_actor_motion held=*m;const gh_object_view resource=entry->resource;
 gh_se_voice_engine *voices=audio->rig->voices;
 const uint8_t mirror=p[0x17c3];
 for(unsigned bad=0;bad<13;bad++){
  if(!bad)m->original_call.release_previous=0;
  if(bad==1)m->original_call.blend_frames++;
  if(bad==2)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0xa90);
  if(bad==3)m->b.borrowed_resource_handle=1;
  if(bad==4)entry->resource.source.generation++;
  if(bad==5)p[0x2f6]=1;
  if(bad==6)p[0x17c3]^=1;
  if(bad==7)p[0x17b4]++;
  const int bank=bad==8||bad==9?0:bad==10?7:8;
  const int program=bad==8?0xf7:bad==9?4:bad==11?0x14:4;
  uint32_t voice=0;
  CHECK(gh_se_voice_request_attached(voices,audio,&voice,model,bad==12?0:-1,bank,program,
    0,0,linked_voice_probe,&audio->environment,linked_voice_draw,&audio->random,&voice)==GH_VOICE_UNSUPPORTED&&
    gh_se_voice_frontier(voices)==0x2cbf78&&!voice&&!model->sound_borrowers&&!audio->random.calls);
  *m=held;entry->resource=resource;p[0x2f6]=0;p[0x17c3]=mirror;p[0x17b4]=12;
 }
 return 0;
}

static gh_actor_motion_status md2_air_cue(void *context,const gh_motion_sound_request *request,
 uint32_t *voice,uint32_t *pc)
{
 md2_air_audio *audio=context;
 const unsigned i=audio->issued;
 const int local=i==0||i==3||i>=5;
 const int program=local?(int16_t)(word(audio->entry->object.view.bytes+0x424)+(i==0?4:i==3?0x14:0x11)):
    i==1?0xf6:i==2?0xf7:0x8d;
 CHECK(i<7&&request->model==&audio->entry->initialize.model.model&&
       request->actor==(i<4?&audio->entry->object.view:&request->model->root)&&
       request->sequence_owner==(i<4?NULL:request->model->motion_owner)&&
       request->bank==local&&request->program==program);
 if(!i&&!audio->pending)CHECK(!md2_air_refusals(audio,request->model));
 gh_se_voice_engine *voices=audio->rig->voices;
 const int bank=local?8:0;gh_se_voice_info info;
 const unsigned variation=(i==0||i==3)?audio->random.selection:0;
 const gh_voice_status result=gh_se_voice_request_attached_sequence_resolved(voices,audio,request,
   request->model,-1,bank,program,0,0,md2_air_probe,audio,linked_voice_draw,
   &audio->random,voice,request,audio->rig->banks);
 CHECK(audio->random.calls==(i<3?1u:2u));
 if(i<4&&!audio->pending){
  CHECK(result==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cba48&&!*voice);
  audio->pending=request;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 CHECK(i>=4||audio->pending==request);
 static const unsigned slots[]={3,120,121,14,92,12,12};
 static const unsigned rates[]={11025,18000,16000,11025,16000,16000,16000};
 static const unsigned frames[]={34529,34870,53438,35261,31844,46380,46380};
 CHECK(!result&&*voice&&!gh_se_voice_query(voices,*voice,&info)&&info.pending&&!info.native_voice&&
    info.bank==bank&&info.program==program+(int)variation&&info.sample_slot==slots[i]+variation&&
    info.rate==rates[i]&&info.frames==(variation?(i?23182u:26110u):frames[i]));
 audio->pending=NULL;audio->handles[audio->issued++]=*voice;*pc=0;return GH_ACTOR_MOTION_OK;
}

static int check_r103_md2_air(gh_enemy_ems *owner,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_size,const gh_effect_create_bindings *effects,gh_disc *disc,unsigned mirror)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,4,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
  !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 CHECK(entry->request.object_kind==0x204&&entry->request.dependency_kind==0x20a&&entry->initialize.model.occurrence==2&&gh_enemy_entry_model_has_registered_resource(live.model));
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*bound=malloc(actor->view.size);
 gh_actor_model *model=live.model;const gh_actor_model old_model=*model;
 uint8_t *parts=malloc((size_t)model->part_count*0x220);const gh_actor_motion old=*m;CHECK(saved&&bound&&parts);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+0x220*i,model->parts[i].bytes,0x220);
 memcpy(saved,p,actor->view.size);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];gh_game_mt random=init->random;
 gh_object_view resource=entry->resource;
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 CHECK(entry->b.effects);
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 CHECK(p[0x17b8]==1&&!p[0x17c3]);
 memcpy(p+0x2f4,&(uint32_t){0x0701},4);
 gh_actor_motion_call next={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&next,m,&m->b,
  word(resource.bytes+0xabc),word(resource.bytes+0xac0),0,5,0,1));
 CHECK(!gh_actor_motion_call_step_002a8578(&next)&&next.complete);
 CHECK(m->motion.offset==0x385e00&&m->sequence_offset==0x387940&&m->original_call.release_previous);
 p[0x2f6]=1;
 memcpy(p+0x430,&(float){3},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&(word(p+0x3ac)&0xffffu)==4);
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
 const uint32_t old_score=word(entry->b.save.bytes+0x1c);memset(entry->b.save.bytes+0x1c,0,2);
 init->heat[0x10]=0;
 memcpy(p+0x548,&(uint32_t){(112u<<16)|148u},4);memset(p+0x54c,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04201002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 p[0x17b9]=p[0x17ba]=p[0x17bc]=0;p[0x17bb]=p[0x17bd]=1;
 memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x6ec,0,4);
 memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
 memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
 init->hitarea_native->last_hit_actors[body->index]=&player.view;
 uint32_t draw;gh_game_mt expected;unsigned seed;
 for(seed=1;seed<128;seed++){
  gh_game_mt_seed_0030f2b0(&expected,seed);
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  if(draw%6)continue;
  gh_game_mt next=expected;
  CHECK(!gh_game_mt_next_0030f348(&next,&draw));
  if((draw&1u)==mirror)break;
 }
 CHECK(seed<128);
 gh_game_mt_seed_0030f2b0(&init->random,seed);
 gh_enemy202_hit_call hit={0};
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player.view,1,&pc)&&hit.phase==5&&
  !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x2f4)==0x0901&&word(p+0x17ac)==112);
 CHECK((word(p+0x548)>>16)==112&&word(p+0x17b4)==12);
 r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
 md2_air_audio audio={.entry=entry,.motion=m,.rig=&rig,.random={.selection=mirror}};m->b.sound=md2_air_cue;m->b.sound_context=&audio;
 const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 memcpy(bound,p,actor->view.size);const gh_actor_motion abc=*m;
 for(unsigned bad=0;bad<10;bad++){
  gh_enemy202_move probe={.stage=8,.player_aux_698_known=1};
  switch(bad){
   case 0:m->original_call.release_previous=0;break;
   case 1:m->original_call.blend_frames++;break;
   case 2:m->original_call.candidate_offset+=4;break;
   case 3:m->b.borrowed_resource_handle=1;break;
   case 4:entry->resource.source.generation++;break;
   case 5:p[0x17ac]++;break;
   case 6:p[0x17b4]++;break;
   case 7:memcpy(p+0x3ac,&(uint16_t){0x208},2);break;
   case 8:p[0x17c3]=1;break;
   case 9:p[0x2f7]=1;break;
  }
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&probe,enemy,&player.view,elf,elf_size);
  if(probe.frontier!=0x24c0f0)fprintf(stderr,"air bad %u status%d pc%08X\n",bad,status,probe.frontier);
  CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&probe.frontier==0x24c0f0&&
    !audio.issued&&!audio.pending&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(p,bound,actor->view.size);*m=abc;entry->resource=resource;
 }
 if(mirror){
  p[0x17c3]=1;
  CHECK(gh_actor_motion_parameters_supported(&m->b,0x382b40,0x383a00,0,3,2)&&
   !gh_actor_motion_parameters_supported(&m->b,0x382b40,0x383a00,0,10,2)&&
   !gh_actor_motion_parameters_supported(&m->b,0x382b40,0x384940,0,3,2)&&
   !gh_actor_motion_parameters_supported(&m->b,0x383a40,0x384940,0,0,2));
  p[0x17c3]=0;
 }
 unsigned landed=0,floor=0;
 for(unsigned tick=0;tick<60;tick++){
  gh_enemy202_move move={.stage=8,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,effects));
  if(!tick){
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==mirror);
   for(unsigned i=0;i<4;i++){
    CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     move.frontier==0x2cba48&&move.pending_ai_pc==0x2557f8&&move.reaction_resource_offset==0xa84&&
     audio.issued==i&&audio.pending==&move.reaction_sound&&p[0x17c3]==mirror&&
     !memcmp(&expected,&init->random,sizeof(expected)));
    if(!i){
     for(unsigned bad=0;bad<3;bad++){
      if(!bad)m->original_call.release_previous=0;
      else if(bad==1)entry->resource.source.generation++;
      else p[0x2f6]=1;
      CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
        move.frontier==0x2557f8&&!audio.issued&&!memcmp(&expected,&init->random,sizeof(expected)));
      m->original_call.release_previous=1;entry->resource=resource;p[0x2f6]=0;
     }
    }
   }
   /* One yaw draw and two 58:07 emitter seeds. */
   for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  }
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
  if(status||!move.original_returned||memcmp(&expected,&init->random,sizeof(expected)))
   fprintf(stderr,"MD2 air %u tick %u result%d pc%08X phase%u returned%u MT %u/%u\n",
    mirror,tick,status,move.frontier,move.state1_phase,move.original_returned,expected.index,init->random.index);
  CHECK(!status&&move.original_returned&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(audio.submitted<audio.issued){
   if(!tick){
    entry->resource.source.generation++;
    CHECK(gh_se_voice_update(rig.voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(rig.voices)==0x2cbf78);
    entry->resource=resource;
   }
   CHECK(!gh_se_voice_update(rig.voices));
   while(audio.submitted<audio.issued){
    gh_se_voice_info info;
    CHECK(!gh_se_voice_query(rig.voices,audio.handles[audio.submitted++],&info)&&
      !info.pending&&info.native_voice&&info.frames);
   }
   CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&audio)&&!model->sound_borrowers);
  }
  if(!tick)CHECK(audio.issued==4&&!audio.pending&&p[0x2f6]==1&&word(p+0x16ec)==150&&!word(p+0x16e8));
  if((word(p+0x2f4)&0xffff)!=0x0901)break;
  const int landing=p[0x2f6]==3;
  CHECK(gh_actor_motion_bound_em00_air_recovery(m)&&m->flags==2*mirror&&
    m->motion.offset==(landing?0x383a40:0x382b40)&&m->sequence_offset==(landing?0x384940:0x383a00)&&
    m->original_call.release_previous&&m->blend_frames==(landing?0u:3u));
  if(!tick||move.reaction_resource_offset==0xa8c){
   m->original_call.release_previous=0;
   CHECK(!gh_actor_motion_bound_em00_air_recovery(m));
   m->original_call.release_previous=1;
   p[0x17c3]^=1;CHECK(!gh_actor_motion_bound_em00_air_recovery(m));p[0x17c3]^=1;
  }
  if(p[0x2f6]==2){
   floor++;
   if(mirror)CHECK(gh_actor_motion_parameters_supported(&m->b,0x383a40,0x384940,0,0,2)&&
    !gh_actor_motion_parameters_supported(&m->b,0x383a40,0x384940,0,3,2)&&
    !gh_actor_motion_parameters_supported(&m->b,0x382b40,0x383a00,0,3,2));
  }
  if(move.reaction_resource_offset==0xa8c){CHECK(floor==1&&landing&&move.death_effect_create.complete);landed++;}
 }
 CHECK(landed==1&&floor==1&&!word(p+0x2f4)&&audio.issued==7&&(word(p+0x548)>>16)==112);
 CHECK(audio.submitted==7&&!r103_md2_voice_close(&rig));
 init->active_camera=active;init->camera=identity;
 memcpy(entry->b.save.bytes+0x1c,&old_score,4);memcpy(p,saved,actor->view.size);*m=old;*model=old_model;
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+0x220*i,0x220);
 memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=old_source;
 init->random=random;memcpy(init->heat,heat,sizeof(heat));
 free(parts);free(bound);free(saved);
 printf("PASS R103 MD2 ABC Take12 to 0901 A84/A8C C1 mirror%u, seven muted PCM submissions, four retries, 13 voice refusals, floor and landing\n",mirror);
 return 0;
}
