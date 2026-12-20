#include "game_enemy_resources.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}static void put(uint8_t*p,uint32_t v){memcpy(p,&v,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t index;gh_disc_entry e;C(!gh_disc_find(d,path,&index)&&!gh_disc_entry_at(d,index,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,index,0,b,*n));return b;}
typedef struct {gh_em_resource_prefix op;gh_em_resource_bindings binding;gh_scene_placement_status status;uint8_t done;} task;
static void body(void*context,int32_t arg){(void)arg;task*t=context;volatile unsigned local=0x4732;t->status=gh_em_resources_00294ca0(&t->op,&t->binding);C(local==0x4732);t->done=1;}
static unsigned run(task*t,gh_task_threads*threads,gh_task_manager*manager,gh_dvd_jobs*dvd,gh_enemy_se_banks*banks){int32_t slot;C(!gh_task_threads_start(threads,2,body,t,0,&slot));unsigned visits=0;while(!t->done&&visits++<150){C(!gh_tasks_run_matching_002d52a0(manager).status&&!gh_dvd_pump(dvd));if(banks){gh_enemy_se_status e=gh_enemy_se_banks_update_002cf440(banks);if(e)fprintf(stderr,"bankerror%d frontier%x detail%d\n",e,gh_enemy_se_frontier(banks),gh_enemy_se_detail(banks));C(!e);}}C(t->done&&visits<150);return visits;}

/* Original25FFC8 loops back through count25FF90, not a cached list of kinds.
 * One sound bank per canonical physical holder makes each pass observable. */
typedef struct {unsigned calls;int32_t slots[4096];int not_ready,bad_ready,error;} transform_ready_case;
static gh_object_status transform_ready_sound(void *context,int32_t slot,int *ready,uint32_t *frontier)
{
 transform_ready_case *t=context;C(t&&t->calls<4096);t->slots[t->calls++]=slot;
 if(t->error&&slot==18){*frontier=0x2cb778;return GH_OBJECT_BUSY;}
 *frontier=0;*ready=t->bad_ready?2:slot!=t->not_ready;return GH_OBJECT_OK;
}
static void transform_ready_trace(const transform_ready_case *t,const int32_t *expected,unsigned count)
{C(t->calls==count);for(unsigned i=0;i<count;++i)C(t->slots[i]==expected[i]);}
static void check_transform_ready(void)
{
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;
 C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,NULL));
 transform_ready_case t={.not_ready=-1};
 gh_object_resource_bindings b={.sound_check=transform_ready_sound,.sound_context=&t};
 uint32_t kind=0,pc=1;int original;
 /* Empty slots really count ready, but no eligible kind is an OK FFFF result. */
 C(!gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)&&kind==0xffff&&!pc&&!t.calls);
 C(!gh_stage_slots_reset(&slots,NULL));
 static const uint8_t payload[]={1};
 const uint32_t kinds[]={0x100,0x223,0x220};
 for(unsigned i=0;i<3;++i){
  C(!gh_game_objects_add_pinned_001fece0(objects,kinds[i],payload,sizeof(payload),&original)&&original);
  C(!gh_game_objects_append_sound_slot(objects,kinds[i],17+(int)i));
  C(w(slots.records+i*0x5c+0x20)==kinds[i]);
 }
 /* Physical223 wins over numerically smaller220. A fresh count pass must
  * visit bank19 again after ordinal0 returned the ineligible100. */
 static const int32_t first[]={17,18,19,17,17,18,19,17,18};
 C(!gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)&&kind==0x223&&!pc);
 transform_ready_trace(&t,first,sizeof(first)/sizeof(first[0]));
 t.calls=0;t.not_ready=18;
 static const int32_t second[]={17,18,19,17,17,18,19,17,18,19};
 C(!gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)&&kind==0x220&&!pc);
 transform_ready_trace(&t,second,sizeof(second)/sizeof(second[0]));
 /* All candidates unavailable: noncandidate/empty ordinals still scan;
  * a false-ready bank is not a host error or an invented match. */
 t.calls=0;t.not_ready=18;
 C(!gh_stage_slots_reset(&slots,NULL));
 C(!gh_game_objects_add_pinned_001fece0(objects,0x100,payload,sizeof(payload),&original)&&original);
 C(!gh_game_objects_append_sound_slot(objects,0x100,17));
 C(!gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)&&kind==0xffff&&!pc&&t.calls>32);
 /* A present candidate whose bank is false is also legitimately no match. */
 C(!gh_stage_slots_reset(&slots,NULL));t.calls=0;t.not_ready=18;
 C(!gh_game_objects_add_pinned_001fece0(objects,0x223,payload,sizeof(payload),&original)&&original);
 C(!gh_game_objects_append_sound_slot(objects,0x223,18));
 C(!gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)&&kind==0xffff&&!pc&&t.calls>0);
 gh_object_resource_bindings missing={0};
 C(gh_enemy_transform_ready_kind_0025ff90(objects,&missing,&kind,&pc)==GH_OBJECT_UNSUPPORTED&&pc==0x2cb778);
 t.calls=0;t.not_ready=-1;t.bad_ready=1;
 C(gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)==GH_OBJECT_ARGUMENT&&pc==0x2cb778&&t.calls==1);
 t.calls=0;t.bad_ready=0;t.error=1;
 C(gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)==GH_OBJECT_BUSY&&pc==0x2cb778&&t.calls==1);
 /* A pending DVD leaf without its real owner must not turn into ready. */
 t.error=0;uint32_t saved_flags=w(slots.records+8);put(slots.records+8,saved_flags|1u);
 C(gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)==GH_OBJECT_ARGUMENT&&pc==0x201098&&kind==0xffff);
 put(slots.records+8,saved_flags);
 C(gh_enemy_transform_ready_kind_0025ff90(NULL,&b,&kind,&pc)==GH_OBJECT_ARGUMENT&&pc==0x28fe58&&kind==0xffff);
 C(gh_enemy_transform_ready_kind_0025ff90(objects,NULL,&kind,&pc)==GH_OBJECT_ARGUMENT);
 C(gh_enemy_transform_ready_kind_0025ff90(objects,&b,NULL,&pc)==GH_OBJECT_ARGUMENT&&!pc);
 unsigned saved_count=slots.count;slots.count=81;
 C(gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)==GH_OBJECT_ARGUMENT);
 slots.count=saved_count;
 C(!gh_stage_slots_reset(&slots,NULL));t=(transform_ready_case){.not_ready=-1};
 C(!gh_game_objects_add_pinned_001fece0(objects,0x209,payload,sizeof(payload),&original)&&original);
 C(!gh_game_objects_append_sound_slot(objects,0x209,17));
 C(!gh_enemy_transform_ready_kind_0025ff90(objects,&b,&kind,&pc)&&kind==0x209&&!pc&&t.calls==2&&t.slots[0]==17&&t.slots[1]==17);
 gh_game_objects_destroy(objects);
 puts("PASS25FF90 original repeated-count/physical-first-ready/false-bank/emptyFFFF/error-owner contract");
}

