#include "se_voice.h"
#include "game_actor_model.h"
#include "../platform/disc.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static void pcm(gh_se_voice_engine *s,uint32_t handle,size_t expected,uint64_t digest){const int16_t *data;size_t frames;uint64_t hash=UINT64_C(14695981039346656037);C(gh_se_voice_pcm_view(s,handle,&data,&frames)==GH_VOICE_OK && frames==expected);for(size_t i=0;i<frames;++i){uint16_t n=(uint16_t)data[i];hash=(hash^(n&255))*UINT64_C(1099511628211);hash=(hash^(n>>8))*UINT64_C(1099511628211);}C(hash==digest);}

static gh_voice_status attached_probe(void *context,const float position[4],int update,
    gh_se_attached_environment *environment,uint32_t *frontier)
{
 (void)context;
 (void)position;
 (void)update;
 *environment=(gh_se_attached_environment){.output_mode=1,.gain64_bits=0x3f800000,.se_level_q8=0x5a00,
     .listener_matrix_d0={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}};
 *frontier=0;
 return GH_VOICE_OK;
}

static void check_native_completion(gh_audio_output *output,const gh_se_voice_info *info)
{
 /* Finite leaves are submitted at 48 kHz and may have long native buffers. */
 const ULONGLONG deadline=GetTickCount64()+(info->frames+47)/48+5000;
 uint64_t high_water=0;
 int active;
 do{
  Sleep(5);
  uint64_t played;
  C(!gh_audio_output_active(output,info->native_voice,&active,&played));
  if(played>high_water)high_water=played;
 }while(active&&GetTickCount64()<deadline);
 C(!active&&high_water&&high_water<=info->frames);
}

#include "r101_death_voice_fixture.inc"
#include "r102_pickup_de_fade_fixture.inc"
#include "slot2_positioned_voice_fixture.inc"

/* Observe the chosen mix at an interrupted listener update. A centered CORE
 * sample may also be a legitimate non-Heat sound. Its number alone cannot
 * prove which path admitted it. */
static gh_voice_status heat_listener(void *arg, const float position[4], int update,
                                     gh_se_attached_environment *environment, uint32_t *frontier)
{
  if (*(const int *)arg) {
    *frontier = 0x2cf058;
    return GH_VOICE_UNSUPPORTED;
  }
  return attached_probe(NULL, position, update, environment, frontier);
}

/* Real PL00 DAT/model and startup CORE descriptors, independent of room.
 * The borrowed29 path keeps its separate registered lender certificate. */
