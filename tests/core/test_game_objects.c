#include "game_objects.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t u32(const uint8_t *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static const uint8_t *at(const uint8_t *b,size_t size,uint32_t a,size_t n){
 unsigned count=b[44]|(unsigned)b[45]<<8;uint32_t ph=u32(b+28);
 for(unsigned i=0;i<count;i++){CHECK((uint64_t)ph+i*32+32<=size);const uint8_t *p=b+ph+i*32;
  uint32_t v=u32(p+8),sz=u32(p+16),off=u32(p+4);if(u32(p)==1&&a>=v&&a-v<=sz&&n<=sz-(a-v)){CHECK((uint64_t)off+a-v+n<=size);return b+off+a-v;}}
 CHECK(0);return NULL;
}

typedef struct {
 gh_game_objects *objects;
 gh_object_resource_bindings bindings;
 gh_object_resource_load load;
 gh_object_view view;
 gh_object_status result;
 uint32_t frontier;
 int sound_ready, sound_calls, returned;
} object_load_case;

static gh_object_status sound_ready(void *context,int32_t slot,int *ready,uint32_t *frontier){
 object_load_case *test=context;
 CHECK(slot==17);
 *frontier=0;
 *ready=test->sound_ready;
 test->sound_calls++;
 return GH_OBJECT_OK;
}

static void load_el00(void *context,int32_t kind){
 object_load_case *test=context;
 test->result=gh_game_objects_load_wait_001fe8a0(&test->load,test->objects,(uint32_t)kind,
  &test->bindings,1,&test->view,&test->frontier);
 test->returned=1;
}

