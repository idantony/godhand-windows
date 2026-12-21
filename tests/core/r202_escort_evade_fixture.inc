/* Enter0A:1 only through265808 in the genuine idle caller. */
static gh_actor_motion_status r202_escort_evade_sound(void*context,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 const gh_actor_motion*m=q?q->sequence_owner:NULL;(void)context;
 C(q&&m&&m==q->model->motion_owner&&m->motion.offset==word(m->b.resource+0x15a4)&&m->sequence_offset==word(m->b.resource+0x15a8));
 fprintf(stderr,"ESCORT EVADE CUE %d:%X\n",q->bank,(unsigned short)q->program);
 C(!q->bank&&(q->program==0x8d||q->program==0xaa));*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static void check_r202_escort_evade(gh_enemy_actor*a,gh_game_title_player*player,gh_room_state*room,
 const gh_object_opacity_environment*opacity,const void*elf,size_t elf_size)
{
 uint8_t*p=a->entry.object.view.bytes;gh_game_init_state*init=a->entry.b.init;gh_boot_work*work=a->entry.b.work;
 C(word(p+0x2f4)==0x01000a00u);const size_t bytes=a->entry.object.view.size;
 uint8_t*saved=malloc(bytes);gh_game_init_state*original=malloc(sizeof(*init));C(saved&&original);memcpy(saved,p,bytes);*original=*init;
 const gh_actor_motion old=a->motion.motion;const gh_enemy_timers old_timers=a->timers;uint8_t player_saved[GH_TITLE_PLAYER_BYTES];memcpy(player_saved,player->view.bytes,sizeof(player_saved));const uint32_t tick=word((const uint8_t*)work+0x210);
 gh_scene_at_manager areas={0};C(!gh_scene_at_initialize_units_002c0f90(&areas,r202_escort_motion_scene,a->entry.b.room_heap,0x202,1));
 for(unsigned test=0;test<2;test++){
  memcpy(p,saved,bytes);*init=*original;a->motion.motion=old;a->timers=old_timers;memcpy(player->view.bytes,player_saved,sizeof(player_saved));a->motion.motion.b.sound=r202_escort_evade_sound;
  float target[4];memcpy(target,a->entry.object.view.alias_f0,16);const float yaw=field(p+0x104),reach=test?5.0f:1.0f;target[0]+=reach*sinf(yaw);target[2]+=reach*cosf(yaw);memcpy(player->view.alias_f0,target,16);memcpy(player->view.bytes+0x630,target,12);
  gh_game_mt_seed_0030f2b0(&init->random,test+1);unsigned moves=0,paused=0;
  for(unsigned frame=0;frame<100;frame++){
   put((uint8_t*)work+0x210,tick+frame+1);gh_enemy202_move move={0};const gh_player_target_bindings targets={.pools=a->entry.b.pools,.actors=a->b.actors,.player=&player->view,.resolve=r202_opening_resolve,.context=a->entry.b.pools,.elf=elf,.elf_bytes=elf_size,.init=init};
   C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_targets(&move,&targets)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,r202_escort_motion_scene));
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);
   fprintf(stderr,"ESCORT EVADE stamp%u test%u frame%u e%u pc%X state%X sub%u row%zX/%zX sample%g scale%g timer%g distance%g RNG%u\n",r202_opening_half(p+0x640),test,frame,status,move.frontier,word(p+0x2f4),move.substate67_stage,a->motion.motion.motion.offset,a->motion.motion.sequence_offset,field(p+0x430),field(p+0x604),field(p+0x600),field(p+0x618),init->random.index);
   if(status){
    C(frame==13&&move.frontier==0x14fb48&&r202_opening_half(p+0x3ae)==1&&word(p+0x3b0)==0x258&&word(p+0x3b4)==UINT32_MAX&&word(p+0x3b8)==0x100);const gh_game_mt random=init->random;uint8_t*copy=malloc(bytes);C(copy);memcpy(copy,p,bytes);
    for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size)==status&&move.frontier==0x14fb48&&!memcmp(copy,p,bytes)&&!memcmp(&random,&init->random,sizeof(random)));
    free(copy);paused++;break;
   }
   C(move.original_returned);moves++;
   if(frame==0)C(word(p+0x2f4)==0x01010a00u&&a->motion.motion.motion.offset==word(a->entry.resource.bytes+0x15a4)&&a->motion.motion.sequence_offset==word(a->entry.resource.bytes+0x15a8)&&word(p+0x604)==0x3f800000&&word(p+0x600)==0x40400000&&a->motion.motion.original_call.flags==0x40&&a->motion.motion.original_call.blend_frames==3&&a->motion.motion.original_call.release_previous);
   if(frame==1){
    const gh_actor_motion bound=a->motion.motion;const gh_object_view resource=a->entry.resource;const gh_enemy_request request=a->entry.request;const unsigned occurrence=a->entry.initialize.model.occurrence;
    const uint32_t sample=word(p+0x430);const gh_game_mt random=init->random;
    for(unsigned bad=0;bad<10;bad++){
     if(bad==0)a->motion.motion.original_call.candidate_offset++;if(bad==1)a->motion.motion.original_call.release_previous=0;
     if(bad==2)a->motion.motion.original_call.flags=0;if(bad==3)a->motion.motion.original_call.blend_frames=10;
     if(bad==4)a->motion.motion.original_call.start_frame_bits=0x40a00000;if(bad==5)a->entry.resource.source.generation++;
     if(bad==6)a->entry.request.flags^=1;if(bad==7)a->entry.initialize.model.occurrence=1;if(bad==8)put(p+0x6f0,1);if(bad==9)p[0x17c3]=1;
     gh_enemy202_move rejected={0};C(!gh_enemy202_move_bind_room_state(&rejected,room)&&!gh_enemy202_move_bind_opacity(&rejected,opacity));
     for(unsigned retry=0;retry<2;retry++){gh_actor_motion_status e=gh_enemy202_move_00208be0(&rejected,a,&player->view,elf,elf_size);C(e&&rejected.frontier==0x214de0&&!rejected.original_returned&&word(p+0x430)==sample&&!memcmp(&random,&init->random,sizeof(random)));}
     a->motion.motion=bound;a->entry.resource=resource;a->entry.request=request;a->entry.initialize.model.occurrence=occurrence;put(p+0x6f0,0);p[0x17c3]=0;
    }
   }
   if(frame&&word(p+0x2f4)!=0x01010a00u)break;
  }
  C(moves>0);fprintf(stderr,"ESCORT EVADE END stamp%u test%u moves%u paused%u state%X\n",r202_opening_half(p+0x640),test,moves,paused,word(p+0x2f4));
 }
 memcpy(p,saved,bytes);*init=*original;a->motion.motion=old;a->timers=old_timers;memcpy(player->view.bytes,player_saved,sizeof(player_saved));put((uint8_t*)work+0x210,tick);free(saved);free(original);C(!gh_scene_at_units_release(&areas));
 printf("PASS R202205 stamp%u native265808to0A1/15A4root/13completeMoves/actual58:2frontierRetry\n",r202_opening_half(p+0x640));
}
