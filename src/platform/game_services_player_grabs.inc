#include "../core/game_actor_motion_r301_em0c_grab.h"
#include "../core/game_actor_motion_r506_grab.h"
/* The opening R102 EM00 uses the paired selector 2 grab. */
static int r102_em00_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 return actor&&view->size>0x1650&&view->original_vtable214==0x4479c8&&
    u32(actor+0x564)==0x200&&(u32(actor+0x640)&0xffffu)==11&&actor[0x1650]==5;
}

static int r103_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy,uint16_t dependency)
{
 return enemy&&enemy->entry.published&&enemy->entry.b.init==s->b.init&&
    enemy->entry.request.dependency_kind==dependency&&
    gh_enemy204_is_r103_entry(&enemy->entry.request,s->b.work->room);
}

static int r102_east_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 return actor&&view->size>0x1650&&view->original_vtable214==0x4479c8&&
    u32(actor+0x564)==0x200&&(u32(actor+0x640)&0xffffu)==3&&actor[0x1650]==1;
}

static int r102_gate_em0a_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *p=view->bytes;
 return p&&view->size>=0x16c8&&view->original_vtable214==0x4479c8&&u32(p+0x564)==0x20a&&
    (u32(p+0x640)&0xffffu)==2&&p[0x1650]==5&&!u32(p+0x16c4);
}

static int r102_area11_short_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *p=view->bytes;
 return p&&view->size>=0x16c8&&view->original_vtable214==0x4479c8&&
    u32(p+0x564)==0x200&&(u32(p+0x640)&0xffffu)==7&&!p[0x1650]&&u32(p+0x16c4)==2;
}

static int r102_area11_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x102||!enemy)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 return actor&&view->size>=0x16c8&&view->original_vtable214==0x4479c8&&
    u32(actor+0x564)==0x202&&(u32(actor+0x640)&0xffffu)==0x17&&!actor[0x1650]&&u32(actor+0x16c4)==2;
}

static int r100_west_em00_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x100||!enemy||enemy->stage!=13||!enemy->entry.published||
    enemy->entry.b.init!=s->b.init||enemy->entry.b.work!=s->b.work)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;const uint8_t *p=view->bytes;
 if(!p||view->size<0x16c8||view->original_vtable214!=0x4479c8||
    (u32(p+0x2fc)>>16)!=0x202||u32(p+0x564)!=0x200||(u32(p+0x640)&0xffffu)!=31||
    p[0x1650]||u32(p+0x16c4))return 0;
 gh_enemy_ems_live live={0};
 return enemy->entry.handle&&!gh_enemy_ems_live_at(s->enemies,enemy->entry.handle,&live)&&
   !live.devil&&live.enemy202==enemy&&live.actor==&enemy->entry.object&&live.enemy202->entry.b.init==s->b.init&&
   live.model==&enemy->entry.initialize.model.model&&live.model->root.bytes==p;
}