typedef struct {int hold,fail;unsigned probes;} source_hold;
static gh_object_status source_probe(void *context,const void *source,size_t bytes,int *borrowed){
 source_hold *hold=context;CHECK(source&&bytes);++hold->probes;
 if(hold->fail)return GH_OBJECT_BUSY;
 *borrowed=hold->hold;return GH_OBJECT_OK;
}
static gh_object_status release_slot(void *context,int32_t slot,uint32_t *frontier){
 (void)context;CHECK(slot==-1||slot==17);*frontier=0;return GH_OBJECT_OK;
}
static void verify_live_update(gh_disc *disc){
 gh_stage_slots slots={0};
 gh_heap *heap;
 gh_dvd_jobs dvd;
 gh_dvd_jobs_init(&dvd,disc);
 gh_task_record32 tasks[2]={{.thread_id=-1},{.thread_id=-1}};
 gh_task_manager manager={.records=tasks,.capacity=2,.count=2,.current_index=-1};
 gh_task_threads *threads;
 object_load_case test={0};
 CHECK(!gh_heap_create(1024*1024,&heap));
 CHECK(!gh_game_objects_create(&slots,0,&test.objects));
 CHECK(!gh_stage_slots_reset(&slots,NULL));
 CHECK(!gh_task_threads_create(&manager,&threads));
 test.bindings=(gh_object_resource_bindings){.dvd=&dvd,.heap=heap,.threads=threads,
  .sound_check=sound_ready,.sound_context=&test};
 int32_t slot=-1;
 CHECK(!gh_task_threads_start(threads,0,load_el00,&test,0x600,&slot)&&slot==0);
 CHECK(!gh_tasks_run_matching_002d52a0(&manager).status&&!test.returned&&test.load.stage==1);
 CHECK(!gh_game_objects_append_sound_slot(test.objects,0x600,17));

 uint32_t frontier;
 gh_object_view view;
 CHECK(!gh_game_objects_find(test.objects,0x600,&view)&&view.state==1&&(view.flags&1));
 const uint8_t *bytes=view.bytes;
 CHECK(!gh_game_objects_update_bound_001fe748(test.objects,&test.bindings,&frontier)&&!frontier);
 CHECK(!gh_game_objects_find(test.objects,0x600,&view)&&view.state==1&&(view.flags&1)&&!test.sound_calls);
 uint32_t job=u32(slots.records+0x1c);
 for(unsigned i=0;i<8&&gh_dvd_check(&dvd,job);i++)CHECK(!gh_dvd_pump(&dvd));
 CHECK(!gh_dvd_check(&dvd,job));
 CHECK(!gh_game_objects_update_bound_001fe748(test.objects,&test.bindings,&frontier)&&!frontier);
 CHECK(!gh_game_objects_find(test.objects,0x600,&view)&&view.state==1&&!(view.flags&1)&&test.sound_calls==1);
 test.sound_ready=1;
 CHECK(!gh_game_objects_update_bound_001fe748(test.objects,&test.bindings,&frontier)&&!frontier);
 CHECK(!gh_game_objects_find(test.objects,0x600,&view)&&view.state==2&&view.bytes==bytes&&test.sound_calls==2);
 for(unsigned i=0;i<4&&!test.returned;i++)CHECK(!gh_tasks_run_matching_002d52a0(&manager).status);
 CHECK(test.returned&&!test.result&&!test.frontier&&test.view.state==3&&test.view.use_count==1&&test.view.bytes==bytes);
 gh_object_source_witness witness={0};
 CHECK(!gh_game_objects_capture_source(test.objects,0x600,bytes,view.file_extent,&witness));
 CHECK(!gh_game_objects_validate_source(test.objects,&witness,bytes,view.file_extent));
 source_hold hold={.hold=1,.fail=1};
 gh_game_objects_bind_source_borrower(test.objects,source_probe,&hold);
 const size_t held_bytes=gh_heap_used(heap);CHECK(held_bytes);
 CHECK(gh_game_objects_release_nonpinned_001fef30(test.objects,release_slot,NULL,&frontier)==GH_OBJECT_BUSY);
 CHECK(gh_heap_used(heap)==held_bytes&&!gh_game_objects_validate_source(test.objects,&witness,bytes,witness.size));
 hold.fail=0;
 CHECK(!gh_game_objects_release_nonpinned_001fef30(test.objects,release_slot,NULL,&frontier));
 CHECK(gh_game_objects_find(test.objects,0x600,&view)==GH_OBJECT_MISSING&&gh_heap_used(heap)==held_bytes);
 CHECK(!gh_game_objects_validate_source(test.objects,&witness,bytes,witness.size));
 gh_object_source_witness forged=witness;forged.size++;
 CHECK(gh_game_objects_validate_source(test.objects,&forged,bytes,1)==GH_OBJECT_MISSING);
 CHECK(!gh_game_objects_update_bound_001fe748(test.objects,&test.bindings,&frontier)&&gh_heap_used(heap)==held_bytes);
 /* A pinned child outlives a removed parent independently of the
  * effect probe. Replacing only one of two aliases cannot free it. */
 int pinned=0;const uint8_t replacement[16]={0};
 CHECK(witness.size>64);
 CHECK(!gh_game_objects_add_pinned_001fece0(test.objects,0x253,bytes+16,16,&pinned)&&pinned);
 CHECK(!gh_game_objects_add_pinned_001fece0(test.objects,0x369,bytes+32,16,&pinned)&&pinned);
 hold.hold=0;
 CHECK(!gh_game_objects_update_bound_001fe748(test.objects,&test.bindings,&frontier)&&gh_heap_used(heap)==held_bytes);
 CHECK(!gh_game_objects_add_pinned_001fece0(test.objects,0x253,replacement,16,&pinned)&&pinned);
 gh_game_objects_bind_source_borrower(test.objects,NULL,NULL);
 CHECK(!gh_game_objects_update_bound_001fe748(test.objects,&test.bindings,&frontier)&&gh_heap_used(heap)==held_bytes);
 CHECK(!gh_game_objects_validate_source(test.objects,&witness,bytes+32,16));
 CHECK(!gh_game_objects_add_pinned_001fece0(test.objects,0x369,replacement,16,&pinned)&&pinned);
 CHECK(!gh_game_objects_update_bound_001fe748(test.objects,&test.bindings,&frontier)&&!gh_heap_used(heap));
 CHECK(gh_game_objects_validate_source(test.objects,&witness,bytes,1)==GH_OBJECT_MISSING);
 CHECK(!gh_game_objects_update_bound_001fe748(test.objects,&test.bindings,&frontier)&&!gh_heap_used(heap));

 CHECK(!gh_task_threads_destroy(threads));
 gh_game_objects_destroy(test.objects);
 CHECK(!gh_heap_used(heap)&&!gh_heap_destroy(heap));
}

