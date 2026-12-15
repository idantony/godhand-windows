typedef struct {
 gh_enemy_entry *entry;
 unsigned count,sequence;
} flip_death_cue;

static gh_actor_motion_status flip_death_sound(void *context,const gh_motion_sound_request *r,
 uint32_t *voice,uint32_t *frontier)
{
 flip_death_cue *cue=context;
 if(r->sequence_owner){
  CHECK(r->model==&cue->entry->initialize.model.model&&r->actor==&r->model->root&&r->sequence_owner==r->model->motion_owner);
  ++cue->sequence;*voice=0;*frontier=0;return GH_ACTOR_MOTION_OK;
 }
 CHECK(r->actor==&cue->entry->object.view&&r->model==&cue->entry->initialize.model.model&&
       r->bank==1&&r->program==(int16_t)(word(r->actor->bytes+0x424)+8));
 if(!cue->count++){*frontier=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *voice=1;*frontier=0;return GH_ACTOR_MOTION_OK;
}

static int check_flip_standing_death(gh_enemy_actor *enemy,gh_game_title_player *player,unsigned choice,
 const gh_effect_create_bindings *effects)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;const uint8_t *elf=entry->b.boot_elf;size_t elf_size=entry->b.boot_elf_bytes;
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *p=entry->object.view.bytes;
 const unsigned row=choice?0xacc:0xad4,mirror=p[0x17c3];
 const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 flip_death_cue cue={.entry=entry};m->b.sound=flip_death_sound;m->b.sound_context=&cue;
 uint32_t draw;gh_game_mt expected;
 unsigned seed;
 for(seed=1;seed<128;seed++){
  gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  if((draw&1u)==choice)break;
 }
 CHECK(seed<128);
 const gh_object_view resource=entry->resource;
 const gh_actor_motion prior=*m;const gh_game_mt before=init->random;
 const size_t n=entry->object.view.size;
 uint8_t *saved=malloc(n);CHECK(saved);memcpy(saved,p,n);
 for(unsigned bad=0;bad<16;bad++){
  gh_enemy202_move probe={.stage=8,.player_aux_698_known=1};
  switch(bad){
   case 0:m->original_call.release_previous=0;break;
   case 1:m->blend_frames=m->original_call.blend_frames=5;break;
   case 2:m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+(mirror?0xb30:0xb38));break;
   case 3:m->b.borrowed_resource_snapshot_known=1;break;
   case 4:entry->initialize.model.occurrence=1;break;
   case 5:entry->resource.source.generation++;break;
   case 6:m->sequence_pending=1;break;
   case 7:p[0x17c3]^=1;break;
   case 8:p[0x41c]^=1;break;
   case 9:p[0x3ac]=8;break;
   case 10:p[0x54a]=1;break;
   case 11:p[0x17b4]=5;break;
   case 12:memset(p+0x17ac,0,4);break;
   case 13:p[0x2f6]=1;break;
   case 14:m->motion.count--;break;
   case 15:m->sequence_time=30;memcpy(p+0x41c,&m->sequence_time,4);break;
  }
  const uint32_t state=word(p+0x2f4);
  CHECK(gh_enemy202_move_00208be0(&probe,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
        probe.frontier==0x25e600&&!probe.death_phase&&!cue.count&&word(p+0x2f4)==state&&
        word(p+0x430)==word(saved+0x430)&&!memcmp(&before,&init->random,sizeof(before)));
  memcpy(p,saved,n);*m=prior;entry->resource=resource;entry->initialize.model.occurrence=2;
 }
 free(saved);
 gh_enemy202_move move={.stage=8,.player_aux_698_known=1};
 CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,effects));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
 CHECK(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48&&move.pending_ai_pc==0x25e790&&
       move.death_phase==4&&move.reaction_resource_offset==row&&cue.count==1&&
       !memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==5&&m->flags==(mirror?2:0)&&
       !m->start_frame_bits&&m->motion.offset==word(resource.bytes+row)&&m->sequence_offset==word(resource.bytes+row+4)&&
       move.substate67_motion.complete&&move.substate67_motion.release_previous&&move.substate67_motion.blend_frames==5);
 const gh_actor_motion issued=*m;
 const gh_enemy202_move paused=move;
 for(unsigned bad=0;bad<8;bad++){
  switch(bad){
   case 0:entry->resource.source.generation++;break;
   case 1:m->original_call.release_previous=0;break;
   case 2:move.reaction_resource_offset=choice?0xad4:0xacc;break;
   case 3:m->b.borrowed_resource_handle=1;break;
   case 4:move.reaction_sound.program++;break;
   case 5:m->original_call.candidate_offset+=4;break;
   case 6:move.wait_resource.generation++;break;
   case 7:move.pending_ai_pc=0x25ed00;break;
  }
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
        move.frontier==0x25e790&&move.death_phase==4&&cue.count==1&&word(p+0x2f4)==2&&
        !memcmp(&expected,&init->random,sizeof(expected)));
  entry->resource=resource;*m=issued;move=paused;
 }
 const unsigned samples=choice?56:61;
 unsigned events=0;
 for(unsigned i=0;i<samples;i++){
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  CHECK(!status&&move.original_returned&&cue.count==2&&move.death_phase==9&&move.pending_ai_pc==0x25e790&&
        word(p+0x2f4)==(i+1==samples?0x202u:0x10002u)&&!(word(p+0x548)>>16)&&
        !memcmp(&expected,&init->random,sizeof(expected)));
  if(move.death_effect_create.complete){
   CHECK(move.death_effect_create.request.bank==0x58&&move.death_effect_create.request.index==2&&
      move.death_effect_create.request.actor==&entry->object.view);
   ++events;
  }
  move=(gh_enemy202_move){.stage=8,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,effects));
 }
 CHECK(events==1&&cue.sequence==(choice?1u:2u));
 printf("PASS R103 MD2 mirror%u 25E790 row%X %u samples to 0202, %u effect, SEQ sound requests %u, 16 entry and 8 retry refusals\n",
      mirror,row,samples,events,cue.sequence);
 init->active_camera=active;init->camera=identity;
 return 0;
}
