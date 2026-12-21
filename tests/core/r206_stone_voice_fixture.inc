/* Dedicated device-free transport. Positive requests come only from the
 * real35E frame producer; this probe's listener inputs are explicitnumeric
 * reference inputs, not a claim of a complete gameplay sound scene. */
#include "se_voice.h"
#include "audio_startup.h"
#include "game_actor_attached_sound.h"
typedef struct{size_t frames;uint64_t hash;uint8_t live;} r206_pcm;
static r206_pcm r206_pcm_rows[32];static unsigned r206_pcm_count;static max_align_t r206_audio_identity;
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output*o,const gh_adpcm_pcm*p,uint32_t rate,float l,float r,uint32_t*h)
{
 C(o==(gh_audio_output*)&r206_audio_identity&&p&&p->samples&&p->frames&&!p->loop_frames&&rate>=1000&&l>=0&&r>=0&&r206_pcm_count<32);
 uint64_t hash=UINT64_C(14695981039346656037);unsigned nonzero=0;for(size_t i=0;i<p->frames;i++){const uint16_t n=(uint16_t)p->samples[i];nonzero+=n!=0;hash=(hash^(n&255))*UINT64_C(1099511628211);hash=(hash^(n>>8))*UINT64_C(1099511628211);}C(nonzero);
 r206_pcm_rows[r206_pcm_count]=(r206_pcm){p->frames,hash,1};*h=++r206_pcm_count;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output*o,uint32_t h,int*a,uint64_t*p){C(o==(gh_audio_output*)&r206_audio_identity&&h&&h<=r206_pcm_count);*a=r206_pcm_rows[h-1].live;*p=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output*o,uint32_t h){C(o==(gh_audio_output*)&r206_audio_identity&&h&&h<=r206_pcm_count);r206_pcm_rows[h-1].live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output*o,uint32_t h,float l,float r){C(o==(gh_audio_output*)&r206_audio_identity&&h&&h<=r206_pcm_count&&l>=0&&r>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output*o,uint32_t h,uint16_t a,uint16_t b){C(o==(gh_audio_output*)&r206_audio_identity&&h&&h<=r206_pcm_count&&a&&b);return GH_VOICE_OK;}
typedef struct{gh_audio_registry*registry;gh_se_voice_engine*voices;gh_om_factory*factory;gh_game_scene_tables*tables;gh_game_mt*mt;uint32_t flags[2],handles[4];unsigned seen[4],draws;int enabled,checked,epoch_checked;const gh_actor_model*attached_model;} r206_voice_context;
static r206_voice_context r206_voice;
static unsigned r206_voice_slot(int program){C(program==0x2d||program==0x30||program==0x91||program==0x92);return program==0x2d?0:program==0x30?1:program==0x91?2:3;}
static gh_voice_status r206_voice_probe(void*opaque,const float position[4],int check,gh_se_attached_environment*out,uint32_t*pc)
{
 r206_voice_context*c=opaque;(void)position;(void)check;*pc=0;
 *out=(gh_se_attached_environment){.output_mode=1,.gain64_bits=0x3f800000,.gain68_bits=0x3f800000,.gain68_known=1,.se_level_q8=0x5a00,
  .listener_matrix_d0={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000},
  .sound_flags_ac=c->flags,.sound_flags_b0=c->flags+1,.scene_tables=c->tables};return GH_VOICE_OK;
}
static gh_voice_status r206_voice_draw(void*opaque,uint32_t*word,uint32_t*pc){r206_voice_context*c=opaque;c->draws++;*pc=0;return gh_game_mt_next_0030f348(c->mt,word)?GH_VOICE_ARGUMENT:GH_VOICE_OK;}
static void r206_voice_open(gh_disc*disc,const gh_bundle*room,gh_om_factory*factory,gh_game_scene_tables*tables,gh_game_mt*mt)
{
 C(!r206_voice.registry);memset(&r206_voice,0,sizeof(r206_voice));r206_pcm_count=0;memset(r206_pcm_rows,0,sizeof(r206_pcm_rows));
 r206_voice.factory=factory;r206_voice.tables=tables;r206_voice.mt=mt;gh_bundle_entry seh={0};int seh_status=gh_bundle_find(room,"SEH",0,&seh);C(seh_status==GH_BUNDLE_OK||seh_status==GH_BUNDLE_NOT_FOUND);
 C(!gh_audio_registry_create(&r206_voice.registry)&&!gh_audio_startup_load(r206_voice.registry,disc));size_t n;uint8_t*ses=load(disc,"se/r206.ses",&n);C(n==153136);gh_audio_token token;
 C(!gh_audio_commit_se_with_external_index(r206_voice.registry,2,ses,n,disc,&token)&&gh_audio_token_complete(r206_voice.registry,token));free(ses);
 gh_se_mix mix;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));mix.output_mode=1;
 C(!gh_se_voice_create(r206_voice.registry,(gh_audio_output*)&r206_audio_identity,&mix,&r206_voice.voices)&&
  !gh_se_voice_bind_pitch_reference(r206_voice.voices,disc)&&!gh_se_voice_bind_origin_seh(r206_voice.voices,seh.bytes,seh.size));
 const unsigned slots[]={7,8,11,12},sizes[]={10000,7056,8800,13424};
 for(unsigned i=0;i<4;i++){gh_sound_span descriptor,tail;gh_adpcm_pcm pcm={0};C(!gh_audio_sample_at(r206_voice.registry,2,slots[i],&descriptor,&tail)&&
   !gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.source_bytes==sizes[i]&&pcm.frames==sizes[i]/16*28&&!pcm.loop_frames);gh_audio_pcm_release(&pcm);}
}
static gh_actor_motion_status r206_voice_sound(void*opaque,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 r206_voice_context*c=opaque;C(c==&r206_voice&&q&&gh_om35e_sound_request(q->model,q));
 if(!c->enabled){*pc=0x2cba48;*handle=0;return GH_ACTOR_MOTION_UNSUPPORTED;}
 const gh_game_mt before=*c->mt;const unsigned slot=r206_voice_slot(q->program);
 if(!c->checked){
  gh_motion_sound_request copied=*q;uint32_t refused=0;
  C(gh_se_voice_request_attached_sequence(c->voices,c,&copied,q->model,-1,2,q->program,0,0,r206_voice_probe,c,r206_voice_draw,c,&refused,&copied)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(c->voices)==0x2cbf78&&!refused&&!gh_se_voice_attached_reservations(c->voices));
  gh_sound_span descriptor,tail;C(!gh_audio_sample_at(c->registry,2,7,&descriptor,&tail));const uint32_t rate=w(descriptor.data+4),wrong=16001;memcpy((uint8_t*)descriptor.data+4,&wrong,4);
  C(gh_se_voice_request_attached_sequence(c->voices,c,q,q->model,-1,2,q->program,0,0,r206_voice_probe,c,r206_voice_draw,c,&refused,q)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(c->voices)==0x35fc&&!refused&&gh_se_voice_attached_reservations(c->voices)==1);
  memcpy((uint8_t*)descriptor.data+4,&rate,4);c->checked=1;
 }
 gh_voice_status status=gh_se_voice_request_attached_sequence(c->voices,c,q,q->model,-1,2,q->program,0,0,r206_voice_probe,c,r206_voice_draw,c,handle,q);
 *pc=status?gh_se_voice_frontier(c->voices):0;if(status)fprintf(stderr,"R206 direct%X status%d pc%X\n",q->program,status,*pc);
 C(!memcmp(&before,c->mt,sizeof(before))&&!c->draws);
 if(!status){c->attached_model=q->model;c->seen[slot]++;if(*handle)c->handles[slot]=*handle;}
 return !status?GH_ACTOR_MOTION_OK:status==GH_VOICE_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}