typedef struct {int calls,slots[16],not_ready,error;} ready_scan_case;
static gh_object_status ready_scan_sound(void *context,int32_t slot,int *ready,uint32_t *frontier)
{
 ready_scan_case *test=context;
 CHECK(test->calls<16);test->slots[test->calls++]=slot;
 if(test->error&&slot==18){*frontier=0x2cb778;return GH_OBJECT_BUSY;}
 *frontier=0;*ready=slot!=test->not_ready;return GH_OBJECT_OK;
}
static void verify_ready_scan(void)
{
 gh_stage_slots slots={0};gh_game_objects *objects;
 CHECK(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,NULL));
 ready_scan_case test={.not_ready=-1};
 gh_object_resource_bindings bindings={.sound_check=ready_scan_sound,.sound_context=&test};
 int count=-1;uint32_t kind=0,frontier=1;
 /* Original UpdateStateReady visits even empty FFFF records and marks them
  * ready. They count; FFFF as a returned kind is not a host error. */
 CHECK(!gh_game_objects_ready_count_0028fe58(objects,&bindings,&count,&frontier)&&count==32&&!frontier&&!test.calls);
 CHECK(!gh_game_objects_ready_kind_0028fed8(objects,&bindings,0,&kind,&frontier)&&kind==0xffff&&!frontier);
 CHECK(!gh_stage_slots_reset(&slots,NULL));
 static const uint8_t bytes[]={1};int original;
 const uint32_t kinds[]={0x220,0x100,0x202};
 for(unsigned i=0;i<3;++i){
  CHECK(!gh_game_objects_add_pinned_001fece0(objects,kinds[i],bytes,sizeof(bytes),&original)&&original);
  CHECK(!gh_game_objects_append_sound_slot(objects,kinds[i],17+(int)i));
 }
 CHECK(!gh_game_objects_ready_count_0028fe58(objects,&bindings,&count,&frontier)&&count==32&&!frontier&&
       test.calls==3&&test.slots[0]==17&&test.slots[1]==18&&test.slots[2]==19);
 test.calls=0;
 CHECK(!gh_game_objects_ready_kind_0028fed8(objects,&bindings,0,&kind,&frontier)&&kind==0x220&&!frontier&&test.calls==1&&test.slots[0]==17);
 /* A second query must really recheck, even though the first wrote state2. */
 CHECK(!gh_game_objects_ready_kind_0028fed8(objects,&bindings,0,&kind,&frontier)&&kind==0x220&&test.calls==2&&test.slots[1]==17);
 test.calls=0;
 CHECK(!gh_game_objects_ready_kind_0028fed8(objects,&bindings,1,&kind,&frontier)&&kind==0x100&&test.calls==2&&test.slots[0]==17&&test.slots[1]==18);
 test.calls=0;test.not_ready=18;
 CHECK(!gh_game_objects_ready_count_0028fe58(objects,&bindings,&count,&frontier)&&count==31&&test.calls==3);
 test.calls=0;
 CHECK(!gh_game_objects_ready_kind_0028fed8(objects,&bindings,1,&kind,&frontier)&&kind==0x202&&test.calls==3);
 test.calls=0;
 CHECK(!gh_game_objects_ready_kind_0028fed8(objects,&bindings,2,&kind,&frontier)&&kind==0xffff&&test.calls==3);
 test.calls=0;
 CHECK(!gh_game_objects_ready_kind_0028fed8(objects,&bindings,31,&kind,&frontier)&&kind==0xffff&&!frontier&&test.calls==3);
 test.calls=0;
 CHECK(!gh_game_objects_ready_kind_0028fed8(objects,&bindings,-1,&kind,&frontier)&&kind==0xffff&&!frontier&&test.calls==3);
 test.calls=0;test.error=1;
 CHECK(gh_game_objects_ready_count_0028fe58(objects,&bindings,&count,&frontier)==GH_OBJECT_BUSY&&frontier==0x2cb778&&test.calls==2);
 test.calls=0;
 CHECK(gh_game_objects_ready_kind_0028fed8(objects,&bindings,1,&kind,&frontier)==GH_OBJECT_BUSY&&frontier==0x2cb778&&test.calls==2);
 test.calls=0;
 CHECK(!gh_game_objects_ready_kind_0028fed8(objects,&bindings,0,&kind,&frontier)&&kind==0x220&&!frontier&&test.calls==1);
 CHECK(gh_game_objects_ready_count_0028fe58(NULL,&bindings,&count,&frontier)==GH_OBJECT_ARGUMENT);
 CHECK(gh_game_objects_ready_kind_0028fed8(NULL,&bindings,0,&kind,&frontier)==GH_OBJECT_ARGUMENT);
 CHECK(gh_game_objects_ready_count_0028fe58(objects,&bindings,NULL,&frontier)==GH_OBJECT_ARGUMENT);
 CHECK(gh_game_objects_ready_kind_0028fed8(objects,&bindings,0,NULL,&frontier)==GH_OBJECT_ARGUMENT);
 gh_game_objects_destroy(objects);
 puts("PASS original ready physical-order scan, every-slot/emptyFFFF count, nth short circuit/recheck, false/error/negative/out-of-range and absent owner");
}