static void check_auxiliary_selection(gh_disc *disc)
{
 const size_t n=(size_t)gh_disc_boot_elf_size(disc);
 uint8_t *elf=malloc(n),save[0x20]={0};
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,n));
 gh_em_scene_placements placements={.room04=0xffff};
 gh_boot_work work={.room=0x601};
 gh_frame_random random={.policy=GH_FRAME_CHOP_REFERENCE};
 gh_em_resource_bindings b={.work=&work,.em=&placements,.frame_random=&random};
 uint32_t kind=0xfeed,pc=0;
 random.auxiliary_word=1;
 C(gh_em_auxiliary_select_00294f70(&b,&kind,&pc)==GH_PLACE_UNSUPPORTED&&
    pc==0x1fa010&&kind==0xfeed&&random.auxiliary_word==1);
 b.save=(gh_core_save_view){save,sizeof(save)};
 b.elf=elf;b.elf_bytes=n;
 for(unsigned rank=2999;rank<=3000;++rank){
  put(save+0x1c,rank);
  for(unsigned seed=1;seed<=256;seed++){
   random.auxiliary_word=seed;
   const unsigned product=5*seed;
   const uint32_t after=((product&255)<<8)|(product>>8);
   const uint32_t expected=rank>=3000&&!(after&3u)?0x223:0x220;
   C(!gh_em_auxiliary_select_00294f70(&b,&kind,&pc)&&!pc&&kind==expected&&
     random.auxiliary_word==after);
  }
 }
 b.elf=NULL;random.auxiliary_word=52;
 C(!gh_em_auxiliary_select_00294f70(&b,&kind,&pc)&&kind==0x220&&random.auxiliary_word==0x401);
 work.room=0x600;
 C(!gh_em_auxiliary_select_00294f70(&b,&kind,&pc)&&kind==0x209&&random.auxiliary_word==0x401);
 placements.room04=0x223;
 C(!gh_em_auxiliary_select_00294f70(&b,&kind,&pc)&&kind==0x223&&random.auxiliary_word==0x401);
 work.room=0x506;
 C(!gh_em_auxiliary_select_00294f70(&b,&kind,&pc)&&!kind&&random.auxiliary_word==0x401);
 free(elf);
}
int main(int argc,char**argv){check_transform_ready();C(argc==2||(argc==3&&!strcmp(argv[2],"--hardware-audio")));int hardware=argc==3;gh_disc*d;C(!gh_disc_open(argv[1],&d));check_auxiliary_selection(d);size_t n;uint8_t*raw=load(d,"st1/r100.dat",&n),*asset_copy=malloc(n);C(asset_copy);memcpy(asset_copy,raw,n);gh_bundle bundle;gh_bundle_entry ems;C(!gh_bundle_open(raw,n,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems)&&w(ems.bytes+4)==30);gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap));gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_task_record32 records[4]={0};gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};gh_task_threads*threads;C(!gh_task_threads_create(&manager,&threads));gh_stage_slots slots={0};gh_game_objects*objects;C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,heap));gh_game_prepare prepare={0};gh_boot_work work={0};work.room=0x100;uint8_t game_state,scenario14=0,stop=1;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x100,&game_state));gh_room_state room;C(!gh_room_state_select_002bebc8(&prepare,0x100,0,&room));gh_em_scene_placements em={.stop_flag=&stop};int original;C(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,scenario14,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&original)&&original==1&&room.active[8]==30);uint8_t page[0x600];memcpy(page,room.active+0xc,0x600);task t={.binding={.em=&em,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario14,.resources={.dvd=&dvd,.heap=heap,.threads=threads}}};C(!gh_em_resources_00294ca0(&t.op,&t.binding)&&t.op.stage==9&&!stop&&!dvd.id_counter&&!gh_heap_used(heap));
 /* A new actualsetEmAll invocation stop0 performs genuine modelDVD/fiber prefix. */t.op=(gh_em_resource_prefix){0};unsigned visits=run(&t,threads,&manager,&dvd,NULL);C(t.status==GH_PLACE_UNSUPPORTED&&t.op.frontier==0x2cb278&&t.op.cursor==0&&t.op.entry_stage==1&&!t.op.prefix_complete&&visits>=2);gh_object_view model;C(!gh_game_objects_find(objects,0x202,&model)&&model.use_count==1&&model.state==3&&model.file_extent_known);size_t actual_size;uint8_t*actual=load(d,"em/em02.dat",&actual_size);C(model.file_extent==actual_size&&!memcmp(model.bytes,actual,actual_size));free(actual);uint32_t first_model_job=dvd.id_counter;C(!memcmp(page,room.active+0xc,0x600)&&!memcmp(raw,asset_copy,n));
 uint32_t kind=0xf00,pc=0;C(!gh_em_auxiliary_kind_00294f70(0x100,0xffff,&kind,&pc)&&kind==0x220);C(!gh_em_auxiliary_kind_00294f70(0x506,0x209,&kind,&pc)&&!kind);const uint16_t special_rooms[]={0x604,0x600,0x702,0x409,0x802,0x801};const uint32_t special_kinds[]={0x209,0x209,0x209,0x223,0x223,0x220};for(unsigned i=0;i<6;i++)C(!gh_em_auxiliary_kind_00294f70(special_rooms[i],0xffff,&kind,&pc)&&kind==special_kinds[i]);for(unsigned i=0;i<3;i++){const uint32_t cached[]={0x209,0x220,0x223};C(!gh_em_auxiliary_kind_00294f70(0x700,cached[i],&kind,&pc)&&kind==cached[i]);}kind=0xf00;C(gh_em_auxiliary_kind_00294f70(0x700,0xffff,&kind,&pc)==GH_PLACE_UNSUPPORTED&&kind==0xf00&&pc==0x31cef8);
 if(hardware){gh_audio_registry*registry;gh_sound_control control={0};gh_audio_output*output;int32_t native;gh_se_voice_engine*voices;gh_se_mix mix;C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,d)&&!gh_sound_control_from_startup(&control,d,registry)&&!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0x4000,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,output,&mix,&voices));gh_enemy_se_bindings bank_binding={.control=&control,.registry=registry,.disc=d,.dvd=&dvd,.default_heap=heap,.room_heap=heap,.voices=voices};gh_enemy_se_banks*banks;C(!gh_enemy_se_banks_from_startup(&bank_binding,&banks));t.binding.banks=banks;t.done=0;visits=run(&t,threads,&manager,&dvd,banks);if(t.status!=GH_PLACE_UNSUPPORTED||t.op.frontier!=0x2905d0)fprintf(stderr,"prefixStatus%d stage%u row%u frontier%x detail%d\n",t.status,t.op.stage,t.op.cursor,t.op.frontier,t.op.detail);C(t.status==GH_PLACE_UNSUPPORTED&&t.op.frontier==0x2905d0&&t.op.detail==0&&t.op.cursor==30&&t.op.live_count==28&&t.op.aux_kind==0x220&&t.op.prefix_complete&&t.op.spawn_cursor==0&&visits>=10);const uint32_t models[]={0x202,0x2a2,0x220};const unsigned counts[]={4,1,1};for(unsigned i=0;i<3;i++){C(!gh_game_objects_find(objects,models[i],&model)&&model.state==2&&model.use_count==1&&model.file_extent_known);uint32_t count;int32_t soundids[10];C(!gh_game_objects_sound_slots(objects,models[i],&count,soundids)&&count==counts[i]);for(unsigned j=0;j<count;j++){int ready;C(!gh_enemy_se_ready_002cb778(banks,soundids[j],&ready)&&ready);}char path[12];C(!gh_game_object_path(models[i],path));actual=load(d,path,&actual_size);C(model.file_extent==actual_size&&!memcmp(model.bytes,actual,actual_size));free(actual);}{gh_object_resource_bindings ready=t.binding.resources;ready.sound_check=gh_enemy_se_object_sound_check;ready.sound_context=banks;uint32_t selected=0,frontier=1;C(!gh_enemy_transform_ready_kind_0025ff90(objects,&ready,&selected,&frontier)&&selected==0x220&&!frontier);}C(dvd.id_counter==first_model_job+8);/* two additionalmodels +six realSE files */
 C(!memcmp(page,room.active+0xc,0x600)&&!memcmp(raw,asset_copy,n));for(unsigned i=0;i<30;i++)put(room.active+0xc+i*24+8,w(room.active+0xc+i*24+8)|0x80000000u);task suppressed={.binding=t.binding};unsigned finished=run(&suppressed,threads,&manager,&dvd,banks);C(suppressed.status==GH_PLACE_OK&&suppressed.op.stage==9&&suppressed.op.prefix_complete&&suppressed.op.live_count==28&&finished==1);C(!gh_game_objects_find(objects,0x220,&model)&&model.use_count==2);uint32_t jobs=dvd.id_counter;C(!gh_em_resources_00294ca0(&suppressed.op,&suppressed.binding)&&dvd.id_counter==jobs);memcpy(room.active+0xc,page,0x600);gh_game_objects_destroy(objects);objects=NULL;C(!gh_enemy_se_banks_destroy(banks)&&!gh_heap_used(heap));gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);printf("PASS actualR100 EMS30 preload allmodels202/2A2/220+sixSEbanks, originalaux220, realfiber %u visits tofirst2905D0; no enemyspawn ack\n",visits);}
 if(objects)gh_game_objects_destroy(objects);C(!gh_heap_used(heap));/* Inactive/saved-entry domains are genuine no-spawn returns. */slots=(gh_stage_slots){0};C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,heap));room.active[8]=0;stop=0;em.scratch10[0x13]=1;task scratch={.binding=t.binding};scratch.binding.room_objects=objects;scratch.binding.banks=NULL;C(gh_em_resources_00294ca0(&scratch.op,&scratch.binding)==GH_PLACE_UNSUPPORTED&&scratch.op.frontier==0x2951b0);scenario14=1;C(!gh_em_resources_00294ca0(&scratch.op,&scratch.binding)&&scratch.op.stage==9);scenario14=0;em.scratch10[0x13]=0;room.active[8]=30;for(unsigned i=0;i<30;i++)room.active[0xc+i*24+0x14]=1;task all_saved={.binding=scratch.binding};C(!gh_em_resources_00294ca0(&all_saved.op,&all_saved.binding)&&all_saved.op.stage==9&&!all_saved.op.live_count&&!gh_heap_used(heap));C(!memcmp(raw,asset_copy,n));gh_game_objects_destroy(objects);C(!gh_task_threads_destroy(threads)&&!gh_heap_destroy(heap));free(asset_copy);free(raw);gh_disc_close(d);puts("PASS stop1clear/actualEMS sourceimmutable/realem02DVDmissingSEowner/resumePC/294F70selector-RNGstrict/295860scratchgates/savedrows-noactor branch");return 0;}