static gh_object_step_status r206_voice_origin(void*opaque,int16_t bank,int16_t program,uint32_t*pc)
{
 r206_voice_context*c=opaque;C(c==&r206_voice&&bank==2);const gh_actor_model*m=gh_om35e_origin_source(c->factory,program);C(m&&gh_om35e_origin_request(m,program));
 if(!c->enabled){*pc=0x2cb8a0;return GH_OBJSTEP_UNSUPPORTED;}
 uint32_t h=0,refused=0;C(gh_se_voice_request_origin(c->voices,2,program,-1,-1,0,0,&refused)==GH_VOICE_UNSUPPORTED&&!refused);
 const gh_game_mt before=*c->mt;gh_voice_status status=gh_se_voice_request_om35e_origin(c->voices,m,program,&h);
 *pc=status?gh_se_voice_frontier(c->voices):0;if(status)fprintf(stderr,"R206 origin%X status%d pc%X\n",program,status,*pc);
 C(!memcmp(&before,c->mt,sizeof(before)));if(!status){const unsigned slot=r206_voice_slot(program);c->seen[slot]++;if(h)c->handles[slot]=h;}
 return !status?GH_OBJSTEP_OK:status==GH_VOICE_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;
}
static void r206_voice_flush(void)
{
 r206_voice_context*c=&r206_voice;const gh_game_mt before=*c->mt;
 if(!c->epoch_checked&&c->attached_model&&c->handles[0]){
  const gh_om_factory*f=NULL;const gh_om_object*owner=gh_om35ef_registered_owner(c->attached_model,&f);C(owner&&f==c->factory);
  gh_om_object*o=(gh_om_object*)owner;const uint64_t generation=o->resource.source.generation;const unsigned native_before=r206_pcm_count;
  o->resource.source.generation++;
  C(gh_se_voice_update(c->voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(c->voices)==0x2ce588&&r206_pcm_count==native_before&&!memcmp(&before,c->mt,sizeof(before)));
  o->resource.source.generation=generation;c->epoch_checked=1;
 }
 gh_voice_status e=gh_se_voice_update(c->voices);
 if(e)fprintf(stderr,"R206 voice flush%d pc%X\n",e,gh_se_voice_frontier(c->voices));C(!e&&!memcmp(&before,c->mt,sizeof(before)));
 for(unsigned i=0;i<4;i++)if(c->handles[i]){gh_se_voice_info info;C(!gh_se_voice_query(c->voices,c->handles[i],&info)&&!info.pending&&info.native_voice&&info.native_voice<=r206_pcm_count&&info.bank==2&&info.frames==r206_pcm_rows[info.native_voice-1].frames);fprintf(stderr,"R206_PCM program%X frames%u hash%016llX pitch%u\n",info.program,info.frames,(unsigned long long)r206_pcm_rows[info.native_voice-1].hash,info.pitch_q12);}
}
static void r206_voice_resume(gh_om_frame_state*frame,gh_om_factory*factory,const gh_object_move_request*q,gh_boot_work*work)
{
 r206_voice.enabled=1;uint32_t pc=0;gh_object_step_status e=gh_om_frame_move(frame,factory,q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
 if(e)fprintf(stderr,"R206 resume e%d pc%X action%u physics%u\n",e,pc,frame->om35e.action_stage,frame->om35e.phase);
 C(!e&&frame->complete);r206_voice.enabled=0;r206_voice_flush();
}
static void r206_voice_close(void)
{
 C(r206_voice.seen[0]&&r206_voice.seen[1]&&r206_voice.seen[2]&&r206_voice.seen[3]&&r206_voice.checked&&r206_voice.epoch_checked&&r206_pcm_count>=4&&!r206_voice.draws);
 C(!gh_se_voice_abort_attached_owner(r206_voice.voices,&r206_voice));gh_se_voice_destroy(r206_voice.voices);gh_audio_registry_destroy(r206_voice.registry);r206_voice.registry=NULL;
 puts("PASS R206 real35E 2D+30 attached/direct and91+92 origin, exact pendingphysics producers, realSES+AFD/native finitePCM, copiedrequest+sample+pendingepoch refusal/retry, sameframe resume/noMT/no device");
}
