/* Consumer fixture only: a real descriptor/prepared PCM packet already
 * admitted at2CE588. It does not manufacture an actor birth certificate. */
#include "se_voice.c"
#include "game_actor_attached_sound.h"
#include <windows.h>
#include <stdio.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t *test_load(gh_disc *d,const char *path,size_t *n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t *p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
typedef struct {gh_se_attached_environment env;unsigned calls;} reverb_probe;
static gh_voice_status test_probe(void *opaque,const float position[4],int check,gh_se_attached_environment *env,uint32_t *frontier)
{reverb_probe *p=opaque;(void)position;C(check==0||check==1);++p->calls;*env=p->env;*frontier=0;return GH_VOICE_OK;}
static uint64_t test_hash(const void *data,size_t bytes){const uint8_t *p=data;uint64_t n=UINT64_C(14695981039346656037);for(size_t i=0;i<bytes;i++)n=(n^p[i])*UINT64_C(1099511628211);return n;}
static void prepare_packet(gh_se_voice_engine *s,struct voice *v,const uint8_t descriptor[48],reverb_probe *probe)
{
 *v=(struct voice){.used=1,.next=-1,.source_owner=probe,.probe=test_probe,.probe_context=probe,
  .flags18=5,.flags1c=5,.requested_bank=0,.requested_program=0x52,.part_index=-1,
  .info={.original_handle=1,.bank=0,.program=0x53,.pending=1,.channel=NONE,.position_mode=0,.stop_current=0x7f00}};
 memcpy(v->descriptor,descriptor,48);v->group_first=descriptor[6];v->group_count=descriptor[7]+1;v->priority=descriptor[8];v->replace_equal=(descriptor[0xe]&0x20)!=0;
 const gh_voice_status ready=prepare_pcm(s,0,0x53,descriptor,v);
 if(ready)fprintf(stderr,"PCM status%u pc%X\n",ready,s->frontier);C(!ready&&v->pcm.frames==9702&&v->info.rate==14000);
}
int main(int argc,char **argv)
{
 C(argc==2);gh_disc *disc=NULL;C(!gh_disc_open(argv[1],&disc));size_t bytes;uint8_t *raw=test_load(disc,"st5/r504.dat",&bytes);gh_bundle room;gh_bundle_entry seh;
 C(!gh_bundle_open(raw,bytes,&room)&&!gh_bundle_find(&room,"SEH",0,&seh));float position[3]={0,0,0};uint8_t wet=0;C(!gh_actor_sound_reverb_002cae10(&seh,position,&wet)&&wet==1);
 gh_audio_effect_config config={0};C(!gh_audio_effect_config_from_disc(&config,disc)&&!gh_audio_effect_select_002ca390(&config,w(seh.bytes+0x10))&&!gh_audio_effect_publish_00374b00(&config));
 gh_audio_registry *registry=NULL;C(!gh_audio_registry_create(&registry));uint8_t *ses=test_load(disc,"se/core.ses",&bytes);gh_audio_token token;C(!gh_audio_commit_se(registry,0,ses,bytes,&token));free(ses);
 uint8_t descriptor[48];C(!gh_audio_get_program(registry,0,0x53,0,descriptor)&&h(descriptor+4)==58&&w(descriptor+0x20)==5&&h(descriptor+0xc)==0);
 gh_audio_output *output=NULL;int32_t native=0;C(!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0));gh_se_mix mix;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 gh_se_voice_engine *s=NULL;C(!gh_se_voice_create(registry,output,&mix,&s)&&!gh_se_voice_bind_effect_config(s,&config)&&!gh_se_voice_bind_pitch_reference(s,disc));s->sequence.disc=disc;
 reverb_probe probe={.env={.gain64_bits=0x3f800000,.se_level_q8=0x5a00,.output_mode=1,.reverb=wet}};
 prepare_packet(s,s->voices,descriptor,&probe);s->head=0;
 const uint64_t pcm=test_hash(s->voices[0].pcm.samples,s->voices[0].pcm.frames*2);
 gh_voice_status updated=gh_se_voice_update(s);fprintf(stderr,"consumer status%u pc%X pending%u native%u wet%u flags%X group%u,%u\n",updated,s->frontier,s->voices[0].info.pending,s->voices[0].info.native_voice,s->voices[0].wet_selection_known,s->voices[0].wet_selection.descriptor_flags0c,s->voices[0].group_first,s->voices[0].group_count);
 C(!updated&&!s->voices[0].info.pending&&s->voices[0].info.native_voice&&s->voices[0].wet_selection_known&&s->voices[0].wet_selection.descriptor_flags0c==1&&!memcmp(s->voices[0].descriptor,descriptor,48));
 const unsigned age=s->voices[0].age,ee_age=s->voices[0].ee_age;gh_audio_effect_record pending=config.pending[0];uint16_t pitch_before,pitch_after;C(!gh_se_voice_pitch_state(s,&pitch_before));
 config.pending[0].type=7;config.pending[0].lookup_value=config.lookup[7];
 C(gh_se_voice_update(s)==GH_VOICE_UNSUPPORTED&&s->frontier==0x374b00&&s->voices[0].age==age&&s->voices[0].ee_age==ee_age&&!gh_se_voice_pitch_state(s,&pitch_after)&&pitch_before==pitch_after);config.pending[0]=pending;C(!gh_se_voice_update(s));
 const unsigned core=s->voices[0].info.channel/24;C(core==1);
 const uint32_t wet_frames=s->voices[0].info.frames;const uint16_t wet_pitch=s->voices[0].info.pitch_q12,wet_level=s->voices[0].info.level_q14;float wet_left,wet_right;C(!gh_audio_output_voice_gain_query(output,s->voices[0].info.native_voice,&wet_left,&wet_right));
 gh_audio_reverb_observation observed;const uint64_t deadline=GetTickCount64()+3000;
 do{C(!gh_audio_output_reverb_observe(output,core,&observed));if(observed.input_nonzero&&observed.wet_nonzero)break;Sleep(1);}while(GetTickCount64()<deadline);
 C(observed.input_nonzero&&observed.wet_nonzero);gh_se_voice_destroy(s);Sleep(40);C(!gh_audio_output_reverb_observe(output,core,&observed));const uint64_t input_before=observed.input_nonzero;
 C(!gh_se_voice_create(registry,output,&mix,&s)&&!gh_se_voice_bind_pitch_reference(s,disc));probe.env.reverb=0;probe.calls=0;prepare_packet(s,s->voices,descriptor,&probe);s->head=0;
 C(test_hash(s->voices[0].pcm.samples,s->voices[0].pcm.frames*2)==pcm&&!gh_se_voice_update(s)&&!s->voices[0].wet_selection_known&&s->voices[0].info.native_voice);
 C(s->voices[0].info.frames==wet_frames&&s->voices[0].info.pitch_q12==wet_pitch&&s->voices[0].info.level_q14==wet_level);float dry_left,dry_right;C(!gh_audio_output_voice_gain_query(output,s->voices[0].info.native_voice,&dry_left,&dry_right)&&dry_left==wet_left&&dry_right==wet_right);
 Sleep(40);C(!gh_audio_output_reverb_observe(output,core,&observed)&&observed.input_nonzero==input_before);gh_se_voice_destroy(s);
 gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);gh_disc_close(disc);free(raw);
 puts("PASS qa12402 consumer packet actualCORE53/sample58/9702preparedframes, realR504 SEH/type4, 2CE588 policy -> hardware-link bus -> actualIXAPO wet output; source descriptor immutable; originaldry PCM hash/send unchanged");return 0;
}