int main(int argc,char **argv){
 gh_stage_slots slots={0},room={0};gh_game_objects *m,*rm;gh_game_assets assets={0};gh_boot_work work={0};gh_object_view view;
 gh_disc *disc;CHECK(argc==3 && gh_disc_open(argv[1],&disc)==GH_DISC_OK);
 FILE *f=fopen(argv[2],"rb");CHECK(f&&!fseek(f,0,SEEK_END));long size=ftell(f);CHECK(size>0);rewind(f);
 uint8_t *elf=malloc((size_t)size);CHECK(elf&&fread(elf,1,(size_t)size,f)==(size_t)size);fclose(f);
 const uint8_t *table=at(elf,(size_t)size,u32(at(elf,(size_t)size,0x3c3cc4,4)),42*8);
 CHECK(gh_game_objects_create(&slots,0,&m)==GH_OBJECT_OK && slots.count==80 && slots.configured);
 CHECK(gh_game_objects_create(&room,1,&rm)==GH_OBJECT_OK && room.count==32);
 CHECK(gh_stage_slots_reset(&slots,NULL)==GH_STAGE_OK && gh_stage_slots_reset(&room,NULL)==GH_STAGE_OK);
 assets.work=&work;CHECK(gh_game_objects_register_startup(m,&assets)==GH_OBJECT_NOT_READY && !(work.flags&0x80));
 /* Read the real43 payloads, using the actual ELF's ID-to-source-slot table. */
 for(unsigned i=0;i<43;i++){
  uint32_t id=i<2?0x100+i:u32(table+(i-2)*8);unsigned slot=i<2?i:u32(table+(i-2)*8+4);char path[12];size_t index;gh_disc_entry e;
  CHECK(slot<43 && gh_game_object_path(id,path)==GH_GAME_OK);
  CHECK(gh_disc_find(disc,path,&index)==GH_DISC_OK&&gh_disc_entry_at(disc,index,&e)==GH_DISC_OK);
  assets.objects[slot].pointer=malloc((size_t)e.size);assets.object_sizes[slot]=(size_t)e.size;assets.object_file_sizes[slot]=(size_t)e.size;CHECK(assets.objects[slot].pointer);
  CHECK(gh_disc_read(disc,index,0,assets.objects[slot].pointer,(size_t)e.size)==GH_DISC_OK);
 }
 CHECK(u32(table+41*8)==0xffff);work.flags=0x400;
 void *last=assets.objects[42].pointer;assets.objects[42].pointer=NULL;
 CHECK(gh_game_objects_register_startup(m,&assets)==GH_OBJECT_ARGUMENT && !(work.flags&0x80));
 CHECK(gh_game_objects_find(m,0x100,&view)==GH_OBJECT_OK && view.bytes==assets.objects[0].pointer);
 CHECK(gh_game_objects_find(m,0x23f,&view)==GH_OBJECT_MISSING);assets.objects[42].pointer=last;
 CHECK(gh_game_objects_register_startup(m,&assets)==GH_OBJECT_OK && (work.flags&0x80));
 for(unsigned i=0;i<43;i++){
  uint32_t id=i<2?0x100+i:u32(table+(i-2)*8);unsigned slot=i<2?i:u32(table+(i-2)*8+4);
  CHECK(gh_game_objects_find(m,id,&view)==GH_OBJECT_OK && view.bytes==assets.objects[slot].pointer && view.size==assets.object_sizes[slot]&&view.file_extent_known&&view.file_extent==assets.object_file_sizes[slot]);
  CHECK(view.state==2 && view.use_count==-100 && view.kind==id && view.file_kind==(id|0x40000000));
  CHECK(u32(slots.records+i*0x5c+0x20)==id && u32(slots.records+i*0x5c+0x10)==i+1);
 }
 /* Actuallate1FE748 defaultstate2 mustnotpretendmodelinitialization.
  * All43actual pinnedpayload/holderbytes androomemptyrecords stayunchanged. */
 {uint8_t snapshot[80*0x5c],room_snapshot[32*0x5c];uint32_t frontier;
  memcpy(snapshot,slots.records,sizeof(snapshot));memcpy(room_snapshot,room.records,sizeof(room_snapshot));
  CHECK(gh_game_objects_update_001fe748(m,&frontier)==GH_OBJECT_OK&&!frontier&&!memcmp(snapshot,slots.records,sizeof(snapshot)));
  CHECK(gh_game_objects_update_001fe748(rm,&frontier)==GH_OBJECT_OK&&!frontier&&!memcmp(room_snapshot,room.records,sizeof(room_snapshot)));
 }
 /* Replacement frees the old kind then uses the actual first free slot. */
 int original=0;CHECK(gh_game_objects_add_pinned_001fece0(m,0x100,assets.objects[1].pointer,assets.object_sizes[1],&original)==GH_OBJECT_OK&&original==1);
 CHECK(gh_game_objects_find(m,0x100,&view)==GH_OBJECT_OK && view.bytes==assets.objects[1].pointer);
 for(unsigned i=0;i<32;i++)CHECK(gh_game_objects_add_pinned_001fece0(rm,0x500+i,assets.objects[0].pointer,assets.object_sizes[0],&original)==GH_OBJECT_OK);
 CHECK(gh_game_objects_find(rm,0x500,&view)==GH_OBJECT_OK && view.file_kind==UINT32_MAX);
 CHECK(gh_game_objects_add_pinned_001fece0(rm,0x100,assets.objects[0].pointer,assets.object_sizes[0],&original)==GH_OBJECT_CAPACITY && original==0);
 CHECK(gh_game_objects_add_pinned_001fece0(rm,0x500,NULL,1,&original)==GH_OBJECT_ARGUMENT);
 CHECK(gh_stage_slots_reset(&room,NULL)==GH_STAGE_OK);room.records[8]=4;
 CHECK(gh_game_objects_add_pinned_001fece0(rm,0x100,assets.objects[0].pointer,assets.object_sizes[0],&original)==GH_OBJECT_OK);
 CHECK(u32(room.records)==0 && u32(room.records+0x5c+0x20)==0x100);
 /* Canonical reset invalidates the pointer handles without stale-view alias. */
 CHECK(gh_stage_slots_reset(&slots,NULL)==GH_STAGE_OK && gh_game_objects_find(m,0x100,&view)==GH_OBJECT_MISSING);
 gh_game_objects_destroy(m);gh_game_objects_destroy(rm);CHECK(!slots.configured && !room.configured);
 verify_live_update(disc);
 verify_ready_scan();
 for(unsigned i=0;i<43;i++)free(assets.objects[i].pointer);free(elf);gh_disc_close(disc);
 puts("PASS actual43 asset/ELF source associations, original80/32 slots, pinned replacement/full/reset handles");return 0;
}
