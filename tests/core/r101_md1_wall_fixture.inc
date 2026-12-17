typedef struct {
 r103_md2_voice_rig *rig;linked_voice_environment env;linked_voice_random random;
 unsigned count;uint32_t handles[2];
} md1_wall_sound;

static gh_actor_motion_status md1_wall_cue(void *context,const gh_motion_sound_request *q,
 uint32_t *handle,uint32_t *pc)
{
 md1_wall_sound *sound=context;
 if(sound->count>=2||q->bank||q->program!=(sound->count?0xb4:7)||!q->sequence_owner||
    !gh_actor_motion_bound_md1_wall(q->sequence_owner))return GH_ACTOR_MOTION_ARGUMENT;
 uint32_t *key=sound->handles+sound->count;
 if(gh_se_voice_request_attached_sequence(sound->rig->voices,sound,q,q->model,-1,0,q->program,0,0,
     linked_voice_probe,&sound->env,linked_voice_draw,&sound->random,key,q)){
  *pc=gh_se_voice_frontier(sound->rig->voices);return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 *handle=*key;*pc=0;sound->count++;return GH_ACTOR_MOTION_OK;
}

/* Reuse the actual 558 C1 on the R101 collision mesh at its frame-one
 * edge. Only the pose comes from the recording, never the ray result. */
static int check_r101_md1_wall(gh_disc *disc,gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_effect_create_bindings *effects,gh_enemy_weapon_init *held,r103_md2_voice_rig *rig)
{
 gh_enemy_entry *entry=&enemy->entry;uint8_t *p=entry->object.view.bytes;
 gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion original=*m;
 gh_game_scene_tables *saved_actors=enemy->b.actors,actors={0};
 const gh_game_mt before=entry->b.init->random;
 uint8_t saved[0x1944];memcpy(saved,p,sizeof(saved));
 size_t size;uint8_t *data=load(disc,"st1/r101.dat",&size);gh_bundle room;
 CHECK(data&&!gh_bundle_open(data,size,&room)&&!gh_scene_actors_0012e670(&actors,&room));
 enemy->b.actors=&actors;
 uint8_t *work=(uint8_t *)entry->b.work;const uint32_t flags=word(work+0x5e4);
 memcpy(work+0x5e4,&(uint32_t){flags&~0x20000000u},4);
 const uint32_t xyz[]={3217209447u,0,3243206822u};
 /* 951->952 displacement is the 0.5 flight delta at scale 1.08. */
 memcpy(p+0x110,(float[3]){1.08f,1.08f,1.08f},12);
 memcpy(entry->object.view.alias_f0,xyz,12);memcpy(p+0x490,xyz,12);
 memcpy(p+0x104,&(uint32_t){3192380288u},4);
 p[0x17ca]--;p[0x17b0]--;p[0x16d1]&=~0x10u;
 const uint8_t *elf=entry->b.boot_elf;size_t n=entry->b.boot_elf_bytes;
 const gh_game_camera identity=entry->b.init->camera;
 gh_game_pl_camera camera={0};gh_game_camera *old_camera=entry->b.init->active_camera;
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&entry->b.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 entry->b.init->active_camera=camera.identity;
 float eye[4];memcpy(eye,entry->object.view.alias_f0,12);eye[1]+=4;eye[3]=1;
 memcpy(camera.fields+0x210,eye,16);eye[2]+=3;memcpy(camera.fields+0x200,eye,16);
 gh_object_opacity_environment opacity={entry->b.init,&camera,&player->view,1};
 gh_enemy202_move step={.stage=8,.impact_bindings=*effects};
 CHECK(!gh_enemy202_move_bind_opacity(&step,&opacity));
 held->attach_stage=4;
 CHECK(gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,n)&&step.frontier==0x24c0f0&&
    !actors.ray.native_queries&&death_half(p+0x54a)==54);
 held->attach_stage=5;
 const int status=gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,n);
 CHECK(!status&&step.original_returned&&word(p+0x2f4)==0x20401&&
    !memcmp(entry->object.view.alias_f0,(uint32_t[3]){3216330944u,0,3243762303u},12)&&
    death_half(p+0x54a)==44&&actors.ray.native_queries&&!memcmp(&before,&entry->b.init->random,sizeof(before)));
 CHECK(!gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,n)&&death_half(p+0x54a)==44);
 gh_effect_create_bindings owned=*effects;
 owned.storage.actor_match=gh_effect_create_actor_match;owned.storage.context=owned.storage.effects;
 gh_game_effects *old_effects=entry->b.effects;entry->b.effects=owned.storage.effects;
 attached_recoil_release release={.storage=&owned.storage};
 md1_wall_sound sound={.rig=rig};
 m->b.effect=attached_release;m->b.context=&release;m->b.sound=md1_wall_cue;m->b.sound_context=&sound;
 /* Enter 2C7F00 at unit rate with sequence effects enabled. */
 p[0x420]&=~1u;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 unsigned cues=0,packets=0;
 for(unsigned i=0;i<48&&!(p[0x2f6]==5&&word(p+0x430)>=0x40000000);i++){
  const unsigned phase=p[0x2f6];
  CHECK(gh_actor_motion_bound_md1_wall(m));
  memcpy(p+0x490,entry->object.view.alias_f0,12);
  p[0x16d1]&=~0x10u;
  gh_enemy202_move next={.stage=8,.impact_bindings=owned};
  CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity));
  if(phase==2||phase==4){
   gh_enemy202_move bad=next;m->original_call.release_previous=0;
   CHECK(gh_enemy202_move_00208be0(&bad,enemy,&player->view,elf,n)&&bad.frontier==0x24c0f0);
   m->original_call.release_previous=1;
   const size_t row=phase==2?0x578:0x584,other=row+0x24;const uint8_t *r=entry->resource.bytes;
   p[0x2f7]=1;
   CHECK(gh_actor_motion_parameters_supported(&m->b,word(r+other),word(r+other+4),0,3,0)&&
     !gh_actor_motion_parameters_supported(&m->b,word(r+row),word(r+row+4),0,3,0));
   p[0x2f7]=0;
   CHECK(gh_actor_motion_parameters_supported(&m->b,word(r+row),word(r+row+4),0,3,0)&&
     !gh_actor_motion_parameters_supported(&m->b,word(r+row),word(r+row+8),0,3,0)&&
     !gh_actor_motion_parameters_supported(&m->b,word(r+row),word(r+row+4),0,2,0));
  }
  int rc=gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,n);
  if(phase==2){
   CHECK(rc&&next.frontier==0x306200&&release.attempts==1);
   held->attach_stage=4;
   CHECK(gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,n)&&next.frontier==0x2508d8);
   held->attach_stage=5;
   p[0x17b4]--;
   CHECK(gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,n)&&next.frontier==0x2508d8);
   p[0x17b4]++;
   next.substate67_motion.release_previous=0;
   CHECK(gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,n)&&next.frontier==0x2508d8);
   next.substate67_motion.release_previous=1;
   next.impact_bindings.storage.effects=NULL;
   CHECK(gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,n)&&next.frontier==0x306528&&
      !next.death_effect_cursor&&death_half(p+0x3ae)==1&&p[0x3b0]==0x58&&p[0x3b1]==1);
   const uint32_t sample=word(p+0x430);
   next.impact_bindings.storage.effects=owned.storage.effects;p[0x3b1]=2;
   CHECK(gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,n)&&next.frontier==0x14fb48&&
      !next.death_effect_cursor&&word(p+0x430)==sample);
   p[0x3b1]=1;
   rc=gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,n);
   CHECK(word(p+0x430)==sample);
  }
  if(rc)fprintf(stderr,"row MD1 wall frame%u pc%X stage%u phase%u state%X flags%X sound%u packets%u motion%zX seq%zX\n",
    i,next.frontier,next.stage,next.state1_phase,word(p+0x2f4),death_half(p+0x3ac),sound.count,packets,m->motion.offset,m->sequence_offset);
  CHECK(!rc&&next.original_returned&&death_half(p+0x54a)==44&&gh_actor_motion_bound_md1_wall(m));
  if(next.death_effect_cursor){
   CHECK(next.death_effect_cursor==1&&next.death_effect_create.complete&&next.death_effect_create.request.index==packets+1&&
      next.death_effect_create.count==(packets?1:4));
   unsigned emitted=0;
   for(unsigned slot=0;slot<256;slot++){
    gh_effect_emitter_view v;
    if(gh_effect_create_emitter_at(owned.storage.effects,slot,&v)||v.actor!=&entry->object.view||
       word(v.payload+0x18c)!=(packets?0x20058u:0x10058u))continue;
    CHECK(v.model==m->b.model&&v.part==v.model->parts&&
       (packets?gh_effect_stamp19_death_part_is_bound(&v):gh_effect_knockdown_emitter_is_bound(&v)));
    ++emitted;
   }
   CHECK(emitted==(packets?1:4));packets++;
  }
  if(sound.count!=cues){
   gh_se_voice_info info;
   CHECK(sound.count==cues+1&&!gh_se_voice_update(rig->voices)&&
      !gh_se_voice_query(rig->voices,sound.handles[cues],&info)&&info.native_voice&&!info.pending&&info.frames);
   cues++;
  }
 }
 CHECK(cues==2&&packets==2&&p[0x2f6]==5&&m->motion.offset==word(entry->resource.bytes+0x584));
 CHECK(!gh_se_voice_abort_attached_owner(rig->voices,&sound)&&!m->b.model->sound_borrowers);
 entry->b.init->camera=identity;entry->b.init->active_camera=old_camera;
 entry->b.effects=old_effects;entry->b.init->random=before;
 puts("PASS R101 2508D8 real 578/584 C1 wall recovery, CORE7/B4 audio, 58:1/2 EST and rejected retries");
 puts("PASS R101 271EB0 real wall, VT+AC once, 54->44, 0401p2 retained 558 C1 and no MT");
 gh_scene_ray_triangle_state_release(&actors);free(data);
 *m=original;memcpy(p,saved,sizeof(saved));enemy->b.actors=saved_actors;memcpy(work+0x5e4,&flags,4);
 return 0;
}
