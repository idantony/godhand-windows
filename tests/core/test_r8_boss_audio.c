#include "se_voice.h"
#include "core_bundle.h"
#include "sound_control.h"
#include "adx.h"
#include "game_actor_model.h"
#include "game_scene_tables.h"
#include "game_effect_create.h"
#include "game_ray_static.h"
#include <fenv.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expr) do { \
    if (!(expr)) { fprintf(stderr,"line %d: %s\n",__LINE__,#expr); exit(1); } \
} while (0)


typedef struct {
    size_t frames,nonzero;
    uint64_t hash;
    float gain,right_gain;
    unsigned active,stops,channels;
    size_t loop_first,loop_frames;
} recorded_voice;

static struct {
    recorded_voice voices[192];
    unsigned count,fail_next;
} transport;

static uint64_t pcm_hash(const int16_t *pcm,size_t frames)
{
    uint64_t hash=UINT64_C(14695981039346656037);
    for(size_t i=0;i<frames;i++){
        const uint16_t word=(uint16_t)pcm[i];
        hash=(hash^(word&255u))*UINT64_C(1099511628211);
        hash=(hash^(word>>8))*UINT64_C(1099511628211);
    }
    return hash;
}

static gh_voice_status record_play(gh_audio_output *output,const gh_adpcm_pcm *pcm,
    uint32_t rate,float left,float right,uint32_t *handle,unsigned channels)
{
    CHECK(output==(gh_audio_output *)&transport&&pcm&&pcm->samples&&pcm->frames&&rate==48000);
    if(transport.fail_next){transport.fail_next=0;return GH_VOICE_PLATFORM;}
    CHECK(transport.count<sizeof(transport.voices)/sizeof(transport.voices[0]));
    transport.voices[transport.count]=(recorded_voice){
        .frames=pcm->frames,.hash=pcm_hash(pcm->samples,pcm->frames*channels),
        .gain=left,.right_gain=right,.active=1,.channels=channels,
        .loop_first=pcm->loop_first,.loop_frames=pcm->loop_frames
    };
    for(size_t i=0;i<pcm->frames*channels;i++)transport.voices[transport.count].nonzero+=pcm->samples[i]!=0;
    *handle=++transport.count;
    return GH_VOICE_OK;
}

gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *output,const gh_adpcm_pcm *pcm,
    uint32_t rate,float left,float right,uint32_t *handle)
{
    return record_play(output,pcm,rate,left,right,handle,1);
}

gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output *output,const gh_adpcm_pcm *pcm,
    uint16_t pitch,float left,float right,uint32_t *handle)
{
    CHECK(pcm->loop_first==815u*28u&&pcm->loop_frames==814u*28u&&pitch==1365);
    return record_play(output,pcm,48000,left,right,handle,1);
}

gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output *output,const gh_adpcm_pcm *pcm,
    uint32_t rate,float left,float right,uint32_t *handle)
{
    return record_play(output,pcm,rate,left,right,handle,2);
}

gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *output,uint32_t handle,int *active,uint64_t *played)
{
    CHECK(output==(gh_audio_output *)&transport&&handle&&handle<=transport.count);
    const recorded_voice *voice=transport.voices+handle-1;
    *active=(int)voice->active;
    *played=*active?1u:voice->frames;
    return GH_VOICE_OK;
}

gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *output,uint32_t handle)
{
    CHECK(output==(gh_audio_output *)&transport&&handle&&handle<=transport.count);
    recorded_voice *voice=transport.voices+handle-1;
    ++voice->stops;
    voice->active=0;
    return GH_VOICE_OK;
}

gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *output,uint32_t handle,float left,float right)
{
    CHECK(output==(gh_audio_output *)&transport&&handle&&handle<=transport.count);
    transport.voices[handle-1].gain=left;
    transport.voices[handle-1].right_gain=right;
    return GH_VOICE_OK;
}

gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *output,uint32_t handle,
    uint16_t target,uint16_t submitted)
{
    (void)output;(void)handle;(void)target;(void)submitted;
    return GH_VOICE_UNSUPPORTED;
}