static uint8_t *load_heat_resource(gh_disc *disc, const char *path, size_t *bytes)
{
  size_t index;
  gh_disc_entry entry;
  C(!gh_disc_find(disc, path, &index) && !gh_disc_entry_at(disc, index, &entry));
  *bytes = (size_t)entry.size;
  uint8_t *data = malloc(*bytes);
  C(data && !gh_disc_read(disc, index, 0, data, *bytes));
  return data;
}
static void check_player_heat_mix(gh_audio_registry *registry, gh_disc *disc, gh_audio_output *output)
{
  size_t room_bytes, player_bytes;
  uint8_t *room = load_heat_resource(disc, "st1/r100.dat", &room_bytes);
  uint8_t *player = load_heat_resource(disc, "pl/pl00.dat", &player_bytes);
  gh_bundle bundle, pl;
  gh_bundle_entry md, tm;
  C(!gh_bundle_open(room, room_bytes, &bundle) && !gh_bundle_open(player, player_bytes, &pl) &&
    !gh_bundle_find(&pl, "MD", 0, &md) && !gh_bundle_find(&pl, "TM3", 0, &tm));
  gh_heap *heap;
  gh_room_pools pools = {0};
  C(!gh_heap_create(32 * 1024 * 1024, &heap) &&
    !gh_game_room_pools_initialize_002a5d80(&pools, &bundle, heap));
  gh_boot_work work = {.room = 0x503};
  uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view actor;
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &actor));
  /* The constructor supplies PL00 storage/VT; the live player creator supplies
  * its object type before model binding and attached sound dispatch. */
  memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
  gh_actor_model model = {0};
  uint32_t fog = 0x123456;
  int original = 0;
  C(!gh_actor_model_bind_packet_inputs(&model, heap, &fog) &&
    !gh_actor_model_initialize_00149738(&model, &actor, &work, &pools, &md, &tm, 0, 0,
                                        GH_STATIC_BINARY32_REFERENCE, &original) &&
    original && model.ready && model.native_identity == &model);
  gh_se_mix mix;
  gh_se_voice_engine *voices;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(registry, output, &mix, &voices) &&
    !gh_se_voice_bind_pitch_reference(voices, disc));
  const unsigned rooms[] = {0x100, 0x104, 0x503};
  static const struct {
    unsigned program, slot, rate, finish;
  } cues[] = {
      {0x3d, 0x29, 22050, 0}, {0x11f, 0x91, 16000, 0}, {0x29, 0x1e, 16000, 1}, {0x12d, 0x9c, 22050, 1}};
  for (unsigned r = 0; r < sizeof(rooms) / sizeof(*rooms); r++)
    for (unsigned i = 0; i < sizeof(cues) / sizeof(*cues); i++) {
      work.room = (int16_t)rooms[r];
      memcpy(raw + 0x5f2, &(uint16_t){3}, 2);
      memcpy(raw + 0x15f4, &(uint32_t){0}, 4);
      raw[0x1684] = 1;
      memcpy(raw + 0x2f4, &(uint32_t){cues[i].finish ? 0x10900u : 0}, 4);
      uint32_t handle = 0;
      C(!gh_se_voice_request_attached(voices, &model, &handle, &model, -1, 0, (int16_t)cues[i].program, 0,
                                      0, attached_probe, NULL, NULL, NULL, &handle) &&
        handle);
      gh_se_voice_info info;
      C(!gh_se_voice_query(voices, handle, &info) && info.pending && info.bank == 0 &&
        info.program == (int)cues[i].program && info.sample_slot == cues[i].slot &&
        info.rate == cues[i].rate);
      C(!gh_se_voice_update(voices) && !gh_se_voice_query(voices, handle, &info) && info.native_voice &&
        !info.pending);
      C(!gh_se_voice_abort_attached_owner(voices, &model) && !model.sound_borrowers);
    }
  /* Compare the same descriptor with each part of the Heat proof missing.
  * Pause the common listener before any alternate path can start playback. */
  work.room = 0x503;
  for (unsigned bad = 0; bad < 6; bad++) {
    model.native_identity = &model;
    memcpy(raw + 0x214, &(uint32_t){0x41d220}, 4);
    memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
    memcpy(raw + 0x2f4, &(uint32_t){0x10900}, 4);
    raw[0x1684] = 1;
    if (bad == 1)
      model.native_identity = NULL;
    if (bad == 2)
      memcpy(raw + 0x214, &(uint32_t){0x4479c8}, 4);
    if (bad == 3)
      raw[0x1684] = 0;
    if (bad == 4)
      memcpy(raw + 0x2f4, &(uint32_t){0x900}, 4);
    if (bad == 5)
      memcpy(raw + 0x2fe, &(uint16_t){0x200}, 2);
    int pause = 0;
    uint32_t handle = 0;
    gh_voice_status result = gh_se_voice_request_attached(voices, &model, &handle, &model, -1, 0, 0x12d, 0,
                                                          0, heat_listener, &pause, NULL, NULL, &handle);
    if (bad == 1) {
      C(result == GH_VOICE_ARGUMENT && !handle && !model.sound_borrowers);
      continue;
    }
    C(!result && handle);
    pause = 1;
    C(gh_se_voice_update(voices) == GH_VOICE_UNSUPPORTED && gh_se_voice_frontier(voices) == 0x2cf058);
    gh_se_attached_failure failure = {0};
    gh_se_voice_last_attached_failure(voices, &failure);
    C(failure.during_update && !failure.bank && failure.program == 0x12d &&
      failure.combat_profile == (bad == 0));
    gh_se_voice_info pending;
    C(!gh_se_voice_query(voices, handle, &pending) && pending.pending && !pending.native_voice);
    C(!gh_se_voice_abort_attached_owner(voices, &model) && !model.sound_borrowers);
  }
  memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
  gh_se_voice_destroy(voices);
  C(!gh_actor_model_release(&model) && !gh_game_room_pools_release(&pools) && !gh_heap_used(heap) &&
    !gh_heap_destroy(heap));
  free(player);
  free(room);
  puts(
      "PASS native PL00 Heat3D/11F and finish29/12D real CORE PCM across rooms, listener suspension and Heat identity checks");
}

