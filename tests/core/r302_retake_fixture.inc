#include "game_enemy_damage.h"
#include "game_hitarea_internal.h"
static unsigned r302_retake_enabled,r302_retake_sample=8,r302_retake_clear;
static gh_actor_motion_status r302_retake_release(void *context,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{unsigned slot=0;const gh_effect_status status=gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot);return status?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;}

typedef struct {gh_actor_attached_sound adapter;unsigned direct,seq;int block;} r302_retake_audio;
static gh_actor_motion_status r302_retake_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *h,uint32_t *pc)
{
 r302_retake_audio *a=opaque;if(q->sequence_owner)a->seq++;else{C(gh_enemy_r302_square_sound_request(q->model,q));a->direct++;if(a->block){a->block=0;*h=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}}
 return gh_actor_attached_sound_motion(&a->adapter,q,h,pc);
}
static void r302_retake_probe(gh_disc *disc,gh_enemy_actor *e,gh_title_player_view *player,const gh_enemy_actor_bindings *b,
 const gh_scene_nearcheck *nav,gh_scene_at_manager *at,const gh_bundle *room_bundle,const gh_object_opacity_environment *opacity,
 const gh_room_state *room,const gh_cloth_step_bindings *cloth,gh_player_shared_vector *pivot,const uint8_t *elf,size_t elf_bytes)
{
 uint8_t *p=e->entry.object.view.bytes;gh_game_init_state *init=e->entry.b.init;gh_hitarea_object *body=&e->hitareas.units[0];gh_actor_motion *m=&e->motion.motion;
 C(word(p+0x2f4)==0x11500&&word(p+0x548)==2000u*0x10001u&&!m->step_stage);memset(&em52_pcm,0,sizeof(em52_pcm));
 /* Genuine NoSE startup: absent EM52 bank resolves to -1. No empty sound
  * callback, no output device, and no PCM equivalence claim for this test. */
 gh_audio_registry *registry=NULL;gh_se_voice_engine *voices=NULL;gh_enemy_se_banks *banks=NULL;
 gh_sound_control control={0};gh_sound_scene scene={0};gh_dvd_jobs dvd={0};gh_se_mix mix={0};r302_retake_audio audio={0};
 gh_dvd_jobs_init(&dvd,disc);C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&!gh_sound_control_from_startup(&control,disc,registry));
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&em52_audio_identity,&mix,&voices));
 const gh_enemy_se_bindings sb={.control=&control,.registry=registry,.disc=disc,.dvd=&dvd,.default_heap=b->entry.room_heap,.room_heap=b->entry.room_heap,.voices=voices};
 C(!gh_enemy_se_banks_from_startup(&sb,&banks)&&!gh_sound_scene_from_startup(&scene,&control,registry));int32_t bank=-2;C(!gh_enemy_se_resolve_002cb418(banks,0x252,&bank)&&bank==-1);
 const gh_actor_attached_sound_bindings ab={voices,&control,&scene,b->entry.work,&init->random};C(!gh_actor_attached_sound_bind(&audio.adapter,&ab));
 gh_effect_release_bindings release={.effects=e->entry.b.effects,.esp=e->entry.b.effects->esp_storage,.emitters=e->entry.b.effects->emitter_storage,.esp_bytes=0x100180,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=e->entry.b.effects};
 const gh_motion_effect_consumer old_effect=m->b.effect;void *old_context=m->b.context;m->b.effect=r302_retake_release;m->b.context=&release;
 gh_enemy_se_banks *old_banks=e->entry.b.banks;e->entry.b.banks=banks;e->b.entry.banks=banks;m->b.sound=r302_retake_sound;m->b.sound_context=&audio;
 while(m->sequence_time<(float)r302_retake_sample){int ended=0;uint32_t pc=0;C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);}
 const unsigned mask=word(p+0x3ac)&65535u;C(mask==(r302_retake_sample==20?0x900u:0x800u));
 /* Isolated actual published Take caller seam. Keep full native Init HP,
  * stage only reported expired cooldown and PL00 skill/typed kind. */
 put(p+0x54c,0);const uint32_t action=word(player->bytes+0x2f4),kind=word(player->bytes+0x2fe);
 put(player->bytes+0x2f4,0x10b00);put(player->bytes+0x2fe,(kind&0xffff0000u)|0x100);
 uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old=*source;
 *source=player;put(body->bytes+0x40,0);put(body->bytes+0x44,0x70064);put(body->bytes+0x4c,3);put(body->bytes+0x60,3);
 C(gh_enemy_r302_square_take(e,player,0));
 for(unsigned bad=0;bad<8;bad++){
  const uint64_t gen=e->entry.resource.source.generation;const uint16_t flags=(uint16_t)mask;const size_t candidate=m->original_call.candidate_offset;const float sample=m->sequence_time;
  if(!bad)put(body->bytes+0x4c,4);if(bad==1)*source=NULL;if(bad==2)e->entry.resource.source.generation++;
  if(bad==3)m->original_call.candidate_offset+=4;if(bad==4)put(p+0x3ac,mask^0x40u);if(bad==5)player->bytes[0x2ff]=0;
  if(bad==6)m->sequence_time+=1;if(bad==7)p[0x17bd]=1;
  C(!gh_enemy_r302_square_take(e,player,0));
  const gh_game_mt no_draw=init->random;const uint16_t hp_before=(uint16_t)(p[0x54a]|p[0x54b]<<8);uint8_t heat_before[sizeof(init->heat)];memcpy(heat_before,init->heat,sizeof(heat_before));
  gh_enemy202_hit_call denied={0};uint32_t denied_pc=0;C(gh_enemy202_hit_0020a178(&denied,e,player,1,&denied_pc)==GH_ACTOR_MOTION_UNSUPPORTED&&denied_pc==0x20a178&&!denied.phase&&
   (unsigned)(p[0x54a]|p[0x54b]<<8)==hp_before&&!memcmp(&no_draw,&init->random,sizeof(no_draw))&&!memcmp(heat_before,init->heat,sizeof(heat_before)));
  put(body->bytes+0x4c,3);*source=player;e->entry.resource.source.generation=gen;m->original_call.candidate_offset=candidate;memcpy(p+0x3ac,&flags,2);put(player->bytes+0x2fe,(kind&0xffff0000u)|0x100);m->sequence_time=sample;p[0x17bd]=2;
 }
 if(r302_retake_clear){const uint16_t one=1;memcpy(p+0x17ca,&one,2);}
 gh_enemy202_hit_call hit={0};uint32_t pc=0;const gh_game_mt mt=init->random;
 gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,e,player,1,&pc);const unsigned power=(mask&0x100u)&&!r302_retake_clear?6:3;
 fprintf(stderr,"REAL A15 sample%u Square3: status%u pc%X phase%u hp%u saved%u state%X flags%X MT%u->%u\n",r302_retake_sample,result,pc,hit.phase,(unsigned)(p[0x54a]|p[0x54b]<<8),word(p+0x17ac),word(p+0x2f4),mask,mt.index,init->random.index);
 C(!result&&hit.reacted&&hit.phase==5&&(word(p+0x548)>>16)==2000-power&&word(p+0x17ac)==2000&&word(p+0x17b4)==power&&word(p+0x2f4)==(power==6?0x101u:1u)&&gh_enemy_r302_square_take(e,player,1));
 C(gh_enemy_r302_critical_post(m->b.model)==(power==6));
 if(power==6){
  put(p+0x17b4,3);C(!gh_enemy_r302_critical_post(m->b.model));put(p+0x17b4,6);
  m->sequence_time+=1;C(!gh_enemy_r302_critical_post(m->b.model));m->sequence_time-=1;
  C(gh_enemy_r302_critical_post(m->b.model));
 }
 gh_game_mt expected_mt=mt;uint32_t mt_word;for(unsigned i=0;i<(power==6?0u:2u);i++)C(!gh_game_mt_next_0030f348(&expected_mt,&mt_word));C(!memcmp(&expected_mt,&init->random,sizeof(expected_mt)));
 C(!gh_enemy202_hit_stun_0028ed28(e,&pc));audio.block=1;unsigned frames=0,paused=0;const unsigned hp=2000-power;
 for(;frames<150;frames++){
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,nav)&&!gh_enemy202_move_bind_scene_jump(&move,at,room_bundle)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot));
  result=gh_enemy202_move_00208be0(&move,e,player,elf,elf_bytes);
  if(result&&move.frontier==0x2cba48&&move.state1_phase==8){
   C(!paused++);const gh_game_mt pending=init->random;const uint32_t motion_offset=(uint32_t)m->motion.offset;
   audio.block=1;result=gh_enemy202_move_00208be0(&move,e,player,elf,elf_bytes);C(result&&move.frontier==0x2cba48&&!memcmp(&pending,&init->random,sizeof(pending))&&m->motion.offset==motion_offset);
   result=gh_enemy202_move_00208be0(&move,e,player,elf,elf_bytes);C(m->motion.offset==motion_offset);
   gh_game_mt resumed_mt=pending;uint32_t mt_value;for(unsigned i=0;i<(power==6?3u:1u);i++)C(!gh_game_mt_next_0030f348(&resumed_mt,&mt_value));C(!memcmp(&resumed_mt,&init->random,sizeof(resumed_mt)));
  }
  if(result||!frames||!(word(p+0x2f4)&255u))fprintf(stderr,"R302 RETAKE Move%u status%u pc%X state%X stage%u phase%u row%X flags%X\n",frames,result,move.frontier,word(p+0x2f4),move.state1_phase,p[0x2f6],move.reaction_resource_offset,word(p+0x3ac)&65535u);
  C(!result&&move.original_returned&&(word(p+0x548)>>16)==hp&&word(p+0x17b4)==power);
  if(!(word(p+0x2f4)&255u))break;
 }
 C(frames<150&&paused&&audio.direct==3&&!em52_pcm.plays);
 m->b.effect=old_effect;m->b.context=old_context;m->b.sound=NULL;m->b.sound_context=NULL;C(!gh_actor_attached_sound_abort(&audio.adapter));e->entry.b.banks=old_banks;e->b.entry.banks=old_banks;
 C(!gh_enemy_se_banks_destroy(banks));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 memcpy(body->bytes,packet,sizeof(packet));*source=old;put(player->bytes+0x2f4,action);put(player->bytes+0x2fe,kind);
 fprintf(stderr,"PASS real fullHP R302 A15 Square3→%u loss, original normal/strong Move %u frames to AI%X; true NoSE branch,8negatives\n",power,frames,word(p+0x2f4));
}
