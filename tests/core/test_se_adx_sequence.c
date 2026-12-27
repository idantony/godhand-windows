#include "se_voice.h"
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

#define GH_R200_CHECK CHECK
#include "test_r200_entry_fixture.h"
#undef GH_R200_CHECK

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
    size_t expected_loop_first,expected_loop_frames;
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
    const size_t first=transport.expected_loop_first?transport.expected_loop_first:815u*28u;
    const size_t repeat=transport.expected_loop_frames?transport.expected_loop_frames:814u*28u;
    CHECK(pcm->loop_first==first&&pcm->loop_frames==repeat&&pitch==1365);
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

static void check_started(const gh_se_voice_engine *voices,uint32_t handle,int16_t program,unsigned slot)
{
    const gh_se_voice_info info=voice_info(voices,handle);
    CHECK(!info.pending&&info.channel==slot&&info.bank==2&&info.program==program&&
        info.native_voice&&info.rate==48000&&info.pitch_q12==4096&&!info.adsr1&&!info.adsr2);
    const recorded_voice *actual=transport.voices+info.native_voice-1;
    CHECK(actual->channels==1);
    if(program==0x32)
        CHECK(info.sample_slot==4&&actual->frames==80692&&actual->hash==UINT64_C(0x212c969b8d1926a8));
    else
        CHECK(program==0x33&&info.sample_slot==6&&actual->frames==53375&&actual->hash==UINT64_C(0x639e7618e6d5eaa4));
}

static void exercise(gh_se_voice_engine *voices,gh_sound_control *control)
{
    uint32_t unknown=0;
    CHECK(gh_se_voice_request_origin(voices,2,0x37,-1,-1,0,0,&unknown)==GH_VOICE_UNSUPPORTED&&
        !unknown&&gh_se_voice_frontier(voices)==0x2cb8a0);
    const uint32_t first=request(voices,0x32),second=request(voices,0x33);
    CHECK(!transport.count&&voice_info(voices,first).pending&&voice_info(voices,second).pending);
    CHECK(!gh_se_voice_request_origin(voices,2,0x32,-1,-1,0,0,&unknown)&&!unknown);
    transport.fail_next=1;
    CHECK(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&gh_se_voice_frontier(voices)==0x374df8);
    CHECK(!transport.count&&voice_info(voices,first).pending&&voice_info(voices,second).pending);
    CHECK(!gh_se_voice_update(voices)&&transport.count==2);
    check_started(voices,second,0x33,48);
    check_started(voices,first,0x32,49);
    const uint32_t first_native=voice_info(voices,first).native_voice;
    const uint32_t second_native=voice_info(voices,second).native_voice;
    check_gain(first_native,0.63095734f);
    check_gain(second_native,0.63095734f);
    CHECK(!gh_se_voice_request_origin(voices,2,0x33,-1,-1,0,0,&unknown)&&!unknown);
    for(unsigned i=0;i<3;i++)CHECK(!gh_se_voice_update(voices));

    /* Equal priority, both links equally old. 37CF00 selects the last tie. */
    const uint32_t saved_category=control->gain_bits[4];
    control->gain_bits[4]=0x42800000u; /* The live group-1 category becomes 64. */
    const uint32_t replacement=request(voices,0x32);
    CHECK(!gh_se_voice_update(voices)&&transport.count==3);
    CHECK(gh_se_voice_query(voices,first,&(gh_se_voice_info){0})==GH_VOICE_BOUNDS);
    CHECK(transport.voices[first_native-1].stops==1&&!transport.voices[first_native-1].active);
    check_started(voices,replacement,0x32,49);
    check_started(voices,second,0x33,48);
    check_gain(voice_info(voices,replacement).native_voice,0.31622776f);
    control->gain_bits[4]=saved_category;

    const uint32_t replacement_native=voice_info(voices,replacement).native_voice;
    int accepted=0;
    CHECK(!gh_se_voice_request_stop_00375050(voices,replacement,2,&accepted)&&accepted);
    CHECK(!gh_se_voice_update(voices)&&voice_info(voices,replacement).stopping);
    check_gain(replacement_native,0.31622776f);
    CHECK(!gh_se_voice_update(voices));
    check_gain(replacement_native,0.00001584893f);
    CHECK(!gh_se_voice_update(voices)&&!transport.voices[replacement_native-1].active);
    CHECK(!gh_se_voice_update(voices)&&gh_se_voice_bank_nodes(voices,2)==1);
    transport.voices[second_native-1].active=0;
    CHECK(!gh_se_voice_update(voices)&&!gh_se_voice_bank_nodes(voices,2));
}

static void check_shared_queue(gh_se_voice_engine *voices)
{
    const unsigned initial=transport.count;
    const uint32_t stream=request(voices,0x32);
    for(unsigned i=0;i<48;i++){
        uint32_t handle=0;
        CHECK(!gh_se_voice_request_origin(voices,0,0x15e,-1,-1,0,0,&handle)&&handle);
    }
    CHECK(!gh_se_voice_update(voices));
    const gh_se_voice_info info=voice_info(voices,stream);
    CHECK(!info.pending&&!info.native_voice&&info.channel==255);
    CHECK(!gh_se_voice_update(voices)&&!gh_se_voice_bank_nodes(voices,2));
    CHECK(transport.count>initial);
    for(unsigned i=initial;i<transport.count;i++)CHECK(transport.voices[i].frames!=80692);
}

static void check_stop_order(gh_se_voice_engine *voices)
{
    const uint32_t older=request(voices,0x32),newer=request(voices,0x33);
    for(unsigned i=0;i<4;i++)CHECK(!gh_se_voice_update(voices));
    check_started(voices,newer,0x33,48);
    check_started(voices,older,0x32,49);
    const uint32_t stopped=voice_info(voices,newer).native_voice;
    const uint32_t kept=voice_info(voices,older).native_voice;
    int accepted=0;
    CHECK(!gh_se_voice_request_stop_00375050(voices,newer,0,&accepted)&&accepted);
    const uint32_t next=request(voices,0x33);
    CHECK(!gh_se_voice_update(voices));
    check_started(voices,next,0x33,48);
    check_started(voices,older,0x32,49);
    CHECK(voice_info(voices,older).native_voice==kept&&transport.voices[kept-1].active&&
        transport.voices[stopped-1].stops==1&&!transport.voices[stopped-1].active);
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

static void check_gate_clip(gh_se_voice_engine *voices,gh_audio_registry *registry,
    gh_disc *disc,const void *elf,size_t elf_bytes,const char *archive,const gate_clip_case *test)
{
    const uint64_t expected=reference_clip_hash(registry,disc,elf,elf_bytes,archive,2,test,0,0);
    const unsigned submitted=transport.count;
    const uint32_t handle=request(voices,test->program);
    CHECK(voice_info(voices,handle).pending&&gh_se_voice_external_adx_nodes(voices)==1);
    CHECK(gh_se_voice_finish_external_adx(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x324ac8);
    if(strcmp(archive,"se/r802.afs")){
        uint32_t duplicate=99;
        CHECK(!gh_se_voice_request_origin(voices,2,test->program,-1,-1,0,0,&duplicate)&&!duplicate);
    }
    if(!strcmp(archive,"se/r100.afs")&&test->program==0x34){
        transport.fail_next=1;
        CHECK(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&transport.count==submitted&&
              voice_info(voices,handle).pending&&gh_se_voice_external_adx_nodes(voices)==1);
    }
    const gh_voice_status update=gh_se_voice_update(voices);
    if(update)fprintf(stderr,"sequence %s program %x status %u frontier %08x\n",archive,test->program,update,gh_se_voice_frontier(voices));
    CHECK(!update&&transport.count==submitted+1);
    const gh_se_voice_info info=voice_info(voices,handle);
    CHECK(!info.pending&&info.channel==test->first_channel&&info.sample_slot==test->row&&info.native_voice==submitted+1);
    const recorded_voice *recorded=transport.voices+submitted;
    CHECK(recorded->channels==test->channels&&recorded->frames==test->frames&&recorded->hash==expected);
}

static gh_voice_status grab_probe(void *context,const float position[4],int update,
    gh_se_attached_environment *environment,uint32_t *frontier)
{
    (void)context;
    (void)position;
    (void)update;
    *environment=(gh_se_attached_environment){.output_mode=1};
    *frontier=0;
    return GH_VOICE_OK;
}

static void check_paired_player_grab(gh_audio_registry *registry,gh_disc *disc,
    const gh_sound_control *control,const void *elf,size_t elf_bytes,uint16_t room)
{
    gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
    gh_boot_work work={.room=(int16_t)room};
    uint8_t raw[0x5ac]={0};
    memcpy(raw+0x2f4,&(const uint16_t){0x0a01},2);
    memcpy(raw+0x2fe,&(const uint16_t){0x100},2);
    gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
        .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x41d220}};
    model.native_identity=&model;
    uint32_t handle=0, duplicate=99;
    CHECK(!gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,7,0,0,
                                      grab_probe,NULL,NULL,NULL,&handle)&&handle);
    const gh_se_voice_info info=voice_info(voices,handle);
    CHECK(info.pending&&info.sample_slot==20&&info.rate==48000&&model.sound_borrowers==1);
    CHECK(!gh_se_voice_request_attached(voices,&model,&duplicate,&model,-1,0,7,0,0,
                                      grab_probe,NULL,NULL,NULL,&duplicate)&&!duplicate&&model.sound_borrowers==1);
    gh_se_voice_destroy(voices);
    CHECK(!model.sound_borrowers);
}

static gh_voice_status attached_sequence_probe(void *context,const float position[4],int update,
    gh_se_attached_environment *environment,uint32_t *frontier)
{
    const gh_voice_status status=grab_probe(context,position,update,environment,frontier);
    const float listener[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
    memcpy(environment->listener_matrix_d0,listener,sizeof(listener));
    environment->se_level_q8=0x5a00;
    environment->gain64_bits=0x3f800000;
    return status;
}

/* 109A10 CORE F5 uses the same original impact PCM in every room. */
static void check_player_charge_impact(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    const uint16_t rooms[]={0x103,0x104,0x100,0x101,0x102,0x200};
    recorded_voice reference={0};
    for(unsigned r=0;r<sizeof(rooms)/sizeof(*rooms);r++){
        uint8_t raw[0x1610]={0};gh_boot_work work={.room=(int16_t)rooms[r]};
        memcpy(raw+0x2fe,&(const uint16_t){0x100},2);
        memcpy(raw+0x2f4,&(const uint32_t){0x00010000},4);
        memcpy(raw+0x5a8,&(const float){1},4);
        memcpy(raw+0x160c,&(const uint32_t){r==5?15:10},4);
        gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
            .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xf0,.original_vtable214=0x41d220}};
        model.native_identity=&model;
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
        uint32_t handle=0;const unsigned before=transport.count;
        CHECK(!gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,0xf5,0,0,
            attached_sequence_probe,NULL,NULL,NULL,&handle)&&handle);
        gh_se_voice_info info=voice_info(voices,handle);
        CHECK(info.pending&&info.program==0xf5&&info.sample_slot==119&&info.rate==20000&&info.adsr2==0x5fc0);
        if(r==2){transport.fail_next=1;CHECK(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&
            voice_info(voices,handle).pending&&transport.count==before);}
        CHECK(!gh_se_voice_update(voices));info=voice_info(voices,handle);
        CHECK(!info.pending&&info.native_voice&&transport.count==before+1);
        const recorded_voice actual=transport.voices[info.native_voice-1];
        CHECK(actual.frames&&actual.channels==1&&actual.nonzero);
        if(!r)reference=actual;
        else CHECK(actual.frames==reference.frames&&actual.hash==reference.hash);
        printf("PASS PL00 CORE F5 room%03X PCM%016llx frames%zu residual%u\n",rooms[r],
            (unsigned long long)actual.hash,actual.frames,r==5?15:10);
        gh_se_voice_destroy(voices);CHECK(!model.sound_borrowers);
    }
}

