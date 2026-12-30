#include "sound_scene.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"line%d: %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*read_file(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;CHECK(gh_disc_find(d,p,&i)==GH_DISC_OK&&gh_disc_entry_at(d,i,&e)==GH_DISC_OK);*n=(size_t)e.size;uint8_t*b=malloc(*n);CHECK(b&&gh_disc_read(d,i,0,b,*n)==GH_DISC_OK);return b;}
typedef struct {gh_sound_scene *scene;gh_bundle *bundle;gh_boot_work *work;gh_dvd_jobs*dvd;gh_heap*heap;gh_task_threads*threads;int returned;gh_sound_scene_status status;} context;
static void load(void*p,int32_t a){context*c=p;(void)a;c->status=gh_sound_scene_initialize_002cabe8(c->scene,c->bundle,c->work,c->dvd,c->heap,c->threads);c->returned=1;}
int main(int argc,char**argv){gh_disc*d;gh_audio_registry*r;gh_sound_control control={0};gh_sound_scene scene={0};gh_heap*h;gh_dvd_jobs dvd;gh_task_threads*t;gh_task_record32 records[4]={0};gh_task_manager m={.records=records,.capacity=4,.count=4,.current_index=-1};gh_boot_work w={0};size_t n;gh_bundle bundle;gh_sound_span prog,sys,samples,afd;
 CHECK(argc==2&&gh_disc_open(argv[1],&d)==GH_DISC_OK);CHECK(gh_audio_registry_create(&r)==GH_AUDIO_OK);
 CHECK(gh_sound_scene_from_startup(&scene,&control,r)==GH_SOUND_SCENE_ARGUMENT);
 CHECK(gh_audio_startup_load(r,d)==GH_AUDIO_OK&&gh_sound_control_from_startup(&control,d,r)==GH_VOICE_OK);
 CHECK(gh_sound_scene_from_startup(&scene,&control,r)==GH_SOUND_SCENE_OK&&control.effects.initialized&&control.effects.group==0);
 CHECK(!scene.ready&&!scene.fade_ratio_bits&&!scene.default_ratio_bits);
 CHECK(!scene.current_bank118&&!scene.current_request11c&&!scene.current_weight120);
 for(unsigned j=0;j<5;j++)CHECK(!scene.ratios60[j]&&!scene.ratios74[j]&&!scene.ratios88[j]);
 CHECK(gh_sound_scene_from_startup(&scene,&control,r)==GH_SOUND_SCENE_BUSY);
 uint8_t*pack=read_file(d,"st0/r020.dat",&n);CHECK(gh_bundle_open(pack,n,&bundle)==GH_BUNDLE_OK);
 CHECK(gh_heap_create(2*1024*1024,&h)==GH_MEM_OK);gh_dvd_jobs_init(&dvd,d);CHECK(gh_task_threads_create(&m,&t)==GH_THREAD_OK);
 w.room=0x20;memset((uint8_t*)&w+0x5e4,0xff,4);context c={&scene,&bundle,&w,&dvd,h,t,0,0};int32_t slot;unsigned visits=0;
 CHECK(gh_task_threads_start(t,2,load,&c,0,&slot)==GH_THREAD_OK);
 while(!c.returned&&visits<12){CHECK(gh_tasks_run_matching_002d52a0(&m).status==GH_TASK_OK);
  if(!visits){CHECK(scene.job&&scene.loading.pointer&&!scene.ready&&gh_heap_used(h)>0);CHECK(gh_audio_bank_views(r,2,&prog,&sys,&samples,&afd)==GH_AUDIO_NOT_FOUND);CHECK(gh_sound_scene_release_loading(&scene,&dvd,h)==GH_SOUND_SCENE_BUSY);}
  /* Changing the caller's current room after issue must not relabel
   * the outstanding R020 read as a different room bank. */
  if (!visits) w.room = 0x100;
  CHECK(gh_dvd_pump(&dvd)==GH_DVD_OK);visits++;
 }
 w.room = 0x20;
 CHECK(c.returned&&c.status==GH_SOUND_SCENE_OK&&visits==3&&scene.ready&&!scene.loading.pointer&&gh_heap_used(h)==0);
 CHECK(scene.control==&control&&scene.registry==r&&gh_audio_token_complete(r,scene.bank2));
 gh_audio_token live = {0};
 uint16_t current_room = 0;
 CHECK(gh_audio_room_source(r, &live, &current_room) && current_room == 0x20 &&
       live.generation == scene.bank2.generation && gh_audio_token_complete(r, live));
 CHECK(scene.sample_budget==0xc8000&&scene.current_bank118==-1&&scene.current_request11c==-2&&scene.current_weight120==-1);
 CHECK(!scene.seh.bytes&&!scene.bmh.bytes&&!scene.ts.bytes);
 for(unsigned i=0;i<5;i++)CHECK(scene.ratios60[i]==0x3f800000&&scene.ratios74[i]==0x3f800000&&scene.ratios88[i]==0x3c9374bc);
 uint32_t flags;memcpy(&flags,(uint8_t*)&w+0x5e4,4);CHECK(flags==0xfffff7ff);
 uint8_t*ses=read_file(d,"se/r020.ses",&n);gh_sound_bank original;CHECK(gh_sound_bank_open(ses,n,&original)==GH_SOUND_OK);
 CHECK(gh_audio_bank_views(r,2,&prog,&sys,&samples,&afd)==GH_AUDIO_OK&&!afd.data&&!afd.size);
 CHECK(prog.size==original.sections[0].size&&!memcmp(prog.data,original.sections[0].data,prog.size));CHECK(samples.size==original.sections[3].size&&!memcmp(samples.data,original.sections[3].data,samples.size));free(ses);
 CHECK(gh_audio_startup_ready(r,0,0,0));CHECK(gh_sound_scene_initialize_002cabe8(&scene,&bundle,&w,&dvd,h,t)==GH_SOUND_SCENE_BUSY);
 /* Same canonical registry survives real room-bank release/reload. */
 gh_audio_token old=scene.bank2;gh_sound_span core0,core3,bgm;
 CHECK(gh_audio_bank_views(r,0,&core0,&sys,&samples,&afd)==GH_AUDIO_OK);
 CHECK(gh_audio_bank_views(r,3,&core3,&sys,&samples,&afd)==GH_AUDIO_OK);
 CHECK(gh_audio_bgm0_table(r,&bgm)==GH_AUDIO_OK);
 CHECK(gh_audio_release_bank(r,2)==GH_AUDIO_OK&&!gh_audio_token_complete(r,old));
 CHECK(!gh_audio_room_source(r, &live, &current_room));
 control.room_heaps[1].closed=1;scene=(gh_sound_scene){0};
 CHECK(gh_sound_scene_from_startup(&scene,&control,r)==GH_SOUND_SCENE_OK);
 free(pack);pack=read_file(d,"st1/r100.dat",&n);CHECK(gh_bundle_open(pack,n,&bundle)==GH_BUNDLE_OK);
 w.room=0x100;c.returned=0;c.status=GH_SOUND_SCENE_OK;visits=0;
 CHECK(gh_task_threads_start(t,2,load,&c,0,&slot)==GH_THREAD_OK);
 while(!c.returned&&visits++<12){CHECK(gh_tasks_run_matching_002d52a0(&m).status==GH_TASK_OK);CHECK(gh_dvd_pump(&dvd)==GH_DVD_OK);}
 CHECK(c.returned&&c.status==GH_SOUND_SCENE_OK&&scene.ready&&!scene.loading.pointer);
 CHECK(scene.bank2.owner==r&&scene.bank2.generation>old.generation&&gh_audio_token_complete(r,scene.bank2));
 CHECK(gh_audio_room_source(r, &live, &current_room) && current_room == 0x100 &&
       live.generation == scene.bank2.generation && !gh_audio_token_complete(r, old));
 CHECK(!control.room_heaps[1].closed&&gh_heap_used(h)==0);
 CHECK(gh_audio_bank_views(r,0,&prog,&sys,&samples,&afd)==GH_AUDIO_OK&&prog.data==core0.data);
 CHECK(gh_audio_bank_views(r,3,&prog,&sys,&samples,&afd)==GH_AUDIO_OK&&prog.data==core3.data);
 CHECK(gh_audio_bgm0_table(r,&prog)==GH_AUDIO_OK&&prog.data==bgm.data);
 CHECK(gh_audio_bank_views(r,2,&prog,&sys,&samples,&afd)==GH_AUDIO_OK&&afd.size==432);
 for(unsigned i=0;i<13;i++){gh_sound_span row;uint64_t off,bytes;uint8_t pair[8];size_t entry;
  CHECK(gh_audio_external_sample(r,2,i,&row,&off,&bytes)==GH_AUDIO_OK);
  unsigned member=(unsigned)row.data[2]|(unsigned)row.data[3]<<8;
  CHECK(gh_disc_find(d,"se/r100.afs",&entry)==GH_DISC_OK);
  CHECK(gh_disc_read(d,entry,8+(uint64_t)member*8,pair,8)==GH_DISC_OK);
  uint32_t expected_off,expected_bytes;memcpy(&expected_off,pair,4);memcpy(&expected_bytes,pair+4,4);
  CHECK(off==expected_off&&bytes==expected_bytes);
 }

 CHECK(gh_audio_release_bank(r,2)==GH_AUDIO_OK);
 scene=(gh_sound_scene){0};
 CHECK(gh_sound_scene_from_startup(&scene,&control,r)==GH_SOUND_SCENE_OK);
 free(pack);pack=read_file(d,"st1/r102.dat",&n);CHECK(gh_bundle_open(pack,n,&bundle)==GH_BUNDLE_OK);
 gh_bundle_entry ts;
 CHECK(gh_bundle_find(&bundle,"TS",0,&ts)==GH_BUNDLE_OK&&ts.size==704);
 w.room=0x102;c.returned=0;visits=0;
 /* Break the last sentinel in the test's owned room buffer before any enqueue. */
 uint8_t *sentinel=pack+ts.offset+0x240;
 CHECK(!*sentinel);*sentinel=1;
 CHECK(gh_sound_scene_initialize_002cabe8(&scene,&bundle,&w,&dvd,h,t)==GH_SOUND_SCENE_ASSET&&
       scene.frontier==0x2cb080&&!scene.job&&!scene.ready&&!gh_heap_used(h));
 *sentinel=0;
 CHECK(gh_task_threads_start(t,2,load,&c,0,&slot)==GH_THREAD_OK);
 while(!c.returned&&visits++<12){CHECK(gh_tasks_run_matching_002d52a0(&m).status==GH_TASK_OK);CHECK(gh_dvd_pump(&dvd)==GH_DVD_OK);}
 CHECK(c.returned&&c.status==GH_SOUND_SCENE_OK&&scene.ready&&!scene.loading.pointer);
 CHECK(scene.ts.bytes==ts.bytes&&scene.ts_count==8&&control.ts_head2c==&scene.ts_rows[7]);
 CHECK(gh_audio_token_complete(r,scene.bank2)&&gh_audio_bank_views(r,2,&prog,&sys,&samples,&afd)==GH_AUDIO_OK&&afd.size==304);
 for(unsigned i=0;i<scene.ts_count;++i){
  const gh_sound_ts_row *row=&scene.ts_rows[i];
  CHECK(row->offset==0x10+i*0x50&&row->flags0c==1&&!row->volume10&&
        !row->voice14&&!row->disabled12&&!row->state13);
 }
 /* R806 stores twenty 0x50-byte positional sound rows. Reject a count
  * beyond the table before creating a bank or starting a DVD job. */
 CHECK(gh_audio_release_bank(r,2)==GH_AUDIO_OK);
 control.room_heaps[1].closed=1;scene=(gh_sound_scene){0};
 CHECK(gh_sound_scene_from_startup(&scene,&control,r)==GH_SOUND_SCENE_OK);
 free(pack);pack=read_file(d,"st8/r806.dat",&n);CHECK(gh_bundle_open(pack,n,&bundle)==GH_BUNDLE_OK);
 CHECK(gh_bundle_find(&bundle,"TS",0,&ts)==GH_BUNDLE_OK&&ts.size==1664);
 w.room=0x806;c.returned=0;visits=0;
 CHECK(pack[ts.offset+12]==20);pack[ts.offset+12]=21;
 CHECK(gh_sound_scene_initialize_002cabe8(&scene,&bundle,&w,&dvd,h,t)==GH_SOUND_SCENE_UNSUPPORTED&&
       scene.frontier==0x2cb080&&!scene.job&&!scene.ready&&!gh_heap_used(h));
 pack[ts.offset+12]=20;
 CHECK(gh_task_threads_start(t,2,load,&c,0,&slot)==GH_THREAD_OK);
 while(!c.returned&&visits++<12){CHECK(gh_tasks_run_matching_002d52a0(&m).status==GH_TASK_OK);CHECK(gh_dvd_pump(&dvd)==GH_DVD_OK);}
 CHECK(c.returned&&c.status==GH_SOUND_SCENE_OK&&scene.ready&&!scene.loading.pointer);
 CHECK(scene.ts_count==20&&control.ts_head2c==&scene.ts_rows[19]&&scene.ts.bytes==ts.bytes);
 for(unsigned i=0;i<20;i++){
  const gh_sound_ts_row *row=scene.ts_rows+i;
  CHECK(row->offset==0x10+i*0x50&&row->flags0c==1&&!row->volume10&&
        !row->voice14&&!row->disabled12&&!row->state13);
 }
 /* R203 supplies an SEH 1.1 header and selects effect pair 2 for both cores. */
 CHECK(gh_audio_release_bank(r,2)==GH_AUDIO_OK);
 control.room_heaps[1].closed=1;scene=(gh_sound_scene){0};
 CHECK(gh_sound_scene_from_startup(&scene,&control,r)==GH_SOUND_SCENE_OK);
 free(pack);pack=read_file(d,"st2/r203.dat",&n);CHECK(gh_bundle_open(pack,n,&bundle)==GH_BUNDLE_OK);
 w.room=0x203;c.returned=0;c.status=GH_SOUND_SCENE_OK;visits=0;
 CHECK(gh_task_threads_start(t,2,load,&c,0,&slot)==GH_THREAD_OK);
 while(!c.returned&&visits++<12){CHECK(gh_tasks_run_matching_002d52a0(&m).status==GH_TASK_OK);CHECK(gh_dvd_pump(&dvd)==GH_DVD_OK);}
 CHECK(c.returned&&c.status==GH_SOUND_SCENE_OK&&scene.ready&&!scene.loading.pointer);
 CHECK(scene.seh.bytes&&scene.sample_budget==0xc8000&&control.effects.group==2&&gh_audio_token_complete(r,scene.bank2));
 for(unsigned i=0;i<2;i++)CHECK(control.effects.pending[i].type==1&&control.effects.pending[i].left==45&&control.effects.pending[i].right==45);
 /* Failed replacement preserves both the room and the generation.
  * A raw replacement deliberately has no scene identity. */
 CHECK(gh_audio_room_source(r, &live, &current_room) && current_room == 0x203);
 {
   size_t size;
   uint8_t *image = read_file(d, "se/r203.ses", &size);
   gh_audio_token failed, next;
   CHECK(gh_audio_commit_room_se(r, 0x100, image, 1, d, &failed) != GH_AUDIO_OK && !failed.owner &&
         gh_audio_token_complete(r, live));
   CHECK(gh_audio_room_source(r, &next, &current_room) && current_room == 0x203 &&
         next.generation == live.generation);
   CHECK(!gh_audio_commit_se(r, 2, image, size, &next) && !gh_audio_token_complete(r, live) &&
         gh_audio_token_complete(r, next) && !gh_audio_room_source(r, &live, &current_room));
   free(image);
 }
 CHECK(gh_task_threads_destroy(t)==GH_THREAD_OK&&gh_heap_destroy(h)==GH_MEM_OK);free(pack);gh_audio_registry_destroy(r);gh_disc_close(d);
 puts("PASS soundscene realR020/DVD/fiber/ownedbank2/defaults and same-owner R100/R102 external AFS reload plus authored R102 TS state");return 0;}
