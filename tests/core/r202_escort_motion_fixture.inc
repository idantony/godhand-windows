static gh_actor_motion_status r202_escort_motion_sound(void*context,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 (void)context;const gh_actor_motion*m=q?q->sequence_owner:NULL;
 if(!q||!m||q->bank||!(q->program==0xaa||q->program==0x82))fprintf(stderr,"ESCORT MOT UNKNOWN CUE bank%d prog%X\n",q?q->bank:-1,q?(unsigned short)q->program:0);
 C(q&&q->model&&q->actor&&m==q->model->motion_owner&&q->bank==0&&(q->program==0xaa||q->program==0x82)&&q->model->enemy_entry&&gh_enemy203_is_r202_entry(&q->model->enemy_entry->request,0x202)&&q->model->enemy_entry->request.entry_number);
 const size_t rows[]={0x1568,0x1578,0x1584,0x158c,0x1594,0x159c};unsigned found=0;for(unsigned i=0;i<6;i++)found|=m->motion.offset==word(m->b.resource+rows[i])&&m->sequence_offset==word(m->b.resource+rows[i]+4);C(found);*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static const gh_bundle*r202_escort_motion_scene;
static void check_r202_escort_motion(gh_enemy_actor*a,gh_game_title_player*player,gh_room_state*room,
 const gh_object_opacity_environment*opacity,const void*elf,size_t elf_size)
{
 uint8_t*p=a->entry.object.view.bytes;gh_game_init_state*init=a->entry.b.init;gh_boot_work*work=a->entry.b.work;
 const size_t bytes=a->entry.object.view.size;uint8_t*saved=malloc(bytes);gh_game_init_state*original=malloc(sizeof(*init));C(saved&&original);memcpy(saved,p,bytes);*original=*init;
 const gh_actor_motion old_motion=a->motion.motion;const gh_enemy_timers old_timers=a->timers;uint8_t player_saved[GH_TITLE_PLAYER_BYTES];memcpy(player_saved,player->view.bytes,sizeof(player_saved));const uint32_t tick=word((const uint8_t*)work+0x210);
 gh_scene_at_manager areas={0};C(r202_escort_motion_scene&&!gh_scene_at_initialize_units_002c0f90(&areas,r202_escort_motion_scene,a->entry.b.room_heap,0x202,1));
 const unsigned modes[]={0x500,0x600,0x800,0x900};
 for(unsigned fast=0;fast<4;fast++){const unsigned mode=modes[fast];
  memcpy(p,saved,bytes);*init=*original;a->motion.motion=old_motion;a->timers=old_timers;a->motion.motion.b.sound=r202_escort_motion_sound;a->motion.motion.b.sound_context=NULL;memcpy(player->view.bytes,player_saved,sizeof(player_saved));
  put(p+0x16d0,word(p+0x16d0)&~0x200000u);put(p+0x16d4,fast==3?word(p+0x16d4)|0x08000000u:word(p+0x16d4)&~0x08000000u);put(p+0x16dc,0);put(p+0x16ec,0);put(init->enemies+0x510,0);put(init->enemies+0x514,0);
  float target[4];memcpy(target,a->entry.object.view.alias_f0,16);const float yaw=field(p+0x104),reach=(fast==1||fast==2)?7:2.05f;const float direction=fast>=2?-1.0f:1.0f;target[0]+=direction*reach*sinf(yaw);target[2]+=direction*reach*cosf(yaw);memcpy(player->view.alias_f0,target,16);memcpy(player->view.bytes+0x630,target,12);if(fast>=2){memcpy(p+0x16a0,target,12);memcpy(p+0x1690,target,12);}const float face=yaw+3.14159265358979323846f;memcpy(player->view.bytes+0x104,&face,4);
  gh_game_mt_seed_0030f2b0(&init->random,2);unsigned moved=0;uint32_t stop_pc=0;
  for(unsigned frame=0;frame<90;frame++){
   put((uint8_t*)work+0x210,tick+frame+1);gh_enemy202_move move={0};const gh_player_target_bindings targets={.pools=a->entry.b.pools,.actors=a->b.actors,.player=&player->view,.resolve=r202_opening_resolve,.context=a->entry.b.pools,.elf=elf,.elf_bytes=elf_size,.init=init};
   C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_targets(&move,&targets)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,r202_escort_motion_scene));
   if(fast==1&&frame==9)a->motion.motion.b.sound=NULL;
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);
   if(fast==1&&frame==9){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48);const gh_game_mt paused=init->random;uint8_t*actor_copy=malloc(bytes);C(actor_copy);memcpy(actor_copy,p,bytes);
    for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size)==status&&move.frontier==0x2cba48&&!memcmp(actor_copy,p,bytes)&&!memcmp(&paused,&init->random,sizeof(paused)));
    free(actor_copy);a->motion.motion.b.sound=r202_escort_motion_sound;status=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);
   }

   fprintf(stderr,"ESCORT MOT stamp%u fast%u frame%u e%u pc%X state%X row%zX/%zX sub%u sample%g distance%g\n",r202_opening_half(p+0x640),fast,frame,status,move.frontier,word(p+0x2f4),a->motion.motion.motion.offset,a->motion.motion.sequence_offset,move.substate67_stage,field(p+0x430),field(p+0x618));
   if(status){stop_pc=move.frontier;break;}C(move.original_returned);
   if(frame==0)C(r202_opening_half(p+0x2f4)==mode);
   if(frame==1){
    const gh_actor_motion held=a->motion.motion;const gh_object_view resource=a->entry.resource;const unsigned occurrence=a->entry.initialize.model.occurrence;const uint32_t sample=word(p+0x430);const gh_game_mt random=init->random;
    for(unsigned bad=0;bad<6;bad++){
     if(bad==0)a->motion.motion.original_call.candidate_offset++;
     if(bad==1)a->motion.motion.original_call.release_previous=0;
     if(bad==2)a->motion.motion.original_call.blend_frames++;
     if(bad==3)a->entry.resource.source.generation++;
     if(bad==4)a->entry.initialize.model.occurrence=1;
     if(bad==5)p[0x17c3]=1;
     gh_enemy202_move rejected={0};C(!gh_enemy202_move_bind_room_state(&rejected,room)&&!gh_enemy202_move_bind_opacity(&rejected,opacity));
     for(unsigned retry=0;retry<2;retry++){gh_actor_motion_status failed=gh_enemy202_move_00208be0(&rejected,a,&player->view,elf,elf_size);
      if(!failed||word(p+0x430)!=sample||memcmp(&random,&init->random,sizeof(random)))fprintf(stderr,"ESCORT MOT BAD fast%u bad%u e%u pc%X\n",fast,bad,failed,rejected.frontier);
      C(failed&&!rejected.original_returned&&word(p+0x430)==sample&&!memcmp(&random,&init->random,sizeof(random)));}
     a->motion.motion=held;a->entry.resource=resource;a->entry.initialize.model.occurrence=occurrence;p[0x17c3]=0;
    }
   }

   if(r202_opening_half(p+0x2f4)==mode&&p[0x2f6]==1){moved++;const size_t row=fast==0?0x1568:fast==1?0x1578:fast==2?(a->motion.motion.motion.offset==word(a->motion.motion.b.resource+0x1594)?0x1594:0x159c):(a->motion.motion.motion.offset==word(a->motion.motion.b.resource+0x1584)?0x1584:0x158c);C(a->motion.motion.motion.offset==word(a->motion.motion.b.resource+row));}
   if(frame&&r202_opening_half(p+0x2f4)!=mode)break;
  }
  C(moved>0&&!stop_pc);fprintf(stderr,"ESCORT MOT END stamp%u fast%u moved%u state%X\n",r202_opening_half(p+0x640),fast,moved,word(p+0x2f4));
 }
 memcpy(p,saved,bytes);*init=*original;a->motion.motion=old_motion;a->timers=old_timers;memcpy(player->view.bytes,player_saved,sizeof(player_saved));put((uint8_t*)work+0x210,tick);free(saved);free(original);C(!gh_scene_at_units_release(&areas));printf("PASS R202205 stamp%u native05/06/08/09/completeRootMoves/natural15+44+idle/24C1OwnerNegatives/AApausedRetry\n",r202_opening_half(p+0x640));
}
