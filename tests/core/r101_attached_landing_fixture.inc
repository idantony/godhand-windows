#include "game_ray_query.h"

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

static int check_r101_attached_landing(gh_disc *disc,const gh_bundle *room,gh_enemy_weapon_init *child)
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
 CHECK(!gh_se_voice_abort_attached_owner(feedback.rig.voices,&feedback)&&!model->sound_borrowers&&
    !r103_md2_voice_close(&feedback.rig));
 gh_effect_create_forget_on_owner_destroy(effects);free(esp);free(emit);free(core);free(effects);
 printf("PASS R101 OM361 1C9860 ground retries, real CORE115 sample136, EST2D root and child, one MT\n");
 return 0;
}