static void check_roulette_player(gh_audio_registry *registry,gh_disc *disc,
    const gh_sound_control *control,const void *elf,size_t elf_bytes,unsigned room)
{
    const gate_clip_case clip={4,16,2,2,48,227328,253952,225044};
    const uint32_t loop_start=8448,loop_end=222256;
    const uint64_t expected=reference_clip_hash(registry,disc,elf,elf_bytes,
          "se/core.afs",0,&clip,loop_start,loop_end);
    gh_boot_work work={.room=(int16_t)room};
    uint8_t raw[0x5ec]={0};
    memcpy(raw+0x2f4,&(const uint32_t){0x00012b00},4);
    memcpy(raw+0x2fe,&(const uint16_t){0x100},2);
    memcpy(raw+0x3ac,&(const uint16_t){0x100},2);
    gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
        .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x41d220}};
    model.native_identity=&model;

    const unsigned before=transport.count;
    gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
    uint32_t handle=0;
    CHECK(!gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,clip.program,0,0,
          attached_sequence_probe,NULL,NULL,NULL,&handle)&&handle);
    const gh_se_voice_info pending=voice_info(voices,handle);
    CHECK(pending.pending&&pending.sample_slot==clip.row&&model.sound_borrowers==1);
    CHECK(!gh_se_voice_update(voices)&&transport.count==before+1);
    const gh_se_voice_info started=voice_info(voices,handle);
    const recorded_voice *recorded=transport.voices+before;
    CHECK(!started.pending&&started.channel==clip.first_channel&&started.native_voice==before+1);
    CHECK(recorded->channels==clip.channels&&recorded->frames==clip.frames&&recorded->hash==expected);
    CHECK(recorded->loop_first==loop_start&&recorded->loop_frames==loop_end-loop_start);
    gh_se_voice_destroy(voices);
    CHECK(!model.sound_borrowers);

    voices=new_engine(registry,disc,control,elf,elf_bytes);
    raw[0x2f6]=0;
    handle=0;
    CHECK(gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,clip.program,0,0,
          attached_sequence_probe,NULL,NULL,NULL,&handle)==GH_VOICE_UNSUPPORTED&&!handle);
    CHECK(gh_se_voice_frontier(voices)==0x2ce588&&transport.count==before+1);
    gh_se_voice_destroy(voices);
    CHECK(!model.sound_borrowers);
    if(room==0x100){
        for(unsigned bad=0;bad<5;++bad){
            memcpy(raw+0x2f4,&(const uint32_t){0x00012b00},4);
            memcpy(raw+0x2fe,&(const uint16_t){0x100},2);
            memcpy(raw+0x3ac,&(const uint16_t){0x100},2);
            model.root.size=sizeof(raw);model.root.original_vtable214=0x41d220;
            if(bad==0)model.root.size=sizeof(raw)-1;
            if(bad==1)memcpy(raw+0x2fe,&(const uint16_t){0x202},2);
            if(bad==2)model.root.original_vtable214=0x4479c8;
            if(bad==3)raw[0x2f7]=1;
            if(bad==4)memcpy(raw+0x3ac,&(const uint16_t){0},2);
            voices=new_engine(registry,disc,control,elf,elf_bytes);handle=0;
            CHECK(gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,clip.program,0,0,
                  attached_sequence_probe,NULL,NULL,NULL,&handle)==GH_VOICE_UNSUPPORTED&&!handle);
            CHECK(gh_se_voice_frontier(voices)==0x2ce588&&transport.count==before+1);
            gh_se_voice_destroy(voices);CHECK(!model.sound_borrowers);
        }
    }
    printf("PASS original R%03X Roulette CORE0:04 stereo ADX, exact looping PCM and fresh phase/identity rejection\n",room);
}

static void check_devil_critical_owner(gh_audio_registry *registry,gh_disc *disc,
    const gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    gh_boot_work work={.room=0x100};
    uint8_t raw[0x1980]={0};
    memcpy(raw+0x2f4,&(const uint32_t){0x1101},4);
    memcpy(raw+0x2fe,&(const uint16_t){0x220},2);
    memcpy(raw+0x3ac,&(const uint16_t){0x100},2);
    memcpy(raw+0x564,&(const uint32_t){0x220},4);
    memcpy(raw+0x640,&(const uint16_t){0xff},2);
    gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
        .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x4479c8}};
    model.native_identity=&model;

    gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
    uint32_t handle=0;
    const unsigned submitted=transport.count;
    CHECK(!gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,1,0,0,
          attached_sequence_probe,NULL,NULL,NULL,&handle)&&handle);
    const gh_se_voice_info info=voice_info(voices,handle);
    CHECK(info.pending&&info.sample_slot==26&&info.rate==48000&&model.sound_borrowers==1);
    const gh_voice_status update=gh_se_voice_update(voices);
    if(update)fprintf(stderr,"CORE01 update status %u frontier %08x\n",update,gh_se_voice_frontier(voices));
    CHECK(!update&&transport.count==submitted+1);
    const recorded_voice *recorded=transport.voices+submitted;
    CHECK(recorded->channels==2&&recorded->frames==130514);
    gh_sound_span afd;
    uint64_t offset,bytes;
    size_t archive;
    CHECK(!gh_audio_external_sample(registry,0,26,&afd,&offset,&bytes)&&
          afd.size==32&&afd.data[2]==3&&bytes==146902&&!gh_disc_find(disc,"se/core.afs",&archive));
    uint8_t *encoded=malloc((size_t)bytes);
    int16_t *samples=malloc(recorded->frames*2*sizeof(*samples));
    CHECK(encoded&&samples&&!gh_disc_read(disc,archive,offset,encoded,(size_t)bytes));
    gh_adx_key key;
    gh_adx_decoder *decoder;
    size_t frames;
    CHECK(!gh_adx_key_from_elf(elf,elf_bytes,&key)&&!gh_adx_open(encoded,(size_t)bytes,&key,&decoder));
    CHECK(!gh_adx_decode(decoder,samples,recorded->frames,&frames)&&frames==recorded->frames);
    CHECK(recorded->hash==pcm_hash(samples,frames*2));
    gh_adx_close(decoder);
    free(samples);
    free(encoded);
    gh_se_voice_destroy(voices);
    CHECK(!model.sound_borrowers);

    voices=new_engine(registry,disc,control,elf,elf_bytes);
    raw[0x640]=0xfe;
    handle=0;
    CHECK(gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,1,0,0,
          attached_sequence_probe,NULL,NULL,NULL,&handle)==GH_VOICE_UNSUPPORTED&&!handle);
    CHECK(gh_se_voice_frontier(voices)==0x2ce588&&transport.count==submitted+1);
    gh_se_voice_destroy(voices);
    CHECK(!model.sound_borrowers);
    puts("PASS actual CORE0:01 stereo ADX for typed Devil owner; wrong stamp rejected");
}

static void check_gate_local_cues(gh_se_voice_engine *voices,gh_sound_control *control)
{
    const unsigned before=transport.count;
    const uint32_t duck=UINT32_C(0x04000000),ac=control->flags_ac|0x10u,b0=control->flags_b0|0x20u;
    control->flags_ac=ac|duck;
    control->flags_b0=b0|duck;
    gh_se_voice_info moving,close;
    const uint32_t p10=request(voices,0x10);
    CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
    CHECK(control->flags_ac==(ac&~duck)&&control->flags_b0==(b0&~duck));
    CHECK(!gh_se_voice_query(voices,p10,&moving)&&!moving.pending&&moving.channel==39);
    const uint32_t p11=request(voices,0x11);
    CHECK(!gh_se_voice_query(voices,p11,&close)&&close.pending&&close.sample_slot==6&&
          close.rate==14000&&close.pitch_q12==1194&&close.adsr1==0x80ff&&close.adsr2==0x5fc0);
    CHECK(control->flags_ac==(ac&~duck)&&control->flags_b0==(b0&~duck));
    CHECK(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2cda80&&
          transport.count==before+1);
    CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
    CHECK(!gh_se_voice_query(voices,p11,&close)&&!close.pending&&close.channel==23);
    CHECK(control->flags_ac==(ac|duck)&&control->flags_b0==(b0|duck));
    CHECK(transport.count==before+2&&transport.voices[moving.native_voice-1].active&&
          !transport.voices[moving.native_voice-1].stops);
    recorded_voice *voice=transport.voices+close.native_voice-1;
    const unsigned left=0x5a00u*(120u<<8)/0x7f00u/2u;
    const unsigned right=0x5a00u*(100u<<8)/0x7f00u/2u;
    CHECK(voice->channels==1&&voice->gain==(float)left/16384.0f&&voice->right_gain==(float)right/16384.0f);
    CHECK(voice->frames==34964&&voice->hash==UINT64_C(0x206a67707738bcc4));
    puts("PASS actual R105 gate movement and close cues coexist, channel gains, PCM, AC/B0 and completion ordering");
    CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
    CHECK(control->flags_ac==(ac|duck)&&control->flags_b0==(b0|duck)&&transport.count==before+2);
    voice->active=0;
    CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
    CHECK(gh_se_voice_query(voices,p11,&close)==GH_VOICE_BOUNDS);
    CHECK(control->flags_ac==(ac|duck)&&control->flags_b0==(b0|duck));
    CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
    CHECK(control->flags_ac==(ac&~duck)&&control->flags_b0==(b0&~duck));
    CHECK(!gh_se_voice_query(voices,p10,&moving)&&transport.voices[moving.native_voice-1].active&&
          !transport.voices[moving.native_voice-1].stops);
}