static gh_se_voice_engine *new_engine(const gh_audio_registry *registry,gh_disc *disc,
    const gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    gh_se_voice_engine *voices=NULL;
    gh_se_mix mix;
    CHECK(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
    CHECK(!gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices));
    CHECK(!gh_se_voice_bind_origin_seh(voices,NULL,0));
    uint32_t handle=99;
    CHECK(gh_se_voice_request_origin(voices,2,0x32,-1,-1,0,0,&handle)==GH_VOICE_UNSUPPORTED&&
        !handle&&gh_se_voice_frontier(voices)==0x2cb8a0);
    CHECK(!gh_se_voice_bind_external_adx(voices,disc,control,elf,elf_bytes));
    CHECK(!gh_se_voice_finish_external_adx(voices));
    CHECK(gh_se_voice_request_origin(voices,2,0x32,-1,-1,0,0,&handle)==GH_VOICE_UNSUPPORTED&&!handle);
    CHECK(!gh_se_voice_bind_external_adx(voices,disc,control,elf,elf_bytes));
    return voices;
}

static uint32_t request(gh_se_voice_engine *voices,int16_t program)
{
    uint32_t handle=0;
    gh_voice_status status=gh_se_voice_request_origin(voices,2,program,-1,-1,0,0,&handle);
    if(status)fprintf(stderr,"origin %x status %d frontier %x\n",program,status,gh_se_voice_frontier(voices));
    CHECK(!status&&handle);
    return handle;
}

static gh_se_voice_info voice_info(const gh_se_voice_engine *voices,uint32_t handle)
{
    gh_se_voice_info result;
    CHECK(!gh_se_voice_query(voices,handle,&result));
    return result;
}

static void check_gain(uint32_t native,float gain)
{
    CHECK(native&&native<=transport.count&&fabsf(transport.voices[native-1].gain-gain)<0.000001f);
}

static uint8_t *read_asset(gh_disc *disc,const char *path,size_t *size)
{
    size_t index;
    gh_disc_entry entry;
    CHECK(!gh_disc_find(disc,path,&index)&&!gh_disc_entry_at(disc,index,&entry));
    uint8_t *bytes=malloc((size_t)entry.size);
    CHECK(bytes&&!gh_disc_read(disc,index,0,bytes,(size_t)entry.size));
    *size=(size_t)entry.size;
    return bytes;
}

typedef struct {
    int16_t program;
    unsigned row,member,channels,first_channel;
    uint32_t offset,bytes,frames;
} gate_clip_case;

static uint64_t reference_clip_hash(gh_audio_registry *registry,gh_disc *disc,
    const void *elf,size_t elf_bytes,const char *archive,int16_t bank,const gate_clip_case *test,
    uint32_t loop_start,uint32_t loop_end)
{
    gh_sound_span afd;
    uint64_t offset,bytes;
    size_t index;
    CHECK(!gh_audio_external_sample(registry,bank,test->row,&afd,&offset,&bytes)&&afd.size==32&&
          afd.data[2]==test->member&&offset==test->offset&&bytes==test->bytes);
    CHECK(!gh_disc_find(disc,archive,&index));
    uint8_t *encoded=malloc((size_t)bytes);
    CHECK(encoded&&!gh_disc_read(disc,index,offset,encoded,(size_t)bytes));
    gh_adx_key key;
    gh_adx_decoder *decoder;
    gh_adx_info clip;
    CHECK(!gh_adx_key_from_elf(elf,elf_bytes,&key)&&!gh_adx_open(encoded,(size_t)bytes,&key,&decoder));
    CHECK(!gh_adx_inspect(decoder,&clip)&&clip.channels==test->channels&&
          clip.sample_count==test->frames&&clip.loop_enabled==(loop_end!=0));
    if(loop_end)CHECK(clip.loop_start==loop_start&&clip.loop_end==loop_end);
    int16_t *samples=malloc((size_t)clip.sample_count*clip.channels*sizeof(*samples));
    CHECK(samples);
    size_t frames;
    const gh_adx_error status=clip.channels==2?gh_adx_decode(decoder,samples,clip.sample_count,&frames):
        gh_adx_decode_mono(decoder,samples,clip.sample_count,&frames);
    CHECK(!status&&frames==clip.sample_count);
    if(clip.channels==2){
        size_t distinct=0;
        for(size_t i=0;i<frames;i++)distinct+=samples[i*2]!=samples[i*2+1];
        CHECK(distinct>10000);
    }
    const uint64_t expected=pcm_hash(samples,frames*clip.channels);
    gh_adx_close(decoder);
    free(samples);
    free(encoded);
    return expected;
}