/* Loader/voice-service regression only: the actor below supplies the direct
 * attached-call ABI, not a registered419 placement or a playable room. The
 * real R302 SES2:2 row must return before probing, drawing or decoding. */
static gh_voice_status disabled419_probe(void *context, const float position[4], int update,
                                         gh_se_attached_environment *environment, uint32_t *frontier)
{
  (void)position;
  (void)update;
  (void)environment;
  ++*(unsigned *)context;
  *frontier = 0x2cdd18;
  return GH_VOICE_UNSUPPORTED;
}
static gh_voice_status disabled419_random(void *context, uint32_t *word, uint32_t *frontier)
{
  ++*(unsigned *)context;
  *word = 0;
  *frontier = 0x31cfe0;
  return GH_VOICE_UNSUPPORTED;
}
static void check_r302_419_disabled_service(gh_disc *disc, gh_audio_output *output)
{
  size_t bytes;
  uint8_t *ses = load_heat_resource(disc, "se/r302.ses", &bytes);
  gh_audio_registry *registry;
  gh_audio_token token;
  C(!gh_audio_registry_create(&registry) &&
    !gh_audio_commit_room_se(registry, 0x302, ses, bytes, disc, &token));
  free(ses);
  C(gh_audio_token_complete(registry, token));
  gh_sound_span programs, sys, samples, afd;
  C(!gh_audio_bank_views(registry, 2, &programs, &sys, &samples, &afd) && programs.size >= 8);
  uint32_t count, table;
  memcpy(&count, programs.data, 4);
  memcpy(&table, programs.data + 4, 4);
  C(count > 2 && table <= programs.size && programs.size - table >= 3u * 48u);
  static const uint8_t disabled[48] = {[15] = 0x80, [40] = 0xff, [41] = 0xff};
  C(!memcmp(programs.data + table + 2u * 48u, disabled, sizeof(disabled)));
  uint8_t descriptor[48], before[48];
  memset(descriptor, 0xa5, sizeof(descriptor));
  memcpy(before, descriptor, sizeof(before));
  C(gh_audio_get_program(registry, 2, 2, 0, descriptor) == GH_AUDIO_DISABLED &&
    !memcmp(descriptor, before, sizeof(before)));
  gh_se_mix mix;
  gh_se_voice_engine *voices;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(registry, output, &mix, &voices));
  gh_boot_work work = {.room = 0x302};
  uint8_t raw[0x8a0] = {0};
  memcpy(raw + 0x214, &(const uint32_t){0x421848}, 4);
  memcpy(raw + 0x2fe, &(const uint16_t){0x419}, 2);
  gh_actor_model model = {
      .bound = 1,
      .parts_ready = 1,
      .work = &work,
      .root = {.bytes = raw, .size = sizeof(raw), .alias_f0 = raw + 0xb0, .original_vtable214 = 0x421848}};
  model.native_identity = &model;
  unsigned probes = 0, draws = 0;
  uint8_t keys[65] = {0};
  for (unsigned i = 0; i < sizeof(keys); ++i) {
    uint32_t handle = 0xdeadbeef;
    C(!gh_se_voice_request_attached(voices, &model, &keys[i], &model, -1, 2, 2, 0, 0, disabled419_probe,
                                    &probes, disabled419_random, &draws, &handle) &&
      !handle && !gh_se_voice_frontier(voices) && !gh_se_voice_active_nodes(voices) &&
      !gh_se_voice_bank_nodes(voices, 2) && !gh_se_voice_bank_in_use(voices, 2) && !model.sound_borrowers &&
      !probes && !draws);
  }
  C(!gh_se_voice_update(voices) && !gh_se_voice_active_nodes(voices) &&
    !gh_se_voice_bank_in_use(voices, 2) && !probes && !draws);
  gh_se_voice_destroy(voices);
  gh_audio_registry_destroy(registry);
  puts(
      "PASS actual R302 SES2:2 disabled row unchanged lookup and65 attached-call drops, zero nodes/borrowers/probes/draws; loader/service scope only");
}