static void check_r200_jmp3_unlock(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    const unsigned before=transport.count;
    gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
    uint32_t handle=0;
    CHECK(gh_se_voice_request_origin(voices,2,0x14,-1,-1,0,0,&handle)==GH_VOICE_UNSUPPORTED);
    CHECK(!handle&&gh_se_voice_frontier(voices)==0x2cb8a0);
    gh_se_voice_destroy(voices);

    size_t ses_bytes;
    uint8_t *ses=read_asset(disc,"se/r200.ses",&ses_bytes);
    gh_audio_token token;
    CHECK(!gh_audio_commit_se_with_external_index(registry,2,ses,ses_bytes,disc,&token)&&
          gh_audio_token_complete(registry,token));
    free(ses);
    voices=new_engine(registry,disc,control,elf,elf_bytes);
    CHECK(gh_se_voice_request_origin(voices,2,0x14,0,-1,0,0,&handle)==GH_VOICE_UNSUPPORTED);
    CHECK(!handle&&gh_se_voice_frontier(voices)==0x2cb8a0&&transport.count==before);
    handle=request(voices,0x14);
    gh_se_voice_info cue=voice_info(voices,handle);
    CHECK(cue.pending&&cue.sample_slot==2&&cue.rate==16000&&cue.adsr1==0x80ff&&cue.adsr2==0x5fc0);
    CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
    cue=voice_info(voices,handle);
    CHECK(!cue.pending&&cue.native_voice&&transport.count==before+1);
    const recorded_voice *voice=transport.voices+cue.native_voice-1;
    CHECK(voice->channels==1&&voice->frames&&!voice->loop_frames&&voice->gain==voice->right_gain);
    printf("PASS actual R200 2:14 slot2 rate16000 submitted %zu mono frames PCM %016llx, other archive and bad selector rejected\n",
        voice->frames,(unsigned long long)voice->hash);
    gh_se_voice_destroy(voices);

    /* R204 has an internal PCM bank with no AFD directory. */
    const unsigned second=transport.count;
    ses=read_asset(disc,"se/r204.ses",&ses_bytes);
    const char *path=NULL;
    CHECK(!gh_audio_commit_se_with_external_index(registry,2,ses,ses_bytes,disc,&token)&&
          gh_audio_token_complete(registry,token));
    free(ses);
    CHECK(gh_audio_external_path(registry,2,&path)==GH_AUDIO_NOT_FOUND);
    voices=new_engine(registry,disc,control,elf,elf_bytes);
    CHECK(gh_se_voice_request_origin(voices,2,0x14,0,-1,0,0,&handle)==GH_VOICE_UNSUPPORTED);
    CHECK(!handle&&gh_se_voice_frontier(voices)==0x2cb8a0&&transport.count==second);
    handle=request(voices,0x14);
    cue=voice_info(voices,handle);
    CHECK(cue.pending&&cue.sample_slot==2&&cue.rate==16000&&cue.adsr1==0x80ff&&cue.adsr2==0x5fc0);
    CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
    cue=voice_info(voices,handle);
    CHECK(!cue.pending&&cue.native_voice&&transport.count==second+1);
    voice=transport.voices+cue.native_voice-1;
    CHECK(voice->channels==1&&voice->frames&&!voice->loop_frames&&voice->gain==voice->right_gain);
    printf("PASS actual R204 2:14 slot2 rate16000 submitted %zu mono frames PCM %016llx, bad selector rejected\n",
        voice->frames,(unsigned long long)voice->hash);
    gh_se_voice_destroy(voices);
}

static gh_voice_status fixed_local_variant(void *context,uint32_t *word,uint32_t *frontier)
{
    *word=*(const unsigned *)context;
    *frontier=0;
    return GH_VOICE_OK;
}

static void check_r200_stamp2_attack(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    size_t ses_bytes;
    uint8_t *ses=read_asset(disc,"se/em00.ses",&ses_bytes);
    gh_audio_token token;
    CHECK(!gh_audio_commit_se_with_external_index(registry,8,ses,ses_bytes,disc,&token)&&
          gh_audio_token_complete(registry,token));
    free(ses);
    gh_boot_work work={.room=0x200};
    uint8_t raw[0x1980]={0};
    memcpy(raw+0x2f4,&(const uint32_t){0x00011500},4);
    memcpy(raw+0x2fe,&(const uint16_t){0x201},2);
    memcpy(raw+0x564,&(const uint32_t){0x200},4);
    memcpy(raw+0xb0,&(const float[]){3,0,0,1},16);
    memcpy(raw+0x5a8,&(const float){1.0f},4);
    gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
        .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x4479c8}};
    model.native_identity=&model;
    unsigned variant=0;
    uint32_t handle=0;
    const unsigned before=transport.count;
    gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
    raw[0x640]=3;
    CHECK(gh_se_voice_request_attached(voices,&model,&handle,&model,-1,8,6,0,0,
          attached_sequence_probe,NULL,fixed_local_variant,&variant,&handle)==GH_VOICE_UNSUPPORTED&&!handle);
    CHECK(gh_se_voice_frontier(voices)==0x2cbf78&&transport.count==before);
    gh_se_voice_destroy(voices);
    CHECK(!model.sound_borrowers);
    raw[0x640]=2;
    for(variant=0;variant<2;variant++){
        voices=new_engine(registry,disc,control,elf,elf_bytes);
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
        gh_voice_status status=gh_se_voice_request_attached(voices,&model,&handle,&model,-1,8,6,0,0,
          attached_sequence_probe,NULL,fixed_local_variant,&variant,&handle);
        if(status)fprintf(stderr,"stamp2 variant %u status=%d frontier=%X\n",
                         variant,status,gh_se_voice_frontier(voices));
        CHECK(!status&&handle);
        gh_se_voice_info cue=voice_info(voices,handle);
        CHECK(cue.pending&&cue.bank==8&&cue.program==(int16_t)(6+variant)&&cue.sample_slot==5+variant&&
              cue.rate==11025&&cue.adsr1==0x80ff&&cue.adsr2==0x5fcb&&cue.attached_model==&model);
        status=gh_sound_control_flush_se_002ca5d8(control,voices);
        if(status)fprintf(stderr,"stamp2 flush status=%d frontier=%X\n",status,gh_se_voice_frontier(voices));
        CHECK(!status);
        cue=voice_info(voices,handle);
        CHECK(!cue.pending&&cue.native_voice&&transport.count==before+variant+1);
        const recorded_voice *voice=transport.voices+cue.native_voice-1;
        CHECK(voice->channels==1&&voice->frames&&!voice->loop_frames);
        printf("PASS actual R200 stamp2 bank8:%02X slot%u rate%u, recorded %zu mono frames PCM %016llx\n",
            (unsigned)cue.program,(unsigned)cue.sample_slot,cue.rate,voice->frames,(unsigned long long)voice->hash);
        gh_se_voice_destroy(voices);
        CHECK(!model.sound_borrowers);
    }
}

static gh_voice_status surface_probe(void *context,const float position[4],int update,
    gh_se_attached_environment *environment,uint32_t *frontier)
{
    const gh_voice_status status=attached_sequence_probe(NULL,position,update,environment,frontier);
    environment->scene_tables=context;
    return status;
}

static void check_ema2_poison_death(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    size_t size;
    uint8_t *ses=read_asset(disc,"se/ema2.ses",&size);
    gh_audio_token token;
    CHECK(!gh_audio_commit_se_with_external_index(registry,11,ses,size,disc,&token)&&
          gh_audio_token_complete(registry,token));
    free(ses);
    gh_game_scene_tables tables={0};
    const unsigned before=transport.count;
    for(unsigned test=0;test<6;++test){
        gh_boot_work work={.room=test==1?0x100:0x102};
        uint8_t raw[0x1980]={0};
        memcpy(raw+0x2f4,&(uint32_t){test==2?0x00010500u:0x00020500u},4);
        memcpy(raw+0x2fe,&(uint16_t){0x2a2},2);
        memcpy(raw+0x564,&(uint32_t){test==3?0x2a3:0x2a2},4);
        raw[0x640]=test==4?16:17;raw[0x54a]=test==0;
        memcpy(raw+0xb0,&(float[]){3,0,0,1},16);
        memcpy(raw+0x5a8,&(float){1.0f},4);
        gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
            .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x448ca0}};
        model.native_identity=&model;
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
        uint32_t handle=0;
        unsigned variant=0;
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
        gh_voice_status status=gh_se_voice_request_attached(voices,&model,&handle,&model,-1,11,0x5f,0,0,
            surface_probe,&tables,fixed_local_variant,&variant,&handle);
        if(test<5)CHECK(status==GH_VOICE_UNSUPPORTED&&!handle&&transport.count==before);
        else{
            CHECK(!status&&handle);
            gh_se_voice_info cue=voice_info(voices,handle);
            CHECK(cue.pending&&cue.bank==11&&cue.program==0x5f&&cue.sample_slot==4&&
                  cue.rate==11025&&cue.adsr1==0x80ff&&cue.adsr2==0x5fcb&&cue.attached_model==&model);
            status=gh_sound_control_flush_se_002ca5d8(control,voices);
            if(status)fprintf(stderr,"poison death flush status=%d frontier=%X\n",status,gh_se_voice_frontier(voices));
            CHECK(!status);
            cue=voice_info(voices,handle);
            CHECK(!cue.pending&&cue.native_voice&&transport.count==before+1);
            const recorded_voice *voice=transport.voices+cue.native_voice-1;
            CHECK(voice->channels==1&&voice->frames&&!voice->loop_frames);
        }
        gh_se_voice_destroy(voices);
        CHECK(!model.sound_borrowers);
    }
    puts("PASS R102 EMA2 poison death 28722C bank11 program5F actual PCM and five refusals");
}