static void check_room(gh_audio_registry*registry,gh_disc*disc,gh_sound_control*control,const void*elf,size_t elf_bytes,unsigned room,const gate_clip_case*clip)
{
 char ses_path[32],archive[32];snprintf(ses_path,sizeof ses_path,"se/r%03x.ses",room);snprintf(archive,sizeof archive,"se/r%03x.afs",room);
 size_t ses_bytes;uint8_t*ses=read_asset(disc,ses_path,&ses_bytes);gh_audio_token token;
 CHECK(!gh_audio_commit_se_with_external_index(registry,2,ses,ses_bytes,disc,&token)&&gh_audio_token_complete(registry,token));
 const uint64_t expected=reference_clip_hash(registry,disc,elf,elf_bytes,archive,2,clip,0,0);
 gh_se_voice_engine*voices=new_engine(registry,disc,control,elf,elf_bytes);uint32_t rejected=99;
 CHECK(gh_se_voice_request_origin(voices,2,0x3d,-1,-1,0,0,&rejected)==GH_VOICE_UNSUPPORTED&&!rejected&&gh_se_voice_frontier(voices)==0x2cb8a0);
 CHECK(gh_se_voice_request_origin(voices,2,0x3c,0,-1,0,0,&rejected)==GH_VOICE_UNSUPPORTED&&!rejected);
 char room_path[32];snprintf(room_path,sizeof room_path,"st8/r%03x.dat",room);
 size_t room_bytes;uint8_t *raw=read_asset(disc,room_path,&room_bytes);gh_bundle pack;gh_bundle_entry seh;
 CHECK(!gh_bundle_open(raw,room_bytes,&pack)&&!gh_bundle_find(&pack,"SEH",0,&seh));
 CHECK(seh.size==128&&seh.bytes[8]==1&&seh.bytes[9]==1);
 CHECK(!gh_se_voice_bind_origin_seh(voices,seh.bytes,seh.size));
 const unsigned start=transport.count;const uint32_t first=request(voices,0x3c);CHECK(voice_info(voices,first).pending&&gh_se_voice_external_adx_nodes(voices)==1);
 CHECK(gh_se_voice_finish_external_adx(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x324ac8);
 transport.fail_next=1;CHECK(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&gh_se_voice_frontier(voices)==0x374df8&&transport.count==start&&voice_info(voices,first).pending);
 CHECK(!gh_se_voice_update(voices)&&transport.count==start+1);gh_se_voice_info info=voice_info(voices,first);
 CHECK(!info.pending&&info.channel==48&&info.sample_slot==0&&info.native_voice==start+1&&info.rate==48000&&info.pitch_q12==4096);
 recorded_voice*one=transport.voices+start;CHECK(one->channels==2&&one->frames==clip->frames&&one->hash==expected&&one->nonzero&&!one->loop_frames);fprintf(stderr,"R%03X gain %.9g master%08X cat%08X\n",room,one->gain,control->gain_bits[1],control->gain_bits[4]);check_gain(info.native_voice,.707945764f);
 const uint32_t second=request(voices,0x3c);CHECK(second&&second!=first&&gh_se_voice_external_adx_nodes(voices)==2);CHECK(!gh_se_voice_update(voices)&&transport.count==start+2&&voice_info(voices,second).channel==49);
 const uint32_t third=request(voices,0x3c);CHECK(!gh_se_voice_update(voices));
 if(room==0x803){CHECK(transport.count==start+2&&!voice_info(voices,third).native_voice&&!transport.voices[start].stops&&!transport.voices[start+1].stops);}
 else{CHECK(transport.count==start+3&&voice_info(voices,third).native_voice==start+3&&voice_info(voices,third).channel==48&&transport.voices[start].stops==1);}
 for(unsigned i=start;i<transport.count;i++){CHECK(transport.voices[i].hash==expected&&transport.voices[i].frames==clip->frames);transport.voices[i].active=0;}
 CHECK(!gh_se_voice_update(voices)&&!gh_se_voice_update(voices)&&!gh_se_voice_bank_nodes(voices,2)&&!gh_se_voice_external_adx_nodes(voices)&&!gh_se_voice_finish_external_adx(voices));gh_se_voice_destroy(voices);
 /* Mutate each meaningful descriptor word on a committed copy. No wrong
  * shape may acquire a queue handle or touch the recording endpoint. */
 const uint32_t section=(uint32_t)ses[16]|(uint32_t)ses[17]<<8|(uint32_t)ses[18]<<16|(uint32_t)ses[19]<<24;
 const uint32_t table=(uint32_t)ses[section+4]|(uint32_t)ses[section+5]<<8|(uint32_t)ses[section+6]<<16|(uint32_t)ses[section+7]<<24;
 const size_t program=section+table+0x3c*48;const unsigned before_bad=transport.count;
 for(unsigned lane=1;lane<12;lane++){uint8_t*bad=malloc(ses_bytes);CHECK(bad);memcpy(bad,ses,ses_bytes);bad[program+lane*4]^=1;CHECK(!gh_audio_commit_se_with_external_index(registry,2,bad,ses_bytes,disc,&token));free(bad);
  voices=new_engine(registry,disc,control,elf,elf_bytes);rejected=99;CHECK(gh_se_voice_request_origin(voices,2,0x3c,-1,-1,0,0,&rejected)==GH_VOICE_UNSUPPORTED&&!rejected&&gh_se_voice_frontier(voices)==0x2cdff0&&!gh_se_voice_external_adx_nodes(voices)&&transport.count==before_bad);gh_se_voice_destroy(voices);
 }
 /* AFD codec mutation keeps a valid bank/directory but must fail before ADX decode. */
 uint8_t*bad=malloc(ses_bytes);CHECK(bad);memcpy(bad,ses,ses_bytes);const uint32_t afd=(uint32_t)bad[24]|(uint32_t)bad[25]<<8|(uint32_t)bad[26]<<16|(uint32_t)bad[27]<<24;bad[afd+16+8]^=1;
 CHECK(!gh_audio_commit_se_with_external_index(registry,2,bad,ses_bytes,disc,&token));free(bad);voices=new_engine(registry,disc,control,elf,elf_bytes);const uint32_t held=request(voices,0x3c);
 for(unsigned retry=0;retry<2;retry++)CHECK(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x373298&&voice_info(voices,held).pending&&transport.count==before_bad);
 gh_se_voice_destroy(voices);free(raw);free(ses);printf("PASS R%03X2:3C stereo frames%u PCM%016llX retry/zero-age/priority/11descriptor+AFD negatives/stop-drain\n",room,clip->frames,(unsigned long long)expected);
}
int main(int argc,char**argv)
{
 CHECK(argc==2&&!fesetround(FE_TONEAREST));gh_disc*disc;gh_audio_registry*registry;CHECK(!gh_disc_open(argv[1],&disc)&&!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));gh_sound_control control={0};CHECK(!gh_sound_control_from_startup(&control,disc,registry));const size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elf_bytes);CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
 const gate_clip_case clips[]={{0x3c,0,0,2,48,2048,296698,263680},{0x3c,0,0,2,48,2048,486202,432128},{0x3c,0,0,2,48,2048,467770,415744}};
 for(unsigned i=0;i<3;i++)check_room(registry,disc,&control,elf,elf_bytes,0x803+i,clips+i);
 free(elf);gh_audio_registry_destroy(registry);gh_disc_close(disc);return 0;
}
