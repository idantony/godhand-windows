/* Readable original waiting-state Move for verified R100 OM classes.
 * Patched SLUS_215.03; semantic host pointers replace raw644/634/414. */
#include "game_om_frame.h"
#include "game_om_break.h"
#include "../assets/elf_file_span.h"
#include "game_roulette.h"
#include "game_om_r301_em70_projectile.h"
#include "game_om3b3.h"
#include "game_om_card.h"
#include "game_om30e.h"
#include "game_om309.h"
#include "game_om3bb.h"
#include "game_om371.h"
#include "game_om3ea.h"
#include "game_om350.h"
#include "game_enemy_manager.h"
#include "game_om354.h"
#include "game_om3b5.h"
#include "game_actor_finish_model.h"
#include "game_player_frame.h"
#include "game_enemy_entry.h"
#include "game_om31a.h"
#include "game_om31f.h"
#include "game_om_box_lottery.h"
#ifdef GH_NATIVE_STARTUP_QA
#include <stdio.h>
#endif
#include "game_scene_at_geometry.h"
#include "game_om_fragments.h"
#include "game_actor_matrix.h"
#include "game_actor_axis_rotation.h"
#include "game_actor_two_bone.h"
#include "game_om041c.h"
#include "game_ol1b.h"
#include "game_model_texture_scroll.h"
#include "game_actor_model_nodes.h"
#include "game_om303.h"
#include "game_om339.h"
#include "game_om311.h"
#include "game_om307.h"
#include "game_om310.h"
#include "game_om322.h"
#include "game_om323.h"
#include "game_om346.h"
#include "game_om35d.h"
#include "game_om35a.h"
#include "game_om35ef.h"
#include "game_om359.h"
#include "game_player_root_delta.h"
#include "game_actor_motion_step.h"
#include "game_om382.h"
#include "game_om_r700_373_launch.h"
#include "game_event_actor_extra.h"
#include "game_event_player_reset.h"
#include "game_actor_external_parent.h"
#include "registered_em27_room363.h"
#include "frame_state.h"
#include "game_om_reaction.h"
#include "game_ray_query.h"
#include "game_player_targets.h"
#include "game_action_button_set.h"
#include "id_layout_rotation.h"
#include "sdk_rotation_trig.h"
#include "game_hitarea_frame.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t word(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static unsigned half(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static float number(const uint8_t*p){float n;memcpy(&n,p,4);return n;}
static void put(uint8_t*p,uint32_t n){memcpy(p,&n,4);}
static void sh(uint8_t*p,uint16_t n){memcpy(p,&n,2);}
static float add(float a,float b){volatile float n=a+b;return n;}
static float mul(float a,float b){volatile float n=a*b;return n;}
#ifdef GH_NATIVE_STARTUP_QA
#include <stdio.h>
#endif
static gh_object_step_status fail_at(gh_om_frame_state*s,uint32_t pc,uint32_t*f,gh_object_step_status e,unsigned line)
{
#ifdef GH_NATIVE_STARTUP_QA
 if(pc==0x1cf3a8&&s&&s->object&&s->object->initialization&&s->entry==0x1c9860&&
    s->object->view.bytes&&s->object->view.size>=0x608){
  const gh_om_object *o=s->object;
  const uint8_t *p=o->view.bytes;
  const gh_actor_model *child=&((gh_om382_state*)o->initialization)->common.model;
  const gh_actor_model *parent=child->external_parent;
  fprintf(stderr,"QA_OM_FOLLOW_STOP {\"line\":%u,\"handle\":%u,\"kind\":%u,\"runtime_kind\":%u,"
   "\"state\":%u,\"field600\":%u,\"index\":%u,\"external_index\":%u,\"same_owner\":%d",
   line,o->handle,o->source.type,o->runtime_kind,word(p+0x2f4),word(p+0x600),word(p+0x604),
   (unsigned)child->external_parent_index,child->external_owner==o);
  if(parent&&parent->root.bytes&&parent->root.size>=0x568){
   const uint8_t *a=parent->root.bytes;
   const gh_actor_motion *m=parent->motion_owner;
   fprintf(stderr,",\"parent_state\":%u,\"dependency\":%u,\"parent_kind\":%u",
           word(a+0x2f4),word(a+0x564),(unsigned)half(a+0x2fe));
   if(parent->root.size>=0x16c8)
    fprintf(stderr,",\"home_mode\":%u,\"stamp\":%u",word(a+0x16c4),half(a+0x640));
   if(m){
    const gh_actor_motion_invocation *c=&m->original_call;
    fprintf(stderr,",\"pickup_owner\":%d,\"bound\":%d,\"complete\":%d,\"valid\":%d,"
      "\"motion\":[%u,%u,%u,%u,%u],\"call_ready\":%d,\"call\":[%u,%u,%u,%u,%u]",
      gh_registered_exchanged_pickup_owner(parent->enemy_entry,m),m->bound,m->complete,m->sequence_valid,
      (unsigned)m->motion.offset,(unsigned)m->sequence_offset,m->start_frame_bits,(unsigned)m->blend_frames,
      (unsigned)m->flags,c->complete,(unsigned)c->motion_offset,(unsigned)c->candidate_offset,
      c->start_frame_bits,(unsigned)c->blend_frames,(unsigned)c->flags);
   }
  }
  fputs("}\n",stderr);
 }
 if(s&&s->factory&&s->object&&s->object->source.type==0x35d&&
    s->object->view.bytes&&s->object->view.size>=0xaf8){
  const gh_om_object *o=s->object;const uint8_t *p=o->view.bytes;
  const gh_boot_work *w=s->factory->bindings.work;
  const gh_title_player_view *player=s->environment_bound?s->environment.current_player:NULL;
  fprintf(stderr,"QA_OM35D_FRONTIER {\"source_line\":%u,\"pc\":%u,\"status\":%u,\"room\":%d,\"clock\":%u,"
    "\"handle\":%u,\"registered\":%u,\"factory_stage\":%u,\"runtime_created\":%u,\"source_index\":%u,\"source_key\":%llu,"
    "\"source_extra_key\":%llu,\"source_version\":%u,\"resource_kind\":%u,\"resource_bytes\":%zu,\"state\":%u,"
    "\"phase\":%u,\"special_phase\":%u,\"selection980\":%u,\"timer984\":%u,\"timer986\":%u,\"af0\":%u,\"af4\":%u,"
    "\"hp\":%u,\"flags5b0\":%u,\"rng_index\":%u,\"position_bits\":[%u,%u,%u],\"player_known\":%s,\"player_position_bits\":",
    line,pc,(unsigned)e,w?w->room:-1,w?word((const uint8_t*)w+0x210):0,o->handle,o->registered,o->stage,o->runtime_created,
    o->source.index,(unsigned long long)o->source.key,(unsigned long long)o->source.extra_key,o->source.version,o->resource.kind,o->resource.size,
    word(p+0x2f4),s->phase,s->special_phase,word(p+0x980),half(p+0x984),half(p+0x986),p[0xaf0],word(p+0xaf4),half(p+0x54a),word(p+0x5b0),
    s->runtime.init?s->runtime.init->random.index:0,o->view.alias_f0?word(o->view.alias_f0):0,o->view.alias_f0?word(o->view.alias_f0+4):0,o->view.alias_f0?word(o->view.alias_f0+8):0,player&&player->alias_f0?"true":"false");
  if(player&&player->alias_f0)fprintf(stderr,"[%u,%u,%u]",word(player->alias_f0),word(player->alias_f0+4),word(player->alias_f0+8));else fputs("null",stderr);
  fprintf(stderr,",\"activation_stage\":%u,\"sub_binding_stage\":%u,\"sub_part\":%d,\"sub_flags\":%u,\"sub_duration_bits\":%u,\"sub_offset_y_bits\":%u,\"sub_in_bits\":%u,\"sub_out_bits\":%u",
    s->om35d_activation_stage,s->sub_motion.stage,s->sub_motion.stage?s->sub_motion.part_index:-2,
    p[0x993],word(p+0x9c0),word(p+0xa24),word(p+0xac0),word(p+0xac4));
  fputs(",\"source_bytes\":\"",stderr);for(size_t i=0;o->source.bytes&&i<o->source.size;i++)fprintf(stderr,"%02x",o->source.bytes[i]);fputs("\"}\n",stderr);
 }
 if(s&&s->factory&&s->factory->bindings.work&&
    (pc==0x31d000||pc==0x291010||pc==0x30fa98||pc==0x30fe68)&&s->object&&s->object->view.bytes&&s->object->view.size>=0x5b4){
  const uint8_t *p=s->object->view.bytes;
  fprintf(stderr,"QA_R%03X_OM_FRONTIER {\"source_line\":%u,\"pc\":%u,\"handle\":%u,\"kind\":%u,\"runtime_kind\":%u,"
    "\"state\":%u,\"subtype\":%u,\"flags5b0\":%u,\"special_phase\":%u,\"drop_stage\":%u,\"selected_kind\":%u,\"rng_index\":%u,\"pity\":%u}\n",
    (unsigned)s->factory->bindings.work->room,line,pc,s->object->handle,s->object->source.type,s->object->runtime_kind,word(p+0x2f4),word(p+0x560),word(p+0x5b0),
    s->special_phase,s->box_item_drop.stage,s->box_item_drop.selected_kind,s->runtime.init?s->runtime.init->random.index:0,
    s->runtime.init?word(s->runtime.init->enemies+0x534):0);
 }
#else
 (void)line;
#endif
 s->frontier=pc;if(f)*f=pc;return e;
}
#define fail(s,pc,f,e) fail_at(s,pc,f,e,__LINE__)
uint32_t gh_om_half_bits_00156488(uint16_t n){uint32_t fraction=n&0x3ff,exponent=(n>>10)&31;if(!exponent){exponent=1;if(!fraction)exponent=UINT32_C(0xffffff90);else{do{fraction<<=1;exponent--;}while(!(fraction&0x400));fraction&=0x3ff;}}return ((uint32_t)n&0x8000)<<16|((exponent+0x70)<<23)|(fraction<<13);}
#include "game_om_card_flip.inc"
static int tutorial(const gh_om_object*o){return o&&o->runtime_created&&o->runtime_kind==0x3eb&&!o->source.bytes;}
static int r204_fire(const gh_om_object *o)
{
 return o&&o->runtime_created&&o->runtime_kind==0x3bb&&!o->source.bytes&&
   o->view.size==0x610&&o->view.original_vtable214==0x428b58&&
   word(o->view.bytes+0x214)==0x428b58&&half(o->view.bytes+0x2fe)==0x3bb;
}
static int r201_arm(const gh_om_object*o){return o&&o->runtime_created&&o->runtime_kind==0x359&&!o->source.bytes;}
static int parent35c(const gh_om_object *o)
{
 return o&&o->runtime_created&&o->runtime_kind==0x35c&&!o->source.bytes&&
   o->view.bytes&&o->view.size==0x630&&o->view.original_vtable214==0x427f48&&
   word(o->view.bytes+0x214)==0x427f48&&half(o->view.bytes+0x2fe)==0x35c;
}
static int om_b5(const gh_om_object *o)
{return o&&((!o->runtime_created&&o->source.type==0x3b5)||(o->runtime_created&&o->runtime_kind==0x3b6));}
static int catapult(const gh_om_object *o)
{
 return o&&o->runtime_created&&o->runtime_kind==0x3bd&&!o->source.bytes&&
     o->view.size==0x640&&o->view.original_vtable214==0x428c20;
}
static int mount(const gh_om_object *o){return o&&o->runtime_created&&o->runtime_kind==0x353&&!o->source.bytes;}
static int paper(const gh_om_object*o){return o&&o->runtime_created&&o->runtime_kind==0x376&&!o->source.bytes;}
static int devil_projectile(const gh_om_object *o)
{
 return o&&o->runtime_created&&o->runtime_kind==0x3be&&!o->source.bytes&&o->view.original_vtable214==0x4290c8;
}
static int em0f_throw(const gh_om_object *o)
{
 return o&&o->runtime_created&&o->runtime_kind==0x364&&!o->source.bytes&&o->view.original_vtable214==0x4282f0;
}
static int weapon(const gh_om_object *o)
{
  return o && (gh_om_r700_373_resource(o) || gh_om_r700_36a_resource(o) || gh_om_placed_weapon_kind(o->source.type) || paper(o) ||
               (o->runtime_created &&
                (o->runtime_kind == 0x36e || o->runtime_kind == 0x363 || o->runtime_kind == 0x365 ||
                 o->runtime_kind == 0x37a || o->runtime_kind == 0x37e || o->runtime_kind == 0x3b1 ||
                 o->runtime_kind == 0x3b8) &&
                !o->source.bytes));
}
static int r101_item(const gh_om_object *o)
{
 if(!o)return 0;
 if(gh_om_r500_rescue_ticket(o))return 1;
 if(gh_om_item_factory_class(o->runtime_kind))return gh_om_runtime_item_resource(o);
 if(o->runtime_created)return (o->initialization&&o->initialization->bindings&&
     o->initialization->bindings->work&&gh_om_currency_item(o,o->initialization->bindings->work->room))||
     gh_om_runtime_field_item(o->runtime_kind)||
     (o->runtime_kind==0x3da&&o->view.bytes&&o->view.size>=0x690&&(word(o->view.bytes+0x560)==0x905||word(o->view.bytes+0x560)==0xa5d||
      (o->initialization&&o->initialization->bindings&&o->initialization->bindings->work&&
       o->initialization->bindings->work->room==0x204&&word(o->view.bytes+0x560)==0x904)));
 return (o->source.type>=0x3d3&&o->source.type<=0x3d5)||(o->initialization&&o->initialization->bindings&&o->initialization->bindings->work&&
  gh_om_placed_item_class(o,o->initialization->bindings->work->room));
}
static int fragment_cylinders(const gh_om_object *o)
{
 return o&&(o->source.type==0x301||o->source.type==0x308||o->source.type==0x30b||o->source.type==0x30c||o->source.type==0x332);
}
static int fragments(const gh_om_object*o){return o&&(gh_om_fragment_profile_for(o->source.type)||o->source.type==0x303||o->source.type==0x304||o->source.type==0x305||o->source.type==0x317||o->source.type==0x318||o->source.type==0x319||o->source.type==0x31a||o->source.type==0x320||o->source.type==0x338||o->source.type==0x339);}
/* 18BF40 and 18CD48 perform the same +AC pickup. Once +5B0 bit 2
 * is set both Move callbacks dispatch to 1C7E30. Check the original
 * type and table together for pickup, carry and flight. */
uint32_t gh_om_carry_move_entry(const gh_title_player_view *view)
{
 if(!view||!view->bytes||view->size<0x9c0||
    word(view->bytes+0x214)!=view->original_vtable214)return 0;
 const unsigned type=half(view->bytes+0x2fe);
 if(type==0x309&&view->original_vtable214==0x4237e8)return 0x18b568;
 if(type==0x30a&&view->original_vtable214==0x4238d8)return 0x18c370;
 return 0;
}

/* 12B928 calls 1C8CB8. A hit releases the object vertically, with no
 * throw roll, target query, delayed gravity or attack activation. */
gh_object_step_status gh_om_carry_drop_0012b928(const gh_title_player_view *view,
 const gh_title_player_view *player,const gh_actor_part *part)
{
 if(!gh_om_carry_move_entry(view)||!view->alias_f0||!player||!player->alias_f0||
    view->alias_f0==player->alias_f0)return GH_OBJSTEP_ARGUMENT;
 uint8_t *p=view->bytes;
 if(!(word(p+0x5b0)&4u)||word(p+0x644)||!!p[0x2b4]!=!!part||
    (part&&(!part->bytes||!part->alias_d0)))return GH_OBJSTEP_UNSUPPORTED;
 float origin[3];
 memcpy(origin,player->alias_f0,sizeof(origin));
 for(unsigned i=0;i<3;i++)if(!isfinite(origin[i]))return GH_OBJSTEP_ARGUMENT;
 origin[1]=add(origin[1],1.6f);
 put(p+0x2f4,0x200);
 put(p+0x610,0);put(p+0x614,0x3d851eb8);put(p+0x618,0);put(p+0x644,0);
 if(part){
  memmove(part->alias_d0,p+0x630,12);
  memset(part->bytes+0x100,0,12);
 }
 memcpy(view->alias_f0,origin,12);
 memcpy(p+0x490,origin,12);
 return GH_OBJSTEP_OK;
}

/* Original base cOm35B and the 600-byte cOm58 share the complete
 * 1B76B0/1B76D8 model-update tail, without a derived hitarea prefix. */
static int r501_runtime(const gh_om_object *o)
{return o&&((o->runtime_created&&(o->runtime_kind==0x3b2||o->runtime_kind==0x427)&&!o->source.bytes)||gh_om_r204_book_owner(o));}
static int base_scenery(const gh_om_object *o)
{
  return o && !o->runtime_created &&
         (o->source.type == 0x416 || o->source.type == 0x358 || o->source.type == 0x35b ||
          o->source.type == 0x34e || o->source.type == 0x40b || o->source.type == 0x40f ||
          o->source.type == 0x41e);
}
static gh_om_init_state*common(const gh_om_frame_state*s);
/* Complete1B7EE0 wrapper called by349 after its shared fragmentMove. */
/* OL0E 172570. Both virtual +84 slots resolve to the +F0 position.
 * Fade out inside 15, reappear outside 18 and reverse a partial return
 * if the player comes back. 420EB0 holds the five substate entries. */
/*172850/420ED0: retain each completed original call on suspension.
 * Fragment groups1736A8/173638 remain explicit until their real model
 * bindings are recovered; never jump over them to a timer or removal. */
static gh_object_step_status r700_tower_break_groups(gh_om_frame_state *, uint32_t *);
static gh_object_step_status r700_tower_fragments_tick(gh_om_frame_state *, uint32_t *);
static gh_object_step_status r700_tower_break(gh_om_frame_state *s, uint32_t *f)
{
  gh_om_init_state *c = common(s);
  if (!c || gh_ol0e_registered_owner(&c->model, NULL) != s->object || !s->runtime_bound ||
      s->runtime.init != c->bindings->init)
    return fail(s, 0x172850, f, GH_OBJSTEP_ARGUMENT);
  uint8_t *p = s->object->view.bytes;
  const unsigned sub = p[0x2f5];
  if (sub == 0) {
    uint32_t pc = 0;
    if (!s->om35d_activation_stage) {
      s->activation_effect = (gh_effect_create_call){0};
      s->om35d_activation_stage = 1;
    }
    if (s->om35d_activation_stage == 1) {
      if (!s->runtime.create_effect)
        return fail(s, 0x306528, f, GH_OBJSTEP_UNSUPPORTED);
      if (!s->activation_effect.active) {
        const gh_effect_create_request request = {
            .bank = 1, .index = 0xb, .actor = &s->object->view, .mode = -1, .selector = -1};
        if (gh_effect_create_begin(&s->activation_effect, &request))
          return fail(s, 0x306528, f, GH_OBJSTEP_ARGUMENT);
      }
      gh_ol0e_state *tower = (gh_ol0e_state *)s->object->initialization;
      if (tower->pending_frame && tower->pending_frame != s)
        return fail(s, 0x306528, f, GH_OBJSTEP_ARGUMENT);
      tower->pending_frame = s;
      const gh_object_step_status status =
          s->runtime.create_effect(s->runtime.context, &s->activation_effect, &c->model, &pc);
      tower->pending_frame = NULL;
      if (status)
        return fail(s, pc ? pc : 0x306528, f, status);
      if (!s->activation_effect.complete)
        return fail(s, 0x306528, f, GH_OBJSTEP_CALLEE);
      s->om35d_activation_stage = 2;
    }
    if (s->om35d_activation_stage == 2) {
      if (!s->runtime.break_sound)
        return fail(s, 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
      s->break_sound = (gh_motion_sound_request){
          .model = &c->model, .actor = &s->object->view, .bank = 2, .program = 0x2e};
      uint32_t handle = 0;
      gh_ol0e_state *tower = (gh_ol0e_state *)s->object->initialization;
      if (tower->pending_frame && tower->pending_frame != s)
        return fail(s, 0x2cba48, f, GH_OBJSTEP_ARGUMENT);
      tower->pending_frame = s;
      const gh_actor_motion_status status =
          s->runtime.break_sound(s->runtime.context, &s->break_sound, &handle, &pc);
      tower->pending_frame = NULL;
      if (status)
        return fail(s, pc ? pc : 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
      s->om35d_activation_stage = 3;
    }
    if (s->om35d_activation_stage == 3) {
      if (!s->object->view.alias_f0)
        return fail(s, 0x172904, f, GH_OBJSTEP_ARGUMENT);
      const float height = number((const uint8_t *)s->object->view.alias_f0 + 4);
      if (!isfinite(height))
        return fail(s, 0x17290c, f, GH_OBJSTEP_ARGUMENT);
      memcpy(p + 0xd9c, &height, 4);
      s->om35d_activation_stage = 4;
    }
    return r700_tower_break_groups(s, f);
  }
  if (sub == 2 || sub == 4) {
    const int16_t count = (int16_t)((uint16_t)half(p + 0xd94) - 1u);
    if (sub == 4 && count <= 0 && word(p + 0x604))
      return fail(s, 0x1fd668, f, GH_OBJSTEP_UNSUPPORTED);
    sh(p + 0xd94, (uint16_t)count);
    if (count <= 0) {
      p[0x2f5] = (uint8_t)(sub == 2 ? 3 : 5);
      p[0x2f6] = p[0x2f7] = 0;
      if (sub == 4)
        sh(p + 0xd94, 15);
    }
    return GH_OBJSTEP_OK;
  }
  if (sub == 5) {
    const int16_t count = (int16_t)((uint16_t)half(p + 0xd94) - 1u);
    sh(p + 0xd94, (uint16_t)count);
    const float opacity = (float)count / 15.0f;
    memcpy(p + 0x24c, &opacity, 4);
    if (count <= 0) {
      p[0x2f5] = 6;
      p[0x2f6] = p[0x2f7] = 0;
    }
    return GH_OBJSTEP_OK;
  }
  if (sub == 6) {
    p[0x2f4] = 3;
    p[0x2f5] = p[0x2f6] = p[0x2f7] = 0;
    return GH_OBJSTEP_OK;
  }
  if (sub == 1 || sub == 3)
    return r700_tower_break_groups(s, f);
  return fail(s, 0x172850, f, GH_OBJSTEP_UNSUPPORTED);
}

static gh_object_step_status r700_tower_fade(gh_om_frame_state *s,uint32_t *f)
{
 const gh_title_player_view *pl=s->environment.current_player;
 const gh_title_player_view *om=&s->object->view;
 if(!s->environment_bound||!s->environment.player_binding_known||!pl||!pl->alias_f0||!om->alias_f0)
  return fail(s,0x2db6b0,f,GH_OBJSTEP_UNSUPPORTED);
 uint8_t *p=om->bytes;
 float squared=0;
 for(unsigned i=0;i<3;i++){
  const float d=add(number(pl->alias_f0+4*i),-number(om->alias_f0+4*i));
  squared=add(squared,mul(d,d));
 }
 if(!isfinite(squared))return fail(s,0x1f7e28,f,GH_OBJSTEP_UNSUPPORTED);
 const float distance=sqrtf(squared);
 const float ratio=distance>15.0f?1.0f:distance>5.0f?add(distance,-5.0f)/10.0f:0.0f;
 int16_t counter=(int16_t)half(p+0xd94);
 const int lower=(int)mul(add(1.0f,-ratio),60.0f)+1;
 if(counter<lower)counter=(int16_t)lower;
 const unsigned original=p[0x2f5];
 unsigned next=original;
 if(original<=1){
  next=1;
  if(distance<15.0f){counter=0;next=2;}
 }else if(original==2||original==4){
  counter=(int16_t)((uint16_t)counter+1u);
  const float step=(float)counter/60.0f;
  float opacity=fminf(ratio,original==2?add(1.0f,-step):step);
  if(counter>60){opacity=original==2?0.0f:1.0f;next=original==2?3:1;}
  if(original==4&&distance<15.0f){counter=(int16_t)(60-counter);next=2;}
  memcpy(p+0x24c,&opacity,sizeof(opacity));
 }else if(original==3){
  put(p+0x24c,0);
  if(distance>18.0f){counter=0;next=4;}
 }
 memcpy(p+0xd94,&counter,sizeof(counter));
 if(next!=original){p[0x2f5]=(uint8_t)next;p[0x2f6]=p[0x2f7]=0;}
 return GH_OBJSTEP_OK;
}

static gh_object_step_status r201_object_prompt(gh_om_frame_state *s,float radius_squared,uint32_t *f)
{
 const gh_om_init_state *c=common(s);
 const uint8_t *p=s->object->view.bytes;
 if(word(p+0x5b0)&2u)return GH_OBJSTEP_OK;
 if(!s->environment_bound||!s->environment.player_binding_known||!s->environment.current_player)
  return fail(s,0x2db6b0,f,GH_OBJSTEP_UNSUPPORTED);
 const gh_title_player_view *player=s->environment.current_player;
 if(!player->bytes||player->size<0x108||!player->alias_f0)return fail(s,0x2db6b0,f,GH_OBJSTEP_ARGUMENT);
 const gh_player_target_bindings bindings={.elf=c->bindings->elf,.elf_bytes=c->bindings->elf_bytes,
  .pools=s->factory->bindings.pools,.player=player};
 const gh_player_target target={.handle=s->handle,.view=s->object->view};
 float origin[3],from[3];uint32_t pc=0;
 if(r201_arm(s->object)){
  gh_scene_placement_status e=gh_om359_target_position_001aa058((gh_om359_state*)s->object->initialization,player,origin);
  if(e)return fail(s,c->frontier?c->frontier:0x1aa058,f,GH_OBJSTEP_UNSUPPORTED);
 }else if(s->object->source.type==0x41b){
  if(gh_ol1b_target_position_0017b568((gh_om303_state*)s->object->initialization,origin,&pc))return fail(s,pc?pc:0x17b568,f,GH_OBJSTEP_UNSUPPORTED);
 }else if(gh_player_throw_target_position(&bindings,&target,origin,&pc))return fail(s,pc?pc:0x1b7ee0,f,GH_OBJSTEP_UNSUPPORTED);
 memcpy(from,player->alias_f0,12);float squared=0;
 for(unsigned i=0;i<3;i++){const float delta=add(from[i],-origin[i]);squared=add(squared,mul(delta,delta));}
 if(!isfinite(squared))return fail(s,0x1f7e28,f,GH_OBJSTEP_UNSUPPORTED);
 if(squared>=radius_squared)return GH_OBJSTEP_OK;
 int inside=0;
 if(gh_player_target_inside_arc_002da2d0(c->bindings->elf,c->bindings->elf_bytes,from,origin,
      number(player->bytes+0x104),0x1.4f1a6cp+0f,&inside,&pc))return fail(s,pc?pc:0x2da2d0,f,GH_OBJSTEP_UNSUPPORTED);
 if(!inside)return GH_OBJSTEP_OK;
 if(!s->runtime_bound||!s->runtime.action_buttons)return fail(s,0x1f7858,f,GH_OBJSTEP_UNSUPPORTED);
 const gh_action_set_request request={.priority=3,.life=0x1b,.unknown20=0x12};
 int emitted;unsigned index;
 if(gh_action_button_set_001f7858(s->runtime.action_buttons,&request,&emitted,&index,&pc))
  return fail(s,pc?pc:0x1f7858,f,GH_OBJSTEP_CALLEE);
 return GH_OBJSTEP_OK;
}
static gh_object_step_status r201_tree_prompt(gh_om_frame_state*s,uint32_t*f){return r201_object_prompt(s,4.0f,f);}
static int ol10_19(const gh_om_object *o){return o&&(o->source.type==0x410||o->source.type==0x419||o->source.type==0x41a||o->source.type==0x41f||o->source.type==0x42e);}
static int simple(const gh_om_object*o){return o&&(ol10_19(o)||o->source.type==0x411||o->source.type==0x30a||o->source.type==0x310||o->source.type==0x33f||o->source.type==0x309||o->source.type==0x325);}
static int plain(const gh_om_object*o){return o&&(gh_om_simple_box_kind(o->source.type)||o->source.type==0x30e||o->source.type==0x324||o->source.type==0x326);}
static int ol12_pair(const gh_om_object *o){return o&&(o->source.type==0x412||o->source.type==0x413);}
static int segments(const gh_om_object*o){return o&&(ol12_pair(o)||o->source.type==0x322||o->source.type==0x323||o->source.type==0x346);}
static int door(const gh_om_object*o){return o&&(o->source.type==0x300||o->source.type==0x30f||o->source.type==0x313||o->source.type==0x331||o->source.type==0x333||o->source.type==0x314||o->source.type==0x354||o->source.type==0x420||o->source.type==0x42d||o->source.type==0x423||o->source.type==0x428);}
static gh_om_init_state *common(const gh_om_frame_state *s)
{
  gh_om_object *o = s->object;
  if (!o)
    return NULL;
  if (o->source.type == 0x3ea || o->source.type == 0x42b || o->source.type == 0x42c)
    return o->initialization;
  if (gh_om3b3_resource(o) || r501_runtime(o) || (o->runtime_created && (o->runtime_kind == 0x350 || o->runtime_kind == 0x371)) ||
      om_b5(o) || tutorial(o) || gh_om_card_resource(o) || mount(o) || catapult(o) || r204_fire(o) || parent35c(o) || r201_arm(o))
    return o->initialization;
  if (devil_projectile(o))
    return &((gh_om3be_state *)o->initialization)->common;
  if (em0f_throw(o))
    return &((gh_om364_state *)o->initialization)->common;
  if (weapon(o))
    return &((gh_om382_state *)o->initialization)->common;
  if (o->source.type == 0x421 || o->source.type == 0x422 || o->source.type == 0x426 ||
      o->source.type == 0x429 || o->source.type == 0x40e || o->source.type == 0x3b0 ||
      o->source.type == 0x41b || o->source.type == 0x425 || o->source.type == 0x31f || door(o) ||
      r101_item(o) || o->source.type == 0x351 || o->source.type == 0x355 || o->source.type == 0x356 ||
      base_scenery(o) || o->source.type == 0x35a || o->source.type == 0x34f || o->source.type == 0x35e ||
      o->source.type == 0x35f || o->source.type == 0x40a || o->source.type == 0x40d ||
      o->source.type == 0x41d || o->source.type == 0x424)
    return o->initialization;
  if (o->source.type == 0x41c || o->source.type == 0x357 || o->source.type == 0x40c ||
      o->source.type == 0x430)
    return &((gh_om041c_state *)o->initialization)->common;
  if (o->source.type == 0x35d)
    return &((gh_om35d_state *)o->initialization)->common;
  if (o->source.type == 0x307)
    return &((gh_om307_state *)o->initialization)->common;
  if (o->source.type == 0x311)
    return &((gh_om311_state *)o->initialization)->common;
  if (o->source.type == 0x310)
    return &((gh_om310_state *)o->initialization)->base.common;
  if (o->source.type == 0x322)
    return &((gh_om322_state *)o->initialization)->common;
  if (o->source.type == 0x323)
    return &((gh_om323_state *)o->initialization)->common;
  if (o->source.type == 0x346 || ol12_pair(o))
    return &((gh_om346_state *)o->initialization)->common;
  return fragments(o) || simple(o) || plain(o) || fragment_cylinders(o)
             ? &((gh_om303_state *)o->initialization)->common
             : NULL;
}
static int prop_four_states(const gh_om_object *o)
{
  return (simple(o) && o->source.type != 0x310) || (fragment_cylinders(o) && o->source.type != 0x308);
}

/* Original member descriptors are {this adjustment / slot, function}.
 * Move uses four descriptors before the vtable. The segmented and rock
 * variants have six extra words between that table and the vtable.
 * Plain boxes delegate to the same 1BFB80 base implementation. */
static uint32_t state_entry(const gh_om_frame_state *s, unsigned index)
{
  const gh_om_object *o = s->object;
  const gh_om_init_state *init = common(s);
  const gh_om_initializer_bindings *b = init ? init->bindings : NULL;
  if (index >= 4 || !b || !b->elf)
    return 0;
  const uint32_t vt = o->view.original_vtable214;
  const uint32_t distance = segments(o) || o->source.type == 0x307 || o->source.type == 0x310 ? 56 : 32;
  if (vt < distance || vt > UINT32_MAX - 0x58 || word(o->view.bytes + 0x214) != vt)
    return 0;
  const uint8_t *move = gh_elf_file_span(b->elf, b->elf_bytes, vt + 0x54, 4);
  if (!move || gh_elf_le32(move) != s->entry)
    return 0;
  const uint32_t table = plain(o) ? 0x4297b8 : vt - distance;
  const uint8_t *item = gh_elf_file_span(b->elf, b->elf_bytes, table + 8 * index, 8);
  if (!item || gh_elf_le32(item) != 0xffff0000u)
    return 0;
  return gh_elf_le32(item + 4);
}
gh_object_step_status gh_om_frame_contacts_001bd430(gh_om_frame_state*s,uint32_t*f){
 if(f)*f=0;if(!s||!s->bound)return GH_OBJSTEP_ARGUMENT;gh_om_init_state*c=common(s);gh_om_object*o=s->object;
 if(!door(o)||!c||!c->geometry_state.complete||c->geometry_state.object!=o||!o->view.bytes||o->view.size<0x648)return fail(s,0x1bd430,f,GH_OBJSTEP_UNSUPPORTED);
 uint8_t*p=o->view.bytes;struct gh_scene_dynamic_box*box=c->geometry_state.box;
 if(!box){sh(p+0x630,0);put(p+0x634,0);s->contact634=NULL;return GH_OBJSTEP_OK;}
 gh_scene_dynamic_box_view view;if(gh_scene_dynamic_box_view_at(c->geometry_state.owner,box,&view))return fail(s,0x1bd43c,f,GH_OBJSTEP_CALLEE);
 uint32_t count=word(view.bytes+0x54);if(count>8)return fail(s,0x1bd454,f,GH_OBJSTEP_UNSUPPORTED);
 const gh_title_player_view*selected=NULL;
 if(!count){sh(p+0x630,0);put(p+0x634,0);s->contact634=NULL;}
 else for(unsigned i=0;i<count;i++){
  const gh_title_player_view*a=NULL;if(gh_scene_dynamic_sphere_contact_at(c->geometry_state.owner,box,i,&a)||!a||!a->bytes||a->size<0x300)return fail(s,0x1bd468,f,GH_OBJSTEP_UNSUPPORTED);
  unsigned kind=half(a->bytes+0x2fe);if((kind>=0x100&&kind<0x1ff)||(kind>=0x200&&kind<0x300)){selected=a;break;}
 }
 if(selected){sh(p+0x630,(uint16_t)(half(p+0x630)+1));put(p+0x634,0);s->contact634=selected;}
 if(gh_scene_dynamic_contacts_clear_001bd430(c->geometry_state.owner,box))return fail(s,0x1bd4e8,f,GH_OBJSTEP_CALLEE);return GH_OBJSTEP_OK;
}
/* A live exchanged enemy may retain this original borrowed weapon after
 * leaving the pickup animation. Verify the SAME current C1, not a state tag. */
static int exchanged_weapon_follow_parent(const gh_actor_model *model,const gh_om_object *object)
{
 if(!model)return 0;
 const gh_actor_motion *m=model->motion_owner;
 if(!m||!m->bound||!m->complete||!m->sequence_valid)return 0;
 if(!gh_registered_exchanged_pickup_owner(model->enemy_entry,m)&&
    (!object||gh_registered_em27_home363(model,&object->view)!=object))return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 return c->complete&&c->model==model&&c->work==model->work&&c->resource==m->b.resource&&
  c->resource_bytes==m->b.resource_bytes&&c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
  c->start_frame_bits==m->start_frame_bits&&c->blend_frames==m->blend_frames&&c->flags==m->flags;
}
/* R304 REL1D4 only constructs OM353. Before its virtual Init the rate
 * walk at 14E4D0 ends at a null first node. Retain the common Move tail. */
int gh_om_pending_mount(const gh_om_object *o,const gh_boot_work *w)
{
 if(!mount(o)||!w||w->room!=0x304||o->stage!=4||o->initialization||!o->acquired||
    !o->view.bytes||o->view.size<0x616||o->view.original_vtable214!=0x4275c8||
    !o->view.alias_f0||!o->resource.bytes||o->resource.kind!=0x353)return 0;
 const uint8_t *p=o->view.bytes;
 return word(p+0x214)==0x4275c8&&half(p+0x2fe)==0x353&&!word(p+0x2f4)&&
    !word(p+0x25c)&&!p[0x2b1]&&!p[0x2b4]&&!p[0x615]&&!word(p+0x5b0)&&!(word(p+0x5b8)&~0x10u)&&
    o->resource_manager&&o->resource.file_extent_known&&
    !gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent)&&
    !memcmp(p+0x490,o->view.alias_f0,12)&&!memcmp(p+0x5d0,p+0x100,12);
}
static gh_object_step_status bind(gh_om_frame_state*s,const gh_om_factory*f,const gh_object_move_request*q,const gh_boot_work*w,uint32_t*pc){
 if(!s||!f||!f->bound||!q||!w||f->bindings.work!=w)return GH_OBJSTEP_ARGUMENT;
 gh_om_object*o=NULL;for(size_t i=0;i<f->count;i++)if(f->objects[i].handle==q->handle){o=f->objects+i;break;}
 void*registered=NULL;if(!o||!o->registered||(!o->initialization&&!gh_om_pending_mount(o,w))||!o->view.bytes||o->view.size<0x600||q->actor.bytes!=o->view.bytes||q->actor.size!=o->view.size||q->this_delta||gh_room_object_lookup(f->bindings.pools,q->handle,GH_ROOM_OBJECT_OM,f,&registered)||registered!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(gh_om_item_factory_class(o->runtime_kind)&&!gh_om_runtime_item_resource(o))return fail(s,0x1c0378,pc,GH_OBJSTEP_ARGUMENT);
 if (r501_runtime(o)) {
   const gh_actor_model *m = &o->initialization->model;
   const unsigned kind = o->runtime_kind;
   const uint32_t vt = kind == 0x3b2 ? 0x428650u : 0x428a20u;
   if ((w->room != 0x501 && !(w->room == 0x301 && kind == 0x3b2 && o->cannon3b2_factory == f) &&
        !((w->room == 0x104 || w->room == 0x204 || w->room == 0x500) && gh_om_r204_book_owner(o) == f)) ||
       o->stage != 4 || o->runtime_resource_id != 0xffff || !o->acquired ||
       o->view.size != (kind == 0x3b2 ? 0x770u : 0x600u) || o->initialization->stage != 3 ||
       o->view.original_vtable214 != vt || word(o->view.bytes + 0x214) != vt ||
       half(o->view.bytes + 0x2fe) != kind || m->native_identity != m || !m->ready || !m->parts_ready ||
       m->root.bytes != o->view.bytes || m->root.alias_f0 != o->view.alias_f0 || m->work != w ||
       m->pools != f->bindings.pools || !o->resource_manager || !o->resource.file_extent_known ||
       o->resource.file_extent > o->resource.size ||
       gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                       o->resource.file_extent))
     return fail(s, 0x30f15c, pc, GH_OBJSTEP_ARGUMENT);
 }
 if(gh_om3b3_resource(o)&&gh_om3b3_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(om_b5(o)){
  const gh_actor_model *m=&o->initialization->model;
  if(gh_om3b5_registered_owner(m,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 /* Original18F0A0/192198 enter the same1BC0A0 on their own door/model. */
 if(o->source.type==0x30f||o->source.type==0x314){
  const int single=o->source.type==0x314;const uint32_t vt=single?0x4241f0:0x423d40;
  const gh_actor_model *m=&o->initialization->model;
  if(o->runtime_created||o->stage!=7||o->view.size!=(single?0x6b0u:0x8f0u)||o->initialization->stage!=(single?8u:7u)||
     !o->source.bytes||o->source.size<64||half(o->view.bytes+0x2fe)!=o->source.type||
     o->view.original_vtable214!=vt||word(o->view.bytes+0x214)!=vt||
     m->native_identity!=m||m->work!=w||gh_om_registered_model_owner(m,NULL)!=o||
     !o->resource_manager||!o->resource.file_extent_known||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))
   return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 /* OL11 shares 1C7D98/1B76B0, but must retain its own resource and VT. */
 if(o->source.type==0x411){
  const gh_om303_state *c=(const gh_om303_state*)o->initialization;
  const gh_actor_model *m=&c->common.model;
  if(o->runtime_created||o->stage!=7||o->view.size!=0xb40||c->stage!=5||
     !o->source.bytes||o->source.size<64||half(o->view.bytes+0x2fe)!=0x411||
     o->view.original_vtable214!=0x4210d0||word(o->view.bytes+0x214)!=0x4210d0||
     m->native_identity!=m||m->work!=w||gh_om_registered_model_owner(m,NULL)!=o||
     !o->resource_manager||!o->resource.file_extent_known||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))
   return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(ol12_pair(o)){
  const gh_om346_state *state=(const gh_om346_state*)o->initialization;const gh_actor_model *m=&state->common.model;
  const uint32_t vt=o->source.type==0x412?0x4211d8:0x4212e8;
  if(o->runtime_created||o->stage!=7||o->view.size!=0xd40||state->stage!=8||!o->source.bytes||o->source.size<64||
     half(o->view.bytes+0x2fe)!=o->source.type||o->view.original_vtable214!=vt||word(o->view.bytes+0x214)!=vt||
     m->native_identity!=m||m->work!=w||gh_om_registered_model_owner(m,NULL)!=o||!o->resource_manager||!o->resource.file_extent_known||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(ol10_19(o)){
  const gh_om303_state *state=(const gh_om303_state*)o->initialization;const gh_actor_model *m=&state->common.model;
  const uint32_t vt=o->source.type==0x410?0x420fe0:o->source.type==0x41a?0x421938:o->source.type==0x42e?0x422858:o->source.type==0x41f?0x421d68:0x421848;
  if(o->runtime_created||o->stage!=7||o->view.size!=(o->source.type==0x41a?0x9c0u:0x8a0u)||state->stage!=5||!o->source.bytes||o->source.size<64||
     half(o->view.bytes+0x2fe)!=o->source.type||o->view.original_vtable214!=vt||word(o->view.bytes+0x214)!=vt||
     m->native_identity!=m||m->work!=w||gh_om_registered_model_owner(m,NULL)!=o||!o->resource_manager||!o->resource.file_extent_known||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(gh_om_simple_box_kind(o->source.type)){
  const uint32_t vt=gh_om_simple_box_vtable(o->source.type);
  const gh_om303_state *state=(const gh_om303_state*)o->initialization;const gh_actor_model *m=&state->common.model;
  if(o->runtime_created||o->stage!=7||o->view.size!=0x610||state->stage!=5||!o->source.bytes||o->source.size<64||
     half(o->view.bytes+0x2fe)!=o->source.type||o->view.original_vtable214!=vt||word(o->view.bytes+0x214)!=vt||
     m->native_identity!=m||m->work!=w||gh_om_registered_model_owner(m,NULL)!=o||!o->resource_manager||!o->resource.file_extent_known||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(o->source.type==0x41b){
  const gh_om303_state *bridge=(const gh_om303_state*)o->initialization;const gh_actor_model*m=&bridge->common.model;
  if(o->runtime_created||o->stage!=7||o->view.size!=0x8e0||bridge->stage!=5||!o->source.bytes||o->source.size<64||
     half(o->view.bytes+0x2fe)!=0x41b||o->view.original_vtable214!=0x421a08||word(o->view.bytes+0x214)!=0x421a08||
     m->native_identity!=m||m->work!=w||gh_om_registered_model_owner(m,NULL)!=o||!o->resource_manager||!o->resource.file_extent_known||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(o->source.type==0x425){
  const gh_ol25_state *ol=(const gh_ol25_state*)o->initialization;const gh_actor_model*m=&ol->common.model;
  if(o->runtime_created||o->stage!=7||o->view.size!=0x600||ol->stage!=3||
     o->view.original_vtable214!=0x422240||word(o->view.bytes+0x214)!=0x422240||
     half(o->view.bytes+0x2fe)!=0x425||m->native_identity!=m||m->work!=w||
     gh_om_registered_model_owner(m,NULL)!=o||!o->resource_manager||!o->resource.file_extent_known||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent)||
     o->resource.bytes!=ol->resource.bytes||o->resource.file_extent!=ol->resource.file_extent||
     gh_game_objects_validate_source(o->resource_manager,&ol->resource.source,ol->resource.bytes,ol->resource.file_extent))
   return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(base_scenery(o)){
  const gh_actor_model *m=&o->initialization->model;
  const uint32_t vt=o->source.type==0x416?0x421590u:o->source.type==0x358?0x427b20u:0x428a20u;
  if(o->stage!=7||o->view.size!=(o->source.type==0x416?0x610u:0x600u)||o->initialization->stage!=3||
     !o->source.bytes||o->source.size<64||half(o->view.bytes+0x2fe)!=o->source.type||
     o->view.original_vtable214!=vt||word(o->view.bytes+0x214)!=vt||
     m->native_identity!=m||m->root.bytes!=o->view.bytes||m->work!=w||
     !m->ready||!o->resource_manager||!o->resource.file_extent_known||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))
   return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(o->source.type==0x301){
  const gh_om303_state *v=(const gh_om303_state*)o->initialization;const gh_actor_model*m=&v->common.model;
  if(o->runtime_created||o->stage!=7||o->view.size!=0x8a0||v->stage!=5||!o->source.bytes||o->source.size!=64||
     o->view.original_vtable214!=0x423078||word(o->view.bytes+0x214)!=0x423078||half(o->view.bytes+0x2fe)!=0x301||
     m->native_identity!=m||m->work!=w||gh_om_registered_model_owner(m,NULL)!=o||!o->resource_manager||
     !o->resource.file_extent_known||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))
   return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(o->source.type==0x42c&&gh_ol2c_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x42b&&gh_ol2b_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x40e&&gh_ol0e_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x31f&&gh_om31f_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 const gh_om_fragment_profile *profile=gh_om_fragment_profile_for(o->source.type);
 if(profile||(gh_om_placed_weapon_kind(o->source.type)&&o->source.type!=0x382)){
  gh_om_init_state *c=(gh_om_placed_weapon_kind(o->source.type)&&o->source.type!=0x382)?&((gh_om382_state*)o->initialization)->common:
    &((gh_om303_state*)o->initialization)->common;
  const uint32_t vt=profile?profile->vtable:0x42aa98;
  if(o->runtime_created||o->stage!=7||!o->source.bytes||o->source.size<64||
      o->view.size!=(profile?profile->bytes:0x790)||half(o->view.bytes+0x2fe)!=o->source.type||
      o->view.original_vtable214!=vt||word(o->view.bytes+0x214)!=vt||
      c->model.native_identity!=&c->model||c->model.root.bytes!=o->view.bytes||!c->model.ready||
      !o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,
          o->resource.bytes,o->resource.file_extent))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(o->source.type==0x35a){
  const gh_om35a_state *door=(const gh_om35a_state*)o->initialization;
  if(o->runtime_created||o->stage!=7||o->view.size!=0x7a0||door->stage!=5||
      o->view.original_vtable214!=0x427e60||word(o->view.bytes+0x214)!=0x427e60||
      half(o->view.bytes+0x2fe)!=0x35a||door->common.model.native_identity!=&door->common.model||
      door->common.model.root.bytes!=o->view.bytes||!door->common.model.ready||
      !o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,
          o->resource.bytes,o->resource.file_extent))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 }
 if(r201_arm(o)){const gh_om359_state*arm=(const gh_om359_state*)o->initialization;const gh_om_factory*owner=NULL;
  if(arm->stage!=17||gh_om359_registered_owner(&arm->common.model,&owner)!=o||owner!=f)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);}
 if(parent35c(o)&&gh_om35c_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x34f&&(o->runtime_created||o->stage!=7||o->view.size!=0x7a0||
    o->view.original_vtable214!=0x427230||word(o->view.bytes+0x214)!=0x427230||
    o->initialization->stage!=6||o->view.alias_f0!=o->view.bytes+0xb0||o->view.alias_d0!=o->view.bytes+0x30||
    o->initialization->model.root.original_vtable214!=0x427230||o->initialization->model.root.alias_f0!=o->view.alias_f0||
    !o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent)||
    gh_om_registered_model_owner(&o->initialization->model,NULL)!=o))
  return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x430){const gh_om041c_state*cloth=(const gh_om041c_state*)o->initialization;const gh_actor_model*m=&cloth->common.model;
  if(o->runtime_created||o->stage!=7||o->view.size!=GH_OL30_BYTES||!cloth->initialized||o->view.original_vtable214!=0x422a80||word(o->view.bytes+0x214)!=0x422a80||
     half(o->view.bytes+0x2fe)!=0x430||m->native_identity!=m||m->work!=w||gh_om_registered_model_owner(m,NULL)!=o||!o->resource_manager||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);}
 if(o->source.type==0x40c){const gh_om041c_state*flag=(const gh_om041c_state*)o->initialization;
  if(o->runtime_created||o->stage!=7||o->view.size!=GH_OM40C_BYTES||!flag->initialized||o->view.original_vtable214!=0x420ca0||word(o->view.bytes+0x214)!=0x420ca0||half(o->view.bytes+0x2fe)!=0x40c||flag->common.model.native_identity!=&flag->common.model||flag->common.model.root.bytes!=o->view.bytes||!flag->common.model.ready||!o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);}
 if((o->source.type==0x423||o->source.type==0x428)&&gh_ol23_28_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x420&&gh_ol20_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x42d&&gh_ol2d_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x426&&gh_ol26_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x429&&gh_ol29_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->source.type==0x3b0&&gh_om3b0_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if((o->source.type==0x35e||o->source.type==0x35f)&&gh_om35ef_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if((o->source.type==0x40a||o->source.type==0x40d||o->source.type==0x41d||o->source.type==0x424)&&gh_om_door2_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if((o->source.type==0x3da||(o->source.type>=0x3db&&o->source.type<=0x3dd)||o->source.type==0x3d9||o->source.type==0x3d0||o->source.type==0x3e1||o->source.type==0x3e2)&&
    (!gh_om_placed_item_class(o,w->room)||o->initialization->stage!=4||
     (word(o->view.bytes+0x560)!=(word(o->source.bytes+0x20)?word(o->source.bytes+0x20)+0x300u:0xffffu)&&
      /* Room scripts assign these item IDs after OMS Init. */
      !(w->room==0x301&&o->source.type==0x3da&&word(o->source.bytes+0x20)==0x2c3&&
        ((word(o->view.bytes+0x560)==0x3d9&&!memcmp(o->source.bytes+0x30,"tre00\0\0\0tre00\0\0",16))||
         (word(o->view.bytes+0x560)==0x90a&&!memcmp(o->source.bytes+0x30,"tre01\0\0\0tre01\0\0",16))))&&
      !(w->room==0x604&&!word(o->source.bytes+0x20)&&
        ((o->source.type==0x3da&&!memcmp(o->source.bytes+0x30,"CasketR",8)&&word(o->view.bytes+0x560)==0xa3a)||
         (o->source.type==0x3dc&&!memcmp(o->source.bytes+0x30,"CasketG",8)&&word(o->view.bytes+0x560)==0x3d0)))&&
      !(w->room==0x600&&o->source.type==0x3dd&&!word(o->source.bytes+0x20)&&
        !memcmp(o->source.bytes+0x30,"pan001",7)&&word(o->view.bytes+0x560)==0xa50)&&
      !(o->source.type==0x3da&&!word(o->source.bytes+0x20)&&
        ((w->room==0x302&&word(o->view.bytes+0x560)==0xa2a)||
         (w->room==0x700&&!memcmp(o->source.bytes+0x30,"omda",5)&&word(o->view.bytes+0x560)==0x908))))||
     word(o->view.bytes+0x670)!=((o->source.type>=0x3da&&o->source.type<=0x3dd)?0u:0x31u)||!(word(o->view.bytes+0x5b0)&0x20u)||
     word(o->view.bytes+0x214)!=0x429b88||!o->resource_manager||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent)||
     gh_om_registered_model_owner(&o->initialization->model,NULL)!=o))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->runtime_created&&o->runtime_kind==0x350&&gh_om350_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(o->runtime_created&&o->runtime_kind==0x371&&gh_om371_registered_owner(&o->initialization->model,NULL)!=o)return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if((o->source.type==0x421&&gh_ol21_registered_owner(&o->initialization->model,NULL)!=o)||
    (o->source.type==0x422&&gh_ol22_registered_owner(&o->initialization->model,NULL)!=o))return fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 if(s->bound)return s->factory==f&&s->object==o&&s->handle==q->handle&&s->entry==q->original_entry?GH_OBJSTEP_OK:fail(s,0x30f15c,pc,GH_OBJSTEP_ARGUMENT);
 const gh_om_fragment_profile *fragment=profile;
 uint32_t expected = o->source.type == 0x3ea ? 0x1be950u
                     : gh_om3b3_resource(o)  ? 0x1b4068u
                     : r501_runtime(o)       ? (o->runtime_kind == 0x3b2 ? 0x1b3800u : 0x1b7168u)
                     : (o->runtime_created && o->runtime_kind == 0x350) ? 0x1a5470
                     : o->source.type == 0x42c                          ? 0x180fd0
                     : o->source.type == 0x42b                          ? 0x17fcb8
                     : o->source.type == 0x421                          ? 0x17d6b0
                     : o->source.type == 0x422                          ? 0x17e230
                     : o->source.type == 0x423                          ? 0x17ea28
                     : o->source.type == 0x424                          ? 0x17eb98
                     : o->source.type == 0x428                          ? 0x17f470
                     : o->source.type == 0x426                          ? 0x17eed8
                     : o->source.type == 0x429                          ? 0x17f5f0
                     : o->source.type == 0x420                          ? 0x17d560
                     : o->source.type == 0x42d                          ? 0x1817c8
                     : o->source.type == 0x40e                          ? 0x1721d0
                     : o->source.type == 0x3b0                          ? 0x1b2648
                     : o->source.type == 0x430                          ? 0x182a18
                     : o->source.type == 0x41b                          ? 0x17ade0
                     : o->source.type == 0x425                          ? 0x17ed00
                     : (o->runtime_created && o->runtime_kind == 0x371) ? 0x1b1c78
                     : om_b5(o)                  ? (o->runtime_created ? 0x1b6968 : 0x1b5a58)
                     : fragment                  ? fragment->move
                     : o->source.type == 0x300   ? 0x186928
                     : o->source.type == 0x301   ? 0x186c58
                     : o->source.type == 0x30f   ? 0x18f0a0
                     : o->source.type == 0x313   ? 0x191f30
                     : o->source.type == 0x431   ? 0x1834f0
                     : o->source.type == 0x330   ? 0x19c2b0
                     : o->source.type == 0x331   ? 0x19c518
                     : (o->source.type == 0x332) ? 0x19c848
                     : o->source.type == 0x333   ? 0x19d538
                     : o->source.type == 0x355   ? 0x1a85b8
                     : o->source.type == 0x356   ? 0x1a8778
                     : o->source.type == 0x416   ? 0x1788a0
                     : o->source.type == 0x358   ? 0x1a9720
                     : (o->source.type == 0x35b || o->source.type == 0x34e || o->source.type == 0x40b ||
                        o->source.type == 0x40f || o->source.type == 0x41e)
                         ? 0x1b7168
                     : o->source.type == 0x34f ? 0x1a4528
                     : o->source.type == 0x35a ? 0x1ac838
                     : o->source.type == 0x351 ? 0x1a6188
                     : o->source.type == 0x314 ? 0x192198
                     : o->source.type == 0x354 ? 0x1a82d8
                     : o->source.type == 0x303 ? 0x187c18
                     : o->source.type == 0x304 ? 0x187fe8
                     : o->source.type == 0x305 ? 0x188c88
                     : o->source.type == 0x317 ? 0x192bc8
                     : o->source.type == 0x318 ? 0x192ef8
                     : o->source.type == 0x319 ? 0x193180
                     : o->source.type == 0x31a ? 0x1933f8
                     : o->source.type == 0x31f ? 0x194480
                     : o->source.type == 0x320 ? 0x195e58
                     : o->source.type == 0x307 ? 0x1895d8
                     : o->source.type == 0x30a ? 0x18c370
                     : o->source.type == 0x411 ? 0x174a78
                     : o->source.type == 0x410 ? 0x173cb0
                     : o->source.type == 0x419 ? 0x179220
                     : o->source.type == 0x41a ? 0x179fd0
                     : o->source.type == 0x42e ? 0x181ae8
                     : o->source.type == 0x41f ? 0x17c8e0
                     : o->source.type == 0x412 ? 0x175b58
                     : o->source.type == 0x413 ? 0x1771e0
                     : o->source.type == 0x310 ? 0x18f488
                     : o->source.type == 0x311 ? 0x190948
                     : o->source.type == 0x338 ? 0x19e150
                     : o->source.type == 0x339 ? 0x19e3d8
                     : o->source.type == 0x33f ? 0x19f378
                     : o->source.type == 0x309 ? 0x18b568
                     : o->source.type == 0x308 ? 0x18a870
                     : o->source.type == 0x30b ? 0x18d160
                     : o->source.type == 0x30c ? 0x18df18
                     : o->source.type == 0x30e ? 0x18ee38
                     : o->source.type == 0x406 ? 0x1706e0
                     : o->source.type == 0x407 ? 0x170970
                     : o->source.type == 0x408 ? 0x170c00
                     : o->source.type == 0x409 ? 0x170e90
                     : o->source.type == 0x324 ? 0x198f48
                     : o->source.type == 0x325 ? 0x199290
                     : o->source.type == 0x326 ? 0x199f60
                     : o->source.type == 0x322 ? 0x1965f8
                     : o->source.type == 0x323 ? 0x197c20
                     : o->source.type == 0x346 ? 0x1a13e8
                     : r101_item(o)            ? 0x1c0378
                     : weapon(o)               ? 0x1c9860
                     : o->source.type == 0x35d ? 0x1aedb0
                     : o->source.type == 0x35e ? 0x1b0468
                     : o->source.type == 0x35f ? 0x1b0c78
                     : o->source.type == 0x40a ? 0x171000
                     : o->source.type == 0x40d ? 0x171c20
                     : o->source.type == 0x41d ? 0x17c5b0
                     : o->source.type == 0x40c ? 0x171200
                     : o->source.type == 0x41c ? 0x17ba28
                     : o->source.type == 0x357 ? 0x1a8a70
                     : gh_om_card_resource(o)  ? 0x1c90b0
                     : tutorial(o)             ? 0x1bf518
                     : mount(o)                ? 0x1a7880
                     : r201_arm(o)             ? 0x1aa188
                     : catapult(o)             ? 0x1b8990
                     : r204_fire(o)            ? 0x1b8228
                     : parent35c(o)            ? 0x1adc38
                     : devil_projectile(o)     ? 0x1b92f0
                     : em0f_throw(o)           ? 0x1b0f70
                                               : 0;
 if(!expected||q->original_entry!=expected)return fail(s,q->original_entry,pc,GH_OBJSTEP_UNSUPPORTED);
 /* Bind before first original Move; constructor1BBEB8 established these.
  * A nonzero guest pointer can never be silently adopted as host634. */
 if(door(o)&&(half(o->view.bytes+0x630)||word(o->view.bytes+0x634)))return fail(s,0x1bd430,pc,GH_OBJSTEP_UNSUPPORTED);
 s->factory=f;s->object=o;s->handle=q->handle;s->entry=q->original_entry;s->bound=1;return GH_OBJSTEP_OK;
}
static gh_object_step_status model_rate(gh_om_frame_state*s,float rate,uint32_t*f){
 gh_om_init_state*c=common(s);if(!c||!c->model.ready||c->model.root.bytes!=s->object->view.bytes)return fail(s,0x14e4d0,f,GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc;
 gh_actor_model_status status=gh_game_model_texture_scroll_0014e4d0(&c->model,rate,&s->node_index,&pc);
 return !status?GH_OBJSTEP_OK:fail(s,pc,f,status==GH_ACTOR_MODEL_BOUNDS?GH_OBJSTEP_CALLEE:GH_OBJSTEP_UNSUPPORTED);
}
/* 1BF5E0 submits the tutorial action to the same priority list as other prompts. */
static gh_object_step_status tutorial_prompt(gh_om_frame_state *s, uint32_t *frontier)
{
 const gh_title_player_view *player=s->environment.current_player;
 const gh_title_player_view *tutorial_view=&s->object->view;
 if(!s->environment_bound||!s->environment.player_binding_known||!player||
    !player->bytes||player->size<0x108||!player->alias_f0||!tutorial_view->alias_f0)
  return fail(s,0x2db6b0,frontier,GH_OBJSTEP_UNSUPPORTED);
 float from[3],to[3];
 memcpy(from,player->alias_f0,sizeof(from));
 memcpy(to,tutorial_view->alias_f0,sizeof(to));
 const float x=add(from[0],-to[0]),y=add(from[1],-to[1]),z=add(from[2],-to[2]);
 const float distance=add(add(mul(x,x),mul(y,y)),mul(z,z));
 if(!isfinite(distance))return fail(s,0x1f7e28,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(distance>=6.25f)return GH_OBJSTEP_OK;

 const gh_om_init_state *init=common(s);
 if(!init||!init->bindings)return fail(s,0x2da2d0,frontier,GH_OBJSTEP_UNSUPPORTED);
 const float arc=0x1.657184p+0f; /* ELF 3FB2B8C2 */
 int inside;
 uint32_t pc=0;
 if(gh_player_target_inside_arc_002da2d0(init->bindings->elf,init->bindings->elf_bytes,
    from,to,number(player->bytes+0x104),arc,&inside,&pc))
  return fail(s,pc?pc:0x2da2d0,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(!inside)return GH_OBJSTEP_OK;
 if(!s->runtime_bound||!s->runtime.action_buttons)
  return fail(s,0x1f7858,frontier,GH_OBJSTEP_UNSUPPORTED);

 const gh_action_set_request request={.priority=4,.life=0x28,.callback_id=0x1bf7d8,.argument=s->object};
 int emitted;
 unsigned index;
 if(gh_action_button_set_001f7858(s->runtime.action_buttons,&request,&emitted,&index,&pc))
  return fail(s,pc?pc:0x1f7858,frontier,GH_OBJSTEP_CALLEE);
 return GH_OBJSTEP_OK;
}

/* Actual1BF518/1BF5E0 tutorial rotation and gated player proximity. */
static gh_object_step_status special3eb(gh_om_frame_state*s,gh_static_transform_policy policy,uint32_t*f){
 uint8_t*p=s->object->view.bytes;if(policy!=GH_STATIC_BINARY32_REFERENCE)return fail(s,0x1bf5e0,f,GH_OBJSTEP_UNSUPPORTED);
 if(p[0x2f4])return fail(s,0x1bf518,f,GH_OBJSTEP_UNSUPPORTED);
 if(!s->special_phase){uint32_t bits=0x3dd67750;float increment;memcpy(&increment,&bits,4);float angle=add(number(p+0x104),increment),wrapped;if(gh_id_angle_reference_001f7d48(angle,&wrapped))return fail(s,0x1f7d48,f,GH_OBJSTEP_UNSUPPORTED);memcpy(p+0x104,&wrapped,4);put(p+0x5b8,word(p+0x5b8)|0x10u);s->special_phase=1;}
 if(s->special_phase==1){
  if(!p[0x2f5]){
   gh_object_step_status status=tutorial_prompt(s,f);
   if(status)return status;
  }
  else if(p[0x2f5]==2){uint16_t timer=(uint16_t)half(p+0x602);if(!timer||timer>=0x8000)p[0x2f5]=0;sh(p+0x602,(uint16_t)(timer-1u));}
  s->special_phase=2;
 }return GH_OBJSTEP_OK;
}
/* Original1AF3B8 activation: same registered part0 and same-owner SetEffect. */
static gh_object_step_status activate35d_prefix(gh_om_frame_state *s,uint32_t *frontier)
{
 gh_om_init_state *owner=common(s);gh_actor_model *model=NULL;uint8_t *p=s->object->view.bytes;
 if(s->object->view.size<0x990+GH_OM_SUB_BYTES||
    gh_om_factory_model_at(s->factory,s->object->handle,&model)||model!=&owner->model)
  return fail(s,0x1c6898,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(!s->om35d_activation_stage){s->sub_motion=(gh_om_sub_binding){0};s->activation_effect=(gh_effect_create_call){0};s->om35d_activation_stage=1;}
 uint32_t pc=0;
 if(s->om35d_activation_stage==1){
  const float offset[3]={0,2.4f,0};
  const gh_actor_motion_status status=gh_om_sub_init_position_001c6898(&s->sub_motion,p+0x990,
      GH_OM_SUB_BYTES,model,0,80,offset,.2f,0,&pc);
  if(status)return fail(s,pc?pc:0x1c6898,frontier,
      status==GH_ACTOR_MOTION_CALLEE?GH_OBJSTEP_CALLEE:GH_OBJSTEP_UNSUPPORTED);
  s->om35d_activation_stage=2;
 }
 if(s->om35d_activation_stage==2){
  const gh_actor_motion_status status=gh_om_sub_vibration_001c7d50(p+0x990,GH_OM_SUB_BYTES,0,5,0,2,4,&pc);
  if(status)return fail(s,pc?pc:0x1c7d50,frontier,GH_OBJSTEP_UNSUPPORTED);
  s->om35d_activation_stage=3;
 }
 if(s->om35d_activation_stage==3){
  if(owner->hitarea_created&&gh_hitarea_object_set_active_001fd668(&owner->hitarea,1,&pc))
   return fail(s,pc?pc:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
  s->om35d_activation_stage=4;
 }
 if(s->om35d_activation_stage==4){
  if(!s->runtime.create_effect)return fail(s,0x306528,frontier,GH_OBJSTEP_UNSUPPORTED);
  if(!s->activation_effect.active){
   /* Original1AF450..46C: a3=NULL, t0=-1, t1=-1. */
   const gh_effect_create_request request={.bank=0,.index=0x4a,
       .actor=&s->object->view,.mode=-1,.selector=-1};
   if(gh_effect_create_begin(&s->activation_effect,&request))return fail(s,0x306528,frontier,GH_OBJSTEP_ARGUMENT);
  }
  const gh_object_step_status status=s->runtime.create_effect(s->runtime.context,
      &s->activation_effect,model,&pc);
  if(status)return fail(s,pc?pc:0x306528,frontier,status);
  if(!s->activation_effect.complete)return fail(s,0x306528,frontier,GH_OBJSTEP_CALLEE);
  s->om35d_activation_stage=5;
 }
 if(s->om35d_activation_stage==5){
  put(p+0x250,word(p+0x250)&~2u);put(p+0x5b8,word(p+0x5b8)&~0x2000u);
  sh(p+0x608,30);p[0xaf0]=1;s->om35d_activation_stage=6;
 }
 if(s->om35d_activation_stage==6){
  const gh_title_player_view *player=s->environment.current_player;
  if(!s->environment.player_binding_known||!player||!player->alias_f0||!s->object->view.alias_f0)
   return fail(s,0x2db6b0,frontier,GH_OBJSTEP_UNSUPPORTED);
  float from[3],to[3],delta,yaw;memcpy(from,s->object->view.alias_f0,12);memcpy(to,player->alias_f0,12);
  if(gh_player_target_angle_002da038(owner->bindings->elf,owner->bindings->elf_bytes,
     from,to,number(p+0x104),3.1415927f,&delta,&pc))
   return fail(s,pc?pc:0x2da038,frontier,GH_OBJSTEP_UNSUPPORTED);
  if(gh_id_angle_reference_001f7d48(add(number(p+0x104),delta),&yaw))
   return fail(s,0x1f7d48,frontier,GH_OBJSTEP_UNSUPPORTED);
  memcpy(p+0x104,&yaw,4);
  s->break_sound=(gh_motion_sound_request){.model=model,.actor=&s->object->view,.bank=0,.program=0x106};
  s->om35d_activation_stage=7;
 }
 if(s->om35d_activation_stage==7){
  if(!s->runtime.break_sound)return fail(s,0x2cba48,frontier,GH_OBJSTEP_UNSUPPORTED);
  uint32_t handle=0;const gh_actor_motion_status status=s->runtime.break_sound(s->runtime.context,&s->break_sound,&handle,&pc);
  if(status)return fail(s,pc?pc:0x2cba48,frontier,
      status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
  put(p+0xaf4,handle);s->om35d_activation_stage=8;
 }
 /* OM35D VT428090+88 is adjustment0 /2A9460: return same actor+100.
  * Existing native caller r100_live_tasks uses this identical getter. */
 if(s->om35d_activation_stage==8){
  if(s->object->view.original_vtable214!=0x428090||word(p+0x214)!=0x428090)
   return fail(s,0x2a9460,frontier,GH_OBJSTEP_UNSUPPORTED);
  put(p+0x988,word(p+0x108));p[0x2f7]=0;p[0x2f6]=3;s->om35d_activation_stage=9;
 }
 return GH_OBJSTEP_OK;
}
/* 1AF75C / 1AF7E0 both release the preceding clip via the same
 * model. Keep the in-flight call if a callee has to be resumed. */
static gh_object_step_status select35d_descent(gh_om_frame_state *s,uint32_t *frontier)
{
 gh_om35d_state *state=(gh_om35d_state*)s->object->initialization;
 gh_actor_motion_call *call=&state->select_motion;
 const gh_object_view *r=&s->object->resource;
 gh_bundle bundle;gh_bundle_entry clip;
 if(!r->bytes||!r->file_extent_known||r->file_extent>r->size||r->file_extent<20||
    gh_bundle_open(r->bytes,r->file_extent,&bundle)||gh_bundle_at(&bundle,3,&clip)||
    memcmp(clip.tag,"MOT",3)||clip.offset!=word(r->bytes+16))
  return fail(s,0x2a8578,frontier,GH_OBJSTEP_UNSUPPORTED);
 const gh_actor_motion_bindings b={.model=&state->common.model,.work=state->common.bindings->work,
    .resource=r->bytes,.resource_bytes=r->file_extent};
 if(!call->active||call->complete){
  if(gh_actor_motion_call_open_002a8578(call,&state->motion,&b,clip.offset,SIZE_MAX,0))
   return fail(s,call->frontier?call->frontier:0x2a8578,frontier,GH_OBJSTEP_UNSUPPORTED);
 }else if(call->current!=&state->motion||call->next.model!=b.model||call->next.work!=b.work||
    call->next.resource!=b.resource||call->next.resource_bytes!=b.resource_bytes||
    call->motion_offset!=clip.offset||call->candidate_offset!=SIZE_MAX||!call->release_previous)
  return fail(s,0x2a8578,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(gh_actor_motion_call_step_002a8578(call))
  return fail(s,call->frontier?call->frontier:0x2a8578,frontier,GH_OBJSTEP_CALLEE);
 return GH_OBJSTEP_OK;
}

/* 1AF680 setup is a separate Move. The first 157C18/1C3F38 pair
 * belongs to the following visit, after the effect and sound calls. */
static gh_object_step_status begin35d_descent(gh_om_frame_state *s,uint32_t *frontier)
{
 gh_om35d_state *state=(gh_om35d_state*)s->object->initialization;
 gh_actor_model *model=NULL;uint8_t *p=s->object->view.bytes;
 const gh_object_view *r=&s->object->resource;
 gh_actor_motion *m=&state->motion;
 uint8_t *stage=&s->om35d_activation_stage;
 if(s->object->view.size<0xaf8||gh_om_factory_model_at(s->factory,s->handle,&model)||
    model!=&state->common.model||model->motion_owner!=m||m->b.model!=model||
    !r->bytes||!r->file_extent_known||r->file_extent>r->size||r->file_extent<20||
    m->b.resource!=r->bytes||m->b.resource_bytes!=r->file_extent||p[0x2f7]||
    !p[0xaf0]||word(p+0xaf4)||p[0x2f6]!=(*stage>=3)||
    (*stage<3&&(!m->bound||!m->complete||m->motion.offset!=word(r->bytes+12)))||
    (*stage>=4&&(!m->bound||!m->complete||m->motion.offset!=word(r->bytes+16))))
  return fail(s,0x1af680,frontier,GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc=0;
 if(!*stage){
  s->sub_motion=(gh_om_sub_binding){0};s->activation_effect=(gh_effect_create_call){0};
  *stage=1;
 }
 if(*stage==1){
  const float offset[3]={0,-2.4f,0};
  if(gh_om_sub_init_position_001c6898(&s->sub_motion,p+0x990,GH_OM_SUB_BYTES,
       model,0,210,offset,.2f,0,&pc))
   return fail(s,pc?pc:0x1c6898,frontier,GH_OBJSTEP_CALLEE);
  *stage=2;
 }
 if(*stage==2){
  if(gh_om_sub_vibration_001c7d50(p+0x990,GH_OM_SUB_BYTES,5,0,4,2,0,&pc))
   return fail(s,pc?pc:0x1c7d50,frontier,GH_OBJSTEP_UNSUPPORTED);
  state->travel=s->sub_motion;p[0x2f6]=1;p[0x2f7]=0;*stage=3;
 }
 if(*stage==3){
  const gh_object_step_status status=select35d_descent(s,frontier);
  if(status)return status;
  *stage=4;
 }
 if(*stage==4){
  if(!s->runtime.create_effect)return fail(s,0x306528,frontier,GH_OBJSTEP_UNSUPPORTED);
  if(!s->activation_effect.active){
   const gh_effect_create_request request={.bank=0,.index=0x50,.actor=&s->object->view,.mode=-1,.selector=-1};
   if(gh_effect_create_begin(&s->activation_effect,&request))return fail(s,0x306528,frontier,GH_OBJSTEP_ARGUMENT);
  }
  const gh_object_step_status status=s->runtime.create_effect(s->runtime.context,&s->activation_effect,model,&pc);
  if(status||!s->activation_effect.complete)
   return fail(s,pc?pc:0x306528,frontier,status?status:GH_OBJSTEP_CALLEE);
  s->break_sound=(gh_motion_sound_request){.model=model,.actor=&s->object->view,.bank=0,.program=0x107};
  *stage=5;
 }
 if(*stage!=5||!s->runtime.break_sound)return fail(s,0x2cba48,frontier,GH_OBJSTEP_UNSUPPORTED);
 uint32_t handle=0;
 const gh_actor_motion_status status=s->runtime.break_sound(s->runtime.context,&s->break_sound,&handle,&pc);
 if(status)return fail(s,pc?pc:0x2cba48,frontier,
     status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
 put(p+0xaf4,handle);*stage=6;
 return GH_OBJSTEP_OK;
}

/* 1AF574 and 1AF7B4 share the part transform and timer. */
/* Original17F6C0/17F828, same root cOmSub and one SeCall2:6B per command. */
static gh_object_step_status remove_object(gh_om_frame_state *,uint32_t *);
/* 17EED8 dispatch through 3BDA98. Retain the completed integration
 * during a retry at the attached sound or camera shake call. */
static gh_object_step_status gate26_move(gh_om_frame_state*s,uint32_t*f)
{
 uint8_t*p=s->object->view.bytes;
 if(!p[0x2f4])return GH_OBJSTEP_OK;
 if(p[0x2f4]==2)return remove_object(s,f);
 if(p[0x2f4]!=1)return fail(s,s->entry,f,GH_OBJSTEP_UNSUPPORTED);
 if(!s->runtime_bound||!s->runtime.canonical_rate)return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
 const float rate=*s->runtime.canonical_rate;
 if(!isfinite(rate))return fail(s,0x292f50,f,GH_OBJSTEP_ARGUMENT);
 if(!p[0x2f5]){
  if(p[0x600]==1)return GH_OBJSTEP_OK;
  put(p+0x604,0x40e00000);p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;
 }
 if(p[0x2f5]==1||p[0x2f5]==3){
  float left=add(number(p+0x604),-rate);memcpy(p+0x604,&left,4);
  if(p[0x2f5]==3){
   if(left<=0)memset(p+0x2f4,0,4);
  }else if(left<0){
   put(p+0x604,0x41c80000);put(p+0x608,0x3c23d70a);
   p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;
  }
 }else if(p[0x2f5]==2){
  if(!s->special_phase){
   float speed=number(p+0x608),left=add(number(p+0x604),-rate);
   float angle=add(number(p+0x100),-mul(mul(speed,rate),0x1.1df46ap-6f));
   speed=add(speed,mul(mul(speed,.16f),rate));
   memcpy(p+0x604,&left,4);memcpy(p+0x100,&angle,4);memcpy(p+0x608,&speed,4);
   s->special_phase=1;
  }
  if(number(p+0x604)<=0)return fail(s,0x2cba48,f,GH_OBJSTEP_UNSUPPORTED); /* 2:E6 */
  if(number(p+0x100)<=-0x1.921fb6p+0f)return fail(s,0x306528,f,GH_OBJSTEP_UNSUPPORTED);
 }
 return GH_OBJSTEP_OK;
}
static gh_object_step_status slide29_move(gh_om_frame_state*s,uint32_t*f)
{
 gh_ol29_state*state=(gh_ol29_state*)s->object->initialization;gh_actor_model*m=&state->common.model;
 uint8_t*p=s->object->view.bytes;const unsigned mode=p[0x2f4];const int opening=mode==1;
 if(!mode){p[0x764]=p[0x765]=0;return GH_OBJSTEP_OK;}
 if(mode==3)return remove_object(s,f);
 if(mode!=1&&mode!=2)return fail(s,s->entry,f,GH_OBJSTEP_UNSUPPORTED);
 if(p[0x2f5]>1)return GH_OBJSTEP_OK; /* Original switch default. */
 if(!p[0x2f5]){
  if((opening&&p[0x764]==1)||(!opening&&!p[0x764])){if(!opening)memset(p+0x2f4,0,4);return GH_OBJSTEP_OK;}
  if(!s->special_phase){
   const float local[]={opening?-0x1.666666p-1f:0x1.666666p-1f,0,0};float matrix[16],point[4];
   memcpy(matrix,p+0x80,64);if(gh_scene_at_apply_world_001508d8(matrix,local,point))return fail(s,0x30a2b0,f,GH_OBJSTEP_CALLEE);
   for(unsigned i=0;i<3;i++){state->offset[i]=add(number(s->object->view.alias_f0+i*4),-point[i]);if(!isfinite(state->offset[i]))return fail(s,0x1c6898,f,GH_OBJSTEP_UNSUPPORTED);}
   state->travel=(gh_om_sub_binding){0};state->output=(gh_om_sub_output){0};state->pending=state->applied=0;s->special_phase=1;
  }
  if(s->special_phase==1){uint32_t pc=0;
   gh_actor_motion_status e=gh_om_sub_init_position_001c6898(&state->travel,p+0x600,GH_OM_SUB_BYTES,m,-1,10,state->offset,.1f,.1f,&pc);
   if(e)return fail(s,pc?pc:0x1c6898,f,e==GH_ACTOR_MOTION_ARGUMENT?GH_OBJSTEP_ARGUMENT:e==GH_ACTOR_MOTION_CALLEE?GH_OBJSTEP_CALLEE:GH_OBJSTEP_UNSUPPORTED);
   state->sound=(gh_motion_sound_request){.model=m,.actor=&s->object->view,.bank=2,.program=0x6b};state->sound_active=1;s->special_phase=2;
  }
  if(s->special_phase==2){
   if(!s->runtime.break_sound)return fail(s,0x2cba48,f,GH_OBJSTEP_UNSUPPORTED);
   uint32_t pc=0,handle=0;gh_actor_motion_status e=s->runtime.break_sound(s->runtime.context,&state->sound,&handle,&pc);
   if(e)return fail(s,pc?pc:0x2cba48,f,e==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
   state->sound_active=0;p[0x2f5]=p[0x765]=1;p[0x2f6]=p[0x2f7]=0;s->special_phase=3;
  }
 }
 if(p[0x2f5]==1){
  gh_om_sub_binding*sub=&state->travel;
  if(!s->runtime_bound||!s->runtime.init||!s->runtime.canonical_rate)return fail(s,0x1c3f38,f,GH_OBJSTEP_UNSUPPORTED);
  if(sub->stage!=2||sub->model!=m||sub->root_identity!=p||sub->record!=p+0x600||sub->record_bytes!=GH_OM_SUB_BYTES||sub->part_index!=-1||sub->count!=10||sub->position!=s->object->view.alias_f0||p[0x603]!=1)return fail(s,0x1c3f38,f,GH_OBJSTEP_ARGUMENT);
  uint32_t pc=0;if(!state->pending){
   gh_actor_motion_status e=gh_om_sub_step_001c3fc0(p+0x600,GH_OM_SUB_BYTES,number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate,&s->runtime.init->random,&state->output,&pc);
   if(e)return fail(s,pc?pc:0x1c3fc0,f,e==GH_ACTOR_MOTION_ARGUMENT?GH_OBJSTEP_ARGUMENT:GH_OBJSTEP_CALLEE);
   state->pending=1;state->applied=0;
  }
  while(state->applied<state->output.count){const unsigned i=state->applied;
   gh_actor_motion_status e=gh_om_sub_apply_translation(sub,state->output.value[i],state->output.relative[i],0,&pc);
   if(e)return fail(s,pc?pc:0x1c7310,f,e==GH_ACTOR_MOTION_ARGUMENT?GH_OBJSTEP_ARGUMENT:GH_OBJSTEP_CALLEE);
   state->applied++;
  }
  if(gh_actor_model_update_hierarchy_00149eb8(m,GH_STATIC_BINARY32_REFERENCE))return fail(s,m->frontier?m->frontier:0x149eb8,f,GH_OBJSTEP_CALLEE);
  const unsigned moving=state->output.moving;state->pending=state->applied=0;state->output=(gh_om_sub_output){0};
  if(!moving){p[0x764]=(uint8_t)opening;p[0x765]=0;memset(p+0x2f4,0,4);}
 }
 return GH_OBJSTEP_OK;
}

static gh_object_step_status travel35d(gh_om_frame_state *s,int down,uint32_t *frontier)
{
 gh_om35d_state *state=(gh_om35d_state*)s->object->initialization;
 gh_actor_model *model=NULL;
 gh_om_sub_binding *sub=&state->travel;
 uint8_t *p=s->object->view.bytes;
 const gh_object_view *resource=&s->object->resource;
 uint32_t pc=0;
 if(s->object->view.size<0xaf8||gh_om_factory_model_at(s->factory,s->handle,&model)||
    model!=&state->common.model||sub->model!=model||sub->root_identity!=p||
    sub->record!=p+0x990||sub->record_bytes!=GH_OM_SUB_BYTES||sub->stage!=2||
    sub->part_index||sub->count!=(down?210u:80u)||!model->parts_ready||!model->part_count||
    sub->part!=&model->parts[0]||sub->position!=sub->part->alias_d0||p[0x2f7])
  return fail(s,0x1c3f38,frontier,GH_OBJSTEP_UNSUPPORTED);
 enum { OPEN=10,STEP,EVALUATE,APPLY,STOP,LOOP,DISABLE };
 uint8_t *stage=&s->om35d_activation_stage;
 if((!p[0xaf0]&&(!down||(*stage!=DISABLE&&*stage!=STOP)))||
    (down&&(!resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size||
      resource->file_extent<20||model->motion_owner!=&state->motion||
      state->motion.b.model!=model||state->motion.b.resource!=resource->bytes||
      state->motion.b.resource_bytes!=resource->file_extent||
      state->motion.motion.offset!=word(resource->bytes+16))))
  return fail(s,0x1c3f38,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(!*stage&&down)*stage=STEP;
 if(!*stage){
  const int16_t left=(int16_t)half(p+0x608);
  if(left>0){
   sh(p+0x608,(uint16_t)(left-1));*stage=left==1?OPEN:EVALUATE;
  }else *stage=STEP;
 }
 if(*stage==OPEN){
  gh_bundle bundle;gh_bundle_entry clip;
  if(!resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size||
     resource->file_extent<16||gh_bundle_open(resource->bytes,resource->file_extent,&bundle)||
     gh_bundle_at(&bundle,2,&clip)||memcmp(clip.tag,"MOT",3)||clip.offset!=word(resource->bytes+12))
   return fail(s,0x2a8578,frontier,GH_OBJSTEP_UNSUPPORTED);
  const gh_actor_motion_bindings b={.model=model,.work=state->common.bindings->work,
      .resource=resource->bytes,.resource_bytes=resource->file_extent};
  if(gh_actor_motion_begin_002a8578(&state->motion,&b,clip.offset,SIZE_MAX,0))
   return fail(s,state->motion.frontier?state->motion.frontier:0x2a8578,frontier,GH_OBJSTEP_CALLEE);
  *stage=EVALUATE;
 }
 if(*stage==STEP){
  int ended;
  if(model->motion_owner!=&state->motion||state->motion.b.model!=model||
     state->motion.b.resource!=resource->bytes||state->motion.b.resource_bytes!=resource->file_extent||
     gh_actor_motion_step_00157c18(&state->motion,*s->runtime.canonical_rate,
       GH_STATIC_BINARY32_REFERENCE,&ended,&pc))
   return fail(s,pc?pc:0x157c18,frontier,GH_OBJSTEP_CALLEE);
  *stage=(down&&ended)?LOOP:EVALUATE;
 }
 if(*stage==LOOP){
  const gh_object_step_status status=select35d_descent(s,frontier);
  if(status)return status;
  *stage=EVALUATE;
 }
 if(*stage==EVALUATE){
  if(gh_om_sub_step_001c3fc0(sub->record,sub->record_bytes,number(s->runtime.init->enemies+0x548),
       *s->runtime.canonical_rate,&s->runtime.init->random,&state->pending,&pc))
   return fail(s,pc?pc:0x1c3fc0,frontier,GH_OBJSTEP_CALLEE);
  state->applied=0;*stage=APPLY;
 }
 if(*stage==APPLY){
  while(state->applied<state->pending.count){
   const unsigned i=state->applied;
   if(gh_om_sub_apply_translation(sub,state->pending.value[i],state->pending.relative[i],0,&pc))
    return fail(s,pc?pc:0x1c7310,frontier,GH_OBJSTEP_CALLEE);
   state->applied++;
  }
  if(gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE))
   return fail(s,0x149eb8,frontier,GH_OBJSTEP_CALLEE);
  if(state->pending.moving)return GH_OBJSTEP_OK;
  if(down)p[0xaf0]=0;
  *stage=down?DISABLE:STOP;
 }
 if(*stage==DISABLE){
  gh_om_init_state *owner=&state->common;
  if(owner->hitarea_created&&gh_hitarea_object_set_active_001fd668(&owner->hitarea,0,&pc))
   return fail(s,pc?pc:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
  put(p+0x250,word(p+0x250)|2u);put(p+0x5b8,word(p+0x5b8)|0x2000u);
  *stage=STOP;
 }
 if(*stage!=STOP)return fail(s,down?0x1af7b4:0x1af574,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(word(p+0xaf4)){
  if(!s->runtime.stop_sound)return fail(s,0x2cbba0,frontier,GH_OBJSTEP_UNSUPPORTED);
  const gh_object_step_status status=s->runtime.stop_sound(s->runtime.context,word(p+0xaf4),&pc);
  if(status)return fail(s,pc?pc:0x2cbba0,frontier,status);
  put(p+0xaf4,0);
 }
 p[0x2f6]=down?2:4;p[0x2f7]=0;
 return GH_OBJSTEP_OK;
}

/* Actual35D state0 body, preserving ordered prefixes on retry. */
static gh_object_step_status special35d(gh_om_frame_state*s,gh_static_transform_policy policy,uint32_t*f){
 gh_om_init_state*c=common(s);uint8_t*p=s->object->view.bytes;
 if(!s->runtime_bound||s->runtime.init!=c->bindings->init||s->runtime.solids!=c->bindings->solids)return fail(s,0x292f50,f,GH_OBJSTEP_ARGUMENT);
 if(policy!=GH_STATIC_BINARY32_REFERENCE)return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
 if(!s->special_phase){
  if(p[0x2f4])return fail(s,p[0x2f4]==1?0x1af870:p[0x2f4]==2?0x1afbb0:0x1af230,f,GH_OBJSTEP_UNSUPPORTED);
  s->runtime_rate=mul(number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate);if(!isfinite(s->runtime_rate))return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
  memcpy(p+0x5a8,&s->runtime_rate,4);float rate=s->runtime_rate;if(half(p+0x434)&4)rate=-rate;memcpy(p+0x444,&rate,4);s->special_phase=1;
 }
 if(s->special_phase==1){
  if(p[0x2f5]==1){
   /* 1AF630 steps the bound clip even on the signed-zero tick.
    * The timer is tested before the unconditional decrement. */
   gh_om35d_state *state=(gh_om35d_state*)s->object->initialization;
   const gh_object_view *r=&s->object->resource;
   gh_actor_motion *m=&state->motion;
   if(p[0x2f6]||p[0x2f7]||!p[0xaf0]||word(p+0xaf4)||
      !r->bytes||r->file_extent<16||!r->file_extent_known||r->file_extent>r->size||
      c->model.motion_owner!=m||m->b.model!=&c->model||m->b.resource!=r->bytes||
      m->b.resource_bytes!=r->file_extent||m->motion.offset!=word(r->bytes+12))
    return fail(s,0x1af630,f,GH_OBJSTEP_UNSUPPORTED);
   uint32_t pc=0;int ended;
   if(gh_actor_motion_step_00157c18(m,*s->runtime.canonical_rate,policy,&ended,&pc))
    return fail(s,pc?pc:0x157c18,f,GH_OBJSTEP_CALLEE);
   const int16_t wait=(int16_t)half(p+0x984);
   if(wait<=0){p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;}
   sh(p+0x984,(uint16_t)(wait-1));s->special_phase=2;
  }else if(p[0x2f5]==2){
   gh_object_step_status status=GH_OBJSTEP_OK;
   if(!p[0x2f6]||(s->om35d_activation_stage&&s->om35d_activation_stage<6))
    status=begin35d_descent(s,f);
   else if(p[0x2f6]==1)status=travel35d(s,1,f);
   else if(p[0x2f6]!=2||p[0x2f7]||p[0xaf0]||word(p+0xaf4)||!(word(p+0x250)&2u)||!(word(p+0x5b8)&0x2000u))
    return fail(s,0x1af680,f,GH_OBJSTEP_UNSUPPORTED);
   if(status)return status;
   s->special_phase=2;
  }else if(p[0x2f5])return fail(s,0x1b0838,f,GH_OBJSTEP_UNSUPPORTED);
 }
 if(s->special_phase==1){
  if(!s->environment_bound||!s->environment.player_binding_known||!s->environment.current_player||!s->environment.current_player->alias_f0||!s->object->view.alias_f0)return fail(s,0x2db6b0,f,GH_OBJSTEP_UNSUPPORTED);
  const uint8_t*a=s->object->view.alias_f0,*b=s->environment.current_player->alias_f0;float d[3];for(unsigned k=0;k<3;k++){d[k]=add(number(a+4*k),-number(b+4*k));if(!isfinite(d[k]))return fail(s,0x1af230,f,GH_OBJSTEP_UNSUPPORTED);}
  if(p[0x2f6]==0){p[0x2f7]=0;p[0x2f6]=1;}
  if(p[0x2f6]==2){
   /* Original case2 uses signed984 and full 1F7E28 squared distance.
    * The positive-timer wait requires no new MT or effect. The activation
    * prefix binds the original part0 cOmSub and same-owner SetEffect4A;
    * each following caller stage advances only after its real service. */
   const uint16_t timer=(uint16_t)half(p+0x984);
   if(!timer||timer>=0x8000){
    const gh_object_step_status status=activate35d_prefix(s,f);if(status)return status;
    ((gh_om35d_state*)s->object->initialization)->travel=s->sub_motion;
    /* Both paths join the signed timer decrement at 1AF564. */
    sh(p+0x984,(uint16_t)(timer-1u));
   }else{
   const float distance=add(add(mul(d[0],d[0]),mul(d[1],d[1])),mul(d[2],d[2]));
   if(!isfinite(distance))return fail(s,0x1f7e28,f,GH_OBJSTEP_UNSUPPORTED);
   if(distance>=25){p[0x2f7]=0;p[0x2f6]=1;}
   sh(p+0x984,(uint16_t)(timer-1u));
   }
  }else if(p[0x2f6]==1){
  if(fabsf(d[1])<1.5f&&add(mul(d[0],d[0]),mul(d[2],d[2]))<25){
   if(!word(p+0x980)){uint32_t raw;if(gh_game_mt_next_0030f348(&s->runtime.init->random,&raw))return fail(s,0x31d000,f,GH_OBJSTEP_UNSUPPORTED);uint32_t bits=gh_frame_unit_bits_0030f518_word(raw);float u;memcpy(&u,&bits,4);uint32_t selection=u<=.33f?1:u<=.66f?2:3;put(p+0x980,selection);sh(p+0x984,selection==1?0:selection==2?150:300);}
   p[0x2f7]=0;p[0x2f6]=2;
  }
  }else if(p[0x2f6]==3){
   const gh_object_step_status status=travel35d(s,0,f);if(status)return status;
  }else if(p[0x2f6]==4){
   sh(p+0x984,600);p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;
  }else return fail(s,0x1af230,f,GH_OBJSTEP_UNSUPPORTED);
  s->special_phase=2;
 }
 if(s->special_phase==2){
  const gh_hitarea_object*h=c->hitarea_created?&c->hitarea:NULL;if(h&&h->state!=s->runtime.init)return fail(s,0x1b7380,f,GH_OBJSTEP_ARGUMENT);
  int hit=0;uint32_t pc=0;gh_om_damage_status e=gh_om_check_damage_001b7380(&s->damage_calls[0],&s->object->view,h,s->runtime.init->heat+0x10,policy,&hit,&pc);
  if(e)return fail(s,pc?pc:0x1b7380,f,GH_OBJSTEP_CALLEE);
  if(hit){unsigned hp=half(p+0x54a);if(!hp||hp>=0x8000){p[0x2f4]=1;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;put(p+0x5b0,word(p+0x5b0)|1u);}else return fail(s,0x1aeea8,f,GH_OBJSTEP_UNSUPPORTED);}
  s->special_phase=3;
 }
 if(s->special_phase==3){
  int current=(int16_t)half(p+0x54a),maximum=(int16_t)half(p+0x548);if(!maximum)return fail(s,0x1b00b8,f,GH_OBJSTEP_UNSUPPORTED);volatile float ratio=(float)current/(float)maximum;
  if(c->model.part_count>1){const gh_actor_part*part;if(gh_actor_model_part_at(&c->model,1,&part)||!part->alias_d0)return fail(s,0x1b0110,f,GH_OBJSTEP_CALLEE);float y=add(number(p+0x60c),-mul(ratio,.4f));memcpy(part->alias_d0+4,&y,4);}
  float scale=add(mul(ratio,.5f),.5f);for(unsigned i=0;i<c->model.script.mesh_count;i++){const gh_actor_node_packets*packet;if(gh_actor_model_packet_at(&c->model,i,&packet))return fail(s,0x1b71a0,f,GH_OBJSTEP_CALLEE);if(!packet->node[0x40c]){put(packet->node+0x3a0,0x3f800000);memcpy(packet->node+0x3a4,&scale,4);memcpy(packet->node+0x3a8,&scale,4);}}
  s->special_phase=4;
 }
 if(s->special_phase==4){if(p[0xaf0]==1&&!(word(p+0x5b0)&2u)){
  /* Public MIT1B7EE0: preserve the verified outside-radius/no-prompt path.
   * The in-range action publication is still a separate dependency. */
  gh_player_target_bindings bindings={.elf=c->bindings->elf,.elf_bytes=c->bindings->elf_bytes};
  gh_player_target target={.handle=s->handle,.view=s->object->view};float origin[3];uint32_t pc=0;
  if(gh_player_throw_target_position(&bindings,&target,origin,&pc))return fail(s,pc?pc:0x1b7ee0,f,GH_OBJSTEP_UNSUPPORTED);
  const gh_title_player_view *player=s->environment.current_player;
  if(!player||!player->alias_f0)return fail(s,0x2db6b0,f,GH_OBJSTEP_UNSUPPORTED);
  float distance=0;for(unsigned i=0;i<3;i++){const float d=add(number(player->alias_f0+4*i),-origin[i]);distance=add(distance,mul(d,d));}
  if(!isfinite(distance)||distance<4.0f)return fail(s,0x1b7ee0,f,GH_OBJSTEP_UNSUPPORTED);
 }if((int16_t)half(p+0x986)>0)return fail(s,0x1aef40,f,GH_OBJSTEP_UNSUPPORTED);s->special_phase=5;}
 if(s->special_phase==5){memcpy(p+0x5a8,&s->runtime_rate,4);gh_object_step_status e=model_rate(s,s->runtime_rate,f);if(e)return e;s->node_index=0;s->special_phase=6;}
 if(s->special_phase==6){int hit=0;uint32_t pc=0;gh_solid_unit_status e=gh_collision_solid_step_resume_001348e8(s->runtime.solids,&s->object->view,policy,&s->solid_frame,&hit,&pc);if(e)return fail(s,pc?pc:0x1348e8,f,GH_OBJSTEP_CALLEE);s->special_phase=7;}
 return GH_OBJSTEP_OK;
}
/* Scripted VT+A4 and a lethal ordinary hit share these four state
 * bytes and request bit. Only the scripted leaf has the broken-bit guard;
 * its caller must not run damage, change HP, or mark RoomSave broken. */
static void om_request_break_state(uint8_t *p)
{
  put(p + 0x5b0, word(p + 0x5b0) | 1u);
  p[0x2f4] = 2;
  p[0x2f5] = p[0x2f6] = p[0x2f7] = 0;
}

/* These classes share the CORE7 fragment path. Factory ownership
 * and the actual part count are checked before changing the object. */
int gh_om_is_core7_fragment(unsigned kind)
{
  return gh_om_is_ceramic_fragment(kind) || kind == 0x320 || kind == 0x42f || kind == 0x381;
}

gh_object_step_status gh_om_start_break_001c3b98(gh_actor_model *model, uint32_t *frontier)
{
  if (!frontier)
    return GH_OBJSTEP_ARGUMENT;
  *frontier = 0x1c3b98;
  const gh_om_factory *factory = NULL;
  const gh_om_object *object = gh_om_registered_model_owner(model, &factory);
  if (!object || !factory || !object->initialization || !model->bound || !model->ready ||
      !model->parts_ready || model->root.bytes != object->view.bytes ||
      model->root.size != object->view.size || model->root.alias_f0 != object->view.alias_f0 ||
      object->view.size < 0x5b4 || object->source.size < 64 ||
      object->source.type != gh_om_record_type(object->source.bytes, object->source.version) ||
      !object->resource_manager ||
      gh_game_objects_validate_source(object->resource_manager, &object->resource.source,
                                      object->resource.bytes, object->resource.file_extent))
    return GH_OBJSTEP_UNSUPPORTED;
  const gh_om_initializer_bindings *bindings = object->initialization->bindings;
  const uint32_t vtable = word(object->view.bytes + 0x214);
  if (!bindings || bindings != factory->bindings.initializer || bindings->work != model->work ||
      vtable != object->view.original_vtable214 || vtable != model->root.original_vtable214 ||
      vtable > UINT32_MAX - 0xa8u || half(object->view.bytes + 0x2fe) != object->source.type)
    return GH_OBJSTEP_UNSUPPORTED;
  const uint8_t *dispatch = gh_elf_file_span(bindings->elf, bindings->elf_bytes, vtable + 0xa0u, 8);
  /* The native leaf requires an unadjusted cOm owner. Other A4 handlers
  * and nonzero this-adjustments remain separate operations. */
  if (!dispatch || gh_elf_le32(dispatch) || gh_elf_le32(dispatch + 4) != 0x1c3b98)
    return GH_OBJSTEP_UNSUPPORTED;
  if (!(word(object->view.bytes + 0x5b0) & 2u))
    om_request_break_state(object->view.bytes);
  *frontier = 0;
  return GH_OBJSTEP_OK;
}

static void hit_transition(gh_om_frame_state*s,unsigned index,const gh_hitarea_object*h){
 uint8_t*p=s->object->view.bytes;uint32_t kind=s->object->source.type;int dead=0;unsigned state=1;
 if(kind==0x307||kind==0x322||kind==0x323||kind==0x346||ol12_pair(s->object)){size_t hp=kind==0x307?0xcd2:kind==0x346?0xd98:ol12_pair(s->object)?0xd38:0x9d8,selector=kind==0x307?0xcd6:kind==0x346?0xd9c:ol12_pair(s->object)?0xd3c:0x9da;uint32_t next=half(p+hp+index*2)-word(h->bytes+0x4c);sh(p+hp+index*2,(uint16_t)next);dead=(next&0x8000)!=0;if(dead)p[selector]=(uint8_t)index;}
 else if(plain(s->object))dead=1;
 else if(kind!=0x310){unsigned hp=half(p+0x54a);dead=hp>=0x8000||hp==0;}
 if(dead){om_request_break_state(p);return;}p[0x2f4]=(uint8_t)state;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
}

/* Both 30E and 324 use the same original state table at 004297B8.
 * Separate resumable steps retain the order of the effect, sound and cleanup. */
static gh_object_step_status plain_break(gh_om_frame_state *s, const gh_boot_work *w,
 gh_static_transform_policy policy, uint32_t *f) {
 gh_om_object *o = s->object;
 gh_om_init_state *c = common(s);
 uint8_t *p = o->view.bytes;
 if (o->view.size < 0x606 || !c) return fail(s, 0x1bfd28, f, GH_OBJSTEP_ARGUMENT);
 if (policy != GH_STATIC_BINARY32_REFERENCE) return fail(s, 0x1bfd28, f, GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc = 0;
 if (p[0x2f5] == 0) {
  if (!s->special_phase) {
   if (!s->runtime_bound || !s->runtime.break_effect || !o->view.alias_f0)
    return fail(s, 0x306528, f, GH_OBJSTEP_UNSUPPORTED);
   float yaw;
   if (gh_game_angle_001f8180(number(p + 0x5c0), number(p + 0x5c8), &yaw,
       GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc))
    return fail(s, pc ? pc : 0x1f8180, f, GH_OBJSTEP_UNSUPPORTED);
   uint32_t position[3], yaw_bits;
   memcpy(position, o->view.alias_f0, sizeof(position));
   memcpy(&yaw_bits, &yaw, sizeof(yaw_bits));
   gh_object_step_status status = s->runtime.break_effect(s->runtime.context,
       &c->model, position, yaw_bits, &pc);
   if (status) return fail(s, pc ? pc : 0x306528, f, status);
   s->special_phase = 1;
  }
  if (s->special_phase == 1) {
   if (!s->runtime.break_sound) return fail(s, 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
   s->break_sound = (gh_motion_sound_request){.model=&c->model, .actor=&o->view,
     .bank=2, .program=10};
   uint32_t handle = 0;
   gh_actor_motion_status status = s->runtime.break_sound(s->runtime.context,
       &s->break_sound, &handle, &pc);
   if (status) return fail(s, pc ? pc : 0x2cba48, f,
       status == GH_ACTOR_MOTION_UNSUPPORTED ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_CALLEE);
   s->special_phase = 2;
  }
  if (s->special_phase == 2) {
   if (word(p + 0x600)) return fail(s, 0x1fd668, f, GH_OBJSTEP_UNSUPPORTED);
   if (c->hitarea_created && gh_hitarea_object_set_active_001fd668(&c->hitarea, 0, &pc))
    return fail(s, pc ? pc : 0x1fd668, f, GH_OBJSTEP_CALLEE);
   s->special_phase = 3;
  }
  if (s->special_phase == 3) {
   if (gh_actor_model_node_mask_flags(&c->model, 0, 0x380, UINT32_MAX, 0x2001u))
    return fail(s, 0x14b6f8, f, GH_OBJSTEP_CALLEE);
   put(p + 0x250, word(p + 0x250) | 0x10000u);
   if (!(word(p + 0x5b8) & 0x200u) && !(word((const uint8_t *)w + 0x5e4) & 0x1000000u))
    put(p + 0x5b8, word(p + 0x5b8) & ~0x40u);
   s->special_phase = 4;
  }
  if (s->special_phase == 4) {
   uint64_t key = (uint64_t)word(p + 0x53c) << 32 | word(p + 0x538);
   if (gh_room_state_mark_object_broken_002becb0(s->factory->bindings.room_state, key))
    return fail(s, 0x2becb0, f, GH_OBJSTEP_CALLEE);
   s->special_phase = 5;
  }
  if (s->special_phase == 5) {
   uint64_t key = (uint64_t)word(p + 0x544) << 32 | word(p + 0x540);
   if (!s->runtime.break_collision) return fail(s, 0x1331b8, f, GH_OBJSTEP_UNSUPPORTED);
   gh_object_step_status status = s->runtime.break_collision(s->runtime.context, key, &pc);
   if (status) return fail(s, pc ? pc : 0x1331b8, f, status);
   s->special_phase = 6;
  }
  if (s->special_phase == 6) {
   if (gh_collision_solid_release_unit_001347e8(s->runtime.solids, &o->view, &pc))
    return fail(s, pc ? pc : 0x1347e8, f, GH_OBJSTEP_CALLEE);
   const uint32_t flags = word(p + 0x5b0), item = word(p + 0x560);
   s->special_phase = (flags & 0x12u) || item == 0xffffu || item == 0x9c3u ? 8 : 7;
   put(p + 0x5b0, flags | 0x10u);
  }
  if (s->special_phase == 7) return fail(s, 0x2923e8, f, GH_OBJSTEP_UNSUPPORTED);
  put(p + 0x5b0, (word(p + 0x5b0) & ~8u) | 2u);
  p[0x2f5] = 1;
  p[0x2f6] = p[0x2f7] = 0;
  sh(p + 0x604, 30);
 }

 switch (p[0x2f5]) {
  case 1:
  case 2: {
   uint16_t next = (uint16_t)(half(p + 0x604) - 1u);
   int remaining = next < 0x8000u ? (int)next : (int)next - 0x10000;
   sh(p + 0x604, next);
   if (p[0x2f5] == 2) {
    volatile float opacity = (float)remaining / 15.0f;
    float value = opacity;
    memcpy(p + 0x24c, &value, sizeof(value));
   }
   if (remaining > 0) return GH_OBJSTEP_OK;
   if (p[0x2f5] == 1) sh(p + 0x604, 15);
   p[0x2f5]++;
   p[0x2f6] = p[0x2f7] = 0;
   break;
  }
  case 3:
   p[0x2f4] = 3;
   p[0x2f5] = p[0x2f6] = p[0x2f7] = 0;
   break;
 }
 return GH_OBJSTEP_OK;
}

static gh_object_step_status remove_object(gh_om_frame_state *s, uint32_t *f) {
 uint8_t *flags = s->object->view.bytes + 0x250;
 if (word(flags) & 0x80000000u) return GH_OBJSTEP_OK;
 if (!s->runtime_bound || !s->runtime.remove_sound)
  return fail(s, 0x2cbe18, f, GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc = 0;
 gh_object_step_status status = s->runtime.remove_sound(s->runtime.context, &common(s)->model, &pc);
 if (status) return fail(s, pc ? pc : 0x2cbe18, f, status);
 /* The supported vtable +4C targets the empty base 0014E928. */
 put(flags, word(flags) | 0x80000002u);
 return GH_OBJSTEP_OK;
}

static float fragment_random(gh_game_mt *random,int unit)
{
 uint32_t word=0;
 gh_game_mt_next_0030f348(random,&word);
 uint32_t bits=unit?gh_frame_unit_bits_0030f518_word(word):
  gh_frame_jitter_bits_0031d020_word(word);
 float value;
 memcpy(&value,&bits,4);
 return value;
}

static unsigned fragment_capacity(uint16_t kind)
{
 const gh_om_fragment_profile *profile=gh_om_fragment_profile_for(kind);
 if(profile)return profile->fragments;
 return kind==0x303?10:(kind==0x319||kind==0x320)?5:(kind==0x31a||kind==0x339)?4:6;
}

static gh_object_step_status fragment_spawn_001c3540(gh_om_frame_state *state,
 uint32_t *frontier)
{
 gh_om_init_state *owner=common(state);
 gh_om303_state *fragments=(gh_om303_state*)state->object->initialization;
 gh_actor_model *model=&owner->model;
 uint8_t *actor=state->object->view.bytes;
 if(!state->runtime.fragment_atan_coeff||!state->runtime.init||word(actor+0x600)||
    model->part_count!=actor[0x2b4]||actor[0x60c]!=fragment_capacity(state->object->source.type)||
    state->object->view.size<0x620+(size_t)actor[0x60c]*0x60||fragments->segments!=actor+0x620)
  return fail(state,0x1c3540,frontier,GH_OBJSTEP_UNSUPPORTED);
 const unsigned count=model->part_count<actor[0x60c]?model->part_count:actor[0x60c];
 uint32_t entry=0;
 if(owner->hitarea_created&&gh_hitarea_object_set_active_001fd668(&owner->hitarea,0,&entry))
  return fail(state,entry?entry:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
 for(unsigned i=0;i<model->script.mesh_count;i++){
  const gh_actor_node_packets *packet;
  if(gh_actor_model_packet_at(model,i,&packet))return fail(state,0x14b6f8,frontier,GH_OBJSTEP_CALLEE);
  uint8_t *node=packet->node;
  uint32_t flags=word(node+0x380);
  if(node[0x40c]==0)put(node+0x380,flags|0x2001u);
  else if(node[0x40c]==0x40)put(node+0x380,(flags&~1u)|0x2000u);
 }
 put(actor+0x250,word(actor+0x250)|0x10000u);
 for(unsigned i=1;i<count;i++){
  uint8_t *part=model->parts[i].bytes;
  put(part+0x154,word(part+0x154)&~0x18u);
 }
 if(gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE))
  return fail(state,model->frontier?model->frontier:0x149eb8,frontier,GH_OBJSTEP_CALLEE);
 float position[10][3],euler[10][3];
 for(unsigned i=0;i<count;i++){
  const uint8_t *part=model->parts[i].bytes;
  float matrix[16];
  memcpy(matrix,part+0x80,sizeof(matrix));
  memcpy(position[i],matrix+12,sizeof(position[i]));
  if(gh_actor_matrix_extract_euler_00147c88(matrix,state->runtime.fragment_atan_coeff,
     euler[i],GH_STATIC_BINARY32_REFERENCE,&entry))
   return fail(state,entry?entry:0x147c88,frontier,GH_OBJSTEP_UNSUPPORTED);
 }
 gh_game_mt *random=&state->runtime.init->random;
 if(random->index>624)return fail(state,0x31cfe0,frontier,GH_OBJSTEP_ARGUMENT);
 float kick[3]={mul(number(actor+0x5c0),.01f),
  add(mul(number(actor+0x5c4),.01f),.099999994f),mul(number(actor+0x5c8),.01f)};
 for(unsigned i=0;i<count;i++){
  uint8_t *part=model->parts[i].bytes,*record=fragments->segments+i*0x60;
  const float velocity_x=fragment_random(random,0);
  const float velocity_y=fragment_random(random,1);
  const float velocity_z=fragment_random(random,0);
  /*1C3224 obtains this object's world origin, then1C3288 subtracts
   *rootY+2 from each part's worldY. Only403..405 scale the COMPLETE
   *kick+random velocity; all six original random draws remain consumed.*/
  float attenuation = 1.0f;
  const unsigned kind = state->object->source.type;
  if (kind >= 0x403 && kind <= 0x405) {
    if (!state->object->view.alias_f0)
      return fail(state, 0x1c3224, frontier, GH_OBJSTEP_ARGUMENT);
    const float height = add(add(position[i][1], -number(state->object->view.alias_f0 + 4)), -2.0f);
    if (!isfinite(height))
      return fail(state, 0x1c3288, frontier, GH_OBJSTEP_UNSUPPORTED);
    attenuation = height < 0 ? 1.0f : height < 2.0f ? mul(add(2.0f, -height), .5f) : 0.0f;
  }
  const float velocity[3] = {mul(add(kick[0], mul(velocity_x, .2f)), attenuation),
                             mul(add(kick[1], mul(velocity_y, .4f)), attenuation),
                             mul(add(kick[2], mul(velocity_z, .2f)), attenuation)};
  float spin[3];
  for(unsigned axis=0;axis<3;axis++)spin[axis]=mul(fragment_random(random,0),.1f);
  memcpy(record,position[i],12);
  memcpy(record+0x10,euler[i],12);
  memcpy(record+0x20,velocity,12);
  memcpy(record+0x30,spin,12);
  const uint32_t scale[3]={0x3f800000,0x3f800000,0x3f800000};
  memcpy(record+0x40,scale,sizeof(scale));
  if (kind >= 0x403 && kind <= 0x405) {
    put(record + 0x0c, 0x3f800000u); /*147C40 world-position homogeneous W.*/
    put(record + 0x4c, 0x3f800000u); /*1C3504: original scale's fourth lane.*/
  }
  put(record+0x50,0); /* Attached part matrix uses the same typed index. */
  record[0x54]=1;
  put(record+0x58,0xbca3d70a);
  put(part+0x154,word(part+0x154)|0x18u);
 }
 return GH_OBJSTEP_OK;
}

static gh_object_step_status fragment_tick_records(gh_om_frame_state *s,const gh_boot_work *work,
 gh_actor_model *model,uint8_t *segments,unsigned first,unsigned maximum,uint32_t *f)
{
 enum { MAX_FRAGMENTS = 20 };
 if(maximum>MAX_FRAGMENTS||first>maximum||!model||!segments)
  return fail(s,0x173900,f,GH_OBJSTEP_ARGUMENT);
 uint8_t *actor=s->object->view.bytes;
 const unsigned count=model->part_count<maximum?model->part_count:maximum;
 const float rate=mul(number(s->runtime.init->enemies+0x548),number((const uint8_t *)work+0x574));
 if(actor[0x2b4]!=model->part_count||!isfinite(rate)||count>MAX_FRAGMENTS)
  return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
 uint8_t records[MAX_FRAGMENTS][0x60];
 float matrices[MAX_FRAGMENTS][16];
 memset(matrices,0,sizeof(matrices));
 uint32_t frontier=0;
 for(unsigned i=first;i<count;i++){
  uint8_t *record=records[i];
  memcpy(record,segments+i*0x60,0x60);
  if(record[0x54]!=1)continue;
  for(unsigned j=0;j<16;j+=4){
   const float position=add(number(record+j),mul(number(record+0x20+j),rate));
   const float euler=add(number(record+0x10+j),mul(number(record+0x30+j),rate));
   memcpy(record+j,&position,4);
   memcpy(record+0x10+j,&euler,4);
  }
  float angles[4],position[3],scale[3];
  memcpy(angles,record+0x10,16);memcpy(position,record,12);memcpy(scale,record+0x40,12);
  if(gh_actor_euler_adjust_001f7da0(angles,angles,GH_STATIC_BINARY32_REFERENCE,&frontier)||
     gh_actor_matrix_compose_00147a48(position,angles,scale,0,matrices[i],GH_STATIC_BINARY32_REFERENCE,&frontier))
   return fail(s,frontier?frontier:0x147bf8,f,GH_OBJSTEP_CALLEE);
  memcpy(record+0x10,angles,16);
  const float y=add(number(record+0x24),mul(number(record+0x58),rate));
  memcpy(record+0x24,&y,4);
  if(y< -1000.0f)record[0x54]=0;
 }
 for(unsigned i=first;i<count;i++){
  uint8_t *live=segments+i*0x60;
  if(live[0x54]!=1)continue;
  memcpy(live,records[i],0x60);
  memcpy(model->parts[i].bytes+0x80,matrices[i],sizeof(matrices[i]));
 }
 return GH_OBJSTEP_OK;
}

static gh_object_step_status fragment_tick(gh_om_frame_state *s,const gh_boot_work *work,
 unsigned first,unsigned maximum,uint32_t *f)
{
 gh_om303_state *fragment=(gh_om303_state *)s->object->initialization;
 return fragment_tick_records(s,work,&fragment->common.model,fragment->segments,first,maximum,f);
}

const gh_om_factory *gh_om_r700_pillar_factory(const gh_actor_model *model)
{
  const gh_om_factory *factory = NULL;
  const gh_om_object *o = gh_om_registered_model_owner(model, &factory);
  if (!o || model->work->room != 0x700 || !o->initialization || !model->ready || !o->view.bytes ||
      !o->view.alias_f0 || o->view.alias_f0 != model->root.alias_f0 || o->source.type < 0x403 ||
      o->source.type > 0x405)
    return NULL;
  const gh_om_fragment_profile *profile = gh_om_fragment_profile_for(o->source.type);
  const gh_om303_state *fragment = (const gh_om303_state *)o->initialization;
  const uint8_t *p = o->view.bytes;
  if (!profile || profile->bytes != o->view.size || profile->bytes != model->root.size ||
      profile->vtable != o->view.original_vtable214 || word(p + 0x214) != profile->vtable ||
      half(p + 0x2fe) != profile->kind || fragment->stage != 5 || &fragment->common.model != model ||
      fragment->common.object != o || p[0x60c] != profile->fragments || fragment->segments != p + 0x620 ||
      (size_t)profile->fragments * 0x60 + 0x620 > o->view.size || word(p + 0x5ec))
    return NULL;
  return factory;
}

static gh_object_step_status fragment_break_001c2da0(gh_om_frame_state *s,const gh_boot_work *work,
 gh_static_transform_policy policy,uint32_t *f)
{
 gh_om_object *object=s->object;
 gh_om_init_state *owner=common(s);
 uint8_t *actor=object->view.bytes;
 const int pillar=object->source.type>=0x403&&object->source.type<=0x405;
 if(pillar&&(!owner||gh_om_r700_pillar_factory(&owner->model)!=s->factory))
  return fail(s,0x1c2da0,f,GH_OBJSTEP_UNSUPPORTED);
 const int grave=gh_om_is_grave_fragment(object->source.type);
 const int ceramic=grave||gh_om_is_core7_fragment(object->source.type);
 uint32_t entry=0;
 if(policy!=GH_STATIC_BINARY32_REFERENCE||!s->runtime_bound||!owner||!object->view.alias_f0)
  return fail(s,0x1c2da0,f,GH_OBJSTEP_UNSUPPORTED);
 if(!actor[0x2f5]&&s->special_phase!=8){
  if(!s->special_phase){
   if(word(actor+0x5ec)!=(pillar?0u:grave?0x11u:ceramic?7u:0xc9u)||!s->runtime.break_effect)
    return fail(s,0x306838,f,GH_OBJSTEP_UNSUPPORTED);
   uint32_t position[3];
   memcpy(position,object->view.alias_f0,sizeof(position));
   gh_object_step_status status=s->runtime.break_effect(s->runtime.context,&owner->model,position,0,&entry);
   if(status)return fail(s,entry?entry:0x306838,f,status);
   s->special_phase=1;
  }
  if(s->special_phase==1){
   /* 16FEA0, 170188 and 170470 override the generic +5F6 program. */
   const int16_t program=pillar?0:(int16_t)half(actor+0x5f6);
   if(program>=0){
    if(!s->runtime.break_sound)return fail(s,0x2cba48,f,GH_OBJSTEP_UNSUPPORTED);
    s->break_sound=(gh_motion_sound_request){.model=&owner->model,.actor=&object->view,.bank=2,.program=program};
    uint32_t handle=0;
    gh_actor_motion_status status=s->runtime.break_sound(s->runtime.context,&s->break_sound,&handle,&entry);
    if(status)return fail(s,entry?entry:0x2cba48,f,
      status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
   }
   s->special_phase=pillar||object->source.type==0x32f?10:2;
  }
  /* 4259D8+C4 dispatches 19C050. The second call is unconditional,
   * even for a negative +5F6. A busy voice must not replay the first. */
  if(s->special_phase==10){
   if(!s->runtime.break_sound||(!pillar&&(object->source.type!=0x32f||
      gh_om_fragment_break_factory(&owner->model)!=s->factory)))
    return fail(s,0x19c050,f,GH_OBJSTEP_UNSUPPORTED);
   s->break_sound=(gh_motion_sound_request){.model=&owner->model,.actor=&object->view,.bank=2,.program=pillar?2:0x13};
   uint32_t handle=0;
   gh_actor_motion_status status=s->runtime.break_sound(s->runtime.context,&s->break_sound,&handle,&entry);
   if(status)return fail(s,entry?entry:0x2cba48,f,
      status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
   s->special_phase=2;
  }
  if(s->special_phase==2){
   gh_object_step_status status=fragment_spawn_001c3540(s,f);
   if(status)return status;
   s->special_phase=3;
  }
  if(s->special_phase==3){
   if(!(word(actor+0x5b8)&0x200u)&&!(word((const uint8_t *)work+0x5e4)&0x1000000u))
    put(actor+0x5b8,word(actor+0x5b8)&~0x40u);
   const uint64_t key=(uint64_t)word(actor+0x53c)<<32|word(actor+0x538);
   if(gh_room_state_mark_object_broken_002becb0(s->factory->bindings.room_state,key))
    return fail(s,0x2becb0,f,GH_OBJSTEP_CALLEE);
   s->special_phase=4;
  }
  if(s->special_phase==4){
   if(!s->runtime.break_collision)return fail(s,0x1331b8,f,GH_OBJSTEP_UNSUPPORTED);
   const uint64_t key=(uint64_t)word(actor+0x544)<<32|word(actor+0x540);
   gh_object_step_status status=s->runtime.break_collision(s->runtime.context,key,&entry);
   if(status)return fail(s,entry?entry:0x1331b8,f,status);
   s->special_phase=5;
  }
  if(s->special_phase==5){
   if(gh_collision_solid_release_unit_001347e8(s->runtime.solids,&object->view,&entry))
    return fail(s,entry?entry:0x1347e8,f,GH_OBJSTEP_CALLEE);
   s->special_phase=6;
  }
  if(s->special_phase==6){
   const uint32_t flags=word(actor+0x5b0),item=word(actor+0x560);
   if(!(flags&0x12u)&&item!=0xffffu&&item!=0x9c3u){
    /* 1B7BB8 commits 0x10 before the configured-item call. Retain the
     * pending call on retry even though its once-only flag is now set. */
    if(ceramic){put(actor+0x5b0,flags|0x10u);s->special_phase=9;}
    return fail(s,0x2923e8,f,GH_OBJSTEP_UNSUPPORTED);
   }
   put(actor+0x5b0,(flags&~8u)|0x12u);
   s->special_phase=7;
  }
  if(s->special_phase==9)return fail(s,0x2923e8,f,GH_OBJSTEP_UNSUPPORTED);
  gh_om303_state *fragment=(gh_om303_state*)object->initialization;
  if(ceramic&&fragment->sphere_created){
   if(gh_hitarea_object_set_active_timed_001fd718(&fragment->sphere_unit,1,4,&entry))
    return fail(s,entry?entry:0x1fd718,f,GH_OBJSTEP_CALLEE);
  }else if(word(actor+0x604))return fail(s,0x1fd718,f,GH_OBJSTEP_UNSUPPORTED);
  actor[0x2f5]=1;
  actor[0x2f6]=actor[0x2f7]=0;
  sh(actor+0x60e,30);
 }
 if(s->special_phase!=8){
  switch(actor[0x2f5]){
  case 1:case 2:{
   const uint16_t bits=(uint16_t)(half(actor+0x60e)-1u);
   const int remaining=(int16_t)bits;
   sh(actor+0x60e,bits);
   if(actor[0x2f5]==2){
    const volatile float opacity=(float)remaining/15.0f;
    const float value=opacity;
    memcpy(actor+0x24c,&value,4);
   }
   if(remaining<=0){
    if(actor[0x2f5]==1)sh(actor+0x60e,15);
    actor[0x2f5]++;
    actor[0x2f6]=actor[0x2f7]=0;
   }
   break;
  }
  case 3:actor[0x2f4]=3;actor[0x2f5]=actor[0x2f6]=actor[0x2f7]=0;break;
  }
  s->special_phase=8;
 }
 gh_om303_state *fragment=(gh_om303_state*)s->object->initialization;
 const unsigned capacity=fragment_capacity(s->object->source.type);
 if(actor[0x60c]!=capacity||fragment->segments!=actor+0x620)
  return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
 return fragment_tick(s,work,0,capacity,f);
}

/* 292048 preserves 9C1. It enters the random-item branch at 292650
 * without the ordinary unspecified-item pity roll. */
static int om3b3_drop_source(const gh_om_frame_state *s)
{
  const gh_om_object *o = s->object;
  const gh_om_factory *factory = NULL;
  return o && o->runtime_kind == 0x3b3 && o->initialization && o->handle == s->handle &&
         gh_om3b3_registered_owner(&o->initialization->model, &factory) == o && factory == s->factory &&
         o->view.bytes[0x2f4] == 3 && !o->view.bytes[0x2f5] && word(o->view.bytes + 0x560) == 0x9c1 &&
         (word(o->view.bytes + 0x5b0) & 1u);
}

static gh_object_step_status box_fragments_spawn(gh_om_frame_state *s,uint32_t *f)
{
  const int ticket = om3b3_drop_source(s);
  gh_om_init_state *common = s->object->initialization;
  gh_actor_model *model = &common->model;
  uint8_t *segments = ticket ? s->object->view.bytes + 0x660 : ((gh_om303_state *)common)->segments;
  uint8_t *actor = s->object->view.bytes;
  uint32_t pc = 0;
  const int kind304 = s->object->source.type == 0x304;
  const int kind33f = s->object->source.type == 0x33f;
  const uint16_t kind = s->object->source.type;
  const int r101_cylinder = kind == 0x30b || kind == 0x30c;
  const int cylinder = kind == 0x332 || kind == 0x301 || r101_cylinder || ticket;
  const unsigned first = kind304 ? 0 : 1, limit = ticket ? 8 : (kind304 || cylinder) ? 6 : kind33f ? 13 : 9;
  const uint32_t entry = ticket                            ? 0x1b4f48
                         : kind == 0x301                   ? 0x1873f0
                         : kind304                         ? 0x188798
                         : kind == 0x30b                   ? 0x18d8f8
                         : kind == 0x30c                   ? 0x18e6b0
                         : cylinder                        ? 0x19cfe0
                         : kind33f                         ? 0x19fb20
                         : s->object->source.type == 0x309 ? 0x18bd10
                         : s->object->source.type == 0x325 ? 0x199a38
                                                           : 0x18cb18;
  const unsigned count = model->part_count < limit ? model->part_count : limit;
  /* 188798, 18CB18 and 19FB20 share the mesh/part changes but have different
  * starting indices and record storage. */
  if (!model->part_count || model->part_count != actor[0x2b4] || model->script.mesh_count < 2 ||
      !s->runtime.fragment_atan_coeff || segments != actor + (kind304 ? 0x610 : 0x660) ||
      (!ticket && word(actor + (kind304 ? 0x604 : 0x650))))
    return fail(s, entry, f, GH_OBJSTEP_UNSUPPORTED);
  if (common->hitarea_created && gh_hitarea_object_set_active_001fd668(&common->hitarea, 0, &pc))
    return fail(s, pc ? pc : 0x1fd668, f, GH_OBJSTEP_CALLEE);
  if (cylinder) {
    /* 1B7280/1B7300 select the authored layer across the mesh list. */
    for (unsigned i = 0; i < model->script.mesh_count; i++) {
      const gh_actor_node_packets *packet;
      if (gh_actor_model_packet_at(model, i, &packet))
        return fail(s, 0x14b6f8, f, GH_OBJSTEP_CALLEE);
      uint8_t *node = packet->node;
      const uint32_t flags = word(node + 0x380);
      if (!node[0x40c] || (ticket && node[0x40c] == 1))
        put(node + 0x380, flags | 0x2001u);
      else if (node[0x40c] == 0x40)
        put(node + 0x380, (flags & ~1u) | 0x2000u);
    }
 }else if(gh_actor_model_node_mask_flags(model,1,0x380,UINT32_MAX,0x2001u)||
          gh_actor_model_node_mask_flags(model,0,0x380,~1u,0x2000u))
  return fail(s,0x14b6f8,f,GH_OBJSTEP_CALLEE);
 put(actor+0x250,word(actor+0x250)|0x10000u);
 for(unsigned i=1;i<count;i++){
  uint8_t *part=model->parts[i].bytes;
  put(part+0x154,word(part+0x154)&~0x18u);
 }
 if(gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE))
  return fail(s,model->frontier?model->frontier:0x149eb8,f,GH_OBJSTEP_CALLEE);
 float position[13][3],angles[13][3];
 for(unsigned i=first;i<count;i++){
  float matrix[16];
  memcpy(matrix,model->parts[i].bytes+0x80,sizeof(matrix));
  memcpy(position[i],matrix+12,sizeof(position[i]));
  if(gh_actor_matrix_extract_euler_00147c88(matrix,s->runtime.fragment_atan_coeff,
      angles[i],GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x147c88,f,GH_OBJSTEP_UNSUPPORTED);
 }
 gh_game_mt *random=&s->runtime.init->random;
 if(random->index>624)return fail(s,0x31cfe0,f,GH_OBJSTEP_ARGUMENT);
 const float kick[3]={mul(number(actor+0x5c0),.01f),
     add(mul(number(actor+0x5c4),.01f),.099999994f),mul(number(actor+0x5c8),.01f)};
 for(unsigned i=first;i<count;i++){
  uint8_t *part=model->parts[i].bytes,*record=segments+(size_t)i*0x60;
  float velocity[3],spin[3];
  velocity[0]=add(kick[0],mul(fragment_random(random,0),.2f));
  velocity[1]=add(kick[1],mul(fragment_random(random,1),cylinder?.2f:.4f));
  velocity[2]=add(kick[2],mul(fragment_random(random,0),.2f));
  for(unsigned j=0;j<3;j++)spin[j]=mul(fragment_random(random,0),.1f);
  memcpy(record,position[i],12);
  memcpy(record+0x10,angles[i],12);
  memcpy(record+0x20,velocity,12);
  memcpy(record+0x30,spin,12);
  for(unsigned j=0;j<4;j++)put(record+0x40+j*4,0x3f800000u);
  put(record+0x50,0); /* Original part destination retains its typed identity. */
  record[0x54]=1;
  put(record+0x58,0xbca3d70au);
  put(part+0x154,word(part+0x154)|0x18u);
 }
 return GH_OBJSTEP_OK;
}

static gh_player_target_status om_drop_target_resolve(void *context,uint32_t handle,
 gh_title_player_view *out,uint32_t *frontier)
{
 gh_om_frame_state *s=context;
 if(!s->runtime.resolve_actor)return GH_PLAYER_TARGET_UNSUPPORTED;
 const gh_object_step_status status=s->runtime.resolve_actor(s->runtime.context,handle,out,frontier);
 return !status?GH_PLAYER_TARGET_OK:status==GH_OBJSTEP_UNSUPPORTED?GH_PLAYER_TARGET_UNSUPPORTED:GH_PLAYER_TARGET_CALLEE;
}

static int registered_om309_drop_owner(const gh_om_frame_state *s)
{
 const gh_om_object *object=s->object;
 return object&&object->source.type==0x309&&object->initialization&&
     object->view.original_vtable214==0x4237e8&&
     gh_om309_break_factory(&object->initialization->model)==s->factory;
}

/* 18C680 and 19F688 share 1B7908 with the R101 cylinders at
 * 18D470 and 18E228. Its 1B7BB8 continuation submits unconfigured
 * objects to 2923E8 with parameter zero.
 * The owner must still be the object in this room's pool on retry. */
int gh_om_box_lottery_owner(const gh_om_frame_state *s)
{
 if(!s||!s->factory)return 0;
 if(om3b3_drop_source(s))return (word(s->object->view.bytes+0x5b0)&0x12u)==0x10u;
 const gh_om_object *o=s->object;
 const gh_om_initializer_bindings *init=s->factory->bindings.initializer;
 if(!o||!o->registered||o->handle!=s->handle||!init||!init->work||init->work!=s->factory->bindings.work||
    !o->view.bytes||o->view.size<0x5b4||
    half(o->view.bytes+0x2fe)!=o->source.type||word(o->view.bytes+0x560)!=0xffffu||
    !(word(o->view.bytes+0x5b0)&0x10u))return 0;
 const int room=init->work->room;
 const int box=o->source.type==0x30a&&o->view.original_vtable214==0x4238d8;
 const int fixture=o->source.type==0x33f&&o->view.original_vtable214==0x4267f8;
 void *actual=NULL;
 return ((box&&(room==0x100||room==0x101||room==0x103||
    (room==0x105&&o->initialization&&gh_om30a_break_factory(&o->initialization->model)==s->factory)))||
    (fixture&&o->initialization&&gh_om33f_break_factory(&o->initialization->model)==s->factory)||
    (o->source.type==0x301&&o->initialization&&
     gh_om301_r702_break_factory(&o->initialization->model)==s->factory)||
    (room==0x101&&(o->source.type==0x30b||o->source.type==0x30c)&&o->initialization&&
     gh_om_r101_cylinder_break_factory(&o->initialization->model,NULL)==s->factory))&&
    !gh_room_object_lookup(s->factory->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,s->factory,&actual)&&actual==o;
}

#include "game_item_lottery.h"

/* 292650 continues the parameter-zero lottery after the pity gate. */
static gh_object_step_status gong_drop_choice_00292650(
    gh_om_frame_state *s,unsigned rank,unsigned difficulty,uint32_t *frontier)
{
 gh_game_init_state *init=s->runtime.init;
 gh_game_mt random=init->random;
 uint16_t kind=s->box_item_drop.selected_kind;
 if(!s->box_lottery_phase){
  uint32_t pc=gh_drop_choice_00292650(&random,rank,&kind);
  if(pc)return fail(s,pc,frontier,GH_OBJSTEP_CALLEE);
  if(kind==0x3df){
   if((!gh_om_box_lottery_owner(s)&&!registered_om309_drop_owner(s))||!s->object->view.alias_f0)
    return fail(s,0x291010,frontier,GH_OBJSTEP_UNSUPPORTED);
   /* Commit the primary choice before the resumable nearby query. */
   init->random=random;
   s->box_item_drop.selected_kind=kind;
   s->box_lottery_phase=1;
  }
 }
 if(s->box_lottery_phase==1){
  if(!gh_om_box_lottery_owner(s)&&!registered_om309_drop_owner(s))
   return fail(s,0x291010,frontier,GH_OBJSTEP_UNSUPPORTED);
  /* Original mode1: drop position, yaw0, range25, full cone. */
  const gh_om_initializer_bindings *initializer=s->factory->bindings.initializer;
  const gh_player_target_bindings targets={.pools=s->factory->bindings.pools,
      .actors=s->runtime.scene_tables,.resolve=om_drop_target_resolve,.context=s,
      .elf=initializer->elf,.elf_bytes=initializer->elf_bytes};
  float origin[3];memcpy(origin,s->object->view.alias_f0,sizeof(origin));
  gh_player_target nearby={0};uint32_t pc=0;
  const gh_player_target_status status=gh_death_drop_target_00291010(&targets,init,origin,&nearby,&pc);
  if(status)return fail(s,pc?pc:0x291010,frontier,GH_OBJSTEP_UNSUPPORTED);
  kind=0x3df;
  if(!nearby.handle){
   pc=gh_drop_alternate(&random,0x3e0,&kind);
   if(pc)return fail(s,pc,frontier,GH_OBJSTEP_CALLEE);
  }
 }
 const uint32_t result=gh_drop_finish_00292804(&random,GH_DROP_SCENERY,0xffff,
     (uint16_t)init->continue_count,difficulty,word(init->enemies+0x5a8),&kind);
 if(result)return fail(s,result,frontier,GH_OBJSTEP_CALLEE);
#ifdef GH_NATIVE_STARTUP_QA
 const unsigned room=s->factory->bindings.work->room;
 if(room==0x100||room==0x101||room==0x102||room==0x103)
  fprintf(stderr,"QA_R%03X_OM_DROP {\"handle\":%u,\"kind\":%u,\"selected_kind\":%u,\"rng_index\":%u}\n",
    room,s->object->handle,s->object->source.type,kind,random.index);
#endif
 init->random=random;
 s->box_lottery_phase=2;
 s->box_item_drop.selected_kind=kind;
 s->special_phase=7;
 return GH_OBJSTEP_OK;
}

static gh_object_step_status fragment30a_drop_002923e8(gh_om_frame_state *s,uint32_t *f)
{
 const gh_om_initializer_bindings *initializer=s->factory->bindings.initializer;
 gh_game_init_state *init=s->runtime.init;
 if(!initializer||!initializer->save.bytes||initializer->save.size<GH_CORE_SAVE_BYTES)
  return fail(s,0x1fa010,f,GH_OBJSTEP_UNSUPPORTED);
 /* 3BF160 is the immutable 1FA010 rank table in the reference ELF.
  * Current rank is derived from the same active save record every call. */
 const int16_t score=(int16_t)half(initializer->save.bytes+0x1c);
 const unsigned rank=score<1000?1:score<3000?2:score<4000?3:5;
 const unsigned difficulty=initializer->save.bytes[0x1f];
 if(s->special_phase==12)return gong_drop_choice_00292650(s,rank,difficulty,f);
 int success;
 const uint32_t pc = gh_drop_pity_00292498(init, rank, difficulty, &success);
 if (pc)
   return fail(s, pc, f, pc == 0x31cfe0 ? GH_OBJSTEP_CALLEE : GH_OBJSTEP_UNSUPPORTED);
 if (!success) {
   uint32_t draw;
   if (gh_game_mt_next_0030f348(&init->random, &draw))
     return fail(s, 0x31cfe0, f, GH_OBJSTEP_CALLEE);
   if (draw & 3u)
     return GH_OBJSTEP_OK;
   /* Original param4=0 selects runtime item 3D6 on this branch. */
   s->special_phase = 7;
   return GH_OBJSTEP_OK;
 }
 if((initializer->work->room==0x104&&s->object->source.type==0x332)||
    registered_om309_drop_owner(s)||gh_om_box_lottery_owner(s)){
  s->special_phase=12;
  return gong_drop_choice_00292650(s,rank,difficulty,f);
 }
 s->special_phase=9;
 return fail(s,0x31d000,f,GH_OBJSTEP_UNSUPPORTED);
}

/* The first split consumes one tick immediately. Phase 3 switches
 * to removal one call after the final fade tick. */
static int advance_box_lifetime(uint8_t *actor, uint8_t *timer)
{
  const uint8_t phase = actor[0x2f5];
  if (phase == 3) {
    actor[0x2f4] = 3;
    actor[0x2f5] = actor[0x2f6] = actor[0x2f7] = 0;
    return 1;
  }
  if (phase != 1 && phase != 2)
    return 0;
  const uint16_t bits = (uint16_t)(half(timer) - 1u);
  const int remaining = (int16_t)bits;
  sh(timer, bits);
  if (phase == 2) {
    const volatile float opacity = (float)remaining / 15.0f;
    const float value = opacity;
    memcpy(actor + 0x24c, &value, 4);
  }
  if (remaining <= 0) {
    if (phase == 1)
      sh(timer, 15);
    ++actor[0x2f5];
    actor[0x2f6] = actor[0x2f7] = 0;
  }
  return 1;
}

static gh_object_step_status box_break(gh_om_frame_state *s,
 const gh_boot_work *work,gh_static_transform_policy policy,uint32_t *f)
{
 gh_om_object *object=s->object;
 gh_om303_state *fragment=(gh_om303_state*)object->initialization;
 gh_om_init_state *owner=&fragment->common;
 uint8_t *actor=object->view.bytes;
 uint32_t pc=0;
 const int kind304=object->source.type==0x304;
 const int kind33f=object->source.type==0x33f;
 const int r104_om332=work->room==0x104&&object->source.type==0x332&&
     object->view.original_vtable214==0x425c78u;
 const int r101_cylinder=(object->source.type==0x30b||object->source.type==0x30c)&&
     gh_om_r101_cylinder_break_factory(&owner->model,NULL)==s->factory;
 const int r702_om301=gh_om301_r702_break_factory(&owner->model)==s->factory;
 const int cylinder=r104_om332||r101_cylinder||r702_om301;
 const int kind309=object->source.type==0x309;
 const uint32_t entry=r702_om301?0x186e68:kind304?0x1881f0:object->source.type==0x30b?0x18d370:
     object->source.type==0x30c?0x18e128:cylinder?0x19ca58:kind309?0x18b778:kind33f?0x19f588:0x18c580;
 uint8_t *timer=actor+(kind304?0x600:0x654);
 const int arena_box=work->room==0x103&&
    ((object->source.type==0x30a&&object->view.original_vtable214==0x4238d8)||
     (kind33f&&object->view.original_vtable214==0x4267f8));
 const int placed_box=object->source.type==0x30a&&object->view.original_vtable214==0x4238d8&&
    (work->room==0x100||(work->room==0x105&&work==s->factory->bindings.work&&
     gh_om30a_break_factory(&owner->model)==s->factory));
 const int registered304=kind304&&gh_om304_break_factory(&owner->model)==s->factory;
 const int registered33f=kind33f&&gh_om33f_break_factory(&owner->model)==s->factory;
 if ((work->room != ((cylinder || kind309) ? 0x102 : 0x101) && !arena_box && !placed_box && !r104_om332 &&
      !registered304 && !registered33f && !r101_cylinder && !r702_om301 &&
      !(kind309 && gh_om309_break_factory(&owner->model) == s->factory)) ||
     policy != GH_STATIC_BINARY32_REFERENCE || !s->runtime_bound || !s->runtime.init ||
     fragment->segments != actor + (kind304 ? 0x610 : 0x660) || !object->view.alias_f0)
   return fail(s, entry, f, GH_OBJSTEP_UNSUPPORTED);
 if(!actor[0x2f5]&&s->special_phase!=8){
  if(!s->special_phase){
   if(!s->runtime.break_effect)return fail(s,0x306838,f,GH_OBJSTEP_UNSUPPORTED);
   uint32_t position[3];
   memcpy(position,object->view.alias_f0,sizeof(position));
   gh_object_step_status status=s->runtime.break_effect(s->runtime.context,&owner->model,position,0,&pc);
   if(status)return fail(s,pc?pc:0x306838,f,status);
   s->special_phase=1;
  }
  if(s->special_phase==1){
   if(!s->runtime.break_sound)return fail(s,0x2cba48,f,GH_OBJSTEP_UNSUPPORTED);
   s->break_sound=(gh_motion_sound_request){.model=&owner->model,.actor=&object->view,
    .bank=2,.program=(r101_cylinder||r702_om301)?0xf:cylinder?0x10:0};
   uint32_t handle=0;
   gh_actor_motion_status status=s->runtime.break_sound(s->runtime.context,&s->break_sound,&handle,&pc);
   if(status)return fail(s,pc?pc:0x2cba48,f,
       status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
   s->special_phase=2;
  }
  if(s->special_phase==2){
   gh_object_step_status status=box_fragments_spawn(s,f);
   if(status)return status;
   s->special_phase=3;
  }
  if(s->special_phase==3){
   if(!(word(actor+0x5b8)&0x200u)&&!(word((const uint8_t *)work+0x5e4)&0x1000000u))
    put(actor+0x5b8,word(actor+0x5b8)&~0x40u);
   const uint64_t key=(uint64_t)word(actor+0x53c)<<32|word(actor+0x538);
   if(gh_room_state_mark_object_broken_002becb0(s->factory->bindings.room_state,key))
    return fail(s,0x2becb0,f,GH_OBJSTEP_CALLEE);
   s->special_phase=4;
  }
  if(s->special_phase==4){
   if(!s->runtime.break_collision)return fail(s,0x1331b8,f,GH_OBJSTEP_UNSUPPORTED);
   const uint64_t key=(uint64_t)word(actor+0x544)<<32|word(actor+0x540);
   gh_object_step_status status=s->runtime.break_collision(s->runtime.context,key,&pc);
   if(status)return fail(s,pc?pc:0x1331b8,f,status);
   s->special_phase=5;
  }
  if(s->special_phase==5){
   if(gh_collision_solid_release_unit_001347e8(s->runtime.solids,&object->view,&pc))
    return fail(s,pc?pc:0x1347e8,f,GH_OBJSTEP_CALLEE);
   s->special_phase=6;
  }
  if(s->special_phase==6){
   const uint32_t flags=word(actor+0x5b0);
   const uint32_t item=word(actor+0x560);
   if(!(flags&0x12u)&&item!=0x9c3u){
    put(actor+0x5b0,flags|0x10u);
    if(item!=0xffffu)s->special_phase=10;
    /* 1B7A78 leaves an unconfigured 304 without random loot. */
    if(item==0xffffu&&!kind304)s->special_phase=13; /* Retain the pending call after flag10 commits. */
   }
   if(s->special_phase==6)s->special_phase=11;
  }
  if (s->special_phase == 10) {
    /* 1B7C10 passes the authored item directly to 2923E8. These
    * three R301 barrel items map unchanged at 292048. Only 3D0
    * can draw a rank-dependent upgrade before the create call. */
    uint32_t item = word(actor + 0x560);
    if (work->room != 0x301 || object->source.type != 0x309 || !object->source.bytes ||
        !object->initialization || gh_om309_break_factory(&object->initialization->model) != s->factory ||
        (item != 0x3d0 && item != 0x3e0 && item != 0x3e2) ||
        word(object->source.bytes + 0x20) != item - 0x300)
      return fail(s, 0x292048, f, GH_OBJSTEP_UNSUPPORTED);
    if (item == 0x3d0) {
      const gh_om_initializer_bindings *init = s->factory->bindings.initializer;
      if (!init || !init->save.bytes || init->save.size < GH_CORE_SAVE_BYTES || !s->runtime.init)
        return fail(s, 0x1fa010, f, GH_OBJSTEP_UNSUPPORTED);
      if ((int16_t)half(init->save.bytes + 0x1c) >= 3000) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&s->runtime.init->random, &draw))
          return fail(s, 0x31cfe0, f, GH_OBJSTEP_CALLEE);
        if (draw & 1u)
          item = 0x3d1;
      }
    }
    s->box_item_drop.selected_kind = (uint16_t)item;
    s->box_item_drop.configured = 1;
    s->special_phase = 7;
  }
  if(s->special_phase==13){
   const gh_object_step_status status=fragment30a_drop_002923e8(s,f);
   if(status)return status;
   if(s->special_phase==13)s->special_phase=11;
  }
  if(s->special_phase==12){
   const gh_object_step_status status=fragment30a_drop_002923e8(s,f);
   if(status)return status;
  }
  if(s->special_phase==7){
   if(!s->runtime.drop_item)return fail(s,0x30fa98,f,GH_OBJSTEP_UNSUPPORTED);
   gh_object_step_status status=s->runtime.drop_item(s->runtime.context,&s->box_item_drop,&object->view,&pc);
   if(status)return fail(s,pc?pc:0x30fa98,f,status);
   s->special_phase=11;
  }
  if(s->special_phase==11){
   /*1B7BB8 has committed bit10 before CanDrop, then1B7998 sets2.
    *33F has the same call; do not erase that committed item ledger. */
   put(actor+0x5b0,(word(actor+0x5b0)&~8u)|0x12u);
   if(kind304){
    if(word(actor+0x608))return fail(s,0x1fd718,f,GH_OBJSTEP_UNSUPPORTED);
    if(fragment->sphere_created&&
       gh_hitarea_object_set_active_timed_001fd718(&fragment->sphere_unit,1,1,&pc))
     return fail(s,pc?pc:0x1fd718,f,GH_OBJSTEP_CALLEE);
   }
   actor[0x2f5]=1;
   actor[0x2f6]=actor[0x2f7]=0;
   sh(timer,30);
  }
  if(s->special_phase==9)return fail(s,0x31d000,f,GH_OBJSTEP_UNSUPPORTED);
  if(s->special_phase==10)return fail(s,0x292048,f,GH_OBJSTEP_UNSUPPORTED);
 }
 if(s->special_phase!=8){
  if(!advance_box_lifetime(actor,timer))return fail(s,entry,f,GH_OBJSTEP_UNSUPPORTED);
  s->special_phase=8;
 }
 return fragment_tick(s,work,kind304?0:1,(kind304||cylinder)?6:kind33f?13:9,f);
}

/* Original grouped fragments use the ranges loaded at Init. */
static gh_object_step_status om_break_seed_part(gh_om_frame_state *s,gh_actor_model *model,
 unsigned part,const float velocity[3],const float spin[3],int update_world,uint32_t *f)
{
 uint8_t *actor=s->object->view.bytes;
 const int om346=s->object->source.type==0x346;
 const int plank=gh_om_plank_kind(s->object->source.type);
 if(part>=model->part_count||part>=(plank?10u:(om346||s->object->source.type==0x40e)?20u:18u)||!s->runtime.fragment_atan_coeff)
  return fail(s,s->object->source.type==0x322?0x1971a8:plank?0x1987d0:om346?0x1a20c8:0x18a130,f,GH_OBJSTEP_UNSUPPORTED);
 gh_actor_part *node=&model->parts[part];
 uint32_t pc=0;
 put(node->bytes+0x154,word(node->bytes+0x154)|0x18u);
 if(update_world){
  const uint8_t *parent=actor;
  if(!node->parent_is_model){
   if(node->parent<0||(unsigned)node->parent>=model->part_count)
    return fail(s,0x1501d0,f,GH_OBJSTEP_UNSUPPORTED);
   parent=model->parts[node->parent].bytes;
  }
  if(gh_actor_part_world_001501d0(node,parent,word(actor+0x250),
      GH_STATIC_BINARY32_REFERENCE,&pc))return fail(s,pc?pc:0x1501d0,f,GH_OBJSTEP_CALLEE);
 }
 float matrix[16],angles[3];
 memcpy(matrix,node->bytes+0x80,sizeof(matrix));
 if(gh_actor_matrix_extract_euler_00147c88(matrix,s->runtime.fragment_atan_coeff,
     angles,GH_STATIC_BINARY32_REFERENCE,&pc))
  return fail(s,pc?pc:0x147c88,f,GH_OBJSTEP_CALLEE);
 uint8_t *record=actor+0x610+part*0x60;
 memcpy(record,matrix+12,12);
 memcpy(record+0x10,angles,12);
 memcpy(record+0x20,velocity,12);
 memcpy(record+0x30,spin,12);
 static const float scale[]={1,1,1};
 memcpy(record+0x40,scale,12);
 put(record+0x50,0);
 record[0x54]=1;
 put(record+0x58,0xbca3d70a);
 return GH_OBJSTEP_OK;
}

#include "game_om_r700_tower_groups.inc"

static gh_object_step_status om_break_segment_group(gh_om_frame_state *s,gh_actor_model *model,
 const uint8_t *ranges,unsigned group,uint32_t *f)
{
 uint8_t *actor=s->object->view.bytes;
 const int plank=gh_om_plank_kind(s->object->source.type),om346=s->object->source.type==0x346;
 const unsigned groups=plank?2u:3u;
 if(group>=groups)return fail(s,0x14bfe0,f,GH_OBJSTEP_ARGUMENT);
 const unsigned first=ranges[(group+groups)*2],count=ranges[(group+groups)*2+1];
 if(first+count>(plank?10u:om346?20u:18u)||first+count>model->part_count)
  return fail(s,s->object->source.type==0x322?0x1974a0:plank?0x198ac8:om346?0x1a23c0:0x18a3e8,f,GH_OBJSTEP_UNSUPPORTED);
 for(unsigned i=0;i<model->script.mesh_count;++i){
  const gh_actor_node_packets *packet;
  if(gh_actor_model_packet_at(model,i,&packet))return fail(s,0x14b6f8,f,GH_OBJSTEP_CALLEE);
  uint8_t *node=packet->node;
  uint32_t flags=word(node+0x380);
  if(node[0x40c]==group)put(node+0x380,flags|0x2001u);
  if(node[0x40c]==(group|0x40u))put(node+0x380,(flags&~1u)|0x2000u);
 }
 put(actor+0x250,word(actor+0x250)|0x10000u);
 gh_game_mt random=s->runtime.init->random;
 for(unsigned part=first;part<first+count;++part){
  float velocity[3],spin[3];
  for(unsigned axis=0;axis<3;++axis){
   const float baseline=mul(number(actor+0x5c0+axis*4),0.02f);
   velocity[axis]=add(baseline,mul(fragment_random(&random,axis==1),0.05f));
  }
  for(unsigned axis=0;axis<3;++axis)spin[axis]=mul(fragment_random(&random,0),0.08f);
  const gh_object_step_status status=om_break_seed_part(s,model,part,velocity,spin,1,f);
  if(status)return status;
 }
 s->runtime.init->random=random;
 return GH_OBJSTEP_OK;
}

/* Native binding for the MIT cOmRocker in 0e4ab641:src/cod/0018f618.c.
 * 1A6310 is the same six-tick routine with its scratch fields 0x50
 * bytes earlier and a different cue. The frame owns the sound retry. */
static gh_object_step_status om_rock(gh_om_frame_state *s,gh_static_transform_policy policy,uint32_t *f)
{
 uint8_t *p=s->object->view.bytes;
 const int short_layout=s->object->source.type==0x351;
 if(policy!=GH_STATIC_BINARY32_REFERENCE||s->object->view.size<(short_layout?0x690u:0x920u))
  return fail(s,short_layout?0x1a6310:0x18f618,f,GH_OBJSTEP_UNSUPPORTED);
 uint8_t *swing=p+(short_layout?0x600:0x650);
 if(p[0x2f5]==0){
  if(!s->runtime.break_sound)return fail(s,0x2cba48,f,GH_OBJSTEP_UNSUPPORTED);
  if(!s->runtime.init||s->runtime.init!=common(s)->bindings->init)
   return fail(s,0x31d020,f,GH_OBJSTEP_ARGUMENT);
  if(!s->special_phase){
   gh_actor_model *model=NULL;
   if(gh_om_frame_model_at(s,&model))return fail(s,0x2cba48,f,GH_OBJSTEP_ARGUMENT);
   const gh_motion_sound_request sound={.model=model,.actor=&s->object->view,.bank=2,.program=short_layout?0x96:7};
   uint32_t handle=0,pc=0;
   const gh_actor_motion_status status=s->runtime.break_sound(s->runtime.context,&sound,&handle,&pc);
   if(status)return fail(s,pc?pc:0x2cba48,f,status==GH_ACTOR_MOTION_UNSUPPORTED?
                        GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
   s->special_phase=1;
  }
  float knock[3],direction[3];
  memcpy(knock,p+0x5c0,sizeof knock);
  if(gh_om_unit_direction(knock,direction))return fail(s,0x101e28,f,GH_OBJSTEP_UNSUPPORTED);
  for(unsigned i=0;i<3;i++)direction[i]=mul(direction[i],0.04f);
  gh_game_mt *random=&s->runtime.init->random;
  direction[0]=add(direction[0],mul(fragment_random(random,0),0.01f));
  direction[2]=add(direction[2],mul(fragment_random(random,0),0.01f));
  memcpy(swing+0x10,direction,sizeof direction);
  put(swing+0x20,0x3cd67750);
  sh(swing,2);
  sh(swing+2,0);
  p[0x2f5]=1;
  p[0x2f6]=p[0x2f7]=0;
 }
 if(p[0x2f5]!=1)return GH_OBJSTEP_OK;
 const float speed=number(swing+0x20);
 float angle;
 if(gh_id_angle_reference_001f7d48(add(number(p+0x100),speed),&angle))
  return fail(s,0x1f7d48,f,GH_OBJSTEP_UNSUPPORTED);
 memcpy(p+0x100,&angle,sizeof angle);
 float damped=mul(speed,0.9f);
 const uint16_t remaining=(uint16_t)(half(swing)-1u);
 sh(swing,remaining);
 if((int16_t)remaining<=0){
  const uint16_t swings=half(swing+2);
  if((int16_t)swings<2){
   sh(swing+2,(uint16_t)(swings+1u));
   damped=-damped;
   sh(swing,2);
   p[0x2f6]=p[0x2f7]=0;
  }else{
   put(p+0x100,0);
   put(p+0x108,0);
   memset(p+0x2f4,0,4);
  }
 }
 memcpy(swing+0x20,&damped,sizeof damped);
 return GH_OBJSTEP_OK;
}

static gh_object_step_status om307_sound(gh_om_frame_state *s,gh_actor_model *model,uint32_t *f)
{
 if(!s->runtime.break_sound)return fail(s,0x2cba48,f,GH_OBJSTEP_UNSUPPORTED);
 const gh_motion_sound_request sound={.model=model,.actor=&s->object->view,.bank=2,.program=4};
 uint32_t pc=0,handle;
 const gh_actor_motion_status status=s->runtime.break_sound(s->runtime.context,&sound,&handle,&pc);
 return status?fail(s,pc?pc:0x2cba48,f,status==GH_ACTOR_MOTION_UNSUPPORTED?
                     GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE):GH_OBJSTEP_OK;
}

static gh_object_step_status om307_break_00189818(gh_om_frame_state *s,
 const gh_boot_work *work,gh_static_transform_policy policy,uint32_t *f)
{
 gh_om_object *object=s->object;
 gh_om307_state *owner=(gh_om307_state *)object->initialization;
 gh_actor_model *model=&owner->common.model;
 uint8_t *p=object->view.bytes;
 const gh_om_initializer_bindings *bindings=owner->common.bindings;
 if(work->room!=0x100||object->view.original_vtable214!=0x423608||object->view.size<0xce0||
    !s->runtime_bound||!s->runtime.init||policy!=GH_STATIC_BINARY32_REFERENCE||!bindings->door_shared||
    !bindings->door_shared->ranges307_initialized||p[0xcd6]>1)
  return fail(s,0x189818,f,GH_OBJSTEP_UNSUPPORTED);
 const uint8_t *ranges=bindings->door_shared->ranges307;
 const unsigned struck=p[0xcd6];
 const unsigned phase=p[0x2f5];
 uint32_t pc=0;
 if(phase==0){
  if(!s->special_phase){
   const gh_object_step_status status=om307_sound(s,model,f);
   if(status)return status;
   s->special_phase=1;
  }
  if(s->special_phase==1){
   if(!(word(p+0x5b8)&0x200u)&&!(word((const uint8_t *)work+0x5e4)&0x1000000u))
    put(p+0x5b8,word(p+0x5b8)&~0x40u);
   const uint64_t key=(uint64_t)word(p+0x53c)<<32|word(p+0x538);
   if(gh_room_state_mark_object_broken_002becb0(s->factory->bindings.room_state,key))
    return fail(s,0x2becb0,f,GH_OBJSTEP_CALLEE);
   s->special_phase=2;
  }
  if(s->special_phase==2){
   if(!s->runtime.break_collision)return fail(s,0x1331b8,f,GH_OBJSTEP_UNSUPPORTED);
   const uint64_t key=(uint64_t)word(p+0x544)<<32|word(p+0x540);
   const gh_object_step_status status=s->runtime.break_collision(s->runtime.context,key,&pc);
   if(status)return fail(s,pc?pc:0x1331b8,f,status);
   s->special_phase=3;
  }
  if(s->special_phase==3){
   if(gh_collision_solid_release_unit_001347e8(s->runtime.solids,&object->view,&pc))
    return fail(s,pc?pc:0x1347e8,f,GH_OBJSTEP_CALLEE);
   const uint32_t flags=word(p+0x5b0),item=word(p+0x560);
   if(!(flags&0x12u)&&item!=0xffffu&&item!=0x9c3u)
    return fail(s,0x2923e8,f,GH_OBJSTEP_UNSUPPORTED);
   put(p+0x5b0,(flags&~8u)|0x12u);
   s->special_phase=4;
  }
  if(s->special_phase==4){
   /* Preserve the three draws before the group's per-part draws. */
   gh_game_mt random=s->runtime.init->random;
   float spin[3];
   for(unsigned i=0;i<3;++i)spin[i]=mul(fragment_random(&random,0),0.01f);
   s->runtime.init->random=random;
   const gh_object_step_status status=om_break_segment_group(s,model,ranges,struck,f);
   if(status)return status;
   static const float zero[3];
   if(om_break_seed_part(s,model,ranges[(1u-struck)*2],zero,spin,0,f)||
      om_break_seed_part(s,model,ranges[4],zero,spin,0,f))return GH_OBJSTEP_CALLEE;
   s->special_phase=5;
  }
  if(s->special_phase==5){
   gh_hitarea_object *broken=struck?&owner->box_b2:&owner->common.hitarea;
   const int present=struck?owner->b2_created:owner->common.hitarea_created;
   if(present&&gh_hitarea_object_set_active_001fd668(broken,0,&pc))
    return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_CALLEE);
   s->special_phase=6;
  }
  if(s->special_phase==6){
   if(word(p+0x5ec)){
    if(word(p+0x5f0)!=1||!s->runtime.break_effect)return fail(s,0x306838,f,GH_OBJSTEP_UNSUPPORTED);
    static const uint32_t origin[3];
    const gh_object_step_status status=s->runtime.break_effect(s->runtime.context,model,origin,0,&pc);
    if(status)return fail(s,pc?pc:0x306838,f,status);
   }
   s->special_phase=10;
  }
  if(s->special_phase==10){
   const gh_object_step_status status=om307_sound(s,model,f);
   if(status)return status;
   if(owner->a_created&&gh_hitarea_object_set_active_001fd668(&owner->box_a,1,&pc))
    return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_CALLEE);
   put(p+0x5c0,0);put(p+0x5c4,0x41400000);put(p+0x5c8,0);
   sh(p+0xcd0,18);
   p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;
   s->special_phase=7;
  }
 }
 if(s->special_phase!=12){
  if(p[0x2f5]==2){
   if(!s->special_phase){
    gh_hitarea_object *other=struck?&owner->common.hitarea:&owner->box_b2;
    const int present=struck?owner->common.hitarea_created:owner->b2_created;
    if(present&&gh_hitarea_object_set_active_001fd668(other,0,&pc))
     return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_CALLEE);
    s->special_phase=8;
   }
   if(s->special_phase==8){
    const gh_object_step_status status=om_break_segment_group(s,model,ranges,1u-struck,f);
    if(status)return status;
    s->special_phase=9;
   }
   const gh_object_step_status status=om_break_segment_group(s,model,ranges,2,f);
   if(status)return status;
   sh(p+0xcd0,30);p[0x2f5]=3;p[0x2f6]=p[0x2f7]=0;
  }else if(p[0x2f5]>=1&&p[0x2f5]<=4){
   const unsigned step=p[0x2f5];
   const int remaining=(int16_t)(half(p+0xcd0)-1u);
   sh(p+0xcd0,(uint16_t)remaining);
   if(step==4){
    volatile float opacity=(float)remaining/15.0f;
    float value=opacity;
    memcpy(p+0x24c,&value,4);
   }
   if(remaining<=0){
    p[0x2f5]=(uint8_t)(step+1);p[0x2f6]=p[0x2f7]=0;
    if(step==3){
     sh(p+0xcd0,15);
     if(owner->a_created){
      if(gh_hitarea_shapes_abort_object(&owner->box_a,&pc)||
         gh_hitarea_object_release_empty_001fe278(&owner->box_a,&pc))
       return fail(s,pc?pc:0x1fe148,f,GH_OBJSTEP_CALLEE);
      owner->a_created=0;
     }
    }
   }
   if(step==4&&remaining<=0){s->special_phase=12;return GH_OBJSTEP_OK;}
  }else if(p[0x2f5]==5){
   p[0x2f4]=3;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
   s->special_phase=12;
   return GH_OBJSTEP_OK;
  }
  s->special_phase=12;
 }
 return fragment_tick_records(s,work,model,p+0x610,0,18,f);
}

/* 1B7908 records the permanent room change before removing collision.
 * Resume at the first unfinished service if a callback suspends. */
/* Original OMS801 a1/a6 configure D0/E0, normalized by common Init to
 * 3D0/3E0. Only this canonical pending frame may submit their fixed drop. */
int gh_om410_r801_configured_drop_owner(const gh_om_frame_state*s,const gh_om_box_item_drop*d,const gh_title_player_view*source)
{
 const gh_om_object*o=s?s->object:NULL;
 if(!o||!d||d!=&s->box_item_drop||source!=&o->view||s->special_phase!=14||s->box_lottery_phase!=3||
   !d->configured||!o->initialization||gh_om410_r801_break_factory(&o->initialization->model)!=s->factory||
   !o->source.bytes||o->source.size!=64||o->view.bytes[0x2f4]!=2||o->view.bytes[0x2f5]||
   (word(o->view.bytes+0x5b0)&0x12u)!=0x10u)return 0;
 const uint32_t authored=word(o->source.bytes+0x20),selected=word(o->view.bytes+0x560);
 return (authored==0xd0u&&selected==0x3d0u&&(d->selected_kind==0x3d0||d->selected_kind==0x3d1))||
   (authored==0xe0u&&selected==0x3e0u&&d->selected_kind==0x3e0);
}
static gh_object_step_status om_break_room_object_001b7908(gh_om_frame_state *s,
 const gh_boot_work *work,uint32_t *f)
{
 gh_om_object *object=s->object;
 uint8_t *p=object->view.bytes;
 uint32_t pc=0;
 if(s->special_phase==3){
  if(!(word(p+0x5b8)&0x200u)&&!(word((const uint8_t *)work+0x5e4)&0x1000000u))
   put(p+0x5b8,word(p+0x5b8)&~0x40u);
  const uint64_t key=(uint64_t)word(p+0x53c)<<32|word(p+0x538);
  if(gh_room_state_mark_object_broken_002becb0(s->factory->bindings.room_state,key))
   return fail(s,0x2becb0,f,GH_OBJSTEP_CALLEE);
  s->special_phase=4;
 }
 if(s->special_phase==4){
  if(!s->runtime.break_collision)return fail(s,0x1331b8,f,GH_OBJSTEP_UNSUPPORTED);
  const uint64_t key=(uint64_t)word(p+0x544)<<32|word(p+0x540);
  const gh_object_step_status status=s->runtime.break_collision(s->runtime.context,key,&pc);
  if(status)return fail(s,pc?pc:0x1331b8,f,status);
  s->special_phase=5;
 }
 if(s->special_phase==5){
  if(gh_collision_solid_release_unit_001347e8(s->runtime.solids,&object->view,&pc))
   return fail(s,pc?pc:0x1347e8,f,GH_OBJSTEP_CALLEE);
  const uint32_t flags=word(p+0x5b0),item=word(p+0x560);
  if (!(flags & 0x10u) && om3b3_drop_source(s)) {
    put(p + 0x5b0, flags | 0x10u);
    if (flags & 2u) {
      put(p + 0x5b0, (flags & ~8u) | 0x12u);
      s->special_phase = 6;
    } else
      s->special_phase = 12;
  } else if (!(flags & 0x10u) && item != 0xffffu && item != 0x9c3u) {
    if (!object->initialization ||
        gh_om410_r801_break_factory(&object->initialization->model) != s->factory ||
        (item != 0x3d0u && item != 0x3e0u))
      return fail(s, 0x2923e8, f, GH_OBJSTEP_UNSUPPORTED);
    /* 1B7BE4 commits bit10 before 2923E8. Original CanDrop returns zero
    * for an already broken object. A resumed item call skips release again. */
    put(p + 0x5b0, flags | 0x10u);
    if (flags & 2u) {
      put(p + 0x5b0, (flags & ~8u) | 0x12u);
      s->special_phase = 6;
    } else {
      uint16_t kind = (uint16_t)item;
      if (item == 0x3d0u) {
        const gh_om_initializer_bindings *init = s->factory->bindings.initializer;
        if (!init || !init->save.bytes || init->save.size < GH_CORE_SAVE_BYTES)
          return fail(s, 0x1fa010, f, GH_OBJSTEP_UNSUPPORTED);
        const int16_t score = (int16_t)half(init->save.bytes + 0x1c);
        if (score >= 3000) {
          uint32_t draw;
          if (gh_game_mt_next_0030f348(&s->runtime.init->random, &draw))
            return fail(s, 0x31cfe0, f, GH_OBJSTEP_CALLEE);
          if (draw & 1u)
            kind = 0x3d1;
        }
      }
      s->box_item_drop.selected_kind = kind;
      s->box_item_drop.configured = 1;
      s->box_lottery_phase = 3;
      s->special_phase = 14;
    }
  } else {
    put(p + 0x5b0, (flags & ~8u) | 0x12u);
    s->special_phase = 6;
  }
 }
 if ((s->special_phase == 12 || s->special_phase == 7) && om3b3_drop_source(s)) {
   if (s->special_phase == 12) {
     const gh_object_step_status draw = fragment30a_drop_002923e8(s, f);
     if (draw)
       return draw;
   }
   if (!s->runtime.drop_item || !gh_om_box_lottery_owner(s) || s->box_lottery_phase != 2)
     return fail(s, 0x2923e8, f, GH_OBJSTEP_UNSUPPORTED);
   const gh_object_step_status result =
       s->runtime.drop_item(s->runtime.context, &s->box_item_drop, &object->view, &pc);
   if (result)
     return fail(s, pc ? pc : 0x2923e8, f, result);
   put(p + 0x5b0, (word(p + 0x5b0) & ~8u) | 0x12u);
   s->special_phase = 6;
 }
 if(s->special_phase==14){
  if(!gh_om410_r801_configured_drop_owner(s,&s->box_item_drop,&object->view)||!s->runtime.drop_item)
   return fail(s,0x2923e8,f,GH_OBJSTEP_UNSUPPORTED);
  const gh_object_step_status x=s->runtime.drop_item(s->runtime.context,&s->box_item_drop,&object->view,&pc);
  if(x)return fail(s,pc?pc:0x2923e8,f,x);
  put(p+0x5b0,(word(p+0x5b0)&~8u)|0x12u);s->special_phase=6;
 }
 return GH_OBJSTEP_OK;
}

/* OM325 1994A0/199A38/1997E8. This class owns nine 60-byte
 * records at660; only children1..8 are split. The same fragment backend
 * applies the original per-record matrix/rate/gravity operations. */
#include "game_om3b3_move.inc"

static gh_object_step_status om325_break_001994a0(gh_om_frame_state *s, const gh_boot_work *w,
                                                  gh_static_transform_policy policy, uint32_t *f)
{
  gh_om309_state *owner = (gh_om309_state *)s->object->initialization;
  gh_actor_model *m = owner ? &owner->common.model : NULL;
  uint8_t *p = s->object->view.bytes;
  uint32_t pc = 0;
  if (!m || !s->object->view.alias_f0 || gh_om325_break_factory(m) != s->factory || !s->runtime_bound ||
      !s->runtime.init || policy != GH_STATIC_BINARY32_REFERENCE || p[0x2f4] != 2 || p[0x2f5] > 3 ||
      word(p + 0x560) != 0xffffu || !s->runtime.fragment_atan_coeff)
    return fail(s, 0x1994a0, f, GH_OBJSTEP_UNSUPPORTED);
  if (!p[0x2f5]) {
    if (!s->special_phase) {
      if (!s->runtime.break_effect)
        return fail(s, 0x306838, f, GH_OBJSTEP_UNSUPPORTED);
      uint32_t position[3];
      memcpy(position, s->object->view.alias_f0, sizeof(position));
      const gh_object_step_status result = s->runtime.break_effect(s->runtime.context, m, position, 0, &pc);
      if (result)
        return fail(s, pc ? pc : 0x306838, f, result);
      s->break_sound =
          (gh_motion_sound_request){.model = m, .actor = &s->object->view, .bank = 2, .program = 2};
      s->special_phase = 1;
    }
    if (s->special_phase == 1) {
      if (!s->runtime.break_sound)
        return fail(s, 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
      uint32_t handle = 0;
      const gh_actor_motion_status result =
          s->runtime.break_sound(s->runtime.context, &s->break_sound, &handle, &pc);
      if (result)
        return fail(s, pc ? pc : 0x2cba48, f,
                    result == GH_ACTOR_MOTION_UNSUPPORTED ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_CALLEE);
      s->special_phase = 2;
    }
    if (s->special_phase == 2) {
      /* 199A38/1997E8 match the existing non-cylinder box split:
    * mesh1 on, mesh0 off, children1..8 and six draws per child. */
      const gh_object_step_status result = box_fragments_spawn(s, f);
      if (result)
        return result;
      s->special_phase = 3;
    }
    const gh_object_step_status result = om_break_room_object_001b7908(s, w, f);
    if (result)
      return result;
    if (s->special_phase == 6) {
      sh(p + 0x654, 30);
      p[0x2f5] = 1;
      p[0x2f6] = p[0x2f7] = 0;
      s->special_phase = 7;
    }
  }
  if (s->special_phase != 8) {
    if (!advance_box_lifetime(p, p + 0x654))
      return fail(s, 0x1994a0, f, GH_OBJSTEP_UNSUPPORTED);
    s->special_phase = 8;
  }
  return fragment_tick_records(s, w, m, owner->segments, 1, 9, f);
}

/* OL10 original173EC0: positioned break, room SE, split,30+15 fade. */
static gh_object_step_status om410_break_00173ec0(gh_om_frame_state*s,const gh_boot_work*w,gh_static_transform_policy policy,uint32_t*f)
{
 gh_om303_state*owner=(gh_om303_state*)s->object->initialization;gh_actor_model*m=&owner->common.model;
 uint8_t*p=s->object->view.bytes;uint32_t pc=0;
 const int ol2e = gh_om42e_r703_break_factory(m) == s->factory;
 /*181CF8/182280 share OL10's exact five-child mesh/physics and30+15
  * fade. Keep OL2F on its existing1C29D0 eight-piece implementation. */
 if ((!ol2e && gh_om410_r801_break_factory(m) != s->factory) || !s->runtime_bound || !s->runtime.init ||
     policy != GH_STATIC_BINARY32_REFERENCE || p[0x2f4] != 2 || p[0x2f5] > 3)
   return fail(s, ol2e ? 0x181cf8 : 0x173ec0, f, GH_OBJSTEP_UNSUPPORTED);
 if(!p[0x2f5]){
  if(!s->special_phase){
   if(!s->runtime.create_effect)return fail(s,0x306838,f,GH_OBJSTEP_UNSUPPORTED);
   gh_effect_create_call*c=&s->activation_effect;
   if(!c->active){const gh_effect_create_request q={.bank=0,.index=0xcb,.mode=-1,.selector=-1};
    if(gh_effect_create_begin(c,&q))return fail(s,0x306838,f,GH_OBJSTEP_ARGUMENT);
    memcpy(c->configuration_positioned_position,s->object->view.alias_f0,12);c->configuration_positioned=1;}
   gh_object_step_status x=s->runtime.create_effect(s->runtime.context,c,m,&pc);if(x||!c->complete)return fail(s,pc?pc:0x306838,f,x?x:GH_OBJSTEP_CALLEE);
   s->break_sound=(gh_motion_sound_request){.model=m,.actor=&s->object->view,.bank=2,.program=ol2e?6:0xf};s->special_phase=1;
  }
  if(s->special_phase==1){if(!s->runtime.break_sound)return fail(s,0x2cba48,f,GH_OBJSTEP_UNSUPPORTED);uint32_t handle=0;
   gh_actor_motion_status x=s->runtime.break_sound(s->runtime.context,&s->break_sound,&handle,&pc);if(x)return fail(s,pc?pc:0x2cba48,f,GH_OBJSTEP_UNSUPPORTED);s->special_phase=2;}
  if(s->special_phase==2){
   if(owner->common.hitarea_created&&gh_hitarea_object_set_active_001fd668(&owner->common.hitarea,0,&pc))return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_CALLEE);
   for(unsigned i=0;i<m->script.mesh_count;++i){const gh_actor_node_packets*q;if(gh_actor_model_packet_at(m,i,&q))return fail(s,0x14b6f8,f,GH_OBJSTEP_CALLEE);
    const uint8_t layer=q->node[0x40c];if(!layer)put(q->node+0x380,word(q->node+0x380)|0x2001u);else if(layer==0x40)put(q->node+0x380,(word(q->node+0x380)&~1u)|0x2000u);}
   put(p+0x250,word(p+0x250)|0x10000u);
   for(unsigned i=1;i<m->part_count;++i)put(m->parts[i].bytes+0x154,word(m->parts[i].bytes+0x154)&~0x18u);
   if(gh_actor_model_update_hierarchy_00149eb8(m,policy))return fail(s,m->frontier?m->frontier:0x149eb8,f,GH_OBJSTEP_CALLEE);
   float positions[6][3],angles[6][3];
   for(unsigned i=1;i<m->part_count;++i){uint8_t*n=m->parts[i].bytes;memcpy(positions[i],n+0xb0,12);
    if(!s->runtime.fragment_atan_coeff||gh_actor_matrix_extract_euler_00147c88((const float*)(const void*)(n+0x80),s->runtime.fragment_atan_coeff,angles[i],policy,&pc))return fail(s,pc?pc:0x147c88,f,GH_OBJSTEP_CALLEE);}
   gh_game_mt random=s->runtime.init->random;
   const float kick[3]={mul(number(p+0x5c0),.01f),add(mul(number(p+0x5c4),.01f),number((const uint8_t*)&(const uint32_t){0x3dcccccC})),mul(number(p+0x5c8),.01f)};
   for(unsigned i=1;i<m->part_count;++i){uint8_t*r=owner->segments+i*0x60;float velocity[3],spin[3];
    velocity[0]=add(kick[0],mul(fragment_random(&random,0),.2f));velocity[1]=add(kick[1],mul(fragment_random(&random,1),.2f));velocity[2]=add(kick[2],mul(fragment_random(&random,0),.2f));
    for(unsigned k=0;k<3;++k)spin[k]=mul(fragment_random(&random,0),.1f);
    put(m->parts[i].bytes+0x154,word(m->parts[i].bytes+0x154)|0x18u);memcpy(r,positions[i],12);memcpy(r+0x10,angles[i],12);memcpy(r+0x20,velocity,12);memcpy(r+0x30,spin,12);
    static const float scale[3]={1,1,1};memcpy(r+0x40,scale,12);put(r+0x50,0);r[0x54]=1;put(r+0x58,0xbca3d70a);}
   s->runtime.init->random=random;s->special_phase=3;
  }
  gh_object_step_status x=om_break_room_object_001b7908(s,w,f);if(x)return x;
  if(s->special_phase==6){sh(p+0x654,30);p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;s->special_phase=7;}
 }
 if(p[0x2f5]==1||p[0x2f5]==2){const int remaining=(int16_t)(uint16_t)(half(p+0x654)-1u);sh(p+0x654,(uint16_t)remaining);
  if(p[0x2f5]==2){const volatile float fade=(float)remaining/15.0f;const float alpha=fade;memcpy(p+0x24c,&alpha,4);}
  if(remaining<=0){if(p[0x2f5]==1)sh(p+0x654,15);++p[0x2f5];p[0x2f6]=p[0x2f7]=0;}
 }else if(p[0x2f5]==3){p[0x2f4]=3;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;}
 return fragment_tick_records(s,w,m,owner->segments,1,6,f);
}

/* 198560 and 1A1E34 split the moving anchor after the first pieces fall.
 * Its children's stored translations are still local to the anchor. */
static gh_object_step_status om_break_anchor_and_fade(gh_om_frame_state *s,
 gh_actor_model *model,const uint8_t *ranges,unsigned group,uint8_t *mask,
 gh_hitarea_object *box,gh_static_transform_policy policy,uint32_t *f)
{
 uint8_t *p=s->object->view.bytes,*timer=mask+4;
 uint32_t pc=0;
 const unsigned phase=p[0x2f5];
 if(phase==2){
  const uint8_t *pieces=ranges+2*(2*group+1);
  const gh_actor_part *anchor;
  if(gh_actor_model_part_at(model,ranges[group*2],&anchor))
   return fail(s,0x14bfe0,f,GH_OBJSTEP_UNSUPPORTED);
  float world[16];
  memcpy(world,anchor->bytes+0x80,sizeof(world));
  for(unsigned i=pieces[0];i<(unsigned)pieces[0]+pieces[1];++i){
   const gh_actor_part *part;
   if(gh_actor_model_part_at(model,i,&part))
    return fail(s,0x14bfe0,f,GH_OBJSTEP_UNSUPPORTED);
   float local[16],result[16];
   memcpy(local,part->bytes,sizeof(local));
   if(gh_actor_matrix_product_00147548(world,local,result,policy,&pc))
    return fail(s,pc?pc:0x147548,f,GH_OBJSTEP_CALLEE);
   memcpy(part->bytes+0x80,result,sizeof(result));
  }
  const gh_object_step_status status=om_break_segment_group(s,model,ranges,group,f);
  if(status)return status;
  put(mask,word(mask)|(0x80000000u>>group));
  sh(timer,25);
  p[0x2f5]=3;p[0x2f6]=p[0x2f7]=0;
  return GH_OBJSTEP_OK;
 }
 if(phase==3){
  const int remaining=(int16_t)(half(timer)-1u);
  if(remaining<=0){
   if(box&&gh_hitarea_object_set_active_001fd668(box,0,&pc))
    return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_CALLEE);
   sh(timer,15);
   p[0x2f5]=4;p[0x2f6]=p[0x2f7]=0;
  }else sh(timer,(uint16_t)remaining);
  return GH_OBJSTEP_OK;
 }
 if(phase==4){
  const int remaining=(int16_t)(half(timer)-1u);
  sh(timer,(uint16_t)remaining);
  volatile float ratio=(float)remaining/15.0f;
  const float opacity=ratio;
  memcpy(p+0x24c,&opacity,4);
  if(remaining<=0){p[0x2f5]=5;p[0x2f6]=p[0x2f7]=0;}
  return GH_OBJSTEP_OK;
 }
 if(phase==5){
  p[0x2f4]=3;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
  return GH_OBJSTEP_OK;
 }
 return GH_OBJSTEP_ARGUMENT;
}

/* 1969D8 and 198000 have the same six states. All branch destinations
 * in 424E00 / 424F10 differ by 1628h. The original calls and group tables
 * are local to each kind, including the separate 1974A0 / 198AC8 split. */
static gh_object_step_status plank_break_001969d8_00198000(gh_om_frame_state *s,
 const gh_boot_work *work,gh_static_transform_policy policy,uint32_t *f)
{
 gh_om_object *object=s->object;
 gh_om_plank_state *owner=(gh_om_plank_state *)object->initialization;
 const unsigned kind=object->source.type;
 const int om322=kind==0x322;
 gh_actor_model *model=&owner->common.model;
 const gh_om_initializer_bindings *bindings=owner->common.bindings;
 uint8_t *p=object->view.bytes;
 if(work->room!=0x100||object->runtime_created||!object->registered||owner->stage!=6||
    !gh_om_plank_identity(kind,object->view.original_vtable214,object->view.size)||
    word(p+0x214)!=object->view.original_vtable214||half(p+0x2fe)!=kind||p[0x9da]||p[0x2f5]>5||
    !s->runtime_bound||!s->runtime.init||!s->runtime.fragment_atan_coeff||
    !bindings||!bindings->door_shared||
    !(om322?bindings->door_shared->ranges322_initialized:bindings->door_shared->ranges323_initialized)||
    s->runtime.init!=bindings->init||model->root.bytes!=p||model->native_identity!=model||
    model->part_count!=10||p[0x2b4]!=model->part_count||policy!=GH_STATIC_BINARY32_REFERENCE)
  return fail(s,om322?0x1969d8:0x198000,f,GH_OBJSTEP_UNSUPPORTED);
 const uint8_t *ranges=om322?bindings->door_shared->ranges322:bindings->door_shared->ranges323;
 if((unsigned)ranges[4]+ranges[5]>10||(unsigned)ranges[6]+ranges[7]>10||ranges[2]>=10)
  return fail(s,om322?0x1974a0:0x198ac8,f,GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc=0;
 if(p[0x2f5]>=2){
  if(p[0x2f5]==2&&!(word(p+0x9d0)&0x80000000u)){
   const gh_object_step_status status=om_break_segment_group(s,model,ranges,0,f);
   if(status)return status;
   put(p+0x9d0,word(p+0x9d0)|0x80000000u);
  }
  return om_break_anchor_and_fade(s,model,ranges,1,p+0x9d0,owner->a_created?&owner->box_a:NULL,policy,f);
 }
 if(!p[0x2f5]){
  /* Two 2:4 calls at 196A5C/196EC8 or 198084/1984F0 bracket the split. */
  if(!s->special_phase){
   const gh_object_step_status status=om307_sound(s,model,f);
   if(status)return status;
   s->special_phase=1;
  }
  if(s->special_phase==1){
   const gh_object_step_status status=om_break_segment_group(s,model,ranges,0,f);
   if(status)return status;
   put(p+0x9d0,word(p+0x9d0)|0x80000000u);
   s->special_phase=2;
  }
  if(s->special_phase==2){
   if(owner->common.hitarea_created&&gh_hitarea_object_set_active_001fd668(&owner->common.hitarea,0,&pc))
    return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_CALLEE);
   s->special_phase=3;
  }
  const gh_object_step_status broken=om_break_room_object_001b7908(s,work,f);
  if(broken)return broken;
  if(s->special_phase==6){
   /* Group zero is already detached. Only the moving anchor takes these
    * three jitter samples before the second set of pieces is released. */
   gh_game_mt random=s->runtime.init->random;
   float spin[3];
   for(unsigned axis=0;axis<3;axis++)spin[axis]=mul(fragment_random(&random,0),0.01f);
   static const float velocity[3];
   const gh_object_step_status status=om_break_seed_part(s,model,ranges[2],velocity,spin,0,f);
   if(status)return status;
   s->runtime.init->random=random;
   s->special_phase=7;
  }
  if(s->special_phase==7){
   if(word(p+0x5ec)){
    if(word(p+0x5f0)!=1||word(p+0x5ec)>5||!s->runtime.break_effect)
     return fail(s,0x306838,f,GH_OBJSTEP_UNSUPPORTED);
    static const uint32_t origin[3];
    const gh_object_step_status status=s->runtime.break_effect(s->runtime.context,model,origin,0,&pc);
    if(status)return fail(s,pc?pc:0x306838,f,status);
   }
   s->special_phase=8;
  }
  if(s->special_phase==8){
   const gh_object_step_status status=om307_sound(s,model,f);
   if(status)return status;
   s->special_phase=9;
  }
  if(s->special_phase==9){
   put(p+0x5c0,0);put(p+0x5c4,0x41400000);put(p+0x5c8,0);
   sh(p+0x9d4,18);
   if(owner->a_created&&gh_hitarea_object_set_active_001fd668(&owner->box_a,1,&pc))
    return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_CALLEE);
   p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;
  }
 }
 const int remaining=(int16_t)(half(p+0x9d4)-1u);
 sh(p+0x9d4,(uint16_t)remaining);
 if(remaining<=0){p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;}
 return GH_OBJSTEP_OK;
}

/* Original 1A17C8, first strike and 1E10 countdown. */
static gh_object_step_status om346_break_001a17c8(gh_om_frame_state *s,
 const gh_boot_work *work,gh_static_transform_policy policy,uint32_t *f)
{
 gh_om_object *object=s->object;
 gh_om346_state *owner=(gh_om346_state *)object->initialization;
 gh_actor_model *model=&owner->common.model;
 uint8_t *p=object->view.bytes;
 const gh_om_initializer_bindings *bindings=owner->common.bindings;
 if(work->room!=0x100||object->view.original_vtable214!=0x426e78||object->view.size<0xda0||
    !s->runtime_bound||!s->runtime.init||!bindings||!bindings->door_shared||
    !bindings->door_shared->ranges346_initialized||p[0xd9c]>1||
    policy!=GH_STATIC_BINARY32_REFERENCE)
  return fail(s,0x1a17c8,f,GH_OBJSTEP_UNSUPPORTED);
 const unsigned struck=p[0xd9c],phase=p[0x2f5];
 const uint8_t *ranges=bindings->door_shared->ranges346;
 uint32_t pc=0;
 if(phase==2){
  /* 1A1E34 releases whichever plank has not already split. */
  for(unsigned plank=0;plank<2;++plank){
   const uint32_t mask=0x80000000u>>plank;
   if(word(p+0xd90)&mask)continue;
   const gh_object_step_status status=om_break_segment_group(s,model,ranges,plank,f);
   if(status)return status;
   put(p+0xd90,word(p+0xd90)|mask);
  }
 }
 if(phase>=2&&phase<=5)
  return om_break_anchor_and_fade(s,model,ranges,2,p+0xd90,owner->a_created?&owner->box_a:NULL,policy,f);
 if(phase>5)return fail(s,0x1a17c8,f,GH_OBJSTEP_UNSUPPORTED);
 if(!phase){
  if(!s->special_phase){
   const gh_object_step_status status=om_break_segment_group(s,model,ranges,struck,f);
   if(status)return status;
   gh_hitarea_object *hit=struck?&owner->box_b2:&owner->common.hitarea;
   const int present=struck?owner->b2_created:owner->common.hitarea_created;
   if(present&&gh_hitarea_object_set_active_001fd668(hit,0,&pc))
    return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_CALLEE);
   put(p+0xd90,word(p+0xd90)|(0x80000000u>>struck));
   s->special_phase=1;
  }
  if(s->special_phase==1){
   const gh_actor_part *anchor;
   if(gh_actor_model_part_at(model,ranges[struck*2],&anchor))
    return fail(s,0x14bfe0,f,GH_OBJSTEP_UNSUPPORTED);
   uint32_t position[3];
   memcpy(position,anchor->bytes+0xb0,sizeof(position));
   if(!s->runtime.break_effect)return fail(s,0x306838,f,GH_OBJSTEP_UNSUPPORTED);
   const gh_object_step_status status=s->runtime.break_effect(s->runtime.context,model,position,0,&pc);
   if(status)return fail(s,pc?pc:0x306838,f,status);
   s->special_phase=2;
  }
  if(s->special_phase==2){
   const gh_object_step_status status=om307_sound(s,model,f);
   if(status)return status;
   s->special_phase=3;
  }
  const gh_object_step_status broken=om_break_room_object_001b7908(s,work,f);
  if(broken)return broken;
  if(s->special_phase==6){
   gh_game_mt random=s->runtime.init->random;
   float spin[3];
   for(unsigned axis=0;axis<3;++axis)spin[axis]=mul(fragment_random(&random,0),0.01f);
   static const float velocity[3];
   const gh_object_step_status other=om_break_seed_part(s,model,ranges[10]+1u-struck,velocity,spin,0,f);
   if(other)return other;
   const gh_object_step_status anchor=om_break_seed_part(s,model,ranges[4],velocity,spin,0,f);
   if(anchor)return anchor;
   s->runtime.init->random=random;
   s->special_phase=7;
  }
  if(s->special_phase==7){
   if(word(p+0x5ec)){
    if(word(p+0x5f0)!=1||word(p+0x5ec)!=5||!s->runtime.break_effect)
     return fail(s,0x306838,f,GH_OBJSTEP_UNSUPPORTED);
    static const uint32_t origin[3];
    const gh_object_step_status status=s->runtime.break_effect(s->runtime.context,model,origin,0,&pc);
    if(status)return fail(s,pc?pc:0x306838,f,status);
   }
   s->special_phase=8;
  }
  if(s->special_phase==8){
   const gh_object_step_status status=om307_sound(s,model,f);
   if(status)return status;
   s->special_phase=9;
  }
  if(s->special_phase==9){
   if(owner->a_created&&gh_hitarea_object_set_active_001fd668(&owner->box_a,1,&pc))
    return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_CALLEE);
   put(p+0x5c0,0);put(p+0x5c4,0x41400000);put(p+0x5c8,0);
   sh(p+0xd94,19);
   p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;
  }
 }
 const int remaining=(int16_t)(half(p+0xd94)-1u);
 sh(p+0xd94,(uint16_t)remaining);
 if(remaining<=0){p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;}
 return GH_OBJSTEP_OK;
}

static gh_object_step_status flag_move(gh_om_frame_state *s,gh_static_transform_policy policy,uint32_t *f)
{
    gh_om041c_state *flag=(gh_om041c_state *)s->object->initialization;
    unsigned mode=s->object->view.bytes[0x2f4];
    if(mode==1)return remove_object(s,f); /* Original 17C008 tail-calls 1B79B0. */
    if(mode||policy!=GH_STATIC_BINARY32_REFERENCE)return fail(s,0x17ba28,f,GH_OBJSTEP_UNSUPPORTED);
    gh_scene_placement_status status=gh_om041c_move_0017baf0(flag,s->runtime.ik_globals,&s->special_phase);
    return status?fail(s,flag->frontier?flag->frontier:0x17baf0,f,GH_OBJSTEP_UNSUPPORTED):GH_OBJSTEP_OK;
}

static gh_object_step_status door_wait_contact(gh_om_frame_state *s,gh_om_init_state *c,
    gh_static_transform_policy policy,uint32_t *frontier)
{
    if(policy!=GH_STATIC_BINARY32_REFERENCE)return fail(s,0x1f7d48,frontier,GH_OBJSTEP_UNSUPPORTED);
    const gh_title_player_view *door_view=&s->object->view;
    const gh_title_player_view *contact=s->contact634;
    if(!door_view->alias_f0||!contact->alias_f0||!c->bindings)
        return fail(s,0x2da038,frontier,GH_OBJSTEP_ARGUMENT);
    float from[3],to[3],facing,turn;
    memcpy(from,door_view->alias_f0,sizeof(from));
    memcpy(to,contact->alias_f0,sizeof(to));
    if(gh_id_angle_reference_001f7d48(add(number(door_view->bytes+0x104),-1.5707964f),&facing))
        return fail(s,0x1f7d48,frontier,GH_OBJSTEP_UNSUPPORTED);
    uint32_t pc=0;
    if(gh_player_target_angle_002da038(c->bindings->elf,c->bindings->elf_bytes,
        from,to,facing,3.1415927f,&turn,&pc))
        return fail(s,pc?pc:0x2da038,frontier,GH_OBJSTEP_UNSUPPORTED);
    if(gh_om_door_set_open_001bcfb0(&c->geometry_state,turn<0.0f,0))
        return fail(s,0x1bcfb0,frontier,GH_OBJSTEP_UNSUPPORTED);
    return GH_OBJSTEP_OK;
}

static gh_object_step_status door_break_spawn_001bcd70(gh_om_frame_state *s,
 gh_om_init_state *c,uint32_t *frontier)
{
 uint8_t *p=s->object->view.bytes;
 gh_actor_model *model=&c->model;
 uint32_t pc=0;
 const unsigned count=model->part_count<p[0x624]?model->part_count:p[0x624];
 if(!s->runtime.init||!s->runtime.fragment_atan_coeff||c->door_segments!=p+0x650||
    p[0x624]>7||!count||model->part_count!=p[0x2b4]||!model->script.mesh_count||
    word(p+0x600)||word(p+0x628))
  return fail(s,0x1bcd70,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(c->hitarea_created&&gh_hitarea_object_set_active_001fd668(&c->hitarea,0,&pc))
  return fail(s,pc?pc:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
 /* 14B6F8 returns the first node when the requested link is absent. */
 const unsigned fragment_mesh=model->script.mesh_count>1?1:0;
 if(gh_actor_model_node_mask_flags(model,fragment_mesh,0x380,UINT32_MAX,0x2001u)||
    gh_actor_model_node_mask_flags(model,0,0x380,~1u,0x2000u))
  return fail(s,0x14b6f8,frontier,GH_OBJSTEP_CALLEE);
 put(p+0x250,word(p+0x250)|0x10000u);
 for(unsigned i=1;i<count;i++){
  uint8_t *part=model->parts[i].bytes;
  put(part+0x154,word(part+0x154)&~0x18u);
 }
 if(gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE))
  return fail(s,model->frontier?model->frontier:0x149eb8,frontier,GH_OBJSTEP_CALLEE);
 float position[7][3],angles[7][3];
 for(unsigned i=1;i<count;i++){
  float world[16];
  memcpy(world,model->parts[i].bytes+0x80,sizeof(world));
  memcpy(position[i],world+12,sizeof(position[i]));
  if(gh_actor_matrix_extract_euler_00147c88(world,s->runtime.fragment_atan_coeff,
      angles[i],GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(s,pc?pc:0x147c88,frontier,GH_OBJSTEP_UNSUPPORTED);
 }
 gh_game_mt *random=&s->runtime.init->random;
 if(random->index>624)return fail(s,0x31cfe0,frontier,GH_OBJSTEP_ARGUMENT);
 const float kick[3]={mul(number(p+0x5c0),.01f),add(mul(number(p+0x5c4),.01f),.02f),
     mul(number(p+0x5c8),.01f)};
 for(unsigned i=1;i<count;i++){
  uint8_t *part=model->parts[i].bytes,*record=c->door_segments+(size_t)i*0x60;
  float velocity[3],spin[3];
  velocity[0]=add(kick[0],mul(fragment_random(random,0),.2f));
  velocity[1]=add(kick[1],mul(fragment_random(random,1),.3f));
  velocity[2]=add(kick[2],mul(fragment_random(random,0),.2f));
  for(unsigned j=0;j<3;j++)spin[j]=mul(fragment_random(random,0),.2f);
  memcpy(record,position[i],12);memcpy(record+0x10,angles[i],12);
  memcpy(record+0x20,velocity,12);memcpy(record+0x30,spin,12);
  for(unsigned j=0;j<4;j++)put(record+0x40+j*4,0x3f800000u);
  put(record+0x50,0);
  record[0x54]=1;
  put(record+0x58,0xbca3d70au);
  put(part+0x154,word(part+0x154)|0x18u);
 }
 return GH_OBJSTEP_OK;
}

/* Each original class forwards Move to 1BC0A0. Share the same validated
 * root profile across state 2, CORE 1A, room-bank program 0 and removal. */
int16_t gh_om_door_break_room(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x8f0||
    actor->original_vtable214!=word(actor->bytes+0x214))return 0;
 const unsigned kind=word(actor->bytes+0x2fc)>>16;
 if(kind==0x300&&actor->original_vtable214==0x422f90u)return 0x100;
 if(kind==0x313&&actor->original_vtable214==0x424128u)return 0x101;
 if(kind==0x331&&actor->original_vtable214==0x425b90u)return 0x102;
 if(kind==0x333&&actor->original_vtable214==0x425d48u)return 0x102;
 return 0;
}

/* OM300 is also placed in R701 and still forwards186928->1BC0A0.
 * Keep the legacy class profiles, but resolve the reused room from the
 * actual model/factory/placement before effects, sound or fragment Move. */
int16_t gh_om_door_break_model_room(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const int16_t legacy = gh_om_door_break_room(actor);
  if (!legacy || !model || !model->work || model->root.bytes != actor->bytes ||
      model->root.size != actor->size)
    return 0;
  if (model->work->room == (uint16_t)legacy)
    return legacy;
  if (model->work->room != 0x701 || legacy != 0x100 || actor->size != 0x8f0 ||
      actor->original_vtable214 != 0x422f90u || half(actor->bytes + 0x2fe) != 0x300 ||
      model->native_identity != model || !model->ready || !model->parts_ready)
    return 0;
  const gh_om_factory *factory = NULL;
  const gh_om_object *object = gh_om_registered_model_owner(model, &factory);
  return object && factory && factory->bound && factory->bindings.work == model->work &&
                 factory->bindings.pools == model->pools && !object->runtime_created &&
                 /*1C3CB8 has completed Init and both placement virtuals.
                  *The real OMS actor is stage7; stage4 is its pre-Init prefix.*/
                 object->source.type == 0x300 && object->source.bytes && object->source.size >= 64 &&
                 object->registered && object->stage == 7 && object->initialization &&
                 &object->initialization->model == model && object->view.bytes == actor->bytes &&
                 object->view.size == actor->size
             ? 0x701
             : 0;
}

/* 1793D0 calls room sound before it enters the same 15-tick wait as
 * the other props. A suspended request leaves phase and timer untouched. */
static gh_object_step_status prop_hit_wait(gh_om_frame_state *s, gh_om_init_state *owner,
                                           uint32_t *frontier)
{
  gh_title_player_view *view = &s->object->view;
  const uint32_t reaction = state_entry(s, 1);
  if (!reaction || (prop_four_states(s->object) && reaction != s->entry + 0x1b0))
    return fail(s, s->entry, frontier, GH_OBJSTEP_UNSUPPORTED);
  if (reaction == 0x1793d0 && !view->bytes[0x2f5]) {
    if (!owner || !s->runtime_bound || !s->runtime.break_sound)
      return fail(s, 0x2cba48, frontier, GH_OBJSTEP_UNSUPPORTED);
    s->break_sound =
        (gh_motion_sound_request){.model = &owner->model, .actor = view, .bank = 2, .program = 2};
    uint32_t pc = 0, handle = 0;
    const gh_actor_motion_status status =
        s->runtime.break_sound(s->runtime.context, &s->break_sound, &handle, &pc);
    if (status)
      return fail(s, pc ? pc : 0x2cba48, frontier,
                  status == GH_ACTOR_MOTION_UNSUPPORTED ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_CALLEE);
  }
  const size_t timer = reaction == 0x18aa00 ? 0x604 : reaction == 0x1897b8 ? 0xcd0 : 0x654;
  const gh_object_step_status status = gh_om_reaction_countdown15(view, timer);
  return status ? fail(s, s->entry, frontier, status) : GH_OBJSTEP_OK;
}

static gh_object_step_status door_break_001bc748(gh_om_frame_state *s,gh_om_init_state *c,
 const gh_boot_work *work,gh_static_transform_policy policy,uint32_t *frontier)
{
 uint8_t *p=s->object->view.bytes;
 if(!s->runtime_bound||!s->runtime.init||policy!=GH_STATIC_BINARY32_REFERENCE||
    !work->room||work->room!=gh_om_door_break_model_room(&c->model,&s->object->view)||p[0x624]>7||
    c->door_segments!=p+0x650||p[0x2f5]>3)
  return fail(s,0x1bc748,frontier,GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc=0;
 if(!p[0x2f5]){
  if(!s->special_phase){
   if(!s->runtime.break_effect||!s->object->view.alias_f0)
    return fail(s,0x306528,frontier,GH_OBJSTEP_UNSUPPORTED);
   uint32_t position[3];memcpy(position,s->object->view.alias_f0,sizeof(position));
   const gh_object_step_status status=s->runtime.break_effect(
       s->runtime.context,&c->model,position,0,&pc);
   if(status)return fail(s,pc?pc:0x306528,frontier,status);
   s->special_phase=1;
  }
  if(s->special_phase==1){
   if(!s->runtime.break_sound)return fail(s,0x2cba48,frontier,GH_OBJSTEP_UNSUPPORTED);
   s->break_sound=(gh_motion_sound_request){.model=&c->model,.actor=&s->object->view,.bank=2,.program=0};
   uint32_t handle=0;
   const gh_actor_motion_status status=s->runtime.break_sound(
       s->runtime.context,&s->break_sound,&handle,&pc);
   if(status)return fail(s,pc?pc:0x2cba48,frontier,
       status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
   s->special_phase=2;
  }
  if(s->special_phase==2){
   const gh_object_step_status status=door_break_spawn_001bcd70(s,c,frontier);
   if(status)return status;
   s->special_phase=3;
  }
  if(s->special_phase==3){
   if(!(word(p+0x5b8)&0x200u)&&!(word((const uint8_t *)work+0x5e4)&0x1000000u))
    put(p+0x5b8,word(p+0x5b8)&~0x40u);
   const uint64_t key=(uint64_t)word(p+0x53c)<<32|word(p+0x538);
   if(gh_room_state_mark_object_broken_002becb0(s->factory->bindings.room_state,key))
    return fail(s,0x2becb0,frontier,GH_OBJSTEP_CALLEE);
   s->special_phase=4;
  }
  if(s->special_phase==4){
   if(!s->runtime.break_collision)return fail(s,0x1331b8,frontier,GH_OBJSTEP_UNSUPPORTED);
   const uint64_t key=(uint64_t)word(p+0x544)<<32|word(p+0x540);
   const gh_object_step_status status=s->runtime.break_collision(s->runtime.context,key,&pc);
   if(status)return fail(s,pc?pc:0x1331b8,frontier,status);
   s->special_phase=5;
  }
  if(s->special_phase==5){
   if(gh_collision_solid_release_unit_001347e8(s->runtime.solids,&s->object->view,&pc))
    return fail(s,pc?pc:0x1347e8,frontier,GH_OBJSTEP_CALLEE);
   s->special_phase=6;
  }
  if(s->special_phase==6){
   const uint32_t flags=word(p+0x5b0);
   const uint32_t item=word(p+0x560);
   if(!(flags&0x10u)&&item!=0xffffu&&item!=0x9c3u)
    return fail(s,0x2923e8,frontier,GH_OBJSTEP_UNSUPPORTED);
   /* 1B7A78 does not select a default drop for the 0313 class. */
   put(p+0x5b0,(flags&~8u)|0x12u);
   s->special_phase=7;
  }
  if(gh_om_door_release_collision_001bd3f0(&c->geometry_state))
   return fail(s,0x12ec58,frontier,GH_OBJSTEP_UNSUPPORTED);
  p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;sh(p+0x62c,30);
 }
 if(s->special_phase!=8){
  if(p[0x2f5]==3){
   p[0x2f4]=3;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
  }else{
   const int16_t remaining=(int16_t)(uint16_t)(half(p+0x62c)-1u);
   sh(p+0x62c,(uint16_t)remaining);
   if(p[0x2f5]==2){
    const volatile float opacity=(float)remaining/15.0f;
    const float value=opacity;memcpy(p+0x24c,&value,4);
   }
   if(remaining<=0){
    if(p[0x2f5]==1)sh(p+0x62c,15);
    ++p[0x2f5];p[0x2f6]=p[0x2f7]=0;
   }
  }
  s->special_phase=8;
 }
 return fragment_tick_records(s,work,&c->model,c->door_segments,1,p[0x624],frontier);
}

static gh_object_step_status door_turn_step(gh_om_frame_state *s,gh_om_init_state *c,
    int closing,gh_static_transform_policy policy,uint32_t *frontier)
{
    uint8_t *p=s->object->view.bytes;
    if(policy!=GH_STATIC_BINARY32_REFERENCE)
        return fail(s,closing?0x1bc610:0x1bc538,frontier,GH_OBJSTEP_UNSUPPORTED);
    if(!p[0x2f6]){
        const unsigned kind=half(p+0x2fe);
        if(kind!=0x314&&kind!=0x354){
            if(!s->runtime_bound||!s->runtime.break_sound)
                return fail(s,0x2cba48,frontier,GH_OBJSTEP_UNSUPPORTED);
            s->break_sound=(gh_motion_sound_request){.model=&c->model,.actor=&s->object->view,
                .bank=2,.program=3};
            uint32_t handle=0,pc=0;
            gh_actor_motion_status status=s->runtime.break_sound(s->runtime.context,&s->break_sound,&handle,&pc);
            if(status)return fail(s,pc?pc:0x2cba48,frontier,
                status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
        }
        p[0x2f7]=0;
        p[0x2f6]=1;
    }
    if(p[0x2f6]!=1)return GH_OBJSTEP_OK;
    const float yaw=number(p+0x104),target=number(p+(closing?0x638:0x640));
    const uint32_t step_bits=0x3e0efa35u;
    const float cap=number((const uint8_t *)&step_bits);
    if(!isfinite(yaw)||!isfinite(target))
        return fail(s,0x2da1f8,frontier,GH_OBJSTEP_UNSUPPORTED);
    float delta=add(target,-yaw);
    if(delta>3.1415927f)delta=add(delta,-6.2831855f);
    if(delta<-3.1415927f)delta=add(delta,6.2831855f);
    if(delta>cap)delta=cap;
    if(delta<-cap)delta=-cap;
    float wrapped;
    if(gh_id_angle_reference_001f7d48(add(yaw,delta),&wrapped))
        return fail(s,0x1f7d48,frontier,GH_OBJSTEP_UNSUPPORTED);
    memcpy(p+0x104,&wrapped,4);
    if(wrapped==target)memset(p+0x2f4,0,4);
    return GH_OBJSTEP_OK;
}

/* 1BC300 tests the active player, then EnemyM+500 in native link order. */
static gh_object_step_status door_blocks_close(gh_om_frame_state *s,const gh_om_init_state *c,
    const float from[3],const gh_title_player_view *actor,float facing,float limit_squared,
    int *blocks,uint32_t *frontier)
{
    if(!actor||!actor->alias_f0)return fail(s,0x2db6b0,frontier,GH_OBJSTEP_ARGUMENT);
    const float arc=1.7453293f; /* ELF 3FDF66F3 */
    float to[3];
    memcpy(to,actor->alias_f0,sizeof(to));
    const float x=add(from[0],-to[0]),y=add(from[1],-to[1]),z=add(from[2],-to[2]);
    const float distance=add(add(mul(x,x),mul(y,y)),mul(z,z));
    if(!isfinite(distance))return fail(s,0x1f7e28,frontier,GH_OBJSTEP_UNSUPPORTED);
    *blocks=0;
    if(distance<limit_squared){
        uint32_t pc=0;
        if(gh_player_target_inside_arc_002da2d0(c->bindings->elf,c->bindings->elf_bytes,
            from,to,facing,arc,blocks,&pc))
            return fail(s,pc?pc:0x2da2d0,frontier,GH_OBJSTEP_UNSUPPORTED);
    }
    return GH_OBJSTEP_OK;
}

static gh_object_step_status door_wait_open(gh_om_frame_state *s,const gh_om_init_state *c,
    gh_static_transform_policy policy,uint32_t *frontier)
{
    if(policy!=GH_STATIC_BINARY32_REFERENCE)
        return fail(s,0x1bc300,frontier,GH_OBJSTEP_UNSUPPORTED);
    if(!s->environment_bound||!s->environment.player_binding_known||
       !s->environment.current_player||!s->environment.init||!c->bindings||
       c->bindings->init!=s->environment.init||!s->object->view.alias_f0)
        return fail(s,0x2db6b0,frontier,GH_OBJSTEP_UNSUPPORTED);
    uint8_t *p=s->object->view.bytes;
    float from[3],facing;
    memcpy(from,s->object->view.alias_f0,sizeof(from));
    const float range=add(number(p+0x610),0.7f);
    const float limit_squared=mul(range,range);
    if(!isfinite(limit_squared)||gh_id_angle_reference_001f7d48(add(number(p+0x638),-1.5707964f),&facing))
        return fail(s,0x1f7d48,frontier,GH_OBJSTEP_UNSUPPORTED);
    int blocks;
    gh_object_step_status status=door_blocks_close(s,c,from,s->environment.current_player,facing,
        limit_squared,&blocks,frontier);
    if(status||blocks)return status;
    const gh_game_init_state *init=s->environment.init;
    if(init->enemy_top){
        unsigned index=64;
        for(unsigned i=0;i<64;i++)if(init->enemy_top==init->enemies+i*20){index=i;break;}
        uint64_t visited=0;
        while(index!=UINT8_MAX){
            if(index>=64||(visited&(UINT64_C(1)<<index))||init->enemies[index*20+16]!=1||
               !init->enemy_actors[index])
                return fail(s,0x1bc414,frontier,GH_OBJSTEP_ARGUMENT);
            visited|=UINT64_C(1)<<index;
            const gh_game_title_player *enemy=init->enemy_actors[index];
            status=door_blocks_close(s,c,from,&enemy->view,facing,limit_squared,&blocks,frontier);
            if(status||blocks)return status;
            index=init->enemy_next[index];
        }
    }
    const uint32_t flags=word(p+0x620);
    if((flags&3u)==1&&p[0x2f4]<2){
        put(p+0x620,flags&~1u);
        p[0x2f4]=p[0x2f6]=p[0x2f7]=0;
        p[0x2f5]=2;
    }
    return GH_OBJSTEP_OK;
}

/* Original 2C51E8 selects a named object from canonical 754C58 and
 * returns its room retirement marker or object inactive bit. */
static gh_object_step_status r101_item_wait_gate(gh_om_frame_state *s,
 uint64_t key,int *can_settle,uint32_t *frontier)
{
 *can_settle=1;
 if(!key)return GH_OBJSTEP_OK;
 const gh_room_vector *actors;
 if(!s->runtime.resolve_actor||
    gh_room_registry_view(s->factory->bindings.pools,0x754c58,&actors)||
    (!actors->allocation.pointer&&actors->count))
  return fail(s,0x14fd98,frontier,GH_OBJSTEP_UNSUPPORTED);
 for(uint32_t i=0;i<actors->count;i++){
  const uint32_t handle=word((const uint8_t *)actors->allocation.pointer+4u*i);
  gh_title_player_view actor;
  uint32_t pc=0;
  if(s->runtime.resolve_actor(s->runtime.context,handle,&actor,&pc)||!actor.bytes||actor.size<0x300)
   return fail(s,0x14fd98,frontier,GH_OBJSTEP_UNSUPPORTED);
  const unsigned kind=half(actor.bytes+0x2fe);
  if(kind<0x300||kind>=0x500)continue;
  if(actor.size<0x5b4)return fail(s,0x14fd98,frontier,GH_OBJSTEP_UNSUPPORTED);
  uint64_t name;
  memcpy(&name,actor.bytes+0x538,sizeof(name));
  if(name!=key)continue;
  int retired;
  if(gh_om_room_slot_used_002bed08(s->factory->bindings.room_state,key,&retired))
   return fail(s,0x2bed08,frontier,GH_OBJSTEP_UNSUPPORTED);
  *can_settle=retired||((word(actor.bytes+0x5b0)&2u)!=0);
  break;
 }
 return GH_OBJSTEP_OK;
}
/* 2DB8B8 offers the original placed-item interaction at the two priorities. */
/* Same registered object and live synchronous callback; never infer an
 *open sound from a later unrelated item frame.*/
int gh_om_r700_casket_sound_request(const gh_actor_model *model, const void *key)
{
  if (!model || !model->pools || !model->pools->objects || !model->ready)
    return 0;
  const gh_room_pools *pools = model->pools;
  if (pools->object_slots > pools->object_capacity)
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *b = pools->objects + i;
    if (b->kind != GH_ROOM_OBJECT_OM || !b->owner || !b->object)
      continue;
    const gh_om_factory *factory = b->owner;
    const gh_om_object *o = b->object;
    if ((!gh_om_r700_reward_casket(o) && !gh_om_book_ticket(o) && !gh_om_r301_key_casket(o)) ||
        (!gh_om_r301_key_casket(o) && o->item_factory != factory) || o->handle != b->handle ||
        !o->initialization || &o->initialization->model != model)
      continue;
    const gh_om_frame_state *s = o->r700_casket_pending_frame;
    if (!s || !s->bound || s->factory != factory || s->object != o || s->handle != o->handle ||
        s->phase != 1 || s->entry != 0x1c0378 || !s->runtime_bound || key != &s->break_sound)
      return 0;
    const gh_motion_sound_request *r = &s->break_sound;
    if (r->model != model || r->actor != &o->view || r->bank || r->part || r->other_actor || r->argument7 ||
        r->argument8 || r->sequence_owner || r->sequence_record_index || r->sequence_surface ||
        memcmp(r->sequence_record, (const uint8_t[12]){0}, 12))
      return 0;
    return (s->om35d_activation_stage == 1 && o->view.bytes[0x2f6] == 10 && r->program == 0xfb) ||
           (s->om35d_activation_stage == 3 && o->view.bytes[0x2f6] == 11 && r->program == 0xfa);
  }
  return 0;
}
static gh_object_step_status r700_casket_sound(gh_om_frame_state *s, int16_t program, uint32_t *pc)
{
  gh_om_object *o = s->object;
  if (!s->runtime.break_sound || !o->initialization || o->r700_casket_pending_frame)
    return fail(s, 0x2cba48, pc, GH_OBJSTEP_ARGUMENT);
  s->break_sound = (gh_motion_sound_request){
      .model = &o->initialization->model, .actor = &o->view, .bank = 0, .program = program};
  uint32_t handle = 0;
  o->r700_casket_pending_frame = s;
  const gh_actor_motion_status status =
      s->runtime.break_sound(s->runtime.context, &s->break_sound, &handle, pc);
  o->r700_casket_pending_frame = NULL;
  return status ? fail(s, *pc ? *pc : 0x2cba48, pc,
                       status == GH_ACTOR_MOTION_UNSUPPORTED ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_CALLEE)
                : GH_OBJSTEP_OK;
}
static gh_object_step_status r700_reward_casket_confirm(gh_om_frame_state *s,
                                                        const gh_title_player_view *player, uint32_t *pc)
{
  gh_om_object *o = s->object;
  uint8_t *p = o->view.bytes;
  if ((!gh_om_r700_reward_casket(o)&&!gh_om_book_ticket(o)&&!gh_om_r301_key_casket(o)) || !p[0x674] || !player || !player->alias_f0)
    return fail(s, 0x1c0cd8, pc, GH_OBJSTEP_ARGUMENT);
  if (!s->om35d_activation_stage) {
    float turn, yaw;
    const gh_om_init_state *init = o->initialization;
    if (gh_player_target_angle_002da038(init->bindings->elf, init->bindings->elf_bytes,
                                        (const float *)o->view.alias_f0, (const float *)player->alias_f0,
                                        number(p + 0x104), 3.1415927f, &turn, pc) ||
        gh_id_angle_reference_001f7d48(add(number(p + 0x104), turn), &yaw))
      return fail(s, *pc ? *pc : 0x1f7d48, pc, GH_OBJSTEP_UNSUPPORTED);
    memcpy(p + 0x104, &yaw, 4);
    p[0x2f6] = 10;
    s->om35d_activation_stage = 1;
  }
  if (s->om35d_activation_stage == 1) {
    gh_object_step_status status = r700_casket_sound(s, 0xfb, pc);
    if (status)
      return status;
    s->om35d_activation_stage = 2;
  }
  if (s->om35d_activation_stage == 2) {
    /* 1C0D90 branches on placed bit5. Named OMS objects persist in
     * the room's broken-object list. Dropped items use the save serial. */
    if (word(p + 0x5b0) & 0x20u) {
      const uint64_t key = (uint64_t)word(p + 0x53c) << 32 | word(p + 0x538);
      if (!gh_om_r301_key_casket(o) || !key ||
          gh_room_state_mark_object_broken_002becb0(s->factory->bindings.room_state, key))
        return fail(s, 0x2becb0, pc, GH_OBJSTEP_CALLEE);
    } else {
      const gh_core_save_view save = o->initialization->bindings->save;
      if (!save.bytes || save.size < GH_CORE_SAVE_BYTES)
        return fail(s, 0x1fb2d8, pc, GH_OBJSTEP_UNSUPPORTED);
      const uint16_t serial = half(p + 0x662);
      for (unsigned i = 0; i < 128; i++)
        if (half(save.bytes + 0x28a + i * 16 + 6) == serial) {
          sh(save.bytes + 0x28a + i * 16, 0xffff);
          break;
        }
    }
    put(p + 0x630, 0);
    s->om35d_activation_stage = 9;
    s->special_phase = 1;
  }
  return GH_OBJSTEP_OK;
}
/* 1C1E00..2084. Both kinds of book use the same signed countdown.
 * Choose the model and reward separately from the opening animation. */
static gh_object_step_status r204_reward_ticket_book(gh_om_frame_state *s, uint32_t *pc)
{
  gh_om_object *parent = s->object;
  uint8_t *p = parent->view.bytes;
  if (!gh_om_book_ticket(parent))
    return fail(s, 0x1c1e00, pc, GH_OBJSTEP_ARGUMENT);
  if (s->special_phase)
    return GH_OBJSTEP_OK;
  gh_om_runtime_create *create = &s->box_item_drop.create;
  gh_om_object *book = create->object;
  if (p[0x2f6] == 20) {
    gh_om_factory *f = (gh_om_factory *)(void *)s->factory;
    gh_scene_placement_status status = gh_om_factory_create_0030fa98(f, create, gh_om_r104_skill_ticket(parent) ? 0x3c6 : 0x3c7, 0xffff, &book);
    if (status)
      return fail(s, f->frontier ? f->frontier : 0x30fa98, pc, GH_OBJSTEP_CALLEE);
    if (book) {
      status = gh_om_factory_initialize_runtime_book_001b6fb8(f, book, pc);
      if (status)
        return fail(s, *pc ? *pc : 0x1b6fb8, pc, GH_OBJSTEP_CALLEE);
      status = gh_om_r204_book_configure(book, parent, pc);
      if (status)
        return fail(s, *pc ? *pc : 0x1c1e44, pc, GH_OBJSTEP_CALLEE);
    }
    sh(p + 0x568, 30);
    p[0x2f6] = 21;
    s->r204_book_stage = 6;
  } else if (p[0x2f6] == 21) {
    const uint16_t remaining = half(p + 0x568);
    if (remaining & 0x8000u) {
      if (!s->runtime.award_item)
        return fail(s, 0x1fb8b8, pc, GH_OBJSTEP_UNSUPPORTED);
      const gh_object_step_status status =
          s->runtime.award_item(s->runtime.context, &s->pickup, &parent->view, pc);
      if (status)
        return fail(s, *pc ? *pc : 0x1fb8b8, pc, status);
    }
    /*The original acquisition frame still executes1C1F84's last lift.
   *Commit its next phase only after the fallible native book call, so a
   *retry cannot skip that lift or repeat the already-paid reward. */
    if (book && gh_om_r204_book_lift(book, parent, pc))
      return fail(s, *pc ? *pc : 0x1c1fa8, pc, GH_OBJSTEP_CALLEE);
    sh(p + 0x568, (uint16_t)(remaining - 1u));
    if (remaining & 0x8000u) {
      p[0x2f6] = 22;
      s->r204_book_stage = 7;
    }
  } else if (p[0x2f6] == 22) {
    if (!s->runtime.break_collision)
      return fail(s, 0x1b7680, pc, GH_OBJSTEP_UNSUPPORTED);
    uint64_t key;
    memcpy(&key, p + 0x540, 8);
    gh_object_step_status status = s->runtime.break_collision(s->runtime.context, key, pc);
    if (status)
      return status;
    p[0x660] = p[0x675] = 1;
    float alpha = number(p + 0x24c);
    if (alpha > 1)
      alpha = 1;
    alpha = add(alpha, -number((const uint8_t *)&(const uint32_t){0x3ca3d70a}));
    const uint32_t flags = word(p + 0x250);
    put(p + 0x250, flags | 0x10u);
    memcpy(p + 0x24c, &alpha, 4);
    if (alpha <= number((const uint8_t *)&(const uint32_t){0x3d4ccccd})) {
      put(p + 0x250, (flags | 0x12u) & ~0x10u);
      put(p + 0x24c, 0);
      sh(p + 0x568, 120);
      p[0x2f6] = 23;
      s->r204_book_stage = 8;
    }
  } else if (p[0x2f6] == 23) {
    uint16_t remaining = half(p + 0x568);
    /*Once the signed timeout has expired, retain it during a suspended
   *DetachActor/UI recycle rather than consuming another countdown. */
    if (!(remaining & 0x8000u)) {
      remaining = (uint16_t)(remaining - 1u);
      sh(p + 0x568, remaining);
    }
    if (remaining & 0x8000u) {
      if (!s->runtime.award_item)
        return fail(s, 0x312708, pc, GH_OBJSTEP_UNSUPPORTED);
      const gh_object_step_status status =
          s->runtime.award_item(s->runtime.context, &s->pickup, &parent->view, pc);
      if (status)
        return fail(s, *pc ? *pc : 0x312708, pc, status);
      put(p + 0x2f4, 1);
      s->r204_book_stage = 9;
    }
  } else
    return fail(s, 0x1c0744, pc, GH_OBJSTEP_UNSUPPORTED);
  s->special_phase = 1;
  return GH_OBJSTEP_OK;
}

static gh_object_step_status r700_reward_casket_update(gh_om_frame_state *s,
                                                       const gh_title_player_view *player, int *handled,
                                                       uint32_t *pc)
{
  *handled = 0;
  gh_om_object *o = s->object;
  uint8_t *p = o->view.bytes;
  if ((!gh_om_r700_reward_casket(o)&&!gh_om_book_ticket(o)&&!gh_om_r301_key_casket(o)))
    return fail(s, 0x1c0678, pc, GH_OBJSTEP_ARGUMENT);
  if(gh_om_book_ticket(o)&&p[0x2f6]>=20){
    *handled=1;return r204_reward_ticket_book(s,pc);
  }
  if (s->om35d_activation_stage == 1 || s->om35d_activation_stage == 2) {
    *handled = 1;
    return r700_reward_casket_confirm(s, player, pc);
  }
  if (p[0x2f6] < 10)
    return GH_OBJSTEP_OK;
  *handled = 1;
  if (s->special_phase)
    return GH_OBJSTEP_OK;
  if (p[0x2f6] == 10) {
    gh_actor_model *model = &o->initialization->model;
    if (model->part_count > 1) {
      const gh_actor_part *lid;
      if (gh_actor_model_part_at(model, 1, &lid) || !lid->bytes)
        return fail(s, 0x1c1b2c, pc, GH_OBJSTEP_ARGUMENT);
      const float minimum = number((const uint8_t *)&(const uint32_t){0xbfc90fdbu});
      float angle =
          add(number(lid->bytes + 0x100), number((const uint8_t *)&(const uint32_t){0xbe32b8c2u}));
      if (!isfinite(angle))
        return fail(s, 0x1c1b7c, pc, GH_OBJSTEP_ARGUMENT);
      if (angle < minimum) {
        angle = minimum;
        p[0x2f6] = 11;
      }
      memcpy(lid->bytes + 0x100, &angle, 4);
    } else
      p[0x2f6] = 11;
  } else if (p[0x2f6] == 11) {
    if (!s->om35d_activation_stage)
      s->om35d_activation_stage = 3;
    if (s->om35d_activation_stage == 3) {
      gh_object_step_status status = r700_casket_sound(s, 0xfa, pc);
      if (status)
        return status;
      s->om35d_activation_stage = 4;
    }
    if (s->om35d_activation_stage == 4) {
      if (gh_om_book_ticket(o)) {
        const gh_core_save_view save = o->initialization->bindings->save;
        if (!save.bytes || save.size < GH_CORE_SAVE_BYTES)
          return fail(s, 0x1fb928, pc, GH_OBJSTEP_ARGUMENT);
        /* 1C1C38 calls 1FAF58 for A00..AFF and 1FB928 for roulette.
         * Both duplicate paths select 3D7 without awarding another book. */
        const uint8_t *work = (const uint8_t *)s->factory->bindings.work;
        int unowned;
        if (gh_om_r104_skill_ticket(o)) {
          unowned = !(word(work + 0x594) & 0x800000u) && (int8_t)save.bytes[0xb0 + 0x5d] < 0;
        } else {
          const unsigned roulette = gh_om_r500_rescue_ticket(o) ? 17u : 4u;
          unowned = !gh_reel_owned_001fb928(save, s->factory->bindings.work, roulette);
        }
        if (unowned) {
          p[0x2f6] = 20;
          s->om35d_activation_stage = 5;
          s->special_phase = 1;
          return GH_OBJSTEP_OK;
        }
      }
      if (!s->runtime.drop_item)
        return fail(s, 0x2923e8, pc, GH_OBJSTEP_UNSUPPORTED);
      s->box_item_drop.selected_kind = gh_om_r301_key_casket(o)?0x3d9:gh_om_book_ticket(o)?0x3d7:0x3d2;
      s->box_item_drop.configured = 1;
      gh_object_step_status status =
          s->runtime.drop_item(s->runtime.context, &s->box_item_drop, &o->view, pc);
      if (status)
        return fail(s, *pc ? *pc : 0x2923e8, pc, status);
      gh_om_object *child = s->box_item_drop.create.object;
      if (child) {
        if (!gh_om_runtime_item_resource(child) ||
            child->runtime_kind != (gh_om_r301_key_casket(o)?0x3d9:gh_om_book_ticket(o)?0x3d7:0x3d2) ||
            child->r700_casket_reward_parent != o->handle)
          return fail(s, 0x1c1d0c, pc, GH_OBJSTEP_ARGUMENT);
        child->view.bytes[0x676] = (uint8_t)((child->view.bytes[0x676] & ~5u) | (p[0x676] & 5u));
      }
      p[0x2f6] = 12;
      s->om35d_activation_stage = 5;
    }
  } else if (p[0x2f6] == 12) {
    if (!s->runtime.break_collision)
      return fail(s, 0x1b7680, pc, GH_OBJSTEP_UNSUPPORTED);
    uint64_t key;
    memcpy(&key, p + 0x540, 8);
    gh_object_step_status status = s->runtime.break_collision(s->runtime.context, key, pc);
    if (status)
      return status;
    p[0x660] = p[0x675] = 1;
    float alpha = number(p + 0x24c);
    if (alpha > 1)
      alpha = 1;
    alpha = add(alpha, -number((const uint8_t *)&(const uint32_t){0x3ca3d70au}));
    const uint32_t flags = word(p + 0x250);
    put(p + 0x250, flags | 0x10u);
    memcpy(p + 0x24c, &alpha, 4);
    if (alpha <= number((const uint8_t *)&(const uint32_t){0x3e19999au})) {
      put(p + 0x2f4, 1);
      put(p + 0x250, (flags | 0x12u) & ~0x10u);
      put(p + 0x24c, 0);
    }
  } else
    return fail(s, 0x1c0744, pc, GH_OBJSTEP_UNSUPPORTED);
  s->special_phase = 1;
  return GH_OBJSTEP_OK;
}

/*1C0C64..CCD8: original action0 prompt and its real confirmation callback.*/
static gh_object_step_status r700_reward_casket_offer(gh_om_frame_state *s,
                                                      const gh_title_player_view *player,
                                                      const float position[4], uint32_t *pc)
{
  if ((!gh_om_r700_reward_casket(s->object) && !gh_om_book_ticket(s->object) &&
       !gh_om_r301_key_casket(s->object)) ||
      !s->runtime.action_buttons || !player || !player->alias_f0)
    return fail(s, 0x1c0c64, pc, GH_OBJSTEP_ARGUMENT);
  if (s->object->view.bytes[0x674])
    return r700_reward_casket_confirm(s, player, pc);
  const gh_om_init_state *init = s->object->initialization;
  float from[3];
  memcpy(from, player->alias_f0, sizeof(from));
  const float x = add(position[0], -from[0]), z = add(position[2], -from[2]);
  const float distance = add(mul(x, x), mul(z, z));
  int direct = distance <= 2.0f;
  if (direct && distance >= 0.5f) {
    float turn;
    if (gh_player_target_angle_002da038(init->bindings->elf, init->bindings->elf_bytes, from, position,
                                        number(player->bytes + 0x104), 3.1415927f, &turn, pc))
      return fail(s, *pc ? *pc : 0x2da038, pc, GH_OBJSTEP_CALLEE);
    direct = fabsf(turn) < number((const uint8_t *)&(const uint32_t){0x3f060a92u});
  }
  const gh_action_set_request request = {
      .priority = direct ? 8 : 7, .life = 0, .callback_id = 0x1c20c8, .argument = s->object};
  int emitted;
  unsigned index;
  if (gh_action_button_set_001f7858(s->runtime.action_buttons, &request, &emitted, &index, pc))
    return fail(s, *pc ? *pc : 0x1f7858, pc, GH_OBJSTEP_CALLEE);
  return GH_OBJSTEP_OK;
}

static gh_object_step_status r101_placed_item_offer(gh_om_frame_state *s,
 const gh_title_player_view *player,const float position[4],uint32_t *frontier)
{
 if(player->size<0x15f8)return fail(s,0x10b698,frontier,GH_OBJSTEP_ARGUMENT);
 if((word(player->bytes+0x15f4)&0x400000u)||(int32_t)word(s->runtime.init->enemies+0x514)>0)
  return GH_OBJSTEP_OK;
 const gh_om_init_state *init=s->object->initialization;
 if(!init||!init->bindings||!s->runtime.action_buttons)
  return fail(s,0x1f7858,frontier,GH_OBJSTEP_ARGUMENT);
 float from[3];
 memcpy(from,player->alias_f0,sizeof(from));
 const float x=add(position[0],-from[0]),z=add(position[2],-from[2]);
 const float distance=add(mul(x,x),mul(z,z));
 int direct=distance<=2.0f;
 uint32_t pc=0;
 if(direct&&distance>=0.5f){
  float turn;
  if(gh_player_target_angle_002da038(init->bindings->elf,init->bindings->elf_bytes,
      from,position,number(player->bytes+0x104),3.1415927f,&turn,&pc))
   return fail(s,pc?pc:0x2da038,frontier,GH_OBJSTEP_CALLEE);
  direct=fabsf(turn)<0.2617994f;
 }
 const gh_action_set_request request={.priority=direct?8:7,.life=6,
     .callback_id=0x2db978,.argument=s->object};
 int emitted;
 unsigned index;
 if(gh_action_button_set_001f7858(s->runtime.action_buttons,&request,&emitted,&index,&pc))
  return fail(s,pc?pc:0x1f7858,frontier,GH_OBJSTEP_CALLEE);
 return GH_OBJSTEP_OK;
}

/* 1C0678's ordinary unattached idle/fall states. Unknown pickup
 * dispatch and active effect requests retain their original boundaries. */
#ifdef GH_NATIVE_STARTUP_QA
static gh_object_step_status item_contact_stop_at(gh_om_frame_state *s,const gh_boot_work *work,
        uint32_t *frontier,unsigned line)
{
 const gh_om_object *item=s->object;
 const uint8_t *raw=item->view.bytes;
 fprintf(stderr,"QA_ITEM_CONTACT_STOP {\"file\":\"game_om_frame.c\",\"line\":%u,"
     "\"function\":\"r101_item_move\",\"pc\":\"001C20D8\",\"room\":%u,"
     "\"runtime_created\":%u,\"runtime_kind\":%u,\"placed_kind\":%u,\"object_kind\":%u,"
     "\"state_670\":%u,\"flags_676\":%u}\n",
     line,(unsigned)(uint16_t)work->room,(unsigned)item->runtime_created,(unsigned)item->runtime_kind,
     (unsigned)item->source.type,(unsigned)half(raw+0x2fe),word(raw+0x670),(unsigned)raw[0x676]);
 return fail(s,0x1c20d8,frontier,GH_OBJSTEP_UNSUPPORTED);
}
#define item_contact_stop(s,work,f) item_contact_stop_at((s),(work),(f),__LINE__)
#else
#define item_contact_stop(s,work,f) fail((s),0x1c20d8,(f),GH_OBJSTEP_UNSUPPORTED)
#endif

static gh_object_step_status r101_item_move(gh_om_frame_state *s,const gh_boot_work *work,uint32_t *f)
{
 gh_title_player_view *actor=&s->object->view;
 uint8_t *p=actor->bytes;
 if(!actor->alias_f0||actor->size<0x680||!s->runtime.scene_tables||!s->runtime.init)
  return fail(s,0x1c0678,f,GH_OBJSTEP_ARGUMENT);
 const unsigned kind=s->object->runtime_kind;
 const int16_t room=work->room;
 const int placed_item=(gh_om_currency_item(s->object,room)||gh_om_r302_placed_roulette(s->object));
 const int dropped_item=s->object->runtime_created&&(gh_om_item_factory_class((uint16_t)kind)?
     gh_om_runtime_item_resource(s->object):gh_om_runtime_pickup_supported(room,kind));
 const int casket=(kind==0x3dc&&gh_om_r700_reward_casket(s->object))||gh_om_book_ticket(s->object)||gh_om_r301_key_casket(s->object);
 if(s->object->runtime_created&&kind==0x3dc&&!casket)return fail(s,0x1c0678,f,GH_OBJSTEP_ARGUMENT);
 if(p[0x2f4]){
  if(p[0x2f4]==1&&(dropped_item||placed_item||casket))
   return remove_object(s,f); /* Original PMF[1] 1C2260 -> 1B79B0. */
  return fail(s,s->entry,f,GH_OBJSTEP_UNSUPPORTED);
 }
 if (casket) {
   int handled = 0;
   gh_object_step_status status = r700_reward_casket_update(s, s->environment.current_player, &handled, f);
   if (status || handled)
     return status;
 }
 if(s->special_phase)return GH_OBJSTEP_OK;
 if((dropped_item||placed_item)&&(p[0x2f6]==4||p[0x2f6]==5)){
  if(p[0x2f6]==4){
   if(!s->runtime.award_item)return fail(s,0x1c2408,f,GH_OBJSTEP_UNSUPPORTED);
   if(!s->pickup.stage){
    sh(p+0x568,30);
    p[0x660]=p[0x675]=1;
   }
   uint32_t pc=0;
   gh_object_step_status status=s->runtime.award_item(s->runtime.context,&s->pickup,actor,&pc);
   if(status)return fail(s,pc?pc:0x1c2408,f,status);
   sh(p+0x568,5);
   p[0x2f6]=5;
  }
  float yaw=add(number(p+0x104),0.5235988f);
  if(gh_id_angle_reference_001f7d48(yaw,&yaw))return fail(s,0x1f7d48,f,GH_OBJSTEP_UNSUPPORTED);
  memcpy(p+0x104,&yaw,4);
  const uint16_t remaining=half(p+0x568);
  if(remaining){
   sh(p+0x568,remaining-1);
   const float height=add(number(actor->alias_f0+4),0.2f);
   memcpy(actor->alias_f0+4,&height,4);
  }
  float alpha=number(p+0x24c);
  if(alpha>1.0f)alpha=1.0f;
  alpha=add(alpha,-0.02f);
  const uint32_t flags=word(p+0x250);
  if(alpha<=0.15f){
   p[0x2f4]=1;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
   put(p+0x250,(flags|0x12u)&~0x10u);
   put(p+0x24c,0);
  }else{
   put(p+0x250,flags|0x10u);
   memcpy(p+0x24c,&alpha,4);
  }
  s->special_phase=1;
  return GH_OBJSTEP_OK;
 }
 const uint32_t attached=word(p+0x630);
 if(attached){
  const gh_om_init_state *init=s->object->initialization;
  gh_title_player_view owner={0};
  uint32_t pc=0;
  const gh_actor_model *carrier=init->item_attachment_owner;
  if (word(p + 0x634) != 10 || !gh_enemy_entry_offer_attached(carrier, attached, s->object->handle) ||
      kind != word(carrier->root.bytes + 0x560) || !gh_om_runtime_item_resource(s->object) ||
      !s->runtime.resolve_actor || s->runtime.resolve_actor(s->runtime.context, attached, &owner, &pc) ||
      owner.bytes != carrier->root.bytes)
    return fail(s, pc ? pc : 0x1c2378, f, GH_OBJSTEP_UNSUPPORTED);
 }
 if(p[0x2f6]==0){
  if(p[0x676]&2u){
   p[0x2f6]=2;
   s->special_phase=1;
   return GH_OBJSTEP_OK;
  }
  uint32_t draw;
  if(gh_game_mt_next_0030f348(&s->runtime.init->random,&draw))
   return fail(s,0x31cfe0,f,GH_OBJSTEP_UNSUPPORTED);
  sh(p+0x56a,(uint16_t)(draw%30u+30u)); /* 1C0794 DIVU */
  put(p+0x620,word(actor->alias_f0+4));
  p[0x2f6]=1;
 }
 if(p[0x2f6]==2){
  uint64_t parent_key;
  memcpy(&parent_key,p+0x668,sizeof(parent_key));
  int can_settle;
  gh_object_step_status status=r101_item_wait_gate(s,parent_key,&can_settle,f);
  if(status)return status;
  put(p+0x610,0);put(p+0x618,0);
  put(p+0x614,word(p+0x600)^0x80000000u);
  if(can_settle)p[0x2f6]=3;
 }else if(p[0x2f6]==1||p[0x2f6]==3){
  const int settled=p[0x2f6]==3;
  const gh_title_player_view *player=s->environment.current_player;
  if(settled&&(!s->environment_bound||!player||!player->bytes||player->size<0x54c))
   return fail(s,0x2db6b0,f,GH_OBJSTEP_UNSUPPORTED);
  float position[4],next[4],hit[4];
  memcpy(position,actor->alias_f0,sizeof(position));
  memcpy(next,position,sizeof(next));
  float speed=number(p+0x614);
  unsigned next_phase=p[0x2f6];
  if(!attached&&!(settled&&(p[0x676]&2u))){
   for(unsigned i=0;i<3;i++)next[i]=add(position[i],number(p+0x610+4u*i));
   speed=add(speed,-number(p+0x600));
   const int up=!settled&&(speed>=0||number(p+0x620)<next[1]);
   if(!settled||speed<=0){
    gh_scene_ray_request q={.mask=up?7u:2u,.flags=0x400,.hit_position=hit,.segmented=1};
    memcpy(q.from,position,sizeof(position));memcpy(q.to,next,sizeof(next));
    q.from[1]=add(q.from[1],up?-0.5f:0.5f);
    q.to[1]=add(q.to[1],up?1.0f:-1.0f);
    uint32_t pc=0;
    int did_hit;
    if(gh_scene_ray_query_00131e10(s->runtime.scene_tables,&q,&did_hit,&pc))
     return fail(s,pc?pc:0x131e10,f,GH_OBJSTEP_UNSUPPORTED);
    if(did_hit){
     const float boundary=add(hit[1],up?-0.5f:0.5f);
     if((up&&boundary<next[1])||(!up&&next[1]<boundary)){
      next[1]=boundary;
      if(settled)speed=-number(p+0x600);
      else if(!up)next_phase=2;
     }
    }
   }
  }
  if(!settled&&next[1]<-900.0f){
   p[0x2f4]=1;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
  }else{
   if(settled){
    const int alive=(int16_t)half(player->bytes+0x54a)>0;
    if(alive&&half((const uint8_t *)work+0x610)==0xffff){
     if(!player->alias_f0)return item_contact_stop(s,work,f);
     float origin[4],distance=0;
     memcpy(origin,player->alias_f0,sizeof(origin));
     origin[1]=add(origin[1],0.5f);
     for(unsigned i=0;i<3;i++){
      const float delta=add(next[i],-origin[i]);
      distance=add(distance,mul(delta,delta));
     }
     if(distance<((p[0x676]&4u)?16.0f:4.0f)){
      if((!dropped_item&&!placed_item&&!casket)||(word(p+0x670)!=0x31&&!casket))
       return item_contact_stop(s,work,f);
      int blocked=0;
      if(p[0x676]&1u){
       gh_scene_ray_request ray={.mask=7,.flags=0x204,.segmented=1};
       memcpy(ray.from,next,sizeof(ray.from));
       memcpy(ray.to,origin,sizeof(ray.to));
       uint32_t pc=0;
       if(gh_scene_ray_query_00131e10(s->runtime.scene_tables,&ray,&blocked,&pc))
        return fail(s,pc?pc:0x131e10,f,GH_OBJSTEP_UNSUPPORTED);
      }
      if (!blocked && casket) {
        const gh_object_step_status status = r700_reward_casket_offer(s, player, next, f);
        if (status)
          return status;
        next_phase = p[0x2f6]; /* Keep1C0D60's confirmed phase through the shared motion tail. */
      }
      if (!blocked && placed_item && !casket) {
        const gh_object_step_status status = r101_placed_item_offer(s, player, next, f);
        if (status)
          return status;
      }
      if(!blocked&&dropped_item&&!casket){
       gh_om_init_state *init=s->object->initialization;
       if(gh_om_r101_item_collect_001c24e8(init))
        return fail(s,init->frontier?init->frontier:0x1c24e8,f,GH_OBJSTEP_UNSUPPORTED);
       next_phase=4;
      }
     }
    }
    if(alive){
     const uint16_t remaining=(uint16_t)(half(p+0x56a)-1u);
     if((int16_t)remaining<1){
      if(!s->runtime.break_effect)return fail(s,0x306838,f,GH_OBJSTEP_UNSUPPORTED);
      uint32_t position_bits[3],pc=0;
      memcpy(position_bits,next,sizeof(position_bits));
      gh_object_step_status status=s->runtime.break_effect(s->runtime.context,
          &s->object->initialization->model,position_bits,0,&pc);
      if(status)return fail(s,pc?pc:0x306838,f,status);
      sh(p+0x56a,60);
     }else sh(p+0x56a,remaining);
    }
    if(!(p[0x676]&2u)){
     float yaw=add(number(p+0x104),0.08726646f);
     if(gh_id_angle_reference_001f7d48(yaw,&yaw))return fail(s,0x1f7d48,f,GH_OBJSTEP_UNSUPPORTED);
     memcpy(p+0x104,&yaw,4);
    }
   }
   p[0x2f6]=(uint8_t)next_phase;
  }
  memcpy(actor->alias_f0,next,sizeof(next));
  memcpy(p+0x614,&speed,4);
 }else return fail(s,0x1c0678,f,GH_OBJSTEP_UNSUPPORTED);
 /* 1C24E8 may detach the item during this frame's proximity step. */
 if(word(p+0x630)){
  gh_om_init_state *init=s->object->initialization;
  if(gh_om_r101_item_follow_001c2378(init))
   return fail(s,init->frontier?init->frontier:0x1c2378,f,GH_OBJSTEP_UNSUPPORTED);
 }
 s->special_phase=1;
 return GH_OBJSTEP_OK;
}
static gh_object_step_status r101_item_save_position(gh_om_frame_state *s,uint32_t *f)
{
 gh_title_player_view *actor=&s->object->view;
 uint8_t *p=actor->bytes;
 if(word(p+0x5b0)&0x20u)return GH_OBJSTEP_OK;
 if ((s->factory->bindings.work->room == 0x104 && s->object->runtime_kind == 0x3da &&
      word(p + 0x560) == 0xa5d) ||
     (s->factory->bindings.work->room==0x204&&s->object->runtime_created&&
      s->object->runtime_kind==0x3da&&word(p+0x560)==0x904)||
     (gh_om_r700_reward_casket(s->object)||gh_om_r500_rescue_ticket(s->object))) {
   /*1FB3F0 restores9C2 after Init cached67C. Original1C0450 then
   * commits the ID/flags/pose through1FB1C0 and refreshes67C/677. */
   /* 1C0450 also synchronizes the authored ID, flags and fixed rotation. */
   if (word(p + 0x560) != word(p + 0x67c) || p[0x676] != p[0x677] ||
       memcmp(p + 0x490, actor->alias_f0, 16) || ((p[0x676] & 2u) && memcmp(p + 0x5d0, p + 0x100, 16))) {
     gh_om_init_state *init = common(s);
     if (gh_om_r101_item_save_001fb1c0(init, actor->alias_f0))
       return fail(s, init->frontier ? init->frontier : 0x1fb1c0, f, GH_OBJSTEP_UNSUPPORTED);
   }
   put(p + 0x67c, word(p + 0x560));
   p[0x677] = p[0x676];
   return GH_OBJSTEP_OK;
 }
 if(word(p+0x560)!=word(p+0x67c)||p[0x676]!=p[0x677]||(p[0x676]&2u))
  return fail(s,0x1c0450,f,GH_OBJSTEP_UNSUPPORTED);
 if(!memcmp(p+0x490,actor->alias_f0,16))return GH_OBJSTEP_OK;
 uint8_t previous[12];
 memcpy(previous,p+0x490,12);
 const uint32_t flags=word(p+0x5b8);
 gh_om_init_state *init=common(s);
 if(gh_om_r101_item_position_001c2630(init,actor->alias_f0))
  return fail(s,init->frontier?init->frontier:0x1fb1c0,f,GH_OBJSTEP_UNSUPPORTED);
 memcpy(p+0x490,previous,12);
 put(p+0x5b8,flags);
 return GH_OBJSTEP_OK;
}
/* 190948 uses its own four base hit checks before the shared 1B76D8 tail. */
static gh_object_step_status om311_move(gh_om_frame_state *s,gh_static_transform_policy policy,uint32_t *f)
{
 gh_om311_state *state=(gh_om311_state*)s->object->initialization;
 uint8_t *p=s->object->view.bytes;
 if(!s->special_phase){
  const unsigned mode=p[0x2f4];
  if(mode==0){
   for(;s->hit_index<4;++s->hit_index){
    const unsigned index=s->hit_index;
    const gh_hitarea_object *box=state->created[index]?&state->boxes[index]:NULL;
    if(box&&box->state!=state->common.bindings->init)return fail(s,0x1b7380,f,GH_OBJSTEP_ARGUMENT);
    int hit=0;
    uint32_t frontier=0;
    const gh_om_damage_status damage=gh_om_check_damage_001b7380(&s->damage_calls[index],
     &s->object->view,box,box?box->state->heat+0x10:NULL,policy,&hit,&frontier);
    if(damage)return fail(s,frontier?frontier:0x1b7380,f,
     damage==GH_OM_DAMAGE_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
    if(hit){
     uint8_t *health=p+0xf88+2*index;
     const uint16_t updated=(uint16_t)(half(health)-word(box->bytes+0x4c));
     sh(health,updated);
     p[0x2f4]=updated&0x8000u?2:1;
     p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
     if(p[0x2f4]==2){
      p[0xf90]=(uint8_t)index;
      put(p+0x5b0,word(p+0x5b0)|1u);
     }
    }
   }
  }else if(mode==1){
   if(!p[0x2f5]){
    sh(p+0xf84,15);
    p[0x2f5]=1;
    p[0x2f6]=p[0x2f7]=0;
   }
   if(p[0x2f5]==1){
    const uint16_t timer=(uint16_t)(half(p+0xf84)-1u);
    sh(p+0xf84,timer);
    if(timer==0||(timer&0x8000u))memset(p+0x2f4,0,4);
   }
  }else{
   const uint32_t methods[]={0x190bf0,0x190cc8,0x190d28,0x1915b8};
   return fail(s,mode<4?methods[mode]:s->entry,f,GH_OBJSTEP_UNSUPPORTED);
  }
  s->special_phase=1;
 }
 if(p[0x2b4]!=GH_OM311_FRAGMENTS)return fail(s,0x14bfe0,f,GH_OBJSTEP_UNSUPPORTED);
 for(unsigned i=0;i<GH_OM311_FRAGMENTS;++i)
  if(p[0x620+(size_t)i*0x60+0x54]==1)return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
 return GH_OBJSTEP_OK;
}

/* Only the live original1B9CA8 caller may issue positioned CORE36.
 * This birth witness is separate from the effect's detached lifetime. */
int gh_om3be_em0b_trail_request(const gh_actor_model*m,const gh_effect_create_call*call)
{
 const gh_om_factory*factory=NULL;const gh_om_object*o=gh_om3be_em0b_registered_owner(m,&factory);
 if(!o||!call)return 0;
 const gh_om3be_state*state=(const gh_om3be_state*)o->initialization;
 const gh_om_frame_state*f=state->projectile_effect_frame;const uint8_t*p=o->view.bytes;
 return f&&f->bound&&f->runtime_bound&&!f->complete&&f->factory==factory&&f->object==o&&
   f->handle==o->handle&&f->entry==0x1b92f0&&f->phase==1&&f->special_phase==11&&
   f->runtime.init==state->common.bindings->init&&call==&f->activation_effect&&call->identity==call&&
   call->active&&!call->complete&&state->stage==9&&!p[0x2f4]&&
   isfinite(number(p+0x618))&&number(p+0x618)<=0&&word(p+0x61c)>=1&&word(p+0x61c)<=10&&
   !call->request.bank&&call->request.index==0x36&&!call->request.actor&&
   call->request.mode==-1&&call->request.selector==-1&&call->configuration_positioned==1&&
   !call->configuration_positioned_yaw&&
   !memcmp(call->configuration_positioned_position,f->projectile_impact,12);
}

#include "game_om3be_em0d25_effect.inc"

static const gh_om_frame_state *r801_impact_frame(const gh_actor_model *model,unsigned phase)
{
 const gh_om_factory *factory=NULL;
 const gh_om_object *o=gh_om3be_r801_registered_owner(model,&factory);
 if(!o||word(o->view.bytes+0x610)!=31)return NULL;
 const gh_om3be_state *s=(const gh_om3be_state *)o->initialization;
 const gh_om_frame_state *f=s->projectile_effect_frame;
 if(!f||!f->bound||!f->runtime_bound||f->complete||f->factory!=factory||f->object!=o||
    f->handle!=o->handle||f->entry!=0x1b92f0||f->phase!=1||f->special_phase!=phase||
    f->runtime.init!=s->common.bindings->init||o->view.bytes[0x2f4]||
    memcmp(f->projectile_impact,o->view.alias_f0,12))return NULL;
 return f;
}
int gh_om3be_r801_hit_effect_request(const gh_actor_model *model,const gh_effect_create_call *call)
{
 const gh_om_frame_state *f=r801_impact_frame(model,12);
 return f&&call==&f->activation_effect&&call->identity==call&&call->active&&!call->complete&&
   call->request.bank==0xc2&&call->request.index==0xe&&!call->request.actor&&
   call->request.mode==-1&&call->request.selector==-1&&call->configuration_positioned==1&&
   !call->configuration_positioned_yaw&&!memcmp(call->configuration_positioned_position,f->projectile_impact,12);
}
int gh_om3be_r801_hit_sound_request(const gh_actor_model *model,const gh_motion_sound_request *q)
{
 const gh_om_frame_state *f=r801_impact_frame(model,13);
 return f&&q==&f->break_sound&&q->model==model&&q->actor==&f->object->view&&!q->other_actor&&
    !q->part&&!q->bank&&q->program==2&&!q->argument7&&!q->argument8&&f->activation_effect.complete;
}

/* The original hit links point to the projectile. Its shooter may have
 * changed action or retired while it travelled. Use the issued object. */
enum projectile_owner {FROM_EM0B,FROM_EM50,FROM_R801,FROM_R704,FROM_EM60,FROM_EM70};
static int launched_3be_give(const gh_room_pools*p,const gh_boot_work*work,const gh_title_player_view*source,enum projectile_owner family)
{
 if(!p||!p->initialized||!work||!source||!p->objects||p->object_slots>p->object_capacity)return 0;
 for(size_t i=0;i<p->object_slots;i++){
  const gh_room_object_binding*slot=p->objects+i;
  if(slot->kind!=GH_ROOM_OBJECT_OM||!slot->owner||!slot->object)continue;
  const gh_om_object*o=slot->object;const gh_om_factory*factory=slot->owner;
  if(&o->view!=source)continue;
  gh_actor_model*model=NULL;
  if (factory->bindings.pools != p || factory->bindings.work != work || o->handle != slot->handle ||
      gh_om_factory_model_at(factory, slot->handle, &model) ||
      (family == FROM_EM70   ? gh_om3be_r301_em70_registered_owner(model, NULL)
       : family == FROM_EM60 ? gh_om3be_em60_registered_owner(model, NULL)
       : family == FROM_R704 ? gh_om3be_r704_registered_owner(model, NULL)
       : family == FROM_R801 ? gh_om3be_r801_registered_owner(model, NULL)
       : family == FROM_EM50 ? gh_om3be_r202_em50_registered_owner(model, NULL)
                             : gh_om3be_em0b_registered_owner(model, NULL)) != o)
    return 0;
  const gh_om3be_state*s=(const gh_om3be_state*)o->initialization;
  const gh_hitarea_object*give=&s->attack;
  gh_title_player_view*owner=NULL;
  return (family != FROM_EM70 || s->em70_give_issued) && (family != FROM_EM60 || s->em60_give_issued) &&
         s->stage == 9 && s->attack_created && !give->fallback && give->size >= 0x50 &&
         !gh_hitarea_object_actor(give, &owner) && owner == source &&
         (word(give->bytes + 0x44) >> 16) == (family == FROM_R704 ? 0x4du
                                              : family == FROM_R801
                                                  ? (s->r801_issued_type == 31 ? 0x37u : 0x3eu)
                                                  : 0x41u) &&
         word(give->bytes + 0x4c) ==
             (family == FROM_EM60   ? 100u
              : family == FROM_R704 ? 0u
              : family == FROM_R801 ? ((s->r801_issued_type == 33 || s->r801_issued_type == 34)   ? 200u
                                       : (s->r801_issued_type == 35 || s->r801_issued_type == 36) ? 120u
                                       : (s->r801_issued_type == 37 || s->r801_issued_type == 38) ? 80u
                                                                                                  : 100u)
              : family == FROM_EM50 ? 60u
                                    : 40u);
 }
 return 0;
}

int gh_om3be_r301_em70_give(const gh_room_pools *p, const gh_boot_work *w,
                            const gh_title_player_view *source)
{
  return w && w->room == 0x301 && launched_3be_give(p, w, source, FROM_EM70);
}

int gh_om3be_r301_em70_impact_request(const gh_actor_model *m, const gh_effect_create_call *call)
{
  const gh_om_factory *factory = NULL;
  const gh_om_object *o = gh_om3be_r301_em70_registered_owner(m, &factory);
  if (!o || !call)
    return 0;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_om_frame_state *f = s->projectile_effect_frame;
  return s->stage == 9 && s->launch_effect.complete && f && f->bound && f->runtime_bound && !f->complete &&
         f->factory == factory && f->object == o && f->handle == o->handle && f->entry == 0x1b92f0 &&
         f->phase == 1 && (f->special_phase == 20 || f->special_phase == 21) && !o->view.bytes[0x2f4] &&
         f->runtime.init == s->common.bindings->init && call == &f->activation_effect &&
         call->identity == call && call->active && !call->complete && !call->request.actor &&
         call->request.mode == -1 && call->request.selector == -1 &&
         call->request.bank == (f->special_phase == 20 || s->em70_type == 6 ? 0xc8u
                                : s->em70_type == 10                        ? 0xbcu
                                                                            : 0xaau) &&
         call->request.index == (f->special_phase == 20 || s->em70_type == 6 ? 3u
                                 : s->em70_type == 10                        ? 0x17u
                                                                             : 2u) &&
         call->configuration_positioned == 1 && !call->configuration_positioned_yaw &&
         !call->configuration_model && !call->configuration_nested_group &&
         !call->configuration_nested_scale && !call->configuration_nested_flags &&
         !call->attachment_selector &&
         !memcmp(call->configuration_positioned_position, f->projectile_impact, 12);
}

int gh_om3be_em60_give(const gh_room_pools *p, const gh_boot_work *work,const gh_title_player_view *source)
{ return launched_3be_give(p,work,source,FROM_EM60); }
int gh_om3be_em0d25_give(const gh_room_pools *p, const gh_boot_work *work,
                         const gh_title_player_view *source)
{
  if (!p || !p->initialized || !work || work->room != 0x700 || !source || !p->objects ||
      p->object_slots > p->object_capacity)
    return 0;
  for (size_t i = 0; i < p->object_slots; i++) {
    const gh_room_object_binding *b = p->objects + i;
    if (b->kind != GH_ROOM_OBJECT_OM || !b->owner || !b->object)
      continue;
    const gh_om_object *o = b->object;
    const gh_om_factory *f = b->owner;
    if (source != &o->view)
      continue;
    gh_actor_model *m = NULL;
    if (f->bindings.work != work || f->bindings.pools != p || o->handle != b->handle ||
        gh_om_factory_model_at(f, b->handle, &m) || gh_om3be_em0d25_registered_owner(m, NULL) != o)
      return 0;
    const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
    gh_title_player_view *actor = NULL;
    return s->stage == 9 && s->attack_created && !s->attack.fallback && s->attack.size >= 0x50 &&
           !gh_hitarea_object_actor(&s->attack, &actor) && actor == source &&
           half(s->attack.bytes + 0x46) == 0x41 && word(s->attack.bytes + 0x4c) == 50;
  }
  return 0;
}

int gh_om3be_em0b_give(const gh_room_pools*p,const gh_boot_work*work,const gh_title_player_view*source)
{ return launched_3be_give(p,work,source,FROM_EM0B); }
int gh_om3be_r704_give(const gh_room_pools*p,const gh_boot_work*work,const gh_title_player_view*source)
{ return launched_3be_give(p,work,source,FROM_R704); }
int gh_om3be_r801_give(const gh_room_pools*p,const gh_boot_work*work,const gh_title_player_view*source)
{ return launched_3be_give(p,work,source,FROM_R801); }
int gh_om3be_r202_em50_give(const gh_room_pools*p,const gh_boot_work*work,const gh_title_player_view*source)
{ return launched_3be_give(p,work,source,FROM_EM50); }

/* 1B93E8 integrates stored velocity and checks the swept world segment
 * before publishing the subtype's attack and contact shapes. */
int gh_om3be_r202_em50_impact_request(const gh_actor_model *model,const gh_effect_create_call *call)
{
 const gh_om_object *o=gh_om3be_r202_em50_registered_owner(model,NULL);if(!o||!call)return 0;
 const gh_om3be_state *state=(const gh_om3be_state*)o->initialization;const gh_om_frame_state *frame=state->em50_impact_frame;
 return state->stage==9&&frame&&frame->object==o&&frame->runtime_bound&&frame->phase==1&&frame->special_phase==5&&
    call->request.bank==0xa8&&call->request.index==0x10&&!call->request.actor&&call->request.mode==-1&&call->request.selector==-1&&
    call->configuration_positioned&&!call->configuration_positioned_yaw&&
    !memcmp(call->configuration_positioned_position,frame->projectile_impact,12);
}
/* 428CF0/428E70[17] ->1B968C/1BA43C: positionedBD:3.
 * The actor-hit arm rejoins flight; only the world-hit arm retires it. */
int gh_om3be_r704_impact_request(const gh_actor_model *model, const gh_effect_create_call *call)
{
  const gh_om_object *o = gh_om3be_r704_registered_owner(model, NULL);
  if (!o || !call)
    return 0;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_om_frame_state *f = s->projectile_effect_frame;
  return s->stage == 9 && s->launch_effect.complete && f && f->object == o && f->runtime_bound &&
         f->entry == 0x1b92f0 && f->phase == 1 && (f->special_phase == 14 || f->special_phase == 15) &&
         call == &f->activation_effect && call->active && call->request.bank == 0xbd &&
         call->request.index == 3 && !call->request.actor && call->request.mode == -1 &&
         call->request.selector == -1 && call->configuration_positioned &&
         !call->configuration_positioned_yaw && !call->configuration_model &&
         !call->configuration_nested_group && !call->configuration_nested_scale &&
         !call->configuration_nested_flags && !call->attachment_selector &&
         !memcmp(call->configuration_positioned_position, f->projectile_impact, 12);
}
int gh_om3be_em56_effect_request(const gh_actor_model *model, const gh_effect_create_call *call)
{
  const gh_om_factory *factory = NULL;
  const gh_om_object *o = gh_om3be_em56_registered_owner(model, &factory);
  if (!o || !call)
    return 0;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_om_frame_state *f = s->projectile_effect_frame;
  const uint8_t *p = o->view.bytes;
  if (!f || !f->bound || !f->runtime_bound || f->complete || f->factory != factory || f->object != o ||
      f->entry != 0x1b92f0 || f->handle != o->handle || f->phase != 1 || p[0x2f4] ||
      call != &f->activation_effect || call->identity != call || !call->active || call->complete ||
      call->request.bank != 0xae || call->request.actor || call->request.mode != -1 ||
      call->request.selector != -1 || call->configuration_positioned != 1 ||
      call->configuration_positioned_yaw || call->configuration_model || call->configuration_nested_group ||
      call->configuration_nested_scale || call->configuration_nested_flags || call->attachment_selector ||
      memcmp(call->configuration_positioned_position, f->projectile_impact, 12))
    return 0;
  if (f->special_phase == 17)
    return word(p+0x610)==25&&call->request.index==8;
  if (f->special_phase == 16) {
    gh_title_player_view *attack_owner = NULL;
    const gh_title_player_view *hit_actor = NULL;
    /* 1B93E8 selects428CF0 from the actual attack's last-hit actor.
     * Native publication keeps that pointer in hitarea_native, not the
     * unused PS2+34 pointer word. Authenticate the same current shape and
     * owner as the dispatch, including its serial, before AE:08. */
    return call->request.index == 8 && s->attack_created && !s->attack.fallback &&
           !gh_hitarea_object_actor(&s->attack, &attack_owner) && attack_owner == &o->view &&
           !gh_hitarea_object_last_hit_actor(&s->attack, &hit_actor) && hit_actor && o->view.alias_f0 &&
           !memcmp(o->view.alias_f0, f->projectile_impact, 12);
  }
  return word(p+0x610)==24 && f->special_phase == 11 && call->request.index == 7 && isfinite(number(p + 0x618)) &&
         number(p + 0x618) <= 0 && word(p + 0x61c) > 0 && word(p + 0x61c) <= 10;
}

/* 1B9750. The turning window and the 1BB4C8 lifetime are separate.
 * Once close, this flight stays ballistic for its remaining 30 units.
 * The original jumps over the world segment query for this kind. */
static int parent35c_distance(const void *, const void *, float *);

/*428DB0[1]=1BA100: subtype1 keeps LOCAL forward speed, accelerates
 *by .005 to .2 and tracks only outside the original squared radius16.
 *Its614 steering lifetime and624 object lifetime are independent. */
static gh_object_step_status r202_em50_type1_step(gh_om_frame_state *frame, gh_om3be_state *state,
                                                  gh_static_transform_policy policy, uint32_t *frontier)
{
  uint8_t *p = frame->object->view.bytes, *position = frame->object->view.alias_f0;
  const float rate = frame->runtime_rate, window = number(p + 0x614);
  if (!isfinite(window) || !isfinite(rate) || rate < 0 || number(p + 0x580) || number(p + 0x584))
    return fail(frame, 0x1ba100, frontier, GH_OBJSTEP_UNSUPPORTED);
  if (window <= 0) {
    memcpy(frame->projectile_impact, position, 12);
    frame->special_phase = 5;
    return GH_OBJSTEP_OK;
  }
  const gh_title_player_view *player = frame->environment.current_player;
  if (!frame->environment.player_binding_known || !player || !player->alias_f0 || !state->common.bindings ||
      !frame->runtime.canonical_rate)
    return fail(frame, 0x2db6b0, frontier, GH_OBJSTEP_UNSUPPORTED);
  float distance = 0;
  if (!parent35c_distance(position, player->alias_f0, &distance))
    return fail(frame, 0x1f7eb0, frontier, GH_OBJSTEP_UNSUPPORTED);
  const float remaining = add(window, -rate);
  float speed = add(number(p + 0x588), mul(rate, .005f)), yaw = number(p + 0x104);
  if (speed > .2f)
    speed = .2f;
  if (!isfinite(remaining) || !isfinite(speed) || !isfinite(yaw))
    return fail(frame, 0x1ba144, frontier, GH_OBJSTEP_UNSUPPORTED);
  uint32_t pc = 0;
  if (distance > 16.f) {
    float from[3], to[3], delta;
    memcpy(from, position, 12);
    memcpy(to, player->alias_f0, 12);
    const uint32_t limit_bits = 0x3da0d97cu;
    float step;
    memcpy(&step, &limit_bits, 4);
    const float limit = mul(mul(rate, step), *frame->runtime.canonical_rate);
    if (gh_player_target_angle_002da038(state->common.bindings->elf, state->common.bindings->elf_bytes,
                                        from, to, yaw, limit, &delta, &pc) ||
        gh_id_angle_reference_001f7d48(add(yaw, delta), &yaw))
      return fail(frame, pc ? pc : 0x2a7498, frontier, GH_OBJSTEP_UNSUPPORTED);
  }
  float sn, cs;
  if (gh_sdk_rotation_sincos_reference_0030a5d0(yaw, &sn, &cs, policy, &pc))
    return fail(frame, pc ? pc : 0x147988, frontier, GH_OBJSTEP_UNSUPPORTED);
  const float x = add(number(position), mul(mul(sn, speed), rate)),
              z = add(number(position + 8), mul(mul(cs, speed), rate));
  if (!isfinite(x) || !isfinite(z))
    return fail(frame, 0x1ba228, frontier, GH_OBJSTEP_UNSUPPORTED);
  memcpy(p + 0x614, &remaining, 4);
  memcpy(p + 0x588, &speed, 4);
  memcpy(p + 0x104, &yaw, 4);
  memcpy(position, &x, 4);
  memcpy(position + 8, &z, 4);
  frame->special_phase = 2;
  return GH_OBJSTEP_OK;
}
static gh_object_step_status em56_homing_step(gh_om_frame_state *frame, gh_om3be_state *state,
                                              gh_static_transform_policy policy, uint32_t *frontier)
{
  uint8_t *p = frame->object->view.bytes, *position = frame->object->view.alias_f0;
  const float rate = frame->runtime_rate, window = number(p + 0x614);
  if (!isfinite(window))
    return fail(frame, 0x1b9750, frontier, GH_OBJSTEP_UNSUPPORTED);
  if (window <= 0) {
    p[0x2f4] = 1;
    frame->special_phase = 4;
    return GH_OBJSTEP_OK;
  }
  const gh_title_player_view *player = frame->environment.current_player;
  if (!frame->environment.player_binding_known || !player || !player->alias_f0 || !state->common.bindings)
    return fail(frame, 0x2db6b0, frontier, GH_OBJSTEP_UNSUPPORTED);
  float distance;
  if (!parent35c_distance(position, player->alias_f0, &distance))
    return fail(frame, 0x1f7eb0, frontier, GH_OBJSTEP_UNSUPPORTED);
  float remaining = add(window, -rate), speed = add(number(p + 0x588), mul(rate, .005f)),
        yaw = number(p + 0x104);
  if (!isfinite(remaining) || !isfinite(speed) || number(p + 0x580) || number(p + 0x584))
    return fail(frame, 0x1b979c, frontier, GH_OBJSTEP_UNSUPPORTED);
  if (speed > .5f)
    speed = .5f;
  uint32_t pc = 0;
  if (distance > 16.f && remaining > 30.f) {
    float from[3], to[3], delta;
    memcpy(from, position, 12);
    memcpy(to, player->alias_f0, 12);
    const float limit = mul(mul(rate, 0x1.921fb6p-4f), *frame->runtime.canonical_rate);
    if (gh_player_target_angle_002da038(state->common.bindings->elf, state->common.bindings->elf_bytes,
                                        from, to, yaw, limit, &delta, &pc) ||
        gh_id_angle_reference_001f7d48(add(yaw, delta), &yaw))
      return fail(frame, pc ? pc : 0x2a7498, frontier, GH_OBJSTEP_UNSUPPORTED);
  } else if (remaining > 30.f)
    remaining = 30.f;
  float sn, cs;
  if (gh_sdk_rotation_sincos_reference_0030a5d0(yaw, &sn, &cs, policy, &pc))
    return fail(frame, pc ? pc : 0x147988, frontier, GH_OBJSTEP_UNSUPPORTED);
  const float x = add(number(position), mul(mul(sn, speed), rate));
  const float z = add(number(position + 8), mul(mul(cs, speed), rate));
  if (!isfinite(x) || !isfinite(z))
    return fail(frame, 0x1b98d0, frontier, GH_OBJSTEP_UNSUPPORTED);
  memcpy(p + 0x614, &remaining, 4);
  memcpy(p + 0x588, &speed, 4);
  memcpy(p + 0x104, &yaw, 4);
  memcpy(position, &x, 4);
  memcpy(position + 8, &z, 4);
  frame->special_phase = 3;
  return GH_OBJSTEP_OK;
}

int gh_om3be_em60_impact_request(const gh_actor_model *model, const gh_effect_create_call *call)
{
  const gh_om_object *o = gh_om3be_em60_registered_owner(model, NULL);
  if (!o || !call)
    return 0;
  const gh_om3be_state *state = (const gh_om3be_state *)o->initialization;
  const gh_om_frame_state *frame = state->projectile_effect_frame;
  if (!frame || frame->object != o || !frame->runtime_bound ||
      (frame->special_phase != 18 && frame->special_phase != 19) || call != &frame->activation_effect ||
      call->identity != call || !call->active || call->complete)
    return 0;
  return call->request.bank == (frame->special_phase == 18 ? 0xb8u : 0xc8u) &&
         call->request.index == (frame->special_phase == 18 ? 5u : 3u) && !call->request.actor &&
         call->request.mode == -1 && call->request.selector == -1 && call->configuration_positioned &&
         !memcmp(call->configuration_positioned_position, frame->projectile_impact, 12) &&
         (!call->configuration_model || call->configuration_model == model) &&
         !call->configuration_nested_scale && !call->configuration_nested_flags &&
         !call->configuration_nested_group && !call->configuration_scale_explicit &&
         !call->configuration_sequence_part_plus_one && !call->attachment_selector;
}

static gh_object_step_status projectile_move_001b93e8(gh_om_frame_state *frame,
 const gh_boot_work *work,gh_static_transform_policy policy,uint32_t *frontier)
{
 gh_om3be_state *state=(gh_om3be_state *)frame->object->initialization;
 uint8_t *p=frame->object->view.bytes,*position=frame->object->view.alias_f0;
 const uint32_t kind=word(p+0x610);
 const int roulette=kind==0x2c&&(work->room==0x100||work->room==0x103||work->room==0x104||work->room==0x200)&&state->shooter;
 /* The shooter can retire while the projectile is in flight. Check the
  * completed 58:40 launch on this object without dereferencing the shooter. */
 const gh_effect_create_call *launch=&state->launch_effect;
 const int devil=kind==3&&state->shooter&&state->common.object==frame->object&&
    launch->complete&&launch->request.actor==&frame->object->view&&
    launch->request.bank==0x58&&launch->request.index==0x40;
 const int em50=kind<=1&&gh_om3be_r202_em50_registered_owner(&state->common.model,NULL)==frame->object;
 const int em03=state->shooter&&((kind==0&&work->room==0x104)||em50);
 const int em50_type1=em50&&kind==1;
 const int em0b=kind==4&&gh_om3be_em0b_registered_owner(&state->common.model,NULL)==frame->object;
 const int r801 = (kind == 31 || kind == 33 || kind == 34 || kind == 35 || kind == 36 || kind == 37 || kind == 38 ||
                   kind == 39 || kind == 40) &&
                  gh_om3be_r801_registered_owner(&state->common.model, NULL) == frame->object;
 const int spread=r801&&kind==31,slam=r801&&kind==36,clap=r801&&kind==37,punch=r801&&kind==38;
 const int beam=r801&&(kind==33||kind==34);
 const int thrust=r801&&kind==35;
 const int r704=kind==17&&gh_om3be_r704_registered_owner(&state->common.model,NULL)==frame->object;
 const int em0d25=kind==0x13&&gh_om3be_em0d25_registered_owner(&state->common.model,NULL)==frame->object;
 const int em56=(kind==24||kind==25||kind==26)&&gh_om3be_em56_registered_owner(&state->common.model,NULL)==frame->object;
 const int em60=kind==2&&gh_om3be_em60_registered_owner(&state->common.model,NULL)==frame->object;
 const int em70=kind>=6&&kind<=10&&gh_om3be_r301_em70_registered_owner(&state->common.model,NULL)==frame->object;
 const int homing=em56&&kind==26,bolt=em56&&kind==25;
 const int uses_contact=devil||em03||em0b||r801||r704||em0d25||em56||em60||em70;
 if(!frame->runtime_bound||(!roulette&&!uses_contact)||!position||state->stage!=9||
    policy!=GH_STATIC_BINARY32_REFERENCE)
  return fail(frame,0x1b92f0,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(p[0x2f4]>1)return fail(frame,0x1b92f0,frontier,GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc=0;
 if(frame->special_phase==0){
  const gh_hitarea_object *const areas[]={&state->attack,&state->contact};
  const uint8_t present[]={state->attack_created,state->contact_created};
  for(unsigned i=0;i<2;i++){
   if(!present[i])continue;
   if(gh_hitarea_object_set_active_001fd668(areas[i],0,&pc))
    return fail(frame,pc?pc:0x1fd668,frontier,GH_OBJSTEP_UNSUPPORTED);
  }
  const float rate=mul(number(frame->runtime.init->enemies+0x548),*frame->runtime.canonical_rate);
  if(!isfinite(rate)||rate<0)return fail(frame,0x292f50,frontier,GH_OBJSTEP_UNSUPPORTED);
  frame->runtime_rate=rate;
  memcpy(p+0x5a8,&rate,4);
  p[0x531]=2;
  frame->special_phase=1;
 }
 if(frame->special_phase==1&&p[0x2f4]==1){
  p[0x531]=0xff;
  if(!frame->runtime.release_effect)return fail(frame,0x306200,frontier,GH_OBJSTEP_UNSUPPORTED);
  if(frame->runtime.release_effect(frame->runtime.context,&frame->object->view,0,2,&pc))
   return fail(frame,pc?pc:0x306200,frontier,GH_OBJSTEP_UNSUPPORTED);
  frame->special_phase=6;
 }
 if(frame->special_phase==6){
  gh_object_step_status status=remove_object(frame,frontier);
  if(status)return status;
  frame->special_phase=7;
 }
 if(frame->special_phase==1&&uses_contact&&(!r801||spread)&&!em0b&&state->attack_created){
  const gh_title_player_view *hit_actor=NULL;
  if(!state->attack.fallback&&gh_hitarea_object_last_hit_actor(&state->attack,&hit_actor))
   return fail(frame,0x1fcf20,frontier,GH_OBJSTEP_UNSUPPORTED);
  if(!hit_actor&&word(state->attack.bytes+0x34))
   return fail(frame,0x1fcf20,frontier,GH_OBJSTEP_UNSUPPORTED);
  if(hit_actor){
   memcpy(frame->projectile_impact,position,12);
   if(spread||r704||em56||em60||em70){
    frame->activation_effect=(gh_effect_create_call){0};
    frame->special_phase=em70?20:em60?18:em56?16:r704?14:12;
   }else frame->special_phase=5;
  }
 }
/* 428CF0[24] -> 1B9624 creates AE:08 at the pre-integration
  * position. Type 24 retains its trail count. Types 25 and 26
  * emit the same impact and retire. Type 25 also does so on a wall. */
em56_impact:
  if (frame->special_phase == 16 || frame->special_phase == 17) {
    if (!em56 || (state->projectile_effect_frame && state->projectile_effect_frame != frame))
      return fail(frame, 0x1b9624, frontier, GH_OBJSTEP_ARGUMENT);
    gh_effect_create_call *call = &frame->activation_effect;
    if (!call->active) {
      const gh_effect_create_request request = {.bank = 0xae, .index = 8, .mode = -1, .selector = -1};
      if (gh_effect_create_begin(call, &request))
        return fail(frame, 0x306838, frontier, GH_OBJSTEP_ARGUMENT);
      memcpy(call->configuration_positioned_position, frame->projectile_impact, 12);
      call->configuration_positioned = 1;
    }
    state->projectile_effect_frame = frame;
    if (!gh_om3be_em56_effect_request(&state->common.model, call) || !frame->runtime.create_effect)
      return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
    const gh_object_step_status status =
        frame->runtime.create_effect(frame->runtime.context, call, &state->common.model, &pc);
    if (status || !call->complete)
      return fail(frame, pc ? pc : 0x306838, frontier, status ? status : GH_OBJSTEP_CALLEE);
    state->projectile_effect_frame = NULL;
    if (homing || bolt) {
      p[0x2f4] = 1;
      frame->special_phase = 4;
    } else
      frame->special_phase = 1;
  }
  if (frame->special_phase == 14 || frame->special_phase == 15) {
    const unsigned resume = frame->special_phase == 14 ? 1u : 4u;
    if (!r704 || (state->projectile_effect_frame && state->projectile_effect_frame != frame))
      return fail(frame, 0x1b968c, frontier, GH_OBJSTEP_ARGUMENT);
    state->projectile_effect_frame = frame;
    gh_effect_create_call *call = &frame->activation_effect;
    if (!call->active) {
      const gh_effect_create_request request = {.bank = 0xbd, .index = 3, .mode = -1, .selector = -1};
      if (gh_effect_create_begin(call, &request))
        return fail(frame, 0x306838, frontier, GH_OBJSTEP_ARGUMENT);
      memcpy(call->configuration_positioned_position, frame->projectile_impact, 12);
      call->configuration_positioned = 1;
    }
    if (!gh_om3be_r704_impact_request(&state->common.model, call) || !frame->runtime.create_effect)
      return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
    const gh_object_step_status result =
        frame->runtime.create_effect(frame->runtime.context, call, &state->common.model, &pc);
    if (result || !call->complete)
      return fail(frame, pc ? pc : 0x306838, frontier, result ? result : GH_OBJSTEP_CALLEE);
    state->projectile_effect_frame = NULL;
    if (resume == 4)
      p[0x2f4] = 1;
    frame->special_phase = (uint8_t)resume;
  }
  /* 1B963C issues positioned C2:E followed by CORE02 at the same actor.
  * 1B9684 rejoins the normal movement path without retiring the shot. */
  if (frame->special_phase == 12 || frame->special_phase == 13) {
    if (!spread || (state->projectile_effect_frame && state->projectile_effect_frame != frame))
      return fail(frame, 0x1b963c, frontier, GH_OBJSTEP_ARGUMENT);
    state->projectile_effect_frame = frame;
    if (frame->special_phase == 12) {
      gh_effect_create_call *call = &frame->activation_effect;
      if (!call->active) {
        const gh_effect_create_request request = {.bank = 0xc2, .index = 0xe, .mode = -1, .selector = -1};
        if (gh_effect_create_begin(call, &request))
          return fail(frame, 0x306838, frontier, GH_OBJSTEP_ARGUMENT);
        memcpy(call->configuration_positioned_position, frame->projectile_impact, 12);
        call->configuration_positioned = 1;
      }
      if (!frame->runtime.create_effect)
        return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
      const gh_object_step_status result =
          frame->runtime.create_effect(frame->runtime.context, call, &state->common.model, &pc);
      if (result || !call->complete)
        return fail(frame, pc ? pc : 0x306838, frontier, result ? result : GH_OBJSTEP_CALLEE);
      frame->break_sound = (gh_motion_sound_request){
          .model = &state->common.model, .actor = &frame->object->view, .bank = 0, .program = 2};
      frame->special_phase = 13;
    }
    if (!frame->runtime.break_sound)
      return fail(frame, 0x2cba48, frontier, GH_OBJSTEP_UNSUPPORTED);
    uint32_t handle = 0;
    gh_actor_motion_status status =
        frame->runtime.break_sound(frame->runtime.context, &frame->break_sound, &handle, &pc);
    if (status)
      return fail(frame, pc ? pc : 0x2cba48, frontier, GH_OBJSTEP_UNSUPPORTED);
    state->projectile_effect_frame = NULL;
    frame->special_phase = 1;
  }
  /* 1BA274 skips integration for 36, 39 and 40. 1B9704 integrates 31.
  * Both paths bypass the world segment query at 1BA278. */
  if (frame->special_phase == 1 && r801 && !spread)
    frame->special_phase = 3;
  if (frame->special_phase == 1 && em50_type1) {
    const gh_object_step_status status = r202_em50_type1_step(frame, state, policy, frontier);
    if (status)
      return status;
  }
  if (frame->special_phase == 1 && homing) {
    gh_object_step_status status = em56_homing_step(frame, state, policy, frontier);
    if (status)
      return status;
  }
  if (frame->special_phase == 1) {
    /*428DB0[17] ->1B9FFC: apply authored gravity before scaled integration. */
    if (r704) {
      const float velocity = add(number(p + 0x584), -mul(number(p + 0x628), frame->runtime_rate));
      if (!isfinite(velocity))
        return fail(frame, 0x1ba014, frontier, GH_OBJSTEP_UNSUPPORTED);
      memcpy(p + 0x584, &velocity, 4);
    }
    float next[3];
    for (unsigned i = 0; i < 3; i++) {
      const float velocity = number(p + 0x580 + 4 * i);
      next[i] = add(number(position + 4 * i), roulette ? velocity : mul(velocity, frame->runtime_rate));
      if (!isfinite(next[i]))
        return fail(frame, 0x1ba018, frontier, GH_OBJSTEP_UNSUPPORTED);
    }
    memcpy(position, next, 12);
    frame->special_phase = spread ? 3 : roulette ? 8 : (em0b || (em56 && kind == 24)) ? 9 : 2;
  }
  /* 1B9CA8 and 1B9E18 integrate at the actor rate, then sample the
  * floor for CORE:36 or AE:07 every three rate units. */
  if (frame->special_phase == 9) {
    const float countdown = add(number(p + 0x618), -frame->runtime_rate);
    if (!isfinite(countdown))
      return fail(frame, 0x1b9cf4, frontier, GH_OBJSTEP_UNSUPPORTED);
    memcpy(p + 0x618, &countdown, 4);
    frame->special_phase = countdown <= 0 && word(p + 0x61c) ? 10 : 2;
    if (countdown <= 0 && !word(p + 0x61c))
      p[0x2f4] = 1;
  }
  if (frame->special_phase == 10) {
    if (!frame->runtime.scene_tables)
      return fail(frame, 0x2ddd18, frontier, GH_OBJSTEP_UNSUPPORTED);
    float ground[4];
    gh_scene_ray_request floor = {.mask = 2, .hit_position = ground, .segmented = 1};
    memcpy(floor.from, position, 12);
    memcpy(floor.to, position, 12);
    floor.from[1] = add(floor.from[1], .5f);
    floor.to[1] = add(floor.to[1], -20.0f);
    floor.from[3] = floor.to[3] = 1;
    int hit = 0;
    if (gh_scene_ray_query_00131e10(frame->runtime.scene_tables, &floor, &hit, &pc))
      return fail(frame, pc ? pc : 0x2ddd18, frontier, GH_OBJSTEP_UNSUPPORTED);
    memcpy(frame->projectile_impact, position, 12);
    if (hit)
      memcpy(frame->projectile_impact + 1, ground + 1, 4);
    frame->activation_effect = (gh_effect_create_call){0};
    frame->special_phase = 11;
  }
  if (frame->special_phase == 11) {
    if (!frame->runtime.create_effect)
      return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
    gh_effect_create_call *call = &frame->activation_effect;
    if (!call->active) {
      const gh_effect_create_request request = {
          .bank = em56 ? 0xae : 0, .index = em56 ? 7 : 0x36, .mode = -1, .selector = -1};
      if (gh_effect_create_begin(call, &request))
        return fail(frame, 0x306838, frontier, GH_OBJSTEP_ARGUMENT);
      memcpy(call->configuration_positioned_position, frame->projectile_impact, 12);
      call->configuration_positioned = 1;
    }
    if (state->projectile_effect_frame && state->projectile_effect_frame != frame)
      return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
    state->projectile_effect_frame = frame;
    gh_object_step_status status =
        frame->runtime.create_effect(frame->runtime.context, call, &state->common.model, &pc);
    if (status || !call->complete)
      return fail(frame, pc ? pc : 0x306838, frontier, status ? status : GH_OBJSTEP_CALLEE);
    state->projectile_effect_frame = NULL;
    put(p + 0x61c, word(p + 0x61c) - 1);
    put(p + 0x618, 0x40400000);
    frame->special_phase = 2;
  }
  if (frame->special_phase == 8) {
    const float countdown = add(number(p + 0x618), -1.0f);
    if (countdown <= 0) {
      const uint32_t count = word(p + 0x61c);
      if (count) {
        if (!frame->runtime.scene_tables)
          return fail(frame, 0x2ddd18, frontier, GH_OBJSTEP_UNSUPPORTED);
        float ground[4];
        gh_scene_ray_request floor = {.mask = 2, .hit_position = ground};
        memcpy(floor.from, position, 12);
        memcpy(floor.to, position, 12);
        floor.from[1] = add(floor.from[1], .5f);
        floor.to[1] = add(floor.to[1], -20.0f);
        floor.from[3] = floor.to[3] = 1;
        int hit = 0;
        if (gh_scene_ray_query_00131e10(frame->runtime.scene_tables, &floor, &hit, &pc))
          return fail(frame, pc ? pc : 0x131e10, frontier, GH_OBJSTEP_UNSUPPORTED);
        put(p + 0x61c, count - 1);
        put(p + 0x618, 0x40400000);
        frame->special_phase = 2;
      } else
        p[0x2f4] = 1;
    }
    if (frame->special_phase == 8)
      memcpy(p + 0x618, &countdown, 4);
    frame->special_phase = 2;
  }
  if (frame->special_phase == 2) {
    if (!frame->runtime.scene_tables)
      return fail(frame, 0x131e10, frontier, GH_OBJSTEP_UNSUPPORTED);
    float impact[4];
    gh_scene_ray_request ray = {.mask = 1, .flags = 0x13c, .hit_position = impact};
    memcpy(ray.from, p + 0x490, 12);
    memcpy(ray.to, position, 12);
    ray.from[3] = ray.to[3] = 1;
    int hit = 0;
    if (gh_scene_ray_query_00131e10(frame->runtime.scene_tables, &ray, &hit, &pc))
      return fail(frame, pc ? pc : 0x131e10, frontier, GH_OBJSTEP_UNSUPPORTED);
    if (hit && bolt) {
      memcpy(frame->projectile_impact, impact, 12);
      frame->activation_effect = (gh_effect_create_call){0};
      frame->special_phase = 17;
      goto em56_impact;
    } else if (hit && (roulette || em0b || em56)) {
      p[0x2f4] = 1;
      frame->special_phase = 4;
    } else if (hit) {
      memcpy(frame->projectile_impact, impact, 12);
      if (r704 || em60 || em70) {
        frame->activation_effect = (gh_effect_create_call){0};
        frame->special_phase = em70 ? 21 : em60 ? 19 : 15;
      } else frame->special_phase=5;
    } else
      frame->special_phase = 3;
  }
  /* Native types6..A all use428DB0 -> linear1B96F8. Actor contact
   * uses1B95BC/C8:3; world6 usesC8:3,7..9 AA:2,A BC:17. All retire only
   * after their original positioned effect has completed. */
  if (frame->special_phase == 20 || frame->special_phase == 21) {
    if (!em70 || (state->projectile_effect_frame && state->projectile_effect_frame != frame))
      return fail(frame, 0x306838, frontier, GH_OBJSTEP_ARGUMENT);
    state->projectile_effect_frame = frame;
    gh_effect_create_call *call = &frame->activation_effect;
    if (!call->active) {
      const gh_effect_create_request request = {.bank = frame->special_phase == 20 || kind == 6 ? 0xc8
                                                        : kind == 10                            ? 0xbc
                                                                                                : 0xaa,
                                                .index = frame->special_phase == 20 || kind == 6 ? 3
                                                         : kind == 10                            ? 0x17
                                                                                                 : 2,
                                                .mode = -1,
                                                .selector = -1};
      if (gh_effect_create_begin(call, &request))
        return fail(frame, 0x306838, frontier, GH_OBJSTEP_ARGUMENT);
      memcpy(call->configuration_positioned_position, frame->projectile_impact, 12);
      call->configuration_positioned = 1;
    }
    if (!gh_om3be_r301_em70_impact_request(&state->common.model, call) || !frame->runtime.create_effect)
      return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
    const gh_object_step_status result =
        frame->runtime.create_effect(frame->runtime.context, call, &state->common.model, &pc);
    if (result || !call->complete)
      return fail(frame, pc ? pc : 0x306838, frontier, result ? result : GH_OBJSTEP_CALLEE);
    state->projectile_effect_frame = NULL;
    p[0x2f4] = 1;
    frame->special_phase = 4;
  }
  /* 428CF0[2] B8:05 on actor contact; 428E80[2] C8:03 on scene hit.
  * Both original SetEffectPos calls use the cached pre-integration/ray point. */
  if (frame->special_phase == 18 || frame->special_phase == 19) {
    if (!em60 || (state->projectile_effect_frame && state->projectile_effect_frame != frame))
      return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
    state->projectile_effect_frame = frame;
    gh_effect_create_call *call = &frame->activation_effect;
    if (!call->active) {
      const gh_effect_create_request request = {.bank = frame->special_phase == 18 ? 0xb8 : 0xc8,
                                                .index = frame->special_phase == 18 ? 5 : 3,
                                                .mode = -1,
                                                .selector = -1};
      if (gh_effect_create_begin(call, &request))
        return fail(frame, 0x306838, frontier, GH_OBJSTEP_ARGUMENT);
      memcpy(call->configuration_positioned_position, frame->projectile_impact, 12);
      call->configuration_positioned = 1;
    }
    if (!gh_om3be_em60_impact_request(&state->common.model, call) || !frame->runtime.create_effect)
      return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
    const gh_object_step_status result =
        frame->runtime.create_effect(frame->runtime.context, call, &state->common.model, &pc);
    if (result || !call->complete)
      return fail(frame, pc ? pc : 0x306838, frontier, result ? result : GH_OBJSTEP_CALLEE);
    state->projectile_effect_frame = NULL;
    p[0x2f4] = 1;
    frame->special_phase = 4;
  }
 if (frame->special_phase == 15) {
   /* Resume the original retryable positioned impact before retirement. */
   state->projectile_effect_frame = frame;
   gh_effect_create_call *call = &frame->activation_effect;
   if (!call->active) {
     const gh_effect_create_request request = {.bank = 0xbd, .index = 3, .mode = -1, .selector = -1};
     if (gh_effect_create_begin(call, &request))
       return fail(frame, 0x306838, frontier, GH_OBJSTEP_ARGUMENT);
     memcpy(call->configuration_positioned_position, frame->projectile_impact, 12);
     call->configuration_positioned = 1;
   }
   if (!gh_om3be_r704_impact_request(&state->common.model, call) || !frame->runtime.create_effect)
     return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
   const gh_object_step_status result =
       frame->runtime.create_effect(frame->runtime.context, call, &state->common.model, &pc);
   if (result || !call->complete)
     return fail(frame, pc ? pc : 0x306838, frontier, result ? result : GH_OBJSTEP_CALLEE);
   state->projectile_effect_frame = NULL;
   p[0x2f4] = 1;
   frame->special_phase = 4;
 }
 if(frame->special_phase==5){
  if(em50){if(state->em50_impact_frame&&state->em50_impact_frame!=frame)return fail(frame,0x306838,frontier,GH_OBJSTEP_UNSUPPORTED);state->em50_impact_frame=frame;}
  if (em0d25) {
    if (state->projectile_effect_frame && state->projectile_effect_frame != frame)
      return fail(frame, 0x306838, frontier, GH_OBJSTEP_UNSUPPORTED);
    state->projectile_effect_frame = frame;
  }
  if(!frame->runtime.break_effect)return fail(frame,0x306838,frontier,GH_OBJSTEP_UNSUPPORTED);
  gh_object_step_status status=frame->runtime.break_effect(frame->runtime.context,&state->common.model,
       frame->projectile_impact,0,&pc);
  if(status)return fail(frame,pc?pc:0x306838,frontier,status);
  if(em50)state->em50_impact_frame=NULL;
  if(em0d25)state->projectile_effect_frame=NULL;
  p[0x2f4]=1;
  frame->special_phase=4;
 }
 if(frame->special_phase==3){
  if(state->attack_created){
   if(gh_hitarea_object_set_active_001fd668(&state->attack,1,&pc))
    return fail(frame,pc?pc:0x1fd668,frontier,GH_OBJSTEP_UNSUPPORTED);
   if(gh_hitarea_object_set_mode_001fd988(&state->attack,uses_contact,&pc))
    return fail(frame,pc?pc:0x1fd988,frontier,GH_OBJSTEP_UNSUPPORTED);
   if(number(p+0x100)||number(p+0x108))return fail(frame,0x1fd338,frontier,GH_OBJSTEP_UNSUPPORTED);
   put(state->attack.bytes + 0x4c, em60               ? 100
                                   : em0d25           ? 50
                                   : r704             ? 0
                                   : homing           ? 120
                                   : beam             ? 200
                                   : (slam || thrust) ? 120
                                   : (clap || punch)  ? 80
                                   : r801             ? 100
                                   : roulette         ? 80
                                   : (em03 || em56)   ? 60
                                   : (em0b || em70)   ? 40
                                                      : 30);
   sh(state->attack.bytes+0x46,r704?0x4d:spread?0x37:r801?0x3e:roulette?0x27:0x41);
   if(uses_contact&&!r704&&(!r801||spread)&&state->contact_created&&gh_hitarea_object_set_active_001fd668(&state->contact,1,&pc))
    return fail(frame,pc?pc:0x1fd668,frontier,GH_OBJSTEP_UNSUPPORTED);
   if(!em0d25&&!state->attack.fallback&&state->attack_index>=0){
    const uint8_t *node;
    gh_collision_pair_shape shape;
    if(gh_hitarea_node_at(&state->attack,0,&node,&shape))
     return fail(frame,0x1fd888,frontier,GH_OBJSTEP_UNSUPPORTED);
    const float offset[3] = {homing?-.3f:slam    ? 4.0f
                             : punch ? 1.0f
                                     : 0,
                             punch      ? 1.0f
                             : r704     ? -.5f
                             : em60 ? -3.0f : bolt ? -.3f : (spread||em56) ? -1.0f
                             : r801     ? 0
                             : roulette ? -1.5f
                             : em03     ? -1.0f
                             : (em0b||em0d25) ? -.5f
                                        : -.3f,
                             0};
    const float size[3] = {em60       ? 2.0f : r704       ? 1.0f
                           : slam     ? 6.0f
                           : clap     ? 3.0f
                           : punch    ? 4.0f
                           : homing?2.1f:bolt?5.f:(spread||em56) ? .5f
                           : thrust   ? 5.0f
                           : beam     ? 7.0f
                           : r801     ? 8.0f
                           : roulette ? .7f
                           : em03     ? 1.0f
                           : em0b     ? .5f
                                      : .3f,
                           em60       ? 6.0f : r704       ? .5f
                           : homing?2.f:bolt?.6f:(spread||em56) ? 3.0f
                           : r801     ? 2.0f
                           : roulette ? 3.0f
                           : em03     ? 2.0f
                           : em0b     ? 1.0f
                                      : .6f,
                           em60       ? 1.0f : r704       ? 1.0f
                           : slam     ? 8.0f
                           : clap     ? 3.0f
                           : punch    ? 4.0f
                           : homing?.5f:(spread||em56) ? 1.0f
                           : thrust   ? 5.0f
                           : beam     ? (kind==33?25.0f:55.0f)
                           : r801     ? 10.0f
                           : roulette ? 2.0f
                           : em03     ? 1.0f
                           : em0b     ? .5f
                                      : .3f};
    if(gh_collision_pair_shape_offset_002bb258(&shape,offset,&pc))
     return fail(frame,pc?pc:0x1fd888,frontier,GH_OBJSTEP_UNSUPPORTED);
    if(gh_collision_pair_box_size_002baaa8(&shape,size,&pc))
     return fail(frame,pc?pc:0x1fd820,frontier,GH_OBJSTEP_UNSUPPORTED);
   }
   /*1BB2F0 does not call1FD338: keep the type35 launch's zero
    * hit direction rather than synthesizing a yaw vector. */
   if(!thrust){
   float yaw=number(p+0x104),sine,cosine;
   if(roulette){
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&frame->runtime.init->random,&draw))
     return fail(frame,0x31cfe0,frontier,GH_OBJSTEP_UNSUPPORTED);
    const float spread=(draw&1u)?0.17453292f:-0.17453292f;
    if(gh_id_angle_reference_001f7d48(add(yaw,spread),&yaw))
     return fail(frame,0x1f7d48,frontier,GH_OBJSTEP_UNSUPPORTED);
   }
   if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,policy,&pc))
    return fail(frame,pc?pc:0x1fd338,frontier,GH_OBJSTEP_UNSUPPORTED);
   const float direction[3]={sine,0,cosine};
   memcpy(state->attack.bytes+0x10,direction,12);
   }
  }
  if(em60)state->em60_give_issued=1;
   if(em70)state->em70_give_issued=1;
  const float life=add(number(p+0x624),-frame->runtime_rate);
  if(!isfinite(life))return fail(frame,0x1bb4c8,frontier,GH_OBJSTEP_UNSUPPORTED);
  memcpy(p+0x624,&life,4);
  if(life<=0)p[0x2f4]=1;
  frame->special_phase=4;
 }
 return GH_OBJSTEP_OK;
}

static gh_object_step_status mount_descend_001a7a28(gh_om_frame_state *s,uint32_t *frontier)
{
 gh_title_player_view *actor=&s->object->view;
 uint8_t *p=actor->bytes;
 if(!actor->alias_f0)return fail(s,0x1a7a28,frontier,GH_OBJSTEP_ARGUMENT);
 if(p[0x2f6]>1)return fail(s,0x1a7a28,frontier,GH_OBJSTEP_UNSUPPORTED);
 float position[4];
 memcpy(position,actor->alias_f0,sizeof(position));
 if(p[0x2f6]==0){
  float floor=add(position[1],-50.0f);
  if(number(p+0x620)==0.0f){
   if(!s->runtime.scene_tables)return fail(s,0x131e10,frontier,GH_OBJSTEP_UNSUPPORTED);
   float surface[4]={0,0,0,1};
   gh_scene_ray_request ray={.mask=7,.hit_position=surface,.segmented=1};
   memcpy(ray.from,position,sizeof(position));
   memcpy(ray.to,position,sizeof(position));
   ray.to[1]=floor;
   int hit=0;
   uint32_t pc=0;
   if(gh_scene_ray_query_00131e10(s->runtime.scene_tables,&ray,&hit,&pc))
    return fail(s,pc?pc:0x131e10,frontier,GH_OBJSTEP_UNSUPPORTED);
   if(hit)floor=surface[1];
   const float destination=add(floor,2.0f);
   memcpy(p+0x61c,&floor,4);
   memcpy(p+0x620,&destination,4);
  }
  memcpy(p+0x624,position+1,4);
  put(p+0x5a0,word(p+0x5a0)&~1u);
  p[0x2f6]=1;
  p[0x2f7]=0;
 }
 position[1]=add(position[1],-0.5f);
 memcpy(actor->alias_f0+4,position+1,4);
 if(position[1]<=number(p+0x620)){
  p[0x2f6]=2;
  p[0x2f7]=0;
 }
 return GH_OBJSTEP_OK;
}

static gh_object_step_status mount_turn_lids(gh_om_frame_state *s,uint32_t *frontier)
{
 uint8_t *actor=s->object->view.bytes;
 const uint8_t phase=actor[0x613];
 if(!phase||phase>3||actor[0x2b4]<5)return GH_OBJSTEP_OK;
 const gh_om_init_state *init=common(s);
 const gh_actor_part *parts[4];
 static const size_t axis[]={0x100,0x108,0x100,0x108};
 for(size_t i=0;i<4;++i){
  if(gh_actor_model_part_at(&init->model,(unsigned)i+1u,parts+i)||!parts[i]->bytes)
   return fail(s,0x14bfe0,frontier,GH_OBJSTEP_UNSUPPORTED);
 }
 if(phase==2){
  const uint16_t remaining=(uint16_t)(half(actor+0x618)-1u);
  sh(actor+0x618,remaining);
  if((int16_t)remaining<=0)++actor[0x613];
  return GH_OBJSTEP_OK;
 }
 if(!s->runtime.init||!s->runtime.canonical_rate)return fail(s,0x292f50,frontier,GH_OBJSTEP_UNSUPPORTED);
 const float rate=mul(number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate);
 if(!isfinite(rate))return fail(s,0x292f50,frontier,GH_OBJSTEP_UNSUPPORTED);
 const float amount=mul(rate,phase==1?0.17453292f:-0.08726646f);
 float angles[4];
 for(size_t i=0;i<4;++i){
  angles[i]=add(number(parts[i]->bytes+axis[i]),i<2?amount:-amount);
  if(!isfinite(angles[i]))return fail(s,0x1a7cb0,frontier,GH_OBJSTEP_UNSUPPORTED);
 }
 if(phase==1&&angles[0]>=2.9670596f){
  for(size_t i=0;i<4;++i)angles[i]=i<2?2.9670596f:-2.9670596f;
  sh(actor+0x618,60);
  ++actor[0x613];
 }else if(phase==3&&angles[0]<=0.0f){
  memset(angles,0,sizeof(angles));
  actor[0x613]=0;
 }
 for(size_t i=0;i<4;++i)memcpy(parts[i]->bytes+axis[i],angles+i,sizeof(angles[i]));
 return GH_OBJSTEP_OK;
}

static gh_object_step_status mount_visit_001a7a28(gh_om_frame_state *s,uint32_t *frontier)
{
 uint8_t *actor=s->object->view.bytes;
 switch(actor[0x2f6]){
 case 0:case 1:{
  const gh_object_step_status status=mount_descend_001a7a28(s,frontier);
  if(status)return status;
  break;
 }
 case 2:{
  if(!s->runtime.mount_release)return fail(s,0x1a7f58,frontier,GH_OBJSTEP_UNSUPPORTED);
  uint32_t pc=0;
  const gh_object_step_status status=s->runtime.mount_release(s->runtime.context,s->object,&s->special_phase,&pc);
  if(status)return fail(s,pc?pc:0x1a7f58,frontier,status);
  actor[0x2f6]=3;
  actor[0x2f7]=0;
  sh(actor+0x616,(uint16_t)half(actor+0x628));
  ++actor[0x613];
  break;
 }
 case 3:{
  const uint16_t time=(uint16_t)half(actor+0x616);
  if((int16_t)time<1||actor[0x614]==1){
   actor[0x614]=0;
   actor[0x2f6]=4;
   actor[0x2f7]=0;
  }
  sh(actor+0x616,(uint16_t)(time-1u));
  break;
 }
 case 4:{
  uint8_t *position=s->object->view.alias_f0;
  if(!position)return fail(s,0x1a7a28,frontier,GH_OBJSTEP_ARGUMENT);
  const float height=add(number(position+4),0.1f);
  memcpy(position+4,&height,sizeof(height));
  if(height>=number(actor+0x624)){
   actor[0x2f5]=0;
   actor[0x2f6]=0;
   actor[0x2f7]=0;
   put(actor+0x5a0,word(actor+0x5a0)|1u);
  }
  break;
 }
 default:return fail(s,0x1a7a28,frontier,GH_OBJSTEP_UNSUPPORTED);
 }
 return mount_turn_lids(s,frontier);
}

static gh_object_step_status catapult_launch_001b8b68(gh_om_frame_state *s,
 gh_static_transform_policy policy,uint32_t *frontier)
{
 const gh_title_player_view *player=s->environment.current_player;
 gh_om_init_state *init=common(s);
 uint8_t *actor=s->object->view.bytes;
 if(policy!=GH_STATIC_BINARY32_REFERENCE||!s->runtime.init||!s->runtime.break_sound||
    !s->environment_bound||!player||!player->alias_f0||!player->bytes||player->size<0x108||
    !s->object->view.alias_f0||s->runtime.init->random.index>624)
  return fail(s,0x1b8b68,frontier,GH_OBJSTEP_ARGUMENT);
 uint32_t pc=0;
 if(!s->special_phase){
  s->break_sound=(gh_motion_sound_request){.model=&init->model,.actor=&s->object->view,.bank=2,.program=0x1a};
  uint32_t handle;
  const gh_actor_motion_status e=s->runtime.break_sound(s->runtime.context,&s->break_sound,&handle,&pc);
  if(e)return fail(s,pc?pc:0x2cba48,frontier,
      e==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
  put(actor+0x62c,handle);
  s->special_phase=1;
 }
 if(s->special_phase==1){
  float from[3],target[3],sine,cosine;
  memcpy(from,s->object->view.alias_f0,sizeof(from));
  memcpy(target,player->alias_f0,sizeof(target));
  if(gh_sdk_rotation_sincos_reference_0030a5d0(number(player->bytes+0x104),
      &sine,&cosine,policy,&pc))return fail(s,pc?pc:0x150888,frontier,GH_OBJSTEP_CALLEE);
  gh_game_mt random=s->runtime.init->random;
  target[0]=add(add(mul(sine,4.0f),target[0]),mul(fragment_random(&random,0),8.0f));
  target[2]=add(add(mul(cosine,4.0f),target[2]),mul(fragment_random(&random,0),8.0f));
  const float yaw=number(actor+0x104);
  float delta;
  if(gh_player_target_angle_002da038(init->bindings->elf,init->bindings->elf_bytes,
     from,target,yaw,3.14159274f,&delta,&pc))
   return fail(s,pc?pc:0x2da7a8,frontier,GH_OBJSTEP_CALLEE);
  /* 1B7C48 adds a one-unit apex above the higher endpoint. */
  const float apex=add(1.0f,from[1]>target[1]?from[1]:target[1]);
  const float up=add(apex,-from[1]),down=add(apex,-target[1]);
  const float gravity=-0.01f;
  const float time=add(sqrtf(mul(up,-2.0f)/gravity),sqrtf(mul(down,-2.0f)/gravity));
  const float inverse=1.0f/time;
  const float velocity[3]={mul(add(target[0],-from[0]),inverse),sqrtf(mul(mul(gravity,-2.0f),up)),
      mul(add(target[2],-from[2]),inverse)};
  if(!isfinite(time)||time<=0||!isfinite(velocity[0])||!isfinite(velocity[1])||!isfinite(velocity[2]))
   return fail(s,0x1b7c48,frontier,GH_OBJSTEP_UNSUPPORTED);
  const float next_yaw=add(yaw,delta);
  memcpy(actor+0x104,&next_yaw,sizeof(next_yaw));
  memcpy(actor+0x610,velocity,sizeof(velocity));
  s->runtime.init->random=random;
  s->special_phase=2;
 }
 if(init->hitarea_created&&gh_hitarea_object_set_active_001fd668(&init->hitarea,1,&pc))
  return fail(s,pc?pc:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
 sh(actor+0x628,15);
 actor[0x2f5]=2;
 actor[0x2f6]=actor[0x2f7]=0;
 return GH_OBJSTEP_OK;
}

static gh_object_step_status catapult_impact_001b8e08(gh_om_frame_state *s,uint32_t *frontier)
{
 gh_om_init_state *init=common(s);
 uint32_t pc=0;
 if(s->special_phase==4){
  if(!s->runtime.stop_sound)return fail(s,0x2cbba0,frontier,GH_OBJSTEP_UNSUPPORTED);
  const gh_object_step_status e=s->runtime.stop_sound(s->runtime.context,
     word(s->object->view.bytes+0x62c),&pc);
  if(e)return fail(s,pc?pc:0x2cbba0,frontier,e);
  s->special_phase=5;
 }
 if(s->special_phase==5){
  if(!s->runtime.release_effect)return fail(s,0x306200,frontier,GH_OBJSTEP_UNSUPPORTED);
  const gh_actor_motion_status e=s->runtime.release_effect(s->runtime.context,&s->object->view,0,2,&pc);
  if(e)return fail(s,pc?pc:0x306200,frontier,GH_OBJSTEP_CALLEE);
  s->special_phase=6;
 }
 if(s->special_phase==6&&init->catapult_attack_created){
  gh_hitarea_object *attack=&init->catapult_attack;
  if(!attack->fallback){
   const uint8_t *node;
   gh_collision_pair_shape shape;
   float point[3];
   memcpy(point,s->projectile_impact,sizeof(point));
   if(gh_hitarea_node_at(attack,0,&node,&shape)||
      gh_collision_pair_shape_offset_002bb258(&shape,point,&pc))
    return fail(s,pc?pc:0x1fd888,frontier,GH_OBJSTEP_CALLEE);
  }
  s->special_phase=7;
 }
 if(s->special_phase<8){
  if(init->catapult_attack_created&&gh_hitarea_object_set_active_001fd668(&init->catapult_attack,1,&pc))
   return fail(s,pc?pc:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
  s->special_phase=8;
 }
 while(s->special_phase<10){
  const int core=s->special_phase==8;
  const uint32_t call=core?0x1b8e74:0x1b8ea4;
  if(!s->runtime.catapult_impact_sound)return fail(s,call,frontier,GH_OBJSTEP_UNSUPPORTED);
  const gh_object_step_status e=s->runtime.catapult_impact_sound(
      s->runtime.context,&s->object->view,core?0:2,core?0x5b:0x17,&pc);
  if(e)return fail(s,pc?pc:call,frontier,e);
  ++s->special_phase;
 }
 if(s->special_phase==10){
  if(!s->runtime.break_effect)return fail(s,0x1b8ec4,frontier,GH_OBJSTEP_UNSUPPORTED);
  const gh_object_step_status e=s->runtime.break_effect(s->runtime.context,&init->model,
      s->projectile_impact,0,&pc);
  if(e)return fail(s,pc?pc:0x1b8ec4,frontier,e);
  s->special_phase=11;
 }
 if(init->hitarea_created&&gh_hitarea_object_set_active_001fd668(&init->hitarea,0,&pc))
  return fail(s,pc?pc:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
 uint8_t *actor=s->object->view.bytes;
 memcpy(s->object->view.alias_f0,actor+0x600,12);
 sh(actor+0x628,2);
 actor[0x2f5]=3;
 actor[0x2f6]=actor[0x2f7]=0;
 return GH_OBJSTEP_OK;
}

static gh_object_step_status catapult_flight_001b8c6c(gh_om_frame_state *s,
 gh_static_transform_policy policy,uint32_t *frontier)
{
 gh_om_init_state *init=common(s);
 uint8_t *actor=s->object->view.bytes;
 uint8_t *position=s->object->view.alias_f0;
 const gh_title_player_view *player=s->environment.current_player;
 if(!s->runtime_bound||!s->runtime.init||!s->runtime.canonical_rate||
    !s->runtime.scene_tables||!position||!player||!player->alias_f0||
    policy!=GH_STATIC_BINARY32_REFERENCE)
  return fail(s,0x1b8c6c,frontier,GH_OBJSTEP_ARGUMENT);
 if(s->special_phase>=4)return catapult_impact_001b8e08(s,frontier);
 uint32_t pc=0;
 if(!s->special_phase){
  int hit;
  const gh_hitarea_object *area=init->hitarea_created?&init->hitarea:NULL;
  if(gh_om_check_damage_001b7380(&s->damage_calls[0],&s->object->view,area,
      s->runtime.init->heat+0x10,policy,&hit,&pc))
   return fail(s,pc?pc:0x1b7380,frontier,GH_OBJSTEP_CALLEE);
  if(hit){
   float velocity[3];
   for(unsigned axis=0;axis<3;++axis)
    velocity[axis]=mul(number(actor+0x5c0+axis*4),0.08f);
   velocity[1]=add(velocity[1],0.1f);
   memcpy(actor+0x610,velocity,sizeof(velocity));
  }
  s->special_phase=hit?1:2;
 }
 if(s->special_phase==1){
  if(gh_hitarea_object_set_active_001fd668(&init->hitarea,0,&pc))
   return fail(s,pc?pc:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
  s->special_phase=2;
 }
 if(s->special_phase==2){
  const float rate=mul(number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate);
  float next[3];
  for(unsigned axis=0;axis<3;++axis)
   next[axis]=add(number(position+axis*4),mul(number(actor+0x610+axis*4),rate));
  const float vertical=add(number(actor+0x614),mul(rate,-0.01f));
  if(!isfinite(vertical)||!isfinite(next[0])||!isfinite(next[1])||!isfinite(next[2]))
   return fail(s,0x292f50,frontier,GH_OBJSTEP_UNSUPPORTED);
  memcpy(position,next,sizeof(next));
  memcpy(actor+0x614,&vertical,sizeof(vertical));
  s->special_phase=3;
 }
 const uint16_t timer=(uint16_t)half(actor+0x628);
 if((int16_t)timer>0){
  sh(actor+0x628,(uint16_t)(timer-1));
  return GH_OBJSTEP_OK;
 }
 float impact[4];
 gh_scene_ray_request ray={.mask=7,.hit_position=impact,.segmented=1};
 memcpy(ray.from,actor+0x490,12);
 memcpy(ray.to,position,12);
 ray.from[3]=ray.to[3]=1.0f;
 int hit;
 if(gh_scene_ray_query_00131e10(s->runtime.scene_tables,&ray,&hit,&pc))
  return fail(s,pc?pc:0x131e10,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(number(position+4)<add(number(player->alias_f0+4),-10.0f)){
  memcpy(impact,position,12);
  hit=1;
 }
 if(!hit)return GH_OBJSTEP_OK;
 memcpy(s->projectile_impact,impact,sizeof(s->projectile_impact));
 s->special_phase=4;
 return catapult_impact_001b8e08(s,frontier);
}

const gh_om_object *gh_om3bb_registered_owner(const gh_actor_model *model,const gh_om_factory **out)
{
 if(out)*out=NULL;
 if(!model||model->native_identity!=model||!model->ready||!model->parts_ready||!model->pools||
    !model->work||model->work->room!=0x204||!model->pools->initialized||!model->pools->objects||
    model->pools->object_slots>model->pools->object_capacity)return NULL;
 for(size_t i=0;i<model->pools->object_slots;i++){
  const gh_room_object_binding *b=model->pools->objects+i;
  if(b->kind!=GH_ROOM_OBJECT_OM||!b->owner||!b->object)continue;
  const gh_om_factory *f=b->owner;const gh_om_object *o=b->object;
  if(!f->bound||f->bindings.pools!=model->pools||f->bindings.work!=model->work||
     !r204_fire(o)||!o->registered||o->handle!=b->handle||o->stage!=4||!o->acquired||
     o->runtime_resource_id!=0xffff||o->view.bytes!=model->root.bytes||
     !o->initialization||&o->initialization->model!=model||o->initialization->stage!=5||
     o->initialization->bindings!=f->bindings.initializer||!o->resource_manager||
     o->resource.kind!=0x3bb||!o->resource.bytes||!o->resource.file_extent_known||
     !o->resource.file_extent||o->resource.file_extent>o->resource.size||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,
       o->resource.bytes,o->resource.file_extent))continue;
  gh_actor_model *same=NULL;
  if(gh_om_factory_model_at(f,o->handle,&same)||same!=model)continue;
  if(out)*out=f;return o;
 }
 return NULL;
}

static gh_object_step_status r204_fire_control(gh_om3bb_fire_call *call,const gh_om_factory *factory,
 gh_om_object *object,const gh_om_frame_runtime *runtime,int clear,uint32_t *frontier)
{
 if(frontier)*frontier=0;
 if(!call||!factory||!object||!runtime||!frontier||!object->initialization)return GH_OBJSTEP_ARGUMENT;
 const gh_om_factory *owner=NULL;gh_actor_model *model=&object->initialization->model;
 if(gh_om3bb_registered_owner(model,&owner)!=object||owner!=factory||
    runtime->init!=object->initialization->bindings->init)return GH_OBJSTEP_ARGUMENT;
 if(call->bound){
  if(call->factory!=factory||call->object!=object||call->runtime!=runtime||
     call->handle!=object->handle||call->clear!=clear)return GH_OBJSTEP_ARGUMENT;
 }else{
  call->factory=factory;call->object=object;call->runtime=runtime;
  call->handle=object->handle;call->clear=(uint8_t)clear;call->bound=1;
 }
 if(call->complete)return GH_OBJSTEP_OK;
 uint8_t *p=object->view.bytes;uint32_t pc=0;
 if(!call->stage){
  if(!clear&&p[0x600]){call->complete=1;return GH_OBJSTEP_OK;}
  if(!clear){p[0x2f4]=0;p[0x2f6]=2;}
  call->stage=1;
 }
 if(call->stage==1){
  if(!runtime->release_effect){*frontier=0x306200;return GH_OBJSTEP_UNSUPPORTED;}
  if(runtime->release_effect(runtime->context,&object->view,0,2,&pc)){
   *frontier=pc?pc:0x306200;return GH_OBJSTEP_CALLEE;
  }
  call->stage=2;
 }
 if(call->stage==2){
  if(!call->effect.active){
   const gh_effect_create_request request={.bank=1,.index=clear?2:1,.actor=&object->view,.mode=0,.selector=-1};
   if(gh_effect_create_begin(&call->effect,&request)){*frontier=0x306528;return GH_OBJSTEP_ARGUMENT;}
  }
  if(!runtime->create_effect){*frontier=0x306528;return GH_OBJSTEP_UNSUPPORTED;}
  gh_object_step_status status=runtime->create_effect(runtime->context,&call->effect,model,&pc);
  if(status){*frontier=pc?pc:0x306528;return status;}
  if(!call->effect.complete){*frontier=0x306528;return GH_OBJSTEP_ARGUMENT;}
  call->stage=3;
 }
 if(call->stage==3){
  if(clear&&word(p+0x608)){
   if(!runtime->stop_sound){*frontier=0x2cbba0;return GH_OBJSTEP_UNSUPPORTED;}
   gh_object_step_status status=runtime->stop_sound(runtime->context,word(p+0x608),&pc);
   if(status){*frontier=pc?pc:0x2cbba0;return status;}
  }
  if(clear)put(p+0x608,0);
  call->stage=4;
 }
 if(call->stage==4){
  call->sound=(gh_motion_sound_request){.model=model,.actor=&object->view,.bank=2,.program=clear?0x16:0x15};
  if(!runtime->break_sound){*frontier=0x2cba48;return GH_OBJSTEP_UNSUPPORTED;}
  uint32_t handle=0;
  ((gh_om3bb_state *)object->initialization)->sound_call=call;
  if(runtime->break_sound(runtime->context,&call->sound,&handle,&pc)){
   *frontier=pc?pc:0x2cba48;return GH_OBJSTEP_CALLEE;
  }
  ((gh_om3bb_state *)object->initialization)->sound_call=NULL;
  if(!clear)put(p+0x608,handle);
  call->stage=5;
 }
 if(clear){
  unsigned rank=0;const gh_om_initializer_bindings *b=object->initialization->bindings;
  if(gh_core_save_game_level_001fa010(b->save,b->elf,b->elf_bytes,&rank)){
   *frontier=0x1fa010;return GH_OBJSTEP_UNSUPPORTED;
  }
  static const float timer[]={450,450,350,250,250,150};
  const float value=rank<6?timer[rank]:450;memcpy(p+0x604,&value,4);
  p[0x600]=0;p[0x2f6]=4;p[0x2f4]=0;
 }else p[0x600]=1;
 call->complete=1;return GH_OBJSTEP_OK;
}

gh_object_step_status gh_om3bb_set_fire_001b8480(gh_om3bb_fire_call *c,const gh_om_factory *f,
 gh_om_object *o,const gh_om_frame_runtime *b,uint32_t *pc)
{return r204_fire_control(c,f,o,b,0,pc);}
gh_object_step_status gh_om3bb_clear_fire_001b8518(gh_om3bb_fire_call *c,const gh_om_factory *f,
 gh_om_object *o,const gh_om_frame_runtime *b,uint32_t *pc)
{return r204_fire_control(c,f,o,b,1,pc);}
int gh_om3bb_fire_voice_issued(const gh_actor_model *model,int16_t program,const void *key)
{
 const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om3bb_registered_owner(model,&factory);
 if(!object||(program!=0x15&&program!=0x16))return 0;
 const gh_om3bb_state *state=(const gh_om3bb_state *)object->initialization;
 const gh_om3bb_fire_call *call=state->sound_call;
 return call&&call->bound&&!call->complete&&call->stage==4&&call->factory==factory&&
   call->object==object&&call->handle==object->handle&&call->clear==(program==0x16)&&
   key==&call->sound&&call->sound.model==model&&call->sound.actor==&object->view&&
   call->sound.bank==2&&call->sound.program==program&&!call->sound.part&&
   !call->sound.argument7&&!call->sound.argument8&&call->effect.complete&&
   call->effect.request.bank==1&&call->effect.request.index==(program==0x15?1u:2u)&&
   call->effect.request.actor==&object->view&&!call->effect.request.mode&&
   call->effect.request.selector==-1&&call->effect.count==(program==0x15?6u:2u);
}

gh_object_step_status gh_om3bb_ck_bomb_001b8718(const gh_om_factory *factory,
 const gh_om_object *object,unsigned *bomb)
{
 if(!factory||!object||!object->initialization||!bomb)return GH_OBJSTEP_ARGUMENT;
 const gh_om_factory *owner=NULL;
 if(gh_om3bb_registered_owner(&object->initialization->model,&owner)!=object||owner!=factory)return GH_OBJSTEP_ARGUMENT;
 *bomb=object->view.bytes[0x601];return GH_OBJSTEP_OK;
}

/* Real1B8228 uses149EB8 directly, not the common1B76D8 tail. */
static gh_object_step_status r204_fire_move(gh_om_frame_state *s,const gh_boot_work *work,
 gh_static_transform_policy policy,uint32_t *f)
{
 gh_om3bb_state *fire=(gh_om3bb_state *)s->object->initialization;
 gh_om_init_state *c=&fire->common;uint8_t *p=s->object->view.bytes;
 if(work->room!=0x204||c->stage!=5||!s->runtime_bound||!s->runtime.init||
    s->runtime.init!=c->bindings->init||!s->runtime.canonical_rate||policy!=GH_STATIC_BINARY32_REFERENCE)
  return fail(s,0x292f50,f,GH_OBJSTEP_ARGUMENT);
 if(p[0x2f4])return fail(s,0x1b8448,f,GH_OBJSTEP_UNSUPPORTED);
 if(!s->special_phase){
  const float rate=mul(number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate);
  if(!isfinite(rate)||rate<0)return fail(s,0x292f50,f,GH_OBJSTEP_ARGUMENT);
  if(number(p+0x604)>0){const float next=add(number(p+0x604),-rate);memcpy(p+0x604,&next,4);}
  memcpy(p+0x5a8,&rate,4);
  const float signed_rate=half(p+0x434)&4u?-rate:rate;memcpy(p+0x444,&signed_rate,4);
  s->special_phase=1;
 }
 if(s->special_phase<2){
 const unsigned substate=p[0x2f6];
 if(substate==0){
  if(!fire->clip.bytes){
   gh_bundle bundle;
   if(gh_bundle_open(s->object->resource.bytes,s->object->resource.file_extent,&bundle)||
      gh_bundle_find(&bundle,"MOT",0,&fire->clip))return fail(s,0x2a8578,f,GH_OBJSTEP_UNSUPPORTED);
  }
  const gh_actor_motion_bindings b={.model=&c->model,.work=c->bindings->work,
   .resource=s->object->resource.bytes,.resource_bytes=s->object->resource.file_extent,
   .effect=s->runtime.release_effect,.context=s->runtime.context,.ik_globals=s->runtime.ik_globals};
  /* Constructor has no old motion/SEQ. The initial original2A8578 shares
   * the same direct-begin continuation used by real runtime weapons. */
  if(gh_actor_motion_begin_002a8578(&fire->motion,&b,fire->clip.offset,SIZE_MAX,0))
   return fail(s,fire->motion.frontier?fire->motion.frontier:0x2a8578,f,GH_OBJSTEP_UNSUPPORTED);
 }
 if(substate==0||substate==2||substate==3){
  if(substate==2)p[0x2f6]=3;
  if(substate)sh(p+0x434,(uint16_t)(half(p+0x434)|8u));
  int ended=0;uint32_t pc=0;
  if(gh_actor_motion_step_00157c18(&fire->motion,*s->runtime.canonical_rate,policy,&ended,&pc))
   return fail(s,pc?pc:0x157c18,f,GH_OBJSTEP_UNSUPPORTED);
  if(!substate){sh(p+0x434,(uint16_t)(half(p+0x434)|8u));p[0x2f6]=1;}
  else if(ended)p[0x601]=1;
 }else if(substate==4)p[0x2f6]=5;
 s->special_phase=2;
 }
 if(gh_actor_model_update_hierarchy_00149eb8(&c->model,policy))
  return fail(s,c->model.frontier?c->model.frontier:0x149eb8,f,GH_OBJSTEP_CALLEE);
 memmove(p+0x490,s->object->view.alias_f0,12);memmove(p+0x5d0,p+0x100,12);
 s->complete=1;return GH_OBJSTEP_OK;
}

/* Original1AA188, intact sub4 idle. No common1B76D8 tail. */
#include "game_om_r201_arm_control.inc"
#include "game_om_r201_arm_damage.inc"

static gh_object_step_status r201_arm_move(gh_om_frame_state*s,const gh_boot_work*w,gh_static_transform_policy policy,uint32_t*f)
{
 gh_om359_state*arm=(gh_om359_state*)s->object->initialization;gh_om_init_state*c=&arm->common;uint8_t*p=s->object->view.bytes;
 if(policy!=GH_STATIC_BINARY32_REFERENCE||!s->runtime_bound||!s->runtime.init||s->runtime.init!=c->bindings->init||!s->runtime.solids||s->runtime.solids!=c->bindings->solids||!s->runtime.canonical_rate)return fail(s,0x1348e8,f,GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc=0;
 if(!s->special_phase){int hit;
  if(gh_collision_solid_step_resume_001348e8(s->runtime.solids,&s->object->view,policy,&s->solid_frame,&hit,&pc))return fail(s,pc?pc:0x1348e8,f,GH_OBJSTEP_CALLEE);
  s->special_phase=1;}
 if(s->special_phase==1){
  const float rate=mul(number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate);if(!isfinite(rate)||rate<0)return fail(s,0x292f50,f,GH_OBJSTEP_ARGUMENT);
  memcpy(p+0x5a8,&rate,4);float signed_rate=half(p+0x434)&4u?-rate:rate;memcpy(p+0x444,&signed_rate,4);
  arm->finish=(gh_actor_finish_model_call){0};s->special_phase=2;}
 if(s->special_phase==2){
  const gh_object_step_status status=r201_arm_damage(s,w,policy,f);
  if(status||s->complete)return status;
 }
 if (s->special_phase == 3 && p[0x2f5] != 4) {
   gh_object_step_status status = r201_arm_control(s, policy, f);
   if (status)
     return status;
   s->special_phase = s->r201_arm.root ? 4 : 6;
 }
 if (s->special_phase == 3) {
   unsigned sub = p[0x2f6];
   if (!sub) {
     put(p + 0x9d0, word(p + 0x9d0) & ~0x40000000u);
     const gh_actor_motion_bindings b = {.model = &c->model,
                                         .work = c->bindings->work,
                                         .resource = s->object->resource.bytes,
                                         .resource_bytes = s->object->resource.file_extent,
                                         .effect = s->runtime.release_effect,
                                         .context = s->runtime.context,
                                         .ik_globals = s->runtime.ik_globals,
                                         .sound = s->runtime.break_sound,
                                         .sound_context = s->runtime.context};
     if (b.resource_bytes < 0x6c || gh_actor_motion_begin_initial_00157568(
                                        &arm->motion, &b, word(b.resource + 0x40), word(b.resource + 0x68)))
       return fail(s, arm->motion.frontier ? arm->motion.frontier : 0x157568, f, GH_OBJSTEP_UNSUPPORTED);
     int ended;
     if (gh_actor_motion_step_00157c18(&arm->motion, *s->runtime.canonical_rate, policy, &ended, &pc))
       return fail(s, pc ? pc : 0x157c18, f, GH_OBJSTEP_UNSUPPORTED);
     p[0x2f6] = 1;
   } else if (sub == 2 || sub == 3) {
     /* 1ABA6C:2->3 resumes the SAME initial C1; it does not bind another clip. */
     if (!gh_om359_initial_motion(&arm->motion))
       return fail(s, 0x1abafc, f, GH_OBJSTEP_ARGUMENT);
     if (sub == 2)
       p[0x2f6] = 3;
     int ended = 0;
     if (gh_actor_motion_step_00157c18(&arm->motion, *s->runtime.canonical_rate, policy, &ended, &pc))
       return fail(s, pc ? pc : 0x157c18, f, GH_OBJSTEP_UNSUPPORTED);
     if (ended)
       memset(p + 0x2f4, 0, 4);
   } /* Other original1ABA20 subvalues return without motion. */
   s->special_phase = 4;
 }
 if(s->special_phase==4){if(gh_player_root_rotation_0014f9f0(&s->object->view,w,policy,&pc))return fail(s,pc?pc:0x14f9f0,f,GH_OBJSTEP_UNSUPPORTED);s->special_phase=5;}
 if(s->special_phase==5){if(gh_player_root_translation_0014f928(&s->object->view,w,policy,&pc))return fail(s,pc?pc:0x14f928,f,GH_OBJSTEP_UNSUPPORTED);s->special_phase=6;}
 if(s->special_phase==6){gh_object_step_status e=r201_object_prompt(s,9.0f,f);if(e)return e;s->special_phase=7;}
 if (s->special_phase == 7) {
   const gh_object_step_status status = r201_arm_flash(s, f);
   if (status)
     return status;
   if (gh_om359_follow_001aade0(arm))
     return fail(s, c->frontier ? c->frontier : 0x1aade0, f, GH_OBJSTEP_UNSUPPORTED);
   s->special_phase = 8;
 }
 if (s->special_phase == 8) {
   if (!s->r201_damage.fragments_done) {
     const gh_object_step_status status = fragment_tick_records(s, w, &c->model, p + 0x400, 6, 15, f);
     if (status)
       return status;
     s->r201_damage.fragments_done = 1;
   }
   /* Original14FB48 immediately returns when its real current list count3AE is0. */
   if (half(p + 0x3ae)) {
     gh_object_step_status status = r201_arm_sequence_effect(s, f);
     if (status)
       return status;
   }s->special_phase=9;
 }
 if(s->special_phase==9){if(gh_actor_model_update_hierarchy_00149eb8(&c->model,policy))return fail(s,c->model.frontier?c->model.frontier:0x149eb8,f,GH_OBJSTEP_CALLEE);s->special_phase=10;}
 if(gh_actor_finish_model_resume_0014a038(&arm->finish,&c->model,policy))return fail(s,c->model.frontier?c->model.frontier:0x14a038,f,GH_OBJSTEP_CALLEE);
 s->phase=8;s->complete=1;return GH_OBJSTEP_OK;
}

static gh_object_step_status catapult_windup_001b8a50(gh_om_frame_state *s,
 gh_static_transform_policy policy,uint32_t *frontier)
{
 uint8_t *actor=s->object->view.bytes;
 /* 3BD Move table state 3 -> 1BB508 when the room retires the catapult. */
 if(actor[0x2f4]==3){
  if(!s->special_phase){
   actor[0x531]=0xff;
   if(!s->runtime.release_effect)return fail(s,0x306200,frontier,GH_OBJSTEP_UNSUPPORTED);
   uint32_t pc=0;
   if(s->runtime.release_effect(s->runtime.context,&s->object->view,0,2,&pc))
    return fail(s,pc?pc:0x306200,frontier,GH_OBJSTEP_CALLEE);
   s->special_phase=1;
  }
  return remove_object(s,frontier);
 }
 if(actor[0x2f4])return fail(s,0x1b8990,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(!actor[0x2f5]){
  if(!s->runtime_bound||!s->runtime.break_effect||!s->object->view.alias_f0)
   return fail(s,0x306528,frontier,GH_OBJSTEP_UNSUPPORTED);
  const uint32_t position[3]={word(s->object->view.alias_f0),
   word(s->object->view.alias_f0+4),word(s->object->view.alias_f0+8)};
  uint32_t pc=0;
  gh_object_step_status status=s->runtime.break_effect(s->runtime.context,
      &common(s)->model,position,0,&pc);
  if(status)return fail(s,pc?pc:0x306528,frontier,status);
  memcpy(actor+0x600,position,sizeof(position));
  sh(actor+0x628,actor[0x630]?180:90);
  actor[0x630]=1;
  actor[0x2f5]=1;
  actor[0x2f6]=actor[0x2f7]=0;
 }
 if(actor[0x2f5]==2)return catapult_flight_001b8c6c(s,policy,frontier);
 if(actor[0x2f5]==3){
  const uint16_t timer=(uint16_t)half(actor+0x628);
  if((int16_t)timer<=0){
   gh_om_init_state *init=common(s);
   uint32_t pc=0;
   if(init->catapult_attack_created&&gh_hitarea_object_set_active_001fd668(&init->catapult_attack,0,&pc))
    return fail(s,pc?pc:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
   actor[0x2f5]=actor[0x2f6]=actor[0x2f7]=0;
  }
  sh(actor+0x628,(uint16_t)(timer-1));
  return GH_OBJSTEP_OK;
 }
 if(actor[0x2f5]!=1)return fail(s,0x1b8a50,frontier,GH_OBJSTEP_UNSUPPORTED);
 const uint16_t counter=(uint16_t)half(actor+0x628);
 if((int16_t)counter>0){
  sh(actor+0x628,(uint16_t)(counter-1u));
  return GH_OBJSTEP_OK;
 }
 if(word(actor+0x5b8)&1u)return catapult_launch_001b8b68(s,policy,frontier);
 return GH_OBJSTEP_OK;
}

/* 292F70 records the same positional warning as the original grenade. */
static gh_object_step_status om364_warn_00292f70(gh_om_frame_state *frame,
 const gh_om364_state *state,const float position[3],uint32_t *frontier)
{
 gh_game_init_state *init=frame->runtime.init;
 const gh_title_player_view *player=frame->environment.current_player;
 if(!init||!player||!player->bytes||player->size<0x108||!player->alias_f0||
    !state->common.bindings)return fail(frame,0x292f70,frontier,GH_OBJSTEP_ARGUMENT);
 float from[3];
 memcpy(from,player->alias_f0,12);
 const float dx=add(position[0],-from[0]),dz=add(position[2],-from[2]);
 const float distance=add(mul(dx,dx),mul(dz,dz));
 uint32_t pc=0;
 if(distance>=3.2399998f&&distance<=25.0f){
  float angle;
  if(gh_player_target_angle_002da038(state->common.bindings->elf,state->common.bindings->elf_bytes,
      from,position,number(player->bytes+0x104),3.1415927f,&angle,&pc))
   return fail(frame,pc?pc:0x2da038,frontier,GH_OBJSTEP_UNSUPPORTED);
  const float abs_angle=fabsf(angle);
  if(abs_angle>=0.7853982f)
   put(init->enemies+(abs_angle>2.3561945f?0x550:angle>0?0x554:0x558),2);
 }
 memcpy(init->enemies+0x520,position,12);
 put(init->enemies+0x530,2);
 return GH_OBJSTEP_OK;
}

/* 1B1070 expires the fuse before publishing the original two attack groups. */
static gh_object_step_status om364_blast_001b1070(gh_om_frame_state *frame,
 gh_om364_state *state,uint32_t *frontier)
{
 uint8_t *actor=frame->object->view.bytes;
 uint32_t pc=0;
 if(!frame->runtime.stop_throw_voice||!frame->runtime.break_sound||
    !frame->runtime.throw_blast_effect||!frame->runtime.release_effect)
  return fail(frame,0x1b1070,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(frame->special_phase<3){
  const gh_object_step_status status=frame->runtime.stop_throw_voice(
      frame->runtime.context,word(actor+0x668),&pc);
  if(status)return fail(frame,pc?pc:0x2cbba0,frontier,status);
  put(actor+0x668,0);
  frame->special_phase=3;
 }
 if(frame->special_phase==3){
  const gh_motion_sound_request request={.model=&state->common.model,.actor=&frame->object->view,
      .bank=0,.program=2};
  uint32_t handle=0;
  const gh_actor_motion_status status=frame->runtime.break_sound(
      frame->runtime.context,&request,&handle,&pc);
  if(status)return fail(frame,pc?pc:0x2cba48,frontier,
      status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
  frame->special_phase=4;
 }
 if(frame->special_phase==4){
  const gh_object_step_status status=frame->runtime.throw_blast_effect(frame->runtime.context,state,&pc);
  if(status)return fail(frame,pc?pc:0x306838,frontier,status);
  frame->special_phase=5;
 }
 if(frame->special_phase==5){
  for(unsigned i=0;i<2;++i){
   sh(state->areas[i].bytes+0x46,i?0x48:0x30);
   put(state->areas[i].bytes+0x4c,50);
   if(gh_hitarea_object_set_active_001fd668(&state->areas[i],1,&pc))
    return fail(frame,pc?pc:0x1fd668,frontier,GH_OBJSTEP_CALLEE);
  }
  frame->special_phase=6;
 }
 if(frame->special_phase==6){
  const gh_actor_motion_status status=frame->runtime.release_effect(
      frame->runtime.context,&frame->object->view,7,2,&pc);
  if(status)return fail(frame,pc?pc:0x306200,frontier,
      status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
  actor[0x2f4]=3;
  frame->special_phase=7;
 }
 return GH_OBJSTEP_OK;
}

static gh_object_step_status om364_flight_001b1070(gh_om_frame_state *frame,
 gh_om364_state *state,uint32_t *frontier)
{
 uint8_t *p=frame->object->view.bytes;
 uint8_t *world=frame->object->view.alias_f0;
 const float rate=number(p+0x5a8);
 float time=number(p+0x630);
 uint32_t pc=0;
 if(!world||!frame->runtime.init||!frame->runtime.scene_tables||!isfinite(time))
  return fail(frame,0x1b1070,frontier,GH_OBJSTEP_ARGUMENT);
 if(time<=0&&frame->special_phase!=1)return om364_blast_001b1070(frame,state,frontier);
 if(!frame->special_phase){
  float previous[3],position[3],velocity[3],rotation[4],spin[3],wrapped[4];
  memcpy(previous,world,12);
  memcpy(velocity,p+0x640,12);
  memcpy(rotation,p+0x100,16);
  memcpy(spin,p+0x650,12);
  if(!frame->runtime.init->enemies[0x53c]&&
     (int32_t)word(frame->runtime.init->enemies+0x514)<1)time=add(time,-rate);
  for(unsigned i=0;i<3;++i)position[i]=add(previous[i],mul(velocity[i],rate));
  velocity[1]=add(velocity[1],-mul(rate,0.026f));
  const float horizontal=add(mul(velocity[0],velocity[0]),mul(velocity[2],velocity[2]));
  for(unsigned i=0;i<3;++i)
   rotation[i]=horizontal>0.000025f?add(rotation[i],mul(spin[i],rate)):
      mul(rotation[i],add(1,-mul(rate,0.1f)));
  if(gh_actor_euler_adjust_001f7da0(rotation,wrapped,GH_STATIC_BINARY32_REFERENCE,&pc))
   return fail(frame,pc?pc:0x1f7da0,frontier,GH_OBJSTEP_UNSUPPORTED);
  float hitpos[4],normal[4];
  gh_scene_ray_request ray={
    .from={position[0],previous[1],position[2],1},
    .to={position[0],add(position[1],-10.5f),position[2],1},
    .mask=2,.hit_position=hitpos,.hit_normal=normal};
  int hit;
  if(gh_scene_ray_query_00131e10(frame->runtime.scene_tables,&ray,&hit,&pc))
   return fail(frame,pc?pc:0x131e10,frontier,GH_OBJSTEP_UNSUPPORTED);
  int bounce=0;
  if(hit&&position[1]<add(hitpos[1],0.2f)){
   position[1]=add(hitpos[1],0.2f);
   if(fabsf(velocity[1])<0.104f)memset(velocity,0,12);
   else{
    velocity[0]=mul(velocity[0],0.4f);
    velocity[1]=mul(velocity[1],-0.5f);
    velocity[2]=mul(velocity[2],0.4f);
    for(unsigned i=0;i<3;++i)spin[i]=mul(spin[i],0.4f);
    bounce=!p[0x666];
   }
  }
  ray=(gh_scene_ray_request){.mask=1,.flags=4,.hit_position=hitpos,.hit_normal=normal};
  memcpy(ray.from,previous,12);memcpy(ray.to,position,12);
  ray.from[3]=ray.to[3]=1;
  if(gh_scene_ray_query_00131e10(frame->runtime.scene_tables,&ray,&hit,&pc))
   return fail(frame,pc?pc:0x131e10,frontier,GH_OBJSTEP_UNSUPPORTED);
  if(hit){
   float reflected[3];
   for(unsigned i=0;i<3;++i){
    float row[3];
    for(unsigned j=0;j<3;++j)
     row[j]=add(i==j?1.0f:0.0f,mul(mul(-2.0f,normal[i]),normal[j]));
    reflected[i]=add(add(mul(row[0],velocity[0]),mul(row[1],velocity[1])),mul(row[2],velocity[2]));
    spin[i]=mul(spin[i],0.4f);
   }
   memcpy(velocity,reflected,12);
  }
  gh_object_step_status status=om364_warn_00292f70(frame,state,position,frontier);
  if(status)return status;
  memcpy(world,position,12);
  memcpy(p+0x630,&time,4);
  memcpy(p+0x640,velocity,12);
  memcpy(p+0x650,spin,12);
  memcpy(p+0x100,wrapped,12);
  frame->special_phase=bounce?1:2;
 }
 if(frame->special_phase==1){
  if(!frame->runtime.break_sound)return fail(frame,0x2cba48,frontier,GH_OBJSTEP_UNSUPPORTED);
  const gh_motion_sound_request request={.model=&state->common.model,.actor=&frame->object->view,
      .bank=0,.program=0x118};
  uint32_t handle=0;
  const gh_actor_motion_status status=frame->runtime.break_sound(frame->runtime.context,&request,&handle,&pc);
  if(status)return fail(frame,pc?pc:0x2cba48,frontier,
      status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
  p[0x666]=1;
  frame->special_phase=2;
 }
 if(number(p+0x630)<=0)return om364_blast_001b1070(frame,state,frontier);
 return GH_OBJSTEP_OK;
}


/* 1B0F70 keeps both collision groups inactive before the original
 * per-state move, then 1B1630 updates the held object's parent transform. */
static gh_object_step_status om364_move_001b0f70(gh_om_frame_state *frame,uint32_t *frontier)
{
 gh_om364_state *state=(gh_om364_state *)frame->object->initialization;
 uint8_t *p=frame->object->view.bytes;
 if(!state||state->setup_stage!=8||!frame->runtime_bound||!frame->runtime.canonical_rate)
  return fail(frame,0x1b0f70,frontier,GH_OBJSTEP_UNSUPPORTED);
 if(p[0x2f4]&&p[0x2f4]!=3)return fail(frame,0x1b0f70,frontier,GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc=0;
 for(unsigned i=0;i<2;++i){
  if(!state->areas_created[i]||gh_hitarea_object_set_active_001fd668(&state->areas[i],0,&pc))
   return fail(frame,pc?pc:0x1fd668,frontier,GH_OBJSTEP_UNSUPPORTED);
  sh(state->areas[i].bytes+0x46,0);
  put(state->areas[i].bytes+0x4c,0);
 }
 if(p[0x2f4]==3){
  p[0x531]=0xff;
  return remove_object(frame,frontier);
 }
 const float rate=*frame->runtime.canonical_rate;
 if(!isfinite(rate)||rate<0)return fail(frame,0x292f50,frontier,GH_OBJSTEP_UNSUPPORTED);
 memcpy(p+0x5a8,&rate,4);
 p[0x531]=2;
 if(!word(p+0x600)){
  const gh_object_step_status status=om364_flight_001b1070(frame,state,frontier);
  if(status)return status;
 }
 const gh_actor_part *part;
 if(gh_actor_model_part_at(&state->common.model,1,&part))
  return fail(frame,0x1b1938,frontier,GH_OBJSTEP_ARGUMENT);
 float factor=mul(number(p+0x630),0.006666667f);
 if(factor>1)factor=1;
 if(factor<0)factor=0;
 const float fold=mul(add(1,-factor),1.5707964f);
 memcpy(part->bytes+0x108,&fold,4);
 if(!word(p+0x600))return GH_OBJSTEP_OK;
 if(!state->parent||!frame->runtime.resolve_actor||word(p+0x600)!=state->parent_handle)
  return fail(frame,0x1b1630,frontier,GH_OBJSTEP_ARGUMENT);
 gh_title_player_view parent;
 if(frame->runtime.resolve_actor(frame->runtime.context,state->parent_handle,&parent,&pc)||
    parent.bytes!=state->parent->root.bytes||parent.size!=state->parent->root.size)
  return fail(frame,pc?pc:0x1b1630,frontier,GH_OBJSTEP_ARGUMENT);

 if(gh_actor_model_part_at(state->parent,word(p+0x604),&part))
  return fail(frame,0x1b1630,frontier,GH_OBJSTEP_ARGUMENT);
 const float offset[3]={number(p+0x610),number(p+0x614),number(p+0x618)};
 float matrix[16],position[4];
 memcpy(matrix,part->bytes+0x80,sizeof(matrix));
 if(gh_scene_at_apply_world_001508d8(matrix,offset,position))
  return fail(frame,0x30a2b0,frontier,GH_OBJSTEP_UNSUPPORTED);
 memcpy(frame->object->view.alias_f0,position,12);
 put(p+0x24c,word(parent.bytes+0x24c));
 put(p+0x250,(word(p+0x250)&~0x10u)|(word(parent.bytes+0x250)&0x10u));
 if(!p[0x667]){
  if(!frame->runtime.throw_fuse_effect)return fail(frame,0x306528,frontier,GH_OBJSTEP_UNSUPPORTED);
  const gh_object_step_status status=frame->runtime.throw_fuse_effect(frame->runtime.context,state,&pc);
  if(status)return fail(frame,pc?pc:0x306528,frontier,status);
  p[0x667]=1;
 }
 if(!state->fuse_sound_submitted){
  if(!frame->runtime.break_sound)return fail(frame,0x2cba48,frontier,GH_OBJSTEP_UNSUPPORTED);
  const gh_motion_sound_request request={.model=&state->common.model,
      .actor=&frame->object->view,.bank=0,.program=0x117};
  uint32_t handle=0;
  const gh_actor_motion_status status=frame->runtime.break_sound(frame->runtime.context,&request,&handle,&pc);
  if(status)return fail(frame,pc?pc:0x2cba48,frontier,
      status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
  put(p+0x668,handle);
  state->fuse_sound_submitted=1;
 }
 return GH_OBJSTEP_OK;
}


const gh_om_object *gh_om35c_registered_owner(const gh_actor_model *m,const gh_om_factory **out)
{
 if(out)*out=NULL;
 if(!m||m->native_identity!=m||!m->ready||!m->parts_ready||!m->pools||!m->work||
    !m->pools->initialized||!m->pools->objects||m->pools->object_slots>m->pools->object_capacity)return NULL;
 for(size_t i=0;i<m->pools->object_slots;i++){
  const gh_room_object_binding *b=m->pools->objects+i;
  if(b->kind!=GH_ROOM_OBJECT_OM||!b->owner||!b->object)continue;
  const gh_om_factory *f=b->owner;const gh_om_object *o=b->object;
  if(!f->bound||f->bindings.pools!=m->pools||f->bindings.work!=m->work||!parent35c(o)||
     !o->registered||o->handle!=b->handle||o->stage!=4||!o->acquired||o->runtime_resource_id!=0xffff||
     !o->initialization||&o->initialization->model!=m||o->initialization->stage!=4||
     o->initialization->object!=o||o->initialization->bindings!=f->bindings.initializer||
     o->view.bytes!=m->root.bytes||m->root.size!=0x630||!o->resource_manager||o->resource.kind!=0x35c||
     !o->resource.bytes||!o->resource.file_extent_known||!o->resource.file_extent||o->resource.file_extent>o->resource.size||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  gh_actor_model *same=NULL;if(gh_om_factory_model_at(f,o->handle,&same)||same!=m)continue;
  if(out)*out=f;return o;
 }
 return NULL;
}

gh_scene_placement_status gh_om35c_set_arm_001ae5b0(gh_om_object *parent,unsigned index,
 gh_om_object *arm,const float position[4],const float rotation[4])
{
 /* Original1AE5CC/1AE5D8 are genuine no-op branches. */
 if(!arm||index>=2)return GH_PLACE_OK;
 if(!parent||!parent->initialization||!arm->initialization||!position||!rotation)return GH_PLACE_ARGUMENT;
 const gh_om_factory *owner=NULL,*arm_owner=NULL;
 if(gh_om35c_registered_owner(&parent->initialization->model,&owner)!=parent||
    gh_om359_registered_owner(&arm->initialization->model,&arm_owner)!=arm||
    !owner||!arm_owner||arm_owner->bindings.work!=owner->bindings.work||
    arm_owner->bindings.pools!=owner->bindings.pools)return GH_PLACE_ARGUMENT;
 memset(arm->view.alias_f0,0,12);memset(arm->view.bytes+0x100,0,12);
 gh_scene_placement_status status=gh_om359_set_parent_001aad88(arm,parent,-1,position,rotation);
 if(status)return status;
 gh_om35c_state *s=(gh_om35c_state *)parent->initialization;
 s->arms[index]=arm;s->arm_factories[index]=arm_owner;s->arm_handles[index]=arm->handle;
 put(parent->view.bytes+0x604+4*index,arm->handle);return GH_PLACE_OK;
}

static gh_object_step_status parent35c_arms(gh_om_frame_state *frame,gh_om_object *arms[2],
 int *unavailable,uint32_t *frontier)
{
 gh_om35c_state *state=(gh_om35c_state *)frame->object->initialization;
 unsigned absent=0;*unavailable=0;
 for(unsigned i=0;i<2;i++){
  arms[i]=NULL;const uint32_t handle=word(frame->object->view.bytes+0x604+4*i);
  if(!handle){if(state->arms[i]||state->arm_handles[i]||state->arm_factories[i])return fail(frame,0x1ae630,frontier,GH_OBJSTEP_ARGUMENT);++absent;continue;}
  const gh_om_factory *f=state->arm_factories[i];void *same=NULL;gh_actor_model *model=NULL;
  if(!f||handle!=state->arm_handles[i]||!state->arms[i]||
     gh_room_object_lookup(frame->factory->bindings.pools,handle,GH_ROOM_OBJECT_OM,f,&same)||same!=state->arms[i]||
     gh_om_factory_model_at(f,handle,&model)||gh_om359_registered_owner(model,NULL)!=same)
   return fail(frame,0x1ae630,frontier,GH_OBJSTEP_ARGUMENT);
  arms[i]=same;if(((gh_om359_state *)arms[i]->initialization)->stage!=17)return fail(frame,0x1ae630,frontier,GH_OBJSTEP_ARGUMENT);
  const uint32_t flags=word(arms[i]->view.bytes+0x9d0);
  if((int32_t)flags<0)++absent;else if(flags&0x40000000u)*unavailable=1;
 }
 *unavailable|=absent==2;return GH_OBJSTEP_OK;
}
/* Original1F7EB0: VU VSUB/VMUL/VADDz.x, Y excluded and binary32 chopped. */
static int parent35c_distance(const void *a,const void *b,float *out)
{
 if(!a||!b)return 0;fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TOWARDZERO))return 0;
 const float x=add(number(a),-number(b)),z=add(number((const uint8_t *)a+8),-number((const uint8_t *)b+8));
 const float distance=add(mul(x,x),mul(z,z));const int valid=isfinite(x)&&isfinite(z)&&isfinite(distance);
 if(fesetenv(&saved))return 0;if(valid)*out=distance;return valid;
}
#include "game_om_r201_parent_control.inc"

static gh_object_step_status parent35c_move(gh_om_frame_state *frame,const gh_boot_work *work,uint32_t *frontier)
{
 gh_om35c_state *state=(gh_om35c_state *)frame->object->initialization;uint8_t *p=frame->object->view.bytes;
 if(gh_om35c_registered_owner(&state->common.model,NULL)!=frame->object)
  return fail(frame,0x1adc38,frontier,GH_OBJSTEP_ARGUMENT);
 if(!frame->runtime_bound||!frame->runtime.init||!frame->runtime.canonical_rate||
    frame->runtime.init!=state->common.bindings->init)return fail(frame,0x292f50,frontier,GH_OBJSTEP_ARGUMENT);
 /* 292F50 already multiplies by Work+574; 1ADC7C multiplies once more. */
 const float rate=mul(mul(number(frame->runtime.init->enemies+0x548),*frame->runtime.canonical_rate),*frame->runtime.canonical_rate);
 if(!isfinite(rate))return fail(frame,0x292f50,frontier,GH_OBJSTEP_UNSUPPORTED);memcpy(p+0x5a8,&rate,4);
 if(p[0x2f4]==1)return remove_object(frame,frontier);
 if(p[0x2f4]||p[0x2f5])return fail(frame,p[0x2f4]?0x1adc38:0x1add20,frontier,GH_OBJSTEP_UNSUPPORTED);
 gh_om_object *arms[2]={0};int unavailable=0;gh_object_step_status status;
 if(word(p+0x620)){
  int stop=p[0x2f6]!=2;
  if(!stop){status=parent35c_arms(frame,arms,&unavailable,frontier);if(status)return status;stop=unavailable;}
  if(stop){if(!frame->runtime.stop_sound)return fail(frame,0x2cbba0,frontier,GH_OBJSTEP_UNSUPPORTED);
   uint32_t pc=0;status=frame->runtime.stop_sound(frame->runtime.context,word(p+0x620),&pc);
   if(status)return fail(frame,pc?pc:0x2cbba0,frontier,status);put(p+0x620,0);}
 }
 p[0x60c]=0;
 const gh_title_player_view *player=frame->environment.current_player;
 if(!frame->environment_bound||!frame->environment.player_binding_known||!player||!player->bytes||
    player->size<0x54c||!player->alias_f0||!state->common.bindings->player||
    state->common.bindings->player->bytes!=player->bytes)return fail(frame,0x2db6b0,frontier,GH_OBJSTEP_ARGUMENT);
 if((int16_t)half(player->bytes+0x54a)<=0||frame->runtime.init->enemies[0x53d]||
    frame->runtime.init->enemies[0x53c]||(word((const uint8_t *)work+0x5e4)&0x1000000u))return GH_OBJSTEP_OK;
 status=parent35c_arms(frame,arms,&unavailable,frontier);if(status)return status;
 if(unavailable)return GH_OBJSTEP_OK;
 if(!(word(p+0x600)&0x40000000u)&&number(p+0x614)>90&&
    (word(p+0x600)&0x20000000u))p[0x2f6]=3;
 if(p[0x2f6]<3){
  float distance;if(!parent35c_distance(player->alias_f0,frame->object->view.alias_f0,&distance))
   return fail(frame,0x1f7eb0,frontier,GH_OBJSTEP_UNSUPPORTED);
  memcpy(p+0x614,&distance,4);if(distance>500)p[0x2f6]=0;
  for(unsigned i=0;i<2;i++){
   distance=5000;
   if(arms[i]&&(int32_t)word(arms[i]->view.bytes+0x9d0)>=0){
    const gh_actor_part *part;if(gh_actor_model_part_at(&arms[i]->initialization->model,1,&part)||
       !parent35c_distance(player->alias_f0,part->bytes+0xb0,&distance))return fail(frame,0x1f7eb0,frontier,GH_OBJSTEP_UNSUPPORTED);
   }
   memcpy(p+0x618+4*i,&distance,4);
  }
  put(p+0x610,number(p+0x618)<=number(p+0x61c)?0:1);
 }
 return r201_parent_control_001ae0f8(frame,arms,player,frontier);
}

/* Complete untriggered1B5B30/1B6A30 leaves. Unrecovered combat remains strict. */
const gh_om_object *gh_om3b5_registered_owner(const gh_actor_model *m,const gh_om_factory **out)
{
 if(out)*out=NULL;if(!m||m->native_identity!=m||!m->ready||!m->bound||!m->parts_ready||!m->pools||!m->work)return NULL;
 const gh_room_pools *p=m->pools;if(!p->initialized||!p->objects||p->object_slots>p->object_capacity)return NULL;
 for(size_t i=0;i<p->object_slots;i++){const gh_room_object_binding *b=p->objects+i;
  if(b->kind!=GH_ROOM_OBJECT_OM||!b->owner||!b->object)continue;
  const gh_om_factory *f=b->owner;const gh_om_object *o=b->object;
  if(!f->bound||f->bindings.pools!=p||f->bindings.work!=m->work||!om_b5(o)||!o->registered||!o->acquired||o->handle!=b->handle||!o->initialization||!o->view.bytes||!o->resource_manager||!o->resource.file_extent_known)continue;
  const gh_om3b5_state *s=(const gh_om3b5_state*)o->initialization;
  const uint32_t vt=o->runtime_created?0x428928:0x428840,kind=o->runtime_created?0x3b6:0x3b5;
  if(&s->common.model!=m||s->common.object!=o||s->common.bindings!=f->bindings.initializer||s->common.stage!=3||s->stage!=8||
     o->stage!=(o->runtime_created?4u:7u)||o->view.size!=(o->runtime_created?0x630u:0x860u)||o->view.alias_f0!=o->view.bytes+0xb0||
     m->root.bytes!=o->view.bytes||m->root.size!=o->view.size||m->root.alias_f0!=o->view.alias_f0||m->root.original_vtable214!=vt||o->view.original_vtable214!=vt||word(o->view.bytes+0x214)!=vt||half(o->view.bytes+0x2fe)!=kind||
     (o->runtime_created?(o->source.bytes||o->runtime_resource_id!=0xffff):(!o->source.bytes||o->source.size<64))||
     s->resource_identity!=o->resource.bytes||s->resource_extent!=o->resource.file_extent||
     gh_game_objects_validate_source(o->resource_manager,&s->resource_source,s->resource_identity,s->resource_extent)||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  if(out)*out=f;return o;
 }return NULL;
}
static gh_object_step_status b5_child_at(gh_om_frame_state *frame,unsigned i,gh_om_object **child,uint32_t *pc)
{
 gh_om3b5_state *s=(gh_om3b5_state*)frame->object->initialization;*child=NULL;
 if(!s->children[i])return s->child_handle[i]?fail(frame,0x1b5c48,pc,GH_OBJSTEP_ARGUMENT):GH_OBJSTEP_OK;
 void *same=NULL;
 if(gh_room_object_lookup(frame->factory->bindings.pools,s->child_handle[i],GH_ROOM_OBJECT_OM,frame->factory,&same)||same!=s->children[i])return fail(frame,0x1b5c48,pc,GH_OBJSTEP_ARGUMENT);
 gh_om_object *o=same;if(!o->initialization||gh_om3b5_registered_owner(&o->initialization->model,NULL)!=o||!o->runtime_created)return fail(frame,0x1b5c48,pc,GH_OBJSTEP_ARGUMENT);
 *child=o;return GH_OBJSTEP_OK;
}
static gh_object_step_status b5_wait(gh_om_frame_state *frame,const gh_boot_work *work,gh_static_transform_policy policy,uint32_t *pc)
{
 gh_om_object *o=frame->object;uint8_t *p=o->view.bytes;gh_om3b5_state *s=(gh_om3b5_state*)o->initialization;
 if(!frame->runtime_bound||frame->runtime.init!=s->common.bindings->init||!frame->runtime.init||policy!=GH_STATIC_BINARY32_REFERENCE)return fail(frame,0x1b5b30,pc,GH_OBJSTEP_ARGUMENT);
 if(o->runtime_created){
  if(p[0x2f4]==1){gh_object_step_status e=remove_object(frame,pc);if(e)return e;goto b5_opacity;}
  if(p[0x2f4])return fail(frame,0x1b6968,pc,GH_OBJSTEP_UNSUPPORTED);
  if(word(p+0x5b8)&1u)return fail(frame,0x1b6b00,pc,GH_OBJSTEP_UNSUPPORTED);
  if(p[0x2f5]>1)return fail(frame,0x1b6a30,pc,GH_OBJSTEP_UNSUPPORTED);
  if(!(word(p+0x62c)&0x80000000u))put(p+0x250,word(p+0x250)&~2u);
  if(!p[0x2f5]){memcpy(o->view.alias_f0,p+0x600,12);sh(p+0x628,40);p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;}
  if(word(p+0x62c)&0x80000000u)put(p+0x250,word(p+0x250)|2u);
 }else{
  if(p[0x2f4]||p[0x2f5])return fail(frame,0x1b5b30,pc,GH_OBJSTEP_UNSUPPORTED);
  int hit=0;uint32_t at=0;
  gh_om_damage_status e=gh_om_check_damage_001b7380(&frame->damage_calls[0],&o->view,s->common.hitarea_created?&s->common.hitarea:NULL,frame->runtime.init->heat+0x10,policy,&hit,&at);
  if(e)return fail(frame,at?at:0x1b7380,pc,GH_OBJSTEP_CALLEE);
  if(hit)return fail(frame,0x1b5b5c,pc,GH_OBJSTEP_UNSUPPORTED);
  if(word(p+0x5b8)&1u)return fail(frame,0x1b5df8,pc,GH_OBJSTEP_UNSUPPORTED);
  if(!p[0x2f7]){
   gh_om_object *children[2];for(unsigned i=0;i<2;i++){gh_object_step_status e2=b5_child_at(frame,i,children+i,pc);if(e2)return e2;}
   float rot[3],matrix[16];memcpy(rot,p+0x100,12);
   if(gh_actor_matrix_rotation_00147728(rot,0,matrix,policy,&at))return fail(frame,at?at:0x147728,pc,GH_OBJSTEP_UNSUPPORTED);
   const uint32_t raw[]={0xbe2e147b,0x3e2e147b,0x3fbdc62a};float local[2];memcpy(local,raw,8);float y;memcpy(&y,raw+2,4);
   for(unsigned i=0;i<2;i++)if(children[i]){float world[3];
    for(unsigned axis=0;axis<3;axis++){world[axis]=add(add(mul(matrix[axis],local[i]),mul(matrix[4+axis],y)),mul(matrix[8+axis],0));world[axis]=add(world[axis],number(o->view.alias_f0+4*axis));}
    world[2]=add(world[2],.5f);uint8_t *c=children[i]->view.bytes;
    memcpy(c+0x100,p+0x100,12);put(c+0x5b8,word(c+0x5b8)|0x10u);memcpy(c+0x600,world,12);
   }
   p[0x2f7]=1;
  }
 }
 b5_opacity:
 /*1B5AFC and1B6A0C opacity precede the original common model tail. */
 if(!frame->opacity_complete){uint32_t at=0;
  gh_camera_status e=gh_game_object_opacity_002a87e8(&o->view,NULL,work,frame->environment_bound?&frame->environment:NULL,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&at);
  if(e)return fail(frame,at?at:0x2a87e8,pc,GH_OBJSTEP_UNSUPPORTED);frame->opacity_complete=1;}
 if(!o->runtime_created){
  if(frame->special_phase<1){s->finish=(gh_actor_finish_model_call){0};if(gh_actor_model_update_hierarchy_00149eb8(&s->common.model,policy))return fail(frame,s->common.model.frontier,pc,GH_OBJSTEP_CALLEE);frame->special_phase=1;}
  /* This invocation has no positive-blend or external-parent model. */
  if(gh_actor_finish_model_resume_0014a038(&s->finish,&s->common.model,policy))return fail(frame,s->common.model.frontier?s->common.model.frontier:0x14a038,pc,GH_OBJSTEP_CALLEE);
 }
 return GH_OBJSTEP_OK;
}

gh_object_step_status gh_om34f_button_action_001a4b90(gh_om_frame_state *s,uint32_t entry,uint32_t *pc)
{
 if(!s||!pc||!s->bound||!s->complete||!s->object||!s->factory||!s->runtime_bound||
  (entry!=0x1a4b90&&entry!=0x1a4bb0))return GH_OBJSTEP_ARGUMENT;
 void *registered=NULL;if(gh_room_object_lookup(s->factory->bindings.pools,s->handle,GH_ROOM_OBJECT_OM,s->factory,&registered)||registered!=s->object||
  !s->object->initialization||gh_om34f_registered_owner(&s->object->initialization->model,NULL)!=s->object)return GH_OBJSTEP_ARGUMENT;
 uint8_t *p=s->object->view.bytes;const unsigned opened=entry==0x1a4bb0;
 if(!s->lever_action_phase){if(p[0x762]==1||p[0x761]!=opened){*pc=0;return GH_OBJSTEP_OK;}
  s->lever_action_entry=entry;p[0x760]=1;s->lever_action_phase=1;
 }else if(s->lever_action_entry!=entry)return fail(s,entry,pc,GH_OBJSTEP_ARGUMENT);
 if(p[0x763]){if(!s->runtime.lever_event)return fail(s,0x2c39b0,pc,GH_OBJSTEP_UNSUPPORTED);
  gh_game_pl_camera *camera=NULL;gh_object_step_status e=s->runtime.lever_event(s->runtime.context,s->object,1,&camera,pc);if(e)return e;
  if(!camera)return GH_OBJSTEP_ARGUMENT;if(s->environment_bound)s->environment.camera=camera;}
 memset(p+0x2f4,0,4);p[0x2f4]=(uint8_t)(opened?2:1);s->lever_action_phase=0;s->lever_action_entry=0;*pc=0;return GH_OBJSTEP_OK;
}
static gh_object_step_status om34f_turn(gh_om_frame_state *s,uint32_t *pc)
{
 uint8_t *p=s->object->view.bytes;const unsigned mode=p[0x2f4];
 if(mode==3)return remove_object(s,pc);
 if((mode!=1&&mode!=2)||!s->runtime_bound||!s->runtime.init||!s->runtime.canonical_rate)return fail(s,0x1a4528,pc,GH_OBJSTEP_UNSUPPORTED);
 const unsigned close=mode==2;int16_t timer;memcpy(&timer,p+0x79c,2);
 if(p[0x2f5]==0){
  if(p[0x761]==(close?0:1)){if(close)memset(p+0x2f4,0,4);return GH_OBJSTEP_OK;}
  if(!s->special_phase){s->sub_motion=(gh_om_sub_binding){0};s->control_motion=(gh_om_sub_rotation_call){0};s->special_phase=1;}
  if(s->special_phase==1){float offset[3]={add(number(p+(close?0x798:0x794)),-number(p+(close?0x794:0x798))),0,0};
   if(gh_om_sub_init_rotation_001c6988(&s->sub_motion,p+0x600,GH_OM_SUB_BYTES,&s->object->initialization->model,0,12,offset,.2f,0,pc))return fail(s,*pc?*pc:0x1c6988,pc,GH_OBJSTEP_UNSUPPORTED);
   s->special_phase=2;}
  if(gh_om_sub_vibration_001c7d50(p+0x600,GH_OM_SUB_BYTES,3,3,4,0,4,pc))return fail(s,*pc?*pc:0x1c7d50,pc,GH_OBJSTEP_UNSUPPORTED);
  timer=7;p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;
 }
 if(p[0x2f5]==1){if(timer<0){
   if(!s->runtime.origin_sound)return fail(s,0x2cb8a0,pc,GH_OBJSTEP_UNSUPPORTED);
   gh_object_step_status e=s->runtime.origin_sound(s->runtime.context,2,0x85,pc);if(e)return e;
   p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;
  }timer=(int16_t)(timer-1);memcpy(p+0x79c,&timer,2);return GH_OBJSTEP_OK;}
 if(p[0x2f5]==2){int moving=0;
  if(gh_om_sub_rotation_move_001c3f38(&s->sub_motion,&s->control_motion,number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate,&s->runtime.init->random,&moving,pc))return fail(s,*pc?*pc:0x1c3f38,pc,GH_OBJSTEP_UNSUPPORTED);
  if(!moving){timer=15;memcpy(p+0x79c,&timer,2);p[0x761]=(uint8_t)!close;p[0x760]=0;p[0x2f5]=3;p[0x2f6]=p[0x2f7]=0;}return GH_OBJSTEP_OK;}
 if(p[0x2f5]==3){if(timer<0){if(p[0x763]){
    if(!s->runtime.lever_event)return fail(s,0x138d40,pc,GH_OBJSTEP_UNSUPPORTED);
    gh_game_pl_camera *camera=NULL;gh_object_step_status e=s->runtime.lever_event(s->runtime.context,s->object,0,&camera,pc);if(e)return e;
    if(!camera)return GH_OBJSTEP_ARGUMENT;if(s->environment_bound)s->environment.camera=camera;}
   memset(p+0x2f4,0,4);
  }timer=(int16_t)(timer-1);memcpy(p+0x79c,&timer,2);return GH_OBJSTEP_OK;}
 return GH_OBJSTEP_OK; /* Original switch default. */
}
static gh_object_step_status om35f_open(gh_om_frame_state *s,uint32_t *pc)
{
  uint8_t *p = s->object->view.bytes;
  const unsigned mode = p[0x2f4], close = mode == 2;
  const unsigned special = word(p + 0x778) != 0;
  if ((mode != 1 && mode != 2) || !s->runtime_bound || !s->runtime.init || !s->runtime.canonical_rate)
    return fail(s, close ? 0x1bd8c8 : 0x1bd780, pc, GH_OBJSTEP_ARGUMENT);
  /* Only original1BD780 calls room2:BA. 1BD8C8 itself is silent. */
  if (!close && !s->runtime.origin_sound)
    return fail(s, 0x1bd780, pc, GH_OBJSTEP_UNSUPPORTED);
  if (p[0x2f5] == 0) {
    if (close && !p[0x774]) {
      memset(p + 0x2f4, 0, 4);
      return GH_OBJSTEP_OK;
    }
    if (!close && p[0x774] == 1)
      return GH_OBJSTEP_OK;
    if (!s->special_phase) {
      s->sub_motion = (gh_om_sub_binding){0};
      s->control_motion = (gh_om_sub_rotation_call){0};
      s->special_phase = 1;
    }
    if (s->special_phase == 1) {
      const float height = number(p + 0x770);
      gh_actor_motion_status status;
      if (close ? !special : special) {
        /* 1BD810 special open has bounce0; 1BD910 ordinary close has
     * bounce .2. Both pass the original zero XYZ velocity and -.02 fall. */
        const float velocity[3] = {0, 0, 0};
        status = gh_om_sub_ballistic_init_parameters_001c6b68(
            &s->sub_motion, p + 0x610, GH_OM_SUB_BYTES, &s->object->initialization->model, velocity,
            -0x1.47ae14p-6f, -height, close ? 0x1.99999ap-3f : 0.0f, pc);
      } else {
        const float offset[3] = {0, height, 0};
        status = gh_om_sub_init_position_001c6898(&s->sub_motion, p + 0x610, GH_OM_SUB_BYTES,
                                                  &s->object->initialization->model, -1, 30, offset, .2f,
                                                  .2f, pc);
      }
      if (status)
        return fail(s, *pc ? *pc : 0x1c6b68, pc,
                    status == GH_ACTOR_MOTION_ARGUMENT ? GH_OBJSTEP_ARGUMENT : GH_OBJSTEP_UNSUPPORTED);
      s->special_phase = 2;
    }
    if (!close) {
      gh_object_step_status status = s->runtime.origin_sound(s->runtime.context, 2, 0xba, pc);
      if (status)
        return status;
    }
    p[0x2f5] = p[0x775] = 1;
    p[0x2f6] = p[0x2f7] = 0;
  }
  if (p[0x2f5] == 1) {
    int moving = 0;
    gh_actor_motion_status status;
    const float enemy_rate = number(s->runtime.init->enemies + 0x548), rate = *s->runtime.canonical_rate;
    if (p[0x612] == 2)
      status = gh_om_sub_ballistic_move_001c3f38(&s->sub_motion, &s->control_motion, enemy_rate, rate,
                                                 &moving, pc);
    else
      status = gh_om_sub_position_move_001c3f38(&s->sub_motion, &s->control_motion, enemy_rate, rate,
                                                &s->runtime.init->random, &moving, pc);
    if (status)
      return fail(s, *pc ? *pc : 0x1c3f38, pc,
                  status == GH_ACTOR_MOTION_ARGUMENT ? GH_OBJSTEP_ARGUMENT : GH_OBJSTEP_UNSUPPORTED);
    if (!moving) {
      p[0x774] = (uint8_t)!close;
      p[0x775] = 0;
      memset(p + 0x2f4, 0, 4);
    }
  }
 return GH_OBJSTEP_OK;
}
static gh_object_step_status om34f_move(gh_om_frame_state *s,uint32_t *frontier)
{
 uint8_t *p=s->object->view.bytes;const gh_om_init_state *state=common(s);
 if(p[0x2f4])return om34f_turn(s,frontier);
 if(!s->special_phase){
  if(!p[0x760]&&!p[0x762]){
   const gh_title_player_view *player=s->environment.current_player;
   if(!s->environment_bound||!s->environment.player_binding_known||!player||!player->bytes||player->size<0x108||!player->alias_f0)
    return fail(s,0x2db6b0,frontier,GH_OBJSTEP_ARGUMENT);
   const float height=fabsf(add(number(p+0x784),-number(player->alias_f0+4)));
   float squared;if(!isfinite(height)||!parent35c_distance(p+0x780,player->alias_f0,&squared))return fail(s,0x1f7e28,frontier,GH_OBJSTEP_UNSUPPORTED);
   if(height<2&&squared<2.25f){
    float from[3],origin[3];memcpy(from,player->alias_f0,12);memcpy(origin,p+0x780,12);origin[1]=from[1];
    int inside=0;uint32_t pc=0;
    if(gh_player_target_inside_arc_002da2d0(state->bindings->elf,state->bindings->elf_bytes,from,origin,
       number(player->bytes+0x104),0x1.4f1a6cp+0f,&inside,&pc))return fail(s,pc?pc:0x2da2d0,frontier,GH_OBJSTEP_UNSUPPORTED);
    if(inside){
     if(!s->runtime_bound||!s->runtime.action_buttons)return fail(s,0x1f7858,frontier,GH_OBJSTEP_UNSUPPORTED);
     const gh_action_set_request request={.priority=4,.life=p[0x761]?0x1f:0x1e,
       .callback_id=p[0x761]?0x1a4bb0:0x1a4b90,.argument=s->object};int emitted;unsigned index;
     if(gh_action_button_set_001f7858(s->runtime.action_buttons,&request,&emitted,&index,&pc))return fail(s,pc?pc:0x1f7858,frontier,GH_OBJSTEP_UNSUPPORTED);
    }
   }
  }
  s->special_phase=1;
 }
 if(s->special_phase==1){
  /* R0 always invokes1A4F38; linked-door state queries remain their exact
   * original boundary until that separately owned producer is restored. */
  if(word(p+0x790)){uint32_t pc=0;
   if(gh_om34f_sync_door_001a4f38(s->object,&pc))return fail(s,pc?pc:0x1a4f38,frontier,GH_OBJSTEP_UNSUPPORTED);
  }
  s->special_phase=2;
 }
 if(s->special_phase==2){
  float matrix[16],point[3],world[4];memcpy(matrix,p+0x80,64);memcpy(point,p+0x770,12);
  if(gh_scene_at_apply_world_001508d8(matrix,point,world))return fail(s,0x30a2b0,frontier,GH_OBJSTEP_UNSUPPORTED);
  world[1]=add(world[1],-1);if(!isfinite(world[1]))return fail(s,0x30a2b0,frontier,GH_OBJSTEP_UNSUPPORTED);
  memcpy(p+0x780,world,12);s->special_phase=3;
 }
 return GH_OBJSTEP_OK;
}

static const gh_om_factory *r101_cylinder_factory(const gh_actor_model *model,unsigned mode);

/* Original1B27A8 cold vertical domain. Keep real131E10 and132DA0
 * queries and the original displacement/drag order. No horizontal roll,
 * slope impulse, damage or sound-producing velocity is acknowledged here. */
/* 1B34E4 owns the request only during the actual 2CBA48 call. */
int gh_om3b0_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_om_factory *owner = NULL;
  const gh_om_object *o = gh_om3b0_registered_owner(m, &owner);
  if (!o || !m->work || m->work->room != 0x505 || !q || !owner)
    return 0;
  const gh_om_frame_state *f = ((const gh_om3b0_state *)o->initialization)->pending_frame;
  return f && f->bound && f->runtime_bound && f->object == o && f->factory == owner &&
         f->handle == o->handle && f->phase == 1 && f->entry == 0x1b2648 && f->om35e.phase == 4 &&
         !m->root.bytes[0x62d] && q == &f->break_sound && q->model == m && q->actor == &o->view &&
         q->bank == 2 && q->program == 0x71 && !q->part && !q->other_actor && !q->argument7 &&
         !q->argument8 && !q->sequence_owner;
}

static gh_object_step_status om3b0_cold_001b27a8(gh_om_frame_state *s,gh_static_transform_policy policy,uint32_t *f)
{
 gh_om_init_state *c=common(s);uint8_t *p=s->object->view.bytes;uint8_t *world=s->object->view.alias_f0;
 if(policy!=GH_STATIC_BINARY32_REFERENCE||!s->runtime_bound||!s->runtime.init||s->runtime.init!=c->bindings->init||
    !s->runtime.canonical_rate||!s->runtime.scene_tables||!world)return fail(s,0x1b27a8,f,GH_OBJSTEP_ARGUMENT);
 const float rate=mul(mul(number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate),*s->runtime.canonical_rate);
 if(!isfinite(rate)||rate<0)return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
 if(!s->om35e.phase)s->runtime_rate=rate;
 else if(memcmp(&s->runtime_rate,&rate,4))return fail(s,0x1b27f8,f,GH_OBJSTEP_ARGUMENT);
 const gh_actor_part *root;if(gh_actor_model_part_at(&c->model,0,&root))return fail(s,0x14bfe0,f,GH_OBJSTEP_UNSUPPORTED);
 uint32_t pc=0;
 if(!s->om35e.phase){
  if(word(p+0x600))return fail(s,0x1b2820,f,GH_OBJSTEP_UNSUPPORTED);
  if(p[0x62c])return fail(s,0x1b2820,f,GH_OBJSTEP_UNSUPPORTED);
  for(unsigned i=0;i<3;i++)if(!isfinite(number(p+0x610+i*4)))return fail(s,0x1b27a8,f,GH_OBJSTEP_UNSUPPORTED);
  if(word(p+0x620)!=0x3fe66666||word(p+0x628)!=0x3d1374bc||!isfinite(number(p+0x614)))
   return fail(s,0x1b2e04,f,GH_OBJSTEP_UNSUPPORTED);
  memcpy(s->om35e.floor.old,world,12);memcpy(s->om35e.floor.current,p+0x610,12);
  for(unsigned k=0;k<3;k++)if(!isfinite(s->om35e.floor.old[k]))return fail(s,0x131e10,f,GH_OBJSTEP_UNSUPPORTED);
  s->om35e.phase=1;
 }
 if(s->om35e.phase==1){
  const float *old=s->om35e.floor.old;float hit_position[4]={0},normal[4]={0};int hit=0;
  gh_scene_ray_request ray={.from={old[0],add(old[1],1),old[2],1},
   .to={old[0],add(old[1],-0.01f),old[2],1},.mask=2,.segmented=1,
   .hit_position=hit_position,.hit_normal=normal};
  if(gh_scene_ray_query_00131e10(s->runtime.scene_tables,&ray,&hit,&pc))return fail(s,pc?pc:0x131e10,f,GH_OBJSTEP_UNSUPPORTED);
  float position[3],velocity[3];memcpy(position,old,12);memcpy(velocity,s->om35e.floor.current,12);
  if(hit){
   position[1]=hit_position[1];
   float side[3]={-normal[2],0,normal[0]},length=sqrtf(add(mul(side[0],side[0]),mul(side[2],side[2])));
   if(length>0){const float inv=1/length;side[0]=mul(side[0],inv);side[2]=mul(side[2],inv);}
   float tangent[3]={mul(-side[2],normal[1]),add(mul(side[2],normal[0]),-mul(side[0],normal[2])),mul(side[0],normal[1])};
   length=sqrtf(add(add(mul(tangent[0],tangent[0]),mul(tangent[1],tangent[1])),mul(tangent[2],tangent[2])));
   if(length>0){const float inv=1/length;for(unsigned i=0;i<3;i++)tangent[i]=mul(tangent[i],inv);}
   const float pull=mul(mul(normal[1]<0?0:normal[1],-0.02f),0.3f);
   for(unsigned i=0;i<3;i++)velocity[i]=add(velocity[i],mul(mul(tangent[i],pull),rate));
  }else velocity[1]=add(velocity[1],mul(rate,-0.02f));
  const float square=add(add(mul(velocity[0],velocity[0]),mul(velocity[1],velocity[1])),mul(velocity[2],velocity[2])),maximum=number(p+0x620);
  if(!isfinite(square))return fail(s,0x1b2e04,f,GH_OBJSTEP_UNSUPPORTED);
  if(mul(maximum,maximum)<square){const float factor=maximum/sqrtf(square);for(unsigned i=0;i<3;i++)velocity[i]=mul(velocity[i],factor);}
  for(unsigned i=0;i<3;i++){position[i]=add(position[i],mul(velocity[i],rate));velocity[i]=add(velocity[i],-mul(mul(velocity[i],number(p+0x628)),rate));
   if(!isfinite(position[i])||!isfinite(velocity[i]))return fail(s,0x1b2e78,f,GH_OBJSTEP_UNSUPPORTED);}
  memcpy(world,position,12);memcpy(p+0x610,velocity,12);s->om35e.phase=2;
 }
 if(s->om35e.phase==2){
  const gh_player_terrain_bindings terrain={.tables=s->runtime.scene_tables,.actor=&s->object->view,
   .sphere_query=gh_terrain_sphere_query_001321d8,.sphere_context=&s->om35e.sphere};
  s->om35e.sphere.work=s->factory->bindings.work;int hit=0;
  if(gh_player_terrain_wall_00132da0(&s->om35e.wall,&terrain,1.75f,0,s->om35e.wall_position,NULL,0,NULL,&hit,&pc))
   return fail(s,pc?pc:0x132da0,f,GH_OBJSTEP_UNSUPPORTED);
  if(hit){
   float v[3];memcpy(v,p+0x610,12);const float length=sqrtf(add(add(mul(v[0],v[0]),mul(v[1],v[1])),mul(v[2],v[2])));
   if(length>0x1p-23f){
    float direction[3],normal[4]={0};for(unsigned i=0;i<3;i++)direction[i]=mul(v[i],1/length);
    gh_scene_ray_request ray={.mask=1,.segmented=1,.hit_normal=normal};
    for(unsigned i=0;i<3;i++){const float y=i==1?1.75f:0;ray.from[i]=add(number(p+0x490+i*4),y);ray.to[i]=add(add(number(p+0x490+i*4),mul(mul(direction[i],1.75f),2)),y);}ray.from[3]=ray.to[3]=1;
    int bounce=0;if(gh_scene_ray_query_00131e10(s->runtime.scene_tables,&ray,&bounce,&pc))return fail(s,pc?pc:0x131e10,f,GH_OBJSTEP_UNSUPPORTED);
    if(bounce){const float dot=add(add(mul(direction[0],-normal[0]),mul(direction[1],-normal[1])),mul(direction[2],-normal[2]));
     float angle,cosine;const uint32_t angle_bits=0x3f060a92;memcpy(&angle,&angle_bits,4);
     if(gh_id_cos_reference_001f7fb8(angle,&cosine))return fail(s,0x1f7fb8,f,GH_OBJSTEP_UNSUPPORTED);
     if(dot<cosine){for(unsigned i=0;i<3;i++)v[i]=mul(mul(add(direction[i],-mul(mul(normal[i],2),dot)),length),number(p+0x624));memcpy(p+0x610,v,12);}
    }
   }
   memcpy(world,s->om35e.wall_position,4);memcpy(world+8,s->om35e.wall_position+2,4);
  }
  s->om35e.phase=3;
 }
 if(s->om35e.phase==3){
  if(!s->runtime.fragment_atan_coeff)return fail(s,0x1f8180,f,GH_OBJSTEP_ARGUMENT);
  float angle[3],delta[3],result[3];memcpy(angle,root->bytes+0x100,12);
  for(unsigned i=0;i<3;i++)delta[i]=add(number(world+i*4),-number(p+0x490+i*4));
  if(gh_actor_roll_euler_0015a590(angle,delta,1.75f,s->runtime.fragment_atan_coeff,result,policy,&pc))
   return fail(s,pc?pc:0x15a590,f,GH_OBJSTEP_UNSUPPORTED);
  memcpy(root->bytes+0x100,result,12);s->om35e.phase=4;
 }
 if(s->om35e.phase==4){
  float speed[3];memcpy(speed,p+0x610,12);const float square=add(add(mul(speed[0],speed[0]),mul(speed[1],speed[1])),mul(speed[2],speed[2]));
  const uint32_t threshold_bits=0x3c23d70b;float threshold;memcpy(&threshold,&threshold_bits,4);
  /* 1B3454 compares squared speed. The slow edge leaves the old
   * handle in +630 and clears +62D even if no stop was accepted. */
  if (p[0x62d]) {
    if (square < threshold) {
      const uint32_t handle = word(p + 0x630);
      if (handle) {
        if (!s->runtime.fade_sound)
          return fail(s, 0x2cbc20, f, GH_OBJSTEP_UNSUPPORTED);
        gh_object_step_status status = s->runtime.fade_sound(s->runtime.context, handle, 30, &pc);
        if (status)
          return fail(s, pc ? pc : 0x2cbc20, f, status);
      }
      p[0x62d] = 0;
    }
  } else if (threshold <= square) {
    if (!s->runtime.break_sound || !c->model.work || c->model.work->room != 0x505)
      return fail(s, 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
    gh_om3b0_state *roller = (gh_om3b0_state *)s->object->initialization;
    if (roller->pending_frame)
      return fail(s, 0x1b34e4, f, GH_OBJSTEP_ARGUMENT);
    s->break_sound = (gh_motion_sound_request){
        .model = &c->model, .actor = &s->object->view, .bank = 2, .program = 0x71};
    uint32_t handle = 0;
    roller->pending_frame = s;
    gh_actor_motion_status status =
        s->runtime.break_sound(s->runtime.context, &s->break_sound, &handle, &pc);
    roller->pending_frame = NULL;
    if (status)
      return fail(s, pc ? pc : 0x2cba48, f,
                  status == GH_ACTOR_MOTION_UNSUPPORTED ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_CALLEE);
    s->break_sound = (gh_motion_sound_request){0};
    put(p + 0x630, handle);
    p[0x62d] = 1;
  }
  s->om35e.phase=5;
 }
 return GH_OBJSTEP_OK;
}

#include "game_om_frame_35e.inc"

/* cOm71 state and physics, before the inherited1B76D8 tail. */
static gh_object_step_status chihuahua_move(gh_om_frame_state*s,const gh_boot_work*w,gh_static_transform_policy policy,uint32_t*f)
{
 gh_om371_state*dog=(gh_om371_state*)s->object->initialization;gh_om_init_state*c=&dog->common;uint8_t*p=s->object->view.bytes;uint32_t pc=0;

 if(!s->runtime_bound||!s->runtime.canonical_rate||!s->runtime.init||s->runtime.init!=c->bindings->init||s->runtime.solids!=c->bindings->solids||!s->runtime.scene_tables)return fail(s,0x1b1c78,f,GH_OBJSTEP_UNSUPPORTED);
 if(!s->special_phase){
   if (p[0x2f4] > 2)
     return fail(s, 0x1b1c98, f, GH_OBJSTEP_UNSUPPORTED);
   if (p[0x2f4] == 2) {
     /* State1B1EE0 calls1B79B0, then rejoins the same physics/sequence
    * and inherited1B76D8 tail. Physical retirement remains later. */
     const gh_object_step_status status = remove_object(s, f);
     if (status)
       return status;
     s->special_phase = 5;
   } else if (!p[0x2f4]) {
     if (dog->default_wait.complete)
       dog->default_wait = (gh_actor_motion_call){0};
     const gh_actor_motion_bindings b = {.model = &c->model,
                                         .work = c->bindings->work,
                                         .resource = s->object->resource.bytes,
                                         .resource_bytes = s->object->resource.file_extent,
                                         .effect = s->runtime.release_effect,
                                         .context = s->runtime.context,
                                         .ik_globals = s->runtime.ik_globals};
     if (gh_om371_wait_001b1f00(s->object, &dog->default_wait, &b, &pc))
       return fail(s, pc ? pc : 0x1b1f00, f, GH_OBJSTEP_UNSUPPORTED);
     p[0x2f4] = 1;
     s->special_phase = 5;
   } else {
     put(p + 0x600, word(p + 0x600) & ~0x100u);
     s->special_phase = 1;
   }
 }
 if(s->special_phase==1){
  int ended=0;if(gh_actor_motion_step_00157c18(&dog->motion,*s->runtime.canonical_rate,policy,&ended,&pc))return fail(s,pc?pc:0x157c18,f,GH_OBJSTEP_UNSUPPORTED);
  s->special_phase=ended?2:3;
 }
 if(s->special_phase==2){
   if (word(p + 0x600) & 8u) {
     put(p + 0x600, word(p + 0x600) & ~8u);
     dog->loop_run = (gh_actor_motion_call){0};
     s->special_phase = 9;
   } else {
     put(p + 0x600, word(p + 0x600) | 0x100u);
     s->special_phase = 3;
   }
 }
 if (s->special_phase == 9) {
   /* Original1B1E80->1B1F58 is another real Run invocation. Only R305
   * omits its SEQ; R000 retains authored CORE54 at frames8 and17. */
   const gh_actor_motion_bindings b = dog->motion.b;
   if (gh_om371_set_motion(s->object, &dog->loop_run, &b, 0x1b1f58, &pc))
     return fail(s, pc ? pc : 0x1b1f58, f, GH_OBJSTEP_UNSUPPORTED);
   put(p + 0x600, word(p + 0x600) | 0x100u);
   s->special_phase = 3;
 }
 if(s->special_phase==3){
  if(gh_player_root_rotation_0014f9f0(&s->object->view,w,policy,&pc))return fail(s,pc?pc:0x14f9f0,f,GH_OBJSTEP_UNSUPPORTED);s->special_phase=4;
 }
 if(s->special_phase==4){
  /* State0 never invokes the state's root-motion calls. */
  if(!(word(p+0x600)&0x80u)&&gh_player_root_translation_0014f928(&s->object->view,w,policy,&pc))return fail(s,pc?pc:0x14f928,f,GH_OBJSTEP_UNSUPPORTED);
  s->special_phase=5;
 }
 if(s->special_phase==5){int hit;
  if((word(p+0x600)&0x40u)&&gh_collision_solid_step_resume_001348e8(s->runtime.solids,&s->object->view,policy,&s->solid_frame,&hit,&pc))return fail(s,pc?pc:0x1348e8,f,GH_OBJSTEP_UNSUPPORTED);
  s->special_phase=6;
 }
 const gh_player_terrain_bindings terrain={.tables=s->runtime.scene_tables,.actor=&s->object->view,.sphere_query=gh_terrain_sphere_query_001321d8,.sphere_context=&s->om35e.sphere};
 if(s->special_phase==6){int hit=0;s->om35e.sphere.work=s->factory->bindings.work;
  if((word(p+0x600)&0x20u)&&gh_player_terrain_wall_00132da0(&s->om35e.wall,&terrain,.3f,0,s->om35e.wall_position,NULL,0,NULL,&hit,&pc))return fail(s,pc?pc:0x132da0,f,GH_OBJSTEP_UNSUPPORTED);
  if(hit){memcpy(s->object->view.alias_f0,s->om35e.wall_position,4);memcpy(s->object->view.alias_f0+8,s->om35e.wall_position+2,4);}s->special_phase=7;
 }
 if(s->special_phase==7){int hit=0;
  if((word(p+0x600)&0x10u)&&gh_player_terrain_floor_001329c0(&s->om35e.floor,&terrain,20,s->om35e.floor_position,NULL,NULL,&hit,&pc))return fail(s,pc?pc:0x1329c0,f,GH_OBJSTEP_UNSUPPORTED);
  if(hit)memcpy(s->object->view.alias_f0+4,s->om35e.floor_position+1,4);s->special_phase=8;
 }
 if (s->special_phase == 8 && half(p + 0x3ae)) {
   gh_effect_create_call *call = &s->activation_effect;
   if (!s->runtime.create_effect || half(p + 0x3ae) != 1)
     return fail(s, 0x14fb48, f, GH_OBJSTEP_UNSUPPORTED);
   if (!call->active || call->complete) {
     const gh_effect_create_request request = {.bank = p[0x3b0],
                                               .index = p[0x3b1],
                                               .actor = &s->object->view,
                                               .mode = (int32_t)word(p + 0x3b4),
                                               .selector = -1};
     if (gh_effect_create_begin(call, &request))
       return fail(s, 0x306528, f, GH_OBJSTEP_ARGUMENT);
     call->configuration_model = &c->model;
     call->configuration_nested_scale = word(p + 0x114);
   }
   dog->pending_frame = s;
   if (!gh_om371_sequence_effect_request(&c->model, call)) {
     dog->pending_frame = NULL;
     return fail(s, 0x14fb48, f, GH_OBJSTEP_UNSUPPORTED);
   }
   gh_object_step_status status = s->runtime.create_effect(s->runtime.context, call, &c->model, &pc);
   dog->pending_frame = NULL;
   if (status || !call->complete)
     return fail(s, pc ? pc : 0x306528, f, status ? status : GH_OBJSTEP_CALLEE);
   s->special_phase = 10;
 }
 return GH_OBJSTEP_OK;
}

/* R404 cOm1F state1 through its original first impact request. Each
 * completed method runs194558, then the SAME solid and base model tails. */
static gh_object_step_status om31f_direct_sound(gh_om_frame_state *f,unsigned program,uint32_t site,uint32_t *result,uint32_t *pc)
{
 gh_om31f_state *s=(gh_om31f_state *)f->object->initialization;
 const gh_actor_part *part=NULL;if(gh_actor_model_part_at(&s->common.model,1,&part))return fail(f,0x14bfe0,pc,GH_OBJSTEP_UNSUPPORTED);
 if(!s->direct_sound_active){s->direct_sound=(gh_motion_sound_request){.model=&s->common.model,
   .actor=&f->object->view,.part=part,.bank=2,.program=(int16_t)program};s->direct_sound_site=site;s->direct_sound_active=1;}
 if(s->direct_sound.program!=(int16_t)program||s->direct_sound_site!=site||
    !gh_om31f_direct_sound_request(&s->common.model,&s->direct_sound))return fail(f,0x2cba48,pc,GH_OBJSTEP_ARGUMENT);
 if(!f->runtime.break_sound)return fail(f,0x2cba48,pc,GH_OBJSTEP_UNSUPPORTED);
 uint32_t handle=0,at=0;const gh_actor_motion_status e=f->runtime.break_sound(f->runtime.context,&s->direct_sound,&handle,&at);
 if(e)return fail(f,at?at:0x2cba48,pc,e==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
 s->direct_sound_active=0;if(result)*result=handle;return GH_OBJSTEP_OK;
}
static gh_object_step_status om31f_start_sound(gh_om_frame_state *f,uint32_t *pc)
{
 uint32_t handle=0;const gh_object_step_status e=om31f_direct_sound(f,0xb5,0x194994,&handle,pc);
 if(!e)put(f->object->view.bytes+0xb20,handle);return e;
}
static float om31f_track_axis(float position,float target,float speed)
{
 const float delta=add(position,-target),square=mul(delta,delta);
 const float step=square>number((const uint8_t *)&(uint32_t){0x3efae147})?speed:square>.25f?mul(speed,.25f):0;
 if(target<position)position=add(position,-step);
 if(position<target)position=add(position,step);
 return position;
}
static gh_object_step_status om31f_horizontal(gh_om_frame_state *f,uint32_t *pc)
{
 gh_om31f_state *s=(gh_om31f_state *)f->object->initialization;uint8_t *p=f->object->view.bytes;
 const gh_actor_part *part;const gh_title_player_view *player=f->environment.current_player;
 if(!f->environment_bound||!f->environment.player_binding_known||!player||!player->bytes||!player->alias_f0||
    gh_actor_model_part_at(&s->common.model,1,&part)||!part->alias_f0||!f->object->view.alias_f0)
  return fail(f,0x2db6b0,pc,GH_OBJSTEP_UNSUPPORTED);
 float current[3],target[3];memcpy(current,part->alias_f0,12);memcpy(target,player->alias_f0,12);
 const float xmin=number(p+0xaf8),xmax=number(p+0xafc),zmin=number(p+0xb00),zmax=number(p+0xb04);
 const float speed=mul(mul(number(f->runtime.init->enemies+0x548),*f->runtime.canonical_rate),0x1.eb851ep-5f);
 if(!isfinite(speed)||!isfinite(xmin)||!isfinite(xmax)||!isfinite(zmin)||!isfinite(zmax)||xmin>xmax||zmin>zmax)
  return fail(f,0x292f50,pc,GH_OBJSTEP_UNSUPPORTED);
 for(unsigned i=0;i<3;i++)if(!isfinite(current[i])||!isfinite(target[i]))return fail(f,0x1947c8,pc,GH_OBJSTEP_UNSUPPORTED);
 if(target[0]<add(xmin,-1)||target[0]>add(xmax,1)||target[2]<add(zmin,-1)||target[2]>add(zmax,1))memcpy(target,p+0xb10,12);
 const unsigned step=p[0x2f6];
 if(!step){if(!word(p+0xb20)){gh_object_step_status e=om31f_start_sound(f,pc);if(e)return e;}
  sh(p+0xaf0,30);p[0x2f6]=1;p[0x2f7]=0;}
 if(step<=1){const uint16_t timer=(uint16_t)(half(p+0xaf0)-1u);sh(p+0xaf0,timer);
  if(timer&0x8000u){sh(p+0xaf0,90);p[0x2f6]=2;p[0x2f7]=0;}
 }else if(step==2){
  current[0]=om31f_track_axis(current[0],target[0],speed);current[2]=om31f_track_axis(current[2],target[2],speed);
  const float dx=add(current[0],-target[0]),dz=add(current[2],-target[2]);
  if(add(mul(dx,dx),mul(dz,dz))<0x1.f5c28ep-2f){p[0xaf2]=p[0x2f5];p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;}
  const uint16_t timer=(uint16_t)(half(p+0xaf0)-1u);sh(p+0xaf0,timer);
  if(timer&0x8000u){p[0xaf2]=p[0x2f5];p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;}
 }else return fail(f,0x1947c8,pc,GH_OBJSTEP_UNSUPPORTED);
 current[0]=current[0]<xmin?xmin:current[0]>xmax?xmax:current[0];
 current[2]=current[2]<zmin?zmin:current[2]>zmax?zmax:current[2];
 memcpy(part->alias_f0,current,12);memcpy(f->object->view.alias_f0+8,current+2,4);
 return GH_OBJSTEP_OK;
}
static gh_object_step_status om31f_press_action(gh_om_frame_state *f,uint32_t *pc)
{
 gh_om31f_state *s=(gh_om31f_state *)f->object->initialization;uint8_t *p=f->object->view.bytes;
 const gh_actor_part *part;if(gh_actor_model_part_at(&s->common.model,2,&part)||!part->alias_d0)return fail(f,0x14bfe0,pc,GH_OBJSTEP_UNSUPPORTED);
 /* Stages7/8 and3/9 retain the real effect/sound calls across failures. */
 if(!f->special_phase){const unsigned step=p[0x2f6];
  if(step<=1){
   if(!step){memcpy(p+0xb08,part->alias_d0+4,4);sh(p+0xaf0,30);p[0x2f6]=1;p[0xaf3]=p[0x2f7]=0;s->cycle_effect=(gh_effect_create_call){0};}
   uint32_t draw;if(gh_game_mt_next_0030f348(&f->runtime.init->random,&draw))return fail(f,0x31d020,pc,GH_OBJSTEP_UNSUPPORTED);
   const uint32_t bits=gh_frame_jitter_bits_0031d020_word(draw);
   const float y=add(number(p+0xb08),mul(number((const uint8_t *)&bits),0x1.99999ap-5f));
   memcpy(part->alias_d0+4,&y,4);const uint16_t timer=(uint16_t)(half(p+0xaf0)-1u);sh(p+0xaf0,timer);
   if(!(timer&0x8000u))return GH_OBJSTEP_OK;
   memcpy(part->alias_d0+4,p+0xb08,4);f->special_phase=1;
  }else if(step==2||step==4){uint32_t at=0;
   if(s->press_motion.stage!=2||s->press_motion.model!=&s->common.model||s->press_motion.record!=p+0x990||s->press_motion.part_index!=2)
    return fail(f,0x1c3f38,pc,GH_OBJSTEP_ARGUMENT);
   if(gh_om_sub_step_001c3fc0(p+0x990,GH_OM_SUB_BYTES,number(f->runtime.init->enemies+0x548),*f->runtime.canonical_rate,
       &f->runtime.init->random,&s->press_output,&at))return fail(f,at?at:0x1c3fc0,pc,GH_OBJSTEP_UNSUPPORTED);
   s->press_applied=0;f->special_phase=4;
  }else if(step==3){const uint16_t timer=(uint16_t)(half(p+0xaf0)-1u);sh(p+0xaf0,timer);
   if(timer&0x8000u){put(p+0x9c0,0x41f00000);f->special_phase=3;}else f->special_phase=6;
  }else if(step==5){if(p[0xaf2]>2)return fail(f,0x19501c,pc,GH_OBJSTEP_UNSUPPORTED);
   p[0x2f5]=p[0xaf2];p[0x2f6]=p[0x2f7]=0;f->special_phase=6;
  }else return fail(f,0x194d10,pc,GH_OBJSTEP_UNSUPPORTED);
 }
 if(f->special_phase==1){uint32_t at=0;
  if(s->attack_created&&gh_hitarea_object_set_active_timed_001fd718(&s->attack,1,7,&at))return fail(f,at?at:0x1fd718,pc,GH_OBJSTEP_CALLEE);
  s->press_motion=(gh_om_sub_binding){0};f->special_phase=2;
 }
 if(f->special_phase==2){uint32_t at=0;const float offset[]={0,-0x1.228f5cp+1f,0};
  if(gh_om_sub_init_position_001c6898(&s->press_motion,p+0x990,GH_OM_SUB_BYTES,&s->common.model,2,7,offset,.2f,0,&at))
   return fail(f,at?at:0x1c6898,pc,GH_OBJSTEP_UNSUPPORTED);
  p[0xaf3]=1;p[0x2f6]=2;p[0x2f7]=0;f->special_phase=6;
 }
 if(f->special_phase==3){uint32_t at=0;float initial[3];
  if(gh_om_sub_reverse_001c7ca0(p+0x990,GH_OM_SUB_BYTES,1,initial,&at))return fail(f,at?at:0x1c7ca0,pc,GH_OBJSTEP_UNSUPPORTED);
  f->special_phase=9;
 }
 if(f->special_phase==4){uint32_t at=0;
  while(s->press_applied<s->press_output.count){const unsigned i=s->press_applied;
   if(gh_om_sub_apply_translation(&s->press_motion,s->press_output.value[i],s->press_output.relative[i],0,&at))
    return fail(f,at?at:0x1c7310,pc,GH_OBJSTEP_UNSUPPORTED);
   s->press_applied++;
  }
  f->special_phase=5;
 }
 if(f->special_phase==5){
  if(gh_actor_model_update_hierarchy_00149eb8(&s->common.model,GH_STATIC_BINARY32_REFERENCE))return fail(f,0x149eb8,pc,GH_OBJSTEP_CALLEE);
  if(!s->press_output.moving&&p[0x2f6]==2){
   if(!s->cycle_effect.active){const gh_effect_create_request request={0x177,1,&f->object->view,0,-1};
    if(gh_effect_create_begin(&s->cycle_effect,&request))return fail(f,0x306528,pc,GH_OBJSTEP_ARGUMENT);}
   f->special_phase=7;
  }else{
   if(!s->press_output.moving){p[0xaf3]=0;p[0x2f6]=5;p[0x2f7]=0;}
   f->special_phase=6;
  }
 }
 if(f->special_phase==7){uint32_t at=0;
  if(!f->runtime.create_effect)return fail(f,0x306528,pc,GH_OBJSTEP_UNSUPPORTED);
  const gh_object_step_status e=f->runtime.create_effect(f->runtime.context,&s->cycle_effect,&s->common.model,&at);
  if(e)return fail(f,at?at:0x306528,pc,e);
  if(!s->cycle_effect.complete)return fail(f,0x306528,pc,GH_OBJSTEP_CALLEE);
  f->special_phase=8;
 }
 if(f->special_phase==8){gh_object_step_status e=om31f_direct_sound(f,0xb6,0x194f58,NULL,pc);if(e)return e;
  sh(p+0xaf0,60);p[0x2f6]=3;f->special_phase=6;
 }
 if(f->special_phase==9){gh_object_step_status e=om31f_direct_sound(f,0xb7,0x194fe4,NULL,pc);if(e)return e;
  p[0x2f6]=4;p[0x2f7]=0;f->special_phase=6;
 }
 if(f->special_phase==6&&p[0xaf3]==1){gh_object_step_status e=r201_object_prompt(f,mul(0x1.266666p+1f,0x1.266666p+1f),pc);if(e)return e;}
 return GH_OBJSTEP_OK;
}
static gh_object_step_status om31f_state1(gh_om_frame_state *f,gh_static_transform_policy policy,uint32_t *pc)
{
 gh_om31f_state *s=(gh_om31f_state *)f->object->initialization;uint8_t *p=f->object->view.bytes;
 if(!f->runtime_bound||!f->runtime.init||f->runtime.init!=s->common.bindings->init||!f->runtime.canonical_rate||
    f->runtime.solids!=s->common.bindings->solids)return fail(f,0x1946e0,pc,GH_OBJSTEP_ARGUMENT);
 if(f->special_phase<10){
  gh_object_step_status e;
  if(p[0x2f5]==0)e=om31f_horizontal(f,pc);
  else if(p[0x2f5]==1){
   if(p[0x2f6]>1)return fail(f,0x194cb0,pc,GH_OBJSTEP_UNSUPPORTED);
   if(!p[0x2f6]){sh(p+0xaf0,0);p[0x2f6]=1;p[0x2f7]=0;}
   const uint16_t timer=(uint16_t)(half(p+0xaf0)-1u);sh(p+0xaf0,timer);
   if(timer&0x8000u){p[0xaf2]=p[0x2f5];p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;}e=GH_OBJSTEP_OK;
  }else if(p[0x2f5]==2)e=om31f_press_action(f,pc);
  else return fail(f,0x1946e0,pc,GH_OBJSTEP_UNSUPPORTED);
  if(e)return e;f->special_phase=10;
 }
 if(f->special_phase==10){
  /* 194558 only queries the outgoing hit area when canonical Heat is active. */
  if(s->attack_created&&f->runtime.init->heat[0x10])return fail(f,0x1fdd38,pc,GH_OBJSTEP_UNSUPPORTED);
  int hit=0;uint32_t at=0;
  if(gh_om_check_damage_001b7380(&f->damage_calls[0],&f->object->view,s->common.hitarea_created?&s->common.hitarea:NULL,
      f->runtime.init->heat+0x10,policy,&hit,&at))return fail(f,at?at:0x1b7380,pc,GH_OBJSTEP_UNSUPPORTED);
  if(hit){if((int16_t)half(p+0x54a)<=0){put(p+0x2f4,2);put(p+0x5b0,word(p+0x5b0)|1u);}
   else return fail(f,0x2cba48,pc,GH_OBJSTEP_UNSUPPORTED); /* original part1 2:8C pending recovery */}
  f->special_phase=11;
 }
 if(f->special_phase==11){if(word(p+0xaf4)){put(p+0xaf4,word(p+0xaf4)-1u);f->special_phase=12;}else f->special_phase=13;}
 if(f->special_phase==12){const uint32_t gb=!word(p+0xaf4)||(word(p+0xaf4)&1u)?0x3f800000u:0;
  for(unsigned i=0;i<s->common.model.script.mesh_count;i++){const gh_actor_node_packets *node;
   if(gh_actor_model_packet_at(&s->common.model,i,&node))return fail(f,0x1b71a0,pc,GH_OBJSTEP_CALLEE);
   if(node->node[0x40c]==2){put(node->node+0x3a0,0x3f800000);put(node->node+0x3a4,gb);put(node->node+0x3a8,gb);}}
  f->special_phase=13;
 }
 if(f->special_phase==13){int hit=0;uint32_t at=0;
  if(gh_collision_solid_step_resume_001348e8(f->runtime.solids,&f->object->view,policy,&f->solid_frame,&hit,&at))return fail(f,at?at:0x1348e8,pc,GH_OBJSTEP_CALLEE);
  f->special_phase=14;
 }
 return GH_OBJSTEP_OK;
}

/* Actual17D798/17E058. VU arithmetic is XYZ-only and the thresholds are
 * squared XZ distances, including for actors above/below the platform. */
static int ol21_near(const gh_title_player_view *platform,const gh_title_player_view *actor,float limit)
{
 const float dx=add(number(platform->alias_f0),-number(actor->alias_f0));
 const float dz=add(number(platform->alias_f0+8),-number(actor->alias_f0+8));
 return add(mul(dx,dx),mul(dz,dz))<=limit;
}
static gh_object_step_status ol21_move(gh_om_frame_state*s,uint32_t*pc)
{
 uint8_t*p=s->object->view.bytes;const gh_title_player_view*platform=&s->object->view;
 const gh_title_player_view*player=s->environment.current_player;
 if(gh_ol21_registered_owner(&s->object->initialization->model,NULL)!=s->object)
  return fail(s,0x17d6b0,pc,GH_OBJSTEP_ARGUMENT);
 if(!s->runtime_bound||!s->runtime.init||!s->runtime.canonical_rate)
  return fail(s,0x292f50,pc,GH_OBJSTEP_UNSUPPORTED);
 if(!s->environment_bound||!s->environment.player_binding_known||!player||!player->bytes||
    player->size<0x15f8||!player->alias_f0||word(player->bytes+0x214)!=player->original_vtable214)
  return fail(s,0x2db6b0,pc,GH_OBJSTEP_UNSUPPORTED);
 const float rate=mul(number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate);
 if(!isfinite(rate)||rate<0)return fail(s,0x292f50,pc,GH_OBJSTEP_ARGUMENT);
 if(!s->special_phase){
  for(unsigned k=0;k<3;k++)if(!isfinite(number(platform->alias_f0+4*k))||!isfinite(number(player->alias_f0+4*k))||
     !isfinite(number(p+0x640+4*k)))return fail(s,0x17d798,pc,GH_OBJSTEP_ARGUMENT);
  s->ol21.player=player;
  memset(s->ol21.delta,0,sizeof(s->ol21.delta));s->ol21.cursor=0;s->runtime_rate=rate;
  if(!p[0x2f5]){
   for(unsigned k=0;k<3;k++){s->ol21.delta[k]=mul(number(p+0x640+k*4),rate);
    const float value=add(number(platform->alias_f0+k*4),s->ol21.delta[k]);memcpy(platform->alias_f0+k*4,&value,4);}
   const float x=number(platform->alias_f0);
   if(x<=number(p+0x620)||number(p+0x630)<=x){put(p+0x640,word(p+0x640)^0x80000000u);put(p+0x648,word(p+0x648)^0x80000000u);}
   float timer=add(number(p+0x604),-rate);memcpy(p+0x604,&timer,4);
   if(timer<=0&&fabsf(add(number(p+0x610),-add(x,number(p+0x640))))<=fabsf(number(p+0x640))){p[0x2f5]=1;put(p+0x604,0x42700000);}
  }else if(p[0x2f5]==1){const float timer=add(number(p+0x604),-rate);memcpy(p+0x604,&timer,4);
   if(timer<=0){p[0x2f5]=0;put(p+0x604,0x42700000);}}
  s->special_phase=1;
 }else if(s->ol21.player!=player||memcmp(&s->runtime_rate,&rate,4))return fail(s,0x292f50,pc,GH_OBJSTEP_ARGUMENT);
 if(s->special_phase==1){
  if(player->bytes[0x15f4]&0x80)p[0x650]=0;
  else{
   if(ol21_near(platform,player,0x1.e66666p+1f)){
    for(unsigned k=0;k<3;k++){const float v=add(number(player->alias_f0+4*k),s->ol21.delta[k]);memcpy(player->alias_f0+4*k,&v,4);}
    memmove(player->bytes+0x490,player->alias_f0,12);memmove(player->bytes+0x650,s->ol21.delta,12); /*12CDF0*/
   }
   if(!p[0x650]){
    if(ol21_near(platform,player,0x1.533334p+2f)){
     /* 17D9F4's transformed local vector is dead. 17DA14..64 computes
      * (platform-player)*0.5 then adds it to PL00, preserving W. */
     for(unsigned k=0;k<3;k++){const float difference=add(number(platform->alias_f0+4*k),-number(player->alias_f0+4*k));
      const float value=add(number(player->alias_f0+4*k),mul(difference,.5f));memcpy(player->alias_f0+4*k,&value,4);}
     memmove(player->bytes+0x490,player->alias_f0,12);
    }p[0x650]=1;
   }
  }s->special_phase=2;
 }
 if(s->special_phase==2){
  const gh_room_pools*pools=s->factory->bindings.pools;const gh_room_vector*v;
  if(gh_room_registry_view(pools,0x754c58,&v)||s->ol21.cursor>v->count)return fail(s,0x14fd98,pc,GH_OBJSTEP_UNSUPPORTED);
  while(s->ol21.cursor<v->count){const uint32_t handle=word((const uint8_t*)v->allocation.pointer+4*s->ol21.cursor);
   /* 17DABC walks the shared actor list, including PL00 and live enemies.
    * PL00 has already received its displacement in the preceding pass. */
   gh_title_player_view actor={0};uint32_t at=0;
   if(s->runtime.resolve_actor ? s->runtime.resolve_actor(s->runtime.context,handle,&actor,&at)!=GH_OBJSTEP_OK :
      gh_om_factory_object_view(s->factory,handle,&actor)!=GH_PLACE_OK)
    return fail(s,0x14fd98,pc,GH_OBJSTEP_UNSUPPORTED);
   if(!actor.bytes||actor.size<0x300)return fail(s,0x14fd98,pc,GH_OBJSTEP_UNSUPPORTED);
   const unsigned kind=half(actor.bytes+0x2fe);
   if(kind!=0x421&&kind!=0x100&&!actor.alias_f0)return fail(s,0x17dad4,pc,GH_OBJSTEP_UNSUPPORTED);
   if(kind!=0x421&&kind!=0x100&&ol21_near(platform,&actor,0x1.e66666p+1f))
    for(unsigned k=0;k<3;k++){const float value=add(number(actor.alias_f0+4*k),s->ol21.delta[k]);memcpy(actor.alias_f0+4*k,&value,4);}
   s->ol21.cursor++;
  }s->special_phase=3;
 }
 if(s->special_phase==3){float timer=add(number(p+0x608),-rate);if(timer<0)timer=0;memcpy(p+0x608,&timer,4);s->special_phase=4;}
 return GH_OBJSTEP_OK;
}

/* Actual180CD8's layer selection and RGB assignment. Layer flags preserve
 * all bits except1, and RGB writes preserve alpha as in1B71A0. */
static gh_object_step_status ol2c_colour(gh_om_frame_state*s,uint32_t*pc){
 gh_om_init_state*c=common(s);uint8_t*p=s->object->view.bytes;const int hp=(int16_t)half(p+0x54a),maximum=(int16_t)half(p+0x548);if(maximum<=0)return fail(s,0x180cf4,pc,GH_OBJSTEP_UNSUPPORTED);
 const float ratio=(float)hp/(float)maximum;const unsigned visible=hp<=0?5:ratio>0x1.51eb86p-1f?2:ratio>0x1.51eb86p-2f?3:4;float rgb[3];
 if(ratio>=.7f){const float v=add(mul((1.0f-ratio)/.3f,.8f),.2f);rgb[0]=.2f;rgb[1]=v;rgb[2]=add(1,-v);}
 else{const float v=add(mul((.7f-ratio)/.7f,.8f),.2f);rgb[0]=v;rgb[1]=add(1,-v);rgb[2]=.2f;}
 for(unsigned i=0;i<c->model.script.mesh_count;i++){const gh_actor_node_packets*n;if(gh_actor_model_packet_at(&c->model,i,&n))return fail(s,0x14b6f8,pc,GH_OBJSTEP_CALLEE);const unsigned layer=n->node[0x40c];if(layer>=2&&layer<=5)put(n->node+0x380,layer==visible?word(n->node+0x380)&~1u:word(n->node+0x380)|1u);if((hp<=0&&layer==5)||(layer>=2&&layer<=4)){if(hp<=0&&layer==5){const uint32_t dead[3]={0x3f4ccccd,0x3e4ccccd,0x3e4ccccd};memcpy(n->node+0x3a0,dead,12);}else memcpy(n->node+0x3a0,rgb,12);}}
 return GH_OBJSTEP_OK;
}
static gh_object_step_status ol2c_cold(gh_om_frame_state*s,uint32_t*pc){
 uint8_t*p=s->object->view.bytes;gh_om_init_state*c=common(s);
 if(!s->special_phase){if(p[0x2f4]||p[0x2f5]||p[0x2f6]||p[0x2f7])return fail(s,p[0x2f4]==1?0x1812b8:p[0x2f4]==2?0x1815b0:0x181118,pc,GH_OBJSTEP_UNSUPPORTED);
  if((int16_t)half(p+0x600)>0)return fail(s,0x1810b0,pc,GH_OBJSTEP_UNSUPPORTED);s->special_phase=1;}
 if(s->special_phase==1){const uint8_t timer=(uint8_t)(p[0x60a]-1);p[0x60a]=timer;if((int8_t)timer<=0){p[0x60a]=4;const int hp=(int16_t)half(p+0x54a),maximum=(int16_t)half(p+0x548);sh(p+0x54a,(uint16_t)(hp+1<maximum?hp+1:maximum));}s->special_phase=2;}
 if(s->special_phase==2){if(c->hitarea_created){gh_title_player_view*owner=NULL;if(gh_hitarea_object_actor(&c->hitarea,&owner)||owner!=&s->object->view||c->hitarea.size<0x64)return fail(s,0x1811ec,pc,GH_OBJSTEP_UNSUPPORTED);if(word(c->hitarea.bytes+0x60)&1)return fail(s,0x181208,pc,GH_OBJSTEP_UNSUPPORTED);}s->special_phase=3;}
 if(s->special_phase==3){gh_object_step_status e=ol2c_colour(s,pc);if(e)return e;s->special_phase=4;}
 return GH_OBJSTEP_OK;
}

/* Original1A5470/1A5540 state0, before its moving/explosion handlers. */
static gh_object_step_status falling350_move(gh_om_frame_state*s,const gh_boot_work*w,gh_static_transform_policy policy,uint32_t*f)
{
 gh_om350_state*barrel=(gh_om350_state*)s->object->initialization;gh_om_init_state*c=&barrel->common;uint8_t*p=s->object->view.bytes;uint32_t pc=0;
 if(!s->runtime_bound||s->runtime.init!=c->bindings->init||s->runtime.solids!=c->bindings->solids||!s->runtime.canonical_rate)return fail(s,0x1a5540,f,GH_OBJSTEP_ARGUMENT);
 if(s->special_phase==7)return fail(s,0x150830,f,GH_OBJSTEP_UNSUPPORTED);
 if(!s->special_phase){
  if(p[0x2f4])return fail(s,p[0x2f4]==1?0x1a57a8:p[0x2f4]==2?0x1a5b08:p[0x2f4]==3?0x1a6ec0:0x1a5470,f,GH_OBJSTEP_UNSUPPORTED);
  float rate;if(gh_enemy_manager_speed_rate_00292f50(s->runtime.init,w,&rate))return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
  memcpy(p+0x5a8,&rate,4);float signed_rate=(half(p+0x434)&4)?-rate:rate;memcpy(p+0x444,&signed_rate,4);
  if(!p[0x2f5]){
   memset(p+0x490,0,12);memset(s->object->view.alias_f0,0,12);memset(p+0x100,0,12);put(p+0x5b8,word(p+0x5b8)|0x10u);
   const gh_actor_motion_bindings b={.model=&c->model,.work=c->bindings->work,.resource=s->object->resource.bytes,.resource_bytes=s->object->resource.file_extent,.effect=s->runtime.release_effect,.context=s->runtime.context,.ik_globals=s->runtime.ik_globals,.sound=s->runtime.break_sound,.sound_context=s->runtime.context};
   if(!barrel->transition.active){if(!barrel->motion.bound){barrel->motion.b=b;barrel->transition=(gh_actor_motion_call){.current=&barrel->motion,.next=b,.motion_offset=word(b.resource+0xc),.candidate_offset=word(b.resource+0x10),.stage=3,.active=1,.release_previous=1};}
    else if(gh_actor_motion_call_open_parameters_002a8578(&barrel->transition,&barrel->motion,&b,word(b.resource+0xc),word(b.resource+0x10),0,0,0,1))return fail(s,barrel->transition.frontier?barrel->transition.frontier:0x2a8578,f,GH_OBJSTEP_UNSUPPORTED);
   }
   if(gh_actor_motion_call_step_002a8578(&barrel->transition))return fail(s,barrel->transition.frontier?barrel->transition.frontier:0x2a8578,f,GH_OBJSTEP_UNSUPPORTED);
   s->special_phase=1;
  }else s->special_phase=p[0x2f5]<=3?2:4;
 }
 if(s->special_phase==1){
  if(!s->runtime.create_effect)return fail(s,0x306528,f,GH_OBJSTEP_UNSUPPORTED);
  if(!barrel->effect.active){const gh_effect_create_request q={.bank=1,.index=2,.actor=&s->object->view,.mode=-1,.selector=-1};if(gh_effect_create_begin(&barrel->effect,&q))return fail(s,0x306528,f,GH_OBJSTEP_ARGUMENT);}
  gh_object_step_status e=s->runtime.create_effect(s->runtime.context,&barrel->effect,&c->model,&pc);if(e||!barrel->effect.complete)return fail(s,pc?pc:0x306528,f,e?e:GH_OBJSTEP_CALLEE);
  if(barrel->attack_created&&gh_hitarea_object_set_active_001fd668(&barrel->attack,1,&pc))return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_UNSUPPORTED);
  sh(p+0x628,12);p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;s->special_phase=2;
 }
 if(s->special_phase==2){int ended=0;if(gh_actor_motion_step_00157c18(&barrel->motion,*s->runtime.canonical_rate,policy,&ended,&pc))return fail(s,pc?pc:0x157c18,f,GH_OBJSTEP_UNSUPPORTED);barrel->cold_ended=(uint8_t)ended;s->special_phase=3;}
 if(s->special_phase==3){
  if(p[0x2f5]==1||p[0x2f5]==2){const uint16_t next=(uint16_t)(half(p+0x628)-1);sh(p+0x628,next);s->special_phase=(int16_t)next<0?8:4;}
  else if(p[0x2f5]==3&&barrel->cold_ended){put(p+0x5c0,0);put(p+0x5c4,0);put(p+0x5c8,0x41200000);s->special_phase=7;return fail(s,0x150830,f,GH_OBJSTEP_UNSUPPORTED);}
  else s->special_phase=4;
 }
 if(s->special_phase==8){const int second=p[0x2f5]==2;
  if(barrel->attack_created&&gh_hitarea_object_set_active_001fd668(&barrel->attack,second,&pc))return fail(s,pc?pc:0x1fd668,f,GH_OBJSTEP_UNSUPPORTED);
  if(!second)sh(p+0x628,58);p[0x2f5]=(uint8_t)(second?3:2);p[0x2f6]=p[0x2f7]=0;s->special_phase=4;
 }
 if(s->special_phase==4){int hit=0;const gh_hitarea_object*area=c->hitarea_created?&c->hitarea:NULL;const uint8_t*mode=area?area->state->heat+0x10:NULL;
  if(gh_om_check_damage_001b7380(&s->damage_calls[0],&s->object->view,area,mode,policy,&hit,&pc))return fail(s,pc?pc:0x1b7380,f,GH_OBJSTEP_UNSUPPORTED);
  if(hit==1&&(int16_t)half(p+0x54a)<=0){p[0x2f4]=1;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;put(p+0x5b0,word(p+0x5b0)|1u);}s->special_phase=5;
 }
 if(s->special_phase==5){int hit=0;if(gh_collision_solid_step_resume_001348e8(s->runtime.solids,&s->object->view,policy,&s->solid_frame,&hit,&pc))return fail(s,pc?pc:0x1348e8,f,GH_OBJSTEP_UNSUPPORTED);s->special_phase=6;}
 return GH_OBJSTEP_OK;
}

static gh_object_step_status body(gh_om_frame_state*s,const gh_boot_work*w,gh_static_transform_policy policy,uint32_t*f){
 uint8_t*p=s->object->view.bytes;gh_om_init_state*c=common(s);
 if(!s->phase){if(word((const uint8_t*)w+0x5d8)&0x20000000u){s->complete=1;return GH_OBJSTEP_OK;}put(p+0x5b4,0);s->phase=1;}
 if (s->phase == 1 && s->object->source.type == 0x3ea) {
   if (gh_om3ea_registered_owner(&c->model, NULL) != s->object)
     return fail(s, 0x1be950, f, GH_OBJSTEP_ARGUMENT);
   if (p[0x2f4] == 2) {
     gh_object_step_status status = remove_object(s, f);
     if (status)
       return status;
   } else if (p[0x2f4])
     return fail(s, p[0x2f4] == 1 ? 0x1beba0 : 0x1be950, f, GH_OBJSTEP_UNSUPPORTED);
   /* PMF[0]=1BEA18 is genuinely empty; PMF[2]=1BEA20 calls1B79B0.
   * Both retain the real opacity, model-rate, hierarchy and cache tail. */
   s->phase = 4;
 }
 if(s->phase==1&&s->object->source.type==0x421){
  if(p[0x2f4]==1){gh_object_step_status e=remove_object(s,f);if(e)return e;
   if(!s->runtime_bound||!s->runtime.init||!s->runtime.canonical_rate)return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
   const float rate=mul(number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate);if(!isfinite(rate)||rate<0)return fail(s,0x292f50,f,GH_OBJSTEP_ARGUMENT);
   float timer=add(number(p+0x608),-rate);if(timer<0)timer=0;memcpy(p+0x608,&timer,4);
  }
  else if(!p[0x2f4]){gh_object_step_status e=ol21_move(s,f);if(e)return e;}
  else return fail(s,0x17d6b0,f,GH_OBJSTEP_UNSUPPORTED);
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x422){
  if(p[0x2f4]==3){gh_object_step_status e=remove_object(s,f);if(e)return e;}
  else{uint32_t at=0;gh_scene_placement_status e=gh_ol22_move_0017e230(s->object,s->runtime_bound?&s->runtime:NULL,&at);
   if(e)return fail(s,at?at:0x17e230,f,e==GH_PLACE_ARGUMENT?GH_OBJSTEP_ARGUMENT:GH_OBJSTEP_UNSUPPORTED);}
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x311){
  gh_object_step_status status=om311_move(s,policy,f);
  if(status)return status;
  s->phase=4;
 }
 if(s->phase==1&&s->object->runtime_created&&s->object->runtime_kind==0x350){gh_object_step_status e=falling350_move(s,w,policy,f);if(e)return e;s->phase=4;}
 if(s->phase==1&&s->object->runtime_created&&s->object->runtime_kind==0x371){gh_object_step_status e=chihuahua_move(s,w,policy,f);if(e)return e;s->phase=4;}
 if(s->phase==1&&r201_arm(s->object))return r201_arm_move(s,w,policy,f);
 if(s->phase==1&&om_b5(s->object)){gh_object_step_status e=b5_wait(s,w,policy,f);if(e)return e;s->phase=4;}
 if(s->phase==1&&r204_fire(s->object))return r204_fire_move(s,w,policy,f);
 if(s->phase==1&&parent35c(s->object)){
  gh_object_step_status status=parent35c_move(s,w,f);if(status)return status;s->phase=4;
 }
 if(s->phase==1&&catapult(s->object)){
  gh_object_step_status status=catapult_windup_001b8a50(s,policy,f);
  if(status)return status;
  s->phase=4;
 }
 if(s->phase==1&&em0f_throw(s->object)){
  gh_object_step_status status=om364_move_001b0f70(s,f);
  if(status)return status;
  s->phase=4;
 }
 if(s->phase==1&&devil_projectile(s->object)){
  gh_object_step_status status=projectile_move_001b93e8(s,w,policy,f);
  if(status)return status;
  s->phase=4;
 }
 if(s->phase==1&&r101_item(s->object)){
  gh_object_step_status status=r101_item_move(s,w,f);
  if(status)return status;
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x357){
  if(p[0x2f4])return fail(s,s->entry,f,GH_OBJSTEP_UNSUPPORTED);
  gh_om041c_state *canopy=(gh_om041c_state *)s->object->initialization;
  gh_scene_placement_status status=gh_om357_move_001a8b38(canopy,s->runtime.ik_globals,
   s->factory->bindings.pools,s->runtime.resolve_actor,s->runtime.context,&s->special_phase);
  if(status)return fail(s,canopy->frontier?canopy->frontier:0x1a8b38,f,GH_OBJSTEP_UNSUPPORTED);
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x430){
  if(p[0x2f4]==1){gh_object_step_status e=remove_object(s,f);if(e)return e;}
  else if(p[0x2f4])return fail(s,0x182a18,f,GH_OBJSTEP_UNSUPPORTED);
  else {gh_om041c_state*cloth=(gh_om041c_state*)s->object->initialization;
   gh_scene_placement_status e=gh_ol30_move_00182ae0(cloth,s->runtime_bound?s->runtime.ik_globals:NULL,&s->special_phase);
   if(e)return fail(s,cloth->frontier?cloth->frontier:0x182ae0,f,GH_OBJSTEP_UNSUPPORTED);}
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x40c){
  if(p[0x2f4]==1){gh_object_step_status e=remove_object(s,f);if(e)return e;}
  else if(p[0x2f4])return fail(s,0x171200,f,GH_OBJSTEP_UNSUPPORTED);
  else {gh_om041c_state*flag=(gh_om041c_state*)s->object->initialization;
   gh_scene_placement_status e=gh_om40c_move_001712c8(flag,s->runtime_bound?s->runtime.ik_globals:NULL,&s->special_phase);
   if(e)return fail(s,flag->frontier?flag->frontier:0x1712c8,f,GH_OBJSTEP_UNSUPPORTED);}
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x41c){gh_object_step_status e=flag_move(s,policy,f);if(e)return e;s->phase=4;}
 if(s->phase==1&&weapon(s->object)){
  uint32_t pc=0;
  gh_object_step_status e=gh_om382_move_prefix_001c9860((gh_om382_state*)s->object->initialization,
   &s->runtime,s->environment_bound?&s->environment:NULL,&s->special_phase,&s->runtime_rate,policy,&pc);
  if(e)return fail(s,pc?pc:0x1c9860,f,e);
  if(s->special_phase==7){e=remove_object(s,f);if(e)return e;}
  s->phase=5;
 }
 if(s->phase==1&&gh_om_card_resource(s->object)){s->phase=4;}
 if(s->phase==1&&tutorial(s->object)){gh_object_step_status e=special3eb(s,policy,f);if(e)return e;s->phase=4;}
 if(s->phase==1&&mount(s->object)){
  /* 1A7880 dispatches the primary state, then 1A7940 the secondary state. */
  static const uint32_t primary[]={0x1a7940,0x1a7ea0,0x1a8680,0x1a8688};
  const unsigned mode=p[0x2f4];
  if(mode)return fail(s,mode<4?primary[mode]:s->entry,f,GH_OBJSTEP_UNSUPPORTED);
  const unsigned step=p[0x2f5];
  if(step==1){
   gh_object_step_status status=mount_visit_001a7a28(s,f);
   if(status)return status;
  }else if(step)return fail(s,0x1a7940,f,GH_OBJSTEP_UNSUPPORTED);
  else if(p[0x615]){ /* Original 1A7A08 does not visit 1A7A28 until next Move. */
   p[0x2f7]=0;
   p[0x2f5]=1;
   p[0x2f6]=0;
  }
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x41b){
  static const uint32_t methods[]={0x17b010,0x17b0d8,0x17b2e0,0x17b548};
  if(p[0x2f4]){if(p[0x2f4]==3){gh_object_step_status e=remove_object(s,f);if(e)return e;}
   else if(p[0x2f4]==2){
    gh_ol1b_state *bridge=(gh_ol1b_state*)s->object->initialization;
    if(!p[0x2f5]){
     if(!p[0x601]){memset(p+0x2f4,0,4);s->phase=4;}
     else{
      if(!s->special_phase){memset(bridge->leaves,0,sizeof(bridge->leaves));memset(bridge->calls,0,sizeof(bridge->calls));bridge->initialized_leaves=bridge->leaf_cursor=0;s->special_phase=1;}
      const float angle[3]={1.39626336f,0,0};
      while(bridge->initialized_leaves<2){
       unsigned n=bridge->initialized_leaves;uint32_t pc=0;
       gh_actor_motion_status e=gh_om_sub_init_rotation_001c6988(bridge->leaves+n,p+(n?0x770:0x610),GH_OM_SUB_BYTES,&c->model,(int32_t)(2*n),90,angle,.2f,0,&pc);
       if(e)return fail(s,pc?pc:0x1c6988,f,e==GH_ACTOR_MOTION_CALLEE?GH_OBJSTEP_CALLEE:GH_OBJSTEP_UNSUPPORTED);
       e=gh_om_sub_vibration_001c7d50(p+(n?0x770:0x610),GH_OM_SUB_BYTES,5,5,2,.5f,2,&pc);
       if(e)return fail(s,pc?pc:0x1c7d50,f,GH_OBJSTEP_UNSUPPORTED);
       bridge->initialized_leaves++;
      }
      p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;sh(p+0x604,7);
     }
    }
    if(s->phase!=4){
     if(s->special_phase==2){
      if(!s->runtime.origin_sound)return fail(s,0x2cb8a0,f,GH_OBJSTEP_UNSUPPORTED);
      gh_object_step_status e=s->runtime.origin_sound(s->runtime.context,2,0x1f,f);if(e)return fail(s,*f?*f:0x2cb8a0,f,e);
      sh(p+0x604,(uint16_t)(half(p+0x604)-1));s->phase=4;
     }else if(p[0x2f5]==1){
      if((int16_t)half(p+0x604)>=0){sh(p+0x604,(uint16_t)(half(p+0x604)-1));s->phase=4;}
      else {p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;s->special_phase=2;
       if(!s->runtime.origin_sound)return fail(s,0x2cb8a0,f,GH_OBJSTEP_UNSUPPORTED);
       gh_object_step_status e=s->runtime.origin_sound(s->runtime.context,2,0x1f,f);if(e)return fail(s,*f?*f:0x2cb8a0,f,e);
       sh(p+0x604,(uint16_t)(half(p+0x604)-1));s->phase=4;
      }
     }else if(p[0x2f5]==2){
      if(!s->runtime_bound||!s->runtime.init||!s->runtime.canonical_rate)return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
      if(!s->special_phase){bridge->leaf_cursor=0;s->special_phase=3;}
      if(s->special_phase==3){
       while(bridge->leaf_cursor<2){
        const unsigned n=bridge->leaf_cursor;int moving=0;uint32_t pc=0;
        gh_actor_motion_status e=gh_om_sub_rotation_move_001c3f38(bridge->leaves+n,bridge->calls+n,
         number(s->runtime.init->enemies+0x548),*s->runtime.canonical_rate,&s->runtime.init->random,&moving,&pc);
        if(e)return fail(s,pc?pc:0x1c3f38,f,e==GH_ACTOR_MOTION_ARGUMENT?GH_OBJSTEP_ARGUMENT:e==GH_ACTOR_MOTION_CALLEE?GH_OBJSTEP_CALLEE:GH_OBJSTEP_UNSUPPORTED);
        bridge->moving[n]=(uint8_t)moving;bridge->leaf_cursor++;
       }
       if(bridge->moving[0]||bridge->moving[1])s->phase=4;
       else s->special_phase=4;
      }
      if(s->special_phase==4){
       if(!s->runtime.origin_sound)return fail(s,0x2cb8a0,f,GH_OBJSTEP_UNSUPPORTED);
       gh_object_step_status e=s->runtime.origin_sound(s->runtime.context,2,0x20,f);if(e)return fail(s,*f?*f:0x2cb8a0,f,e);
       sh(p+0x604,15);p[0x2f5]=3;p[0x2f6]=p[0x2f7]=0;p[0x601]=p[0x600]=0;s->phase=4;
      }
     }else if(p[0x2f5]==3){
      if((int16_t)half(p+0x604)<0)memset(p+0x2f4,0,4);
      sh(p+0x604,(uint16_t)(half(p+0x604)-1));s->phase=4;
     }else s->phase=4; /* Original unknown substate is a genuine no-op. */
    }
   }else return fail(s,p[0x2f4]<4?methods[p[0x2f4]]:s->entry,f,GH_OBJSTEP_UNSUPPORTED);
  }else{
   if(!s->special_phase){
    if(!p[0x602]&&p[0x601]==1){
     if(c->hitarea_created&&c->hitarea.state!=c->bindings->init)return fail(s,0x1b7380,f,GH_OBJSTEP_ARGUMENT);
     int hit=0;uint32_t pc=0;const uint8_t*heat=c->hitarea_created?c->hitarea.state->heat+0x10:NULL;
     gh_om_damage_status e=gh_om_check_damage_001b7380(s->damage_calls,&s->object->view,c->hitarea_created?&c->hitarea:NULL,heat,policy,&hit,&pc);
     if(e)return fail(s,pc?pc:0x1b7380,f,e==GH_OM_DAMAGE_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
     if(hit){put(p+0x54c,0x40400000);if((int16_t)half(p+0x54a)<=0){p[0x600]=1;p[0x2f4]=2;memset(p+0x2f5,0,3);}else sh(p+0x606,6);}
    }
    s->special_phase=1;
   }
   /*17AEB0 clears an interrupted wobble; intact wobble decrements once,
    * then needs original bank2:1E SeCall before its single MT jitter draw. */
   if(half(p+0x606)){
    if(p[0x2f4]){sh(p+0x606,0);if(c->model.part_count){const gh_actor_part*leaf;
      if(gh_actor_model_part_at(&c->model,0,&leaf))return fail(s,0x14bfe0,f,GH_OBJSTEP_ARGUMENT);
      memcpy(leaf->bytes+0x100,p+0x608,4);}}
    else if(s->special_phase==1){sh(p+0x606,(uint16_t)(half(p+0x606)-1));s->special_phase=2;}
   }
   if(s->special_phase==2){
    if(!s->runtime.origin_sound)return fail(s,0x2cb8a0,f,GH_OBJSTEP_UNSUPPORTED);
    gh_object_step_status e=s->runtime.origin_sound(s->runtime.context,2,0x1e,f);if(e)return fail(s,*f?*f:0x2cb8a0,f,e);
    s->special_phase=3;
   }
   if(s->special_phase==3){
    if(c->model.part_count){const gh_actor_part *leaf;if(gh_actor_model_part_at(&c->model,0,&leaf))return fail(s,0x14bfe0,f,GH_OBJSTEP_ARGUMENT);
     if(half(p+0x606)){
      if(!s->runtime.init)return fail(s,0x31d020,f,GH_OBJSTEP_UNSUPPORTED);
      uint32_t draw;if(gh_game_mt_next_0030f348(&s->runtime.init->random,&draw))return fail(s,0x31d020,f,GH_OBJSTEP_CALLEE);
      const uint32_t bits=gh_frame_jitter_bits_0031d020_word(draw),radbits=0x3c8efa35;float jitter,rad,base;
      memcpy(&jitter,&bits,4);memcpy(&rad,&radbits,4);memcpy(&base,p+0x608,4);
      fenv_t env;if(fegetenv(&env)||fesetround(FE_TONEAREST))return fail(s,0x17aeb0,f,GH_OBJSTEP_UNSUPPORTED);
      volatile float twice=jitter+jitter,delta=twice*rad,angle=base+delta;
      if(fesetenv(&env))return fail(s,0x17aeb0,f,GH_OBJSTEP_UNSUPPORTED);memcpy(leaf->bytes+0x100,(const void*)&angle,4);
     }else memcpy(leaf->bytes+0x100,p+0x608,4);
    }
    s->special_phase=4;
   }
   if(p[0x601]==1&&!p[0x600]){gh_object_step_status e=r201_object_prompt(s,4,f);if(e)return e;}
  }
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x425){
  /* 3BDA88: empty17EDC8 / remove17EDD0. No synthetic state handlers. */
  if(p[0x2f4]>1)return fail(s,0x17ed00,f,GH_OBJSTEP_UNSUPPORTED);
  if(p[0x2f4]){gh_object_step_status e=remove_object(s,f);if(e)return e;}
  s->phase=4;
 }
 if(s->phase==1&&gh_om3b3_resource(s->object)){gh_object_step_status status=om3b3_move_001b4068(s,w,f);if(status)return status;}
 if (s->phase == 1 && r501_runtime(s->object)) {
   if (s->object->runtime_kind == 0x3b2 && p[0x2f4]) {
     if (p[0x2f4] == 1) {
       if (!s->runtime_bound || !s->runtime.init || !s->runtime.canonical_rate)
         return fail(s, 0x1c3f38, f, GH_OBJSTEP_UNSUPPORTED);
       int moving = 0;
       uint32_t pc = 0;
       gh_actor_motion_status status = gh_om_sub_ballistic_move_001c3f38(
           &s->object->cannon3b2_motion, &s->control_motion, number(s->runtime.init->enemies + 0x548),
           *s->runtime.canonical_rate, &moving, &pc);
       if (status)
         return fail(s, pc ? pc : 0x1c3f38, f,
                     status == GH_ACTOR_MOTION_ARGUMENT ? GH_OBJSTEP_ARGUMENT : GH_OBJSTEP_UNSUPPORTED);
     } else if (p[0x2f4] == 2) {
       gh_object_step_status status = remove_object(s, f);
       if (status)
         return status;
     } else
       return fail(s, p[0x2f4] == 3 ? 0x1b43c8 : 0x1b3800, f, GH_OBJSTEP_UNSUPPORTED);
   }
   /* OM4271B7168 has no state dispatch. OM3B2 state0 calls the real
   * empty1B38C8, then opacity and the same1B76D8 model-update tail. */
   s->phase = 4;
 }
 if(s->phase==1&&base_scenery(s->object)){
   if (s->object->source.type == 0x416) {
     /* OL16 Move 1788A0, table 3BDA08. 178978 is the idle return. */
     if (p[0x2f4] == 1) {
       float velocity = add(number(p + 0x600), 0.008f);
       if (velocity >= 2.0f)
         velocity = 2.0f;
       float pitch = add(number(p + 0x100), mul(mul(velocity, velocity), 0x1.1df46ap-6f));
       if (pitch >= 0x1.921fb6p+0f)
         pitch = 0x1.921fb6p+0f;
       memcpy(p + 0x600, &velocity, 4);
       memcpy(p + 0x100, &pitch, 4);
     } else if (p[0x2f4] == 2) {
       gh_object_step_status e = remove_object(s, f);
       if (e)
         return e;
     } else if (p[0x2f4])
       return fail(s, 0x1788a0, f, GH_OBJSTEP_UNSUPPORTED);
   }
  if(s->object->source.type==0x358){
   /* 3BDC08 selects empty original1A97E0 for0;1A97E8 for1
    * calls1B79B0 before the SAME enclosing1B76D8 tail. */
   if(p[0x2f4]>1)return fail(s,0x1a9720,f,GH_OBJSTEP_UNSUPPORTED);
   if(p[0x2f4]){gh_object_step_status e=remove_object(s,f);if(e)return e;}
  }
  /* Base1B7168 does not dispatch an AI state at all. */
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x34f){
  gh_object_step_status status=om34f_move(s,f);if(status)return status;s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x35a){
  if(!s->runtime_bound||!s->runtime.init)return fail(s,0x1ac980,f,GH_OBJSTEP_UNSUPPORTED);
  uint32_t pc=0;gh_scene_placement_status e=gh_om35a_wait_001ac980(
    (gh_om35a_state*)s->object->initialization,s->runtime.init,&s->special_phase,&pc);
  if(e)return fail(s,pc?pc:0x1ac980,f,e==GH_PLACE_ARGUMENT?GH_OBJSTEP_ARGUMENT:GH_OBJSTEP_UNSUPPORTED);
  /* Original R0 calls1B7EE0 before its enclosing wobble/opacity/model tail. */
  if(!p[0x2f4]&&p[0x60c]==1){gh_object_step_status prompt=r201_tree_prompt(s,f);if(prompt)return prompt;}
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x356){
  /* 3BDBE0 dispatches empty 1A8838 on the original intact state. */
  const unsigned mode=p[0x2f4];
  static const uint32_t entries[]={0x1a8838,0x1a8840,0x1a8b38,0x1a91f0};
  if(mode)return fail(s,mode<4?entries[mode]:s->entry,f,GH_OBJSTEP_UNSUPPORTED);
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x355){
  const unsigned mode=p[0x2f4];
  /* 1A8680 and 1A8838 are empty original state methods. */
  if(mode!=0&&mode!=2)return fail(s,mode==1?0x1a8688:mode==3?0x1a8840:0x1a85b8,f,GH_OBJSTEP_UNSUPPORTED);
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x31f){
  /* Original3BDB48 state0 ->194550 returns; state1 retains its own prefix cursor. */
  static const uint32_t entries[]={0x194550,0x1946e0,0x195068,0x1953c8,0x195fe0,0x195fe8};
  const unsigned mode=p[0x2f4];
  if(mode==1){gh_object_step_status e=om31f_state1(s,policy,f);if(e)return e;}
  else if(mode)return fail(s,mode<6?entries[mode]:0x194480,f,GH_OBJSTEP_UNSUPPORTED);
  else{
   if(!s->runtime_bound||s->runtime.solids!=c->bindings->solids)return fail(s,0x1348e8,f,GH_OBJSTEP_ARGUMENT);
   int hit=0;uint32_t pc=0;if(gh_collision_solid_step_resume_001348e8(s->runtime.solids,&s->object->view,policy,&s->solid_frame,&hit,&pc))return fail(s,pc?pc:0x1348e8,f,GH_OBJSTEP_CALLEE);
  }
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x3b0){
  /* Actual3BDCF8/3BDD08 PMFs, not the generic box state table. */
  if(p[0x2f4]==1)return fail(s,0x1b3658,f,GH_OBJSTEP_UNSUPPORTED);
  else if(p[0x2f4])return fail(s,0x1b2648,f,GH_OBJSTEP_UNSUPPORTED);
  else if(p[0x2f5]==0){gh_object_step_status e=om3b0_cold_001b27a8(s,policy,f);if(e)return e;s->phase=4;}
  else if(p[0x2f5]!=2)return fail(s,p[0x2f5]==1?0x1b3548:0x1b2708,f,GH_OBJSTEP_UNSUPPORTED);
  else s->phase=4; /* Original1B35C8 returns immediately. */
 }
 if(s->phase==1&&s->object->source.type==0x35e){
  if(!s->special_phase){
   const unsigned mode=p[0x2f4];
   if(mode==0){gh_object_step_status e=om35e_cold_001b0838(s,policy,f);if(e)return e;}
   if(mode>2)return fail(s,s->entry,f,GH_OBJSTEP_UNSUPPORTED);
   if(mode==2){gh_object_step_status e=remove_object(s,f);if(e)return e;}
   s->special_phase=1;
  }
  if(!s->runtime_bound||!s->runtime.solids||s->runtime.solids!=c->bindings->solids)return fail(s,0x1348e8,f,GH_OBJSTEP_ARGUMENT);
  int hit=0;uint32_t pc=0;
  if(gh_collision_solid_step_resume_001348e8(s->runtime.solids,&s->object->view,policy,&s->solid_frame,&hit,&pc))return fail(s,pc?pc:0x1348e8,f,GH_OBJSTEP_CALLEE);
  s->special_phase=2;s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x42c){gh_object_step_status e=ol2c_cold(s,f);if(e)return e;s->phase=4;}
 if(s->phase==1&&s->object->source.type==0x42b){
  const unsigned action=p[0x2f4];static const uint32_t states[]={0x17fd78,0x17fda0,0x17ff68,0x180140,0x17fd80};
  if(action||p[0x2f5]||p[0x2f6]||p[0x2f7])return fail(s,action<5?states[action]:s->entry,f,GH_OBJSTEP_UNSUPPORTED);
  s->phase=4; /* Original state0 is17FD78 JR RA/NOP. */
 }
 if(s->phase==1&&s->object->source.type==0x426){
  gh_object_step_status e=gate26_move(s,f);if(e)return e;s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x429){
  gh_object_step_status e=slide29_move(s,f);if(e)return e;s->phase=4;
 }
 /* OL23/28 share original1BC1C8: ordinary open/close uses the existing
  * contact, turning and CheckDamage path. Retain the unrecovered break states. */
 if (s->phase == 1 &&
     (s->object->source.type == 0x420 || s->object->source.type == 0x42d ||
      s->object->source.type == 0x423 || s->object->source.type == 0x428) &&
     (p[0x2f4] || p[0x2f5]) &&
     !((s->object->source.type == 0x423 || s->object->source.type == 0x428) && !p[0x2f4] && p[0x2f5] <= 2 &&
       gh_ol23_28_registered_owner(&c->model, NULL) == s->object)) {
   return fail(s,
               p[0x2f4] == 1   ? 0x1bc6e8
               : p[0x2f4] == 2 ? 0x1bc748
               : p[0x2f4] == 3 ? 0x1bcb18
               : p[0x2f5] == 1 ? 0x1bc1c8
                               : 0x1bc610,
               f, GH_OBJSTEP_UNSUPPORTED);
 }
 if(s->phase==1&&(s->object->source.type==0x35f||s->object->source.type==0x40a||s->object->source.type==0x40d||s->object->source.type==0x41d||s->object->source.type==0x424)){
  const unsigned mode=p[0x2f4];
  if(mode==0)p[0x775]=0; /* Original PMF0 1BD778, not opening1BD780. */
  else if(mode==3){gh_object_step_status e=remove_object(s,f);if(e)return e;}
  else if(mode==1||mode==2){gh_object_step_status e=om35f_open(s,f);if(e)return e;}else return fail(s,s->entry,f,GH_OBJSTEP_UNSUPPORTED);
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x40e){
  static const uint32_t states[]={0x172490,0x172570,0x172850,0x173198};
  if(p[0x2f4]==1){
   if(!s->special_phase){gh_object_step_status e=r700_tower_fade(s,f);if(e)return e;s->special_phase=2;}
  }else{
    if (p[0x2f4] == 2) {
      gh_object_step_status e = r700_tower_break(s, f);
      if (e)
        return e;
      s->phase = 4;
    }
    if (p[0x2f4] == 3) {
      gh_object_step_status e = remove_object(s, f);
      if (e)
        return e;
      s->phase = 4;
    }
    if (p[0x2f4] && s->phase != 4)
      return fail(s, p[0x2f4] < 4 ? states[p[0x2f4]] : s->entry, f, GH_OBJSTEP_UNSUPPORTED);
    if (s->phase != 4) {
      if (word(p + 0x600) || word(p + 0x604))
        return fail(s, 0x1b7380, f, GH_OBJSTEP_UNSUPPORTED);
      if (!s->special_phase) {
        const gh_hitarea_object *hit = c->hitarea_created ? &c->hitarea : NULL;
        int contact = 0;
        uint32_t pc = 0;
        const uint8_t *heat = hit ? hit->state->heat + 0x10 : NULL;
        gh_om_damage_status e = gh_om_check_damage_001b7380(s->damage_calls, &s->object->view, hit, heat,
                                                            policy, &contact, &pc);
        if (e)
          return fail(s, pc ? pc : 0x1b7380, f,
                      e == GH_OM_DAMAGE_UNSUPPORTED ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_CALLEE);
        if (contact) {
          /* Original1724DC uses this actual HitArea's raw +4C power,
     * independently of1B7380's generic54A/Heat debit. The low half
     * wraps, and only a signed negative result enters172850. */
          if (!hit || !hit->bytes || hit->size < 0x50 || s->damage_calls[0].phase != 4 ||
              !s->damage_calls[0].original_hit)
            return fail(s, 0x1724dc, f, GH_OBJSTEP_ARGUMENT);
          const uint16_t remaining = (uint16_t)(half(p + 0xd98) - word(hit->bytes + 0x4c));
          sh(p + 0xd98, remaining);
          if ((int16_t)remaining < 0) {
            p[0x2f4] = 2;
            p[0x2f5] = p[0x2f6] = p[0x2f7] = 0;
            put(p + 0x5b0, word(p + 0x5b0) | 1u);
            p[0xd9a] = 0;
          } else {
            /* 1731B8 saves virtual +88's Y (2A9460 returns root+100).
             * Both direct sound calls may yield. Never debit D98 twice. */
            put(p + 0xda4, word(p + 0x104));
            sh(p + 0xda0, 6);
            s->special_phase = 3;
          }
        }
        if (!s->special_phase)
          s->special_phase = 1;
      }
      while (s->special_phase == 3 || s->special_phase == 4) {
        gh_ol0e_state *tower = (gh_ol0e_state *)s->object->initialization;
        if (!s->runtime_bound || !s->runtime.break_sound || !tower || tower->pending_frame)
          return fail(s, 0x2cba48, f, GH_OBJSTEP_ARGUMENT);
        const int first = s->special_phase == 3;
        s->break_sound = (gh_motion_sound_request){.model = &c->model,
                                                   .actor = &s->object->view,
                                                   .bank = first ? 2 : 0,
                                                   .program = first ? 0x2d : 0xa};
        uint32_t handle = 0, pc = 0;
        tower->pending_frame = s;
        const gh_actor_motion_status status =
            s->runtime.break_sound(s->runtime.context, &s->break_sound, &handle, &pc);
        tower->pending_frame = NULL;
        if (status)
          return fail(s, pc ? pc : 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
        s->special_phase = first ? 4 : 1;
      }
      if (s->special_phase == 1) {
        gh_object_step_status e = r201_object_prompt(s, 6.25f, f);
        if (e)
          return e;
        s->special_phase = 2;
      }
    }
  }
  /* 173258 consumes five signed draws, then restores the saved value.
   * The virtual 1B7E50 setter updates both position aliases. */
  if (s->phase == 1) {
    const int timer = (int16_t)half(p + 0xda0);
    if (timer > 0) {
      uint8_t *pos = (uint8_t *)s->object->view.alias_f0;
      if (!pos || !s->runtime_bound || !s->runtime.init || timer > 6)
        return fail(s, 0x173258, f, GH_OBJSTEP_ARGUMENT);
      float height = number(p + 0xda4);
      if (timer > 1) {
        uint32_t raw;
        if (gh_game_mt_next_0030f348(&s->runtime.init->random, &raw))
          return fail(s, 0x31d020, f, GH_OBJSTEP_CALLEE);
        const uint32_t bits = gh_frame_jitter_bits_0031d020_word(raw), scale = 0x3cd67750u;
        float f0, angle;
        memcpy(&f0, &bits, 4);
        memcpy(&angle, &scale, 4);
        height = add(height, mul(f0, angle));
      }
      sh(p + 0xda0, (uint16_t)(timer - 1));
      memmove(p + 0x490, pos, 12);
      memcpy(p + 0x494, &height, 4);
      if (pos != p + 0x490)
        memmove(pos, p + 0x490, 12);
      put(p + 0x5b8, word(p + 0x5b8) | 0x10u);
    }
  }
  {gh_object_step_status e=r700_tower_fragments_tick(s,f);if(e)return e;}
  s->phase=4;
 }
 if(s->phase==1&&s->object->source.type==0x35d){gh_object_step_status e=special35d(s,policy,f);if(e)return e;s->phase=4;}
 if(s->phase==1){if(fragments(s->object)){size_t timer_offset=s->object->source.type==0x304?0x602:0x610;unsigned timer=half(p+timer_offset);if(timer)sh(p+timer_offset,(uint16_t)(timer-1));}else if(door(s->object)&&!(word(p+0x5b0)&2)){gh_object_step_status e=gh_om_frame_contacts_001bd430(s,f);if(e)return e;}if(simple(s->object)&&(word(p+0x5b0)&4))return fail(s,0x1c7e30,f,GH_OBJSTEP_UNSUPPORTED);s->phase=2;}
 if(s->phase==2){
   /* OM330 Move19C2B0 tail-calls1BFB80. Its actual4297B8 table
   * is1BFC88 / empty1BFCE0 /1BFD28 /1BFF48, already implemented by
   * plain_break and remove_object below. The live-frame birth check
   * above retains the exact425AC0/610 placement, model and resource.
   * +AC is1BFCE8 (room2:0A), unlike406..408's distinct overrides. */
   if (gh_om_simple_box_kind(s->object->source.type) && p[0x2f4] &&
       ((s->object->source.type != 0x330 && s->object->source.type != 0x431) || p[0x2f4] > 3)) {
     uint32_t entry = state_entry(s, p[0x2f4]);
     return fail(s, entry ? entry : s->entry, f, GH_OBJSTEP_UNSUPPORTED);
   }
  if(ol12_pair(s->object)&&p[0x2f4]>1){uint32_t entry=state_entry(s,p[0x2f4]);return fail(s,entry?entry:s->entry,f,GH_OBJSTEP_UNSUPPORTED);}
  if(s->object->source.type==0x351){
   const unsigned state=p[0x2f4];
   static const uint32_t methods[]={0x1a62b8,0x1a6310,0x1a6550,0x1a6cd8};
   if(state==1){
    const gh_object_step_status status=om_rock(s,policy,f);
    if(status)return status;
    s->special_phase=0;
   }else if(state)return fail(s,state<4?methods[state]:s->entry,f,GH_OBJSTEP_UNSUPPORTED);
   s->phase=3;
  }else if(fragment_cylinders(s->object)){
   const unsigned kind=s->object->source.type;
   const unsigned phase=p[0x2f4];
   if(kind!=0x308&&(word(p+0x5b0)&4u))
    return fail(s,0x1c7e30,f,GH_OBJSTEP_UNSUPPORTED);
   const int layered=(kind==0x332&&w->room==0x104&&
       s->object->view.original_vtable214==0x425c78u);
   if(phase==1){
    gh_object_step_status status=prop_hit_wait(s,c,f);
    if(status)return status;
    s->phase=4;
   }else if((kind==0x301&&gh_om301_r702_break_factory(&c->model)==s->factory)||
      (layered&&(phase==2||phase==3||s->special_phase==8))||
      ((kind==0x30b||kind==0x30c)&&(phase==2||phase==3)&&r101_cylinder_factory(&c->model,phase)==s->factory)){
    /* 18E450 and 19CD80 both call cOmBase_dieCommon (1B79B0).
     * Both vtables dispatch their +4C callback to the empty 14E928. */
    gh_object_step_status status=(phase==2||s->special_phase==8)?box_break(s,w,policy,f):remove_object(s,f);
    if(status)return status;
    s->phase=4;
   }else{
     if (phase) {
       const uint32_t pc = state_entry(s, phase);
       return fail(s, pc ? pc : s->entry, f, GH_OBJSTEP_UNSUPPORTED);
     }
    s->phase=3;
   }
  }else if (p[0x2f4] == 1 && (fragments(s->object) || segments(s->object))) {
   uint32_t entry = state_entry(s, 1);
   uint32_t pc = 0;
   gh_object_step_status status;
   if (segments(s->object)) {
    status = gh_om_segment_reaction(&s->object->view, entry, &pc);
   } else if (s->object->source.type == 0x304) {
    entry = 0x188190;
    status = gh_om_reaction_00188190(&s->object->view, &pc);
   } else {
    entry = 0x1c2c40;
    status = gh_om_reaction_001c2c40(&s->object->view, &pc);
   }
   if (status) return fail(s, pc ? pc : entry, f, status);
   /* Damage belongs to the state-0 handler. Even a state-1 countdown
    * that clears 2F4 does not dispatch another state in this call. */
   s->phase = 4;
  } else if (plain(s->object) && p[0x2f4] && p[0x2f4] <= 3) {
   gh_object_step_status status = GH_OBJSTEP_OK;
   if (p[0x2f4] == 2) status = plain_break(s, w, policy, f);
   else if (p[0x2f4] == 3) status = remove_object(s, f);
   if (status) return status;
   s->phase = 4;
  } else if((s->object->source.type==0x30a||s->object->source.type==0x304||
       (s->object->source.type==0x309)||
       (s->object->source.type==0x33f&&gh_om33f_break_factory(&c->model)==s->factory))&&
       (p[0x2f4]==2||p[0x2f4]==3||s->special_phase==8)){
   /* 18C8A8, 188528 and 19F8B0 share 1B79B0 -> 312708, VT+4C empty. */
   gh_object_step_status status=(p[0x2f4]==2||s->special_phase==8)?
       box_break(s,w,policy,f):remove_object(s,f);
   if(status)return status;
   s->phase=4;
  } else if(gh_om_fragment_effect_bank(s->object->source.type)&&p[0x2f4]==2){
   /* OL00/02 +C4 ->16F608/16FBF8. Attached effect on bank 258/25A.
    * Preserve the original call boundary until its real effect is restored. */
   return fail(s,0x306528,f,GH_OBJSTEP_UNSUPPORTED);
  } else if(((w->room==0x700&&s->object->source.type>=0x403&&s->object->source.type<=0x405)||
       gh_om_is_core7_fragment(s->object->source.type)||gh_om_is_grave_fragment(s->object->source.type)||s->object->source.type==0x305)&&
       (p[0x2f4]==2||p[0x2f4]==3||s->special_phase==8)){
   gh_object_step_status status=(p[0x2f4]==2||s->special_phase==8)?fragment_break_001c2da0(s,w,policy,f):remove_object(s,f);
   if(status)return status;
   s->phase=4;
  } else if(gh_om_plank_kind(s->object->source.type)&&w->room==0x100&&p[0x2f4]==2){
   gh_object_step_status status=plank_break_001969d8_00198000(s,w,policy,f);
   if(status)return status;
   s->phase=4;
  } else if(segments(s->object)&&w->room==0x100&&p[0x2f4]==3){
   gh_object_step_status status=remove_object(s,f);
   if(status)return status;
   s->phase=4;
  } else if(s->object->source.type==0x346&&w->room==0x100&&p[0x2f4]==2){
   gh_object_step_status status=om346_break_001a17c8(s,w,policy,f);
   if(status)return status;
   s->phase=4;
  } else if(s->object->source.type==0x307&&w->room==0x100&&p[0x2f4]&&p[0x2f4]<=3){
   gh_object_step_status status=GH_OBJSTEP_OK;
   if(p[0x2f4]==1)status=prop_hit_wait(s,c,f);
   else if(p[0x2f4]==2)status=om307_break_00189818(s,w,policy,f);
   else status=remove_object(s,f);
   if(status)return status;
   s->phase=4;
  } else if (fragments(s->object) && p[0x2f4]) {
   unsigned index = p[0x2f4];
   uint32_t pc = s->object->source.type == 0x304
                 ? (index == 2 ? 0x1881f0 : index == 3 ? 0x188528 : 0x187fe8)
                 : (index == 2 ? 0x1c2da0 : index == 3 ? 0x1c3070 : 0x1c29d0);
   return fail(s, pc, f, GH_OBJSTEP_UNSUPPORTED);
  } else if (fragments(s->object)) {
   s->phase = 3;
  }
  else if(s->object->source.type==0x310&&p[0x2f4]==1){
   const gh_object_step_status status=om_rock(s,policy,f);
   if(status)return status;
   s->phase=4;
  }
  else if(prop_four_states(s->object)&&p[0x2f4]==1){
   const gh_object_step_status status=prop_hit_wait(s,c,f);
   if(status)return status;
   s->phase=4;
  } else if (s->object->source.type == 0x325 && p[0x2f4] >= 2 && p[0x2f4] <= 3) {
    if (gh_om325_break_factory(&c->model) != s->factory)
      return fail(s, p[0x2f4] == 2 ? 0x1994a0 : 0x1997c8, f, GH_OBJSTEP_UNSUPPORTED);
    const gh_object_step_status result =
        p[0x2f4] == 2 ? om325_break_001994a0(s, w, policy, f) : remove_object(s, f);
    if (result)
      return result;
    s->phase = 4;
  } else if (((s->object->source.type == 0x410 && (w->room == 0x801 || w->room == 0x806))||
              (s->object->source.type==0x42e&&gh_om42e_r703_break_factory(&c->model)==s->factory))&&
             p[0x2f4] >= 2 && p[0x2f4] <= 3) {
    gh_object_step_status x = p[0x2f4] == 2 ? om410_break_00173ec0(s, w, policy, f) : remove_object(s, f);
    if (x)
      return x;
    s->phase = 4;
  } else if (simple(s->object) || plain(s->object) || segments(s->object) ||
             s->object->source.type == 0x307) {
    if (p[0x2f4]) {
      uint32_t pc = state_entry(s, p[0x2f4]);
      return fail(s, pc ? pc : s->entry, f, GH_OBJSTEP_UNSUPPORTED);
    }
  } else {
    if (door(s->object) && p[0x2f4] == 1 && s->special_phase != 8) {
      const gh_object_step_status wait = gh_om_reaction_countdown15(&s->object->view, 0x62c);
      if(wait)return fail(s,0x1bc6e8,f,wait);
      s->phase = 4; /* 1BC1AC: no new 1B7380 check on the expiry tick. */
    } else if ((p[0x2f4] == 2 || p[0x2f4] == 3 || s->special_phase == 8) && w->room &&
               s->object->source.type == half(p + 0x2fe) &&
               w->room == gh_om_door_break_model_room(&c->model,&s->object->view) &&
               (s->object->source.type != 0x333 ||
                gh_om_registered_model_owner(&c->model, NULL) == s->object)) {
      gh_object_step_status status = (p[0x2f4] == 2 || s->special_phase == 8)
                                         ? door_break_001bc748(s, c, w, policy, f)
                                         : remove_object(s, f);
      if (status)
        return status;
      s->phase = 4;
    } else {
      if (p[0x2f4])
        return fail(s,
                    p[0x2f4] == 1   ? 0x1bc6e8
                    : p[0x2f4] == 2 ? 0x1bc748
                    : p[0x2f4] == 3 ? 0x1bcb18
                                    : 0x1bc0a0,
                    f, GH_OBJSTEP_UNSUPPORTED);
      if (p[0x2f5] == 1 || p[0x2f5] == 2) {
        gh_object_step_status status = door_turn_step(s, c, p[0x2f5] == 2, policy, f);
        if (status)
          return status;
      } else {
        if (p[0x2f5])
          return fail(s, p[0x2f5] == 2 ? 0x1bc610 : 0x1bc1c8, f, GH_OBJSTEP_UNSUPPORTED);
        if (word(p + 0x620) & 1) {
          gh_object_step_status status = door_wait_open(s, c, policy, f);
          if (status)
            return status;
        } else {
          unsigned rawcounter = half(p + 0x630);
          int counter = rawcounter < 32768 ? (int)rawcounter : rawcounter - 65536;
          if (s->contact634 && counter > 4) {
            gh_object_step_status status = door_wait_contact(s, c, policy, f);
            if (status)
              return status;
          }
        }
      }
    }
  }
  if (s->phase == 2) s->phase = 3;
 }
 if(s->phase==3){unsigned count=(s->object->source.type==0x307||s->object->source.type==0x346||ol12_pair(s->object))?2:1;
  while(s->hit_index<count){unsigned i=s->hit_index;const gh_hitarea_object*hit=&c->hitarea;int present=c->hitarea_created;
   if(i){if(s->object->source.type==0x307){gh_om307_state*b=(gh_om307_state*)s->object->initialization;hit=&b->box_b2;present=b->b2_created;}else{gh_om346_state*b=(gh_om346_state*)s->object->initialization;hit=&b->box_b2;present=b->b2_created;}}
   if(present&&(hit->state!=c->bindings->init))return fail(s,0x1b7380,f,GH_OBJSTEP_ARGUMENT);
   const uint8_t*mode=present?hit->state->heat+0x10:NULL;int original_hit=0;uint32_t pc=0;gh_om_damage_status e=gh_om_check_damage_001b7380(&s->damage_calls[i],&s->object->view,present?hit:NULL,mode,policy,&original_hit,&pc);
   if(e)return fail(s,pc?pc:0x1b7380,f,e==GH_OM_DAMAGE_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
   if(original_hit){
    if(s->object->source.type==0x351){
     if((int16_t)half(p+0x54a)<1)p[0x605]=1;
     p[0x2f4]=1;
     p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
    }else hit_transition(s,i,hit);
   }
   s->hit_index++;
  }s->phase=4;
 }
 if(s->phase==4&&s->object->source.type==0x351&&!s->special_phase){
  switch(p[0x604]){
  case 0:p[0x605]=0;p[0x604]=1;p[0x606]=0;break;
  case 1:if(p[0x605]==1)p[0x604]=3;break;
  case 2:case 3:case 4:return fail(s,0x1a6558,f,GH_OBJSTEP_UNSUPPORTED);
  }
  s->special_phase=1;
 }
 if(s->phase==4){if(gh_om_plank_kind(s->object->source.type)&&w->room==0x100&&word(p+0x9d0)){
  if(!s->runtime_bound||!s->runtime.init)return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);
  const gh_object_step_status result=fragment_tick_records(s,w,&c->model,p+0x610,0,10,f);
  if(result)return result;
 }else if(s->object->source.type==0x346&&w->room==0x100&&word(p+0xd90)){
  const gh_object_step_status result=fragment_tick_records(s,w,&c->model,p+0x610,0,20,f);
  if(result)return result;
 }else if(segments(s->object)){unsigned count=p[0x2b4],limit=s->object->source.type==0x346?20:ol12_pair(s->object)?19:10;if(count!=c->model.part_count)return fail(s,0x14bfe0,f,GH_OBJSTEP_UNSUPPORTED);if(count>limit)count=limit;for(unsigned i=0;i<count;i++){size_t offset=0x610+(size_t)i*0x60;if(offset>s->object->view.size||0x55>s->object->view.size-offset)return fail(s,0x173900,f,GH_OBJSTEP_ARGUMENT);if(p[offset+0x54]==1)return fail(s,0x292f50,f,GH_OBJSTEP_UNSUPPORTED);}}
 if ((gh_om3b3_resource(s->object) || (r501_runtime(s->object) && s->object->runtime_kind == 0x3b2) ||
      (s->object->source.type == 0x40e && !p[0xd9b]) ||
      (s->object->source.type == 0x3b0 && !p[0x2f4] && !p[0x2f5]) || s->object->source.type == 0x425 ||
      s->object->source.type == 0x3ea || s->object->source.type == 0x416 ||
      s->object->source.type == 0x42c || fragments(s->object) || fragment_cylinders(s->object) ||
      (s->object->source.type == 0x351 && !(word(p + 0x5b0) & 2u)) || simple(s->object) ||
      s->object->source.type == 0x355 || s->object->source.type == 0x35d ||
      s->object->source.type == 0x35a || s->object->source.type == 0x34f ||
      s->object->source.type == 0x35f || s->object->source.type == 0x40a ||
      s->object->source.type == 0x40d || s->object->source.type == 0x41d ||
      s->object->source.type == 0x424 || s->object->source.type == 0x40c ||
      s->object->source.type == 0x41c || s->object->source.type == 0x430 ||
      s->object->source.type == 0x357 || (r101_item(s->object) && !p[0x675]) || tutorial(s->object) ||
      parent35c(s->object)) &&
     !(s->object->source.type == 0x310 && (word(p + 0x5b0) & 2)) && !s->opacity_complete) {
   uint32_t pc = 0;
   gh_camera_status e = gh_game_object_opacity_002a87e8(
       &s->object->view, NULL, w, s->environment_bound ? &s->environment : NULL,
       policy == GH_STATIC_BINARY32_REFERENCE ? GH_CAMERA_NATIVE_BINARY32_REFERENCE
                                              : GH_CAMERA_EXACT_UNAVAILABLE,
       &pc);
   if (e)
     return fail(s, pc ? pc : 0x2a87e8, f,
                 e == GH_CAMERA_UNSUPPORTED ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_CALLEE);
   s->opacity_complete = 1;
 }
 if(r101_item(s->object)){
  gh_object_step_status status=r101_item_save_position(s,f);
  if(status)return status;
 }
 if((word(p+0x5b0)&1)&&!(word(p+0x5b8)&0x200)&&!(word((const uint8_t*)w+0x5e4)&0x1000000))put(p+0x5b8,word(p+0x5b8)&~0x40u);s->phase=5;}
 if(s->phase==5&&!c){
  if(!gh_om_pending_mount(s->object,w))return fail(s,0x14e4d0,f,GH_OBJSTEP_ARGUMENT);
  if(policy!=GH_STATIC_BINARY32_REFERENCE)return fail(s,0x149eb8,f,GH_OBJSTEP_UNSUPPORTED);
  /* 1B7864: even with no part list, the constructor's dirty bit requires
   * the 149EB8 root matrix and blend flag before 14A018 returns. */
  if(word(p+0x5b8)&0x10u){
   const uint32_t flags=word(p+0x250);
   if(!isfinite(number(p+0x27c)))return fail(s,0x149eb8,f,GH_OBJSTEP_UNSUPPORTED);
   if(!(flags&0x800u)){
    float position[3],angles[3],scale[3],matrix[16];uint32_t pc=0;
    memcpy(position,s->object->view.alias_f0,12);memcpy(angles,p+0x100,12);memcpy(scale,p+0x110,12);
    if(gh_actor_matrix_compose_00147a48(position,angles,scale,p[0x140],matrix,policy,&pc))
     return fail(s,pc?pc:0x147a48,f,GH_OBJSTEP_CALLEE);
    memcpy(p+0x80,matrix,64);memcpy(p+0x120,scale,12);
   }
   put(p+0x250,number(p+0x27c)>0?flags|4u:flags&~4u);
   put(p+0x5b8,word(p+0x5b8)&~0x10u);
  }
  s->phase=7;
 }
 if(s->phase==5){if(policy!=GH_STATIC_BINARY32_REFERENCE)return fail(s,0x149220,f,GH_OBJSTEP_UNSUPPORTED);gh_object_step_status e=model_rate(s,weapon(s->object)?s->runtime_rate:1,f);if(e)return e;s->phase=6;}
 if(s->phase==6){const int weapon_model=weapon(s->object);
  if(weapon_model&&word(p+0x600))return fail(s,0x1cf3a8,f,GH_OBJSTEP_UNSUPPORTED);
  if(weapon_model&&c->model.external_owner){
   const uint8_t *parent;
   if(p[0x2f4]||(p[0x2f5]!=1&&!(gh_om_r506_37a_resource(s->object)&&p[0x2f5]==7))||c->model.external_owner!=s->object||
      gh_actor_model_external_parent_at(&c->model,0,&parent)||
      word(p+0x604)!=c->model.external_parent_index)return fail(s,0x1cf3a8,f,GH_OBJSTEP_UNSUPPORTED);
   const gh_title_player_view *parent_actor=&c->model.external_parent->root;
   if(paper(s->object)){
    if(!s->environment_bound||!s->environment.current_player||
       parent_actor->bytes!=s->environment.current_player->bytes)
     return fail(s,0x1cf3a8,f,GH_OBJSTEP_UNSUPPORTED);
   }else if(s->object->runtime_created&&s->object->runtime_kind==0x3b1){
    if(!gh_om_r500_1a_3b1_bound(s->object,c->model.external_parent)&&
       (w->room!=0x500||!parent_actor->bytes||parent_actor->size<0x15f0||
       parent_actor->original_vtable214!=0x448ca0||word(parent_actor->bytes+0x214)!=0x448ca0||
       word(parent_actor->bytes+0x15ec)!=s->object->handle||word(p+0x604)!=2))
     return fail(s,0x1cf3a8,f,GH_OBJSTEP_UNSUPPORTED);
   } else if (gh_om_ev7b_36e_resource(s->object)) {
     if (w->room != 0x700 || word(p + 0x604) != 4 ||
         !gh_event_actor_ev7b_el4d_owner(c->model.external_parent))
       return fail(s, 0x1cf3a8, f, GH_OBJSTEP_UNSUPPORTED);
   } else if (gh_om_r506_37a_resource(s->object)) {
     if (w->room != 0x506 || !s->object->r506_parent ||
         s->object->r506_parent_handle != s->object->r506_parent->handle ||
         c->model.external_parent != &s->object->r506_parent->initialize.model.model ||
         word(p + 0x604) != 2 || word(parent_actor->bytes + 0x708) != s->object->handle)
       return fail(s, 0x1cf3a8, f, GH_OBJSTEP_UNSUPPORTED);
   } else if (!s->object->runtime_created || s->object->runtime_kind != 0x363 || w->room != 0x102 ||
              parent_actor->size < 0x568 ||
              (word(parent_actor->bytes + 0x564) != 0x200 &&
               !exchanged_weapon_follow_parent(c->model.external_parent, s->object)))
     return fail(s, 0x1cf3a8, f, GH_OBJSTEP_UNSUPPORTED);
   const gh_event_weapon_attachment attachment={&s->object->view,&c->model,
    parent_actor,c->model.external_parent,(int32_t)word(p+0x604)};
   uint32_t pc=0;
   if(gh_event_weapon_follow_001cf3a8(&attachment,policy,&pc))
    return fail(s,pc?pc:0x1cf3a8,f,GH_OBJSTEP_UNSUPPORTED);
  }
  int changed=weapon_model||(word(p+0x5b8)&0x18)!=0;
  if(!changed){if(!s->object->view.alias_f0)return fail(s,0x1b7770,f,GH_OBJSTEP_ARGUMENT);for(unsigned k=0;k<4;k++)if(number(p+0x490+k*4)!=number(s->object->view.alias_f0+k*4)||number(p+0x5d0+k*4)!=number(p+0x100+k*4))changed=1;}
  if(changed){if(gh_actor_model_update_hierarchy_00149eb8(&c->model,policy))return fail(s,c->model.frontier?c->model.frontier:0x149eb8,f,GH_OBJSTEP_CALLEE);if(!weapon_model)put(p+0x5b8,word(p+0x5b8)&~0x10u);}s->phase=7;
 }
 if(s->phase==7){if(!s->object->view.alias_f0)return fail(s,0x1b7880,f,GH_OBJSTEP_ARGUMENT);memmove(p+0x490,s->object->view.alias_f0,12);memmove(p+0x5d0,p+0x100,12);s->phase=8;}
 if ((!c||!c->model.external_owner)&&number(s->object->view.alias_f0+4)<-1000) {
   if (s->object->source.type != 0x41b && s->object->source.type != 0x425 && !r501_runtime(s->object) && !gh_om3b3_resource(s->object) &&
       !plain(s->object) && !base_scenery(s->object) && s->object->source.type != 0x430 &&
       s->object->source.type != 0x41c && !weapon(s->object) && !mount(s->object) &&
       !parent35c(s->object) && s->object->runtime_kind != 0x371 && s->object->source.type != 0x34f)
     return fail(s, 0x1b79b0, f, GH_OBJSTEP_UNSUPPORTED);
   gh_object_step_status status = remove_object(s, f);
   if (status)
     return status;
 }
 if (s->object->source.type == 0x416) {
   /* 178954..178960 follows 1B76D8 even on an idle frame. */
   gh_ol16_state *mast = (gh_ol16_state *)s->object->initialization;
   if (!s->special_phase) {
     if (gh_actor_model_update_hierarchy_00149eb8(&mast->common.model, policy))
       return fail(s, mast->common.model.frontier ? mast->common.model.frontier : 0x149eb8, f,
                   GH_OBJSTEP_CALLEE);
     mast->finish = (gh_actor_finish_model_call){0};
     s->special_phase = 1;
   }
   if (gh_actor_finish_model_resume_0014a038(&mast->finish, &mast->common.model, policy))
     return fail(s, mast->common.model.frontier ? mast->common.model.frontier : 0x14a038, f,
                 GH_OBJSTEP_CALLEE);
 }
 if(s->object->source.type==0x349){gh_object_step_status status=r201_tree_prompt(s,f);if(status)return status;}
 s->complete=1;return GH_OBJSTEP_OK;
}
gh_object_step_status gh_om_frame_move(gh_om_frame_state*s,const gh_om_factory*f,const gh_object_move_request*q,const gh_boot_work*w,gh_static_transform_policy policy,uint32_t*pc){
 if(pc)*pc=0;gh_object_step_status e=bind(s,f,q,w,pc);if(e)return e;s->frontier=0;if(s->complete)return GH_OBJSTEP_OK;fenv_t env;if(feholdexcept(&env))return fail(s,s->entry,pc,GH_OBJSTEP_CALLEE);if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return fail(s,s->entry,pc,GH_OBJSTEP_CALLEE);}e=body(s,w,policy,pc);if(fesetenv(&env))return fail(s,s->entry,pc,GH_OBJSTEP_CALLEE);return e;
}
gh_object_step_status gh_om_frame_next_call(gh_om_frame_state *s)
{
  if (!s || !s->bound)
    return GH_OBJSTEP_ARGUMENT;
  if (!s->complete)
    return GH_OBJSTEP_CALLEE;
  s->phase = 0;
  s->complete = 0;
  s->node_index = 0;
  s->opacity_complete = 0;
  s->hit_index = 0;
  s->special_phase = 0;
  s->om35d_activation_stage = 0;
  s->r300_3b3_move_stage = 0;
  memset(&s->r201_arm, 0, sizeof(s->r201_arm));
  memset(&s->r201_damage, 0, sizeof(s->r201_damage));
  memset(s->damage_calls, 0, sizeof(s->damage_calls));
  memset(&s->om35e, 0, sizeof(s->om35e));
  s->frontier = 0;
  return GH_OBJSTEP_OK;
}

gh_object_step_status gh_om_frame_bind_environment(gh_om_frame_state*s,const gh_object_opacity_environment*b){
 if(!s||!b)return GH_OBJSTEP_ARGUMENT;
 if(s->environment_bound){
  gh_object_opacity_environment *a=&s->environment;
  if(a->init!=b->init||a->current_player!=b->current_player||
     a->player_binding_known!=b->player_binding_known||
     (!s->complete&&a->camera!=b->camera))return GH_OBJSTEP_ARGUMENT;
  /* A completed Move may borrow the camera selected earlier in the next
   * scene pass. Keep a suspended Move tied to its original borrow. */
  a->camera=b->camera;
  return GH_OBJSTEP_OK;
 }
 s->environment=*b;s->environment_bound=1;return GH_OBJSTEP_OK;
}

gh_object_step_status gh_om_frame_model_at(const gh_om_frame_state*s,gh_actor_model**out){
 if(!s||!out||!s->bound||!s->factory||!s->factory->bound||!s->factory->objects||!s->object)return GH_OBJSTEP_ARGUMENT;
 const gh_om_factory*f=s->factory;gh_om_object*o=s->object;int found=0;for(size_t i=0;i<f->count;i++)if(f->objects+i==o&&f->objects[i].handle==s->handle){found=1;break;}if(!found||!o->registered)return GH_OBJSTEP_ARGUMENT;
 void*registered=NULL;if(gh_room_object_lookup(f->bindings.pools,s->handle,GH_ROOM_OBJECT_OM,f,&registered)||registered!=o)return GH_OBJSTEP_ARGUMENT;
 gh_om_init_state*c=common(s);if(!c||!c->model.bound||!c->model.ready||c->model.native_identity!=&c->model||c->model.pools!=f->bindings.pools||c->model.root.bytes!=o->view.bytes||c->model.root.size!=o->view.size)return GH_OBJSTEP_UNSUPPORTED;
 *out=&c->model;return GH_OBJSTEP_OK;
}

const gh_om_object *gh_om_registered_model_owner(const gh_actor_model *model,const gh_om_factory **factory)
{
 if(factory)*factory=NULL;
 if(!model||model->native_identity!=model||!model->pools||!model->work)return NULL;
 const gh_room_pools *pools=model->pools;
 if(!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return NULL;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->owner||!binding->object)continue;
  const gh_om_factory *owner=binding->owner;
  if(owner->bindings.pools!=pools||owner->bindings.work!=model->work)continue;
  const gh_om_object *object=binding->object;
  if(object->runtime_created||!object->registered||object->stage!=7||object->handle!=binding->handle||
     object->view.bytes!=model->root.bytes||!object->source.bytes||
     !object->resource.bytes||object->resource.kind!=object->source.type||
     !object->resource.file_extent_known||!object->resource.file_extent||
     object->resource.file_extent>object->resource.size)continue;
  gh_actor_model *registered=NULL;
  if(!gh_om_factory_model_at(binding->owner,binding->handle,&registered)&&registered==model){
   if(factory)*factory=binding->owner;return object;
  }
 }
 return NULL;
}

/* Read-only registered model borrow; no original Move or virtual call. */
gh_object_step_status gh_om_factory_model_at(const gh_om_factory*f,uint32_t handle,gh_actor_model**out){
 if(!f||!out||!f->bound||!f->objects||!f->bindings.pools)return GH_OBJSTEP_ARGUMENT;
 gh_om_object*o=NULL;for(size_t i=0;i<f->count;i++)if(f->objects[i].handle==handle){o=f->objects+i;break;}
 if(!o||!o->registered||!o->initialization)return GH_OBJSTEP_ARGUMENT;
 void*registered=NULL;if(gh_room_object_lookup(f->bindings.pools,handle,GH_ROOM_OBJECT_OM,f,&registered)||registered!=o)return GH_OBJSTEP_ARGUMENT;
 gh_om_frame_state borrow={0};borrow.object=o;gh_om_init_state*c=common(&borrow);
 if(o->source.type==0x35d)c=&((gh_om35d_state*)o->initialization)->common;
 if(o->runtime_created&&o->runtime_kind==0x3eb&&!o->source.bytes)c=o->initialization;
 if(!c||!c->model.bound||!c->model.ready||c->model.native_identity!=&c->model||c->model.pools!=f->bindings.pools||c->model.root.bytes!=o->view.bytes||c->model.root.size!=o->view.size)return GH_OBJSTEP_UNSUPPORTED;
 *out=&c->model;return GH_OBJSTEP_OK;
}

/* Resolve canonical actors backed by registered placed OMS303/338.
 * Both the factory view and its model's real root view are accepted; a copied
 * descriptor with identical fields is not an owner identity. */
static const gh_room_object_binding *fragment_break_binding(const gh_room_pools *pools,
 const gh_title_player_view *actor,const gh_actor_model *expected_model)
{
 if(!pools||!actor||!pools->initialized||!pools->objects||
    pools->object_slots>pools->object_capacity)return NULL;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->object||!binding->owner)continue;
  const gh_om_object *object=binding->object;
  const unsigned kind=object->source.type;
  const gh_om_fragment_profile *profile=gh_om_fragment_profile_for(kind);
  const size_t bytes=profile?profile->bytes:kind==0x320?0x800:kind==0x303?0x9e0:kind==0x304?0x850:kind==0x309?0x9c0:
     (kind==0x317||kind==0x318)?0x860:kind==0x319?0x800:kind==0x31a?GH_OM31A_BYTES:
     kind==0x339?GH_OM339_BYTES:GH_OM338_BYTES;
  const uint32_t vtable=profile?profile->vtable:kind==0x320?0x424c30:kind==0x303?0x423230:kind==0x304?0x423338:kind==0x309?0x4237e8:
     kind==0x317?0x4243f0:kind==0x318?0x4244d8:kind==0x319?0x4245c0:kind==0x31a?0x4246a8:
     kind==0x339?0x426268:0x426180;
  const int retiring=kind==0x320||kind==0x309||kind==0x304||kind==0x42f||kind==0x381||gh_om_is_grave_fragment(kind);
  if((!gh_om_is_core7_fragment(kind)&&!gh_om_is_grave_fragment(kind)&&kind!=0x309&&kind!=0x304)||!object->source.bytes||object->runtime_created||
     !object->registered||object->stage!=7||object->handle!=binding->handle||
     object->view.size!=bytes||object->view.original_vtable214!=vtable||
     !object->view.bytes||word(object->view.bytes+0x214)!=vtable||
     half(object->view.bytes+0x2fe)!=kind||
     (object->view.bytes[0x2f4]!=2&&!(retiring&&object->view.bytes[0x2f4]==3)))continue;
  gh_actor_model *canonical=NULL;
  if(gh_om_factory_model_at(binding->owner,binding->handle,&canonical)||
     canonical->native_identity!=canonical||!canonical->ready||!canonical->parts_ready||
     !canonical->work||canonical->pools!=pools||
     canonical->root.bytes!=object->view.bytes||canonical->root.size!=bytes||
     canonical->root.original_vtable214!=vtable||word(canonical->root.bytes+0x214)!=vtable||
     half(canonical->root.bytes+0x2fe)!=kind||
     (canonical->root.bytes[0x2f4]!=2&&!(retiring&&canonical->root.bytes[0x2f4]==3))||
     (actor!=&object->view&&actor!=&canonical->root)||
     (expected_model&&canonical!=expected_model))continue;
  /* 192EF8 and 193180 forward to 1C29D0 with the same break
   * callbacks as 1933F8. Require the original placed resource. */
  if((gh_om_is_grave_fragment(kind)||kind==0x317||kind==0x318||kind==0x319||kind==0x31a||kind==0x31b||kind==0x32f||kind==0x337||kind==0x339)&&
     gh_om_registered_model_owner(canonical,NULL)!=object)continue;
  /* 1B2478 and 182818 both enter 1C29D0. 1B2414 gives OM81
   * nine fragments, the same CORE 7 break and room program zero. */
  if (kind == 0x42f || kind == 0x381) {
    const gh_om303_state *prop = (const gh_om303_state *)object->initialization;
    if (canonical->work->room != (kind == 0x381 ? 0x803 : 0x703) || object->resource.kind != kind ||
        gh_om_registered_model_owner(canonical, NULL) != object || !object->resource_manager ||
        !object->resource.file_extent_known || !object->resource.file_extent ||
        gh_game_objects_validate_source(object->resource_manager, &object->resource.source,
                                        object->resource.bytes, object->resource.file_extent) ||
        !prop || prop->stage != 5 || &prop->common.model != canonical ||
        prop->segments != object->view.bytes + 0x620 || object->view.bytes[0x60c] != profile->fragments ||
        word(object->view.bytes + 0x5ec) != 7 || half(object->view.bytes + 0x5f6))
      continue;
  }
  if (kind == 0x320) {
    /* 195E58 delegates to1C29D0; B4/C4 are1C2CE0/1C2D60.
    * Keep the actual five-record OM20 owner, including after state3. */
    const gh_om303_state *roof = (const gh_om303_state *)object->initialization;
    if (gh_om_registered_model_owner(canonical, NULL) != object || !object->resource_manager ||
        gh_game_objects_validate_source(object->resource_manager, &object->resource.source,
                                        object->resource.bytes, object->resource.file_extent) ||
        !roof || roof->stage != 5 || &roof->common.model != canonical ||
        roof->segments != object->view.bytes + 0x620 || object->view.bytes[0x60c] != 5 ||
        canonical->part_count != 5 || canonical->script.mesh_count != 2 ||
        word(object->view.bytes + 0x5ec) != 7 || half(object->view.bytes + 0x5f6) != 10 ||
        word(object->view.bytes + 0x600) || word(object->view.bytes + 0x604) || roof->sphere_created)
      continue;
  }
  if(gh_om_is_grave_fragment(kind)){
   const gh_om303_state *grave=(const gh_om303_state*)object->initialization;
   const uintptr_t base=(uintptr_t)object->resource.bytes,script=(uintptr_t)canonical->script.bytes;
   if(!object->resource_manager||gh_game_objects_validate_source(object->resource_manager,&object->resource.source,
      object->resource.bytes,object->resource.file_extent)||!grave||grave->stage!=5||
      &grave->common.model!=canonical||grave->segments!=object->view.bytes+0x620||script<base||
      canonical->script.size>object->resource.file_extent||script-base>object->resource.file_extent-canonical->script.size)continue;
  }
  return binding;
 }
 return NULL;
}

/* A published Give36 belongs to the live 1C8288 actor. A dropped
 * object (1C86E8) has the same model and never supplies this attack. */
const gh_om_object *gh_om_thrown_owner(const gh_room_pools *pools,const gh_boot_work *work,
 const gh_title_player_view *actor)
{
 if(!pools||!work||!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity||
    !gh_om_carry_move_entry(actor)||word(actor->bytes+0x2f4)!=0x10100||
    !(word(actor->bytes+0x5b0)&4u))return NULL;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *b=pools->objects+i;
  if(b->kind!=GH_ROOM_OBJECT_OM||!b->owner||!b->object)continue;
  const gh_om_object *o=b->object;
  if(&o->view!=actor||o->source.type!=half(actor->bytes+0x2fe))continue;
  gh_actor_model *model=NULL;
  if(!gh_om_factory_model_at(b->owner,b->handle,&model)&&model->work==work&&model->pools==pools&&
     gh_om_registered_model_owner(model,NULL)==o)return o;
 }
 return NULL;
}

const gh_om_object *gh_om338_break_owner(const gh_room_pools *pools,
 const gh_title_player_view *actor)
{
 const gh_room_object_binding *binding=fragment_break_binding(pools,actor,NULL);
 return binding&&((const gh_om_object *)binding->object)->source.type==0x338?binding->object:NULL;
}

/* The positional effect and attached voice borrow the same live OMS instance. */
const gh_om_factory *gh_om_fragment_break_factory(const gh_actor_model *model)
{
 if(!model||!model->root.bytes||model->root.size<0x300||half(model->root.bytes+0x2fe)==0x309||
    half(model->root.bytes+0x2fe)==0x304||model->native_identity!=model||!model->pools)return NULL;
 const gh_room_object_binding *binding=fragment_break_binding(model->pools,&model->root,model);
 return binding?binding->owner:NULL;
}

const gh_om_factory *gh_om310_rocker_factory(const gh_actor_model *model)
{
 if(!model||model->native_identity!=model||!model->pools||!model->root.bytes||
    model->root.original_vtable214!=0x423e48||model->root.size!=0x920)return NULL;
 const gh_room_pools *pools=model->pools;
 if(!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return NULL;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=&pools->objects[i];
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->owner||!binding->object)continue;
  const gh_om_object *o=binding->object;
  if(o->view.bytes!=model->root.bytes||o->source.type!=0x310||o->runtime_created||
     !o->source.bytes||!o->registered||o->stage!=7||o->handle!=binding->handle||
     !o->resource.bytes||o->resource.kind!=0x310||!o->resource.file_extent_known||
     !o->resource.file_extent||o->resource.file_extent>o->resource.size)continue;
  gh_actor_model *registered=NULL;
  if(!gh_om_factory_model_at(binding->owner,binding->handle,&registered)&&registered==model)
   return binding->owner;
 }
 return NULL;
}

static const gh_om_factory *r101_cylinder_factory(const gh_actor_model *model,unsigned mode)
{
 const gh_om_factory *factory=NULL;
 const gh_om_object *object=gh_om_registered_model_owner(model,&factory);
 if(!object||model->work->room!=0x101)return NULL;
 const unsigned kind=object->source.type;
 const uint32_t vtable=kind==0x30b?0x4239c8u:0x423ab8u;
 if((kind!=0x30b&&kind!=0x30c)||object->view.size!=0x8a0||
    object->view.original_vtable214!=vtable||word(object->view.bytes+0x214)!=vtable||
    half(object->view.bytes+0x2fe)!=kind||
    object->view.bytes[0x2f4]!=mode||(mode==2&&object->view.bytes[0x2f5]>3))return NULL;
 const gh_om303_state *fragment=(const gh_om303_state*)object->initialization;
 const uintptr_t base=(uintptr_t)object->resource.bytes,script=(uintptr_t)model->script.bytes;
 if(!fragment||fragment->stage!=5||&fragment->common.model!=model||
    fragment->segments!=object->view.bytes+0x660||script<base||
    model->script.size>object->resource.file_extent||
    script-base>object->resource.file_extent-model->script.size)return NULL;
 return factory;
}

const gh_om_factory *gh_om30c_break_factory(const gh_actor_model *model)
{
 const gh_om_factory *owner=r101_cylinder_factory(model,2);
 return owner&&half(model->root.bytes+0x2fe)==0x30c?owner:NULL;
}

/* 186E68/1873F0: R702's placed OM301, six records at660. */
const gh_om_factory *gh_om301_r702_break_factory(const gh_actor_model *m)
{
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om_registered_model_owner(m, &f);
  if (!o || !f || !m->work || (m->work->room != 0x702 && m->work->room != 0x701 && m->work->room != 0x700) ||
      o->runtime_created || o->stage != 7 || o->source.type != 0x301 || !o->source.bytes || o->source.size != 64 ||
      gh_om_record_type(o->source.bytes, o->source.version) != 0x301 || o->view.size != 0x8a0 ||
      m->root.size != 0x8a0 || m->native_identity != m || o->view.original_vtable214 != 0x423078 ||
      m->root.original_vtable214 != 0x423078 || !o->initialization || &o->initialization->model != m ||
      !m->parts_ready || !m->part_count || m->part_count > 6 || m->script.mesh_count < 2 ||
      !o->resource_manager || o->resource.kind != 0x301 || !o->resource.bytes ||
      !o->resource.file_extent_known || o->resource.file_extent > o->resource.size ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    return NULL;
  const uint8_t *a = o->view.bytes;
  const gh_om303_state *v = (const gh_om303_state *)o->initialization;
  const uintptr_t b = (uintptr_t)o->resource.bytes, t = (uintptr_t)m->script.bytes;
  return a == m->root.bytes && word(a + 0x214) == 0x423078 && half(a + 0x2fe) == 0x301 && a[0x2f4] >= 2 &&
                 a[0x2f4] <= 3 && a[0x2f5] <= 3 && v->stage == 5 && v->segments == a + 0x660 &&
                 a[0x2b4] == m->part_count && t >= b && m->script.size <= o->resource.file_extent &&
                 t - b <= o->resource.file_extent - m->script.size
             ? f
             : NULL;
}

const gh_om_factory *gh_om_r101_cylinder_break_factory(const gh_actor_model *model,uint32_t *effect)
{
 const gh_om_factory *owner=r101_cylinder_factory(model,2);
 if(owner&&effect)*effect=half(model->root.bytes+0x2fe)==0x30b?0xcbu:0xccu;
 return owner;
}

/* R703's eight authored OL2E barrels. Unlike OL2F's eight common
 * records at620,182280 splits only children1..5 of six records at660. */
const gh_om_factory *gh_om42e_r703_break_factory(const gh_actor_model *m)
{
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om_registered_model_owner(m, &f);
  if (!o || !f || !m->work || m->work->room != 0x703 || o->runtime_created || o->source.type != 0x42e ||
      o->view.size != 0x8a0 || m->root.size != 0x8a0 || o->view.original_vtable214 != 0x422858 ||
      m->root.original_vtable214 != 0x422858 || !o->initialization || &o->initialization->model != m ||
      !m->parts_ready || !m->part_count || m->part_count > 6 || m->script.mesh_count < 2 ||
      !o->source.bytes || o->source.size != 64 ||
      gh_om_record_type(o->source.bytes, o->source.version) != 0x42e || word(o->source.bytes + 0x20) ||
      !o->resource_manager || o->resource.kind != 0x42e || !o->resource.bytes ||
      !o->resource.file_extent_known || o->resource.file_extent > o->resource.size ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    return NULL;
  const uint8_t *p = o->view.bytes;
  const gh_om303_state *owner = (const gh_om303_state *)o->initialization;
  const uintptr_t base = (uintptr_t)o->resource.bytes, script = (uintptr_t)m->script.bytes;
  return p == m->root.bytes && word(p + 0x214) == 0x422858 && half(p + 0x2fe) == 0x42e && p[0x2f4] >= 2 &&
                 p[0x2f4] <= 3 && p[0x2f5] <= 3 && word(p + 0x560) == 0xffffu && owner->stage == 5 &&
                 owner->segments == p + 0x660 && p[0x2b4] == m->part_count && script >= base &&
                 m->script.size <= o->resource.file_extent &&
                 script - base <= o->resource.file_extent - m->script.size
             ? f
             : NULL;
}

const gh_om_factory *gh_om410_r801_break_factory(const gh_actor_model*model)
{
 const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(model,&f);
 if(!o||!f||!model->work||(model->work->room!=0x801&&model->work->room!=0x806)||o->runtime_created||o->source.type!=0x410||
  o->view.size!=0x8a0||o->view.original_vtable214!=0x420fe0||model->root.original_vtable214!=0x420fe0||
  !o->initialization||&o->initialization->model!=model||!model->parts_ready||model->part_count>6||!model->part_count)return NULL;
 const uint8_t*p=o->view.bytes;const gh_om303_state*owner=(const gh_om303_state*)o->initialization;
 return word(p+0x214)==0x420fe0&&half(p+0x2fe)==0x410&&p[0x2f4]>=2&&p[0x2f4]<=3&&
  owner->stage==5&&owner->segments==p+0x660?f:NULL;
}

const gh_om_factory *gh_om325_break_factory(const gh_actor_model *model)
{
  const gh_om_factory *factory = NULL;
  const gh_om_object *object = gh_om_registered_model_owner(model, &factory);
  if (!object || !factory || !model->work || object->runtime_created || object->source.type != 0x325 ||
      object->view.size != 0x9c0 || model->root.size != 0x9c0 ||
      object->view.original_vtable214 != 0x4250f0 || model->root.original_vtable214 != 0x4250f0 ||
      !object->initialization || &object->initialization->model != model || !model->parts_ready ||
      !model->part_count || model->part_count > 9 || model->script.mesh_count < 2 ||
      !object->source.bytes || object->source.size != 64 ||
      gh_om_record_type(object->source.bytes, object->source.version) != 0x325 ||
      !object->resource_manager ||
      gh_game_objects_validate_source(object->resource_manager, &object->resource.source,
                                      object->resource.bytes, object->resource.file_extent))
    return NULL;
  const uint8_t *p = object->view.bytes;
  const gh_om309_state *owner = (const gh_om309_state *)object->initialization;
  return p == model->root.bytes && word(p + 0x214) == 0x4250f0 && half(p + 0x2fe) == 0x325 &&
                 p[0x2f4] >= 2 && p[0x2f4] <= 3 && p[0x2f5] <= 3 && p[0x2b4] == model->part_count &&
                 owner->stage == 5 && owner->segments == p + 0x660
             ? factory
             : NULL;
}

/* Original33F19F588/19FB20 owns the same13 records in every room.
 * Authenticate the canonical placed OMS/resource instead of room103. */
const gh_om_factory *gh_om33f_break_factory(const gh_actor_model *model)
{
  const gh_om_factory *factory = NULL;
  const gh_om_object *object = gh_om_registered_model_owner(model, &factory);
  if (!object || object->source.type != 0x33f || object->view.size != 0xb40 ||
      object->view.original_vtable214 != 0x4267f8 || model->root.original_vtable214 != 0x4267f8 ||
      !object->initialization || &object->initialization->model != model || !model->parts_ready ||
      model->part_count != 13 || model->script.mesh_count != 2 || !object->resource_manager ||
      gh_game_objects_validate_source(object->resource_manager, &object->resource.source,
                                      object->resource.bytes, object->resource.file_extent))
    return NULL;
  const uint8_t *p = object->view.bytes;
  const gh_om303_state *fragments = (const gh_om303_state *)object->initialization;
  const uintptr_t base = (uintptr_t)object->resource.bytes, script = (uintptr_t)model->script.bytes;
  return word(p + 0x214) == 0x4267f8 && half(p + 0x2fe) == 0x33f && p[0x2f4] >= 2 && p[0x2f4] <= 3 &&
                 p[0x2f5] <= 3 && fragments->stage == 5 && fragments->segments == p + 0x660 &&
                 p[0x2b4] == 13 && script >= base && model->script.size <= object->resource.file_extent &&
                 script - base <= object->resource.file_extent - model->script.size
             ? factory
             : NULL;
}

const gh_om_factory *gh_om30a_break_factory(const gh_actor_model *model)
{
 const gh_om_factory *factory=NULL;
 const gh_om_object *object=gh_om_registered_model_owner(model,&factory);
 if(!object||object->source.type!=0x30a||object->view.size!=0x9c0||
    object->view.original_vtable214!=0x4238d8||model->root.original_vtable214!=0x4238d8||
    !object->initialization||&object->initialization->model!=model)return NULL;
 const uint8_t *p=object->view.bytes;
 const gh_om303_state *fragments=(const gh_om303_state *)object->initialization;
 if(word(p+0x214)!=0x4238d8||half(p+0x2fe)!=0x30a||p[0x2f4]!=2||
    fragments->stage!=5||fragments->segments!=p+0x660)return NULL;
 return factory;
}

const gh_om_factory *gh_om309_break_factory(const gh_actor_model *model)
{
 if(!model||model->native_identity!=model||!model->pools||!model->root.bytes||
    model->root.size<0x300||half(model->root.bytes+0x2fe)!=0x309)return NULL;
 const gh_room_object_binding *binding=fragment_break_binding(model->pools,&model->root,model);
 return binding?binding->owner:NULL;
}

const gh_om_factory *gh_om305_break_factory(const gh_actor_model *model,int retained)
{
 const gh_om_factory *factory=NULL;
 const gh_om_object *object=gh_om_registered_model_owner(model,&factory);
 if(!object||object->source.type!=0x305||object->view.size!=0x860||
    object->view.original_vtable214!=0x423400||model->root.original_vtable214!=0x423400||
    !model->parts_ready||model->part_count!=6)return NULL;
 const uint8_t *p=object->view.bytes;
 const gh_om303_state *fragments=(const gh_om303_state *)object->initialization;
 if(word(p+0x214)!=0x423400||half(p+0x2fe)!=0x305||
    (word(p+0x2f4)!=2&&!(retained&&word(p+0x2f4)==0x102))||
    half(p+0x5f6)||word(p+0x5ec)!=0xc9||p[0x60c]!=6||
    fragments->stage!=5||fragments->segments!=p+0x620)return NULL;
 return factory;
}

const gh_om_factory *gh_om304_break_factory(const gh_actor_model *model)
{
 if(!model||model->native_identity!=model||!model->pools||!model->root.bytes||
    model->root.size!=0x850||half(model->root.bytes+0x2fe)!=0x304)return NULL;
 const gh_room_object_binding *binding=fragment_break_binding(model->pools,&model->root,model);
 if(!binding)return NULL;
 const gh_om_object *object=binding->object;
 const gh_om303_state *fragment=(const gh_om303_state *)object->initialization;
 return fragment&&fragment->stage==5&&fragment->segments==object->view.bytes+0x610?
   binding->owner:NULL;
}

const gh_om_factory *gh_om338_break_factory(const gh_actor_model *model)
{
 return model&&model->root.bytes&&model->root.size>=0x300&&half(model->root.bytes+0x2fe)==0x338?
   gh_om_fragment_break_factory(model):NULL;
}

gh_object_step_status gh_om_frame_bind_runtime(gh_om_frame_state*s,const gh_om_frame_runtime*b){
 if(!s||!b||!b->init||!b->canonical_rate||!b->solids)return GH_OBJSTEP_ARGUMENT;
 if(s->runtime_bound){
  const gh_om_frame_runtime *old=&s->runtime;
  return old->init == b->init && old->canonical_rate == b->canonical_rate && old->solids == b->solids &&
                 old->origin_sound == b->origin_sound && old->context == b->context &&
                 old->break_effect == b->break_effect && old->create_effect == b->create_effect &&
                 old->break_sound == b->break_sound && old->break_collision == b->break_collision &&
                 old->remove_sound == b->remove_sound && old->ik_globals == b->ik_globals &&
                 old->fade_sound == b->fade_sound &&
                 old->throw_fuse_effect == b->throw_fuse_effect &&
                 old->release_effect == b->release_effect &&
                 old->release_effect_timed == b->release_effect_timed &&
                 old->fragment_atan_coeff == b->fragment_atan_coeff &&
                 old->action_buttons == b->action_buttons && old->resolve_actor == b->resolve_actor &&
                 old->scene_tables == b->scene_tables && old->drop_item == b->drop_item &&
                 old->award_item == b->award_item && old->mount_release == b->mount_release &&
                 old->lever_event == b->lever_event
             ? GH_OBJSTEP_OK
             : GH_OBJSTEP_ARGUMENT;
 }
 s->runtime=*b;s->runtime_bound=1;return GH_OBJSTEP_OK;
}