static void check_devil_impact(gh_audio_registry *registry,gh_disc *disc,gh_audio_output *output)
{
 gh_se_mix mix;
 gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 C(!gh_se_voice_create(registry,output,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_boot_work work={.room=0x100};
 uint8_t raw[0x1980]={0};
 memcpy(raw+0x2f4,&(const uint32_t){0x1101},4);
 memcpy(raw+0x2fe,&(const uint16_t){0x220},2);
 memcpy(raw+0x3ac,&(const uint16_t){0x100},2);
 memcpy(raw+0x564,&(const uint32_t){0x220},4);
 memcpy(raw+0x640,&(const uint16_t){0xfe},2);
 memcpy(raw+0xb0,&(const float[]){3,0,0,1},16);
 gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
    .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x4479c8}};
 model.native_identity=&model;
 uint32_t handle=0;
 C(gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,0x121,0,0,
     attached_probe,NULL,NULL,NULL,&handle)==GH_VOICE_UNSUPPORTED&&!handle);
 C(gh_se_voice_frontier(voices)==0x2cbf78&&!gh_se_voice_abort_attached_owner(voices,&model)&&
     !model.sound_borrowers);
 raw[0x640]=0xff;
 C(!gh_se_voice_request_attached(voices,&model,&handle,&model,-1,0,0x121,0,0,
     attached_probe,NULL,NULL,NULL,&handle)&&handle);
 gh_se_voice_info info;
 C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&info.bank==0&&info.program==0x121&&
     info.sample_slot==147&&info.rate==20000&&info.adsr2==0x5fc0&&
     info.attached&&info.attached_model==&model&&info.attached_part==-1);
 C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&!info.pending&&
     info.native_voice&&info.frames);
 check_native_completion(output,&info);
 C(!gh_se_voice_abort_attached_owner(voices,&model)&&!model.sound_borrowers);
 gh_se_voice_destroy(voices);
 puts("PASS actual Devil CORE0:0121 slot147 on muted XAudio2, wrong stamp rejected");
}

