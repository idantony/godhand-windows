/* Actual factory/MD0/MD1 and CORE7C transport, independent of D140 suffix. */
#include "game_enemy_damage.h"
#include "game_hitarea_internal.h"
#include "../../src/platform/task_threads.h"
static void check_default_counter_rank_matrix(gh_enemy_entry *entry,
 const gh_audio_registry *registry,gh_disc *disc,const gh_se_mix *mix,
 const gh_actor_attached_sound_bindings *binding,gh_game_scene_tables *tables,
 uint8_t *sample)
{
 gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *raw=entry->object.view.bytes;
 const size_t size=entry->object.view.size;
 uint8_t *saved=malloc(size),*complete=malloc(size);C(saved&&complete);
 memcpy(saved,raw,size);const gh_game_mt saved_mt=entry->b.init->random;
 const uint32_t offset=word(sample);
 static const float bases[5]={40,30,20,20,15};
 for(unsigned rank=2;rank<=5;++rank){
  gh_game_mt complete_mt;uint64_t pcm_hash=0;unsigned pcm_frames=0;
  for(unsigned mode=0;mode<3;++mode){
   memcpy(raw,saved,size);gh_game_mt_seed_0030f2b0(&entry->b.init->random,3);
   memcpy(raw+0x16d0,&(uint32_t){mode==2?0x2000:0},4);
   memcpy(raw+0x173c,&(float){10},4);
   const gh_game_mt initial=entry->b.init->random;
   gh_se_voice_engine *voices;
   C(!gh_se_voice_create(registry,(gh_audio_output *)&transport,mix,&voices)&&
     !gh_se_voice_bind_pitch_reference(voices,disc));
   gh_actor_attached_sound source={0};gh_actor_attached_sound_bindings b=*binding;
   b.voices=voices;b.random=&entry->b.init->random;
   C(!gh_actor_attached_sound_bind(&source,&b)&&!gh_actor_attached_sound_bind_scene_tables(&source,tables));
   gh_actor_motion motion={0};motion.b=(gh_actor_motion_bindings){.model=model,
     .work=entry->b.work,.sound=gh_actor_attached_sound_motion,.sound_context=&source};
   gh_enemy_default_counter_call call={0};uint32_t pc=0;const unsigned before=submissions;
   if(mode==1)memcpy(sample,&(uint32_t){offset+16},4);
   gh_actor_motion_status status=gh_enemy_default_counter_00274238(&call,entry,&motion,rank,1,&pc);
   if(mode==1){
    C(status&&pc==0x35fc&&call.phase==1&&model->sound_borrowers==1&&submissions==before);
    const gh_game_mt prefix=entry->b.init->random;
    uint8_t *paused=malloc(size);C(paused);memcpy(paused,raw,size);
    C(gh_enemy_default_counter_00274238(&call,entry,&motion,rank==5?4:rank+1,1,&pc)&&pc==0x274238);
    C(!memcmp(paused,raw,size)&&!memcmp(&prefix,&entry->b.init->random,sizeof(prefix)));
    C(gh_enemy_default_counter_00274238(&call,entry,&motion,rank,1,&pc)&&pc==0x35fc&&
      !memcmp(paused,raw,size)&&!memcmp(&prefix,&entry->b.init->random,sizeof(prefix)));
    memcpy(sample,&offset,4);free(paused);
    C(!gh_enemy_default_counter_00274238(&call,entry,&motion,rank,1,&pc));
   }else C(!status);
   C(call.phase==2&&!call.sound.model&&word(raw+0x2f4)==0x01006900);
   const unsigned draws=mode==2||rank==5?0:1;
   gh_game_mt expected=initial;uint32_t draw;
   if(draws)C(!gh_game_mt_next_0030f348(&expected,&draw));
   C(!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
   float timer;memcpy(&timer,raw+0x173c,4);
   if(mode==2)C(timer==10);else if(rank==5)C(timer==15);
   else {
    fenv_t env;C(!feholdexcept(&env)&&!fesetround(FE_TOWARDZERO));
    const uint32_t bits=gh_frame_unit_bits_0030f518_word(draw);float unit;
    memcpy(&unit,&bits,4);volatile float delta=unit*4.0f;
    volatile float original=bases[rank-1]+delta;
    const float expected_timer=original;C(!fesetenv(&env));
    C(!memcmp(&timer,&expected_timer,4));
   }
   C(!gh_se_voice_update(voices)&&submissions==before+1&&submitted[before].frames&&submitted[before].hash);
   if(!mode){memcpy(complete,raw,size);complete_mt=entry->b.init->random;
     pcm_hash=submitted[before].hash;pcm_frames=submitted[before].frames;}
   else if(mode==1)C(!memcmp(complete,raw,size)&&!memcmp(&complete_mt,&entry->b.init->random,sizeof(complete_mt))&&
     pcm_hash==submitted[before].hash&&pcm_frames==submitted[before].frames);
   C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
   gh_se_voice_destroy(voices);
  }
 }
 memcpy(raw,saved,size);entry->b.init->random=saved_mt;free(complete);free(saved);
 puts("PASS original274238 default ranks2..5 actualMD0/MD1: realPCM retry full actor/MT/PCM parity, rank identity, rank5 zero draw, existing2000 zero draw");
}

static void check_default_counter_callee(gh_enemy_entry *entry,
 const gh_audio_registry *registry,gh_disc *disc,const gh_se_mix *mix,
 const gh_actor_attached_sound_bindings *binding,gh_game_scene_tables *tables,
 uint8_t *sample)
{
 gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *raw=entry->object.view.bytes;
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,raw,model->root.size);
 const gh_game_mt saved_mt=entry->b.init->random;
 const uint32_t offset=word(sample);
 for(unsigned trial=0;trial<10;++trial){
  memcpy(raw,saved,model->root.size);gh_game_mt_seed_0030f2b0(&entry->b.init->random,3);
  memcpy(raw+0x16d0,&(uint32_t){trial==2?0x2000:0},4);
  memcpy(raw+0x173c,&(uint32_t){0x41200000},4);
  memcpy(raw+0x54a,&(uint16_t){13},2);raw[0x17bf]=99;
  memcpy(raw+0x17c4,&(uint32_t){0x12345678},4);
  memcpy(raw+0x17c8,&(uint16_t){0x4321},2);
  gh_se_voice_engine *voices;
  C(!gh_se_voice_create(registry,(gh_audio_output *)&transport,mix,&voices)&&
    !gh_se_voice_bind_pitch_reference(voices,disc));
  gh_actor_attached_sound source={0};gh_actor_attached_sound_bindings b=*binding;
  b.voices=voices;b.random=&entry->b.init->random;
  C(!gh_actor_attached_sound_bind(&source,&b)&&!gh_actor_attached_sound_bind_scene_tables(&source,tables));
  gh_actor_motion motion={0};motion.b=(gh_actor_motion_bindings){.model=model,
   .work=entry->b.work,.sound=gh_actor_attached_sound_motion,.sound_context=&source};
  gh_enemy_default_counter_call call={0};uint32_t pc=0;
  const unsigned before=submissions;
  const gh_game_mt before_mt=entry->b.init->random;
  const uint8_t published=entry->published;
  const size_t extent=entry->resource.file_extent;
  if(trial==3)model->native_identity=NULL;
  if(trial==4)entry->published=0;
  if(trial==5)entry->resource.file_extent=entry->resource.size+1;
  if(trial==6)motion.b.model=NULL;
  if(trial==9)call.phase=3;
  if(trial==1)memcpy(sample,&(uint32_t){offset+16},4);
  gh_actor_motion_status status=gh_enemy_default_counter_00274238(&call,entry,&motion,
    trial==7?6:1,trial==8?0:1,&pc);
  if(trial>=3){
   C(status&&pc==0x274238&&!call.sound.model&&submissions==before&&
     !memcmp(&before_mt,&entry->b.init->random,sizeof(before_mt)));
  }else{
   if(trial==1||trial==3){
    C(status&&pc==0x35fc&&call.phase==1&&model->sound_borrowers==1&&submissions==before);
    const gh_game_mt prefix=entry->b.init->random;
    uint8_t *paused=malloc(model->root.size);C(paused);memcpy(paused,raw,model->root.size);
    gh_actor_motion changed_motion=motion;
    C(gh_enemy_default_counter_00274238(&call,entry,&changed_motion,1,1,&pc)&&pc==0x274238);
    const uint64_t generation=entry->resource.source.generation;
    ++entry->resource.source.generation;
    C(gh_enemy_default_counter_00274238(&call,entry,&motion,1,1,&pc)&&pc==0x274238);
    entry->resource.source.generation=generation;
    gh_enemy_entry other={0};int original;
    const uint32_t work_flags=word((uint8_t *)entry->b.work+0x5e4);
    memcpy((uint8_t *)entry->b.work+0x5e4,&(uint32_t){work_flags|0x20000000u},4);
    C(gh_enemy_entry_002905d0(&other,&entry->b,&entry->request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&
      other.published&&gh_enemy_entry_model_is_default_counter(&other.initialize.model.model));
    memcpy((uint8_t *)entry->b.work+0x5e4,&work_flags,4);
    changed_motion.b.model=&other.initialize.model.model;
    C(gh_enemy_default_counter_00274238(&call,&other,&changed_motion,1,1,&pc)&&pc==0x274238);
    call.sound.model=&other.initialize.model.model;
    C(gh_enemy_default_counter_00274238(&call,entry,&motion,1,1,&pc)&&pc==0x274238);
    call.sound.model=model;
    C(!memcmp(paused,raw,model->root.size)&&!memcmp(&prefix,&entry->b.init->random,sizeof(prefix))&&
      model->sound_borrowers==1&&submissions==before&&call.phase==1);
    C(!gh_enemy_entry_abort_prefix(&other));free(paused);
    memcpy(sample,&offset,4);
    C(!gh_enemy_default_counter_00274238(&call,entry,&motion,1,1,&pc)&&
      !memcmp(&prefix,&entry->b.init->random,sizeof(prefix)));
   }else C(!status);
   C(call.phase==2&&!call.sound.model&&raw[0x2f4]==0&&raw[0x2f5]==0x69&&
     !raw[0x2f6]&&raw[0x2f7]==1&&raw[0x17bf]==99&&
     word(raw+0x17c4)==0x12345678&&
     (raw[0x17c8]|(unsigned)raw[0x17c9]<<8)==0x4321&&
     (raw[0x54a]|(unsigned)raw[0x54b]<<8)==13);
   C(entry->b.init->random.index==(trial==2?624u:1u));
   if(trial==2)C(word(raw+0x173c)==0x41200000);
   C(!gh_se_voice_update(voices)&&submissions==before+1&&submitted[before].frames&&submitted[before].hash);
   const gh_game_mt complete=entry->b.init->random;
   C(!gh_enemy_default_counter_00274238(&call,entry,&motion,1,1,&pc)&&
     !memcmp(&complete,&entry->b.init->random,sizeof(complete))&&submissions==before+1);
  }
  model->native_identity=model;entry->published=published;entry->resource.file_extent=extent;
  memcpy(sample,&offset,4);
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
  gh_se_voice_destroy(voices);
 }
 memcpy(raw,saved,model->root.size);entry->b.init->random=saved_mt;free(saved);
 check_default_counter_rank_matrix(entry,registry,disc,mix,binding,tables,sample);
 puts("PASS default274238 callee actualMD0/MD1 timer/state/CORE7C PCM, real preparation retry, existing2000, seven owner/parameter and four paused owner/motion/source/request rejects; HP/BF/pending cue preserved");
}

typedef struct {
 gh_enemy202_hit_call *call;gh_enemy_actor *enemy;const gh_title_player_view *player;
 gh_actor_motion_status status;uint32_t frontier;int cancel,done;
} d140_parent_call;
static void d140_parent_entry(void *context,int32_t argument)
{
 d140_parent_call *s=context;C(!argument&&gh_task_threads_current());
 s->status=s->cancel?gh_enemy_d140_cancel_native(s->enemy,&s->frontier):
   gh_enemy202_hit_0020a178(s->call,s->enemy,s->player,1,&s->frontier);
 s->done=1;
}
static gh_actor_motion_status d140_from_parent(gh_task_threads *parent,gh_task_manager *manager,
 gh_enemy202_hit_call *call,gh_enemy_actor *enemy,const gh_title_player_view *player,
 int cancel,uint32_t *frontier)
{
 d140_parent_call run={.call=call,.enemy=enemy,.player=player,.cancel=cancel};int32_t slot;
 C(!gh_task_threads_start(parent,0,d140_parent_entry,&run,0,&slot)&&slot==0&&
   !gh_tasks_run_matching_002d52a0(manager).status&&run.done);
 *frontier=run.frontier;return run.status;
}

static void check_default_counter_hit(gh_enemy_actor *enemy,
 const gh_audio_registry *registry,gh_disc *disc,const gh_se_mix *mix,
 const gh_actor_attached_sound_bindings *binding,gh_game_scene_tables *tables,
 uint8_t *sample)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *raw=entry->object.view.bytes;const size_t size=entry->object.view.size;
 uint8_t *saved=malloc(size),*baseline=malloc(size),*pl=calloc(1,GH_TITLE_PLAYER_BYTES);
 C(saved&&baseline&&pl&&!enemy->hitareas.created[0]);memcpy(saved,raw,size);
 /* This full Take runs the original 431EB0 switch before D140.
  * The surrounding audio fixture creates its enemy without an ELF. */
 const size_t image_size = (size_t)gh_disc_boot_elf_size(disc);
 uint8_t *image = malloc(image_size);
 C(!entry->b.boot_elf && !entry->b.boot_elf_bytes && image &&
   !gh_disc_read_boot_elf(disc, 0, image, image_size));
 entry->b.boot_elf = image;
 entry->b.boot_elf_bytes = image_size;
 const gh_game_mt saved_mt=entry->b.init->random;gh_game_mt baseline_mt;
 const uint32_t offset=word(sample);gh_title_player_view player;
 C(!gh_title_player_construct_00107e40(pl,GH_TITLE_PLAYER_BYTES,&player));
 memcpy(pl+0x2fe,&(uint16_t){0x100},2);memcpy(pl+0x2f4,&(uint32_t){0x00010b00},4);
 for(unsigned trial=0;trial<5;++trial){
  memset(pl+0x5fc,0,4);
  memcpy(raw,saved,size);C(!gh_game_object_pool_reset_001fdea8(entry->b.init));
  int original;uint32_t pc=0;
  C(!gh_hitarea_object_create_001fe218(entry->b.init,&entry->object.view,0,
    &enemy->hitareas.units[0],&original,&pc)&&original);enemy->hitareas.created[0]=1;
  gh_hitarea_object *body=&enemy->hitareas.units[0];
  memcpy(body->bytes+0x46,&(uint16_t){7},2);memcpy(body->bytes+0x44,&(uint16_t){100},2);
  memcpy(body->bytes+0x40,&(uint32_t){0},4);memcpy(body->bytes+0x4c,&(uint32_t){3},4);
  memcpy(body->bytes+0x60,&(uint32_t){3},4);
  entry->b.init->hitarea_native->last_hit_actors[body->index]=trial==2?NULL:&player;
  memcpy(raw+0x548,&(uint16_t){100},2);memcpy(raw+0x54a,&(uint16_t){13},2);
  memcpy(raw+0x17ac,&(uint32_t){13},4);memcpy(raw+0x16d0,&(uint32_t){0x04200002},4);
  memcpy(raw+0x16d4,&(uint32_t){0x08000000},4);memcpy(raw+0x2f4,&(uint32_t){0x00011500},4);
  memset(raw+0x760,0,4);memset(raw+0x1740,0,4);memset(raw+0x17cc,0,4);
  memcpy(raw+0x5a8,&(uint32_t){0x3f800000},4);memset(raw+0x3ac,0,2);
  raw[0x17b8]=raw[0x17ba]=raw[0x17bb]=raw[0x17bc]=raw[0x17bd]=1;
  raw[0x17b9]=word(raw+0x564)==0x200?1:0;raw[0x17bf]=99;raw[0x17c1]=0;
  gh_game_mt_seed_0030f2b0(&entry->b.init->random,1);
  gh_se_voice_engine *voices;
  C(!gh_se_voice_create(registry,(gh_audio_output *)&transport,mix,&voices)&&
    !gh_se_voice_bind_pitch_reference(voices,disc));
  gh_actor_attached_sound source={0};gh_actor_attached_sound_bindings b=*binding;
  b.voices=voices;b.random=&entry->b.init->random;
  C(!gh_actor_attached_sound_bind(&source,&b)&&!gh_actor_attached_sound_bind_scene_tables(&source,tables));
  enemy->motion.motion.b=(gh_actor_motion_bindings){.model=model,.work=entry->b.work,
    .resource=entry->resource.bytes,.resource_bytes=entry->resource.file_extent,
    .sound=gh_actor_attached_sound_motion,.sound_context=&source};
  gh_enemy202_hit_call call={0};const unsigned before=submissions;
  gh_task_record32 parent_record={0};
  gh_task_manager manager={.records=&parent_record,.capacity=1,.count=1,.current_index=-1};
  gh_task_threads *parent;C(!gh_task_threads_create(&manager,&parent));
  if(trial==1||trial==3||trial==4)memcpy(sample,&(uint32_t){offset+16},4);
  gh_actor_motion_status status=d140_from_parent(parent,&manager,&call,enemy,&player,0,&pc);
  if(trial==2){
   C(status&&pc==0x20a178&&!call.phase&&!call.counter.phase&&
     entry->b.init->random.index==624&&submissions==before&&raw[0x54a]==13);
  }else if(trial==4){
   C(status&&pc==0x35fc&&enemy->d140_invocation&&call.counter.phase==1&&model->sound_borrowers==1);
   uint8_t *prefix=malloc(size);C(prefix);memcpy(prefix,raw,size);
   const gh_game_mt prefix_mt=entry->b.init->random;
   gh_enemy_actor *wrong=malloc(sizeof(*wrong));C(wrong);*wrong=*enemy;
   C(d140_from_parent(parent,&manager,&call,wrong,&player,1,&pc)&&pc==0x20d140&&enemy->d140_invocation);
   free(wrong);
   gh_game_title_player *actor=NULL;
   C(gh_enemy_actor_enter_002905d0(enemy,&enemy->b,&entry->request,0,0,&actor)==GH_ACTOR_MOTION_BUSY&&!actor);
   call=(gh_enemy202_hit_call){0};
   C(d140_from_parent(parent,&manager,&call,enemy,&player,0,&pc)&&pc==0x20d140&&enemy->d140_invocation&&
     !memcmp(prefix,raw,size)&&!memcmp(&prefix_mt,&entry->b.init->random,sizeof(prefix_mt)));
   C(!d140_from_parent(parent,&manager,&call,enemy,&player,1,&pc)&&!enemy->d140_invocation&&model->sound_borrowers==1&&
     !memcmp(prefix,raw,size)&&!memcmp(&prefix_mt,&entry->b.init->random,sizeof(prefix_mt))&&submissions==before);
   C(enemy->d140_cancelled&&d140_from_parent(parent,&manager,&call,enemy,&player,0,&pc)&&pc==0x20d140&&
     !memcmp(prefix,raw,size)&&!memcmp(&prefix_mt,&entry->b.init->random,sizeof(prefix_mt))&&submissions==before);
   free(prefix);
  }else{
   if(trial==1||trial==3){
    C(status&&pc==0x35fc&&call.counter.phase==1&&entry->b.init->random.index==4&&
      raw[0x17bf]==100&&raw[0x54a]==13&&submissions==before&&model->sound_borrowers==1);
    uint8_t *prefix=malloc(size);C(prefix);memcpy(prefix,raw,size);
    const gh_game_mt prefix_mt=entry->b.init->random;
    C(d140_from_parent(parent,&manager,&call,enemy,&player,0,&pc)&&pc==0x35fc&&
      !memcmp(prefix,raw,size)&&!memcmp(&prefix_mt,&entry->b.init->random,sizeof(prefix_mt)));
    gh_enemy202_hit_call other_call=call;
    C(d140_from_parent(parent,&manager,&other_call,enemy,&player,0,&pc)&&pc==0x20d140);
    memcpy(body->bytes+0x4c,&(uint32_t){4},4);
    C(d140_from_parent(parent,&manager,&call,enemy,&player,0,&pc)&&pc==0x20d140);
    memcpy(body->bytes+0x4c,&(uint32_t){3},4);
    const uint8_t phase=call.phase;call.phase=0;
    C(d140_from_parent(parent,&manager,&call,enemy,&player,0,&pc)&&pc==0x20d140);
    call.phase=phase;
    C(!memcmp(prefix,raw,size)&&!memcmp(&prefix_mt,&entry->b.init->random,sizeof(prefix_mt))&&submissions==before);
    free(prefix);
    if(trial==3){memcpy(raw+0x54a,&(uint16_t){12},2);memcpy(pl+0x5fc,&(uint32_t){29},4);}
    memcpy(sample,&offset,4);
    C(!d140_from_parent(parent,&manager,&call,enemy,&player,0,&pc));
   }else C(!status);
   C(call.phase==5&&call.counter.phase==2&&entry->b.init->random.index==5&&
     raw[0x54a]==(trial==3?12:13)&&raw[0x17bf]==1&&word(raw+0x2f4)==0x01006900);
   if(!trial){memcpy(baseline,raw,size);baseline_mt=entry->b.init->random;}
   else {if(trial==3)memcpy(baseline+0x54a,&(uint16_t){12},2);C(!memcmp(baseline,raw,size)&&!memcmp(&baseline_mt,&entry->b.init->random,sizeof(baseline_mt)));}
   C(!gh_se_voice_update(voices)&&submissions==before+1&&submitted[before].frames&&submitted[before].hash);
  }
  memcpy(sample,&offset,4);C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
  gh_se_voice_destroy(voices);C(!gh_hitarea_object_release_empty_001fe278(body,&pc));
  memset(&enemy->hitareas,0,sizeof(enemy->hitareas));memset(&enemy->motion,0,sizeof(enemy->motion));
  C(!gh_task_threads_destroy(parent));
 }
 C(!gh_game_object_pool_reset_001fdea8(entry->b.init));
 memcpy(raw,saved,size);entry->b.init->random=saved_mt;free(pl);free(baseline);free(saved);
 entry->b.boot_elf=NULL;entry->b.boot_elf_bytes=0;free(image);
 puts("PASS originalC D140 full20A178 typed Take/realPCM, repeated preparation retry full actor+MT parity; changed call/Take/cursor rejected, cancel stack before sound abort, wrong source before HP/RNG; diagnostic inputs, not live recording");
}
