#ifdef GH_TEST_R202_ESCORT29
#include "r202_escort29_fixture.inc"
#endif
static gh_player_target_status r202_escort_focus_misdirect(void*context,uint32_t handle,gh_title_player_view*out,uint32_t*pc)
{(void)handle;*out=*(const gh_title_player_view*)context;*pc=0;return GH_PLAYER_TARGET_OK;}
/* Enter the original 0D through the self-target choice, preserving
 * the exact random stream and checking the initial release and clip. */
static void check_r202_escort_0d(gh_enemy_actor *a,gh_game_title_player *player,gh_room_state *room,
 const gh_object_opacity_environment *opacity,const void *elf,size_t elf_size,const gh_player_target_bindings *targets)
{
 uint8_t *p=a->entry.object.view.bytes;
 gh_game_init_state *init=a->entry.b.init;
 gh_scene_at_manager areas={0};
 C(!gh_scene_at_initialize_units_002c0f90(&areas,r202_escort_motion_scene,a->entry.b.room_heap,0x202,1));
 gh_game_mt expected=init->random;uint32_t draw;
 C(!gh_game_mt_next_0030f348(&expected,&draw));
 gh_boot_work *work=a->entry.b.work;
 const uint32_t tick=word((const uint8_t*)work+0x210);
 for(unsigned frame=1;frame<=2;frame++){
  put((uint8_t*)work+0x210,tick+frame);
  gh_enemy202_move move={0};
  C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&
    !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_targets(&move,targets)&&
    !gh_enemy202_move_bind_scene_jump(&move,&areas,r202_escort_motion_scene));
  const gh_actor_motion_status result=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);
  const gh_actor_motion *m=&a->motion.motion;
  C(!result&&move.original_returned&&word(p+0x2f4)==0x10d00&&word(p+0x17d0)==draw%5&&
    !memcmp(&expected,&init->random,sizeof(expected))&&m->original_call.complete&&m->original_call.release_previous&&
    !m->start_frame_bits&&!m->flags&&m->blend_frames==3&&m->motion.offset==word(a->entry.resource.bytes+0x1644)&&
    m->sequence_offset==word(a->entry.resource.bytes+0x1648));
 }
 put((uint8_t*)work+0x210,tick);
 C(!gh_scene_at_units_release(&areas));
}
static void check_r202_escort_focus(gh_enemy_actor*a,gh_game_title_player*player,gh_room_state*room,
 const gh_object_opacity_environment*opacity,const void*elf,size_t elf_size)
{
 gh_game_init_state*init=a->entry.b.init;uint8_t*p=a->entry.object.view.bytes;const size_t bytes=a->entry.object.view.size;
 uint8_t*saved=malloc(bytes);gh_game_init_state*saved_init=malloc(sizeof(*init));C(saved&&saved_init);memcpy(saved,p,bytes);*saved_init=*init;
 const gh_actor_motion idle=a->motion.motion;const gh_enemy_timers timers=a->timers;uint8_t player_saved[GH_TITLE_PLAYER_BYTES];memcpy(player_saved,player->view.bytes,sizeof(player_saved));
 const gh_player_target_bindings targets={.pools=a->entry.b.pools,.actors=a->b.actors,.player=&player->view,.resolve=r202_opening_resolve,.context=a->entry.b.pools,.elf=elf,.elf_bytes=elf_size,.init=init};
 for(unsigned foreign=0;foreign<2;foreign++)for(unsigned choice=0;choice<2;choice++){
  memcpy(p,saved,bytes);*init=*saved_init;a->motion.motion=idle;a->timers=timers;memcpy(player->view.bytes,player_saved,sizeof(player_saved));
  put(p+0x16d0,word(p+0x16d0)|0x200000u);put(p+0x16d4,word(p+0x16d4)&~0x08000000u);put(p+0x16dc,0);put(p+0x16e0,0);put(p+0x16ec,0);put(init->enemies+0x510,0);put(init->enemies+0x514,0);
  float position[4];memcpy(position,a->entry.object.view.alias_f0,16);const float yaw=field(p+0x104);position[0]+=5*sinf(yaw);position[2]+=5*cosf(yaw);memcpy(player->view.alias_f0,position,16);memcpy(player->view.bytes+0x630,position,12);const float facing=yaw+3.14159265358979323846f;memcpy(player->view.bytes+0x104,&facing,4);
  gh_game_title_player*other=NULL;C(!gh_enemy_manager_get_00290868(init,r202_opening_half(p+0x640)==1?2:1,&other)&&other);
  if(foreign){float target[3],angle;uint32_t pc=0;memcpy(target,other->view.alias_f0,12);C(!gh_player_target_angle_002da038(elf,elf_size,position,target,0,3.14159265358979323846f,&angle,&pc));memcpy(player->view.bytes+0x104,&angle,4);}
  gh_player_target focus={0};uint32_t pc=0;C(!gh_player_enemy_target_00291010(&targets,init,24,0.5235988f,&focus,&pc));
  fprintf(stderr,"ESCORT FOCUS stamp%u foreign%u handle%u own%u bytes%p self%p other%p\n",r202_opening_half(p+0x640),foreign,focus.handle,a->entry.handle,(void*)focus.view.bytes,(void*)p,(void*)other->view.bytes);
  C(focus.handle&&(foreign?focus.view.bytes==other->view.bytes:focus.handle==a->entry.handle&&focus.view.bytes==p));
  /* Exact12E568 native publication after the real target query. */
  put(player->view.bytes+0x690,focus.handle);memcpy(player->view.bytes+0x104,&facing,4);
  const unsigned seed=choice?9:3;gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt expected=init->random;uint32_t first,second,last;C(!gh_game_mt_next_0030f348(&expected,&first)&&!gh_game_mt_next_0030f348(&expected,&second)&&!(first&1)&&!(second&3)&&!gh_game_mt_next_0030f348(&expected,&last));
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_targets(&move,&targets));
  if(!choice){
   const gh_game_mt paused=init->random;const uint32_t sample=word(p+0x430);put(player->view.bytes+0x690,UINT32_MAX);
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2673bc&&word(p+0x430)==sample&&!memcmp(&paused,&init->random,sizeof(paused)));
   put(player->view.bytes+0x690,focus.handle);
   gh_room_object_binding*publication=NULL;for(size_t i=0;i<targets.pools->object_slots;i++)if(targets.pools->objects[i].handle==focus.handle)publication=targets.pools->objects+i;C(publication);const gh_room_object_binding published=*publication;
   for(unsigned bad=0;bad<6;bad++){
    if(bad==0)move.targets.pools=NULL;
    if(bad==1)move.targets.actors=NULL;
    if(bad==2)move.targets.player=&other->view;
    if(bad==3)move.targets.resolve=NULL;
    if(bad==4){move.targets.resolve=r202_escort_focus_misdirect;move.targets.context=foreign?(void*)&a->entry.object.view:(void*)&other->view;}
    if(bad==5)publication->object=NULL;
    for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size)!=GH_ACTOR_MOTION_OK&&!move.original_returned&&word(p+0x430)==sample&&!memcmp(&paused,&init->random,sizeof(paused)));
    move.targets=targets;*publication=published;
   }
  }
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);
  fprintf(stderr,"ESCORT FOCUS RESULT foreign%u seed%u e%u pc%X state%X distance%g delay%u lock%u rng%u/%u\n",foreign,seed,status,move.frontier,word(p+0x2f4),field(p+0x618),word(p+0x16e0),word(p+0x16dc),init->random.index,expected.index);
  C(!status&&move.original_returned&&!memcmp(&expected,&init->random,sizeof(expected)));
#ifndef GH_TEST_R202_OPENING_PCM
  if(!foreign&&seed==9)check_r202_escort_0d_fx(a,player,room,opacity,elf,elf_size);
#endif
  C(word(p+0x2f4)==(foreign?((last&1)?0x600u:0x500u):((last&1)?0x2900u:0xd00u))&&word(p+0x16dc)==(foreign?0u:50u)&&word(p+0x16e0)==(foreign?30u:0u));
#ifdef GH_TEST_R202_ESCORT29
  if(!foreign&&seed==3)check_r202_escort29(a,player,room,opacity,elf,elf_size);
#endif
  if(word(p+0x2f4)==0xd00)check_r202_escort_0d(a,player,room,opacity,elf,elf_size,&targets);
 }
 memcpy(p,saved,bytes);*init=*saved_init;a->motion.motion=idle;a->timers=timers;memcpy(player->view.bytes,player_saved,sizeof(player_saved));free(saved);free(saved_init);
 printf("PASS R202205 stamp%u realPLfocus690/self0D+29/nonselfDelay30/fullMT+locks/unknownTargetStableRetry\n",r202_opening_half(p+0x640));
}
