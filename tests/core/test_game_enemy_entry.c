#include "game_enemy_entry.h"
#include "game_enemy_factory.h"
#include "disc.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_step.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
#include "transform_factory_fixture.h"
static uint8_t *borrowed_proof(gh_disc *disc,gh_enemy_entry_bindings *b,int long_grab)
{
 const int dead_long=long_grab==14;
 const int appearance5=long_grab>=11;
 const int escape=long_grab==7,paired=long_grab==8,boss=long_grab==9||long_grab==10;
 if(appearance5)long_grab=dead_long?5:1+2*(long_grab-11);
 const uint32_t saved_room=b->work->room;if(paired)b->work->room=0x102;else if(boss)b->work->room=0x103;
 size_t bytes,pl_bytes;uint8_t *data=load(disc,boss?"em/em04.dat":long_grab?"em/em02.dat":"em/em00.dat",&bytes),*pl=load(disc,"pl/pl00.dat",&pl_bytes);
 gh_stage_slots slots={0};gh_game_objects *objects;gh_enemy_entry_bindings owned=*b;
 C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,b->room_heap));owned.room_objects=objects;b=&owned;
 gh_game_effects *effects=NULL;uint8_t *esp=NULL,*emit=NULL,*core=NULL,*effect_room=NULL;
 if(boss){
  size_t core_bytes,room_bytes;core=load(disc,"etc/core.dat",&core_bytes);
  effect_room=load(disc,"st1/r103.dat",&room_bytes);gh_bundle room;
  C(!gh_bundle_open(effect_room,room_bytes,&room));
  effects=calloc(1,sizeof(*effects));esp=calloc(1,0x100180);emit=calloc(1,0x26060);
  C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,&room));
  owned.effects=effects;
 }
 int added;C(!gh_game_objects_add_pinned_001fece0(b->room_objects,boss?0x204:0x202,data,bytes,&added)&&added);
 C(!gh_game_objects_set_file_extent(b->room_objects,boss?0x204:0x202,data,bytes));
 const unsigned row=dead_long?0x810:boss?(long_grab==9?0x1bb0:0x1bb8):paired?0xc90:escape?0x538:long_grab>=5?0x800:long_grab>=3?0x7f8:long_grab?0x808:0x520,index=dead_long?0:boss?1:paired?0:escape?2:long_grab==6?2:long_grab>=4?1:long_grab?0:3,program=dead_long?0xd6:boss?0xce:paired?0xcd:escape?0x29:long_grab==6?0x46:long_grab>=5?0x29:long_grab==4?0xce:long_grab>=3?0x0a:long_grab?0xcf:0xd0;
 gh_enemy_request request={.object_kind=boss?0x204:0x202,.dependency_kind=boss?0x215:paired?0x20a:long_grab&&!escape?0x203:0x200,.entry_number=appearance5?11:boss?1:paired?2:long_grab&&!escape?19:20,.appearance=appearance5?5:boss?15:paired?5:0,.flags=boss?0x14000000:0x04000000};
 gh_enemy_entry source={0};int original;gh_actor_model_status created=gh_enemy_entry_002905d0(&source,b,&request,0,0,&original);fprintf(stderr,"BORROW_FACTORY status%u frontier%08X published%u\n",created,source.frontier,source.published);C((created==GH_ACTOR_MODEL_OK||created==GH_ACTOR_MODEL_UNSUPPORTED)&&source.published);
 gh_actor_model *owner=&source.initialize.model.model;C(gh_enemy_entry_model_is_registered(owner));
 if(appearance5)memcpy(source.object.view.bytes+0x16c4,&(uint32_t){1},4);
 gh_bundle bundle;gh_bundle_entry md;C(!gh_bundle_open(pl,pl_bytes,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md));
 uint8_t raw[GH_TITLE_PLAYER_BYTES];gh_title_player_view view;C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&view));
 memcpy(raw+0x2f4,&(uint32_t){dead_long?0x00050b01:boss?(long_grab==9?0x01010f01:0x00010f01):paired?0x00050801:escape?0x00013900:long_grab>=5?0x00070b01:long_grab>=3?0x00030b01:long_grab?0x00010b01:0x00010a01},4);memcpy(raw+0x2fe,&(uint16_t){0x100},2);
 gh_actor_model player={.root=view,.work=b->work,.script={.bytes=md.bytes,.size=md.size},.bound=1,.parts_ready=1};player.native_identity=&player;
 gh_actor_motion motion={.b={.model=&player,.resource=source.resource.bytes,.resource_bytes=source.resource.size,.work=b->work,
   .borrowed_resource_owner=owner,.borrowed_resource_entry=&source,.borrowed_resource_pools=b->pools,.borrowed_resource_handle=source.handle},.bound=1,.complete=1,.sequence_valid=1,
   .sequence_offset=*(const uint32_t*)(data+row+4),.sequence_stage=1,.sequence_pending=4,.sequence_index=index};
 motion.blend_frames=long_grab>=5&&!escape&&!boss?3:0;player.motion_owner=&motion;
 C(!gh_motion_open_mtb3(data,source.resource.size,*(const uint32_t*)(data+row),&motion.motion));
 const uint8_t *seq=data+motion.sequence_offset;C(!memcmp(seq,"SEQ\0",4));
 const unsigned count=seq[14]|(unsigned)seq[15]<<8,table=seq[12]|(unsigned)seq[13]<<8;C(count>index);
 const uint8_t *record=seq+table+index*12;C((record[2]|(unsigned)record[3]<<8)==program);
 motion.pending_sound=(gh_motion_sound_request){.model=&player,.actor=&player.root,.bank=0,.program=(int16_t)program,
   .sequence_owner=&motion,.sequence_record_index=index};
 memcpy(motion.pending_sound.sequence_record,record,12);motion.sequence_source_flags=record[6];
 gh_sequence_sound_proof proof;const gh_game_mt before=b->init->random;
 for(unsigned i=0;i<3;i++)C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof)&&proof.source_program==program);
 C(!memcmp(&before,&b->init->random,sizeof(before)));
 if(dead_long){
  memcpy(raw+0x54a,&(uint16_t){1},2);C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));memset(raw+0x54a,0,2);
  motion.blend_frames=0;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.blend_frames=3;
 }
 if(long_grab&&!escape&&!paired&&!boss){
  const size_t saved=motion.sequence_offset;motion.sequence_offset=*(const uint32_t*)(data+(long_grab>=3?0x80c:0x7fc));
  C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.sequence_offset=saved;
  motion.pending_sound.sequence_record[2]++;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.pending_sound.sequence_record[2]--;
  raw[0x2f6]=long_grab>=3?1:3;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));raw[0x2f6]=dead_long?5:long_grab>=5?7:long_grab>=3?3:1;
  gh_motion_sound_request copied=motion.pending_sound;C(!gh_actor_motion_sequence_sound_proof(&copied,&proof));
  motion.pending_sound.sequence_record_index++;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.pending_sound.sequence_record_index--;
  const size_t offset=motion.motion.offset;motion.motion.offset++;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.motion.offset=offset;
 }
 if(!long_grab){
  C(gh_actor_motion_bound_short_grab_death(&motion));
  memcpy(raw+0x54a,&(uint16_t){1},2);C(!gh_actor_motion_bound_short_grab_death(&motion));memset(raw+0x54a,0,2);
  motion.motion.offset++;C(!gh_actor_motion_bound_short_grab_death(&motion));motion.motion.offset--;
  motion.b.borrowed_resource_handle++;C(!gh_actor_motion_bound_short_grab_death(&motion));motion.b.borrowed_resource_handle--;
 }
 if(escape||paired||boss){
  const int16_t requested=motion.pending_sound.program;
  motion.pending_sound.program^=1;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.pending_sound.program=requested;
  const size_t extent=source.resource.file_extent;
  source.resource.file_extent=motion.sequence_offset+table+count*12-1;
  C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));source.resource.file_extent=extent;
  const size_t offset=motion.motion.offset;motion.motion.offset++;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.motion.offset=offset;
  raw[0x2f6]=0;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));raw[0x2f6]=paired?5:1;
  motion.pending_sound.sequence_record_index++;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.pending_sound.sequence_record_index--;
  motion.pending_sound.sequence_record[2]++;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.pending_sound.sequence_record[2]--;
 }
 if(paired){
  /*11BAF8 phase3 resumes C88 after the original lethal D6/fade tail. */
  const gh_motion_view saved_motion=motion.motion;const size_t saved_seq=motion.sequence_offset;
  memcpy(raw+0x2f4,&(uint32_t){0x00030801},4);
  C(!gh_motion_open_mtb3(data,source.resource.file_extent,*(const uint32_t*)(data+0xc88),&motion.motion));
  motion.sequence_offset=*(const uint32_t*)(data+0xc8c);
  const gh_game_mt saved_random=b->init->random;
  for(unsigned retry=0;retry<3;retry++)C(gh_actor_motion_bound_paired_grab_death(&motion));
  C(!memcmp(&saved_random,&b->init->random,sizeof(saved_random)));
  raw[0x54a]=1;C(!gh_actor_motion_bound_paired_grab_death(&motion));raw[0x54a]=0;
  motion.blend_frames=0;C(!gh_actor_motion_bound_paired_grab_death(&motion));motion.blend_frames=3;
  motion.sequence_offset++;C(!gh_actor_motion_bound_paired_grab_death(&motion));motion.sequence_offset--;
  motion.b.borrowed_resource_handle++;C(!gh_actor_motion_bound_paired_grab_death(&motion));motion.b.borrowed_resource_handle--;
  const size_t actual_extent=source.resource.file_extent;source.resource.file_extent=0xc8f;
  C(!gh_actor_motion_bound_paired_grab_death(&motion));source.resource.file_extent=actual_extent;
  const gh_model_view actual_script=owner->script;owner->script.bytes++;
  C(!gh_actor_motion_bound_paired_grab_death(&motion));owner->script=actual_script;
  C(gh_actor_motion_bound_paired_grab_death(&motion));
  motion.motion=saved_motion;motion.sequence_offset=saved_seq;memcpy(raw+0x2f4,&(uint32_t){0x00050801},4);
 }
 if(paired){
  C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof)&&!proof.borrowed_grab_impact);
  motion.blend_frames=0;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.blend_frames=3;
  /* C90 steps at frames 19, 21, 32 and 35 normalize PL00's CORE46
   * against the captured surface. A retry keeps the sampled surface. */
  const gh_motion_sound_request original_request=motion.pending_sound;
  uint8_t save[0xaf]={0};
  motion.b.save_binding_known=1;motion.b.save=(gh_core_save_view){save,sizeof(save)};
  C(count==6);
  const unsigned frames[]={19,21,32,35},terrain[]={0,2,3,4,6},cue[]={0x46,0x48,0x55,0x52,0x4c};
  for(unsigned j=2;j<count;j++){
   const uint8_t *step=seq+table+j*12;
   C(step[0]==frames[j-2]&&!step[1]&&step[2]==0x46&&!step[3]);
   motion.pending_sound.sequence_record_index=motion.sequence_index=j;
   memcpy(motion.pending_sound.sequence_record,step,12);
   for(unsigned k=0;k<5;k++){
    motion.pending_sound.sequence_surface=terrain[k];motion.pending_sound.program=(int16_t)cue[k];
    C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof)&&
      proof.record_index==j&&proof.source_program==0x46&&proof.program==(int)cue[k]&&
      proof.surface==terrain[k]&&!proof.borrowed_grab_impact);
    motion.pending_sound.program^=1;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
    for(unsigned costume=4;costume<=5;costume++){
     save[0xae]=(uint8_t)costume;motion.pending_sound.program=0x109;
     C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
     motion.pending_sound.program=(int16_t)cue[k];C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
    }
    save[0xae]=0;
   }
  }
  motion.b.save.size=0xae;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
  motion.b.save=(gh_core_save_view){0};motion.b.save_binding_known=0;
  C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
  motion.pending_sound=original_request;motion.sequence_index=index;
  /* C90 CD cannot inherit C88's independent 11C impact privileges. */
  motion.pending_sound.program=0x11c;
  C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
  motion.pending_sound.program=0xcd;
 }
 if(boss){
  const size_t offset=motion.motion.offset;motion.motion.offset++;
  C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.motion.offset=offset;
  raw[0x2f7]^=1;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));raw[0x2f7]^=1;
  raw[0x2f6]=0;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));raw[0x2f6]=1;
  motion.blend_frames=3;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.blend_frames=0;
  motion.pending_sound.sequence_record[2]++;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.pending_sound.sequence_record[2]--;
  gh_motion_sound_request copy=motion.pending_sound;C(!gh_actor_motion_sequence_sound_proof(&copy,&proof));
 }
 const uint32_t handle=source.handle;
 motion.b.borrowed_resource_pools=NULL;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.b.borrowed_resource_pools=b->pools;
 motion.b.borrowed_resource_handle++;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.b.borrowed_resource_handle=handle;
 motion.b.resource_bytes--;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.b.resource_bytes++;
 motion.b.borrowed_resource_entry=NULL;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.b.borrowed_resource_entry=&source;
 motion.flags=1;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.flags=0;
 motion.b.borrowed_resource_owner=&player;C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));motion.b.borrowed_resource_owner=owner;
 C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
 C(!gh_enemy_entry_abort_prefix(&source));
 motion.b.borrowed_resource_owner=(const gh_actor_model*)(uintptr_t)1; /* no stale owner/resource dereference after unlink */
 const uint8_t *live_resource=motion.b.resource;motion.b.resource=(const uint8_t*)(uintptr_t)1;motion.motion.bytes=motion.b.resource;
 C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));C(!gh_actor_motion_bound_short_grab_death(&motion));motion.b.borrowed_resource_owner=owner;motion.b.resource=live_resource;motion.motion.bytes=live_resource;
 created=gh_enemy_entry_002905d0(&source,b,&request,0,0,&original);C((created==GH_ACTOR_MODEL_OK||created==GH_ACTOR_MODEL_UNSUPPORTED)&&source.published);
 C(source.handle!=handle&&gh_enemy_entry_model_is_registered(owner));
 C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));C(!gh_actor_motion_bound_short_grab_death(&motion));
 /* Reused model address and same resource are insufficient without a NEW bind. */
 motion.b.borrowed_resource_handle=source.handle;C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));
 const uint8_t *resource=source.resource.bytes;source.resource.bytes++;
 C(!gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));source.resource.bytes=resource;
 C(gh_actor_motion_sequence_sound_proof(&motion.pending_sound,&proof));C(!gh_enemy_entry_abort_prefix(&source));
 gh_game_objects_destroy(objects);free(pl);free(effects);free(esp);free(emit);free(core);free(effect_room);/* pinned bytes are now unreferenced */
 b->work->room=saved_room;
 puts(boss?"PASS actual registered EM15 throw rows1BB0/1BB8 CORECE and stale/generation/row/record/phase rejects":paired?"PASS registered R102 EM0A C90 CD source proof, blend3 and no C88 impact privilege":escape?"PASS registered exchanged EM00 escape row538 CORE29 exact record/owner/state and stale registry reject":long_grab?"PASS actual EM03 factory/row808 CF, wrong row/record/phase/command and stale/reused registry reject":"PASS actual EM00 factory/row520 D0 registry lifetime");return data;
}
int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n,m;uint8_t*room=load(d,"st1/r100.dat",&n),*em=load(d,"em/em02.dat",&m);gh_bundle bundle;C(!gh_bundle_open(room,n,&bundle));
 gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects*global,*objects;C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects));C(!gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,em,m,&added)&&added==1);C(!gh_game_objects_set_file_extent(objects,0x202,em,m));
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,7);C(!gh_game_enemy_reset_00290230(init));int foreign;uint32_t frontier;C(!gh_enemy_manager_insert_00290048(init,9,&foreign,-1,&frontier));
 gh_boot_work work={0};work.room=0x100;uint32_t disabledSE=0x20000000;memcpy((uint8_t*)&work+0x5e4,&disabledSE,4);uint8_t saved[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=255;uint32_t fog=0;
 gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={saved,sizeof(saved)},.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_enemy_request request={.object_kind=0x202,.position_xyz={0x3f800000,0x40000000,0x40400000},.dependency_kind=0x20a,.entry_number=3};gh_enemy_entry entry={0};int original=9;
 uint32_t inhibit=0x100000;memcpy((uint8_t*)&work+0x594,&inhibit,4);
 C(!gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)&&!original&&!entry.object.allocation.pointer&&serial==255&&!pools.blocks[0].used_count);
 C(!gh_enemy_entry_abort_prefix(&entry));inhibit=0;memcpy((uint8_t*)&work+0x594,&inhibit,4);

 C(gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.frontier==0x28ebf0&&!original&&entry.published&&entry.stage==8);
 C(serial==0&&entry.object.view.bytes[0x2fc]==255&&entry.object.view.bytes[0x640]==3&&entry.initialize.model.model.ready&&entry.initialize.model.model.part_count==31);
 C(entry.slot==0&&init->enemy_actors[0]==&entry.object&&init->enemy_top==init->enemies+180&&init->enemy_last==init->enemies&&init->enemy_next[9]==0&&init->enemy_prev[0]==9);
 const gh_room_vector*vector;C(!gh_room_registry_view(&pools,0x754c58,&vector)&&vector->count==1);
 uint32_t parts=pools.blocks[0].used_count;C(gh_enemy_entry_002905d0(&entry,&b,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.frontier==0x28ebf0&&serial==0&&pools.blocks[0].used_count==parts);
 gh_enemy_request changed=request;changed.entry_number++;
 C(gh_enemy_entry_002905d0(&entry,&b,&changed,0,0,&original)==GH_ACTOR_MODEL_BUSY&&serial==0);
 init->enemy_actors[0]=&foreign;C(gh_enemy_entry_abort_prefix(&entry)==GH_ACTOR_MODEL_BUSY&&entry.initialize.model.model.ready&&pools.blocks[0].used_count==parts);init->enemy_actors[0]=&entry.object;
 C(!gh_enemy_entry_abort_prefix(&entry)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&vector->count==0&&init->enemy_actors[9]==&foreign&&init->enemy_top==init->enemies+180&&init->enemy_last==init->enemy_top&&init->enemy_next[9]==255);
 check_transform_factory(d,&b);
 uint8_t *em00=borrowed_proof(d,&b,0),*em03=borrowed_proof(d,&b,1),*em03_phase3=borrowed_proof(d,&b,3),*em03_phase3_voice=borrowed_proof(d,&b,4),*em03_release=borrowed_proof(d,&b,5),*em03_step=borrowed_proof(d,&b,6),*em00_escape=borrowed_proof(d,&b,7),*em0a_paired=borrowed_proof(d,&b,8),*em15_throw1=borrowed_proof(d,&b,9),*em15_throw0=borrowed_proof(d,&b,10);
 for(int variant=11;variant<=14;++variant){uint8_t *borrow=borrowed_proof(d,&b,variant);free(borrow);}
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(em00);free(em03);free(em03_phase3);free(em03_phase3_voice);free(em03_release);free(em03_step);free(em00_escape);free(em0a_paired);free(em15_throw1);free(em15_throw0);free(init);
 C(!fesetround(FE_TONEAREST));C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(em);free(room);gh_disc_close(d);puts("PASS actualEntryEm202 realresource/serialwrap/registry/manager/model31/scopedforeign-preservingabort frontier28EBF0");return 0;
}
