#include "game_actor_motion_r302_death.h"
static unsigned r302_death_choice;
#ifdef GH_TEST_R302_DEATH_FX
#include "r302_death_fx_fixture.inc"
#endif
#ifdef GH_TEST_R302_DEATH_PCM
#include "r302_death_pcm_fixture.inc"
#endif
/* The hit/HP debit belongs to the damage fixture. Here its observed result
 * is the input, after a real own24F4 C1 sampled26 times. No sound is faked. */
static void verify_r302_death(
#if defined(GH_TEST_R302_DEATH_PCM)||defined(GH_TEST_R302_DEATH_FX)
 gh_disc *disc,gh_game_scene_tables *actors,gh_heap *heap,
#endif
 gh_enemy_actor *enemy,const gh_title_player_view *player,const uint8_t *elf,size_t elf_bytes,
 const gh_room_state *room,const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,gh_game_effects *effects,uint8_t *esp,uint8_t *emit)
{
#ifdef GH_TEST_R302_DEATH_FX
 (void)actors;(void)heap;
#endif
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *p=enemy->entry.object.view.bytes;uint32_t pc=0;
 gh_effect_release_bindings release={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 m->b.effect=stage2_release_weapon_effect;m->b.context=&release;m->b.sound=NULL;
 put(p+0x2f4,0x6b00);gh_actor_motion_call source={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&source,m,&m->b,word(m->b.resource+0x24f4),word(m->b.resource+0x24f8),0,10,0,1)&&
  !gh_actor_motion_call_step_002a8578(&source)&&source.complete);p[0x2f6]=1;
 for(unsigned i=0;i<26;i++){int ended=0;C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
  !gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc));}
 C(word(p+0x430)==0x41d00000&&!m->sequence_stage&&!m->sequence_pending);
 put(p+0x2f4,2);put(p+0x548,word(p+0x548)&65535u);put(p+0x17ac,1);put(p+0x17b4,3);put(p+0x54c,0);put(p+0x770,0);
 C(gh_r302_death_ledger(m));
 const gh_actor_motion saved_motion=*m;uint8_t *saved=malloc(enemy->entry.object.view.size);C(saved);memcpy(saved,p,enemy->entry.object.view.size);
 const gh_game_mt stable=enemy->entry.b.init->random;const uint64_t epoch=enemy->entry.resource.source.generation;
 for(unsigned bad=0;bad<9;bad++){
  if(!bad)m->original_call.candidate_offset+=4;if(bad==1)m->original_call.release_previous=0;if(bad==2)enemy->entry.resource.source.generation++;
  if(bad==3)put(p+0x17ac,0);if(bad==4)put(p+0x17b4,4);if(bad==5)p[0x2f7]=1;if(bad==6)p[0x17c3]=1;
  if(bad==7)put(p+0x548,word(p+0x548)|0x10000u);if(bad==8)enemy->entry.initialize.model.occurrence=1;
  gh_enemy202_move denied={.stage=8,.dispatch_pc=0x25e600};
  C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
    (denied.frontier==0x25e600||denied.frontier==0x208be0)&&!denied.death_phase&&!memcmp(&stable,&enemy->entry.b.init->random,sizeof(stable)));
  enemy->entry.resource.source.generation=epoch;enemy->entry.initialize.model.occurrence=0;*m=saved_motion;memcpy(p,saved,enemy->entry.object.view.size);
 }
 unsigned seed=0;gh_game_mt expected;uint32_t draw=0;
 do{
  gh_game_mt_seed_0030f2b0(&expected,++seed);C(!gh_game_mt_next_0030f348(&expected,&draw));
  if((draw&1u)!=r302_death_choice)continue;
#ifdef GH_TEST_R302_DEATH_PCM
  /* Cover both recorded voice variants on the original second draw. */
  gh_game_mt next=expected;uint32_t alt;C(!gh_game_mt_next_0030f348(&next,&alt));
  if((alt&1u)!=r302_death_choice)continue;
#endif
  break;
 }while(1);
 gh_game_mt_seed_0030f2b0(&enemy->entry.b.init->random,seed);const size_t row=0x1338+8*r302_death_choice;
 gh_enemy202_move death={.stage=8,.dispatch_pc=0x25e600};C(!gh_enemy202_move_bind_room_state(&death,room)&&!gh_enemy202_move_bind_opacity(&death,opacity)&&!gh_enemy204_move_bind_springs(&death,cloth,pivot));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&death,enemy,player,elf,elf_bytes);
 if(death.frontier!=0x2cba48)fprintf(stderr,"R302death e%u pc%X d%u row%X state%X\n",status,death.frontier,death.death_phase,death.reaction_resource_offset,word(p+0x2f4));
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&death.frontier==0x2cba48&&death.death_phase==4&&death.reaction_resource_offset==row&&
  gh_r302_bound_death(m)&&m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==5&&
  m->motion.offset==word(m->b.resource+row)&&m->sequence_offset==word(m->b.resource+row+4)&&!memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
 const uint64_t raw=hash(p,enemy->entry.object.view.size);C(gh_enemy202_move_00208be0(&death,enemy,player,elf,elf_bytes)==status&&
  death.frontier==0x2cba48&&raw==hash(p,enemy->entry.object.view.size)&&!memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
 fprintf(stderr,"PASS R302 actualEMS0/24F4 sample26 -> row%zX/1MT/release1/9deny/samecursor local8 missing-provider pause\n",row);
#ifdef GH_TEST_R302_DEATH_PCM
 check_r302_death_pcm(disc,actors,heap,&death,enemy,player,elf,elf_bytes,row);
#elif defined(GH_TEST_R302_DEATH_FX)
 verify_r302_death_fx(disc,enemy,player,elf,elf_bytes,room,opacity,cloth,pivot,&release,&death);
#else
 /* A separate native sampler component takes the original25EC50 input.
  * The missing local8 above stays uncompleted; this is not an audio bypass
  * or a claim that the Move reached this phase on its own. */
 p[0x2f6]=1;p[0x434]|=8;const gh_actor_motion before_sample=*m;const uint32_t sample=word(p+0x430);
 m->original_call.release_previous=0;int ended=0;
 C(gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&word(p+0x430)==sample);
 *m=before_sample;C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&word(p+0x430)==0x3f800000);
 fprintf(stderr,"PASS R302 exact death C1 bit8 sampler/altered release denied/native sample1; local8 still unresolved\n");
#endif
 m->b.effect=NULL;m->b.context=NULL;free(saved);
}