typedef struct {gh_game_scene_tables tables;unsigned fail,draws,variant;} surface_retry_context;
static gh_voice_status surface_retry_probe(void *context,const float position[4],int update,
    gh_se_attached_environment *environment,uint32_t *frontier)
{
    surface_retry_context *retry=context;
    if(retry->fail){retry->fail=0;*frontier=0x375630;return GH_VOICE_UNSUPPORTED;}
    return surface_probe(&retry->tables,position,update,environment,frontier);
}
static gh_voice_status surface_retry_variant(void *context,uint32_t *word,uint32_t *frontier)
{
    surface_retry_context *retry=context;retry->draws++;
    *word=retry->variant;*frontier=0;return GH_VOICE_OK;
}
static void reject_r200_surface(gh_audio_registry *registry,gh_disc *disc,
    const gh_sound_control *control,const void *elf,size_t elf_bytes,gh_actor_model *model,
    int16_t bank,int16_t program,uint32_t flags)
{
    gh_game_scene_tables tables={0};unsigned variant=0;uint32_t handle=0;
    const unsigned count=transport.count;
    gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
    CHECK(gh_se_voice_request_attached(voices,model,&handle,model,-1,bank,program,flags,0,
        surface_probe,&tables,fixed_local_variant,&variant,&handle)!=GH_VOICE_OK&&!handle);
    CHECK(transport.count==count);gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
}
static void check_r200_stamp2_surface_cue(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    gh_test_r200_entry *fixture=gh_test_r200_entry_create(disc,2);
    gh_actor_model *model=&fixture->entry->initialize.model.model;
    uint8_t *raw=model->root.bytes;
    memcpy(model->root.alias_f0,(const float[]){3,0,0,1},16);
    memcpy(raw+0x5a8,&(const float){1.0f},4);
    gh_game_scene_tables tables={0};
    /* Exact original descriptor/sample contracts, independent of AI state. */
    static const uint8_t expected_programs[2][48]={{0x00,0x00,0x00,0x00,0x6d,0x00,0x1c,0x02,0x3c,0x02,0x00,0x00,0x00,0x00,0x10,0x00,0x32,0x00,0x50,0x00,0x40,0x00,0x5a,0x00,0x00,0xff,0x00,0x01,0x00,0x00,0x01,0x00,0x05,0x01,0x03,0x00,0x01,0x04,0x00,0x00,0xff,0xff,0x00,0x00,0x00,0x00,0x00,0x00},{0x00,0x00,0x00,0x00,0x6e,0x00,0x1c,0x02,0x3c,0x02,0x00,0x00,0x00,0x00,0x10,0x00,0x32,0x00,0x50,0x00,0x40,0x00,0x5a,0x00,0x00,0xff,0x00,0x01,0x00,0x00,0x01,0x00,0x05,0x00,0x03,0x00,0x01,0x04,0x00,0x00,0xff,0xff,0x00,0x00,0x00,0x00,0x00,0x00}};
    static const uint8_t expected_samples[2][16]={{0xf0,0xd3,0x09,0x00,0xb0,0x36,0x00,0x00,0xff,0x80,0xc0,0x5f,0x00,0x00,0x00,0x00},{0xa0,0xd9,0x09,0x00,0xb0,0x36,0x00,0x00,0xff,0x80,0xc0,0x5f,0x00,0x00,0x00,0x00}};
    for(unsigned variant=0;variant<2;variant++){
        uint8_t program[48];gh_sound_span descriptor,tail;
        CHECK(!gh_audio_get_program(registry,0,(int16_t)(0xb6+variant),0,program));
        CHECK(program[0]==0&&program[1]==0&&program[2]==0xb6+variant&&program[3]==0&&
            !memcmp(program+4,expected_programs[variant]+4,44));
        CHECK(!gh_audio_sample_at(registry,0,109+variant,&descriptor,&tail)&&descriptor.size==16&&
            !memcmp(descriptor.data,expected_samples[variant],16));
    }
    /* Baselines include the three individually proven states. Following
     * entries vary state/phase/subphase without changing the original cue. */
    const uint32_t states[]={0x00011500,0x01010800,0x00011300,0x02010800,0x00031300,0x01030900,0x00001101,0x00011101};
    recorded_voice baseline[2]={{0}};
    for(unsigned i=0;i<sizeof(states)/sizeof(states[0]);i++){
        memcpy(raw+0x2f4,&states[i],4);
        for(unsigned variant=0;variant<2;variant++){
            const unsigned before=transport.count;uint32_t handle=0;
            gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
            CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
            CHECK(!gh_se_voice_request_attached(voices,model,&handle,model,-1,0,0xb6,0,0,
                surface_probe,&tables,fixed_local_variant,&variant,&handle)&&handle);
            gh_se_voice_info cue=voice_info(voices,handle);
            CHECK(cue.pending&&cue.bank==0&&cue.program==(int16_t)(0xb6+variant)&&
                cue.sample_slot==109+variant&&cue.rate==14000&&cue.adsr1==0x80ff&&
                cue.adsr2==0x5fc0&&cue.attached_model==model&&model->sound_borrowers==1);
            CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
            cue=voice_info(voices,handle);
            CHECK(!cue.pending&&cue.native_voice&&transport.count==before+1);
            const recorded_voice *recorded=transport.voices+cue.native_voice-1;
            CHECK(recorded->channels==1&&recorded->frames&&!recorded->loop_frames);
            if(!i)baseline[variant]=*recorded;
            else CHECK(recorded->hash==baseline[variant].hash&&recorded->frames==baseline[variant].frames&&
                recorded->gain==baseline[variant].gain&&recorded->right_gain==baseline[variant].right_gain);
            gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
        }
    }
    CHECK(baseline[0].hash!=baseline[1].hash);
    /* Typed publication and current actor identity remain required. */
    gh_actor_model *copy=malloc(sizeof(*copy));CHECK(copy);*copy=*model;
    reject_r200_surface(registry,disc,control,elf,elf_bytes,copy,0,0xb6,0);
    copy->native_identity=copy;
    reject_r200_surface(registry,disc,control,elf,elf_bytes,copy,0,0xb6,0);free(copy);
    const gh_enemy_entry *owner=model->enemy_entry;
    model->enemy_entry=NULL;reject_r200_surface(registry,disc,control,elf,elf_bytes,model,0,0xb6,0);
    model->enemy_entry=owner;
    const uint16_t stamp=2,wrong_stamp=3;
    memcpy(raw+0x640,&wrong_stamp,2);reject_r200_surface(registry,disc,control,elf,elf_bytes,model,0,0xb6,0);
    memcpy(raw+0x640,&stamp,2);
    const uint32_t saved_vtable=0x4479c8,wrong_vtable=0x44a660;
    memcpy(raw+0x214,&wrong_vtable,4);reject_r200_surface(registry,disc,control,elf,elf_bytes,model,0,0xb6,0);
    memcpy(raw+0x214,&saved_vtable,4);
    /* Requesting alternate row directly is not the original B6 variation
     * operation. Original nonzero request flags remain unsupported. */
    reject_r200_surface(registry,disc,control,elf,elf_bytes,model,0,0xb7,0);
    reject_r200_surface(registry,disc,control,elf,elf_bytes,model,0,0xb6,1);
    /* A normalized B6 request remains committed across a late environment
     * frontier, even after current material and AI phase change. */
    surface_retry_context retry={.fail=1,.variant=1};uint32_t handle=0;
    gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
    CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
    memcpy(raw+0x474,&(const uint32_t){4},4);
    CHECK(gh_se_voice_request_attached(voices,model,&handle,model,-1,0,0xb6,0,0,
        surface_retry_probe,&retry,surface_retry_variant,&retry,&handle)==GH_VOICE_UNSUPPORTED&&!handle);
    CHECK(retry.draws==1&&model->sound_borrowers==1&&gh_se_voice_attached_reservations(voices)==1);
    CHECK(gh_enemy_entry_abort_prefix(fixture->entry)==GH_ACTOR_MODEL_BUSY);
    memcpy(raw+0x474,&(const uint32_t){2},4);memcpy(raw+0x2f4,&(const uint32_t){0x02031300},4);
    CHECK(!gh_se_voice_request_attached(voices,model,&handle,model,-1,0,0xb6,0,0,
        surface_retry_probe,&retry,surface_retry_variant,&retry,&handle)&&handle&&retry.draws==1);
    CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
    const gh_se_voice_info cue=voice_info(voices,handle);
    const recorded_voice *recorded=transport.voices+cue.native_voice-1;
    CHECK(cue.program==0xb7&&cue.sample_slot==110&&recorded->hash==baseline[1].hash&&
        recorded->frames==baseline[1].frames);
    gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
    gh_test_r200_entry_destroy(fixture);
    /* Same audio operation from the original exchanged initial stamp0B. */
    fixture=gh_test_r200_entry_create(disc,0x0b);model=&fixture->entry->initialize.model.model;
    raw=model->root.bytes;
    CHECK(fixture->entry->request.dependency_kind==0x201&&
        fixture->entry->request.dependency_flags==1&&raw[0x564]==0x28&&raw[0x565]==2);
    memcpy(model->root.alias_f0,(const float[]){3,0,0,1},16);
    memcpy(raw+0x5a8,&(const float){1},4);
    for(unsigned variant=0;variant<2;variant++){
        voices=new_engine(registry,disc,control,elf,elf_bytes);
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));handle=0;
        CHECK(!gh_se_voice_request_attached(voices,model,&handle,model,-1,0,0xb6,0,0,
            surface_probe,&tables,fixed_local_variant,&variant,&handle)&&handle);
        CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));
        const gh_se_voice_info exchanged=voice_info(voices,handle);
        const recorded_voice *played=transport.voices+exchanged.native_voice-1;
        CHECK(exchanged.program==(int)(0xb6+variant)&&exchanged.sample_slot==109+variant&&
            played->frames==baseline[variant].frames&&played->hash==baseline[variant].hash);
        gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
    }
    gh_test_r200_entry_destroy(fixture);
    puts("PASS genuine R200 EntryEm B6/B7 exact original descriptors, state-independent PCM, native-owner rejection and committed material/phase retry");
}

