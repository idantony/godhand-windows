#include "game_enemy_initialize.h"
#include "game_enemy_row2.h"
#include "game_enemy_late_boss.h"
#include "game_effect_create.h"
#include "game_effect_em6a.h"
#include "game_effect_r406_attack.h"
#include <string.h>
static uint32_t word(const uint8_t*p,size_t o){uint32_t v;memcpy(&v,p+o,4);return v;}
static void put(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
gh_actor_model_status gh_enemy202_initialize_prefix_002022d0(gh_enemy_initialize*s,const gh_title_player_view*root,
 const gh_enemy_request*r,const gh_object_view*resource,gh_boot_work*work,gh_core_save_view save,const uint8_t*scenario,
 const uint8_t*override,gh_room_pools*pools,gh_heap*heap,const void*fog,gh_static_transform_policy policy){
 if(!s||!root||!root->bytes||root->size<GH_EM202_BYTES||!r||!resource||!work||!save.bytes||save.size<GH_CORE_SAVE_BYTES||!scenario)return GH_ACTOR_MODEL_ARGUMENT;
 uint16_t constructed_kind;
 memcpy(&constructed_kind,root->bytes+0x2fe,2);
 const int devil=constructed_kind==0x220&&root->original_vtable214==0x4479c8&&
    gh_enemy220_transform_request(r,work->room);
 const int r103=constructed_kind==0x204&&root->original_vtable214==0x4479c8&&gh_enemy204_is_r103_entry(r,work->room);
 const int r104=constructed_kind==0x203&&root->original_vtable214==0x4479c8&&
    gh_enemy203_is_boss_entry(r,work->room);
 const int r200=constructed_kind==r->object_kind&&root->original_vtable214==0x4479c8&&
    (gh_enemy_is_cem00_placement(r,work->room)||gh_enemy_em1f_clone_request(r,work->room)||(gh_enemy203_is_r202_entry(r,work->room)&&r->entry_number));
 if(!devil&&!r103&&!r104&&!r200&&(r->object_kind!=0x202||(r->dependency_kind!=0x20a&&!gh_enemy202_is_room_supported_profile(r,work->room)))){s->frontier=0x2022d0;return GH_ACTOR_MODEL_UNSUPPORTED;}
 if(s->stage&&(s->root!=root||(s->request.object_kind!=r->object_kind||memcmp(s->request.position_xyz,r->position_xyz,12)||s->request.yaw_bits!=r->yaw_bits||s->request.flags!=r->flags||s->request.dependency_kind!=r->dependency_kind||s->request.dependency_flags!=r->dependency_flags||s->request.appearance!=r->appearance||s->request.entry_number!=r->entry_number)))return GH_ACTOR_MODEL_BUSY;
 uint8_t*p=root->bytes;
 if(!s->stage){s->root=root;s->request=*r;put(p,0x1620,r->object_kind);memcpy(p+0x1630,r->position_xyz,12);
  put(p,0x1640,r->yaw_bits);put(p,0x1644,r->flags);put(p,0x1648,r->dependency_kind);put(p,0x164c,r->dependency_flags);
  p[0x1650]=r->appearance;p[0x1651]=r->entry_number;put(p,0x564,r->dependency_kind);p[0x186b]=(uint8_t)((uint16_t)work->room>>8);s->stage=1;
 }
 if(s->stage==1){if((word(save.bytes,0x14)&0x4000000)||*scenario){if(!override){s->frontier=0x202434;return GH_ACTOR_MODEL_UNSUPPORTED;}p[0x186b]=*override;}
  static const uint16_t zero[]={0x6ec,0x6f0,0x6f8,0x6fc,0x700,0x704,0x708,0x734,0x6f4,0x70c,0x1964,0x196c,0x1970,0x1974,0x740,0x744,0x748,0x74c,0x750};
  for(unsigned i=0;i<sizeof(zero)/sizeof(zero[0]);i++)put(p,zero[i],0);s->stage=2;
 }
 const int r303=gh_enemy278_is_r303_entry(r,work->room);
 const int r302=gh_enemy252_is_r302_entry(r,work->room);
 const int em1a =
     r200 && ((gh_enemy_stage5_is_cem00_entry(r, work->room) && r->dependency_kind == 0x21b) ||
              r->dependency_kind == 0x21a || r->dependency_kind == 0x21e || r->dependency_kind == 0x249 ||
              r->dependency_kind == 0x248 || r->dependency_kind == 0x21d);
 const int stage6 = r200 && (gh_enemy_stage6_is_cem00_entry(r, work->room) ||
                             gh_enemy_stage7_is_cem00_entry(r, work->room) ||
                             gh_enemy_stage8_is_cem00_entry(r, work->room));
 const int em42=r200&&r->dependency_kind==0x242; /* 42CB00 ->2027B4. */
 const int em09=stage6&&r->dependency_kind==0x209;
 const int em1f=r200&&r->dependency_kind==0x21f; /*42CB5C ->202628:61 then77.*/
 const int em25=stage6&&r->dependency_kind==0x225;
 /*42CC1C ->2024CC:24F registers the same64 bank at DAT+1EA8.
  *The two20C actors share this exact resource and retain independent refs. */
 const int em0c =
     r200 && (r->dependency_kind == 0x20c || (work->room == 0x805 && r->dependency_kind == 0x24f &&
                                              gh_enemy_stage8_is_cem00_entry(r, 0x805)));
 /* 42CB00 selects the dependency. EM60's second directory is not
  * used by the R504 EM50, and EM64 registers AA before BC. */
 const gh_late_boss *boss=r200?gh_late_boss_placement(r,work->room):NULL;
 /* R704 EM65: 42CB00[265-208] -> 202594 uses its own 3720 EFF. */
 if (s->stage == 2 && r200 && work->room == 0x704 && r->dependency_kind == 0x265 &&
     r->object_kind == 0x265 && gh_enemy_stage7_is_cem00_entry(r, work->room) && !s->effect_bank.bytes) {
   gh_bundle_entry member;
   if (!s->effects || resource->kind != constructed_kind ||
       gh_enemy_resource_directory_entry(resource, 0x3720, "EFF", &member)) {
     s->frontier = 0x202594;
     return GH_ACTOR_MODEL_BOUNDS;
   }
   const gh_effect_view data = {member.bytes, member.size};
   const gh_effect_status err = gh_game_effects_register_boss_00305758(s->effects, 0x265, 0, data);
   if (err) {
     s->frontier = s->effects->frontier ? s->effects->frontier : 0x305758;
     return err == GH_EFFECT_UNSUPPORTED ? GH_ACTOR_MODEL_UNSUPPORTED : GH_ACTOR_MODEL_BOUNDS;
   }
   s->effect_bank = data;
 }
 if(s->stage==2&&boss&&boss->dependency!=0x26a){
  if(!s->effects){s->frontier=0x305758;return GH_ACTOR_MODEL_UNSUPPORTED;}
  for(unsigned i=0;i<(boss->dependency==0x264||boss->dependency==0x260||boss->dependency==0x279?2u:1u);++i){
   gh_effect_view *dest=i?&s->second_effect_bank:&s->effect_bank;
   if(dest->bytes)continue;
   /* 202750 and 202770 register D0 followed by 9E in EM79's own DAT. */
   const size_t off = boss->dependency == 0x279   ? (i ? 0x3bf8 : 0x1fac)
                      : boss->dependency == 0x260 ? (i ? 0x3030 : 0x18ec)
                      : boss->dependency == 0x250 ? 0x18ec
                      : boss->dependency == 0x256 ? 0x258c
                      : (boss->dependency == 0x275 || boss->dependency == 0x276) ? 0x2270
                      : i                         ? 0x3268
                                                  : 0x24e8;
   gh_bundle_entry member;
   if(resource->kind!=boss->kind||gh_enemy_resource_directory_entry(resource,off,"EFF",&member)){
    s->frontier=boss->dependency==0x279?(i?0x202770:0x202750):boss->dependency==0x250?0x2025c0:boss->dependency==0x256?0x20260c:
        (boss->dependency==0x275||boss->dependency==0x276)?0x202688:i?0x202590:0x202570;
    return GH_ACTOR_MODEL_BOUNDS;
   }
   const gh_effect_view bank={member.bytes,member.size};
   const gh_effect_status error=gh_game_effects_register_boss_00305758(s->effects,boss->dependency,i,bank);
   if(error){s->frontier=s->effects->frontier?s->effects->frontier:0x305758;
    return error==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MODEL_UNSUPPORTED:GH_ACTOR_MODEL_BOUNDS;}
   *dest=bank;
  }
 }
 if(s->stage==2&&(r104||(r103&&r->entry_number<2)||em1a||em25||em09||em42||em0c||(r200&&r->dependency_kind==0x26a))&&!s->effect_bank.bytes){
  /* 2022D0 registers the dependency-specific embedded bundle before the model. */
  const size_t directory=r->dependency_kind==0x26a?0x3d30:em42?0x35c8:em09?0x340c:em0c?0x1ea8:(em1a||em25)?0x10a4:r104?0x18ec:0x1a94;
  if(!s->effects){s->frontier=0x305758;return GH_ACTOR_MODEL_UNSUPPORTED;}
  if(!resource->bytes||resource->kind!=constructed_kind||!resource->file_extent_known||
     resource->file_extent>resource->size||resource->file_extent<directory+4){
   s->frontier=0x2024f8;return GH_ACTOR_MODEL_BOUNDS;
  }
  const uint32_t offset=word(resource->bytes,directory);
  if(offset<directory+4||offset>=resource->file_extent){s->frontier=0x2024f8;return GH_ACTOR_MODEL_BOUNDS;}
  gh_effect_view bank={resource->bytes+offset,resource->file_extent-offset};
  if (r->object_kind == 0x20b || r->object_kind == 0x20a || r->object_kind == 0x210 ||
      r->object_kind == 0x20d || r->object_kind == 0x225 || r->object_kind == 0x242 || em42 || em09 ||
      em25 || (em0c&&r->object_kind==0x24f&&work->room==0x805) ||
      gh_enemy_stage5_is_cem00_entry(r,work->room)||gh_enemy_mixed_is_cem00_entry(r,work->room)) {
    gh_bundle_entry member;
    if (gh_enemy_resource_directory_entry(resource, directory, "EFF", &member)) {
      s->frontier = 0x2027a0;
      return GH_ACTOR_MODEL_BOUNDS;
    }
    bank = (gh_effect_view){member.bytes, member.size};
  }
  const gh_effect_status error=r->dependency_kind==0x26a?gh_game_effects_register_26a_00305758(s->effects,bank):
      em42?gh_game_effects_register_em42_00305758(s->effects,bank):
      em09?gh_game_effects_register_em09_00305758(s->effects,bank):
      em0c?gh_game_effects_register_20c_00305758(s->effects,bank):
      (em1a||em25)?gh_game_effects_register_21a_00305758(s->effects,bank):
      r104?gh_game_effects_register_250_00305758(s->effects,bank):
      gh_game_effects_register_204_00305758(s->effects,bank);
  if(error){
   s->frontier=s->effects->frontier?s->effects->frontier:0x305758;
   return error==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MODEL_UNSUPPORTED:GH_ACTOR_MODEL_BOUNDS;
  }
  s->effect_bank = bank;
 }
 /* Original202628 first registers61@340C, then77@3504. Partial retries
  * retain the first real bank; no replacement by EM09 or72 data. */
 if (s->stage == 2 && em1f) {
   if (!s->effects) {
     s->frontier = 0x305758;
     return GH_ACTOR_MODEL_UNSUPPORTED;
   }
   for (unsigned i = 0; i < 2; i++) {
     gh_effect_view *view = i ? &s->second_effect_bank : &s->effect_bank;
     if (view->bytes)
       continue;
     gh_bundle_entry member;
     if (resource->kind != constructed_kind ||
         gh_enemy_resource_directory_entry(resource, i ? 0x3504 : 0x340c, "EFF", &member)) {
       s->frontier = i ? 0x202658 : 0x202638;
       return GH_ACTOR_MODEL_BOUNDS;
     }
     const gh_effect_view bank = {member.bytes, member.size};
     const gh_effect_status status = gh_game_effects_register_em1f_00305758(s->effects, i, bank);
     if (status) {
       s->frontier = s->effects->frontier ? s->effects->frontier : 0x305758;
       return GH_ACTOR_MODEL_UNSUPPORTED;
     }
     *view = bank;
   }
 }
 /* 42CBFC -> 202720. EM14's fourth model takes its own 9F bank. */
 if (s->stage == 2 && r200 && r->dependency_kind == 0x247 && work->room == 0x608 &&
     gh_enemy_stage6_is_cem00_entry(r, work->room) && !s->effect_bank.bytes) {
   gh_bundle_entry member;
   if (!s->effects || resource->kind != constructed_kind ||
       gh_enemy_resource_directory_entry(resource, 0x3c34, "EFF", &member)) {
     s->frontier = 0x202720;
     return GH_ACTOR_MODEL_BOUNDS;
   }
   const gh_effect_view data = {member.bytes, member.size};
   const gh_effect_status err = gh_game_effects_register_247_00305758(s->effects, data);
   if (err) {
     s->frontier = s->effects->frontier ? s->effects->frontier : 0x305758;
     return err == GH_EFFECT_UNSUPPORTED ? GH_ACTOR_MODEL_UNSUPPORTED : GH_ACTOR_MODEL_BOUNDS;
   }
   s->effect_bank = data;
 }
 /* Original42CBF8->202738:246 registers9E from DAT+3BF8.
  * This disc's EM1A/EM78 9E EFF members are byte-identical (11904 bytes).
  * Reuse the established9E register/release backend; no D0 registration. */
 if (s->stage == 2 && r200 && r->dependency_kind == 0x246 &&
     gh_enemy_stage5_is_cem00_entry(r, work->room) && !s->effect_bank.bytes) {
   gh_bundle_entry member;
   if (!s->effects || resource->kind != constructed_kind ||
       gh_enemy_resource_directory_entry(resource, 0x3bf8, "EFF", &member)) {
     s->frontier = 0x202738;
     return GH_ACTOR_MODEL_BOUNDS;
   }
   const gh_effect_view bank = {member.bytes, member.size};
   const gh_effect_status error = gh_game_effects_register_278_00305758(s->effects, 1, bank);
   if (error) {
     s->frontier = s->effects->frontier ? s->effects->frontier : 0x305758;
     return error == GH_EFFECT_UNSUPPORTED ? GH_ACTOR_MODEL_UNSUPPORTED : GH_ACTOR_MODEL_BOUNDS;
   }
   s->effect_bank = bank;
 }
 /* R501 EMS[1] stamp zero. 42CB3C -> 2026F0 loads DAT+2F10 into bank 6F. */
 const int ship_guard = r200 && work->room == 0x501 && constructed_kind == 0x217 &&
                        r->dependency_kind == 0x217 && gh_enemy_stage5_is_cem00_entry(r, work->room);
 if (s->stage == 2 && (ship_guard || gh_enemy_mixed_is_cem00_entry(r, work->room)) &&
     (r->dependency_kind == 0x213 || r->dependency_kind == 0x217 || r->dependency_kind == 0x20e ||
      r->dependency_kind == 0x211 || (r->dependency_kind >= 0x270 && r->dependency_kind <= 0x274) ||
      r->dependency_kind == 0x244 || r->dependency_kind == 0x21c)) {
   if (!s->effects) {
     s->frontier = 0x305758;
     return GH_ACTOR_MODEL_UNSUPPORTED;
   }
   for (unsigned slot = 0; slot < (r->dependency_kind == 0x21c ? 2u : 1u); ++slot) {
     gh_effect_view *view = slot ? &s->second_effect_bank : &s->effect_bank;
     if (view->bytes)
       continue;
     const size_t directory = r->dependency_kind == 0x211   ? 0x2448
                              : r->dependency_kind == 0x244 ? 0x35c8
                              : r->dependency_kind == 0x21c
                                  ? (slot ? 0x10a4 : 0x1db0)
                                  : (r->dependency_kind >= 0x270 ? 0x2150 : 0x2f10);
     gh_bundle_entry member;
     if (resource->kind != constructed_kind ||
         gh_enemy_resource_directory_entry(resource, directory, "EFF", &member)) {
       s->frontier = 0x2027a0;
       return GH_ACTOR_MODEL_BOUNDS;
     }
     const gh_effect_view bank = {member.bytes, member.size};
     const gh_effect_status error =
         gh_game_effects_register_mixed_00305758(s->effects, r->dependency_kind, slot, bank);
     if (error) {
       s->frontier = s->effects->frontier ? s->effects->frontier : 0x305758;
       return error == GH_EFFECT_UNSUPPORTED ? GH_ACTOR_MODEL_UNSUPPORTED : GH_ACTOR_MODEL_BOUNDS;
     }
     *view = bank;
   }
 }
 if(s->stage==2&&r200&&(r->object_kind==0x206||r303||r302)){
  /* 20268C registers63;21C adds72;202750 registers D0 then9E for278. */
  if(!s->effects){s->frontier=0x305758;return GH_ACTOR_MODEL_UNSUPPORTED;}
  for(unsigned i=0;i<(r303||r302||r->dependency_kind==0x21c?2u:1u);++i){
   gh_effect_view *view=i?&s->second_effect_bank:&s->effect_bank;
   if(view->bytes)continue;
   gh_bundle_entry member;
   if(resource->kind!=r->object_kind||gh_enemy_resource_directory_entry(resource,r302?(i?0x24e8:0x10a4):r303?(i?0x3bf8:0x1fac):(i?0x10a4:0x1db0),"EFF",&member)){
    s->frontier=r302?(i?0x20255c:0x20253c):r303?(i?0x20277c:0x202760):i?0x2026d4:r->dependency_kind==0x21c?0x2026b4:0x2026a0;
    return GH_ACTOR_MODEL_BOUNDS;
   }
   const gh_effect_view bank={member.bytes,member.size};
   const gh_effect_status error=r302?gh_game_effects_register_252_00305758(s->effects,i,bank):r303?gh_game_effects_register_278_00305758(s->effects,i,bank):i?gh_game_effects_register_21a_00305758(s->effects,bank):
      gh_game_effects_register_em06_00305758(s->effects,bank);
   if(error){s->frontier=s->effects->frontier?s->effects->frontier:0x305758;
    return error==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MODEL_UNSUPPORTED:GH_ACTOR_MODEL_BOUNDS;}
   *view=bank;
  }
 }
 if(s->stage==2){int original=0;gh_actor_model_status e=gh_enemy_model_initialize_00208268(&s->model,root,resource,work,pools,heap,fog,policy,&original);if(e){s->frontier=s->model.frontier;return e;}if(!original){s->frontier=0x290770;return GH_ACTOR_MODEL_UNSUPPORTED;}s->stage=3;}
 /* Next original call after successful208268. No initialized enemy ack. */
 s->frontier=0x28ebf0;return GH_ACTOR_MODEL_UNSUPPORTED;
}
/* Original305778 decrements a shared bank before entering its last-owner
 * kill pass. A sibling's live37A must not prevent that nonfinal debit. */
static int r506_shared_6f_bank_reference(const gh_enemy_initialize *s)
{
  if (!s || !s->effects || !s->effects->ready || s->request.object_kind != 0x213 ||
      (s->request.dependency_kind != 0x213 && s->request.dependency_kind != 0x217 &&
       s->request.dependency_kind != 0x20e) ||
      !s->effect_bank.bytes)
    return 0;
  gh_bundle bundle;
  gh_bundle_entry a, b, c;
  if (gh_bundle_open(s->effect_bank.bytes, s->effect_bank.size, &bundle) ||
      gh_bundle_find(&bundle, "TBL", 0, &a) || gh_bundle_find(&bundle, "TBL", 1, &b) ||
      gh_bundle_find(&bundle, "EMD", 0, &c))
    return 0;
  for (unsigned i = 0; i < 64; i++) {
    const gh_effect_resource *r = s->effects->resources + i;
    if (r->kind == 0x6f)
      return !r->releasing && r->references > 1 && r->tbl0.bytes == a.bytes && r->tbl0.size == a.size &&
             r->tbl1.bytes == b.bytes && r->tbl1.size == b.size &&
             s->effects->emd_tables[0x6f].bytes == c.bytes && s->effects->emd_tables[0x6f].size == c.size;
  }
  return 0;
}
gh_actor_model_status gh_enemy204_release_effect_bank_00305778(gh_enemy_initialize*s)
{
 if(!s)return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->effect_bank.bytes&&!s->second_effect_bank.bytes)return GH_ACTOR_MODEL_OK;
 int borrowed;
 if (s->effect_bank.bytes &&
     (gh_effect_create_source_has_live_refs(s->effects, s->effect_bank.bytes, s->effect_bank.size,
                                            &borrowed) ||
      (borrowed && !((s->request.object_kind == 0x26a && s->request.dependency_kind == 0x26a &&
                      gh_effect_r801_spread_bank_release_is_bound(s->effects, s->effect_bank)) ||
                     r506_shared_6f_bank_reference(s) ||
                     (s->request.object_kind == 0x275 && s->request.dependency_kind == 0x275 &&
                      gh_effect_retired_boss_bank_is_bound(s->effects, s->effect_bank, 0xcd)) ||
                     (s->request.object_kind == 0x276 && s->request.dependency_kind == 0x276 &&
                      gh_effect_om373_bank_release_is_bound(s->effects, s->effect_bank)) ||
                     (s->request.object_kind == 0x213 &&
                      (s->request.dependency_kind == 0x213 || s->request.dependency_kind == 0x217 ||
                       s->request.dependency_kind == 0x20e) &&
                      gh_effect_r506_37a_bank_release_is_bound(s->effects, s->effect_bank)) ||
                     (s->request.dependency_kind == 0x256 &&
                      gh_effect_retired_boss_bank_is_bound(s->effects, s->effect_bank, 0xae)) ||
                     (s->request.object_kind == 0x211 && s->request.dependency_kind == 0x211 &&
                      gh_effect_retired_em11_bank_is_bound(s->effects, s->effect_bank)) ||
                     (s->request.object_kind == 0x270 && s->request.dependency_kind >= 0x270 &&
                      s->request.dependency_kind <= 0x274 &&
                      gh_effect_r603_c8_bank_release_is_bound(s->effects, s->effect_bank)))) ||
      (s->request.object_kind == 0x252 ? gh_game_effects_release_252_00305778(s->effects, 0, s->effect_bank)
       : s->request.object_kind == 0x278
           ? gh_game_effects_release_278_00305778(s->effects, 0, s->effect_bank)
       : s->request.object_kind == 0x206 ? gh_game_effects_release_em06_00305778(s->effects, s->effect_bank)
       : (s->request.dependency_kind == 0x256 || s->request.dependency_kind == 0x260 ||
          (s->request.object_kind == 0x265 && s->request.dependency_kind == 0x265) ||
          s->request.dependency_kind == 0x264 || s->request.dependency_kind == 0x275 ||
          s->request.dependency_kind == 0x276 || s->request.dependency_kind == 0x279)
           ? gh_game_effects_release_boss_00305778(s->effects, s->request.dependency_kind, 0,
                                                   s->effect_bank)
       : ((s->request.object_kind == 0x217 && s->request.dependency_kind == 0x217) ||
          s->request.object_kind == 0x213 ||
          /* 42C810 -> 2020C8. The R301 pair registered EM0C bank 64
           * from EM70+1EA8, so release it through the matching 20C path. */
          (s->request.object_kind == 0x270 && s->request.dependency_kind != 0x20c) ||
          s->request.object_kind == 0x211 ||
          (s->request.object_kind == 0x244 &&
           (s->request.dependency_kind == 0x244 || s->request.dependency_kind == 0x21c)))
           ? gh_game_effects_release_mixed_00305778(s->effects, s->request.dependency_kind, 0,
                                                    s->effect_bank)
       : s->request.dependency_kind == 0x247 && s->request.object_kind == 0x214
           ? gh_game_effects_release_247_00305778(s->effects, s->effect_bank)
       : s->request.dependency_kind == 0x246
           ? gh_game_effects_release_278_00305778(s->effects, 1, s->effect_bank)
       : s->request.dependency_kind == 0x26a
           ? gh_game_effects_release_26a_00305778(s->effects, s->effect_bank)
       : (s->request.dependency_kind == 0x20c ||
          (s->request.object_kind == 0x24f && s->request.dependency_kind == 0x24f))
           ? gh_game_effects_release_20c_00305778(s->effects, s->effect_bank)
       : s->request.dependency_kind == 0x242
           ? gh_game_effects_release_em42_00305778(s->effects, s->effect_bank)
       : (s->request.dependency_kind == 0x209 && s->request.object_kind == 0x209)
           ? gh_game_effects_release_em09_00305778(s->effects, s->effect_bank)
       : (s->request.dependency_kind == 0x225 &&
          (s->request.object_kind == 0x20d || s->request.object_kind == 0x21e ||
           s->request.object_kind == 0x225 || s->request.object_kind == 0x21d ||
           s->request.object_kind == 0x242 || s->request.object_kind == 0x23a))
           ? gh_game_effects_release_21a_00305778(s->effects, s->effect_bank)
       : s->request.dependency_kind == 0x21f
           ? gh_game_effects_release_em1f_00305778(s->effects, 0, s->effect_bank)
       : (s->request.dependency_kind == 0x21a || s->request.dependency_kind == 0x21e ||
          s->request.dependency_kind == 0x249 || s->request.dependency_kind == 0x248 ||
          s->request.dependency_kind == 0x21b || s->request.dependency_kind == 0x21d)
           ? gh_game_effects_release_21a_00305778(s->effects, s->effect_bank)
       : (s->request.dependency_kind == 0x250 || s->request.dependency_kind == 0x251)
           ? gh_game_effects_release_250_00305778(s->effects, s->effect_bank)
           : gh_game_effects_release_204_00305778(s->effects, s->effect_bank)))) {
   s->frontier = 0x305778;
   return GH_ACTOR_MODEL_BUSY;
 }
 s->effect_bank=(gh_effect_view){0};
 if(s->second_effect_bank.bytes){
   if (gh_effect_create_source_has_live_refs(s->effects, s->second_effect_bank.bytes,
                                             s->second_effect_bank.size, &borrowed) ||
       (borrowed &&
        !((s->request.dependency_kind == 0x260 || s->request.dependency_kind == 0x264) &&
          gh_effect_retired_boss_bank_is_bound(s->effects, s->second_effect_bank,
                                               s->request.dependency_kind == 0x260 ? 0xb8 : 0xbc))) ||
       (s->request.dependency_kind == 0x21f
            ? gh_game_effects_release_em1f_00305778(s->effects, 1, s->second_effect_bank)
        : s->request.object_kind == 0x252
            ? gh_game_effects_release_252_00305778(s->effects, 1, s->second_effect_bank)
        : s->request.object_kind == 0x278
            ? gh_game_effects_release_278_00305778(s->effects, 1, s->second_effect_bank)
        : (s->request.dependency_kind == 0x264 || s->request.dependency_kind == 0x260 || s->request.dependency_kind == 0x279)
            ? gh_game_effects_release_boss_00305778(s->effects, s->request.dependency_kind, 1,
                                                    s->second_effect_bank)
            : gh_game_effects_release_21a_00305778(s->effects, s->second_effect_bank))) {
     s->frontier = 0x305778;
     return GH_ACTOR_MODEL_BUSY;
   }
  s->second_effect_bank=(gh_effect_view){0};
 }
 return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_enemy202_initialize_abort_prefix(gh_enemy_initialize*s)
{
 if(!s)return GH_ACTOR_MODEL_ARGUMENT;
 gh_actor_model_status error=gh_enemy_model_release_prefix(&s->model);
 if(error)return error;
 error=gh_enemy204_release_effect_bank_00305778(s);
 if(error)return error;
 *s=(gh_enemy_initialize){0};
 return GH_ACTOR_MODEL_OK;
}
