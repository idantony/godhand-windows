/* Real authored R101 EMA3 factory owners, retired while still alive as scene
 * exit requires. No sound/effect success is substituted for an unknown call. */
#include "game_enemy_2a2_final.h"
#include "game_enemy_other_move.h"
#include "game_object_live_trans.h"
/* The 30/34 pair on the R101 EMA3 model. The first
 * request must retain the same live, registered SEQ across a pause. */
static gh_actor_motion_status ema3_escape_voice(void *ctx,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 unsigned *attempts=ctx;
 gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(request,&proof)&&proof.source_program==0x8d&&
   !proof.source_bank&&!proof.record_index&&word(request->sequence_record)==0x8d000f);
 if(!(*attempts)++){*frontier=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;}
 *handle=1;return GH_ACTOR_MOTION_OK;
}

static void check_ema3_turn_cue(gh_actor_model *model,const gh_object_view *r,uint32_t state,
 const uint8_t *elf,size_t elf_bytes)
{
 C(gh_enemy_entry_model_is_r101_ema3(model)&&!gh_enemy_entry_model_is_registered_heavy(model));
 uint8_t *p=model->root.bytes,*saved=malloc(model->root.size);C(saved);
 memcpy(saved,p,model->root.size);
 const gh_actor_motion *old=model->motion_owner;
 const gh_motion_ik_globals *saved_blend=model->blend_globals;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 unsigned attempts=0;
 gh_actor_motion m={.bound=1,.complete=1,.b={.model=model,.work=model->work,.resource=r->bytes,
   .resource_bytes=r->file_extent,.ik_globals=&ik,.sound=ema3_escape_voice,.sound_context=&attempts}};
 model->motion_owner=&m;put(p+0x570,0xffff);put(p+0x2f4,state);
 gh_actor_motion_call call={0};uint32_t pc=0;
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,&m,&m.b,word(r->bytes+0x30),word(r->bytes+0x34),
   0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
 put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,0x41700000);
 C(gh_actor_motion_sequence_002c7fd0(&m,1,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
   pc==0x2cbf78&&m.sequence_pending&&attempts==1);
 gh_sequence_sound_proof proof;
 gh_motion_sound_request copy=m.pending_sound;
 C(!gh_actor_motion_sequence_sound_proof(&copy,&proof));
 p[0x1561]^=1;
 C(!gh_actor_motion_sequence_sound_proof(&m.pending_sound,&proof));
 p[0x1561]^=1;
 m.pending_sound.sequence_record[0]++;
 C(!gh_actor_motion_sequence_sound_proof(&m.pending_sound,&proof));
 m.pending_sound=copy;
 C(!gh_actor_motion_sequence_002c7fd0(&m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&attempts==2&&!m.sequence_pending);
 C(!gh_actor_motion_sequence_002c7fd0(&m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&attempts==2);
 model->motion_owner=old;model->blend_globals=saved_blend;
 memcpy(p,saved,model->root.size);free(saved);
}

static gh_object_step_status ema3_retire_resolve(void *context,uint32_t handle,
 gh_title_player_view *view,uint32_t *pc)
{
 gh_enemy_ems_live live={0};
 if(gh_enemy_ems_live_at(context,handle,&live)||!live.actor){*pc=0x312708;return GH_OBJSTEP_UNSUPPORTED;}
 *view=live.actor->view;*pc=0;return GH_OBJSTEP_OK;
}
#include "audio_startup.h"
#include "game_om_frame.h"

/* Real R101 factory/Init lottery and original offer C1; no hand-written
 * item model or fabricated OMS. This bounded component checks native item
 * construction/attachment/Move, not the private platform callback wrapper. */
static gh_actor_motion_status ema3_offer_no_bank(void *context, const gh_motion_sound_request *q,
                                                 uint32_t *handle, uint32_t *pc)
{
  int32_t bank = -2;
  C(q && q->model && q->actor && q->actor->bytes == q->model->root.bytes && q->bank == 1 &&
    !gh_enemy_se_resolve_002cb418(context, word(q->actor->bytes + 0x564), &bank) && bank == -1);
  *handle = *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static void ema3_nonfixed_offer(gh_disc *disc, gh_enemy_ems *owner, gh_enemy_ems_live *live,
                                uint32_t handle, const gh_enemy_actor_bindings *b, gh_room_state *room,
                                const uint8_t *elf, size_t elf_bytes)
{
  gh_actor_model *model = live->model;
  gh_enemy2a2_init *source = &live->enemy2a2->prefix;
  uint8_t *p = model->root.bytes, *saved = malloc(model->root.size);
  C(saved);
  memcpy(saved, p, model->root.size);
  C(word(p + 0x560) == 0x3c1 && !word(p + 0x15c4));
  const gh_game_mt random = b->entry.init->random;
  const gh_actor_motion *previous = model->motion_owner;
  const gh_motion_ik_globals *saved_blend = model->blend_globals;
  gh_audio_registry *registry = NULL;
  gh_sound_control control = {0};
  gh_dvd_jobs dvd;
  gh_dvd_jobs_init(&dvd, disc);
  C(!gh_audio_registry_create(&registry) && !gh_audio_startup_load(registry, disc) &&
    !gh_sound_control_from_startup(&control, disc, registry));
  const gh_enemy_se_bindings sb = {.control = &control,
                                   .registry = registry,
                                   .disc = disc,
                                   .dvd = &dvd,
                                   .default_heap = b->entry.room_heap,
                                   .room_heap = b->entry.room_heap};
  gh_enemy_se_banks *banks = NULL;
  C(!gh_enemy_se_banks_from_startup(&sb, &banks));
  gh_actor_motion clip = source->motion;
  C(clip.bound && clip.complete && clip.b.model == model && previous == &source->motion);
  model->motion_owner = &clip;
  clip.b.sound = ema3_offer_no_bank;
  clip.b.sound_context = banks;
  put(p + 0x2f4, 0x90000);
  gh_actor_motion_call call = {0};
  uint32_t pc = 0;
  const gh_object_view *r = &model->enemy_entry->resource;
  gh_actor_motion_bindings next = clip.b;
  C(!gh_actor_motion_call_open_parameters_002a8578(&call, &clip, &next, word(r->bytes + 0xf8),
                                                   word(r->bytes + 0xfc), 0, 10, 0, 1));
  C(!gh_actor_motion_call_step_002a8578(&call));
  C(!gh_enemy_entry_offer_ready(model, handle));
  unsigned steps = 0;
  for (; steps < 128 && !(word(p + 0x3ac) & 1u); steps++) {
    int ended;
    C(!gh_actor_motion_step_00157c18(&clip, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
  }
  C(steps < 128 && gh_enemy_entry_offer_ready(model, handle) && word(p + 0x560) == 0x3c1 &&
    !gh_enemy_entry_offer_ready(model, handle + 1));
  clip.original_call.candidate_offset++;
  C(!gh_enemy_entry_offer_ready(model, handle));
  clip.original_call.candidate_offset--;
  gh_actor_model copied = *model;
  C(!gh_enemy_entry_offer_ready(&copied, handle));
  C(!gh_actor_model_update_hierarchy_00149eb8(model, GH_STATIC_BINARY32_REFERENCE));
  size_t bytes = 0;
  uint8_t *asset = load(disc, "om/omc1.dat", &bytes);
  C(asset && bytes);
  gh_stage_slots slots = {0};
  gh_game_objects *objects = NULL;
  int added = 0;
  C(!gh_game_objects_create(&slots, 1, &objects) && !gh_stage_slots_reset(&slots, NULL) &&
    !gh_game_objects_add_pinned_001fece0(objects, 0x3c1, asset, bytes, &added) && added &&
    !gh_game_objects_set_file_extent(objects, 0x3c1, asset, bytes));
  gh_scene_dynamic_owner dynamic = {0};
  C(!gh_scene_dynamic_bind(&dynamic, b->actors, b->entry.room_heap));
  const gh_om_initializer_bindings ib = {.work = b->entry.work,
                                         .packet_heap = b->entry.packet_heap,
                                         .fog_rgb = b->entry.fog_rgb,
                                         .init = b->entry.init,
                                         .shapes = &b->shapes,
                                         .dynamic = &dynamic,
                                         .solids = b->solids,
                                         .elf = elf,
                                         .elf_bytes = elf_bytes,
                                         .save = b->entry.save,
                                         .room_state = room};
  const gh_object_resource_bindings resources = {0};
  const gh_om_factory_bindings fb = {.pools = b->entry.pools,
                                     .work = b->entry.work,
                                     .room_state = room,
                                     .objects = objects,
                                     .room_objects = objects,
                                     .factory_serial = b->entry.factory_serial,
                                     .resources = &resources,
                                     .initializer = &ib};
  gh_om_factory factory = {0};
  gh_om_runtime_create create = {0};
  gh_om_object *item = NULL;
  C(!gh_om_factory_bind(&factory, &fb, 1) &&
    !gh_om_factory_create_0030fa98(&factory, &create, (uint16_t)word(p + 0x560), UINT16_MAX, &item) &&
    item);
  int ready = 0;
  C(!gh_om_factory_initialize_runtime_item_001c0128(&factory, item, &ready) && ready &&
    gh_om_runtime_item_resource(item) && item->runtime_kind == 0x3c1);
  uint8_t *data = item->view.bytes;
  put(data + 0x630, handle);
  put(data + 0x634, 10);
  memset(data + 0x640, 0, 12);
  memset(data + 0x650, 0, 12);
  data[0x2f6] = 2;
  item->initialization->item_attachment_owner = model;
  put(p + 0x15c4, item->handle);
  C(!gh_enemy_entry_offer_ready(model, handle) &&
    gh_enemy_entry_offer_attached(model, handle, item->handle) &&
    !gh_enemy_entry_offer_attached(model, handle + 1, item->handle) &&
    !gh_enemy_entry_offer_attached(&copied, handle, item->handle) &&
    !gh_enemy_entry_offer_attached(model, handle, item->handle + 1) &&
    !gh_om_r101_item_follow_001c2378(item->initialization));
  _Alignas(16) uint8_t player_bytes[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view player;
  C(!gh_title_player_construct_00107e40(player_bytes, sizeof(player_bytes), &player));
  const gh_object_opacity_environment opacity = {
      .init = b->entry.init, .current_player = &player, .player_binding_known = 1};
  const gh_om_frame_runtime rt = {.init = b->entry.init,
                                  .canonical_rate = &b->entry.work->canonical_rate574,
                                  .solids = b->solids,
                                  .context = owner,
                                  .resolve_actor = ema3_retire_resolve,
                                  .scene_tables = b->actors};
  const gh_object_move_request request = {
      .handle = item->handle, .original_entry = 0x1c0378, .actor = item->view};
  for (unsigned bad = 0; bad < 2; bad++) {
    if (!bad)
      item->runtime_kind = 0x3c8;
    else
      item->initialization->item_attachment_owner = &copied;
    gh_om_frame_state denied = {0};
    C(!gh_om_frame_bind_environment(&denied, &opacity) && !gh_om_frame_bind_runtime(&denied, &rt));
    C(gh_om_frame_move(&denied, &factory, &request, b->entry.work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
      word(p + 0x15c4) == item->handle);
    item->runtime_kind = 0x3c1;
    item->initialization->item_attachment_owner = model;
  }
  gh_om_frame_state frame = {0};
  C(!gh_om_frame_bind_environment(&frame, &opacity) && !gh_om_frame_bind_runtime(&frame, &rt));
  C(!gh_om_frame_move(&frame, &factory, &request, b->entry.work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
    frame.complete && word(data + 0x630) == handle &&
    item->initialization->item_attachment_owner == model &&
    !memcmp(&random, &b->entry.init->random, sizeof(random)));
  C(!gh_enemy_detach_offer_001c2370(model, &pc) && !word(p + 0x15c4) && !word(data + 0x630) &&
    !item->initialization->item_attachment_owner && !gh_om_factory_release(&factory) &&
    !gh_scene_dynamic_release(&dynamic));
  gh_game_objects_destroy(objects);
  free(asset);
  gh_actor_motion_call release = {0};
  C(!gh_actor_motion_call_open_release_002a84a8(&release, &clip, clip.b.effect, clip.b.context) &&
    !gh_actor_motion_call_release_step_002a84a8(&release));
  model->motion_owner = previous;
  model->blend_globals = saved_blend;
  memcpy(p, saved, model->root.size);
  free(saved);
  C(!gh_enemy_se_banks_destroy(banks));
  gh_audio_registry_destroy(registry);
  puts(
      "PASS R101 actual Init-selected3C1: F8/FC offer, real item resource/Init/attach/Move, wrong owner/kind and no extra MT");
}
static void registered_ema3_retire_fixture(gh_disc *disc,const gh_enemy_ems_bindings *base,
 gh_room_state *room,const uint8_t *elf,size_t elf_bytes,const gh_enemy_retire_bindings *retire)
{
 size_t bytes=0;uint8_t *data=load(disc,"em/ema3.dat",&bytes);C(data);
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x2a3,data,bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x2a3,data,bytes));
 gh_enemy2a2_node_names names={0};C(!gh_enemy2a2_node_names_from_elf(&names,elf,elf_bytes));
 gh_enemy_ems_bindings bindings=*base;bindings.names_2a2=&names;
 bindings.actor.entry.room_objects=objects;
 gh_boot_work *work=bindings.actor.entry.work;
 const uint32_t flags=word((uint8_t *)work+0x5e4);
 const gh_game_mt random=bindings.actor.entry.init->random;
 put((uint8_t *)work+0x5e4,flags|0x20000000u);
 gh_em_resource_prefix prefix={.stage=5,.prefix_complete=1,.page=room->active,
   .spawn_cursor=room->active[8]};
 gh_enemy_ems *owner=NULL;uint32_t pc=0;int detail=0;
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,room,&bindings,&pc,&detail)&&owner);
 uint32_t prior_handle=0;
 for(unsigned stamp=16;stamp<=17;++stamp){
  unsigned physical=0;
  while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=stamp)++physical;
  C(physical<room->active[8]);uint8_t *row=room->active+12+physical*24;
  const uint8_t enabled=row[11];row[11]&=0x7f;
  /* Select a non3C8 outcome through the original Init draws, never
   * overwrite560 to make this test pass. */
  if (stamp == 16) {
    gh_game_mt candidate;
    unsigned seed;
    uint32_t timer, loot, bonus;
    for (seed = 1; seed < 4096; seed++) {
      gh_game_mt_seed_0030f2b0(&candidate, seed);
      C(!gh_game_mt_next_0030f348(&candidate, &timer) && !gh_game_mt_next_0030f348(&candidate, &loot) &&
        !gh_game_mt_next_0030f348(&candidate, &bonus));
      if ((loot & 15u) < 7u && (bonus & 7u))
        break;
    }
    C(seed < 4096);
    gh_game_mt_seed_0030f2b0(&bindings.actor.entry.init->random, seed);
  }
  gh_enemy_ems_set_call set={0};gh_game_title_player *actor=NULL;
  const gh_scene_placement_status made=gh_enemy_ems_set_002952d0(owner,&set,(int)stamp,&actor,&pc);
  row[11]=enabled;
  if(made)fprintf(stderr,"EMA3 factory%u status%u pc%X stage%u\n",stamp,made,pc,set.stage);
  C(!made&&actor);
  uint32_t handle=0;gh_enemy_ems_live live={0};
  C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
    !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy2a2&&live.model&&
    gh_enemy_ems_ema3_retirement_owner(owner,handle)&&
    word(actor->view.bytes+0x564)==0x2a7&&word(actor->view.bytes+0x214)==0x448ca0);
  if(prior_handle)C(handle!=prior_handle&&!gh_enemy_ems_ema3_retirement_owner(owner,prior_handle));
  const uint16_t hp=(uint16_t)(actor->view.bytes[0x54a]|(unsigned)actor->view.bytes[0x54b]<<8);
  C(hp>0);
  gh_enemy2a2_init *source=&live.enemy2a2->prefix;
  const gh_object_view resource=source->resource;
  check_ema3_turn_cue(live.model,&resource,0x30200,elf,elf_bytes);
  check_ema3_turn_cue(live.model,&resource,0x50000,elf,elf_bytes);
  if(stamp==16)ema3_nonfixed_offer(disc,owner,&live,handle,&bindings.actor,room,elf,elf_bytes);
  {
   uint8_t *p=actor->view.bytes;const uint32_t item=word(p+0x560);
   put(p+0x560,0x3c8);
   C(gh_enemy_entry_offer_carrier(live.model,handle)&&
     !gh_enemy_entry_offer_carrier(live.model,handle+1));
   p[0x1561]^=1;
   C(!gh_enemy_entry_offer_carrier(live.model,handle));
   p[0x1561]^=1;
   /* A stale node link must not detach a different owner's reward. */
   gh_room_pools *pools=live.model->pools;uint8_t bytes[0x690]={0};
   gh_om_object offer={.runtime_created=1,.runtime_kind=0x3c8,.registered=1};
   offer.view.bytes=bytes;offer.view.size=sizeof(bytes);
   gh_om_factory factory={.objects=&offer,.count=1,.capacity=1,.bound=1,
    .bindings={.pools=pools,.work=live.model->work}};
   gh_om_init_state init={.object=&offer,.item_attachment_owner=live.model};
   init.model=(gh_actor_model){.root=offer.view,.pools=pools,.native_identity=&init.model};
   offer.initialization=&init;
   C(!word(p+0x15c4)&&!gh_room_object_register(pools,&offer,&factory,GH_ROOM_OBJECT_OM,9,&offer.handle));
   put(p+0x15c4,offer.handle);put(bytes+0x630,handle+1);put(bytes+0x634,10);
   C(gh_enemy_detach_offer_001c2370(live.model,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
     word(p+0x15c4)==offer.handle&&init.item_attachment_owner==live.model);
   put(bytes+0x630,handle);
   C(!gh_enemy_detach_offer_001c2370(live.model,&pc)&&!pc&&!word(p+0x15c4)&&
     !word(bytes+0x630)&&!init.item_attachment_owner&&!bytes[0x660]&&
     !gh_enemy_detach_offer_001c2370(live.model,&pc)&&!gh_room_object_unregister(pools,offer.handle,&factory));
   put(p+0x560,0x3d0);
   C(gh_enemy_entry_offer_carrier(live.model,handle));
   put(p+0x560,0x3d2);
   C(!gh_enemy_entry_offer_carrier(live.model,handle));
   put(p+0x560,item);
  }
  /* At 286274, EMA3 goes straight to E0. Pause before 5D and prove
   * retries validate the same placement without consuming an MT draw. */
  {
   uint8_t *p=actor->view.bytes;
   const uint32_t old_action=word(p+0x2f4),held=word(p+0x15c4);
   const gh_game_mt prior=bindings.actor.entry.init->random;
   put(p+0x2f4,0x60000);put(p+0x15c4,0);
   gh_enemy_other_move idle={.stage=5};
   for(unsigned retry=0;retry<2;retry++){
    if(retry)++source->resource.source.generation;
    else p[0x1561]^=1;
    C(gh_enemy2a2_move_002856c0(&idle,live.enemy2a2,&actor->view)==GH_ACTOR_MOTION_UNSUPPORTED&&
      idle.frontier==0x285eb8);
    if(retry)--source->resource.source.generation;
    else p[0x1561]^=1;
    C(gh_enemy2a2_move_002856c0(&idle,live.enemy2a2,&actor->view)==GH_ACTOR_MOTION_UNSUPPORTED&&
      idle.frontier==0x2cba48&&idle.reaction_resource_offset==0xe0&&
      idle.sound_request.model==live.model&&idle.sound_request.actor==&actor->view&&
      idle.sound_request.bank==1&&idle.sound_request.program==0x5d&&word(p+0x2f4)==0x60000&&
      !memcmp(&prior,&bindings.actor.entry.init->random,sizeof(prior)));
   }
   put(p+0x2f4,old_action);put(p+0x15c4,held);
  }
  const gh_model_view script=live.model->script;
  const gh_game_mt before=bindings.actor.entry.init->random;
  for(unsigned bad=0;bad<5;++bad){
   if(bad==0)live.model->native_identity=NULL;
   if(bad==1)++source->resource.source.generation;
   if(bad==2)source->resource.file_extent=0;
   if(bad==3)++live.model->script.bytes;
   if(bad==4)put(actor->view.bytes+0x564,0x2a2);
   gh_enemy_death_mark mark={0};
   C(!gh_enemy_ems_ema3_retirement_owner(owner,handle)&&
     gh_enemy_death_mark_00312708(&mark,owner,handle,retire->voices,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
     pc==0x312748&&!mark.stage&&!(word(actor->view.bytes+0x250)&0x80000000u));
   live.model->native_identity=live.model;source->resource=resource;live.model->script=script;
   put(actor->view.bytes+0x564,0x2a7);
  }
  /* Keep an issued item across the real cEms unlink, through both
   * registry passes and the virtual destructor. */
  gh_room_pools *offer_pools=live.model->pools;
  uint8_t offer_data[0x690]={0};
  gh_om_object active_offer={.runtime_created=1,.runtime_kind=0x3c8,.registered=1,
      .view={.bytes=offer_data,.size=sizeof(offer_data),.alias_f0=offer_data+0xf0}};
  gh_om_factory offer_factory={.objects=&active_offer,.count=1,.capacity=1,.bound=1,
      .bindings={.pools=offer_pools,.work=live.model->work}};
  gh_om_init_state offer_init={.object=&active_offer,.item_attachment_owner=live.model};
  offer_init.model=(gh_actor_model){.root=active_offer.view,.pools=offer_pools,.native_identity=&offer_init.model};
  active_offer.initialization=&offer_init;
  C(!gh_room_object_register(offer_pools,&active_offer,&offer_factory,GH_ROOM_OBJECT_OM,9,&active_offer.handle));
  put(actor->view.bytes+0x560,0x3c8);put(actor->view.bytes+0x15c4,active_offer.handle);
  put(offer_data+0x630,handle);put(offer_data+0x634,10);
  C(gh_enemy_entry_offer_attached(live.model,handle,active_offer.handle));
  gh_enemy_death_mark mark={0};
  C(!gh_enemy_death_mark_00312708(&mark,owner,handle,retire->voices,&pc)&&
    (word(actor->view.bytes+0x250)&0x80000002u)==0x80000002u);
  gh_enemy_manager_remove remove={0};int removed=0;
  C(!gh_enemy_ems_remove_00290770(owner,&remove,handle,retire->voices,&removed,&pc)&&removed&&
    gh_enemy_ems_ema3_retirement_owner(owner,handle));
  C(!gh_enemy_entry_offer_carrier(live.model, handle) &&
    gh_enemy_entry_offer_attached(live.model, handle, active_offer.handle) &&
    !gh_enemy_entry_offer_attached(live.model, handle, active_offer.handle + 1) &&
    !gh_enemy_entry_offer_attached(live.model, handle + 1, active_offer.handle) &&
    !gh_om_r101_item_follow_001c2378(&offer_init));
  gh_game_object_step trans={.live_bound=1,.live_objects={.resolve=ema3_retire_resolve,
    .context=owner,.elf=elf,.elf_bytes=elf_bytes}};
  int erased=0;
  C(!gh_object_live_trans_one_0030f650(&trans,bindings.actor.entry.pools,work,handle,&erased,&pc)&&!erased&&
    !gh_object_live_trans_one_0030f650(&trans,bindings.actor.entry.pools,work,handle,&erased,&pc)&&!erased&&
    (word(actor->view.bytes+0x250)&0xe0000000u)==0xe0000000u);
  gh_enemy_full_retirement call={0};
  const gh_actor_motion_status retired=gh_enemy_ems_retire_0030f8b0(owner,&call,handle,retire,&pc);
  const int still_owned=gh_enemy_ems_ema3_retirement_owner(owner,handle);
  const gh_scene_placement_status lookup=gh_enemy_ems_live_at(owner,handle,&live);
  const int unchanged=!memcmp(&before,&bindings.actor.entry.init->random,sizeof(before));
  fprintf(stderr,"EMA3 retire%u status%u pc%X stage%u dtor%u owner%d lookup%u MTsame%d\n",
    stamp,retired,pc,call.stage,call.destructor.stage,still_owned,lookup,unchanged);
  C(!retired&&call.stage==7&&!still_owned&&!lookup&&!live.actor&&!live.model&&unchanged);
  C(!offer_init.item_attachment_owner&&!word(offer_data+0x630)&&
    !gh_room_object_unregister(offer_pools,active_offer.handle,&offer_factory));
  prior_handle=handle;
  printf("PASS actual EMA3 stamp%u dep2A7 livingHP%u full mark/unlink/284A90/base/resource retirement; five typed-source rejects,0MT\n",stamp,hp);
 }
 C(!gh_enemy_ems_release_native(&owner,&pc));gh_game_objects_destroy(objects);free(data);
 put((uint8_t *)work+0x5e4,flags);bindings.actor.entry.init->random=random;
}