static void check_r200_em0c_attack(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    size_t ses_bytes;uint8_t *ses=read_asset(disc,"se/em0c.ses",&ses_bytes);gh_audio_token token;
    CHECK(!gh_audio_commit_se_with_external_index(registry,10,ses,ses_bytes,disc,&token)&&gh_audio_token_complete(registry,token));free(ses);
    /* Genuine EntryEm resource/model owner: dependency20C registers bank64
     * before selecting EM01 MD/TM3 occurrence2, exactly as the live actor. */
    gh_test_r200_entry *f=gh_test_r200_entry_create(disc,1);CHECK(!gh_enemy_entry_abort_prefix(f->entry));
    size_t core_bytes,ri;gh_disc_entry room_info;CHECK(!gh_disc_find(disc,"st2/r200.dat",&ri)&&!gh_disc_entry_at(disc,ri,&room_info));
    uint8_t *core=read_asset(disc,"etc/core.dat",&core_bytes),*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
    gh_bundle room;CHECK(!gh_bundle_open(f->room_data,(size_t)room_info.size,&room));
    gh_game_scene_tables scene_tables={0};CHECK(!gh_scene_actors_0012e670(&scene_tables,&room)&&scene_tables.actors_ready&&scene_tables.akg.bytes);
    gh_game_effects *effects=calloc(1,sizeof(*effects));CHECK(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,&room));
    uint32_t flags;memcpy(&flags,f->room.active+12+12*24+8,4);CHECK(!gh_enemy_set_data_flags_00295498(&f->room,12,flags&0x7fffffffu));
    f->bindings.effects=effects;int spawn,original;int16_t vitality;uint32_t frontier;
    CHECK(!gh_enemy_request_from_room_00294ca0(&f->room,12,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&f->request,&spawn,&vitality,&frontier)&&spawn);
    CHECK(gh_enemy_entry_002905d0(f->entry,&f->bindings,&f->request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&f->entry->frontier==0x28ebf0);
    gh_actor_model *model=&f->entry->initialize.model.model;uint8_t *raw=model->root.bytes;
    CHECK(gh_enemy_entry_model_is_r200(model)&&f->entry->request.dependency_kind==0x20c&&f->entry->initialize.model.occurrence==2&&f->entry->initialize.effect_bank.bytes);
    const uint8_t *resource=f->entry->resource.bytes;
    const unsigned directories[]={0x1ef4,0x1ef8,0x1f04,0x1f08};
    for(unsigned i=0;i<4;i++){
        uint32_t seq;memcpy(&seq,resource+directories[i],4);CHECK(!memcmp(resource+seq,"SEQ\0",4));
        uint16_t offset,count;memcpy(&offset,resource+seq+12,2);memcpy(&count,resource+seq+14,2);unsigned found=0;
        for(unsigned row=0;row<count;row++){
            const uint8_t *cue=resource+seq+offset+row*12;uint16_t time,program;memcpy(&time,cue,2);memcpy(&program,cue+2,2);
            if(program==4&&cue[8]==1){CHECK(time==(i<2?10:14)&&!cue[4]&&!cue[5]&&!cue[6]);found++;}
        }
        CHECK(found==1);
    }
    const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
    const uint32_t states[]={0,0x00011500u,0xff011500u};
    uint32_t saved_state;memcpy(&saved_state,raw+0x2f4,4);recorded_voice reference[2]={{0}};
    for(unsigned mode=0;mode<4;mode++)for(unsigned state=0;state<3;state++)for(unsigned variant=0;variant<2;variant++){
        CHECK(!fesetround(modes[mode]));memcpy(raw+0x2f4,states+state,4);
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
        surface_retry_context random={.variant=variant};uint32_t handle=0;
        const unsigned before=transport.count;
        /* A bad runtime alias cannot authenticate the published EM0C owner.
         * Repair resumes the SAME pending request after its committed draw. */
        uint32_t dependency=0x229;memcpy(raw+0x564,&dependency,4);
        gh_voice_status status=gh_se_voice_request_attached(voices,f->entry,&handle,model,-1,10,4,0,0,
            surface_probe,&scene_tables,surface_retry_variant,&random,&handle);
        CHECK(status==GH_VOICE_UNSUPPORTED&&!handle&&gh_se_voice_frontier(voices)==0x2cbf78&&random.draws==1&&model->sound_borrowers==1&&transport.count==before);
        dependency=0x20c;memcpy(raw+0x564,&dependency,4);
        CHECK(!gh_se_voice_request_attached(voices,f->entry,&handle,model,-1,10,4,0,0,
            surface_probe,&scene_tables,surface_retry_variant,&random,&handle)&&handle&&random.draws==1);
        gh_se_voice_info cue=voice_info(voices,handle);
        CHECK(cue.pending&&cue.bank==10&&cue.program==(int16_t)(4+variant)&&cue.sample_slot==3+variant&&cue.rate==11025&&cue.adsr1==0x80ff&&cue.adsr2==0x5fcb&&cue.attached_model==model);
        uint32_t duplicate=0;CHECK(!gh_se_voice_request_attached(voices,f->entry,&duplicate,model,-1,10,4,0,0,
            surface_probe,&scene_tables,surface_retry_variant,&random,&duplicate)&&!duplicate&&random.draws==2&&model->sound_borrowers==1);
        CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));cue=voice_info(voices,handle);
        CHECK(!cue.pending&&cue.native_voice&&transport.count==before+1);
        const recorded_voice *pcm=transport.voices+cue.native_voice-1;CHECK(pcm->channels==1&&pcm->frames&&!pcm->loop_frames);
        if(!mode&&!state)reference[variant]=*pcm;
        else CHECK(pcm->hash==reference[variant].hash&&pcm->frames==reference[variant].frames&&pcm->gain==reference[variant].gain&&pcm->right_gain==reference[variant].right_gain);
        duplicate=0;CHECK(!gh_se_voice_request_attached(voices,f->entry,&duplicate,model,-1,10,4,0,0,
            surface_probe,&scene_tables,surface_retry_variant,&random,&duplicate)&&!duplicate&&random.draws==3&&transport.count==before+1&&model->sound_borrowers==1);
        CHECK(fegetround()==modes[mode]);gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
    }
    /* The same four immutable SEQs also carry AA footstep normalization
     * and CORE84/85. Reuse their original profiles with this typed owner. */
    const int16_t banks[]={10,10,0,0},programs[]={0x11,0x12,0x84,0x85};
    recorded_voice extras[4]={{0}};
    for(unsigned mode=0;mode<4;mode++)for(unsigned i=0;i<4;i++){
        CHECK(!fesetround(modes[mode]));const uint32_t state=mode&1u?0xff011500u:0x00011500u;memcpy(raw+0x2f4,&state,4);
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
        surface_retry_context random={0};uint32_t handle=0;
        gh_voice_status status=gh_se_voice_request_attached(voices,f->entry,&handle,model,-1,banks[i],programs[i],0,0,
            surface_probe,&scene_tables,surface_retry_variant,&random,&handle);
        if(status)fprintf(stderr,"EM0C coupled bank%d:%02X status%d pc%08X\n",banks[i],programs[i],status,gh_se_voice_frontier(voices));
        CHECK(!status&&handle);
        gh_se_voice_info cue=voice_info(voices,handle);CHECK(cue.pending&&cue.bank==banks[i]&&cue.program==programs[i]&&cue.rate==16000&&cue.attached_model==model);
        status=gh_sound_control_flush_se_002ca5d8(control,voices);
        if(status)fprintf(stderr,"EM0C coupled flush bank%d:%02X status%d pc%08X draws%u\n",banks[i],programs[i],status,gh_se_voice_frontier(voices),random.draws);
        CHECK(!status);cue=voice_info(voices,handle);CHECK(!cue.pending&&cue.native_voice);
        const recorded_voice *pcm=transport.voices+cue.native_voice-1;CHECK(pcm->channels==1&&pcm->frames&&!pcm->loop_frames);
        if(!mode)extras[i]=*pcm;else CHECK(pcm->hash==extras[i].hash&&pcm->frames==extras[i].frames&&pcm->gain==extras[i].gain&&pcm->right_gain==extras[i].right_gain);
        CHECK(fegetround()==modes[mode]);gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
    }
    CHECK(reference[0].hash!=reference[1].hash);memcpy(raw+0x2f4,&saved_state,4);CHECK(!fesetround(FE_TONEAREST));
    gh_actor_model *copy=malloc(sizeof(*copy));CHECK(copy);*copy=*model;
    reject_r200_surface(registry,disc,control,elf,elf_bytes,copy,10,4,0);free(copy);
    const uint8_t *correct=f->entry->initialize.model.resource;f->entry->initialize.model.resource=core;
    reject_r200_surface(registry,disc,control,elf,elf_bytes,model,10,4,0);f->entry->initialize.model.resource=correct;
    reject_r200_surface(registry,disc,control,elf,elf_bytes,model,10,4,1);
    gh_scene_ray_triangle_state_release(&scene_tables);gh_test_r200_entry_destroy(f);gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emit);free(core);
    printf("PASS genuine EM0C bank10:4/5, all4 originalSEQ producers, 24 owner/state/FEnv variants, exact pending/started duplicate suppression and one-draw same-request repair; PCM %016llX/%016llX\n",(unsigned long long)reference[0].hash,(unsigned long long)reference[1].hash);
}

static void check_r200_stamp2_core87(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    const struct {uint8_t stamp,phase;int16_t program;} cases[]={
        {3,1,0x87},{2,2,0x87},{2,1,0x83},{2,1,0x87}};
    const unsigned before=transport.count;
    gh_boot_work work={.room=0x200};
    gh_game_scene_tables tables={0};
    uint8_t raw[0x1980]={0};
    memcpy(raw+0x2f4,&(const uint32_t){0x00011500},4);
    memcpy(raw+0x2fe,&(const uint16_t){0x201},2);
    memcpy(raw+0x564,&(const uint32_t){0x200},4);
    memcpy(raw+0xb0,&(const float[]){3,0,0,1},16);
    memcpy(raw+0x5a8,&(const float){1.0f},4);
    gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
        .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x4479c8}};
    model.native_identity=&model;
    for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){
        raw[0x640]=cases[i].stamp;
        raw[0x2f6]=cases[i].phase;
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
        uint32_t handle=0;
        gh_voice_status status=gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,cases[i].program,0,0,
            surface_probe,&tables,NULL,NULL,&handle);
        if(i<3){
            if(!status&&handle)status=gh_sound_control_flush_se_002ca5d8(control,voices);
            CHECK(status==GH_VOICE_UNSUPPORTED&&transport.count==before);
            gh_se_attached_failure failure;
            gh_se_voice_last_attached_failure(voices,&failure);
            CHECK(failure.frontier&&failure.actor_kind==0x201&&failure.actor_dependency==0x200&&
                  failure.actor_stamp==cases[i].stamp);
        }else{
            CHECK(!status&&handle);
            gh_se_voice_info cue=voice_info(voices,handle);
            CHECK(cue.pending&&cue.bank==0&&cue.program==0x87&&cue.sample_slot==90&&cue.rate==16000&&
                  cue.adsr1==0x80ff&&cue.adsr2==0x5fc0&&cue.attached_model==&model);
            status=gh_sound_control_flush_se_002ca5d8(control,voices);
            if(status)fprintf(stderr,"stamp2 87 flush status=%d frontier=%X\n",status,gh_se_voice_frontier(voices));
            CHECK(!status);
            cue=voice_info(voices,handle);
            CHECK(!cue.pending&&cue.native_voice&&transport.count==before+1);
            const recorded_voice *voice=transport.voices+cue.native_voice-1;
            CHECK(voice->channels==1&&voice->frames&&!voice->loop_frames);
            printf("PASS actual R200 stamp2 CORE0:87 slot90 rate16000, recorded %zu mono frames PCM %016llx; neighboring owners rejected\n",
                voice->frames,(unsigned long long)voice->hash);
        }
        gh_se_voice_destroy(voices);
        CHECK(!model.sound_borrowers);
    }
}