static void check_west_em00_recovery(gh_audio_registry *registry,gh_disc *disc,gh_audio_output *output)
{
 size_t index;
 gh_disc_entry file;
 C(!gh_disc_find(disc,"se/em00.ses",&index)&&!gh_disc_entry_at(disc,index,&file));
 void *data=malloc((size_t)file.size);
 gh_audio_token token;
 C(data&&!gh_disc_read(disc,index,0,data,(size_t)file.size)&&
     !gh_audio_commit_se_with_external_index(registry,8,data,(size_t)file.size,disc,&token)&&
     gh_audio_token_complete(registry,token));
 free(data);

 gh_se_mix mix;
 gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 C(!gh_se_voice_create(registry,output,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_boot_work work={.room=0x100};
 uint8_t raw[0x1980]={0};
 memcpy(raw+0x2f4,&(const uint32_t){0x00016c00},4);
 memcpy(raw+0x2fe,&(const uint16_t){0x0202},2);
 memcpy(raw+0x564,&(const uint32_t){0x0200},4);
 memcpy(raw+0x640,&(const uint16_t){9},2);
 raw[0x1650]=5;
 memcpy(raw+0x16c4,&(const uint32_t){6},4);
 memcpy(raw+0x16d0,&(const uint32_t){0x04200502},4);
 memcpy(raw+0x16d4,&(const uint32_t){0x08000000},4);
 memcpy(raw+0xb0,&(const float[]){3,0,0,1},16);
 gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,
     .root={.bytes=raw,.size=sizeof(raw),.alias_f0=raw+0xb0,.original_vtable214=0x4479c8}};
 model.native_identity=&model;

 uint32_t handle=0;
 C(gh_se_voice_request_attached(voices,&model,&handle,&model,-1,8,0x10,0,0,
     attached_probe,NULL,NULL,NULL,&handle)==GH_VOICE_UNSUPPORTED&&!handle);
 C(gh_se_voice_frontier(voices)==0x2cbf78&&!gh_se_voice_abort_attached_owner(voices,&model)&&
     !model.sound_borrowers);
 raw[0x640]=10;
 C(!gh_se_voice_request_attached(voices,&model,&handle,&model,-1,8,0x10,0,0,
     attached_probe,NULL,NULL,NULL,&handle)&&handle);
 gh_se_voice_info info;
 C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&info.bank==8&&info.program==0x10&&
     info.sample_slot==12&&info.rate==11025&&info.adsr2==0x5fcb&&
     info.attached&&info.attached_model==&model&&info.attached_part==-1);
 gh_sound_span descriptor,compressed;
 gh_adpcm_pcm decoded={0};
 C(!gh_audio_sample_at(registry,8,12,&descriptor,&compressed)&&descriptor.size==16);
 C(!gh_audio_decode_ps_adpcm(compressed.data,compressed.size,&decoded)&&decoded.frames);
 size_t nonzero=0;
 for(size_t i=0;i<decoded.frames;++i)nonzero+=decoded.samples[i]!=0;
 const size_t frames=decoded.frames;
 gh_audio_pcm_release(&decoded);
 C(nonzero&&!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&
     !info.pending&&info.native_voice&&info.frames);
 check_native_completion(output,&info);
 C(!gh_se_voice_abort_attached_owner(voices,&model)&&!model.sound_borrowers);
 gh_se_voice_destroy(voices);
 printf("PASS actual R100 stamp10 EM00 bank8:10 slot12 on muted XAudio2, wrong stamp rejected; PCM %zu/%zu nonzero\n",
     nonzero,frames);
}

