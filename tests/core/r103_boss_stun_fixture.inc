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

static int check_boss_stun(gh_enemy_ems *owner,gh_game_init_state *init,const uint8_t *elf,
 size_t elf_size,const gh_effect_create_bindings *effects,unsigned stamp,unsigned odd)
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
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 memcpy(p+0x2f4,&(uint32_t){0x0101},4);p[0x17c3]=0;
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
     case 5:p[0x17c3]=1;break;
     case 6:p[0x568]=1;break;
     case 7:p[0x2f7]=1;break;
     case 8:m->b.borrowed_resource_snapshot_known=1;break;
     case 9:m->original_call.motion_offset=m->motion.offset=word(resource.bytes+0x1238);break;
     case 10:m->original_call.flags=m->flags=2;break;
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
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,effects));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
  if(move.frontier!=0x2714e8)fprintf(stderr,"BOSS stamp%u tick%u result%u pc%08X phase%u state%X\n",
    stamp,tick,status,move.frontier,move.state1_phase,word(p+0x2f4));
  CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&move.state1_phase==18&&
     move.pending_ai_pc==0x24da80&&word(p+0x2f4)==(tick==14?0x0f01u:0x00010101u)&&
     word(p+0x17cc)==0x43160000u&&!word(p+0x5b4)&&!p[0x621]&&!(word(p+0x568)&0xffffu)&&
     word(p+0x5f4)==(tick&&odd?0u:delay%45+59-tick)&&!memcmp(p+0x600,&(float){14-tick},4)&&
     word(p+0x604)==(tick?0u:0x3f800000u)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(m->original_call.complete&&m->original_call.release_previous&&m->motion.offset==word(resource.bytes+row)&&
     m->sequence_offset==word(resource.bytes+row+4)&&!m->flags&&!m->start_frame_bits&&m->blend_frames==2);
  if(!tick)CHECK(move.reaction_resource_offset==row&&audio.cues==2&&word(p+0x430)==0x3f800000);
 }
 CHECK(audio.cues==(odd?2u:4u));
 init->active_camera=active;init->camera=identity;
 memcpy(entry->b.save.bytes+0x1c,&score,4);memcpy(p,saved,n);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+i*0x220,0x220);
 init->hitarea_native->last_hit_actors[body->index]=last;
 init->random=random;memcpy(init->heat,heat,sizeof(heat));
 free(saved);free(bound);free(parts);
 printf("PASS R103 boss%u 24DA80 row%X C1, 26F120 stun, 15 countdown frames to 0F01, 3 MT and 12 refusals before spring\n",stamp,row);
 return 0;
}