#ifdef GH_NATIVE_STARTUP_QA
static void qa_r100_normal_grab_owner(gh_game_services *s,const gh_enemy_actor *enemy,unsigned argument,int accepted)
{
 if(s->b.work->room!=0x100||!enemy||(argument!=2&&argument!=3&&argument!=0x1d))return;
 const gh_title_player_view *view=&enemy->entry.object.view;const uint8_t *p=view->bytes;
 if(argument==3){if(enemy->entry.request.entry_number!=11)return;}
 else if(enemy->entry.request.entry_number!=31&&(!p||view->size<0x642||(u32(p+0x640)&0xffffu)!=31))return;
 const int complete=p&&view->size>=0x16c8;
 gh_enemy_ems_live live={0};const int status=gh_enemy_ems_live_at(s->enemies,enemy->entry.handle,&live);
 fprintf(stderr,"%s {\"argument\":%u,\"owner_accepted\":%d,\"stage\":%u,\"published\":%u,\"handle\":%u,"
   "\"request\":[%u,%u,%u,%u],\"view_bytes\":%zu,\"vtable\":%u,\"raw_vtable\":%u,\"raw_kind\":%u,"
   "\"dependency\":%u,\"stamp\":%u,\"appearance\":%u,\"home\":%u,\"state\":%u,\"mash_timer\":%u,\"seq_flags\":%u,"
   "\"entry_init_ok\":%u,\"entry_work_ok\":%u,\"live_status\":%d,\"live_row\":%u,\"live_devil\":%u,"
   "\"live_actor_ok\":%u,\"live_enemy_ok\":%u,\"live_init_present\":%u,\"live_init_ok\":%u,"
   "\"canonical_init_ok\":%u,\"live_model_ok\":%u,\"model_root_ok\":%u}\n",
   argument==3?"QA_R100_LONG_GRAB_ORIGIN":"QA_R100_NORMAL_GRAB",argument,accepted,enemy->stage,enemy->entry.published,enemy->entry.handle,
   enemy->entry.request.object_kind,enemy->entry.request.dependency_kind,enemy->entry.request.entry_number,enemy->entry.request.appearance,
   view->size,view->original_vtable214,complete?u32(p+0x214):0,complete?u32(p+0x2fc)>>16:0,
   complete?u32(p+0x564):0,complete?u32(p+0x640)&0xffffu:0,complete?p[0x1650]:0,
   complete?u32(p+0x16c4):0,complete?u32(p+0x2f4):0,complete?u32(p+0x568)&0xffffu:0,complete?u32(p+0x3ac)&0xffffu:0,
   enemy->entry.b.init==s->b.init,enemy->entry.b.work==s->b.work,status,live.physical_row,live.devil,
   live.actor==&enemy->entry.object,live.enemy202==enemy,live.init!=NULL,live.init==s->b.init,
   live.enemy202&&live.enemy202->entry.b.init==s->b.init,
   live.model==&enemy->entry.initialize.model.model,live.model&&live.model->root.bytes==p);
}
#endif

/* Authored appearance-five EM03 reinforcement keeps its canonical lender
 * after original home-mode changes. Reuse the published EMS unarmed owner. */
static int registered_default_long_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(!enemy)return 0;
 const gh_actor_model *model=gh_enemy_ems_default_long_grab_model(s->enemies,&enemy->entry.object.view);
 if(!model||model!=&enemy->entry.initialize.model.model||!gh_enemy_entry_model_is_long_grab_lender(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 if ((gh_r200_grab_resource(&enemy->motion.motion.b) ||
      gh_r501_em17_binding(&enemy->motion.motion.b)) && s->player_grab_attacker != entry->handle) {
   const gh_actor_motion *m = &enemy->motion.motion;
   const uint8_t *a = entry->object.view.bytes, *r = entry->resource.bytes;
   /*2358D4 may first lend this actor only after the real7CC catch. */
   if (u32(a + 0x2f4) != 0x4e00u || !(u32(a + 0x3ac) & 3u) || m->blend_frames != 10 ||
       !gh_actor_motion_matches_enemy_call(entry, m, 2, 1, 0) || m->flags != 2u * a[0x17c3] ||
       m->motion.offset != u32(r + 0x7cc) ||
       (m->sequence_offset != u32(r + 0x7d0) && m->sequence_offset != u32(r + 0x7d4)))
     return 0;
 }
 if (s->b.work->room == 0x701 && entry->request.dependency_kind == 0x216) {
   const gh_actor_motion *m = &enemy->motion.motion;
   const uint8_t *raw = entry->object.view.bytes;
   const uint8_t *r = entry->resource.bytes;
   if (!gh_actor_motion_matches_enemy_call(entry, m, 0, 1, 0))
     return 0;
   /* 129718 starts with the approach. During 2363E8 the player reuses
    * that same lender for the aligned, looping and release animations. */
   if (u32(raw + 0x2f4) == 0x4e00u && m->blend_frames == 10) {
     if (m->motion.offset != u32(r + 0x7cc) ||
         (m->sequence_offset != u32(r + 0x7d0) && m->sequence_offset != u32(r + 0x7d4)))
       return 0;
   } else {
     if (s->player_grab_attacker != entry->handle)
       return 0;
     /* 2363E8 sets both phases together before the enemy can swap C1.
      * PL00 may therefore request its release while the captor still
      * holds the final frame of the previous alignment or loop. */
     const uint32_t action = u32(raw + 0x2f4);
     const size_t previous = action == 0x24e00                          ? 0x7e8
                             : (action == 0x44e00 || action == 0x64e00) ? 0x7d8
                                                                        : 0;
     const int retained = previous && !m->blend_frames && gh_r701_em16_long_binding(&m->b) &&
                          m->motion.offset == u32(r + previous) &&
                          m->sequence_offset == u32(r + previous + 4);
     if (!retained && !gh_r701_em16_long_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                                    m->start_frame_bits, m->blend_frames, m->flags))
       return 0;
   }
 }
 return entry==&enemy->entry&&entry->b.work==s->b.work&&entry->b.init==s->b.init&&
    (!entry->request.dependency_flags||gh_r702_plain_binding(&model->motion_owner->b))&&
    !u32(model->root.bytes+0x6e4)&&!u32(model->root.bytes+0x6e8)&&
    u32(model->root.bytes+0x214)==model->root.original_vtable214;
}