static void check_r200_stamp2_core8d(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    const struct {uint8_t stamp,phase,variant;int16_t program;} cases[]={
        {3,1,1,0x8d},{2,2,1,0x8d},{2,1,0,0x8d},{2,1,1,0x8e},{2,1,1,0x8d}};
    const unsigned before=transport.count;
    gh_boot_work work={.room=0x200};
    gh_game_scene_tables tables={0};
    uint8_t raw[0x1980]={0};
    memcpy(raw+0x2f4,&(const uint32_t){0x01010800},4);
    memcpy(raw+0x2fe,&(const uint16_t){0x201},2);
    memcpy(raw+0x564,&(const uint32_t){0x200},4);
    memcpy(raw+0xb0,&(const float[]){3,0,0,1},16);
    memcpy(raw+0x5a8,&(const float){1.0f},4);
    gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
        .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x4479c8}};
    model.native_identity=&model;
    for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){
        raw[0x640]=cases[i].stamp;
        raw[0x2f6]=cases[i].phase;
        raw[0x2f7]=cases[i].variant;
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
        uint32_t handle=0;
        gh_voice_status status=gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,cases[i].program,0,0,
            surface_probe,&tables,NULL,NULL,&handle);
        if(i+1<sizeof(cases)/sizeof(*cases)){
            if(!status&&handle)status=gh_sound_control_flush_se_002ca5d8(control,voices);
            CHECK(status==GH_VOICE_UNSUPPORTED&&transport.count==before);
        }else{
            CHECK(!status&&handle);
            gh_se_voice_info cue=voice_info(voices,handle);
            CHECK(cue.pending&&cue.bank==0&&cue.program==0x8d&&cue.sample_slot==92&&cue.rate==16000&&
                  cue.adsr1==0x80ff&&cue.adsr2==0x5fc0&&cue.attached_model==&model);
            status=gh_sound_control_flush_se_002ca5d8(control,voices);
            if(status)fprintf(stderr,"stamp2 8D flush status=%d frontier=%X\n",status,gh_se_voice_frontier(voices));
            CHECK(!status);
            cue=voice_info(voices,handle);
            CHECK(!cue.pending&&cue.native_voice&&transport.count==before+1);
            const recorded_voice *voice=transport.voices+cue.native_voice-1;
            CHECK(voice->channels==1&&voice->frames&&!voice->loop_frames);
            printf("PASS actual R200 stamp2 CORE0:8D slot92 rate16000, recorded %zu mono frames PCM %016llx; neighboring owners rejected\n",
                voice->frames,(unsigned long long)voice->hash);
        }
        gh_se_voice_destroy(voices);
        CHECK(!model.sound_borrowers);
    }
}

/* Real CORE2B bytes from startup bank0; only the isolated caller's observed
 * HP/state prefix differs. No fabricated sample or device completion. */
typedef struct {
    gh_game_scene_tables tables;
    gh_sound_control *control;
} recoil_probe_context;

static gh_voice_status recoil_probe(void *context,const float position[4],int update,
    gh_se_attached_environment *environment,uint32_t *frontier)
{
    recoil_probe_context *probe=context;
    const gh_voice_status status=surface_probe(&probe->tables,position,update,environment,frontier);
    environment->sound_flags_ac=&probe->control->flags_ac;
    environment->sound_flags_b0=&probe->control->flags_b0;
    return status;
}

static void check_r200_live_core_swing(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    size_t ses_bytes;
    uint8_t *ses=read_asset(disc,"se/em1a.ses",&ses_bytes);
    gh_audio_token token;
    CHECK(!gh_audio_commit_se_with_external_index(registry,1,ses,ses_bytes,disc,&token)&&gh_audio_token_complete(registry,token));
    free(ses);
    const gate_clip_case recoil={0x2e,10,1,2,48,83968,141322,125551};
    const uint64_t recoil_hash=reference_clip_hash(registry,disc,elf,elf_bytes,"se/core.afs",0,&recoil,0,0);
    /* Sound-operation caller fixture from the real replay's typed fields.
     * Full EntryEm provenance is covered by that replay, not fabricated here. */
    gh_boot_work work={.room=0x200};uint8_t actor[0x1980]={0};
    gh_actor_model model_value={.bound=1,.parts_ready=1,.work=&work,
        .root={.bytes=actor,.size=sizeof(actor),.alias_f0=actor+0xb0,.original_vtable214=0x4479c8}};
    gh_actor_model *model=&model_value;model->native_identity=model;
    uint8_t *raw=actor;
    memcpy(raw+0x2fe,&(const uint16_t){0x201},2);
    memcpy(raw+0x564,&(const uint32_t){0x21a},4);
    memcpy(raw+0x2f4,&(const uint32_t){0x0301},4);
    memcpy(raw+0x548,&(const uint32_t){96},4);
    memcpy(raw+0x17b4,&(const uint32_t){80},4);
    memcpy(raw+0x16d0,&(const uint32_t){0x04201002},4);
    memcpy(raw+0x5a8,&(const uint32_t){0x3dcccccd},4);
    memcpy(model->root.alias_f0,(const float[]){3,0,0,1},16);
    uint8_t saved[0x1980];CHECK(model->root.size==sizeof(saved));memcpy(saved,raw,sizeof(saved));
    const uint16_t room=model->work->room;
    const uint32_t vtable=model->root.original_vtable214;
    for(unsigned cue=0;cue<4;++cue){
    recorded_voice reference={0};gh_se_voice_info baseline={0};
    recoil_probe_context probe={.control=control};
    for(unsigned test=0;test<15;++test){
        memcpy(raw,saved,sizeof(saved));work.room=room;model->root.original_vtable214=vtable;
        if(test)memcpy(raw+0x54a,&(const uint16_t){16},2);
        switch(test){
        case 2:raw[0x640]=1;break;
        case 3:memcpy(raw+0x564,&(const uint32_t){0x202},4);break;
        case 4:memcpy(raw+0x2fe,&(const uint16_t){0x202},2);break;
        case 5:work.room=0x102;break;
        case 6:raw[0x1650]=1;break;
        case 7:memcpy(raw+0x2f4,&(const uint16_t){0x0401},2);break;
        case 8:raw[0x2f6]=2;break;
        case 9:raw[0x2f7]=1;break;
        case 10:memcpy(raw+0x17b4,&(const uint32_t){79},4);break;
        case 11:memcpy(raw+0x16d0,&(const uint32_t){0x04200002},4);break;
        case 12:model->root.original_vtable214=0x41d220;break;
        case 13:memcpy(raw+0x54a,&(const uint16_t){0xffff},2);break;
        default:break;
        }
        const int16_t bank=cue>=2?1:0;
        const int16_t program=test==14?0x0b:(cue==0?0x2b:cue==1?0x2e:0x0c);
        const unsigned variant=cue==3?1:0;
        const unsigned before=transport.count;
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));
        uint32_t handle=0;
        gh_voice_status status=gh_se_voice_request_attached(voices,model,&handle,model,-1,test==14?1:bank,program,0,0,
            recoil_probe,&probe,fixed_local_variant,(void *)&variant,&handle);
        if(test>=2){
            if(!status&&handle)status=gh_sound_control_flush_se_002ca5d8(control,voices);
            CHECK(status==GH_VOICE_UNSUPPORTED&&transport.count==before);
            CHECK(!gh_se_voice_abort_attached_owner(voices,model));
        }else{
            if(status)fprintf(stderr,"CORE2B test%u request=%u frontier=%X\n",test,status,gh_se_voice_frontier(voices));
            CHECK(!status&&handle);
            gh_se_voice_info info=voice_info(voices,handle);
            CHECK(info.pending&&info.bank==bank);
            if(cue==0)CHECK(info.program==0x2b&&info.sample_slot==32&&info.rate==22050&&info.adsr1==0x80ff&&info.adsr2==0x5fc0);
            if(cue>=2)CHECK(info.program==(cue==3?0x0d:0x0c)&&info.rate==11025);
            uint32_t duplicate=99;
            CHECK(!gh_se_voice_request_attached(voices,model,&duplicate,model,-1,test==14?1:bank,program,0,0,
                recoil_probe,&probe,fixed_local_variant,(void *)&variant,&duplicate)&&!duplicate&&model->sound_borrowers==1);
            if(test==1){
                transport.fail_next=1;
                CHECK(gh_sound_control_flush_se_002ca5d8(control,voices)==GH_VOICE_PLATFORM&&
                    transport.count==before&&voice_info(voices,handle).pending);
                raw[0x2f6]=1; /* Original deferred setup can observe phase1. */
            }
            status=gh_sound_control_flush_se_002ca5d8(control,voices);
            if(status)fprintf(stderr,"CORE2B test%u flush=%u frontier=%X\n",test,status,gh_se_voice_frontier(voices));
            CHECK(!status);
            info=voice_info(voices,handle);
            CHECK(!info.pending&&info.native_voice&&transport.count==before+1);
            const recorded_voice actual=transport.voices[info.native_voice-1];
            CHECK(actual.channels==(cue==1?2:1)&&actual.frames&&!actual.loop_frames);
            if(cue==1)CHECK(actual.frames==125551&&actual.hash==recoil_hash);
            if(!test){reference=actual;baseline=info;}
            else {
                CHECK(actual.frames==reference.frames&&actual.hash==reference.hash&&
                       actual.gain==reference.gain&&actual.right_gain==reference.right_gain&&
                       info.pitch_q12==baseline.pitch_q12&&(cue==1||info.level_q14==baseline.level_q14));
            }
            printf("PASS R200 recoil cue%u HP%u PCM%016llx frames%zu pitch%u\n",
                cue,test?16:0,(unsigned long long)actual.hash,actual.frames,info.pitch_q12);
        }
        gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
    }
    }
    memcpy(raw,saved,sizeof(saved));work.room=room;model->root.original_vtable214=vtable;
    CHECK(!model->sound_borrowers);
    puts("PASS actual recoil group live/dead byte-identical PCM; invalid owners/state/unrelated1:0B rejected; duplicate and failed transport retry");
}