int main(int argc,char **argv){
 gh_disc *disc;gh_disc_entry file;size_t index;void *data;gh_audio_registry *registry;gh_audio_token token;gh_audio_output *output;int32_t native;gh_se_voice_engine *engine;gh_se_mix mix={0x7f00,1,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE};gh_se_voice_info info;uint32_t handle[8],unknown;
 C(argc==2 && gh_disc_open(argv[1],&disc)==GH_DISC_OK && gh_disc_find(disc,"se/core.ses",&index)==GH_DISC_OK && gh_disc_entry_at(disc,index,&file)==GH_DISC_OK);
 data=malloc((size_t)file.size);C(data && gh_disc_read(disc,index,0,data,(size_t)file.size)==GH_DISC_OK && gh_audio_registry_create(&registry)==GH_AUDIO_OK && gh_audio_commit_se(registry,0,data,(size_t)file.size,&token)==GH_AUDIO_OK);free(data);
 gh_voice_status status=gh_audio_output_create(&output,&native);if(status){fprintf(stderr,"real XAudio2 unavailable0x%08lx\n",(unsigned long)(uint32_t)native);return 2;}
 check_r101_death_voice_pending(disc,output);
 C(gh_audio_output_set_gain(output,0)==GH_VOICE_OK); /* actual voices process, no repeated QA sound */
 gh_se_mix defaults;C(gh_se_mix_boot_defaults_002c9e78(&defaults,0x4000,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)==GH_VOICE_OK && defaults.se_level_q8==0x5a00 && defaults.output_mode==1 && defaults.system_flags==0x4000);
 C(gh_se_voice_create(registry,output,&mix,&engine)==GH_VOICE_OK);
 C(gh_se_voice_request_origin(engine,0,0x160,-1,-1,0,0,&handle[0])==GH_VOICE_OK && handle[0]);
 C(gh_se_voice_query(engine,handle[0],&info)==GH_VOICE_OK && info.pending && !info.native_voice && info.sample_slot==172 && info.pitch_q12==1365 && info.rate==16000 && info.adsr1==0x80ff && info.adsr2==0x5fc0 && info.level_q14==16256);
 pcm(engine,handle[0],60915,UINT64_C(0xfb441e2ef9433f43));
 C(gh_se_voice_request_origin(engine,0,0x161,-1,-1,0,0,&handle[1])==GH_VOICE_OK);
 pcm(engine,handle[1],23053,UINT64_C(0xd4d01775af4b4818));
 C(gh_se_voice_update(engine)==GH_VOICE_OK);
 C(gh_se_voice_query(engine,handle[1],&info)==GH_VOICE_OK && !info.pending && info.channel==0 && info.native_voice && info.sample_slot==173 && info.pitch_q12==1194);
 C(gh_se_voice_query(engine,handle[0],&info)==GH_VOICE_OK && info.channel==1);
 C(gh_se_voice_request_origin(engine,0,1,-1,-1,0,0,&unknown)==GH_VOICE_UNSUPPORTED && !unknown && gh_se_voice_frontier(engine)==0x2cb8a0);
 /* Five channels match original group0..4. Equal priority may replace oldest;
  * newest-first list means the oldest of six queued handles is consumed last. */
 for(unsigned i=2;i<8;++i)C(gh_se_voice_request_origin(engine,0,0x15e,-1,-1,0,0,&handle[i])==GH_VOICE_OK);
 pcm(engine,handle[2],29660,UINT64_C(0x58f608fb773f8d88));
 C(gh_se_voice_update(engine)==GH_VOICE_OK);
 unsigned active_count=0;for(unsigned i=0;i<8;++i)if(gh_se_voice_query(engine,handle[i],&info)==GH_VOICE_OK)++active_count;
 C(active_count==5);
 C(gh_se_voice_query(engine,handle[0],&info)==GH_VOICE_BOUNDS && gh_se_voice_query(engine,handle[1],&info)==GH_VOICE_BOUNDS && gh_se_voice_query(engine,handle[5],&info)==GH_VOICE_BOUNDS);
 for(unsigned i=2;i<8;++i)if(i!=5)C(gh_se_voice_query(engine,handle[i],&info)==GH_VOICE_OK);
 ULONGLONG end=GetTickCount64()+4000;uint64_t progress=0;
 do{C(gh_se_voice_update(engine)==GH_VOICE_OK);active_count=0;
  for(unsigned i=0;i<8;++i)if(gh_se_voice_query(engine,handle[i],&info)==GH_VOICE_OK){int active;uint64_t played;++active_count;C(gh_audio_output_active(output,info.native_voice,&active,&played)==GH_VOICE_OK);if(played>progress)progress=played;}
  if(!active_count)break;Sleep(10);
 }while(GetTickCount64()<end);
 C(!active_count && progress>1000);
 /* Reuse after deletion must not leave stale active-list links/cycles. */
 C(gh_se_voice_request_origin(engine,0,0x160,-1,-1,0,0,&handle[0])==GH_VOICE_OK && gh_se_voice_update(engine)==GH_VOICE_OK);
 gh_se_voice_destroy(engine);
 C(gh_se_voice_create(registry,output,&mix,&engine)==GH_VOICE_OK);
 /* Menu page changes share the same origin consumer but start in a
  * different channel group. Use the registry as the slot oracle. */
 const unsigned menu_programs[] = {0x15f, 0x163, 0x164};
 for (unsigned j = 0; j < sizeof menu_programs / sizeof *menu_programs; ++j) {
   uint8_t row[48];
   const int16_t id = (int16_t)menu_programs[j];
   C(!gh_audio_get_program(registry, 0, id, 0, row));
   uint32_t token = 0;
   C(!gh_se_voice_request_origin(engine, 0, id, -1, -1, 0, 0, &token) && token);
   C(!gh_se_voice_query(engine, token, &info) && info.pending && info.program == id &&
     info.sample_slot == (unsigned)(row[4] | row[5] << 8));
 }
 C(!gh_se_voice_update(engine));
 gh_se_voice_destroy(engine);
 C(gh_se_voice_create(registry, output, &mix, &engine) == GH_VOICE_OK);
 uint32_t queued[64];for(unsigned i=0;i<64;++i)C(gh_se_voice_request_origin(engine,0,0x161,-1,-1,0,0,&queued[i])==GH_VOICE_OK && queued[i]);
 C(gh_se_voice_request_origin(engine,0,0x161,-1,-1,0,0,&unknown)==GH_VOICE_OK && !unknown);
 C(gh_se_voice_update(engine)==GH_VOICE_OK);active_count=0;
 for(unsigned i=0;i<64;++i)if(gh_se_voice_query(engine,queued[i],&info)==GH_VOICE_OK)++active_count;
 C(active_count==21); /* five live channels and16 queue-overflow EE voices */
 C(gh_se_voice_update(engine)==GH_VOICE_OK);active_count=0;
 for(unsigned i=0;i<64;++i)if(gh_se_voice_query(engine,queued[i],&info)==GH_VOICE_OK)++active_count;
 C(active_count==5);
 gh_se_voice_destroy(engine);
 C(gh_se_voice_create(registry,output,&defaults,&engine)==GH_VOICE_OK);
 C(gh_se_voice_request_origin(engine,0,0x160,-1,-1,0,0,&unknown)==GH_VOICE_OK && unknown);
 C(gh_se_voice_query(engine,unknown,&info)==GH_VOICE_OK && info.level_q14==11520);
 uint32_t mc_handle=unknown;
 /* Actual R020 logo program2D: verified absent canonicalSEH is explicit;
  * nonempty/unknown environment cannot silently become a successful event. */
 C(gh_se_voice_request_origin(engine,0,0x2d,-1,-1,0,0,&unknown)==GH_VOICE_UNSUPPORTED && gh_se_voice_frontier(engine)==0x2cae10);
 const uint8_t unknown_seh=0;C(gh_se_voice_bind_origin_seh(engine,&unknown_seh,1)==GH_VOICE_OK);
 C(gh_se_voice_request_origin(engine,0,0x2d,-1,-1,0,0,&unknown)==GH_VOICE_UNSUPPORTED && !unknown);
 C(gh_se_voice_bind_origin_seh(engine,0,0)==GH_VOICE_OK);
 C(gh_se_voice_request_origin(engine,0,0x2d,-1,-1,0,0,&handle[0])==GH_VOICE_OK && handle[0]);
 pcm(engine,handle[0],71456,UINT64_C(0xc9dde56414a0a8b8));
 C(gh_se_voice_query(engine,handle[0],&info)==GH_VOICE_OK && info.sample_slot==34 && info.rate==18000 && info.pitch_q12==1536 && info.level_q14==8163);
 C(gh_se_voice_request_origin(engine,0,0x2d,-1,-1,0,0,&unknown)==GH_VOICE_OK && !unknown);
 C(gh_se_voice_update(engine)==GH_VOICE_OK);
 C(gh_se_voice_query(engine,handle[0],&info)==GH_VOICE_OK && info.channel==15 && info.native_voice);
 C(gh_se_voice_request_origin(engine,0,0x2d,-1,-1,0,0,&unknown)==GH_VOICE_OK && !unknown);
 for(unsigned t=1;t<4;++t)C(gh_se_voice_update(engine)==GH_VOICE_OK);
 C(gh_se_voice_request_origin(engine,0,0x2d,-1,-1,0,0,&handle[1])==GH_VOICE_OK && handle[1]);
 C(gh_se_voice_update(engine)==GH_VOICE_OK);
 C(gh_se_voice_query(engine,handle[1],&info)==GH_VOICE_OK && info.channel==16);
 for(unsigned t=1;t<4;++t)C(gh_se_voice_update(engine)==GH_VOICE_OK);
 C(gh_se_voice_request_origin(engine,0,0x2d,-1,-1,0,0,&handle[2])==GH_VOICE_OK && handle[2]);
 C(gh_se_voice_update(engine)==GH_VOICE_OK);
 C(gh_se_voice_query(engine,handle[0],&info)==GH_VOICE_BOUNDS);
 C(gh_se_voice_query(engine,handle[1],&info)==GH_VOICE_OK && info.channel==16);
 C(gh_se_voice_query(engine,handle[2],&info)==GH_VOICE_OK && info.channel==15);
 /* Same real device, muted master: independent group0 voice remains active. */
 C(gh_se_voice_query(engine,mc_handle,&info)==GH_VOICE_OK && info.channel==0);
 Sleep(80);C(gh_se_voice_update(engine)==GH_VOICE_OK);
 C(gh_se_voice_query(engine,handle[2],&info)==GH_VOICE_OK);int logo_active;uint64_t logo_played;
 C(gh_audio_output_active(output,info.native_voice,&logo_active,&logo_played)==GH_VOICE_OK && logo_active && logo_played>0);
 end=GetTickCount64()+2500;
 do{C(gh_se_voice_update(engine)==GH_VOICE_OK);active_count=0;for(unsigned k=1;k<3;++k)if(gh_se_voice_query(engine,handle[k],&info)==GH_VOICE_OK)++active_count;if(!active_count)break;Sleep(10);}while(GetTickCount64()<end);
 C(!active_count); /* real logo voice EOS, not a timer-acknowledged event */
 gh_se_voice_destroy(engine);
 /* The actual R105 moving gate uses a bank2 local repeating sample. */
 C(!gh_disc_find(disc,"se/r105.ses",&index)&&!gh_disc_entry_at(disc,index,&file));
 data=malloc((size_t)file.size);
 C(data&&!gh_disc_read(disc,index,0,data,(size_t)file.size)&&
   !gh_audio_commit_se_with_external_index(registry,2,data,(size_t)file.size,disc,&token));
 free(data);
 C(!gh_se_voice_create(registry,output,&defaults,&engine)&&!gh_se_voice_bind_origin_seh(engine,NULL,0));
 uint32_t gate=0;
 status=gh_se_voice_request_origin(engine,2,0x10,-1,-1,0,0,&gate);
 if(status)fprintf(stderr,"R105 gate loop request %d at %08x\n",status,gh_se_voice_frontier(engine));
 C(!status&&gate&&!gh_se_voice_query(engine,gate,&info));
 C(info.pending&&info.sample_slot==5&&info.rate==16000&&info.pitch_q12==1365&&
   info.frames==(815u+814u)*28u&&info.level_q14==0x5a00u*(65u<<8)/0x7f00u/2u);
 C(!gh_se_voice_update(engine)&&!gh_se_voice_query(engine,gate,&info)&&!info.pending&&info.channel==39);
 uint64_t gate_played=0;
 int gate_active=0;
 for(unsigned wait=0;wait<600&&gate_played<=815u*28u;wait++){
  Sleep(5);
  C(!gh_audio_output_active(output,info.native_voice,&gate_active,&gate_played));
 }
 C(gate_active&&gate_played>815u*28u&&!gh_se_voice_stop_bank_002cbc58(engine,2,0)&&!gh_se_voice_update(engine));
 C(!gh_se_voice_query(engine,gate,&info)&&info.retiring&&!info.native_voice);
 puts("PASS actual R105 bank2 gate loop, original ADPCM markers and native SamplesPlayed");
 gh_se_voice_destroy(engine);
 check_r302_419_disabled_service(disc,output);
 check_player_heat_mix(registry,disc,output);
 check_devil_impact(registry,disc,output);
 check_r102_pickup_de_fade(registry,disc,output);
 check_west_em00_recovery(registry,disc,output);
 check_slot2_positioned_pcm(disc,output);
 gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);gh_disc_close(disc);
 printf("PASS actualMC/logo program->sample->nativePCM/ADSR->muted realXAudio2 voices; LIFO, five channels, equalpriority replacement, completion/reuse; progress%llu\n",(unsigned long long)progress);return 0;
}