static int r100_wave_em02_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x100||!enemy)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 if(!actor||view->size<0x16c8||view->original_vtable214!=0x4479c8||
    u32(actor+0x564)!=0x202||actor[0x1650])return 0;
 const unsigned stamp=u32(actor+0x640)&0xffffu;
 const uint32_t mode=u32(actor+0x16c4);
 return (stamp==29&&mode==2)||(stamp==32&&!mode);
}

static int r101_side_long_grab_attacker(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(s->b.work->room!=0x101||!enemy||!enemy->entry.published||enemy->entry.b.init!=s->b.init)return 0;
 const gh_title_player_view *view=&enemy->entry.object.view;
 const uint8_t *actor=view->bytes;
 return actor&&view->size>0x1650&&view->original_vtable214==0x4479c8&&
    actor[0x1650]==6&&
    ((u32(actor+0x564)==0x202&&(u32(actor+0x640)&0xffffu)==0x27)||
     (u32(actor+0x564)==0x203&&(u32(actor+0x640)&0xffffu)==0x28));
}

/* 2358C4 passes a live attacker with type 2. The original receiver borrows
 * that attacker's 520/524 motion pair from the same resource in 23A300. */
#include "../core/game_actor_motion_r200_em00_grab.h"
static int registered_short_grab_owner(const gh_game_services *s,const gh_enemy_actor *enemy)
{
 if(!enemy||enemy->entry.b.init!=s->b.init||enemy->entry.b.work!=s->b.work)return 0;
 return gh_enemy_ems_unarmed_em00_take_model(s->enemies, &enemy->entry.object.view) ==
            &enemy->entry.initialize.model.model ||
        ((s->b.work->room == 0x402 || s->b.work->room == 0x408 || s->b.work->room == 0x802 ||
          (s->b.work->room == 0x201 && gh_r201_wave_grab_resource(&enemy->motion.motion.b) == 1u)) &&
         gh_enemy_ems_default_short_grab_model(s->enemies, &enemy->entry.object.view) ==
             &enemy->entry.initialize.model.model);
}