static void check_r200_stamp2_reaction_group(gh_audio_registry *registry,gh_disc *disc,
    gh_sound_control *control,const void *elf,size_t elf_bytes)
{
    size_t ses_bytes;uint8_t *ses=read_asset(disc,"se/em00.ses",&ses_bytes);gh_audio_token token;
    CHECK(!gh_audio_commit_se_with_external_index(registry,8,ses,ses_bytes,disc,&token)&&gh_audio_token_complete(registry,token));free(ses);
    gh_test_r200_entry *fixture=gh_test_r200_entry_create(disc,2);
    gh_actor_model *model=&fixture->entry->initialize.model.model;uint8_t *raw=model->root.bytes;
    uint8_t saved[0x1980];CHECK(model->root.size==sizeof(saved));memcpy(saved,raw,sizeof(saved));
    memcpy(model->root.alias_f0,(const float[]){3,0,0,1},16);
    memcpy(raw+0x5a8,&(const float){1},4);memcpy(raw+0x17b4,&(const uint32_t){10},4);
    memcpy(raw+0x548,&(const uint32_t){0x00560060},4);
    const unsigned words[]={0,1,2,3,0xffffffffu};recorded_voice reference[2]={{0}};
    for(unsigned i=0;i<5;++i){
        memcpy(raw+0x2f4,&(const uint32_t){0x1101},4);
        surface_retry_context random={.variant=words[i]};recoil_probe_context probe={.control=control};
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
        CHECK(!gh_se_voice_bind_pitch_reference(voices,disc));uint32_t handle=0;
        const unsigned before=transport.count,variant=words[i]%2;
        CHECK(!gh_se_voice_request_attached(voices,model,&handle,model,-1,8,0,0,0,
            recoil_probe,&probe,surface_retry_variant,&random,&handle)&&handle);
        gh_se_voice_info cue=voice_info(voices,handle);
        CHECK(cue.pending&&cue.bank==8&&cue.program==(int16_t)variant&&cue.rate==11025&&
            cue.adsr1==0x80ff&&cue.adsr2==0x5fcb&&cue.attached_model==model&&model->sound_borrowers==1);
        uint32_t duplicate=99;
        CHECK(!gh_se_voice_request_attached(voices,model,&duplicate,model,-1,8,0,0,0,
            recoil_probe,&probe,surface_retry_variant,&random,&duplicate)&&!duplicate&&model->sound_borrowers==1);
        if(i==4){transport.fail_next=1;CHECK(gh_sound_control_flush_se_002ca5d8(control,voices)==GH_VOICE_PLATFORM&&
            voice_info(voices,handle).pending&&transport.count==before);raw[0x2f6]=1;}
        CHECK(!gh_sound_control_flush_se_002ca5d8(control,voices));cue=voice_info(voices,handle);
        CHECK(!cue.pending&&cue.native_voice&&transport.count==before+1);
        const recorded_voice actual=transport.voices[cue.native_voice-1];
        CHECK(actual.channels==1&&actual.frames&&!actual.loop_frames);
        if(i<2)reference[variant]=actual;
        else CHECK(actual.frames==reference[variant].frames&&actual.hash==reference[variant].hash);
        printf("PASS R200 row600 local8:0 word%u resolves%u actual PCM%016llx frames%zu pitch%u draws%u\n",
            words[i],variant,(unsigned long long)actual.hash,actual.frames,cue.pitch_q12,random.draws);
        gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
    }
    for(unsigned test=0;test<8;++test){
        memcpy(raw+0x2f4,&(const uint32_t){0x1101},4);raw[0x640]=2;raw[0x1650]=0;
        memcpy(raw+0x17b4,&(const uint32_t){10},4);memcpy(raw+0x548,&(const uint32_t){0x00560060},4);
        if(test==0)raw[0x640]=3;if(test==1)raw[0x1650]=1;if(test==2)raw[0x2f6]=2;
        if(test==3)raw[0x2f7]=1;if(test==4)memcpy(raw+0x17b4,&(const uint32_t){11},4);
        if(test==5)memcpy(raw+0x548,&(const uint32_t){96},4);
        gh_se_voice_engine *voices=new_engine(registry,disc,control,elf,elf_bytes);
        recoil_probe_context probe={.control=control};unsigned variant=0;uint32_t handle=0;
        const gh_voice_status rejected=gh_se_voice_request_attached(voices,model,&handle,model,-1,test==6?7:8,test==7?2:0,0,0,
            recoil_probe,&probe,fixed_local_variant,&variant,&handle);
        CHECK((rejected==GH_VOICE_UNSUPPORTED||(test==6&&!rejected))&&!handle);
        gh_se_voice_destroy(voices);CHECK(!model->sound_borrowers);
    }
    memcpy(raw,saved,sizeof(saved));gh_test_r200_entry_destroy(fixture);
    puts("PASS genuine registered R200 row600 reaction0/1 PCM, boundary variant words, duplicate/retry/deferred phase1 and invalid sources; authored AA records use existing material path");
}

#include "r102_em0a_recovery_voice_fixture.inc"

#include "r702_origin_adx_fixture.inc"

typedef struct {
  float position[4];
  unsigned allow, authorize_calls, probe_calls;
  uint32_t gain64;
} r301_mast_probe;
static int r301_mast_authorize(const void *owner, int16_t program, const float position[4])
{
  r301_mast_probe *state = (r301_mast_probe *)(void *)owner;
  ++state->authorize_calls;
  return state->allow && program == 0x32 && !memcmp(position, state->position, 16);
}
static gh_voice_status r301_mast_environment(void *context, const float position[4], int check_seh,
                                             gh_se_attached_environment *environment, uint32_t *frontier)
{
  r301_mast_probe *state = context;
  ++state->probe_calls;
  CHECK(check_seh == 1 && isfinite(position[0]) && isfinite(position[1]) && isfinite(position[2]));
  const gh_voice_status status = attached_sequence_probe(NULL, position, check_seh, environment, frontier);
  environment->gain64_bits = state->gain64;
  return status;
}
static void check_r301_positioned_mast_adx_stop(gh_audio_registry *registry, gh_disc *disc,
                                                gh_sound_control *control, const void *elf,
                                                size_t elf_bytes)
{
  size_t bytes;
  uint8_t *ses = read_asset(disc, "se/r301.ses", &bytes);
  gh_audio_token token;
  CHECK(!gh_audio_commit_se_with_external_index(registry, 2, ses, bytes, disc, &token) &&
        gh_audio_token_complete(registry, token));
  free(ses);
  gh_se_voice_engine *voices = new_engine(registry, disc, control, elf, elf_bytes);
  r301_mast_probe probe = {.position = {2, 3, 4, 1}, .gain64 = 0x3f800000u};
  uint32_t handle = 99;
  const unsigned starts = transport.count;
  CHECK(gh_se_voice_request_r301_cannon_002cb968(voices, &probe, r301_mast_authorize, 0x32, probe.position,
                                                 r301_mast_environment, &probe,
                                                 &handle) == GH_VOICE_UNSUPPORTED &&
        !handle);
  probe.allow = 1;
  CHECK(gh_se_voice_request_r301_cannon_002cb968(voices, &probe, r301_mast_authorize, 0x33, probe.position,
                                                 r301_mast_environment, &probe,
                                                 &handle) == GH_VOICE_UNSUPPORTED &&
        !handle);
  const float wrong_position[4] = {3, 3, 4, 1};
  CHECK(gh_se_voice_request_r301_cannon_002cb968(voices, &probe, r301_mast_authorize, 0x32, wrong_position,
                                                 r301_mast_environment, &probe,
                                                 &handle) == GH_VOICE_UNSUPPORTED &&
        !handle);
  CHECK(!gh_se_voice_active_nodes(voices) && transport.count == starts);
  CHECK(!gh_se_voice_request_r301_cannon_002cb968(voices, &probe, r301_mast_authorize, 0x32, probe.position,
                                                  r301_mast_environment, &probe, &handle) &&
        handle);
  gh_se_voice_info info = voice_info(voices, handle);
  CHECK(info.pending && !info.native_voice && info.bank == 2 && info.program == 0x32 &&
        info.position_mode == 2 && info.stop_current == 0x7f00 &&
        gh_se_voice_external_adx_nodes(voices) == 1);
  /* A failed native submit retains the real pending request and full ramp. */
  transport.fail_next = 1;
  CHECK(gh_se_voice_update(voices) == GH_VOICE_PLATFORM && gh_se_voice_frontier(voices) == 0x374df8);
  CHECK(voice_info(voices, handle).pending && voice_info(voices, handle).stop_current == 0x7f00 &&
        transport.count == starts);
  CHECK(!gh_se_voice_update(voices));
  info = voice_info(voices, handle);
  const uint32_t native = info.native_voice;
  CHECK(!info.pending && native && info.channel == 48 && info.frames == 283098 && info.rate == 48000 &&
        info.stop_current == 0x7f00 && !info.attached);
  const gate_clip_case mast = {0x32, 2, 2, 2, 48, 0x23000, 318550, 283098};
  CHECK(transport.voices[native - 1].channels == 2 && transport.voices[native - 1].frames == 283098 &&
        !transport.voices[native - 1].loop_frames && transport.voices[native - 1].nonzero > 10000 &&
        transport.voices[native - 1].hash ==
            reference_clip_hash(registry, disc, elf, elf_bytes, "se/r301.afs", 2, &mast, 0, 0));
  const float start_gain = transport.voices[native - 1].gain;
  CHECK(start_gain > 0.001f && transport.voices[native - 1].right_gain == start_gain);
  /* The live positioned path must preserve its category and spatial weight
     * in the transactional mixed voice, even though source_owner is NULL. */
  probe.gain64 = 0x3f000000u;
  CHECK(!gh_se_voice_update(voices) && voice_info(voices, handle).stop_current == 0x7f00);
  CHECK(transport.voices[native - 1].gain > 0.001f && transport.voices[native - 1].gain < start_gain);
  CHECK(transport.voices[native - 1].right_gain == transport.voices[native - 1].gain);
  /* Real room exit uses a ten-tick bank stop, not forced EOS. */
  CHECK(!gh_se_voice_scene_exit_begin(voices));
  for (unsigned frame = 0; frame < 14 && gh_se_voice_active_nodes(voices); frame++)
    CHECK(!gh_se_voice_update(voices));
  CHECK(gh_se_voice_query(voices, handle, &info) == GH_VOICE_BOUNDS && !gh_se_voice_bank_nodes(voices, 2) &&
        !gh_se_voice_active_nodes(voices) && !gh_se_voice_external_adx_nodes(voices) &&
        !transport.voices[native - 1].active && transport.voices[native - 1].stops == 1);
  /* A fresh actual32 also follows the ordinary native EOS path. */
  probe.gain64 = 0x3f800000u;
  handle = 0;
  CHECK(!gh_se_voice_request_r301_cannon_002cb968(voices, &probe, r301_mast_authorize, 0x32, probe.position,
                                                  r301_mast_environment, &probe, &handle) &&
        handle && !gh_se_voice_update(voices));
  const uint32_t eos = voice_info(voices, handle).native_voice;
  CHECK(eos);
  transport.voices[eos - 1].active = 0;
  CHECK(!gh_se_voice_update(voices) && gh_se_voice_query(voices, handle, &info) == GH_VOICE_BOUNDS &&
        !gh_se_voice_active_nodes(voices) && !gh_se_voice_external_adx_nodes(voices));
  CHECK(probe.authorize_calls == 5 && probe.probe_calls >= 4);
  gh_se_voice_destroy(voices);
}

