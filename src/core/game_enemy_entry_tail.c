#include "game_enemy_entry_tail.h"
#include "game_enemy_row2.h"
#include "game_enemy_late_boss.h"
#include "game_enemy_r704.h"
#include <string.h>
static uint32_t word(const uint8_t*p,size_t o){uint32_t v;memcpy(&v,p+o,4);return v;}
static void put(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
static gh_actor_model_status initialize_springs(gh_enemy_entry_tail *s)
{
 gh_enemy_entry *entry=s->entry;
 gh_actor_model *model=&entry->initialize.model.model;
 if(!s->spring_records.pointer){
  if(gh_heap_allocate(entry->b.room_heap,0x1b80,16,&s->spring_records)!=GH_MEM_OK){
   s->frontier=0x30f578;return GH_ACTOR_MODEL_MEMORY;
  }
  /* 27144C initializes six VF0 vectors in each of 44 records. */
  memset(s->spring_records.pointer,0,0x1b80);
  static const unsigned vectors[]={0x00,0x10,0x30,0x40,0x50,0x80};
  for(unsigned i=0;i<44;++i){
   uint8_t *record=(uint8_t *)s->spring_records.pointer+i*0xa0;
   for(unsigned j=0;j<sizeof(vectors)/sizeof(vectors[0]);++j)put(record,vectors[j]+12,0x3f800000);
  }
 }
 if(!s->spring_profile.loaded&&gh_actor_spring_profile_from_elf(&s->spring_profile,
    (uint16_t)word(entry->object.view.bytes,0x564),(uint16_t)(word(entry->object.view.bytes,0x2fc)>>16),entry->b.boot_elf,entry->b.boot_elf_bytes)){
  s->frontier=0x2deaec;return GH_ACTOR_MODEL_UNSUPPORTED;
 }
 uint8_t *config=entry->object.view.bytes+0x17e0;
 memset(config,0,0x74); /* Original pointers are owned by the typed profile. */
 put(config,0,s->spring_profile.count);
 const uint32_t dependency=word(entry->object.view.bytes,0x564);
 const int em52 = dependency == 0x252 || dependency == 0x243;
 const int ghost=dependency>=0x270&&dependency<=0x274;
 put(config,0x38,ghost?2:dependency==0x244?0:(dependency == 0x243                            ? 8
     : em52                                         ? 6
     : (dependency == 0x250 || dependency == 0x251) ? 2
     : dependency == 0x21c                          ? 5
                                                    : 4));
 put(config, 0x3c, em52 ? 0x3ba3d70a : 0x3c75c28f);
 put(config, 0x40, em52 ? 0x3f000000 : 0x3f4ccccd);
 put(config,0x44,1);put(config,0x4c,0x3dcccccd);put(config,0x50,0x3f000000);
 put(config,0x5c,0x100);
 if(ghost){put(config,0x5c,0x500);put(config,0x64,0x3ca3d70a);put(config,0x68,0xbca3d70a);}
put(config,0x70,0x3f860a92);
 if(gh_event_spring_records_001038e0(&s->spring_profile,model,s->spring_records.pointer,
     0x1b80,entry->b.policy,&s->frontier))return GH_ACTOR_MODEL_UNSUPPORTED;
 s->springs_ready=1;
 return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_enemy_entry_tail_abort(gh_enemy_entry_tail *s)
{
 if(!s)return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->spring_records.pointer)return GH_ACTOR_MODEL_OK;
 if(gh_heap_release(s->entry->b.room_heap,s->spring_records)!=GH_MEM_OK)return GH_ACTOR_MODEL_BUSY;
 s->spring_records=(gh_r207_allocation){0};s->springs_ready=0;
 return GH_ACTOR_MODEL_OK;
}

/* Original2DF950: native256 and eventEL26 share these four head
 * spheres, while their eight spring-bone/weight profiles remain distinct. */
static const gh_cloth_sphere native_256_spheres[]={
 {0,4,4,1,.05f,0,{0,.12f,.08f,1},{0,.12f,.08f,1}},
 {0,4,4,1,.06f,0,{0,.08f,.08f,1},{0,.08f,.08f,1}},
 {0,4,4,1,.055f,0,{0,.03f,.08f,1},{0,.03f,.08f,1}},
 {0,4,4,1,.08f,0,{0,.06f,.04f,1},{0,.06f,.04f,1}}
};
#include "game_enemy_mixed_springs.inc"

gh_cloth_status gh_enemy_spring_frame_002714e8(gh_enemy_entry_tail *tail,gh_cloth_frame *frame,
 const gh_cloth_step_bindings *bindings,gh_player_shared_vector *pivot,uint32_t *frontier)
{
 if(!frontier)return GH_CLOTH_ARGUMENT;*frontier=0x2714e8;
 gh_enemy_entry *entry=tail?tail->entry:NULL;gh_actor_model *model=entry?&entry->initialize.model.model:NULL;
 if(!entry||!model||!model->work||model->root.bytes!=entry->object.view.bytes||model->root.size<0x1864||
    !gh_enemy_entry_model_has_registered_resource(model))return GH_CLOTH_UNSUPPORTED;
 uint8_t *p=model->root.bytes;const uint32_t dependency=word(p,0x564);int needed=0;
 if(gh_actor_spring_allocation_00271410(dependency,entry->b.boot_elf,entry->b.boot_elf_bytes,&needed))return GH_CLOTH_UNSUPPORTED;
 if(word(p,0x1860))return GH_CLOTH_UNSUPPORTED; /* host pointer has a typed owner */
 if(!needed){
  if(entry->object.view.initial_memory!=GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO||tail->spring_records.pointer||tail->springs_ready)return GH_CLOTH_UNSUPPORTED;
  *frontier=0;return GH_CLOTH_OK;
 }
 if(!frame||!bindings||!pivot||!tail->spring_records.pointer||!tail->springs_ready)return GH_CLOTH_UNSUPPORTED;
 size_t allocation_bytes=0;if(gh_heap_allocation_bytes(entry->b.room_heap,tail->spring_records,&allocation_bytes)||allocation_bytes<0x1b80)return GH_CLOTH_UNSUPPORTED;
 const gh_event_spring_profile *profile=&tail->spring_profile;gh_event_spring_profile expected={0};
 if(gh_actor_spring_profile_from_elf(&expected,(uint16_t)dependency,(uint16_t)(word(p,0x2fc)>>16),entry->b.boot_elf,entry->b.boot_elf_bytes)||
    memcmp(profile,&expected,sizeof(expected)))return GH_CLOTH_UNSUPPORTED;
 static const gh_cloth_sphere spheres[]={
  {0,18,18,1,.11f,0,{0,0,0,1},{0,0,0,1}},
  {0,18,19,.33f,.11f,0,{0,0,0,1},{0,0,0,1}},
  {0,18,19,.66f,.11f,0,{0,0,0,1},{0,0,0,1}},
  {0,19,19,1,.11f,0,{0,0,0,1},{0,0,0,1}}
 };
 /* Actual2DFDF4..2DFE8C, the two61ABB0 collision records. */
 static const gh_cloth_sphere ghost_spheres[] = {{0, 3, 2, .7f, .13f, 0, {0, 0, 0, 1}, {0, 0, 0, 1}},
                                                 {0, 2, 2, .33f, .15f, 0, {0, 0, 0, 1}, {0, 0, 0, 1}}};
 static const gh_cloth_sphere r203_spheres[]={
  {0,3,2,.5f,.15f,0,{0,0,0,1},{0,0,0,1}},
  {0,2,2,1,.15f,0,{0,0,0,1},{0,0,0,1}},
  {0,1,1,1,.15f,0,{0,0,0,1},{0,0,0,1}},
  {0,18,18,1,.15f,0,{0,0,0,1},{0,0,0,1}},
  {0,22,22,1,.15f,0,{0,0,0,1},{0,0,0,1}}
 };
 /* 2E0174..2E0440, eight body spheres for the 10-point EM43 spring set. */
 static const gh_cloth_sphere em43_spheres[] = {
     {0, 4, 4, 1, .10f, 0, {0, .10f, .10f, 1}, {0, .01f, .01f, 1}},
     {0, 3, 3, 1, .10f, 0, {0, .10f, .04f, 1}, {0, .10f, .04f, 1}},
     {0, 3, 3, 1, .10f, 0, {0, 0, .01f, 1}, {0, 0, .01f, 1}},
     {0, 2, 2, 1, .19f, 0, {0, .03f, .02f, 1}, {0, .03f, .02f, 1}},
     {0, 5, 5, 1, .18f, 0, {0, -.01f, .01f, 1}, {0, -.01f, .01f, 1}},
     {0, 11, 11, 1, .18f, 0, {0, -.01f, .01f, 1}, {0, -.01f, .01f, 1}},
     {0, 6, 6, 1, .13f, 0, {0, -.03f, .03f, 1}, {0, -.03f, .03f, 1}},
     {0, 12, 12, 1, .13f, 0, {0, -.03f, .03f, 1}, {0, -.03f, .03f, 1}}};
 const gh_cloth_sphere *body=NULL;unsigned count=0;
 if (dependency >= 0x270 && dependency <= 0x274 && !frame->prefix.stage) {
   const gh_cloth_status status =
       rotate_mixed_spring_bias(p, p + 0x17e0, bindings->matrix_policy, frontier);
   if (status)
     return status;
 }
 switch(profile->original_scratch){
  case 0:if(dependency!=0x244)return GH_CLOTH_UNSUPPORTED;body=NULL;count=0;break;
  case 0x61abb0:body=ghost_spheres;count=2;break;
  case 0x61a9a0:body=gh_cloth_250_spheres;count=2;break;
  case 0x61aa00:body=spheres;count=4;break;
  case 0x61aac0:body=r203_spheres;count=5;break;
  case 0x61ac10:case 0x61acd0:body=native_256_spheres;count=4;break;
  case 0x61ad90:body=em43_spheres;count=8;break;
  case 0x61b030:body=gh_cloth_252_spheres;count=6;break;
  default:return GH_CLOTH_UNSUPPORTED;
 }
 if(word(p,0x17e0)!=profile->count||word(p,0x1818)!=count){*frontier=0x2df860;return GH_CLOTH_UNSUPPORTED;}
 const gh_cloth_operands operands={.model=model,.parent=model,.config=p+0x17e0,.records=tail->spring_records.pointer,
  .indices=profile->indices,.coefficients={profile->coefficients[0],profile->coefficients[1],profile->coefficients[2]},
  .spheres=body,.sphere_count=count,.count=profile->count,.tables=(1u<<0)|(1u<<5)|(1u<<6)|(1u<<7)|(1u<<8)|(1u<<9)};
 return gh_cloth_frame_00104010(frame,&operands,bindings,pivot,frontier);
}

static gh_actor_model_status continue_entry(gh_enemy_entry_tail*s,gh_enemy_entry*e,gh_game_cockpit*c,int devil){
 if(!s||!e||e->stage!=8||!e->published||e->initialize.stage!=3||!e->initialize.model.model.ready||!e->b.init)return GH_ACTOR_MODEL_ARGUMENT;
 if(s->stage&&s->entry!=e)return GH_ACTOR_MODEL_BUSY;
 const int r103=gh_enemy204_is_r103_entry(&e->request,e->b.work->room);
 const int r104=gh_enemy203_is_boss_entry(&e->request,e->b.work->room);
 const int r302=gh_enemy252_is_r302_entry(&e->request,e->b.work->room);
 const int r200=gh_enemy_is_cem00_placement(&e->request,e->b.work->room)||gh_enemy_em1f_clone_request(&e->request,e->b.work->room)||
    (gh_enemy203_is_r202_entry(&e->request,e->b.work->room)&&e->request.entry_number);
 if(!devil&&!r103&&!r104&&!r200&&(e->request.object_kind!=0x202||(e->request.dependency_kind!=0x20a&&!gh_enemy202_is_room_supported_profile(&e->request,e->b.work->room)))){s->frontier=0x2022d0;return GH_ACTOR_MODEL_UNSUPPORTED;}
 if(!s->stage){s->entry=e;s->stage=1;}
 uint8_t*p=e->object.view.bytes;
 if(devil||gh_enemy_em1f_clone_request(&e->request,e->b.work->room)){
  if(!e->initialize.entry_parent||
     (!devil&&gh_enemy_em1f_clone_parent(e)!=e->initialize.entry_parent))return GH_ACTOR_MODEL_ARGUMENT;
  if(s->base.entry_parent&&s->base.entry_parent!=e->initialize.entry_parent)return GH_ACTOR_MODEL_BUSY;
  /* Typed native counterpart of original SW parent,+628. Guest bytes contain
   * opaque32-bit tokens, never a truncated64-bit host pointer. */
  s->base.entry_parent=e->initialize.entry_parent;
 }
 if(s->stage==1){int original=0;gh_actor_model_status status=gh_enemy_base_initialize_0028ebf0(&s->base,&e->object.view,&e->request,e->argument,c,&e->b.init->random,&original);if(status){s->frontier=s->base.frontier;return status;}if(original!=1)return GH_ACTOR_MODEL_ARGUMENT;s->stage=2;}
 if(s->stage==2){/* Actual150128(self,4), notplayer's twoextraflagwrites. */p[0x140]=4;
  /* 2080A0/20811C/20818C register the embedded DAT in 5864E0 (room). */
  if(r200&&(e->request.dependency_kind==0x208||e->request.dependency_kind==0x21e)){
   const uint32_t runtime=word(p,0x564);
   const size_t directory=runtime==0x208?0x1e64:runtime==0x22f?0x1514:0x1510;
   const unsigned kind=runtime==0x208?0x367:runtime==0x22f?0x370:0x36c;
   gh_bundle_entry member;
   if(gh_enemy_resource_directory_entry(&e->resource,directory,"DAT",&member)){
    s->frontier=0x2080a0;return GH_ACTOR_MODEL_BOUNDS;
   }
   int added=0;
   if(gh_game_objects_add_pinned_001fece0(e->b.room_objects,kind,member.bytes,member.size,&added)||
      (added&&gh_game_objects_set_file_extent(e->b.room_objects,kind,member.bytes,member.size))){
    s->frontier=0x1fece0;return GH_ACTOR_MODEL_UNSUPPORTED;
   }
  }
  /* 42FD24/42FD28 share 2080B8..208104. Both MD0s publish these
   * three identical projectiles from their own DAT before first Move. */
  const gh_late_boss *native = gh_late_boss_placement(&e->request, e->b.work->room);
  const int em75 = native && native->dependency == 0x275 && e->b.work->room == 0x401 && !native->stamp &&
                   e->request.object_kind == 0x275;
  if (native && (em75 || native->dependency == 0x276) && word(p, 0x564) == native->dependency) {
    static const unsigned kinds[3] = {0x36a, 0x36b, 0x373}, dirs[3] = {0x2260, 0x2264, 0x2268},
                          sizes[3] = {8448, 51712, 56320};
    static const uint64_t hashes[3] = {UINT64_C(0xb8b543951d93d8be), UINT64_C(0x7b8dbd885e0dfdd3),
                                       UINT64_C(0x58f2b0b2b03a3885)};
    if (e->resource.kind != native->dependency || e->resource.file_extent != (em75 ? 2764480u : 5777856u) ||
        !e->resource.source.owner ||
        gh_game_objects_validate_source(e->resource.source.owner, &e->resource.source, e->resource.bytes,
                                        e->resource.file_extent)) {
      s->frontier = 0x2080b8;
      return GH_ACTOR_MODEL_UNSUPPORTED;
    }
    gh_bundle_entry members[3];
    for (unsigned i = 0; i < 3; i++) {
      if (gh_enemy_resource_directory_entry(&e->resource, dirs[i], "DAT", members + i) ||
          members[i].size != sizes[i]) {
        s->frontier = 0x2080b8;
        return GH_ACTOR_MODEL_BOUNDS;
      }
      uint64_t hash = UINT64_C(14695981039346656037);
      for (size_t j = 0; j < members[i].size; j++)
        hash = (hash ^ members[i].bytes[j]) * UINT64_C(1099511628211);
      if (hash != hashes[i]) {
        s->frontier = 0x2080b8;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
      gh_object_view prior = {0};
      const gh_object_status found = gh_game_objects_find(e->b.room_objects, kinds[i], &prior);
      if (found != GH_OBJECT_MISSING &&
          (found || prior.bytes != members[i].bytes || prior.size != members[i].size ||
           (prior.file_extent_known && prior.file_extent != members[i].size))) {
        s->frontier = 0x1fece0;
        return GH_ACTOR_MODEL_BUSY;
      }
    }
    for (unsigned i = 0; i < 3; i++) {
      gh_object_view prior = {0};
      const gh_object_status found = gh_game_objects_find(e->b.room_objects, kinds[i], &prior);
      if (found == GH_OBJECT_MISSING) {
        int added = 0;
        if (gh_game_objects_add_pinned_001fece0(e->b.room_objects, kinds[i], members[i].bytes,
                                                members[i].size, &added) ||
            !added) {
          s->frontier = 0x1fece0;
          return GH_ACTOR_MODEL_UNSUPPORTED;
        }
      } else if (found) {
        s->frontier = 0x1fece0;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
      if (gh_game_objects_set_file_extent(e->b.room_objects, kinds[i], members[i].bytes, members[i].size)) {
        s->frontier = 0x1fece0;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
    }
  }
  /*20814C pins both real EM13 companions in the room manager. */
  if (e->b.work->room == 0x506 && e->request.dependency_kind == 0x213 &&
      gh_enemy_mixed_matches_runtime(&e->request, 0x506, word(p, 0x564))) {
    static const unsigned kinds[] = {0x36f, 0x37a}, directory[] = {0x2f08, 0x2f0c},
                          sizes[] = {41664, 61952};
    static const uint64_t hashes[] = {UINT64_C(0x005cdc1665189abd), UINT64_C(0x8bd43d5fee4b1978)};
    if (e->resource.file_extent != 4078464) {
      s->frontier = 0x20814c;
      return GH_ACTOR_MODEL_UNSUPPORTED;
    }
    gh_bundle_entry members[2];
    for (unsigned i = 0; i < 2; i++) {
      if (gh_enemy_resource_directory_entry(&e->resource, directory[i], "DAT", members + i) ||
          members[i].size != sizes[i]) {
        s->frontier = 0x20814c;
        return GH_ACTOR_MODEL_BOUNDS;
      }
      uint64_t h = UINT64_C(14695981039346656037);
      for (size_t j = 0; j < members[i].size; j++)
        h = (h ^ members[i].bytes[j]) * UINT64_C(1099511628211);
      if (h != hashes[i]) {
        s->frontier = 0x20814c;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
      gh_object_view old = {0};
      gh_object_status found = gh_game_objects_find(e->b.room_objects, kinds[i], &old);
      if (found != GH_OBJECT_MISSING &&
          (found || old.bytes != members[i].bytes || old.size != members[i].size ||
           (old.file_extent_known && old.file_extent != members[i].size))) {
        s->frontier = 0x1fece0;
        return GH_ACTOR_MODEL_BUSY;
      }
    }
    for (unsigned i = 0; i < 2; i++) {
      gh_object_view old = {0};
      gh_object_status found = gh_game_objects_find(e->b.room_objects, kinds[i], &old);
      if (found == GH_OBJECT_MISSING) {
        int added = 0;
        if (gh_game_objects_add_pinned_001fece0(e->b.room_objects, kinds[i], members[i].bytes,
                                                members[i].size, &added) ||
            !added) {
          s->frontier = 0x1fece0;
          return GH_ACTOR_MODEL_UNSUPPORTED;
        }
      } else if (found) {
        s->frontier = 0x1fece0;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
      if (gh_game_objects_set_file_extent(e->b.room_objects, kinds[i], members[i].bytes, members[i].size)) {
        s->frontier = 0x1fece0;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
    }
  }
#include "game_enemy_r704_companions.inc"
  s->original_counter=word(e->b.init->enemies,0x55c);put(e->b.init->enemies,0x55c,s->original_counter+UINT32_C(1));put(p,0x17d0,s->original_counter);
  /* 200/202/203 keep the spawn-counter scale from 42CCE0. 20A and 20F overwrite it. */
  static const uint32_t scales[]={0x3f851eb8,0x3f88f5c3,0x3f87ae14,0x3f8ccccd,
      0x3f8a3d71,0x3f8ccccd,0x3f866666,0x3f8b851f};
  /* 42CD00 entries for 227/228/229 all select original 202A78. */
  const uint32_t runtime_dependency=word(p,0x564);
  uint32_t scale=devil||(runtime_dependency>=0x227&&runtime_dependency<=0x229)?0x3f99999a:
      (e->request.dependency_kind==0x20a||e->request.dependency_kind==0x20f)?
       0x3f800000:scales[s->original_counter&7];
  if(r103)scale=e->request.entry_number<2?0x3f8ccccd:0x3f800000;
  if(r104)scale=0x3f99999a;
  if(r200&&(runtime_dependency==0x20c||runtime_dependency==0x205||runtime_dependency==0x206||runtime_dependency==0x208||runtime_dependency==0x20b))
   scale=0x3f800000; /* 2029CC */
  if(r200&&runtime_dependency==0x21c)scale=((const uint8_t *)e->b.work)[0x5b1]==8?0x3f933333:0x3f828f5c; /* 202A14 */
  if(gh_enemy_stage3_is_cem00_entry(&e->request,e->b.work->room)||
     gh_enemy278_is_r303_entry(&e->request,e->b.work->room)){
   /* 42CD00 indexes from204, as202918 explicitly subtracts. */
   if(runtime_dependency==0x205||runtime_dependency==0x245)scale=0x3f800000;
   else if(runtime_dependency==0x22b)scale=0x3f99999a;
   else if(runtime_dependency==0x22f)scale=0x3f933333;
   else if(runtime_dependency==0x278)scale=0x3f99999a; /* 42CD00 ->202AEC */
  }
  if(gh_enemy_stage4_is_cem00_entry(&e->request,e->b.work->room)){
   if(runtime_dependency==0x24a)scale=0x3f99999a; /* 202AB0 */
   else if(runtime_dependency==0x249||runtime_dependency==0x24e)scale=0x3f933333; /* 202AC4 */
   else if(runtime_dependency==0x22c||runtime_dependency==0x22e)scale=0x3f933333; /* 202A9C */
  }
  if(gh_enemy_stage5_is_cem00_entry(&e->request,e->b.work->room)){
   if(runtime_dependency==0x246)scale=0x3f99999a; /*202B10.*/
   else if(runtime_dependency==0x22d)scale=0x3f933333; /*202A9C.*/
   else if(runtime_dependency==0x22a||runtime_dependency==0x24b)scale=0x3f99999a; /* 202A78 */
   else if(runtime_dependency==0x245||runtime_dependency==0x20a)scale=0x3f800000; /* 2029CC */
  }
  if(runtime_dependency==0x243)scale=0x3f99999a; /*202A78.*/
  if(gh_enemy_stage6_is_cem00_entry(&e->request,e->b.work->room)){
   if(runtime_dependency==0x22c)scale=0x3f933333; /*202A9C.*/
   else if(runtime_dependency==0x209)scale=0x3f800000; /*2029CC.*/
   else if(runtime_dependency==0x210)scale=0x3fa00000; /*202A04.*/
   else if(runtime_dependency==0x225||runtime_dependency==0x24d)scale=0x3f99999a; /*202AD8.*/
   else if(runtime_dependency==0x204)scale=0x3f99999a; /*202A78.*/
  }
  if (gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room)) {
    if (runtime_dependency == 0x224 || runtime_dependency == 0x209 || runtime_dependency == 0x20d)
      scale = 0x3f800000; /*42CD80/2029CC.*/
    else if (runtime_dependency == 0x225 || runtime_dependency == 0x24d || runtime_dependency == 0x22a)
      scale = 0x3f99999a; /*42CD84/202AD8 and42CD98/202A78.*/
    else if(runtime_dependency==0x226)scale=0x3fa00000; /*42CD88/202A04.*/
  }
  if(gh_enemy_stage8_is_cem00_entry(&e->request,e->b.work->room)&&
     (runtime_dependency==0x23a||runtime_dependency==0x204||runtime_dependency==0x22b||
      runtime_dependency==0x225||runtime_dependency==0x24d))scale=0x3f99999a; /*42CD00.*/
  if (gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room)) {
    if (runtime_dependency == 0x218)
      scale = 0x3f99999a; /*42CD00[218-204] ->202B10.*/
    else if (runtime_dependency == 0x213 || runtime_dependency == 0x217)
      scale = 0x3f8ccccd;
    else if (runtime_dependency == 0x22e)
      scale = 0x3f933333;
    else if (runtime_dependency == 0x244)
      scale = 0x3f99999a;
    else if (runtime_dependency == 0x20c || runtime_dependency == 0x20d || runtime_dependency == 0x20e || runtime_dependency == 0x207 ||
             runtime_dependency == 0x211 || (runtime_dependency >= 0x270 && runtime_dependency <= 0x274))
      scale = 0x3f800000;
  }
  if(gh_enemy225_is_r604_entry(&e->request,e->b.work->room))scale=0x3f99999a; /*42CD00[204]->202A78.*/
  const gh_late_boss *late=gh_late_boss_placement(&e->request,e->b.work->room);
  if(late)scale=late->scale;
  if (gh_enemy252_is_r302_reinforcement(&e->request, e->b.work->room)) {
    /*42CD00[22B-204] ->202A78, [22F-204] ->202A9C. The
    * real DF1 texture exchange has already published the live dependency.*/
    if ((e->request.entry_number == 1 && runtime_dependency != 0x22b) ||
        (e->request.entry_number == 2 && runtime_dependency != 0x22f)) {
      s->frontier = 0x2082c0;
      e->frontier = s->frontier;
      return GH_ACTOR_MODEL_UNSUPPORTED;
    }
    scale = runtime_dependency == 0x22b ? 0x3f99999au : 0x3f933333u;
  }
  if(r302)scale=0x3f8ccccd; /* Original202B5C. */
  put(p,0x110,scale);put(p,0x118,scale);put(p,0x114,scale);s->stage=3;
 }
 /* 271410 dispatches by live dependency, including EM50 inside EM60. */
 int spring_allocation=r104||r302||(r103&&e->request.entry_number<2)||
    (r200&&(e->b.work->room==0x203||e->b.work->room==0x403)&&e->request.object_kind==0x206&&e->request.dependency_kind==0x21c);
 if((gh_enemy_mixed_is_cem00_entry(&e->request,e->b.work->room)||word(p,0x564)==0x243||gh_late_boss_placement(&e->request,e->b.work->room))&&
    gh_actor_spring_allocation_00271410(word(p,0x564),e->b.boot_elf,e->b.boot_elf_bytes,&spring_allocation)){
  s->frontier=0x271410;e->frontier=s->frontier;return GH_ACTOR_MODEL_UNSUPPORTED;
 }
 if(spring_allocation&&!s->springs_ready){
  const gh_actor_model_status status=initialize_springs(s);
  if(status){e->frontier=s->frontier;return status;}
 }
 s->frontier=0x202b88;e->frontier=s->frontier;return GH_ACTOR_MODEL_UNSUPPORTED;
}

gh_actor_model_status gh_enemy_entry_continue_002022d0(gh_enemy_entry_tail *s,
 gh_enemy_entry *e,gh_game_cockpit *cockpit)
{return continue_entry(s,e,cockpit,0);}

gh_actor_model_status gh_enemy_devil_continue_002022d0(gh_enemy_entry_tail *s,
 gh_enemy_devil_entry *devil,gh_game_cockpit *cockpit)
{
 if(!devil||!devil->parent||!devil->entry.b.work||
    !gh_enemy220_transform_request(&devil->entry.request,devil->entry.b.work->room))return GH_ACTOR_MODEL_ARGUMENT;
 const gh_title_player_view *parent=gh_enemy_devil_entry_parent_view(devil);
 if(!parent||devil->entry.initialize.entry_parent!=parent)return GH_ACTOR_MODEL_BUSY;
 return continue_entry(s,&devil->entry,cockpit,1);
}
