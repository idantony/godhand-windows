/* Optional ISO component following the real collision/HP/selector fixture.
 * Native PL00 MD/TM3, actual old SEQ release, C1 mix1 and every pose sample.
 * Direct hurt-voice and vibration consumers are unit contracts, not PCM/device
 * claims; absent input/body services remain explicit component boundaries. */
#include "game_actor_motion_step.h"
#include "game_actor_sequence.h"
typedef struct {grab_release_probe native;unsigned voices,steps;uint16_t cue;int pause;} om307_reaction_probe;
static gh_actor_motion_status om307_reaction_step_sound(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 om307_reaction_probe *f=opaque;gh_sequence_sound_proof proof;
 C(r->sequence_owner==&f->native.motion&&gh_actor_motion_sequence_sound_proof(r,&proof)&&
   !proof.source_bank&&!proof.variations&&
   (proof.source_program==0x1e||proof.source_program==0x46||proof.source_program==0x4a));
 ++f->steps;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status om307_reaction_sound(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 om307_reaction_probe *f=opaque;C(!r->bank&&(r->program==0xcf||r->program==0xd0));
 if(f->voices)C(f->cue==r->program);else f->cue=(uint16_t)r->program;
 ++f->voices;*handle=0;*pc=0x2cba48;
 if(f->pause){f->pause=0;return GH_ACTOR_MOTION_UNSUPPORTED;}
 return GH_ACTOR_MOTION_OK;
}
static gh_player_frame_status om307_reaction_sample(void *opaque,const gh_player_motion_request *r,
 int *ended,uint32_t *pc)
{
 om307_reaction_probe *f=opaque;C(r->model==f->native.bindings.model);
 return gh_actor_motion_step_00157c18(&f->native.motion,*r->rate,GH_STATIC_BINARY32_REFERENCE,ended,pc)?
  GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static void om307_player_native_reaction(const char *iso,gh_game_title_player *player,
 const gh_player_frame_bindings *source,unsigned hp)
{
 gh_disc *disc;C(!gh_disc_open(iso,&disc));size_t rn,pn,cn;
 uint8_t *room_bytes=grab_release_load(disc,"st1/r100.dat",&rn);
 uint8_t *pl=grab_release_load(disc,"pl/pl00.dat",&pn);
 uint8_t *core=grab_release_load(disc,"etc/core.dat",&cn);gh_disc_close(disc);
 gh_bundle room,bundle;gh_bundle_entry md,tm;
 C(!gh_bundle_open(room_bytes,rn,&room)&&!gh_bundle_open(pl,pn,&bundle)&&
   !gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&tm));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&
   !gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_actor_model model={0};int original;uint8_t *p=player->view.bytes;
 C(w(p+0x2f4)==0x101&&(w(p+0x548)>>16)==hp);
 put(p+0x2fc,0x01000000); /* Original PL00 factory identity, as in the receipt. */
 C(gh_actor_model_initialize_00149738(&model,&player->view,source->work,&pools,&md,&tm,0,0,
   GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,source->elf,source->elf_bytes));
 om307_reaction_probe probe={.pause=1,.native={.effects={.effects=effects,.esp=esp,.esp_bytes=0x100180,
   .emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects}}};
 probe.native.bindings=(gh_actor_motion_bindings){.model=&model,.resource=pl,.resource_bytes=pn,
   .work=source->work,.ik_globals=&ik,.effect=grab_release_effect,.context=&probe.native,
   .save=source->save,.save_binding_known=1,.sound=om307_reaction_step_sound,.sound_context=&probe};
 put(p+0x5a8,0x3f800000);p[0x570]=p[0x571]=255;
 C(!gh_actor_motion_begin_initial_00157568(&probe.native.motion,&probe.native.bindings,w(pl+0x28),w(pl+0x2c)));
 gh_game_mt expected=source->init->random;uint32_t clip_draw,voice_draw;
 C(!gh_game_mt_next_0030f348(&expected,&clip_draw)&&!gh_game_mt_next_0030f348(&expected,&voice_draw));
 const size_t rows[]={0x148,0x150,0x4ec,0x4f4};const size_t row=rows[clip_draw&3u];
 const float rate=1;uint8_t vibration[32][16]={{0}};
 gh_player_frame_bindings b=*source;b.model=&model;b.resource=pl;b.resource_bytes=pn;b.rate=&rate;
 b.initialize_motion=grab_release_begin;b.advance_motion=om307_reaction_sample;b.motion_context=&probe;
 b.damage_sound=om307_reaction_sound;b.damage_sound_context=&probe;b.damage_vibration_rows=vibration;
 gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x11aaa0};
 unsigned retries=0;gh_player_frame_status status;
 do{status=gh_game_player_frame_00108ab0(&frame,&b);C(++retries<8);}while(frame.frontier==0x306200);
 C(status&&frame.frontier==0x2cba48&&frame.hurt_phase==3&&probe.voices==1&&
   probe.cue==((voice_draw&1u)?0xcf:0xd0)&&probe.native.call.complete&&
   probe.native.motion.original_call.complete&&probe.native.motion.original_call.release_previous&&
   probe.native.motion.original_call.blend_frames==1&&probe.native.motion.motion.offset==w(pl+row)&&
   probe.native.motion.sequence_offset==w(pl+row+4)&&!memcmp(&expected,&source->init->random,sizeof(expected)));
 status=gh_game_player_frame_00108ab0(&frame,&b);
 C(probe.voices==2&&frame.hurt_phase>=10&&!probe.native.motion.step_stage&&
   (w(p+0x548)>>16)==hp&&!memcmp(&expected,&source->init->random,sizeof(expected)));
 unsigned ticks=1;
 while(w(p+0x2f4)&&ticks++<128){
  frame=(gh_game_player_frame){.b=b,.bound=1,.stage=15,.state_entry=0x11aaa0};
  status=gh_game_player_frame_00108ab0(&frame,&b);
  if(frame.hurt_phase<10)fprintf(stderr,"OM307_REACTION tick%u status%u pc%08X phase%u sample%08X\n",
    ticks,status,frame.frontier,frame.hurt_phase,w(p+0x430));
  C(frame.hurt_phase>=10&&!probe.native.motion.step_stage&&(w(p+0x548)>>16)==hp&&
    !memcmp(&expected,&source->init->random,sizeof(expected)));
 }
 C(ticks<128&&!w(p+0x2f4)&&probe.voices==2&&probe.steps);
 model.motion_owner=NULL;C(!gh_actor_model_release(&model));gh_effect_create_forget_on_owner_destroy(effects);
 free(effects);free(esp);free(emitters);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(core);free(pl);free(room_bytes);
 printf("PASS OM307 committed Take ->PL00 real MD0 row%zX C1 mix1 ->%u consecutive native samples ->idle, two original MT, voice retry/no second HP write\n",row,ticks);
}
