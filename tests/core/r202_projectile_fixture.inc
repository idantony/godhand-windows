#include "game_om_initialize.h"
#include "game_om300_retire.h"
static unsigned r202_projectile_core8;static const gh_room_state *r202_projectile_room;
static gh_actor_motion_status r202_projectile_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 (void)opaque;gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(q,&proof)&&gh_actor_motion_bound_r202_ranged(q->sequence_owner,0));
 if(q->bank==1){int32_t bank=-2;C(!gh_enemy_se_resolve_002cb418(r202_melee_banks,0x251,&bank)&&bank==-1);*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;}
 C(!q->bank&&q->program==8);gh_actor_motion_status status=gh_actor_attached_sound_motion(&r202_next_adapter,q,handle,pc);if(status)return status;
 C(!gh_se_voice_update(r202_next_voices));gh_se_voice_info info={0};C(!gh_se_voice_query(r202_next_voices,*handle,&info)&&!info.pending&&info.native_voice&&info.frames);r202_projectile_core8++;return GH_ACTOR_MOTION_OK;
}
static void r202_projectile_after_fx(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;uint32_t pc=0;
 r202_next_audio(b,elf,elf_size);motion->b.sound=r202_projectile_sound;r202_projectile_core8=0;
 size_t size=0;uint8_t *be=load(r202_next_disc,"om/ombe.dat",&size);gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 C(size==992&&!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,b->entry.room_heap)&&
  !gh_game_objects_add_pinned_001fece0(objects,0x3be,be,size,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x3be,be,size));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,b->actors,b->entry.room_heap));
 gh_om_initializer_bindings ib={.work=b->entry.work,.packet_heap=b->entry.packet_heap,.fog_rgb=b->entry.fog_rgb,.init=b->entry.init,
  .shapes=&b->shapes,.dynamic=&dynamic,.player=player,.elf=elf,.elf_bytes=elf_size};uint8_t serial=1;
 gh_om_factory factory={0};const gh_om_factory_bindings fb={.pools=b->entry.pools,.work=b->entry.work,.room_state=r202_projectile_room,.objects=objects,.room_objects=objects,.factory_serial=&serial,.initializer=&ib};
 C(!gh_om_factory_bind(&factory,&fb,2));gh_effect_create_bindings impact=*b->spawn_effect;impact.model=motion->b.model;
 gh_enemy202_move move={0};gh_actor_motion_status status=GH_ACTOR_MOTION_OK;unsigned tick=0;
 for(;tick<80;tick++){
  move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_impact(&move,&impact)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&
   !gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets));move.projectile_factory=&factory;
  status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(status)break;C(move.original_returned&&word(raw+0x2f4)==0x12300u);
 }
 fprintf(stderr,"R202 projectile t%u e%u pc%X serial%u objects%zu raw%X flags%X sample%X core8%u\n",tick,status,move.frontier,serial,factory.count,word(raw+0x2f4),r202_opening_half(raw+0x3ac),word(raw+0x430),r202_projectile_core8);
 C(tick<80&&status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x3066d0&&factory.count==1&&serial==2&&r202_projectile_core8==1);
 gh_om_object *object=factory.objects;gh_om3be_state *state=(gh_om3be_state*)object->initialization;
 C(object->registered&&object->view.size==0x630&&object->resource.kind==0x3be&&state->stage==7&&state->common.model.ready&&
  state->attack_created&&state->contact_created&&state->shooter==&enemy->entry.object.view&&word(object->view.bytes+0x610)==0&&
  gh_om3be_r202_em50_launch_source(&enemy->entry));
 const gh_game_mt mt=b->entry.init->random;uint8_t saved[0x630];memcpy(saved,object->view.bytes,sizeof(saved));
 for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==status&&move.frontier==0x3066d0&&
  serial==2&&factory.count==1&&!memcmp(saved,object->view.bytes,sizeof(saved))&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
 const size_t candidate=motion->original_call.candidate_offset;const float time=motion->sequence_time;const uint64_t generation=enemy->entry.resource.source.generation;const uint32_t flags=word(raw+0x3ac);
 for(unsigned bad=0;bad<7;bad++){
  if(!bad)motion->original_call.candidate_offset+=4;if(bad==1)motion->original_call.release_previous=0;
  if(bad==2)--enemy->entry.resource.source.generation;if(bad==3)motion->sequence_time=0;if(bad==4)raw[0x2f7]=1;
  if(bad==5)raw[0x3ac]=0;if(bad==6)motion->sequence_stage=1;
  gh_om_runtime_create denied={0};gh_om_object *out=NULL;C(gh_om_factory_create_r202_em50_3be(&factory,&denied,&enemy->entry,&out)==GH_PLACE_UNSUPPORTED&&
   !denied.bound&&!out&&serial==2&&factory.count==1&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
  motion->original_call.candidate_offset=candidate;motion->original_call.release_previous=1;enemy->entry.resource.source.generation=generation;
  motion->sequence_time=time;motion->sequence_stage=0;raw[0x2f7]=0;put(raw+0x3ac,flags);
 }
 C(gh_om3be_r202_em50_launch_source(&enemy->entry));
 C(!gh_om_factory_release(&factory));C(!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc));
 C(!gh_scene_dynamic_release(&dynamic));gh_game_objects_destroy(objects);free(be);r202_melee_next_audio_close();
 fprintf(stderr,"PASS R202 23 source/3BE constructor+registration+Init/realCORE8/C1 timed source/7negatives/stableA8:F boundary/partial-native-abort\n");
}
