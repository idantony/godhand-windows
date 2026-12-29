#include "game_enemy_actor.h"
#include "game_actor_motion_r701_walk.h"
#include "game_actor_motion_r600_initial.h"
#include "game_enemy_em11_child.h"
#include "game_actor_external_parent.h"
#include "game_enemy_damage.h"
#include "game_enemy_row2.h"
#include "game_enemy_late_boss.h"
#include "game_effect_em6a.h"
#include <string.h>
/* Receipt is written only by original209E10's own<playerY-50 branch. */
int gh_enemy_r600_void_death(const gh_actor_model *m)
{
  if (!m || !m->enemy_entry || !m->work || m->work->room != 0x600 ||
      m != &m->enemy_entry->initialize.model.model || m->native_identity != m ||
      m->root.bytes != m->enemy_entry->object.view.bytes || !m->motion_owner ||
      m->motion_owner->b.model != m ||
      (!gh_r600_reinforcement_resource(&m->motion_owner->b) &&
       !gh_r600_reinforcement_marked_resource(&m->motion_owner->b) &&
       !gh_r600_initial_resource_state(&m->motion_owner->b,0) &&
       !gh_r600_initial_resource_state(&m->motion_owner->b,1)))
    return 0;
  const gh_enemy_actor *a = (const gh_enemy_actor *)m->enemy_entry;
  const gh_object_source_witness *x = &a->r600_void_death.resource, *y = &a->entry.resource.source;
  return a->r600_void_death.valid && x->owner && x->owner == y->owner &&
         x->owner_identity == y->owner_identity && x->generation == y->generation && x->bytes == y->bytes &&
         x->size == y->size && x->kind == y->kind &&
         !gh_game_objects_validate_source(x->owner, x, a->entry.resource.bytes,
                                          a->entry.resource.file_extent);
}
/* Only the original251614 elapsed>60 producer publishes this receipt.
 * It remains valid across the real death C1 release and marked registry. */