#include "dograce_positioned_audio_fixture.inc"
#include "dograce_result_positioned_voice_fixture.inc"
int main(int argc,char **argv)
{
    CHECK(argc==2);
    gh_disc *disc=NULL;
    gh_audio_registry *registry=NULL;
    CHECK(!gh_disc_open(argv[1],&disc)&&!gh_audio_registry_create(&registry));
    CHECK(!gh_audio_startup_load(registry,disc));
    gh_sound_control control={0};
    CHECK(!gh_sound_control_from_startup(&control,disc,registry));
    size_t ses_bytes;
    uint8_t *ses=read_asset(disc,"se/r100.ses",&ses_bytes);
    gh_audio_token token;
    CHECK(!gh_audio_commit_se_with_external_index(registry,2,ses,ses_bytes,disc,&token)&&
        gh_audio_token_complete(registry,token));
    free(ses);
    const size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);
    uint8_t *elf=malloc(elf_bytes);
    CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));

    gh_se_voice_engine *voices=new_engine(registry,disc,&control,elf,elf_bytes);
    exercise(voices,&control);
    gh_se_voice_destroy(voices);
    voices=new_engine(registry,disc,&control,elf,elf_bytes);
    check_stop_order(voices);
    gh_se_voice_destroy(voices);
    voices=new_engine(registry,disc,&control,elf,elf_bytes);
    check_shared_queue(voices);
    gh_se_voice_destroy(voices);
    const gate_clip_case gate_clips[]={
        {0x0d,2,1,2,49,159744,108166,96079},
        {0x34,8,4,1,48,346112,48802,86637},
        {0x35,10,5,1,48,395264,56218,99818},
        {0x36,12,6,1,49,452608,44248,78542}
    };
    for(unsigned i=0;i<sizeof(gate_clips)/sizeof(gate_clips[0]);i++){
        voices=new_engine(registry,disc,&control,elf,elf_bytes);
        check_gate_clip(voices,registry,disc,elf,elf_bytes,"se/r100.afs",&gate_clips[i]);
        gh_se_voice_destroy(voices);
    }
    check_paired_player_grab(registry,disc,&control,elf,elf_bytes,0x100);
    check_paired_player_grab(registry,disc,&control,elf,elf_bytes,0x105);
    const unsigned roulette_rooms[]={0x100,0x103,0x104,0x200};
    for(unsigned i=0;i<sizeof(roulette_rooms)/sizeof(roulette_rooms[0]);++i)
        check_roulette_player(registry,disc,&control,elf,elf_bytes,roulette_rooms[i]);
    check_devil_critical_owner(registry,disc,&control,elf,elf_bytes);
    check_r200_stamp2_core8d(registry,disc,&control,elf,elf_bytes);
    check_r200_stamp2_surface_cue(registry,disc,&control,elf,elf_bytes);
    check_r200_em0c_attack(registry,disc,&control,elf,elf_bytes);
    check_r200_stamp2_core87(registry,disc,&control,elf,elf_bytes);
    check_r200_live_core_swing(registry,disc,&control,elf,elf_bytes);
    check_r200_jmp3_unlock(registry,disc,&control,elf,elf_bytes);
    check_r200_stamp2_attack(registry,disc,&control,elf,elf_bytes);
    check_r200_stamp2_reaction_group(registry,disc,&control,elf,elf_bytes);
    check_ema2_poison_death(registry,disc,&control,elf,elf_bytes);
    check_r301_positioned_mast_adx_stop(registry,disc,&control,elf,elf_bytes);
    ses=read_asset(disc,"se/r206.ses",&ses_bytes);
    CHECK(!gh_audio_commit_se_with_external_index(registry,2,ses,ses_bytes,disc,&token)&&
        gh_audio_token_complete(registry,token));
    free(ses);
    /* The lever's switch at 1A4910 uses internal PCM. The door motor
     * that follows uses an independent ADX member. */
    {
        voices=new_engine(registry,disc,&control,elf,elf_bytes);
        uint32_t invalid=99;
        CHECK(gh_se_voice_request_origin(voices,2,0x85,-1,-1,0,1,&invalid)==GH_VOICE_UNSUPPORTED&&!invalid);
        uint32_t effect=request(voices,0x85);
        gh_se_voice_info info=voice_info(voices,effect);
        /* 285 source blocks at the selected pitch are resampled to the mix rate. */
        CHECK(info.pending&&info.sample_slot==10&&info.rate==14000&&info.frames==27376);
        CHECK(info.pitch_q12==1194&&info.adsr1==0x80ff&&info.adsr2==0x5fc0);
        uint32_t duplicate=99;
        CHECK(!gh_se_voice_request_origin(voices,2,0x85,-1,-1,0,0,&duplicate)&&!duplicate);
        CHECK(!gh_se_voice_external_adx_nodes(voices));
        gh_se_voice_destroy(voices);
    }
    /* R206 TS 22 loops from ADPCM block 160. A repeated pass follows
     * the first 723 blocks in the native voice buffer. */
    {
        voices=new_engine(registry,disc,&control,elf,elf_bytes);
        const gh_se_attached_environment env={.output_mode=1};
        const float pos[4]={1,2,3,1};
        uint32_t handle=0;
        CHECK(!gh_se_voice_request_ts_002cb968(voices,2,0x22,pos,&env,&handle)&&handle);
        const gh_se_voice_info info=voice_info(voices,handle);
        CHECK(info.pending&&info.bank==2&&info.program==0x22&&info.sample_slot==6&&
              info.rate==16000&&info.frames==(723+723-160)*28&&info.position_mode==3);
        int found=0;
        CHECK(!gh_se_voice_update_ts_002cbf48(voices,handle,pos,64,&found)&&found);
        gh_se_voice_destroy(voices);
    }
    const gate_clip_case r206_events[]={
        {0x0e, 0,0,2,49,0x00800,131386,116736},
        {0x32, 6,3,2,48,0x34000,102298, 90880},
        {0x33, 8,4,2,48,0x4d000, 66298, 58880},
        {0xba,10,5,1,48,0x5d800, 35068, 62221}
    };
    for(unsigned i=0;i<sizeof r206_events/sizeof *r206_events;i++){
        voices=new_engine(registry,disc,&control,elf,elf_bytes);
        check_gate_clip(voices,registry,disc,elf,elf_bytes,"se/r206.afs",&r206_events[i]);
        gh_se_voice_destroy(voices);
    }
    /* The three side arenas share the SES22 sample 4 loop. The first
     * pass covers 723 ADPCM blocks, then playback returns to block 160. */
    const char *arenas[] = {"se/r803.ses", "se/r804.ses", "se/r805.ses"};
    for (unsigned i = 0; i < sizeof arenas / sizeof *arenas; ++i) {
      ses = read_asset(disc, arenas[i], &ses_bytes);
      CHECK(!gh_audio_commit_se_with_external_index(registry, 2, ses, ses_bytes, disc, &token) &&
            gh_audio_token_complete(registry, token));
      free(ses);
      voices = new_engine(registry, disc, &control, elf, elf_bytes);
      const gh_se_attached_environment env = {.output_mode = 1};
      const float pos[4] = {1, 2, 3, 1};
      uint32_t handle = 0;
      CHECK(!gh_se_voice_request_ts_002cb968(voices, 2, 0x22, pos, &env, &handle) && handle);
      const gh_se_voice_info info = voice_info(voices, handle);
      CHECK(info.pending && info.bank == 2 && info.program == 0x22 && info.sample_slot == 4 &&
            info.rate == 16000 && info.frames == (723 + 723 - 160) * 28 && info.position_mode == 3);
      int found = 0;
      CHECK(!gh_se_voice_update_ts_002cbf48(voices, handle, pos, 64, &found) && found);
      gh_se_voice_destroy(voices);
    }
    ses=read_asset(disc,"se/r802.ses",&ses_bytes);
    CHECK(!gh_audio_commit_se_with_external_index(registry,2,ses,ses_bytes,disc,&token)&&
        gh_audio_token_complete(registry,token));
    free(ses);
    const gate_clip_case r802_gates[]={
        {0x32,0,0,2,48,2048,164290,145984},
        {0x34,2,1,2,48,167936,199930,177664},
        {0x36,4,2,1,48,368640,36814,65341}
    };
    for(unsigned i=0;i<3;++i){
        voices=new_engine(registry,disc,&control,elf,elf_bytes);
        check_gate_clip(voices,registry,disc,elf,elf_bytes,"se/r802.afs",&r802_gates[i]);
        gh_se_voice_destroy(voices);
    }
    voices=new_engine(registry,disc,&control,elf,elf_bytes);
    CHECK(request(voices,0x36)&&request(voices,0x36)&&gh_se_voice_external_adx_nodes(voices)==2);
    gh_se_voice_destroy(voices);
    ses=read_asset(disc,"se/r105.ses",&ses_bytes);
    CHECK(!gh_audio_commit_se_with_external_index(registry,2,ses,ses_bytes,disc,&token)&&
        gh_audio_token_complete(registry,token));
    free(ses);
    const gate_clip_case r105_gate={0x32,2,1,1,48,159744,38992,69209};
    voices=new_engine(registry,disc,&control,elf,elf_bytes);
    check_gate_clip(voices,registry,disc,elf,elf_bytes,"se/r105.afs",&r105_gate);
    gh_se_voice_destroy(voices);
    voices=new_engine(registry,disc,&control,elf,elf_bytes);
    check_gate_local_cues(voices,&control);
    gh_se_voice_destroy(voices);
    ses=read_asset(disc,"se/r102.ses",&ses_bytes);
    CHECK(!gh_audio_commit_se_with_external_index(registry,2,ses,ses_bytes,disc,&token)&&
        gh_audio_token_complete(registry,token));
    free(ses);
    const gate_clip_case r102_clips[]={
        {0x0e,2,1,2,48,159744,131386,116736},
        {0x32,6,3,1,49,315392,42178,74861},
        {0x33,4,2,1,49,292864,21136,37443}
    };
    for(unsigned i=0;i<sizeof(r102_clips)/sizeof(r102_clips[0]);++i){
        voices=new_engine(registry,disc,&control,elf,elf_bytes);
        check_gate_clip(voices,registry,disc,elf,elf_bytes,"se/r102.afs",&r102_clips[i]);
        gh_se_voice_destroy(voices);
    }
    check_r102_em0a_6b_recovery_voice(registry,disc,&control,elf,elf_bytes);
    check_r102_em0a_charge_start_voice(registry,disc,&control,elf,elf_bytes);
    check_player_charge_impact(registry,disc,&control,elf,elf_bytes);
    check_r702_origin_adx(registry,disc,&control,elf,elf_bytes);
    check_r800_gondola_adx(registry,disc,&control,elf,elf_bytes);
    check_dograce_positioned_audio(registry,disc,&control,elf,elf_bytes);
    check_dograce_result_positioned(registry,disc,&control,elf,elf_bytes);
    free(elf);
    gh_audio_registry_destroy(registry);
    gh_disc_close(disc);
    puts("PASS actual R100 stereo AFD2 and mono AFD4/6/10/12, shared queue, sequence links, priority, gain, ramp, retry and EOS");
    return 0;
}
