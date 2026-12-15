/* 11CEE8's PL00 animation outlives its live EM20 lender's 2705D8 return.
 * Component inputs use the observed idle lender; native C1 and every sampled
 * frame/SEQ record are executed. Sound callbacks here test their contract,
 * not PCM (the held-voice fixture separately exercises the actual backend). */
#include "game_actor_motion_call.h"
typedef struct { gh_actor_motion *motion; unsigned cues; } devil_hold_sample_probe;
static gh_actor_motion_status devil_hold_sample_sound(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 devil_hold_sample_probe *f=opaque;gh_sequence_sound_proof proof;
 CHECK(gh_actor_motion_sequence_sound_proof(r,&proof)&&!proof.source_bank&&
   proof.source_program==(f->cues?0x11c:0xd1)&&!proof.variations&&!proof.source_flags);
 ++f->cues;*handle=f->cues;*pc=0;return GH_ACTOR_MOTION_OK;
}
static gh_player_frame_status devil_hold_sample(void *opaque,const gh_player_motion_request *r,int *ended,uint32_t *pc)
{
 devil_hold_sample_probe *f=opaque;
 CHECK(r->model==f->motion->b.model);
 return gh_actor_motion_step_00157c18(f->motion,*r->rate,GH_STATIC_BINARY32_REFERENCE,ended,pc)?
   GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status devil_hold_exit(void *opaque,const gh_player_frame_bindings *b,uint32_t *pc)
{ (void)opaque;(void)b;*pc=0;return GH_PLAYER_FRAME_OK; }
static int check_devil_hold_continuation(gh_enemy_ems *owner,gh_enemy_entry *entry,
 gh_game_title_player *player,gh_actor_model *model,gh_game_collision_solids *solids,
 const gh_object_view *pl,const void *elf,size_t elf_size,int lethal)
{
 uint8_t *p=player->view.bytes,*e=entry->object.view.bytes;
 uint8_t saved[GH_TITLE_PLAYER_BYTES],enemy[0x1944];memcpy(saved,p,sizeof(saved));memcpy(enemy,e,sizeof(enemy));
 uint8_t heat[sizeof(entry->b.init->heat)],save[GH_CORE_SAVE_BYTES];
 memcpy(heat,entry->b.init->heat,sizeof(heat));memcpy(save,entry->b.save.bytes,sizeof(save));
 const uint32_t work_flags=entry->b.work->flags;
 const gh_actor_model old_model=*model;const gh_game_mt random=entry->b.init->random;
 uint8_t *parts=malloc((size_t)model->part_count*0x220);CHECK(parts);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+(size_t)i*0x220,model->parts[i].bytes,0x220);
 gh_motion_ik_globals ik={0};CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
 memcpy(p+0x2f4,&(uint32_t){0x00010d01},4);memcpy(p+0x694,&entry->handle,4);
 memcpy(p+0x570,&(uint16_t){0xffff},2);memcpy(p+0x5a8,&(float){1},4);
 gh_actor_motion motion={.b={.model=model,.work=entry->b.work},.bound=1,.complete=1};
 gh_actor_motion_bindings mb={.model=model,.work=entry->b.work,.resource=entry->resource.bytes,
  .resource_bytes=entry->resource.size,.ik_globals=&ik,.borrowed_resource_owner=&entry->initialize.model.model,
  .borrowed_resource_entry=entry,.borrowed_resource_pools=entry->b.pools,.borrowed_resource_handle=entry->handle};
 devil_hold_sample_probe sample={.motion=&motion};mb.sound=devil_hold_sample_sound;mb.sound_context=&sample;
 gh_actor_motion_call call={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&mb,
  word(entry->resource.bytes+0x1da0),word(entry->resource.bytes+0x1da4),0,0,0,1));
 CHECK(!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&motion.original_call.complete);
 /* An AI selector is not part of the original player phase1 continuation. */
 memcpy(e+0x2f4,&(uint32_t){0},4);CHECK(gh_actor_motion_bound_devil_hold(&motion));
 const float rate=1;devil_selector_d_fixture stop={.player=player,.resource=&entry->resource};
 gh_player_frame_bindings b={.player=player,.init=entry->b.init,.work=entry->b.work,.enemies=owner,
  .current_player=&player->view,.model=model,.solids=solids,.grab_attacker=&entry->object.view,
  .grab_resource=entry->resource,.resource=pl->bytes,.resource_bytes=pl->size,.rate=&rate,
  .save=entry->b.save,.elf=elf,.elf_bytes=elf_size,.grab_camera=devil_selector_d_camera,.motion_context=&stop};
 gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x11cee8,.hurt_phase=5};
 CHECK(gh_game_player_frame_00108ab0(&frame,&b)&&frame.frontier==0x124ec0&&stop.cameras==1);
 CHECK(gh_game_player_frame_00108ab0(&frame,&b)&&frame.frontier==0x124ec0&&stop.cameras==2);
 const gh_actor_motion good=motion;const gh_object_view resource=entry->resource;
 for(unsigned bad=0;bad<14;bad++){
  motion=good;entry->resource=resource;memcpy(p+0x694,&entry->handle,4);
  if(bad==0)motion.original_call.complete=0;
  if(bad==1)motion.original_call.release_previous=0;
  if(bad==2)motion.original_call.resource++;
  if(bad==3)motion.original_call.candidate_offset+=4;
  if(bad==4)motion.original_call.blend_frames=1;
  if(bad==5)motion.original_call.start_frame_bits=0x3f800000;
  if(bad==6)motion.original_call.flags=2;
  if(bad==7)motion.b.borrowed_resource_handle++;
  if(bad==8)motion.b.borrowed_resource_pools=NULL;
  if(bad==9)motion.b.borrowed_resource_owner=NULL;
  if(bad==10)entry->resource.source.generation++;
  if(bad==11)motion.sequence_offset+=4;
  if(bad==12)memset(p+0x694,0,4);
  if(bad==13)p[0x2f6]=0;
  uint8_t before[GH_TITLE_PLAYER_BYTES];memcpy(before,p,sizeof(before));
  gh_game_player_frame rejected={.b=b,.bound=1,.stage=15,.state_entry=0x11cee8,.hurt_phase=5};
  CHECK(gh_game_player_frame_00108ab0(&rejected,&b)&&rejected.frontier==0x11cee8&&
   !memcmp(before,p,sizeof(before))&&stop.cameras==2&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
  p[0x2f6]=1;
 }
 motion=good;entry->resource=resource;memcpy(p+0x694,&entry->handle,4);
 /* Native held clip, including both authored sound cues, still runs after
  * the owner returned idle. The enclosing body service is deliberately absent. */
 b.motion_context=&sample;b.advance_motion=devil_hold_sample;b.damage_camera_exit=devil_hold_exit;
 b.damage_sound=devil_selector_d_sound;b.damage_sound_context=&stop;
 b.death_fade=devil_selector_d_death;b.damage_context=&stop;stop.dead=lethal;
 entry->b.work->flags&=~8u;
 uint8_t vibration[32][16]={{0}};b.damage_vibration_rows=vibration;
 memcpy(b.save.bytes+0x1c,&(uint16_t){4500},2);b.save.bytes[0x1f]=1;
 memset(entry->b.init->heat,0,sizeof(entry->b.init->heat));
 memcpy(entry->b.init->heat,&(float){100},4);
 memcpy(p+0x548,&(uint32_t){(lethal?1u:100u)<<16|100u},4);memcpy(e+0x76c,&(float){1},4);
 memcpy(p+0x15b0,&(uint32_t){1},4);unsigned ticks=0,after_hit=0;
 while(word(p+0x2f4)==0x00010d01&&ticks++<128){
  gh_game_player_frame next={.b=b,.bound=1,.stage=15,.state_entry=0x11cee8,.hurt_phase=6};
  gh_player_frame_status status=gh_game_player_frame_00108ab0(&next,&b);
  if(next.frontier==0x2cba48){
   fprintf(stderr,"DEVIL_HOLD damage phase%u sounds%u hp%u pending%d kind%u\n",next.hurt_phase,stop.sounds,death_half(p+0x54a),next.pending_damage,next.pending_damage_kind);
   CHECK(next.hurt_phase==11&&stop.sounds==1&&death_half(p+0x54a)==(lethal?0:55));
   uint8_t once[sizeof(entry->b.init->heat)];memcpy(once,entry->b.init->heat,sizeof(once));
   status=gh_game_player_frame_00108ab0(&next,&b);
   if(lethal){
    CHECK(status==GH_PLAYER_FRAME_UNSUPPORTED&&next.frontier==0x2ca718&&next.hurt_phase==12&&
      stop.deaths==1&&!(death_half(p+0x434)&8)&&!death_half(p+0x54a));
    status=gh_game_player_frame_00108ab0(&next,&b);
    CHECK(stop.deaths==2&&(death_half(p+0x434)&8)&&!word(p+0x15b0));
    /* The flag cannot be carried by a live player, unconsumed damage,
     * another lender or a different sequence. No rejected step may advance. */
    for(unsigned bad=0;bad<4;bad++){
     const gh_actor_motion held=motion;
     const uint32_t handle=entry->handle;
     if(bad==0)memcpy(p+0x54a,&(uint16_t){1},2);
     if(bad==1)memcpy(p+0x15b0,&(uint32_t){1},4);
     if(bad==2)memcpy(p+0x694,&(uint32_t){handle+1},4);
     if(bad==3)motion.original_call.candidate_offset+=4;
     uint8_t before[GH_TITLE_PLAYER_BYTES];memcpy(before,p,sizeof(before));
     int ended=0;uint32_t pc=0;
     CHECK(gh_actor_motion_step_00157c18(&motion,rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)==
       GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x157c18&&!ended&&!motion.step_stage&&
       !memcmp(before,p,sizeof(before))&&!memcmp(&random,&entry->b.init->random,sizeof(random)));
     motion=held;memset(p+0x54a,0,2);memset(p+0x15b0,0,4);memcpy(p+0x694,&handle,4);
    }
   }
   CHECK(stop.sounds==2&&death_half(p+0x54a)==(lethal?0:55)&&!memcmp(once,entry->b.init->heat,sizeof(once)));
  }
  if(next.stage<16)fprintf(stderr,"DEVIL_HOLD tick%u status%u pc%08X sample%08X phase%u\n",ticks,status,next.frontier,word(p+0x430),next.hurt_phase);
  CHECK(next.stage>=16&&!motion.step_stage&&!motion.sequence_stage);
  if(stop.sounds==2)after_hit++;
  if(lethal&&(entry->b.work->flags&8u)){
   CHECK(next.motion_ended);
   break;
  }
 }
 CHECK(ticks<128&&after_hit>1&&word(p+0x2f4)==(lethal?0x00010d01u:0x401u)&&
  !!(entry->b.work->flags&8u)==lethal&&stop.deaths==(lethal?2u:0u)&&
  sample.cues==2&&stop.sounds==2&&death_half(p+0x54a)==(lethal?0:55)&&
  !memcmp(&random,&entry->b.init->random,sizeof(random)));
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
 free(parts);*model=old_model;memcpy(p,saved,sizeof(saved));memcpy(e,enemy,sizeof(enemy));
 memcpy(entry->b.init->heat,heat,sizeof(heat));memcpy(entry->b.save.bytes,save,sizeof(save));entry->b.work->flags=work_flags;
 puts(lethal?"PASS held PL00 lethal D6, fade retry, four invalid death samples rejected and original end flag/fullMT":
  "PASS live EMS Devil idle lender: original C1 held PL00 clip to exit, D1/11C, camera/damage retries and one HP write, fourteen provenance refusals/fullMT");
 return 0;
}
