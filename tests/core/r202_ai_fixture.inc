#include "scene_at_units.h"
/* Uses the actual registered R202 EMS0 203/251 MD1 actor before its
 * separate77 opening regression. The component chooses target geometry. */
static int r202_ai_case=-1;
static void (*r202_ai_after_run_pause)(gh_enemy202_move *,gh_enemy_actor *,gh_game_title_player *,const gh_bundle *,gh_scene_at_manager *,
 const void *,size_t,const gh_object_opacity_environment *,const gh_cloth_step_bindings *,gh_player_shared_vector *,const gh_player_target_bindings *);

static void verify_r202_ai(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_bundle *room,const void *elf,size_t elf_bytes,const gh_object_opacity_environment *opacity,
 const gh_cloth_step_bindings *cloth,gh_player_shared_vector *pivot,
 const gh_player_target_bindings *targets)
{
 gh_scene_at_manager areas={0};C(!gh_scene_at_initialize_units_002c0f90(&areas,room,enemy->b.entry.room_heap,0x202,1));
 uint8_t *p=enemy->entry.object.view.bytes;gh_game_init_state *init=enemy->b.entry.init;
 const float z=r202_ai_case==0?12.0f:r202_ai_case==1?6.0f:-6.0f;
 const float xyz[]={0,0,z};const float origin[]={0,0,0};
 memcpy(enemy->entry.object.view.alias_f0,origin,12);memcpy(p+0x630,origin,12);
 memcpy(player->view.alias_f0,xyz,12);memcpy(player->view.bytes+0x630,xyz,12);
 put(p+0x104,0);put(p+0x2f4,0);put(p+0x16c4,0);put(p+0x16c0,0);put(p+0x1734,0);
 put(p+0x16d8,0);put(p+0x5f4,0);put(p+0x16e0,300);put(p+0x16d4,word(p+0x16d4)&~0x08000000u);
 put(p+0x16d0,word(p+0x16d0)|0x200000u);p[0x17c3]=0;
 gh_enemy202_move move={0};C(!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&
  !gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_bytes);
 fprintf(stderr,"R202 AI case%d status%u pc%X state%X sub%u d%X\n",r202_ai_case,status,move.frontier,word(p+0x2f4),move.substate67_stage,word(p+0x618));
 C(!status&&move.original_returned&&p[0x2f5]==(r202_ai_case==0?0xb:r202_ai_case==1?6:8));
 (void)init;
 if(r202_ai_case==0){
  unsigned frames=0;for(;frames<100&&p[0x2f5]==0xb;++frames){
   move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&
    !gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets));
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_bytes);
   if(status){fprintf(stderr,"R202 run frame%u pc%X state%X row%zX sample%X\n",frames,move.frontier,word(p+0x2f4),enemy->motion.motion.motion.offset,word(p+0x440));break;}
   C(move.original_returned);
  }
  fprintf(stderr,"R202 run end frames%u status%u pc%X state%X\n",frames,status,move.frontier,word(p+0x2f4));
  C(status==GH_ACTOR_MOTION_UNSUPPORTED&&frames==4&&move.frontier==0x2cb418&&word(p+0x2f4)==0x10b00u);
  const gh_actor_motion *run=&enemy->motion.motion;
  C(run->original_call.complete&&run->original_call.release_previous&&run->original_call.blend_frames==10&&
   run->motion.offset==word(enemy->entry.resource.bytes+0x1934)&&run->sequence_offset==word(enemy->entry.resource.bytes+0x1938)&&
   run->sequence_pending&&run->pending_sound.sequence_owner==run&&run->pending_sound.bank==1);
  fprintf(stderr,"R202 run genuine first voice logical%u/%X record%zu\n",run->pending_sound.bank,(unsigned)(uint16_t)run->pending_sound.program,run->pending_sound.sequence_record_index);
  const gh_game_mt paused_rng=init->random;uint8_t *paused=malloc(enemy->entry.object.view.size);C(paused);memcpy(paused,p,enemy->entry.object.view.size);
  for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_bytes)==status&&move.frontier==0x2cb418&&
    !memcmp(&paused_rng,&init->random,sizeof(paused_rng))&&!memcmp(paused,p,enemy->entry.object.view.size));free(paused);
  if(r202_ai_after_run_pause)r202_ai_after_run_pause(&move,enemy,player,room,&areas,elf,elf_bytes,opacity,cloth,pivot,targets);
  C(!gh_scene_at_units_release(&areas));return;
 }
 move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&
  !gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets));
 status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_bytes);
 fprintf(stderr,"R202 AI next%d status%u pc%X state%X pair%zX/%zX sub%u\n",r202_ai_case,status,move.frontier,word(p+0x2f4),enemy->motion.motion.motion.offset,enemy->motion.motion.sequence_offset,move.substate67_stage);
 C(!status&&move.original_returned);
 const gh_actor_motion *m=&enemy->motion.motion;const size_t row=r202_ai_case==1?0x1908:
  m->motion.offset==word(enemy->entry.resource.bytes+0x1924)?0x1924:0x192c;
 C(m->original_call.complete&&m->motion.offset==word(enemy->entry.resource.bytes+row)&&
  m->sequence_offset==word(enemy->entry.resource.bytes+row+4)&&m->original_call.blend_frames==(r202_ai_case==1?10u:5u)&&
  m->original_call.release_previous==(r202_ai_case==1)&&!m->original_call.flags);

 /* Real registration/resource and original invocation mutations are denied. */
 const uint64_t generation=enemy->entry.resource.source.generation;--enemy->entry.resource.source.generation;
 C(!gh_actor_motion_r202_entry_owner(&m->b));enemy->entry.resource.source.generation=generation;
 const uint32_t runtime=word(p+0x564);put(p+0x564,0x250);C(!gh_actor_motion_r202_entry_owner(&m->b));put(p+0x564,runtime);
 C(!gh_scene_at_units_release(&areas));
 puts("PASS R202 genuine EMS AI choice/native walk-or-turn C1/owner negatives");
}