int gh_enemy_r600_wall_timeout_death(const gh_actor_model *m)
{
  if (!m || !m->enemy_entry || !m->motion_owner || m->native_identity != m ||
      m != &m->enemy_entry->initialize.model.model || m->root.bytes != m->enemy_entry->object.view.bytes ||
      m->motion_owner->b.model != m ||
      (!gh_r600_reinforcement_resource(&m->motion_owner->b) &&
       !gh_r600_reinforcement_marked_resource(&m->motion_owner->b)))
    return 0;
  const gh_enemy_actor *a = (const gh_enemy_actor *)m->enemy_entry;
  const gh_object_source_witness *x = &a->r600_wall_timeout_death.resource, *y = &a->entry.resource.source;
  const uint32_t from = a->r600_wall_timeout_death.from_state, phase = (from >> 16) & 255u,
                 face = from >> 24;
  const unsigned row = face ? 0x59cu : 0x578u;
  return a->stage == 13 && !m->root.bytes[0x54a] && !m->root.bytes[0x54b] &&
         a->r600_wall_timeout_death.valid && (from & 65535u) == 0x401u && phase >= 3 && phase <= 4 &&
         face <= 1 && a->r600_wall_timeout_death.elapsed > 0x42700000u &&
         a->r600_wall_timeout_death.elapsed < 0x7f800000u && !a->r600_wall_timeout_death.start &&
         a->r600_wall_timeout_death.blend == 3 &&
         a->r600_wall_timeout_death.flags == 2u * m->root.bytes[0x17c3] &&
         a->r600_wall_timeout_death.motion == gh_r701_word(a->entry.resource.bytes + row) &&
         a->r600_wall_timeout_death.sequence == gh_r701_word(a->entry.resource.bytes + row + 4) &&
         a->late19.valid && a->late19.source && a->late19.source_bytes == a->late19.source->bytes &&
         a->late19.before == a->r600_wall_timeout_death.before &&
         a->late19.power == a->r600_wall_timeout_death.power && a->late19.before &&
         a->late19.before <= a->late19.power && (a->late19.power == 10 || a->late19.power == 20) &&
         x->owner && x->owner == y->owner && x->owner_identity == y->owner_identity &&
         x->generation == y->generation && x->bytes == y->bytes && x->size == y->size &&
         x->kind == y->kind &&
         !gh_game_objects_validate_source(x->owner, x, a->entry.resource.bytes,
                                          a->entry.resource.file_extent);
}
static int same_request(const gh_enemy_request*a,const gh_enemy_request*b){return a->object_kind==b->object_kind&&!memcmp(a->position_xyz,b->position_xyz,12)&&a->yaw_bits==b->yaw_bits&&a->flags==b->flags&&a->dependency_kind==b->dependency_kind&&a->dependency_flags==b->dependency_flags&&a->appearance==b->appearance&&a->entry_number==b->entry_number;}
static int same_bindings(const gh_enemy_actor_bindings*a,const gh_enemy_actor_bindings*b){return a->entry.init==b->entry.init&&a->entry.pools==b->entry.pools&&a->entry.global_objects==b->entry.global_objects&&a->entry.room_objects==b->entry.room_objects&&a->entry.work==b->entry.work&&a->entry.room_heap==b->entry.room_heap&&a->entry.packet_heap==b->entry.packet_heap&&a->entry.fog_rgb==b->entry.fog_rgb&&a->entry.save.bytes==b->entry.save.bytes&&a->entry.save.size==b->entry.save.size&&a->entry.scenario14==b->entry.scenario14&&a->entry.borrowed586aa4==b->entry.borrowed586aa4&&a->entry.factory_serial==b->entry.factory_serial&&a->entry.banks==b->entry.banks&&a->entry.resources.dvd==b->entry.resources.dvd&&a->entry.resources.heap==b->entry.resources.heap&&a->entry.resources.threads==b->entry.resources.threads&&a->entry.resources.sound_check==b->entry.resources.sound_check&&a->entry.resources.sound_context==b->entry.resources.sound_context&&a->entry.policy==b->entry.policy&&a->entry.effects==b->entry.effects&&a->entry.boot_elf==b->entry.boot_elf&&a->entry.boot_elf_bytes==b->entry.boot_elf_bytes&&a->cockpit==b->cockpit&&a->ik==b->ik&&a->actors==b->actors&&a->atan_coeff==b->atan_coeff&&a->canonical_rate==b->canonical_rate&&a->ray==b->ray&&a->ray_context==b->ray_context&&a->effect==b->effect&&a->effect_context==b->effect_context&&a->spawn_effect==b->spawn_effect&&a->solids==b->solids&&a->default_heap==b->default_heap&&a->node_names==b->node_names&&a->shapes.pairs==b->shapes.pairs&&a->shapes.math==b->shapes.math&&a->shapes.policy==b->shapes.policy&&a->numeric_policy==b->numeric_policy&&a->weapon_scroll==b->weapon_scroll&&a->world_light==b->world_light;}
static uint32_t r202_spawn_word(const uint8_t *p){uint32_t value;memcpy(&value,p,4);return value;}
int gh_enemy203_spawn_effect_request(const gh_actor_model *model,const gh_effect_create_call *call)
{
 if(!call||!model||!model->work||!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 if(!gh_enemy203_is_r202_entry(&entry->request,model->work->room)||entry->request.entry_number||
    model!=&entry->initialize.model.model||entry->initialize.model.occurrence!=1)return 0;
 /* Entry is the first member of the typed cEm00 native owner. Check its
  * independent motion companion before reading any following actor fields. */
 const gh_enemy_actor *actor=(const gh_enemy_actor *)entry;
 if(model->motion_owner!=&actor->motion.motion)return 0;
 const uint8_t *p=entry->object.view.bytes;
 return actor->bound&&actor->stage==7&&actor->solids.stage==3&&actor->solids.shadow==&actor->shadow&&
    call==&actor->spawn_effect&&call->identity==call&&call->active&&!call->complete&&
    call->request.actor==&entry->object.view&&call->request.bank==0xa8&&call->request.index==1&&
    call->request.mode==1&&call->request.selector==-1&&r202_spawn_word(p+0x2f4)==0x7700&&
    r202_spawn_word(p+0x564)==0x251&&r202_spawn_word(p+0x1648)==0x251&&
    !r202_spawn_word(p+0x1644)&&!r202_spawn_word(p+0x164c)&&p[0x1650]==11&&!p[0x1651]&&
    actor->motion.motion.b.resource==entry->resource.bytes&&
    actor->motion.motion.motion.offset==r202_spawn_word(entry->resource.bytes+0x18f0)&&
    actor->motion.motion.sequence_offset==r202_spawn_word(entry->resource.bytes+0x18f4);
}

int gh_enemy26a_entry_effect_request(const gh_actor_model *model,const gh_effect_create_call *call)
{
 if(!model||!model->work||!call||!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 const gh_late_boss *late=gh_late_boss_placement(&e->request,model->work->room);
 if(!late||late->dependency!=0x26a||model!=&e->initialize.model.model)return 0;
 const gh_enemy_actor *a=(const gh_enemy_actor *)e;
 if(model->motion_owner!=&a->motion.motion)return 0;
 const uint8_t *p=e->object.view.bytes;
 return a->bound&&a->stage==3&&a->motion.stage==2&&a->motion.hp==&a->hp&&
  a->hp.tail==&a->tail&&a->tail.entry==e&&call==&a->spawn_effect&&call->identity==call&&
  call->active&&!call->complete&&call->request.bank==0xc2&&call->request.index==0xc&&
  call->request.actor==&e->object.view&&call->request.mode==1&&call->request.selector==-1&&
  !call->configuration_model&&!call->configuration_positioned&&!call->configuration_nested_scale&&
  !call->attachment_selector&&!call->event_row_actor&&!call->event_row_model&&
  !call->configuration_305e88&&!call->configuration_2fa158&&!call->configuration_nested_flags&&
  !call->configuration_part4_stun&&!call->configuration_death_part_zero&&!call->configuration_05288&&
  !call->configuration_held_impact_part_zero&&!call->configuration_esp10&&
  !call->configuration_nested_group&&!call->configuration_scale_explicit&&
  r202_spawn_word(p+0x2f4)==0x6b00&&r202_spawn_word(p+0x564)==0x26a&&
  r202_spawn_word(p+0x1648)==0x26a&&!r202_spawn_word(p+0x1644)&&!r202_spawn_word(p+0x164c)&&!p[0x1650]&&!p[0x1651]&&
  a->motion.motion.b.resource==e->resource.bytes&&a->motion.motion.b.resource_bytes==e->resource.file_extent&&
  a->motion.motion.motion.offset==r202_spawn_word(e->resource.bytes+0x3d34)&&
  a->motion.motion.sequence_offset==r202_spawn_word(e->resource.bytes+0x3d38);
}

static gh_actor_motion_status em6a_entry_effect(gh_enemy_actor *actor)
{
 const gh_effect_create_bindings *b=actor->b.spawn_effect;
 gh_enemy_entry *e=&actor->entry;gh_effect_create_call *call=&actor->spawn_effect;
 if(!b||b->storage.effects!=e->b.effects||b->work!=e->b.work||b->random!=&e->b.init->random)
  return GH_ACTOR_MOTION_UNSUPPORTED;
 if(!call->active){
  const gh_effect_create_request request={.bank=0xc2,.index=0xc,.actor=&e->object.view,.mode=1,.selector=-1};
  if(gh_effect_create_begin(call,&request))return GH_ACTOR_MOTION_ARGUMENT;
 }
 gh_effect_create_bindings bindings=*b;bindings.model=&e->initialize.model.model;
 const gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
 if(status)return status==GH_EFFECT_BOUNDS?GH_ACTOR_MOTION_BOUNDS:GH_ACTOR_MOTION_UNSUPPORTED;
 /* 2049B4 joins204A88 even when306528 returns0 for an absent/invalid EST.
  * The shared save/scenario action flag precedes the initial157C18. */
 if((r202_spawn_word(e->b.save.bytes+0x14)&0x4000000)||*e->b.scenario14){
  uint32_t flags=r202_spawn_word(e->object.view.bytes+0x16d4)|2u;
  memcpy(e->object.view.bytes+0x16d4,&flags,4);
 }
 actor->motion.frontier=e->frontier=0x157c18;
 return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status em03_spawn_effect(gh_enemy_actor *actor)
{
 const gh_effect_create_bindings *b=actor->b.spawn_effect;
 gh_enemy_entry *entry=&actor->entry;
 gh_effect_create_call *call=&actor->spawn_effect;
 if(!b||b->storage.effects!=entry->b.effects||b->work!=entry->b.work||
    b->random!=&entry->b.init->random)return GH_ACTOR_MOTION_ARGUMENT;
 if(!call->active){
  const gh_effect_create_request request={.bank=0xa8,.index=1,
    .actor=&entry->object.view,.mode=1,.selector=-1};
  if(gh_effect_create_begin(call,&request))return GH_ACTOR_MOTION_ARGUMENT;
 }
 gh_effect_create_bindings bindings=*b;
 bindings.model=&entry->initialize.model.model;
 const gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
 if(status)return status==GH_EFFECT_BOUNDS?GH_ACTOR_MOTION_BOUNDS:GH_ACTOR_MOTION_UNSUPPORTED;
 uint8_t *p=entry->object.view.bytes;
 p[0x531]=6;
 p[0x1868]=0;
 const uint32_t one=0x3f800000;
 memcpy(p+0x16f0,&one,sizeof(one));
 actor->solids.stage=4;
 actor->solids.frontier=0x14b730;
 return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status stop(gh_enemy_actor*s,uint32_t pc,gh_actor_motion_status status){static const uint32_t defaults[]={0x2905d0,0x28ebf0,0x202b88,0x2036b0,0x157c18,0x152a20,0x14ef50,0x1346f8,0x14b730,0x205ae4,0x2064fc,0x1fe218,0x26b9e8};s->frontier=pc?pc:s->stage<13?defaults[s->stage]:0;return status;}
gh_actor_motion_status gh_enemy_actor_enter_002905d0(gh_enemy_actor*s,const gh_enemy_actor_bindings*b,const gh_enemy_request*r,int32_t kind,uint32_t argument,gh_game_title_player**original){
 if(!s||!b||!original)return GH_ACTOR_MOTION_ARGUMENT;*original=NULL;
 if(s->d140_invocation||s->d140_cancelled)return GH_ACTOR_MOTION_BUSY;
 if(s->bound&&(!same_bindings(&s->b,b)||s->manager_kind!=kind||s->argument!=argument||s->null_request!=(r==NULL)||(r&&!same_request(&s->request,r))))return GH_ACTOR_MOTION_BUSY;
 if(!s->bound){s->b=*b;s->manager_kind=kind;s->argument=argument;s->null_request=(uint8_t)(r==NULL);if(r)s->request=*r;s->bound=1;}
 if(s->original_null)return GH_ACTOR_MOTION_OK;
 if(!r||kind< -1){s->original_null=1;s->frontier=0;return GH_ACTOR_MOTION_OK;}
 if(s->stage==0){
  s->entry.actor_owner=s;
  int present=0;gh_actor_model_status status=gh_enemy_entry_002905d0(&s->entry,&s->b.entry,&s->request,kind,argument,&present);
  if(status==GH_ACTOR_MODEL_OK&&!present&&!s->entry.published){s->original_null=1;return GH_ACTOR_MOTION_OK;}
  if(status!=GH_ACTOR_MODEL_UNSUPPORTED||s->entry.frontier!=0x28ebf0||s->entry.initialize.stage!=3)return stop(s,s->entry.frontier,status==GH_ACTOR_MODEL_ARGUMENT?GH_ACTOR_MOTION_ARGUMENT:status==GH_ACTOR_MODEL_BUSY?GH_ACTOR_MOTION_BUSY:GH_ACTOR_MOTION_UNSUPPORTED);s->stage=1;
 }
 if(s->stage==1){gh_actor_model_status status=gh_enemy_entry_continue_002022d0(&s->tail,&s->entry,s->b.cockpit);if(status!=GH_ACTOR_MODEL_UNSUPPORTED||s->tail.frontier!=0x202b88||s->tail.stage!=3)return stop(s,s->tail.frontier,GH_ACTOR_MOTION_UNSUPPORTED);s->stage=2;}
 if(s->stage==2){gh_actor_model_status status=gh_enemy_hp_initialize_00202b88(&s->hp,&s->tail,s->b.numeric_policy);if(status!=GH_ACTOR_MODEL_UNSUPPORTED||s->hp.frontier!=0x2036b0||s->hp.stage!=1)return stop(s,s->hp.frontier,GH_ACTOR_MOTION_UNSUPPORTED);s->stage=3;}
 if (s->stage == 3) {
   if (!s->motion.stage && gh_enemy_entry_model_is_em1f_clone(&s->entry.initialize.model.model)) {
     uint32_t pc = 0;
     if (!s->b.solids ||
         gh_collision_solid_set_enabled_001351d8(s->b.solids, &s->entry.object.view, 0, &pc))
       return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
   }
   gh_actor_motion_status status =
       gh_enemy_motion_initialize_002036b0(&s->motion, &s->hp, s->b.ik, s->b.effect, s->b.effect_context);
   if (status == GH_ACTOR_MOTION_UNSUPPORTED && s->motion.frontier == 0x306528 && s->motion.stage == 2 &&
       s->request.dependency_kind == 0x26a) {
     gh_actor_motion_status effect = em6a_entry_effect(s);
     if (effect)
       return stop(s, s->spawn_effect.frontier ? s->spawn_effect.frontier : 0x306528, effect);
   }
   if (status != GH_ACTOR_MOTION_UNSUPPORTED || s->motion.frontier != 0x157c18 || s->motion.stage != 2)
     return stop(s, s->motion.frontier, status);
   s->stage = 4;
 }
 if(s->stage==4){if(!s->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);int ended;gh_actor_motion_status status=gh_enemy_motion_initial_step_00204abc(&s->motion,*s->b.canonical_rate,s->b.entry.policy,&ended);if(status!=GH_ACTOR_MOTION_UNSUPPORTED||s->motion.frontier!=0x152a20||s->motion.stage!=4)return stop(s,s->motion.frontier,status);s->stage=5;}
 if(s->stage==5){gh_motion_solve_bindings solve={.model=&s->entry.initialize.model.model,.work=s->b.entry.work,.actors=s->b.actors,.ray=s->b.ray,.context=s->b.ray_context,.ik_globals=s->b.ik,.atan_coeff=s->b.atan_coeff};gh_actor_motion_status status=gh_enemy_pose_initialize_00204af8(&s->pose,&s->motion,&solve,s->b.entry.policy);if(status!=GH_ACTOR_MOTION_UNSUPPORTED||s->pose.frontier!=0x14ef50||s->pose.stage!=3)return stop(s,s->pose.frontier,status);s->stage=6;}
 if(s->stage==6){gh_actor_motion_status status=gh_enemy_shadow_initialize_00204b10(&s->shadow,&s->pose);if(status!=GH_ACTOR_MOTION_UNSUPPORTED||s->shadow.frontier!=0x204b4c||s->shadow.stage!=1)return stop(s,s->shadow.frontier,status);s->stage=7;}
 if(s->stage==7){gh_actor_motion_status status=gh_enemy_solids_initialize_00204b4c(&s->solids,&s->shadow,s->b.solids,s->b.default_heap);if(status==GH_ACTOR_MOTION_UNSUPPORTED&&s->solids.frontier==0x306528&&s->solids.stage==3&&
     gh_enemy203_is_boss_entry(&s->request,s->b.entry.work->room)){
   gh_actor_motion_status effect=em03_spawn_effect(s);
   if(effect)return stop(s,s->spawn_effect.frontier?s->spawn_effect.frontier:0x306528,effect);
   status=GH_ACTOR_MOTION_UNSUPPORTED;
  }
  if(status!=GH_ACTOR_MOTION_UNSUPPORTED||s->solids.frontier!=0x14b730||s->solids.stage!=4)
   return stop(s,s->solids.frontier,status);
  s->stage=8;}
 if(s->stage==8){if(!s->b.node_names)return stop(s,0x14b730,GH_ACTOR_MOTION_UNSUPPORTED);gh_player_nodes_status status=gh_enemy_node_cache_initialize_002055b8(&s->nodes,&s->solids,s->b.node_names);if(status!=GH_PLAYER_NODES_UNSUPPORTED||s->nodes.frontier!=0x205ae4||s->nodes.stage!=2)return stop(s,s->nodes.frontier,GH_ACTOR_MOTION_UNSUPPORTED);s->stage=9;}
 if(s->stage==9){gh_actor_motion_status status=gh_enemy_timers_with_weapon_00205ae4(&s->timers,&s->nodes,s->b.numeric_policy,s->b.actors,s->b.weapon_scroll,&s->b.shapes);if(status!=GH_ACTOR_MOTION_UNSUPPORTED||s->timers.frontier!=0x2064fc||s->timers.stage!=2)return stop(s,s->timers.frontier,status);s->stage=10;}
 if(s->stage==10){gh_actor_motion_status status=gh_enemy_behavior_initialize_002064fc(&s->behavior,&s->timers);if(status!=GH_ACTOR_MOTION_UNSUPPORTED||s->behavior.frontier!=0x1fe218||s->behavior.stage!=2)return stop(s,s->behavior.frontier,status);
  const gh_late_boss *late=gh_late_boss_placement(&s->request,s->b.entry.work->room);
  if((late&&(late->dependency==0x256||late->dependency==0x260||late->dependency==0x264))||
     gh_enemy252_is_r302_entry(&s->request,s->b.entry.work->room)){
   if(gh_game_cockpit_register_boss_00206fc0(s->b.cockpit,s->b.entry.work,&s->entry.object.view))
    return stop(s,0x206fc0,GH_ACTOR_MOTION_UNSUPPORTED);
   s->entry.object.view.bytes[0x615]=1;
  }
  if(gh_enemy203_is_boss_entry(&s->request,s->b.entry.work->room)){
   if(gh_game_cockpit_register_boss_00206fc0(s->b.cockpit,s->b.entry.work,&s->entry.object.view))
    return stop(s,0x206fc0,GH_ACTOR_MOTION_UNSUPPORTED);
   s->entry.object.view.bytes[0x615]=1;
  }
  const int em06_boss=gh_enemy_is_cem00_placement(&s->request,s->b.entry.work->room)&&
      s->request.object_kind==0x206&&
      (s->request.dependency_kind!=0x21c||((const uint8_t *)s->b.entry.work)[0x5b1]!=8);
  if ((late && (late->dependency == 0x275 || late->dependency == 0x276)) ||
      (gh_enemy204_is_r103_entry(&s->request, s->b.entry.work->room) && s->request.entry_number < 2) ||
      em06_boss || gh_enemy278_is_r303_entry(&s->request, s->b.entry.work->room)) {
    if (gh_game_cockpit_register_middle_boss_0013f558(s->b.cockpit, s->b.entry.work, &s->entry.object.view))
      return stop(s, 0x13f558, GH_ACTOR_MOTION_UNSUPPORTED);
    s->entry.object.view.bytes[0x616] = 1;
  }
  /*42F830[dep-208]:21F->206F78,279->206F40. The original
   * clone bit skips only21F's HUD call;616 is set in both branches. */
  const int em1f_middle = s->request.object_kind == 0x21f && s->request.dependency_kind == 0x21f &&
                          (gh_enemy_stage7_is_cem00_entry(&s->request, s->b.entry.work->room)||
                           gh_enemy_entry_model_is_em1f_clone(&s->entry.initialize.model.model)) &&
                          s->b.entry.work->room == 0x703;
  const int em79_middle = late && late->dependency == 0x279 && s->b.entry.work->room == 0x804;
  if (em1f_middle || em79_middle) {
    const uint8_t *p = s->entry.object.view.bytes;
    if (!em1f_middle || !(r202_spawn_word(p + 0x16d4) & 0x100000u)) {
      if (gh_game_cockpit_register_middle_boss_0013f558(s->b.cockpit, s->b.entry.work,
                                                        &s->entry.object.view))
        return stop(s, 0x13f558, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    s->entry.object.view.bytes[0x616] = 1;
  }
  s->stage=11;}
 if(s->stage==11){gh_actor_motion_status status=gh_enemy_hitareas_initialize_00207018(&s->hitareas,&s->behavior,&s->b.shapes);if(status!=GH_ACTOR_MOTION_UNSUPPORTED||s->hitareas.frontier!=0x26b9e8||s->hitareas.stage!=4)return stop(s,s->hitareas.frontier,status);s->stage=12;}
 if(s->stage==12){int result=0;gh_actor_motion_status status=gh_enemy_finalize_with_world_light_00207d40(&s->final,&s->hitareas,s->b.world_light,&result);if(status||result!=1||!s->final.complete)return stop(s,s->final.frontier,status?status:GH_ACTOR_MOTION_ARGUMENT);s->stage=13;}
 s->frontier=0;*original=&s->entry.object;return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_enemy_actor_release_lights_native(gh_enemy_actor *s)
{
 if(!s)return GH_ACTOR_MOTION_ARGUMENT;
 if(!s->bound||s->request.dependency_kind!=0x26a||!s->entry.object.view.bytes||
    (s->final.stage!=1&&s->final.stage!=2))return GH_ACTOR_MOTION_OK;
 gh_game_world_light *light=s->b.world_light;
 if(!light||!light->constructed||!light->ready){s->frontier=0x2d9158;return GH_ACTOR_MOTION_UNSUPPORTED;}
 const unsigned count=r202_spawn_word(light->scalar+0x78);
 if(count>256){s->frontier=0x2d9158;return GH_ACTOR_MOTION_UNSUPPORTED;}
 const void *owner=s->entry.object.view.bytes;
 /* Keep the dense light order and every foreign owner. Repeated id2 is
  * intentional in2D98C0. This is host borrow cleanup, not an invented cEm
  * in-game destructor call (original lights only compare owner addresses). */
 for(unsigned i=0;i<count;i++)if(light->native_light_owners[i]==owner){
  const uint8_t *r=light->scalar+0x80+i*0x70;
  const unsigned id=r[2]|(unsigned)r[3]<<8;
  if(!id||(r[0]==0xff&&!r[1])){s->frontier=0x2d9158;return GH_ACTOR_MOTION_UNSUPPORTED;}
 }
 for(unsigned i=0;i<r202_spawn_word(light->scalar+0x78);){
  if(light->native_light_owners[i]!=owner){i++;continue;}
  const uint8_t *r=light->scalar+0x80+i*0x70;const uint16_t id=(uint16_t)(r[2]|(unsigned)r[3]<<8);
  if(gh_game_world_light_remove_owned_002d9158(light,id,owner)){s->frontier=0x2d9158;return GH_ACTOR_MOTION_UNSUPPORTED;}
 }
 return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_actor_shutdown_native(gh_enemy_actor*s){
 if(!s)return GH_ACTOR_MOTION_ARGUMENT;if(s->entry.published){unsigned index=(unsigned)s->entry.slot;if(index>=64||!s->entry.b.init||s->entry.b.init->enemy_actors[index]!=&s->entry.object)return GH_ACTOR_MOTION_BUSY;}
 uint32_t cancelled_at=0;gh_actor_motion_status cancelled=gh_enemy_d140_cancel_native(s,&cancelled_at);if(cancelled)return stop(s,cancelled_at,cancelled);
 /* Manager/event teardown can reach the native abort after the original
  * 312708 mark, without invoking the full 202058 wrapper a second time. */
 if (s->em11_child.object && s->em11_child.object->view.bytes &&
     (r202_spawn_word(s->em11_child.object->view.bytes + 0x250) & 0x80000000u)) {
   gh_actor_motion_status bank = gh_enemy211_child_defer_bank(s, &cancelled_at);
   if (bank)
     return stop(s, cancelled_at ? cancelled_at : 0x305778, bank);
 }
 if (s->r506_37a.object && s->r506_37a.object->r506_parent) {
   gh_om_object *o = s->r506_37a.object;
   if (o->r506_parent != &s->entry || !o->initialization || !gh_om_r506_37a_resource(o) ||
       gh_actor_model_clear_external_parent(&o->initialization->model, o))
     return GH_ACTOR_MOTION_BUSY;
   o->r506_parent = NULL;
   memset(s->entry.object.view.bytes + 0x708, 0, 4);
 }
 gh_enemy211_child_cancel_native(s);
 gh_actor_motion_status status=gh_enemy_actor_release_lights_native(s);if(status)return status;
 status=gh_enemy_timers_release_native(&s->timers);if(status)return status;
 status=gh_enemy_hitareas_abort_prefix(&s->hitareas);if(status)return status;status=gh_enemy_solids_abort_prefix(&s->solids);if(status)return status;
 gh_actor_model_status released=gh_enemy_entry_tail_abort(&s->tail);
 if(released)return GH_ACTOR_MOTION_BUSY;
 gh_game_cockpit_forget_r104_boss(s->b.cockpit,&s->entry.object.view);
 gh_game_cockpit_forget_middle_boss(s->b.cockpit,&s->entry.object.view);
 released=gh_enemy_entry_abort_prefix(&s->entry);if(released)return released==GH_ACTOR_MODEL_BUSY?GH_ACTOR_MOTION_BUSY:GH_ACTOR_MOTION_CALLEE;*s=(gh_enemy_actor){0};return GH_ACTOR_MOTION_OK;
}