#include "../core/game_actor_motion_r700_em0f64.h"
#include "../core/game_actor_motion_r203_shield_hold.h"
#include "../core/game_actor_motion_em42_hold.h"
#include "../core/game_actor_motion_r200_em1a_pair.h"
static int player_motion_request_matches(gh_game_services*s,const gh_player_motion_request*r){
 if(!r||r->player!=&s->title_player||r->model!=&s->player_model||
    r->work!=s->b.work||r->rate!=s->b.rate)return 0;
 if(r->resource==s->player_factory.resource.bytes&&r->resource_bytes==s->player_factory.file_bytes)return 1;
 const uint8_t *p=s->title_player.view.bytes;
 gh_enemy_ems_live live={0};
 if(!p||!s->player_grab_attacker||
    gh_enemy_ems_live_at(s->enemies,s->player_grab_attacker,&live))return 0;
 const unsigned selector=p[0x2f5],phase=p[0x2f6];
 if (selector == 0x1a && p[0x2f4] == 1 && !p[0x2f7] && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   gh_actor_motion_bindings pair = {.model = r->model,
                                    .work = r->work,
                                    .resource = r->resource,
                                    .resource_bytes = r->resource_bytes,
                                    .borrowed_resource_owner = live.model,
                                    .borrowed_resource_entry = e,
                                    .borrowed_resource_pools = e->b.pools,
                                    .borrowed_resource_handle = e->handle};
   return e->b.init == s->b.init && live.actor == &e->object && e->handle == s->player_grab_attacker &&
          r->release_previous_sequence == 1 &&
          gh_r700_em0f64_player_parameters(&pair, r->motion_offset, r->sequence_candidate_offset,
                                           r->start_frame_bits, r->blend_frames, r->flags);
 }
 if (selector == 0xc && p[0x2f4] == 1 && !p[0x2f7] && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   gh_actor_motion_bindings pair = {.model = r->model,
                                    .work = r->work,
                                    .resource = r->resource,
                                    .resource_bytes = r->resource_bytes,
                                    .borrowed_resource_owner = live.model,
                                    .borrowed_resource_entry = e,
                                    .borrowed_resource_pools = e->b.pools,
                                    .borrowed_resource_handle = e->handle};
   return e->b.init == s->b.init && live.actor == &e->object && e->handle == s->player_grab_attacker &&
          r->release_previous_sequence == 1 &&
          gh_r701_em26_pair_parameters(&pair, r->motion_offset, r->sequence_candidate_offset,
                                       r->start_frame_bits, r->blend_frames, r->flags);
 }

 if(live.devil){
  const gh_enemy_entry *entry=live.devil_entry;
  if(!gh_enemy_entry_devil_hold_source(entry)||p[0x2f4]!=1||selector!=0xd||phase||p[0x2f7]||
     !entry||!entry->published||entry->handle!=s->player_grab_attacker||entry->b.work!=s->b.work||
     entry->b.init!=s->b.init||live.physical_row!=64||live.enemy202||live.actor!=&entry->object||
     live.init!=s->b.init||!live.model||live.model->root.bytes!=entry->object.view.bytes)
   return 0;
  const gh_title_player_view *attacker=&entry->object.view;
  const gh_object_view *resource=&entry->resource;
  return attacker->bytes&&attacker->size>=0x16c8&&attacker->original_vtable214==0x4479c8&&
    (u32(attacker->bytes+0x2fc)>>16)==0x220&&u32(attacker->bytes+0x564)==entry->request.dependency_kind&&
    (u32(attacker->bytes+0x640)&0xffffu)==0xff&&!attacker->bytes[0x1650]&&
    !u32(attacker->bytes+0x16c4)&&resource->bytes&&resource->file_extent_known&&
    resource->file_extent>=0x1da8&&resource->file_extent<=resource->size&&
    r->resource==resource->bytes&&r->resource_bytes==resource->size&&
    r->motion_offset==u32(resource->bytes+0x1da0)&&
    r->sequence_candidate_offset==u32(resource->bytes+0x1da4)&&!r->start_frame_bits&&
    !r->blend_frames&&!r->flags&&r->release_previous_sequence==1;
 }
 if (selector == 0x10 && p[0x2f4] == 1 && !p[0x2f7] && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const gh_object_view *o = &e->resource;
   const unsigned row = gh_r700_player10_row(phase);
   return row && e->handle == s->player_grab_attacker && live.actor == &e->object &&
          live.model == &e->initialize.model.model && e->b.init == s->b.init &&
          gh_r700_hold53_lender(e, s->b.work) && r->resource == o->bytes && r->resource_bytes == o->size &&
          r->motion_offset == u32(o->bytes + row) &&
          r->sequence_candidate_offset == u32(o->bytes + row + 4) && !r->start_frame_bits &&
          !r->blend_frames && !r->flags && r->release_previous_sequence == 1;
 }
 if ((selector == 0x13 || selector == 0x11) && p[0x2f4] == 1 && !p[0x2f7] && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const size_t row = selector==0x11?gh_em79_hold17_row(phase):gh_em79_hold_row(phase);
   const gh_object_view *o = &e->resource;
   return row && e->handle == s->player_grab_attacker && live.actor == &e->object &&
          e->b.init == s->b.init && gh_em79_lender(e, s->b.work) && r->resource == o->bytes &&
          r->resource_bytes == o->size && r->motion_offset == u32(o->bytes + row) &&
          r->sequence_candidate_offset == u32(o->bytes + row + 4) && !r->start_frame_bits &&
          !r->blend_frames && !r->flags && r->release_previous_sequence == 1;
 }
 if (selector == 0x15 && p[0x2f4] == 1 && !p[0x2f7] && (phase == 0 || phase == 2) && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const gh_actor_motion_bindings pair = {.model = r->model,
                                          .work = r->work,
                                          .resource = r->resource,
                                          .resource_bytes = r->resource_bytes,
                                          .borrowed_resource_owner = live.model,
                                          .borrowed_resource_entry = e,
                                          .borrowed_resource_pools = e->b.pools,
                                          .borrowed_resource_handle = e->handle};
   return e->b.init == s->b.init && live.actor == &e->object && live.model == &e->initialize.model.model &&
          e->handle == s->player_grab_attacker && r->release_previous_sequence == 1 &&
          gh_r200_em1a_player15_parameters(&pair, r->motion_offset, r->sequence_candidate_offset,
                                           r->start_frame_bits, r->blend_frames, r->flags);
 }
 if (selector == 0x16 && p[0x2f4] == 1 && !p[0x2f7] && (phase == 0 || phase == 2) && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const gh_object_view *o = &e->resource;
   const size_t row = phase ? 0x14b8 : 0x14b0;
   return gh_stage7_em25_paired_binding(&live.enemy202->motion.motion.b) && e->handle == s->player_grab_attacker &&
          live.model == &e->initialize.model.model && live.actor == &e->object && e->b.init == s->b.init &&
          r->resource == o->bytes && r->resource_bytes == o->size &&
          r->motion_offset == u32(o->bytes + row) &&
          r->sequence_candidate_offset == u32(o->bytes + row + 4) && !r->start_frame_bits &&
          !r->blend_frames && !r->flags && r->release_previous_sequence == 1;
 }
 if ((selector == 0x19 || selector == 0x1f) && p[0x2f4] == 1 && !p[0x2f7] && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const int em65 = selector == 0x1f;
   const size_t row = em65 ? gh_em65_hold_row(phase) : gh_em42_hold_row(phase);
   const gh_object_view *o = &e->resource;
   return row && e->handle == s->player_grab_attacker && live.actor == &e->object &&
          e->b.init == s->b.init && (em65 ? gh_em65_lender(e, s->b.work) : gh_em42_lender(e, s->b.work)) && r->resource == o->bytes &&
          r->resource_bytes == o->size && r->motion_offset == u32(o->bytes + row) &&
          r->sequence_candidate_offset == u32(o->bytes + row + 4) && !r->start_frame_bits &&
          !r->blend_frames && !r->flags && r->release_previous_sequence == 1;
 }
 if (selector == 0x1d && p[0x2f4] == 1 && !phase && !p[0x2f7] && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const gh_actor_motion_bindings pair = {.model = r->model,
                                          .work = r->work,
                                          .resource = r->resource,
                                          .resource_bytes = r->resource_bytes,
                                          .borrowed_resource_owner = live.model,
                                          .borrowed_resource_entry = e,
                                          .borrowed_resource_pools = e->b.pools,
                                          .borrowed_resource_handle = e->handle};
   return live.actor == &e->object && e->b.init == s->b.init && e->handle == s->player_grab_attacker &&
          r->release_previous_sequence == 1 &&
          gh_r602_em64_player1d_parameters(&pair, r->motion_offset, r->sequence_candidate_offset,
                                           r->start_frame_bits, r->blend_frames, r->flags);
 }
 if (selector == 0x18 && p[0x2f4] == 1 && phase == 2 && p[0x2f7] <= 1 && live.enemy202) {
   const gh_enemy_entry *e = &live.enemy202->entry;
   const gh_object_view *o = &e->resource;
   const size_t row = p[0x2f7] ? 0x2c50u : 0x2c58u;
   return e->published && e->handle == s->player_grab_attacker && live.actor == &e->object &&
          e->b.init == s->b.init && e->b.work == s->b.work &&
          gh_r406_ranged_binding(&live.enemy202->motion.motion.b) && o->file_extent_known &&
          o->file_extent >= row + 8 && o->file_extent <= o->size && r->resource == o->bytes &&
          r->resource_bytes == o->size && r->motion_offset == u32(o->bytes + row) &&
          r->sequence_candidate_offset == u32(o->bytes + row + 4) && !r->start_frame_bits &&
          !r->blend_frames && !r->flags && r->release_previous_sequence == 1;
 }
 if(!live.enemy202)return 0;
 if(selector==0x14&&p[0x2f4]==1&&!phase&&!p[0x2f7]){
  const gh_enemy_actor*a=live.enemy202;const gh_enemy_entry*e=&a->entry;const gh_object_view*o=&e->resource;
  return live.actor==&e->object&&e->handle==s->player_grab_attacker&&e->b.work==s->b.work&&
   e->b.init==s->b.init&&gh_r203_shield_hold_owner(a)&&u32(e->object.view.bytes+0x2f4)==0x5700&&
   o->bytes==r->resource&&o->size==r->resource_bytes&&r->motion_offset==u32(o->bytes+0x1558)&&
   r->sequence_candidate_offset==u32(o->bytes+0x155c)&&!r->start_frame_bits&&!r->blend_frames&&
   !r->flags&&r->release_previous_sequence==1;
 }
 if(selector==0x1b&&p[0x2f4]==1&&!phase&&!p[0x2f7]){
  const gh_enemy_entry*e=&live.enemy202->entry;const gh_object_view*o=&e->resource;
  return live.actor==&e->object&&e->handle==s->player_grab_attacker&&e->b.work==s->b.work&&
   e->b.init==s->b.init&&gh_actor_motion_r203_charge_owner(&live.enemy202->motion.motion.b)&&
   u32(e->object.view.bytes+0x2f4)==0x61b00u&&o->file_extent_known&&o->file_extent>=0x1e64&&
   o->file_extent<=o->size&&o->bytes==r->resource&&o->size==r->resource_bytes&&
   r->motion_offset==u32(o->bytes+0x1e5c)&&r->sequence_candidate_offset==u32(o->bytes+0x1e60)&&
   !r->start_frame_bits&&!r->blend_frames&&!r->flags&&r->release_previous_sequence==1;
 }
 if(selector==0xb&&live.enemy202->entry.request.dependency_kind==0x202&&
    !registered_default_long_grab_attacker(s,live.enemy202))return 0;
 if(p[0x2f4]==1&&selector==0xf&&!phase&&p[0x2f7]<=1&&
    r103_grab_attacker(s,live.enemy202,0x215)){
  const size_t row=p[0x2f7]?0x1bb0:0x1bb8;
  const gh_object_view *resource=&live.enemy202->entry.resource;
  return resource->bytes&&resource->file_extent_known&&resource->file_extent>=row+8&&
    resource->file_extent<=resource->size&&r->resource==resource->bytes&&
    r->resource_bytes==resource->size&&r->motion_offset==u32(resource->bytes+row)&&
    r->sequence_candidate_offset==u32(resource->bytes+row+4)&&!r->start_frame_bits&&
    !r->blend_frames&&!r->flags&&!r->release_previous_sequence;
 }
 const int long_grab=selector==0xb&&
     (registered_default_long_grab_attacker(s,live.enemy202)||r102_area11_grab_attacker(s,live.enemy202)||r101_side_long_grab_attacker(s,live.enemy202)||r103_grab_attacker(s,live.enemy202,0x203)||
      r103_grab_attacker(s,live.enemy202,0x214));
 const int arena=r103_grab_attacker(s,live.enemy202,0x200);
 const int registered_long_release=selector==0xb&&phase==4&&registered_default_long_grab_attacker(s,live.enemy202);
 const int west_death=selector==0xb&&phase==4&&r100_wave_em02_grab_attacker(s,live.enemy202);
 const int west_short_grab=selector==0xa&&r100_west_em00_grab_attacker(s,live.enemy202);
 const int short_grab=selector==0xa&&
     (original_em27_grab_attacker(s,live.enemy202)||r102_em00_grab_attacker(s,live.enemy202)||
      r102_east_grab_attacker(s,live.enemy202)||r102_area11_short_grab_attacker(s,live.enemy202)||arena||west_short_grab);
 const int owned_short=selector==0xa&&!short_grab&&registered_short_grab_owner(s,live.enemy202);
 const int r702_md2_borrow =
     selector == 8 && s->b.work->room == 0x702 && live.model && live.model->motion_owner &&
     live.actor == &live.enemy202->entry.object && live.enemy202->entry.handle == s->player_grab_attacker &&
     live.enemy202->entry.b.work == s->b.work && live.enemy202->entry.b.init == s->b.init &&
     live.enemy202->entry.request.dependency_kind == 0x20d && live.enemy202->entry.resource.kind == 0x21e &&
     gh_enemy_entry_model_is_md2_grab_lender(live.model) &&
     gh_r702_md2_binding(&live.model->motion_owner->b);
 const int em4f_borrow =
     selector == 8 && live.model && live.model->motion_owner && live.enemy202->entry.b.work == s->b.work &&
     live.enemy202->entry.b.init == s->b.init &&
     (gh_r805_em4f_attack_binding(&live.model->motion_owner->b) ||
      gh_r301_em0c_grab_resource(&live.model->motion_owner->b) ||
      gh_r506_md2_grab_resource(&live.model->motion_owner->b));
 const int em0a_grab =
     selector == 8 &&
     (em4f_borrow || gh_enemy_entry_model_is_md2_grab_lender(live.model) ||
      r102_gate_em0a_grab_attacker(s, live.enemy202) || r103_grab_attacker(s, live.enemy202, 0x20a));
 const int r202_grab=selector==9&&live.model&&live.enemy202->entry.b.work==s->b.work&&live.enemy202->entry.b.init==s->b.init&&
     live.enemy202->entry.handle==s->player_grab_attacker&&gh_actor_motion_r202_paired_lender(live.model);
 const int r104_grab=selector==9&&
     (gh_enemy203_is_r104_entry(&live.enemy202->entry.request,s->b.work->room)||r202_grab);
 const int counter=p[0x2f4]==0&&selector==0x39&&phase==0;
 const int em27_counter=counter&&original_em27_grab_attacker(s,live.enemy202)&&
     (s->b.work->room==0x101||gh_enemy_ems_r105_escape(s->enemies,s->player_grab_attacker,
       &s->title_player.view,&live.enemy202->entry.object.view,&live.enemy202->entry.resource));
 const int canonical_counter=counter&&
     gh_enemy_ems_default_short_grab_model(s->enemies,&live.actor->view)==live.model;
 const int r102_counter=counter&&(r102_em00_grab_attacker(s,live.enemy202)||
     r102_east_grab_attacker(s,live.enemy202)||r102_area11_short_grab_attacker(s,live.enemy202));
 if(s->b.work->room!=0x100&&!long_grab&&!short_grab&&!owned_short&&!em0a_grab&&!r104_grab&&
    !canonical_counter&&!r102_counter&&!em27_counter&&!(arena&&counter))return 0;
 const int em0a_receiver=selector==8&&(s->b.work->room==0x100||em0a_grab);
 if(p[0x2f4]==1&&(phase==0||phase==2||phase==4)&&(em0a_receiver||r104_grab)){
  const size_t row=(r104_grab?0x1a7cu:0xc80u)+4u*phase;
  const gh_title_player_view *attacker=&live.enemy202->entry.object.view;
  const gh_object_view *resource=&live.enemy202->entry.resource;
  return attacker->bytes && attacker->size > 0x1650 && attacker->original_vtable214 == 0x4479c8 &&
         u32(attacker->bytes + 0x564) == (r104_grab         ? (r202_grab ? 0x251u : 0x250u)
                                          : r702_md2_borrow ? 0x20du
                                          : em4f_borrow     ? live.enemy202->entry.request.dependency_kind
                                                            : 0x20au) &&
         (r104_grab || em0a_grab ||
          (!attacker->bytes[0x640] && !attacker->bytes[0x641] && attacker->bytes[0x1650] == 3)) &&
         resource->bytes && resource->file_extent_known && resource->file_extent >= row + 8 &&
         resource->file_extent <= resource->size && r->resource == resource->bytes &&
         r->resource_bytes == resource->size && r->motion_offset == u32(resource->bytes + row) &&
         r->sequence_candidate_offset == u32(resource->bytes + row + 4) && !r->start_frame_bits &&
         r->blend_frames == (phase ? 3u : 0u) && !r->flags && r->release_previous_sequence == 1;
 }
 const int arena_death=selector==0xb&&phase==4&&r103_grab_attacker(s,live.enemy202,0x214);
 if(!counter&&(p[0x2f4]!=1||
     (selector!=0xa&&selector!=0xb)||
     (selector==0xa?phase!=0:(phase!=0&&phase!=2&&phase!=6&&!arena_death&&!west_death&&!registered_long_release))))return 0;
 const gh_object_view *resource=&live.enemy202->entry.resource;
 const size_t row=counter?0x538:selector==0xa?0x520:
     (arena_death||west_death||registered_long_release)&&(int16_t)(u32(p+0x548)>>16)<1?0x810:phase>=4?0x800:phase==2?0x7f8:0x808;
 return resource->bytes&&resource->file_extent_known&&resource->file_extent>=row+8&&
  resource->file_extent<=resource->size&&
  r->resource==resource->bytes&&r->resource_bytes==resource->size&&
  r->motion_offset==u32(resource->bytes+row)&&
  r->sequence_candidate_offset==u32(resource->bytes+row+4)&&
  !r->start_frame_bits&&r->blend_frames==(phase>=4?3u:0u)&&!r->flags&&
  r->release_previous_sequence==(s->b.work->room==0x100||owned_short||long_grab||canonical_counter||r102_counter||em27_counter||(arena&&counter));
}
static gh_player_init_status actor_sound_prepare(gh_game_services*s,gh_actor_attached_sound*sound,uint32_t*frontier){
 if(!s->b.voices)return GH_PLAYER_INIT_OK; /*unbound legacy fixture stays strict on real sound*/
 gh_actor_attached_sound_bindings b={s->b.voices,s->b.sound_control,s->b.sound_scene,s->b.work,&s->b.init->random};
 gh_voice_status e=gh_actor_attached_sound_bind(sound,&b);
 if(!e)e=gh_actor_attached_sound_bind_scene_tables(sound,&s->scene_tables);
 if(e){if(frontier)*frontier=sound->frontier?sound->frontier:0x2cba48;return GH_PLAYER_INIT_CALLEE;}return GH_PLAYER_INIT_OK;
}
