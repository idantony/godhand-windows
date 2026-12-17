#include "game_ray_query.h"
#include "registered_landed_take_fixture.inc"

typedef struct {
 r103_md2_voice_rig rig;linked_voice_environment env;linked_voice_random random;
 gh_effect_create_bindings storage;uint32_t key;
} r101_landing_feedback;

static gh_actor_motion_status r101_landing_sound(void *context,const gh_motion_sound_request *q,
 uint32_t *handle,uint32_t *pc)
{
 r101_landing_feedback *c=context;
 if(c->key||q->bank||q->program!=0x115||!gh_ems_landing_owner(q->model,q->actor,0x361))
  return GH_ACTOR_MOTION_ARGUMENT;
 if(gh_se_voice_request_attached_sequence(c->rig.voices,c,q,q->model,-1,0,q->program,0,0,
   linked_voice_probe,&c->env,linked_voice_draw,&c->random,&c->key,q)){
  *pc=gh_se_voice_frontier(c->rig.voices);return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 *handle=c->key;*pc=0;return GH_ACTOR_MOTION_OK;
}

static gh_object_step_status r101_landing_effect(void *context,gh_effect_create_call *call,
 const gh_actor_model *model,uint32_t *pc)
{
 r101_landing_feedback *c=context;
 if(!c->key||model!=c->storage.model||call->request.bank||call->request.index!=0x2d||
    !gh_ems_landing_owner(model,call->request.actor,0x361))return GH_OBJSTEP_ARGUMENT;
 if(gh_game_effect_create_00306528(call,&c->storage)||!call->complete||call->row!=2){
  *pc=call->frontier;return GH_OBJSTEP_UNSUPPORTED;
 }
 *pc=0;return GH_OBJSTEP_OK;
}

/* A second EMS actor picks up the same released object. The room slot
 * and motion model survive. No additional 30FA98 or 1C9268 is issued. */
static int check_r101_transfer(gh_enemy_ems *owner,gh_enemy_actor *old,gh_enemy_actor *receiver,gh_enemy_weapon_init *item)
{
 CHECK(owner&&receiver&&old!=receiver&&item&&item->weapon);
 const unsigned handle=item->weapon->handle;
 gh_actor_model *parent=&receiver->entry.initialize.model.model;
 const unsigned borrowed=parent->external_borrowers;
 gh_enemy_ems_live live;
 const gh_enemy_timers saved=receiver->timers;
 uint8_t *q=item->model.root.bytes,*e=receiver->entry.object.view.bytes;
 const uint8_t side=e[0x17c3];
 CHECK(gh_registered_em03_loose361(&old->entry,item)&&!saved.held&&!saved.loose&&
       !gh_enemy_ems_live_at(owner,handle,&live)&&live.weapon==item&&live.model==&item->model);
 const unsigned source_row=live.physical_row;
 for(unsigned row=0x380;row<=0x388;row+=8)
  CHECK(!check_registered_landed_take(owner,receiver->entry.b.init,receiver->entry.request.entry_number,row));
 e[0x17c3]=1;
 q[0x664]=0;
 CHECK(gh_enemy_ems_pickup_0026ab20(owner,receiver,handle)&&!receiver->timers.held&&old->timers.loose);
 q[0x664]=1;
 ++item->weapon->loose_source_handle;
 CHECK(gh_enemy_ems_pickup_0026ab20(owner,receiver,handle)&&!receiver->timers.held&&old->timers.loose);
 --item->weapon->loose_source_handle;
 CHECK(gh_enemy_ems_pickup_0026ab20(owner,receiver,handle+1)&&
       parent->external_borrowers==borrowed&&!receiver->timers.held&&old->timers.loose);
 /* Stop after 1CF160 has changed the parent. A retry must still
  * resolve the same allocation and must not add a second borrower. */
 const uint32_t blend=word(q+0x27c);
 memcpy(q+0x27c,&(uint32_t){0x7fc00000},4);
 int rc=gh_enemy_ems_pickup_0026ab20(owner,receiver,handle);
 if(receiver->timers.frontier!=0x149eb8)fprintf(stderr,"OM361 pause pc%X rc%d stage%u\n",
    receiver->timers.frontier,rc,item->attach_stage);
 CHECK(rc&&receiver->timers.frontier==0x149eb8&&item->attach_stage==3&&
       !old->timers.loose&&gh_enemy_timers_held_weapon(&receiver->timers)==item&&
       parent->external_borrowers==borrowed+1);
 CHECK(gh_enemy_ems_pickup_0026ab20(owner,receiver,handle)&&item->attach_stage==3&&
       receiver->timers.frontier==0x149eb8&&parent->external_borrowers==borrowed+1);
 memcpy(q+0x27c,&blend,4);
 rc=gh_enemy_ems_pickup_0026ab20(owner,receiver,handle);
 if(rc)fprintf(stderr,"OM361 transfer pc%X rc%d dep%X state%X flags%X slot%u\n",
    receiver->timers.frontier,rc,word(e+0x564),word(q+0x2f4),word(q+0x250),source_row);
 CHECK(!rc&&!old->timers.loose&&!old->timers.held&&gh_enemy_timers_held_weapon(&receiver->timers)==item);
 CHECK(!gh_enemy_ems_live_at(owner,handle,&live)&&live.weapon==item&&live.physical_row!=source_row&&
       !gh_registered_em03_released361(&old->entry)&&!item->weapon->loose_model&&!item->weapon->loose_source_handle&&
       !q[0x664]&&word(q+0x2f4)==0x100&&word(q+0x604)==10&&
       item->attach_stage==5&&item->model.external_parent==parent&&item->model.external_owner==item);
 CHECK(!gh_enemy_ems_pickup_0026ab20(owner,receiver,handle)&&parent->external_borrowers==borrowed+1);
 e[0x17c3]=side;
 puts("PASS R101 released OM361 retains its handle during pickup by another EMS actor");
 return 0;
}

static int check_r101_attached_landing(gh_enemy_ems *owner,gh_enemy_actor *old,gh_enemy_actor *receiver,
 gh_disc *disc,const gh_bundle *room,gh_enemy_weapon_init *child)
{
 gh_actor_model *model=&child->model;gh_enemy_weapon *item=child->weapon;
 uint8_t *p=model->root.bytes;gh_game_init_state *init=item->bindings.init;
 const gh_game_mt before=init->random;gh_game_mt after=before;uint32_t draw=0;
 r101_landing_feedback feedback={0};gh_enemy_other_move move={0};
 gh_om_frame_runtime runtime={.init=init,.scene_tables=child->actors,.context=&feedback};
 item->resource.source.generation++;
 CHECK(gh_enemy363_ground_move_001c9860(&move,child,&runtime)&&!move.stage);
 item->resource.source.generation--;
 CHECK(!gh_enemy363_ground_move_001c9860(&move,child,&runtime)&&move.original_returned&&
    p[0x2f6]==1&&!memcmp(&init->random,&before,sizeof(before)));
 /* Advance the actual dropped model to its first contact. Suspend both
  * direct callbacks before accepting the published ground phase. */
 for(unsigned i=0;i<120;i++){
  move=(gh_enemy_other_move){0};
  if(gh_enemy363_ground_move_001c9860(&move,child,&runtime))break;
  CHECK(move.original_returned&&p[0x2f6]==1);
 }
 if(move.frontier!=0x2cba48)fprintf(stderr,"row 361 ground pc%X state%X speed%X rate%X\n",move.frontier,word(p+0x2f4),word(p+0x630),word(p+0x5a8));
 CHECK(move.frontier==0x2cba48&&move.ground_phase==3&&!word(p+0x630)&&
    gh_ems_landing_owner(model,&item->object.view,0x361)==item&&!gh_ems363_landing_owner(model,&model->root));
 CHECK(!r103_md2_voice_open(&feedback.rig,disc,model));
 gh_motion_sound_request wrong=move.sound_request;wrong.program=0x11e;uint32_t key=0;
 CHECK(gh_se_voice_request_attached_sequence(feedback.rig.voices,&feedback,&wrong,model,-1,0,
    wrong.program,0,0,linked_voice_probe,&feedback.env,linked_voice_draw,&feedback.random,&key,&wrong)&&
    !key&&!feedback.random.calls&&!model->sound_borrowers);
 runtime.break_sound=r101_landing_sound;
 CHECK(gh_enemy363_ground_move_001c9860(&move,child,&runtime)&&move.frontier==0x306528&&move.ground_phase==4&&
    feedback.key&&!feedback.random.calls&&!memcmp(&before,&init->random,sizeof(before)));
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(
    effects,esp,0x100180,emit,0x26060,core,core_size,room));
 feedback.storage=(gh_effect_create_bindings){.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,
    .emitters=emit,.emitter_bytes=0x26060},.work=item->bindings.work,.model=model,.random=&init->random};
 runtime.create_effect=r101_landing_effect;
 CHECK(!gh_enemy363_ground_move_001c9860(&move,child,&runtime)&&move.original_returned&&
    p[0x2f6]==2&&!gh_game_mt_next_0030f348(&after,&draw)&&word(emit+0x220)==draw&&
    !memcmp(&init->random,&after,sizeof(after)));
 gh_effect_emitter_view root,part;
 CHECK(!gh_effect_create_emitter_at(effects,0,&root)&&!gh_effect_create_emitter_at(effects,1,&part));
 item->resource.source.generation++;
 CHECK(gh_se_voice_update(feedback.rig.voices)&&!gh_effect_registered_object_root_emitter_is_bound(effects,&root)&&
    !gh_effect_registered_object_emitter_is_bound(effects,&part));
 item->resource.source.generation--;
 gh_sound_span sample,tail;
 CHECK(!gh_audio_sample_at(feedback.rig.registry,0,136,&sample,&tail)&&sample.size==16);
 /* Keep the sample offset valid while checking the exact rate guard. */
 uint8_t *rate=(uint8_t *)sample.data+4;*rate^=1;
 CHECK(gh_se_voice_update(feedback.rig.voices));*rate^=1;
 gh_se_voice_info info;
 CHECK(!gh_se_voice_update(feedback.rig.voices)&&!gh_se_voice_query(feedback.rig.voices,feedback.key,&info)&&
    info.native_voice&&!info.pending&&info.frames&&info.sample_slot==136&&info.program==0x115&&
    gh_effect_registered_object_root_emitter_is_bound(effects,&root)&&gh_effect_registered_object_emitter_is_bound(effects,&part));
 const unsigned handle=item->handle;
 const unsigned borrowed=receiver->entry.initialize.model.model.external_borrowers;
 const gh_enemy_timers previous=receiver->timers;
 CHECK(!check_r101_transfer(owner,old,receiver,child)&&!gh_ems_landing_owner(model,&model->root,0x361));
 CHECK(!gh_se_voice_update(feedback.rig.voices)&&!gh_se_voice_query(feedback.rig.voices,feedback.key,&info)&&
    info.native_voice&&info.program==0x115&&gh_effect_registered_object_root_emitter_is_bound(effects,&root)&&
    gh_effect_registered_object_emitter_is_bound(effects,&part));
 item->resource.source.generation++;
 CHECK(gh_se_voice_update(feedback.rig.voices)&&!gh_effect_registered_object_root_emitter_is_bound(effects,&root)&&
    !gh_effect_registered_object_emitter_is_bound(effects,&part));
 item->resource.source.generation--;
 CHECK(!gh_se_voice_abort_attached_owner(feedback.rig.voices,&feedback)&&!model->sound_borrowers&&
    !r103_md2_voice_close(&feedback.rig));
 gh_effect_create_forget_on_owner_destroy(effects);free(esp);free(emit);free(core);free(effects);
 gh_enemy_ems_live live;
 CHECK(!gh_enemy_timers_release_native(&receiver->timers)&&receiver->entry.initialize.model.model.external_borrowers==borrowed&&
       !gh_enemy_ems_live_at(owner,handle,&live)&&!live.weapon);
 receiver->timers=previous;
 printf("PASS R101 OM361 1C9860 ground retries, real CORE115 sample136, EST2D root and child, one MT\n");
 return 0;
}
