#include "game_collision_pair_shapes.h"
#include "game_om30e.h"
#include "game_actor_external_parent.h"
#include "game_hitarea_objects.h"
#include "game_om300_retire.h"
#include "game_effect_create.h"
#include "game_enemy_em11_child.h"
#include "game_om_frame.h"
#include "game_om_fragments.h"
#include "game_om303.h"
#include "game_om31a.h"
#include "game_om339.h"
#include "game_om355.h"
#include "game_om041c.h"
#include "game_om382.h"
#include "game_om3bb.h"
#include "game_om3b3.h"
#include "game_om_card.h"
#include "game_object_sound.h"
#include "game_om307.h"
#include "game_om311.h"
#include "game_om322.h"
#include "game_om323.h"
#include "game_om346.h"
#include "game_om35d.h"
#include "game_om35a.h"
#include "game_om35ef.h"
#include "game_om3b5.h"
#include "game_om359.h"
#include "game_om31f.h"
#include "game_om354.h"
#include "game_om371.h"
#include "game_om3ea.h"
#include "game_om350.h"
#include "game_hitarea_internal.h"
#include <string.h>
#include <stdlib.h>

static uint32_t word(const uint8_t *p)
{
 uint32_t value;
 memcpy(&value,p,4);
 return value;
}

static void put(uint8_t *p,uint32_t value)
{
 memcpy(p,&value,4);
}

static uint32_t om_kind(const gh_om_object *actor)
{
 return actor->runtime_created?actor->runtime_kind:actor->source.type;
}

static int r101_currency_item(const gh_om_object *actor)
{
 const unsigned kind=om_kind(actor);
 if(!actor->runtime_created)return (kind>=0x3d3&&kind<=0x3d5)||(actor->initialization&&actor->initialization->bindings&&actor->initialization->bindings->work&&
  gh_om_placed_item_class(actor,actor->initialization->bindings->work->room));
 const gh_om_init_state *init=actor->initialization;
 return init&&init->bindings&&init->bindings->work&&
     gh_om_currency_item(actor,init->bindings->work->room);
}

static int weapon_destructor(uint32_t kind)
{
 return kind==0x373||kind==0x36a||kind==0x36e||kind==0x3b8||kind==0x363||kind==0x365||kind==0x37e||kind==0x3b1||kind==0x376||gh_om_placed_weapon_kind(kind);
}

static uint32_t class_vtable(const gh_om_object *actor)
{
 const gh_om_fragment_profile *fragment=gh_om_fragment_profile_for(om_kind(actor));
 if(fragment)return fragment->vtable;
 if(om_kind(actor)==0x3ea)return 0x429620;
 if(om_kind(actor)==0x3b0)return 0x428588;
 if(om_kind(actor)==0x425)return 0x422240;
 if(om_kind(actor)==0x41b)return 0x421a08;
 if(om_kind(actor)==0x300)return 0x422f90;
 if(om_kind(actor)==0x30f)return 0x423d40;
 if(om_kind(actor)==0x303)return 0x423230;
 if(om_kind(actor)==0x304)return 0x423338;
 if(om_kind(actor)==0x305)return 0x423400;
 if(om_kind(actor)==0x307)return 0x423608;
 if(om_kind(actor)==0x30a)return 0x4238d8;
 if(om_kind(actor)==0x411)return 0x4210d0;
 if(om_kind(actor)==0x410)return 0x420fe0;
 if(om_kind(actor)==0x419)return 0x421848;
 if(om_kind(actor)==0x41a)return 0x421938;
 if(om_kind(actor)==0x42e)return 0x422858;
 if(om_kind(actor)==0x41f)return 0x421d68;
 if(om_kind(actor)==0x412)return 0x4211d8;
 if(om_kind(actor)==0x413)return 0x4212e8;
 if(om_kind(actor)==0x30e)return 0x423c70;
 if(gh_om_simple_box_kind(om_kind(actor)))return gh_om_simple_box_vtable(om_kind(actor));
 if(om_kind(actor)==0x310)return 0x423e48;
 if(om_kind(actor)==0x311)return 0x423f58;
 if(om_kind(actor)==0x313)return 0x424128;
 if(om_kind(actor)==0x320)return 0x424c30;
 if(om_kind(actor)==0x322)return 0x424e18;
 if(om_kind(actor)==0x323)return 0x424f28;
 if(om_kind(actor)==0x324)return 0x425000;
 if(om_kind(actor)==0x326)return 0x4251c0;
 if(om_kind(actor)==0x33f)return 0x4267f8;
 if(om_kind(actor)==0x346)return 0x426e78;
 if(om_kind(actor)==0x314)return 0x4241f0;
 if(om_kind(actor)==0x354)return 0x427690;
 if(om_kind(actor)==0x421)return 0x421f20;if(om_kind(actor)==0x422)return 0x421fe8;
 if(om_kind(actor)==0x426)return 0x422308;
 if(om_kind(actor)==0x416)return 0x421590;
 if(om_kind(actor)==0x42c)return 0x4226a8;if(om_kind(actor)==0x42b)return 0x422560;
 if(om_kind(actor)==0x423)return 0x4220b0;if(om_kind(actor)==0x424)return 0x422178;if(om_kind(actor)==0x428)return 0x4223d0;
 if(om_kind(actor)==0x429)return 0x422498;if(om_kind(actor)==0x420)return 0x421e38;if(om_kind(actor)==0x42d)return 0x422770;
 if(om_kind(actor)==0x35d)return 0x428090;
 if(om_kind(actor)==0x308)return 0x423700;
 if(om_kind(actor)==0x301)return 0x423078;
 if(om_kind(actor)==0x309)return 0x4237e8;
 if(om_kind(actor)==0x325)return 0x4250f0;
 if(om_kind(actor)==0x30b)return 0x4239c8;
 if(om_kind(actor)==0x30c)return 0x423ab8;
 if(om_kind(actor)==0x317)return 0x4243f0;
 if(om_kind(actor)==0x318)return 0x4244d8;
 if(om_kind(actor)==0x319)return 0x4245c0;
 if(om_kind(actor)==0x331)return 0x425b90;
 if(om_kind(actor)==0x351)return 0x427400;
 if(om_kind(actor)==0x31a)return 0x4246a8;
 if(om_kind(actor)==0x31f)return 0x424b68;
 if(om_kind(actor)==0x332)return 0x425c78;
 if(om_kind(actor)==0x333)return 0x425d48;
 if(om_kind(actor)==0x338)return 0x426180;
 if(om_kind(actor)==0x339)return 0x426268;
 if(om_kind(actor)==0x353)return 0x4275c8;
 if(om_kind(actor)==0x355)return 0x4277b8;
 if(om_kind(actor)==0x356)return 0x427880;
 if(om_kind(actor)==0x358)return 0x427b20;
 if(om_kind(actor)==0x35b||om_kind(actor)==0x34e||om_kind(actor)==0x40b||om_kind(actor)==0x40f||om_kind(actor)==0x41e)return 0x428a20;
 if(om_kind(actor)==0x3b5)return 0x428840;
 if(om_kind(actor)==0x3b6)return 0x428928;
 if(actor->runtime_created&&om_kind(actor)==0x3b2)return 0x428650;
 if(actor->runtime_created&&om_kind(actor)==0x3b3)return 0x428778;
 if(actor->runtime_created&&om_kind(actor)==0x427)return 0x428a20;
 if(gh_om_r204_book_owner(actor))return 0x428a20;
 if(om_kind(actor)==0x34f)return 0x427230;
 if(om_kind(actor)==0x35a)return 0x427e60;
 if(om_kind(actor)==0x35e)return 0x428160;
 if(om_kind(actor)==0x35f)return 0x428228;
 if(om_kind(actor)==0x40a)return 0x420920;
 if(om_kind(actor)==0x40d)return 0x420d68;
 if(om_kind(actor)==0x41d)return 0x421c80;
 if(om_kind(actor)==0x3da)return 0x429b88;
 if(om_kind(actor)==0x40e)return 0x420ef0;
 if(om_kind(actor)==0x40c)return 0x420ca0;
 if(om_kind(actor)==0x41c)return 0x421bb8;
 if(om_kind(actor)==0x430)return 0x422a80;
 if(om_kind(actor)==0x357)return 0x427a58;
 if(r101_currency_item(actor))return 0x429b88;
 if(weapon_destructor(om_kind(actor)))return 0x42aa98;
 if(actor->runtime_created&&om_kind(actor)==0x364)return 0x4282f0;
 if(actor->runtime_created&&om_kind(actor)==0x359)return 0x427cf0;
 if(actor->runtime_created&&om_kind(actor)==0x35c)return 0x427f48;
 if(actor->runtime_created&&om_kind(actor)==0x350)return 0x4272f8;
 if(actor->runtime_created&&om_kind(actor)==0x371)return 0x4283d8;
 if(actor->runtime_created&&om_kind(actor)==0x3bb)return 0x428b58;
 if(actor->runtime_created&&om_kind(actor)==0x3bd)return 0x428c20;
 if(actor->runtime_created&&om_kind(actor)==0x3be)return 0x4290c8;
 if(actor->runtime_created&&gh_om_runtime_field_item(om_kind(actor)))return 0x429b88;
 if(gh_om_card_resource(actor))return 0x429ec8;
 if(actor->runtime_created&&om_kind(actor)==0x3eb)return 0x4296f0;
 return 0;
}

static gh_om_object *registered_om(gh_om_factory *factory,uint32_t handle)
{
 void *object=NULL;
 if(!factory||!factory->bound||
    gh_room_object_lookup(factory->bindings.pools,handle,GH_ROOM_OBJECT_OM,factory,&object))return NULL;
 gh_om_object *actor=object;
 if(!actor||actor->handle!=handle||!actor->registered||!actor->view.bytes||!actor->initialization)
  return NULL;
 if(actor->runtime_created&&gh_om_item_factory_class(om_kind(actor))&&!gh_om_runtime_item_class(actor))return NULL;
 const uint32_t vtable=class_vtable(actor);
 if(!vtable||actor->view.original_vtable214!=vtable)return NULL;
 if(om_kind(actor)==0x3ea)return actor->view.size==0x610&&actor->stage==7&&actor->initialization->stage==3&&gh_om3ea_resource(actor)?actor:NULL;
 if(om_kind(actor)==0x40e)return gh_ol0e_registered_owner(&actor->initialization->model,NULL)==actor?actor:NULL;
 if(om_kind(actor)==0x3b0){const gh_om3b0_state *s=(const gh_om3b0_state*)actor->initialization;
  return !actor->runtime_created&&actor->view.size==0x640&&actor->stage==7&&s->stage==3&&s->common.stage==3?actor:NULL;
 }
 if(om_kind(actor)==0x3b5||om_kind(actor)==0x3b6)
  return gh_om3b5_registered_owner(&actor->initialization->model,NULL)==actor?actor:NULL;
 if(om_kind(actor)==0x3c6||om_kind(actor)==0x3c7)return gh_om_r204_book_owner(actor)==factory?actor:NULL;
 if (om_kind(actor) == 0x3b3) {
   const gh_actor_model *m = &actor->initialization->model;
   return actor->r300_3b3_factory == factory &&
                  (gh_om3b3_registered_owner(m, NULL) == actor || gh_om3b3_retirement_owner(m) == actor)
              ? actor
              : NULL;
 }
 if (actor->runtime_created && (om_kind(actor) == 0x3b2 || om_kind(actor) == 0x427)) {
   const gh_actor_model *m = &actor->initialization->model;
   const uint16_t kind = om_kind(actor);
   return factory->bindings.work && (factory->bindings.work->room == 0x501 ||
                  (factory->bindings.work->room == 0x301 && kind == 0x3b2 && actor->cannon3b2_factory == factory)) &&
                  actor->runtime_resource_id == 0xffff && !actor->source.bytes && actor->stage == 4 &&
                  actor->acquired && actor->initialization->stage == 3 &&
                  actor->view.size == (kind == 0x3b2 ? 0x770u : 0x600u) && m->native_identity == m &&
                  m->ready && m->parts_ready && m->root.bytes == actor->view.bytes &&
                  m->pools == factory->bindings.pools && m->work == factory->bindings.work &&
                  actor->resource_manager && actor->resource.file_extent_known &&
                  actor->resource.file_extent <= actor->resource.size &&
                  !gh_game_objects_validate_source(actor->resource_manager, &actor->resource.source,
                                                   actor->resource.bytes, actor->resource.file_extent)
              ? actor
              : NULL;
 }
 if(actor->runtime_created&&om_kind(actor)==0x353)
  return actor->view.size>=0x630&&actor->initialization->stage==4?actor:NULL;
 if(actor->runtime_created&&om_kind(actor)==0x364)
  return actor->view.size==0x680&&((gh_om364_state *)actor->initialization)->setup_stage==8?actor:NULL;
 if(actor->runtime_created&&om_kind(actor)==0x359)
  return actor->view.size==0xa00&&((gh_om359_state*)actor->initialization)->stage==17?actor:NULL;
 if(actor->runtime_created&&om_kind(actor)==0x350)
  {const gh_actor_model*m=&actor->initialization->model;return actor->view.size==0x8d0&&actor->runtime_resource_id==0xffff&&!actor->source.bytes&&actor->stage==4&&actor->initialization->stage==13&&m->native_identity==m&&m->root.bytes==actor->view.bytes&&m->root.original_vtable214==0x4272f8&&m->ready&&m->parts_ready&&m->pools==factory->bindings.pools&&m->work==factory->bindings.work?actor:NULL;}
 if(actor->runtime_created&&om_kind(actor)==0x371)
  {const gh_actor_model*m=&actor->initialization->model;
   return actor->view.size==0x610&&actor->runtime_resource_id==0xffff&&!actor->source.bytes&&actor->stage==4&&actor->initialization->stage==5&&m->native_identity==m&&m->root.bytes==actor->view.bytes&&m->root.original_vtable214==0x4283d8&&m->ready&&m->parts_ready&&m->pools==factory->bindings.pools&&m->work==factory->bindings.work?actor:NULL;}
 if(actor->runtime_created&&om_kind(actor)==0x35c)
  return actor->view.size==0x630&&actor->initialization->stage==4?actor:NULL;
 if (actor->runtime_created && om_kind(actor) == 0x3bb) {
   const gh_om_init_state *s = actor->initialization;
   const gh_actor_model *m = &s->model;
   return actor->view.size == 0x610 && actor->stage == 4 && !actor->source.bytes &&
                  actor->runtime_resource_id == 0xffff && actor->resource.kind == 0x3bb && s->stage == 5 &&
                  s->object == actor && s->bindings && s->bindings == factory->bindings.initializer &&
                  s->bindings->init && m->native_identity == m && m->root.bytes == actor->view.bytes &&
                  m->root.original_vtable214 == vtable && m->pools == factory->bindings.pools && m->work &&
                  m->work == factory->bindings.work && m->work->room == 0x204
              ? actor
              : NULL;
 }
 if(actor->runtime_created&&om_kind(actor)==0x3bd)
  return actor->view.size==0x640&&actor->initialization->stage==8?actor:NULL;
 if(actor->runtime_created&&om_kind(actor)==0x3be)
  return actor->view.size==0x630&&((gh_om3be_state *)actor->initialization)->stage==9?actor:NULL;
 if(actor->runtime_created&&!weapon_destructor(om_kind(actor))){
  if(r101_currency_item(actor)||gh_om_runtime_field_item(om_kind(actor)))
   return actor->view.size>=0x690&&actor->initialization->stage==4?actor:NULL;
  if(om_kind(actor)==0x3da)
   return actor->view.size>=0x690&&actor->initialization->stage==4&&(word(actor->view.bytes+0x560)==0x905||word(actor->view.bytes+0x560)==0xa5d||
    (factory->bindings.work&&factory->bindings.work->room==0x204&&word(actor->view.bytes+0x560)==0x904)||
    gh_om_r500_rescue_ticket(actor))?actor:NULL;
  if(gh_om_card_resource(actor))return actor->r007_card_initialized&&actor->initialization->stage==3?actor:NULL;
  return om_kind(actor)==0x3eb&&actor->view.size>=0x610&&
         actor->initialization->stage==3?actor:NULL;
 }
 if(om_kind(actor)==0x42c)return gh_ol2c_registered_owner(&actor->initialization->model,NULL)==actor?actor:NULL;
 if(om_kind(actor)==0x42b)return gh_ol2b_registered_owner(&actor->initialization->model,NULL)==actor?actor:NULL;
 if(om_kind(actor)==0x425){const gh_ol25_state*s=(const gh_ol25_state*)actor->initialization;
  return !actor->runtime_created&&actor->view.size==0x600&&s->stage==3&&s->common.stage==3&&
   actor->resource_manager&&!gh_game_objects_validate_source(actor->resource_manager,&actor->resource.source,
    actor->resource.bytes,actor->resource.file_extent)?actor:NULL;
 }
 if(om_kind(actor)==0x300)
  return actor->view.size>=0x648&&actor->initialization->stage==7?actor:NULL;
 if(om_kind(actor)==0x30f)
  return actor->view.size==0x8f0&&actor->initialization->stage==7?actor:NULL;
 if(om_kind(actor)==0x333)
  return actor->view.size>=0x8f0&&actor->initialization->stage==7?actor:NULL;
 if (om_kind(actor) == 0x416 || om_kind(actor) == 0x358 || om_kind(actor) == 0x35b ||
     om_kind(actor) == 0x34e || om_kind(actor) == 0x40b || om_kind(actor) == 0x40f ||
     om_kind(actor) == 0x41e) {
   const gh_actor_model *m = &actor->initialization->model;
   return !actor->runtime_created && actor->view.size == (om_kind(actor) == 0x416 ? 0x610u : 0x600u) &&
                  actor->initialization->stage == 3 && m->native_identity == m &&
                  m->root.bytes == actor->view.bytes && actor->resource_manager &&
                  !gh_game_objects_validate_source(actor->resource_manager, &actor->resource.source,
                                                   actor->resource.bytes, actor->resource.file_extent)
              ? actor
              : NULL;
 }
 if(om_kind(actor)==0x31f)return actor->stage==7&&((gh_om31f_state*)actor->initialization)->stage==12&&gh_om31f_registered_owner(&actor->initialization->model,NULL)==actor?actor:NULL;
 if(om_kind(actor)==0x34f)return !actor->runtime_created&&actor->view.size==0x7a0&&actor->initialization->stage==6?actor:NULL;
 if(om_kind(actor)==0x35a){
  const gh_om35a_state *door=(const gh_om35a_state*)actor->initialization;
  return !actor->runtime_created&&actor->view.size==0x7a0&&door->stage==5&&door->common.model.native_identity==&door->common.model&&
    door->common.model.root.bytes==actor->view.bytes?actor:NULL;
 }
 if(om_kind(actor)==0x356)
  return actor->view.size>=0x600&&actor->initialization->stage==3?actor:NULL;
 if(om_kind(actor)==0x307)
  return actor->view.size>=0xce0&&((gh_om307_state *)actor->initialization)->stage==8?actor:NULL;
 if(om_kind(actor)==0x311)
  return actor->view.size>=GH_OM311_BYTES&&((gh_om311_state *)actor->initialization)->stage==5?actor:NULL;
 if(gh_om_plank_kind(om_kind(actor)))
  return actor->view.size==0x9e0&&((gh_om_plank_state *)actor->initialization)->stage==6?actor:NULL;
 if(om_kind(actor)==0x412||om_kind(actor)==0x413)
  return actor->view.size==0xd40&&((gh_om346_state*)actor->initialization)->stage==8?actor:NULL;
 if(om_kind(actor)==0x346)
  return actor->view.size>=0xda0&&((gh_om346_state *)actor->initialization)->stage==8?actor:NULL;
 if(om_kind(actor)==0x314)return actor->view.size==0x6b0&&actor->initialization->stage==8?actor:NULL;
 if(om_kind(actor)==0x421||om_kind(actor)==0x422)return (om_kind(actor)==0x421?gh_ol21_registered_owner(&actor->initialization->model,NULL):gh_ol22_registered_owner(&actor->initialization->model,NULL))==actor?actor:NULL;
 if(om_kind(actor)==0x426)return actor->view.size==0x610&&actor->initialization->stage==3?actor:NULL;
 if(om_kind(actor)==0x429)return actor->view.size==0x770&&actor->initialization->stage==3?actor:NULL;
 if(om_kind(actor)==0x423||om_kind(actor)==0x428)return gh_ol23_28_registered_owner(&actor->initialization->model,NULL)==actor?actor:NULL;
 if(om_kind(actor)==0x420||om_kind(actor)==0x42d)return actor->view.size==0x6b0&&actor->initialization->stage==6?actor:NULL;
 if(om_kind(actor)==0x354)
  return actor->view.size>=0x6b0&&actor->initialization->stage==6?actor:NULL;
 if(om_kind(actor)==0x35e||om_kind(actor)==0x35f)return actor->view.size==(om_kind(actor)==0x35e?0x630u:0x780u)&&((gh_om35ef_state*)actor->initialization)->stage==5?actor:NULL;
 if(om_kind(actor)==0x40a||om_kind(actor)==0x40d||om_kind(actor)==0x41d||om_kind(actor)==0x424)return gh_om_door2_registered_owner(&actor->initialization->model,NULL)==actor?actor:NULL;
 if(om_kind(actor)==0x35d)
  return actor->view.size>=0xb00&&((gh_om35d_state *)actor->initialization)->stage==6?actor:NULL;
 if(om_kind(actor)==0x355)
  return actor->view.size>=GH_OM355_BYTES&&actor->initialization->stage==4?actor:NULL;
 if(om_kind(actor)==0x430||om_kind(actor)==0x40c||om_kind(actor)==0x41c||om_kind(actor)==0x357){
  const size_t extent=om_kind(actor)==0x430?GH_OL30_BYTES:om_kind(actor)==0x40c?GH_OM40C_BYTES:om_kind(actor)==0x357?GH_OM357_BYTES:GH_OM041C_BYTES;
  return actor->view.size>=extent&&((gh_om041c_state *)actor->initialization)->initialized?actor:NULL;
 }
 if(r101_currency_item(actor))
  return actor->view.size>=0x690&&actor->initialization->stage==4?actor:NULL;
 if(weapon_destructor(om_kind(actor)))
  return actor->view.size>=0x790&&actor->initialization->stage==6?actor:NULL;
 const gh_om_fragment_profile *fragment=gh_om_fragment_profile_for(om_kind(actor));
 if(fragment)
  return actor->view.size>=fragment->bytes&&((gh_om303_state *)actor->initialization)->stage==5?actor:NULL;
 if(om_kind(actor)==0x313||om_kind(actor)==0x331)
  return actor->view.size>=0x8f0&&actor->initialization->stage==7?actor:NULL;
 if(om_kind(actor)==0x351)
  return actor->view.size>=0x690&&actor->initialization->stage==5?actor:NULL;
 size_t extent;
 switch(om_kind(actor)){
 case 0x303:extent=0x9e0;break;
 case 0x304:extent=0x850;break;
 case 0x305:extent=0x860;break;
 case 0x30a:extent=0x9c0;break;
 case 0x411:extent=0xb40;break;
 case 0x410:case 0x419:case 0x42e:case 0x41f:extent=0x8a0;break;
 case 0x41a:extent=0x9c0;break;
 case 0x41b:extent=0x8e0;break;
 case 0x30e:case 0x330:case 0x431:case 0x406:case 0x407:case 0x408:case 0x409:extent=0x610;break;
 case 0x310:extent=0x920;break;
 case 0x320:extent=0x800;break;
 case 0x324:case 0x326:extent=0x610;break;
 case 0x33f:extent=0xb40;break;
 case 0x308:extent=0x910;break;
 case 0x309:case 0x325:extent=0x9c0;break;
 case 0x31a:extent=GH_OM31A_BYTES;break;
 case 0x301:case 0x30b:case 0x30c:case 0x332:extent=0x8a0;break;
 case 0x317:case 0x318:extent=0x860;break;
 case 0x319:extent=0x800;break;
 case 0x338:extent=GH_OM338_BYTES;break;
 case 0x339:extent=GH_OM339_BYTES;break;
 default:return NULL;
 }
 unsigned stage=om_kind(actor)==0x310?6:5;
 return actor->view.size>=extent&&((gh_om303_state *)actor->initialization)->stage==stage?actor:NULL;
}

static gh_room_pool_status fail(uint32_t *frontier,uint32_t entry)
{
 if(frontier)*frontier=entry;
 return GH_POOL_UNSUPPORTED;
}

gh_room_pool_status gh_om_retire_player_paper_borrow(gh_om_factory *factory,
 gh_actor_model *player,uint32_t *frontier)
{
 if(!factory||!factory->bound||!factory->bindings.work||
    (factory->bindings.work->room!=0x105&&factory->bindings.work->room!=0x103&&
     factory->bindings.work->room!=0x102&&factory->bindings.work->room!=2)||
    !player||!player->ready||player->native_identity!=player||player->pools!=factory->bindings.pools||
    !player->root.bytes||player->root.size<0x6ac||
    (word(player->root.bytes+0x250)&0xe0000000u)!=0xe0000000u)
  return fail(frontier,0x100ed8);
 gh_om_object *paper=registered_om(factory,word(player->root.bytes+0x6a8));
 if(!paper||!paper->runtime_created||om_kind(paper)!=0x376||
    (word(paper->view.bytes+0x250)&0xe0000000u)!=0xe0000000u)
  return fail(frontier,0x100ed8);
 gh_actor_model *model=&paper->initialization->model;
 /* Both actors are already inert. The original part pointed into PL00.
    Drop the host lifetime reference without running the gameplay throw. */
 if(model->external_owner!=paper||model->external_parent!=player||
    model->external_parent_index!=2||word(paper->view.bytes+0x604)!=2||
    gh_actor_model_clear_external_parent(model,paper))
  return fail(frontier,0x100ed8);
 return GH_POOL_OK;
}

uint32_t gh_om_retire_entry(uint32_t kind)
{
 if(kind==0x3ea)return 0x1be8f0;
 if(kind==0x421)return 0x17d638;if(kind==0x422)return 0x17e1c0;
 if(gh_om_placed_weapon_kind(kind))return 0x1c91b0;
 const gh_om_fragment_profile *fragment=gh_om_fragment_profile_for(kind);
 if(fragment)return fragment->destructor;
 if(gh_om_runtime_field_item(kind))return 0x1c00c8;
 switch(kind){
 case 0x425:return 0x17ec40;
 case 0x41b:return 0x17ac30;
 case 0x300:return 0x1867c0;
 case 0x301:return 0x186a20;
 case 0x30f:return 0x18ef30;
 case 0x303:return 0x187a50;
 case 0x304:return 0x187d10;
 case 0x305:return 0x188af0;
 case 0x307:return 0x189008;
 case 0x30a:return 0x18c120;
 case 0x411:return 0x174830;
 case 0x410:return 0x173a78;
 case 0x419:return 0x179050;
 case 0x41a:return 0x179de0;
 case 0x41f:return 0x17c6a8;
 case 0x42e:return 0x1818c0;
 case 0x412:return 0x175630;
 case 0x413:return 0x176cb8;
 case 0x313:return 0x191dc0;
 case 0x30e:return 0x18ecd0;
 case 0x406:return 0x170570;
 case 0x407:return 0x170800;
 case 0x408:return 0x170a90;
 case 0x409:return 0x170d20;
 case 0x431:return 0x183380;
 case 0x310:return 0x18f1a0;
 case 0x311:return 0x190250;
 case 0x320:return 0x195ca8;
 case 0x322:return 0x1960e0;
 case 0x323:return 0x197708;
 case 0x324:return 0x198ce0;
 case 0x326:return 0x199df8;
 case 0x33f:return 0x19f130;
 case 0x346:return 0x1a0df0;
 case 0x314:return 0x192028;
 case 0x416:
   return 0x178848;
 case 0x42c:
   return 0x1809b0;
 case 0x42b:
   return 0x17fc30;
 case 0x423:
   return 0x17e8b0;
 case 0x424:
   return 0x17ead0;
 case 0x428:
   return 0x17f2f8;
 case 0x354:
   return 0x1a81d8;
 case 0x426:
   return 0x17ee78;
 case 0x429:
   return 0x17f5a8;
 case 0x420:
   return 0x17d460;
 case 0x42d:
   return 0x1816c0;
 case 0x35d:return 0x1ae8b0;case 0x35e:return 0x1b02c8;case 0x35f:return 0x1b0ba8;case 0x40a:return 0x170f38;case 0x40d:return 0x171b48;case 0x41d:return 0x17c4e0;
 case 0x308:return 0x18a620;
 case 0x309:return 0x18b318;
 case 0x325:return 0x199040;
 case 0x30b:return 0x18cf28;
 case 0x30c:return 0x18dce0;
 case 0x317:return 0x192a38;
 case 0x318:return 0x192cc0;
 case 0x319:return 0x192ff0;
 case 0x330:return 0x19c150;
 case 0x331:return 0x19c3a8;
 case 0x351:return 0x1a6038;
 case 0x31a:return 0x193278;
 case 0x31f:return 0x193fd8;
 case 0x332:return 0x19c610;
 case 0x333:return 0x19d3c8;
 case 0x338:return 0x19df58;
 case 0x339:return 0x19e248;
 case 0x3b2:return 0x1b37a8;
 case 0x3b3:return 0x1b3a70;
 case 0x3c6:case 0x3c7:case 0x427:return 0x1b6f38;
 case 0x353:return 0x1a77f8;
 case 0x355:return 0x1a8380;
 case 0x356:return 0x1a8730;
 case 0x358:return 0x1a96c0;
 case 0x35b:case 0x34e:case 0x40b:case 0x40f:case 0x41e:return 0x1b6f38;
 case 0x359:return 0x1a9938;
 case 0x35c:return 0x1adbc0;
 case 0x350:return 0x1a5190;
 case 0x371:return 0x1b1b78;
 case 0x3b0:return 0x1b2520;
 case 0x3b5:return 0x1b5768;
 case 0x3b6:return 0x1b6758;
 case 0x34f:return 0x1a43b8;
 case 0x35a:return 0x1abe08;
 case 0x40c:return 0x1710f0;
 case 0x40e:return 0x171d20;
 case 0x41c:return 0x17b8f0;
 case 0x430:return 0x182908;
 case 0x357:return 0x1a8930;
 case 0x3db:case 0x3dc:case 0x3dd:case 0x3d3:case 0x3d4:case 0x3d5:return 0x1c00c8;
 case 0x373:
 case 0x36a:
 case 0x36e:
 case 0x3b8:
 case 0x363:
 case 0x365:
 case 0x37e:
 case 0x3b1:
 case 0x376:
 case 0x382:
 case 0x3b4:
 case 0x3a9:
 case 0x3aa:
   return 0x1c91b0;
 case 0x364:return 0x1b0d30;
 case 0x3bb:return 0x1b8140;
 case 0x3bd:return 0x1b87f0;
 case 0x3be:return 0x1b9030;
 case 0x3da:return 0x1c00c8;
 case 0x3e4:case 0x3e5:case 0x3e6:case 0x3e7:case 0x3e8:return 0x1c8fc8;
 case 0x3eb:return 0x1bf4b8;
 default:return 0;
 }
}

/* R304 REL1D4 creates OM353. Only the two mount branches call its
 * virtual Init at RELA7C. Leaving via area 5 still owns the factory
 * allocation and object resource, but no model, parts or sound links. */
static gh_om_object *pending_room_mount(gh_om_factory *factory, uint32_t handle)
{
  void *slot = NULL;
  if (!factory || !factory->bound || !factory->bindings.initializer ||
      gh_room_object_lookup(factory->bindings.pools, handle, GH_ROOM_OBJECT_OM, factory, &slot))
    return NULL;
  gh_om_object *o = slot;
  if (!o || !o->registered || o->handle != handle || o->runtime_resource_id != 0xffff ||
      o->allocation.pools != factory->bindings.pools || o->allocation.pointer != o->view.bytes ||
      !gh_om_pending_mount(o, factory->bindings.work) || word(o->view.bytes + 0x238) ||
      word(o->view.bytes + 0x144))
    return NULL;
  return o;
}

gh_room_pool_status gh_om_retire_mark_00312708(gh_om_factory *factory,uint32_t handle,
 gh_se_voice_engine *voices,uint32_t *frontier)
{
 if(frontier)*frontier=0;
 gh_om_object *object=registered_om(factory,handle);
 if(!object)object=pending_room_mount(factory,handle);
 if(!object)return GH_POOL_ARGUMENT;
 uint8_t *actor=object->view.bytes;
 if(word(actor+0x250)&0x80000000u)return GH_POOL_OK;
 if(object->runtime_created&&gh_om_item_factory_class(om_kind(object))&&!gh_om_runtime_item_resource(object))return GH_POOL_ARGUMENT;
 if(word(actor+0x214)!=class_vtable(object))return fail(frontier,0x312748);
 if (!object->initialization) {
   /* No model exists to borrow at 2CE488. Keep the real two-pass mark. */
   put(actor + 0x250, word(actor + 0x250) | 0x80000002u);
   return GH_POOL_OK;
 }
 gh_actor_model *model=&object->initialization->model;
 if(!voices||!model->ready||model->native_identity!=model||model->root.bytes!=actor)
  return fail(frontier,0x2cbe18);
 if(gh_se_voice_detach_actor_002ce488(voices,model)){
  uint32_t child=gh_se_voice_frontier(voices);
  return fail(frontier,child?child:0x2ce488);
 }
 /* Each admitted class dispatches (0,14E928). */
 put(actor+0x250,word(actor+0x250)|0x80000002u);
 return GH_POOL_OK;
}

static gh_hitarea_status release_hitarea(gh_hitarea_object *object,uint32_t *frontier)
{
 int original;
 gh_hitarea_status status=gh_hitarea_object_clear_shapes_001fd580(object,&original,frontier);
 if(status)return status;
 return gh_hitarea_object_release_empty_001fe278(object,frontier);
}

static gh_room_pool_status release_remaining_hitareas(gh_om300_retirement *state,
 gh_game_init_state *hitarea,gh_title_player_view *actor)
{
 if(!hitarea)return fail(&state->frontier,0x1fe370);
 if(!hitarea->hitarea_native){
  /* Original1FE398/1FE3D8 tests occupancy before reading actor+30.
   * A cold constructed empty pool has no native actor sidecar to query. */
  if(!hitarea->hitarea_cold_constructed)return fail(&state->frontier,0x1fe370);
  while(state->hitarea_cursor<416){unsigned i=state->hitarea_cursor;
   const uint8_t*bytes=i<160?hitarea->object_pool+0x60*i:hitarea->object_pool+0x3c00+0x70*(i-160);
   if(bytes[0x4a])return fail(&state->frontier,0x1fe370);
   ++state->hitarea_cursor;
  }
  return GH_POOL_OK;
 }
 if(hitarea->hitarea_native->owner!=hitarea)return fail(&state->frontier,0x1fe370);
 while(state->hitarea_cursor<416){
  unsigned i=state->hitarea_cursor, group=i<160?1:2;
  if(hitarea->hitarea_native->actors[i]==actor){
   uint8_t *bytes=group==1?hitarea->object_pool+0x60*i:hitarea->object_pool+0x3c00+0x70*(i-160);
   if(bytes[0x4a]){
    gh_hitarea_object unit={hitarea,bytes,group==1?0x60:0x70,hitarea->hitarea_generation,
     (uint16_t)i,(uint8_t)group,0,hitarea->hitarea_native->serials[i]};
    if(release_hitarea(&unit,&state->frontier))
     return fail(&state->frontier,state->frontier?state->frontier:0x1fe370);
   }
  }
  ++state->hitarea_cursor;
 }
 return GH_POOL_OK;
}

static gh_room_pool_status release_resource(gh_om300_retirement *state)
{
 const gh_om_factory_bindings *factory=&state->bindings.factory->bindings;
 gh_om_object *object=state->object;
 const uint32_t kind=om_kind(object);
 if (kind == 0x3b8) {
   int live = 0;
   if (gh_effect_create_actor_has_live_refs(state->bindings.effects.effects, &object->view, &live) || live)
     return fail(&state->frontier, 0x305b90);
   if (gh_om3b8_release_bank_pin(object))
     return fail(&state->frontier, 0x1ff0b0);
 }
 gh_game_objects *owner=factory->room_objects;
 int ready=0;
 gh_object_status result=gh_game_objects_check_ready_001ff238(owner,kind,factory->resources,&ready,&state->frontier);
 if(result!=GH_OBJECT_OK&&result!=GH_OBJECT_MISSING)
  return fail(&state->frontier,state->frontier?state->frontier:0x1fe9b8);
 if(!ready){
  owner=factory->objects;
  result=gh_game_objects_check_ready_001ff238(owner,kind,factory->resources,&ready,&state->frontier);
  if(result!=GH_OBJECT_OK&&result!=GH_OBJECT_MISSING)
   return fail(&state->frontier,state->frontier?state->frontier:0x1fe9b8);
 }
 if(!ready)return fail(&state->frontier,0x1fe9b8);
 if(owner!=object->resource_manager||!object->acquired)
  return fail(&state->frontier,0x1fed78);
 if(gh_game_objects_release_event_001fed78(owner,kind,object->resource.bytes,
    state->bindings.release_sound_slot,state->bindings.sound_context,&state->frontier))
  return fail(&state->frontier,state->frontier?state->frontier:0x1fed78);
 object->acquired=0;
 return GH_POOL_OK;
}

/* A resumed destructor has already overwritten the live Door2 vtable.
 * Only the SAME bound invocation may continue; producer admission stays strict. */
static gh_om_object *door2_retire_resume(const gh_om300_retirement *state,
 const gh_om300_retire_bindings *bindings,uint32_t handle){
 if(!state||state->stage<2||state->stage>7||state->bindings.factory!=bindings->factory||state->handle!=handle||!state->object)return NULL;
 void *registered=NULL;gh_om_factory*f=bindings->factory;
 if(gh_room_object_lookup(f->bindings.pools,handle,GH_ROOM_OBJECT_OM,f,&registered)||registered!=state->object)return NULL;
 gh_om_object*o=registered;const unsigned kind=om_kind(o);if((kind!=0x40a&&kind!=0x40d&&kind!=0x41d&&kind!=0x424)||o->runtime_created||!o->registered||o->handle!=handle||!o->initialization||!o->view.bytes||o->view.size!=0x780||o->view.original_vtable214!=class_vtable(o))return NULL;
 const gh_om_door2_state*s=(const gh_om_door2_state*)o->initialization;const gh_actor_model*m=&s->common.model;
 const uint32_t expected=state->stage==2?0x429420:state->stage<6?0x428a20:0x41eaf0;
 if(s->stage!=5||s->common.object!=o||m->native_identity!=m||m->root.bytes!=o->view.bytes||m->root.size!=o->view.size||m->pools!=f->bindings.pools||m->work!=f->bindings.work||word(o->view.bytes+0x214)!=expected||
  !o->source.bytes||o->source.size<64||gh_om_record_type(o->source.bytes,o->source.version)!=kind||(word(o->view.bytes+0x2fc)>>16)!=kind||
  !o->resource_manager||(o->acquired&&gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent)))return NULL;
 return o;
}

/* A suspended193FD8 has already rewritten the live VT or released177.
 * Its retained invocation, canonical registry and resource are the witnesses;
 * it must not regain admission as a new live31F producer. */
static gh_om_object *resume_om31f_retirement(const gh_om300_retirement *s,
 const gh_om300_retire_bindings *b,uint32_t handle)
{
 void *found=NULL;
 if(!s->stage||s->stage>7||!s->object||s->handle!=handle||s->bindings.factory!=b->factory||
    gh_room_object_lookup(b->factory->bindings.pools,handle,GH_ROOM_OBJECT_OM,b->factory,&found)||found!=s->object)return NULL;
 gh_om_object *o=found;if(!o->initialization||!o->view.bytes||o->handle!=handle)return NULL;const gh_actor_model *m=&o->initialization->model;
 const gh_om31f_state *press=(const gh_om31f_state*)o->initialization;
 if(o->runtime_created||o->stage!=7||o->source.type!=0x31f||!o->source.bytes||o->source.size!=64||
    gh_om_record_type(o->source.bytes,o->source.version)!=0x31f||o->view.size!=0xb30||
    o->view.original_vtable214!=0x424b68||(word(o->view.bytes+0x2fc)>>16)!=0x31f||!o->registered||press->stage!=12||press->common.object!=o||
    press->common.bindings!=b->factory->bindings.initializer||press->effects!=b->effects.effects||
    m->native_identity!=m||!m->ready||!m->parts_ready||m->root.bytes!=o->view.bytes||m->root.size!=o->view.size||m->root.alias_f0!=o->view.alias_f0||
    m->pools!=b->factory->bindings.pools||m->work!=b->factory->bindings.work||
    !m->work||m->work->room!=0x404||(word(o->view.bytes+0x250)&0xa0000000u)!=0xa0000000u||
    (s->stage<7&&(!o->acquired||!o->resource_manager||gh_game_objects_validate_source(o->resource_manager,
       &o->resource.source,o->resource.bytes,o->resource.file_extent))))return NULL;
 const uint32_t vt=word(o->view.bytes+0x214);
 if((s->stage<=2&&vt!=0x424b68)||(s->stage==3&&vt!=0x424b68&&vt!=0x428a20)||
    ((s->stage==4||s->stage==5)&&vt!=0x428a20)||(s->stage>=6&&vt!=0x41eaf0))return NULL;
 return o;
}
static gh_room_pool_status retire_prefix(gh_om300_retirement *state,
 const gh_om300_retire_bindings *bindings,uint32_t handle)
{
 if(!state||!bindings||!bindings->factory||!bindings->tables||!bindings->scroll||!bindings->solids)
  return GH_POOL_ARGUMENT;
 gh_om_object *object=registered_om(bindings->factory,handle);
 if (!object)
   object = pending_room_mount(bindings->factory, handle);
 if (!object && state->stage >= 3 && state->stage <= 6 && state->object && state->handle == handle &&
     state->bindings.factory == bindings->factory) {
   void *slot = NULL;
   if (!gh_room_object_lookup(bindings->factory->bindings.pools, handle, GH_ROOM_OBJECT_OM,
                              bindings->factory, &slot) &&
       slot == state->object && !state->object->initialization && state->object->runtime_kind == 0x353 &&
       state->object->acquired &&
       word(state->object->view.bytes + 0x214) == (state->stage == 6 ? 0x41eaf0u : 0x428a20u))
     object = state->object;
 }
 if(!object)object=door2_retire_resume(state,bindings,handle);
 if(!object)object=resume_om31f_retirement(state,bindings,handle);
 if(!object)return GH_POOL_ARGUMENT;
 if(om_kind(object)==0x31f){const gh_om31f_state *press=(const gh_om31f_state*)object->initialization;
  if(press->effects!=bindings->effects.effects)return GH_POOL_ARGUMENT;}
 if(om_kind(object)==0x359){const gh_om359_state*arm=(const gh_om359_state*)object->initialization;
  if(arm->effects&&arm->effects!=bindings->effects.effects)return GH_POOL_ARGUMENT;}

 if(state->stage){
  const gh_om300_retire_bindings *old=&state->bindings;
  if(state->object!=object||state->handle!=handle||old->factory!=bindings->factory||
     old->tables!=bindings->tables||old->scroll!=bindings->scroll||old->solids!=bindings->solids||
     old->release_sound_slot!=bindings->release_sound_slot||old->sound_context!=bindings->sound_context||
     old->effects.effects!=bindings->effects.effects||old->effects.esp!=bindings->effects.esp||
     old->effects.emitters!=bindings->effects.emitters||old->effects.esp_bytes!=bindings->effects.esp_bytes||
     old->effects.emitter_bytes!=bindings->effects.emitter_bytes||
     old->effects.actor_match!=bindings->effects.actor_match||old->effects.context!=bindings->effects.context)
   return GH_POOL_ARGUMENT;
 }else{
  if(object->runtime_created&&gh_om_item_factory_class(om_kind(object))&&!gh_om_runtime_item_resource(object))return GH_POOL_ARGUMENT;
  uint8_t *actor=object->view.bytes;
  if(word(actor+0x214)!=class_vtable(object)||(word(actor+0x250)&0xa0000000u)!=0xa0000000u||
     (word(actor+0x2fc)>>16)!=om_kind(object)||!bindings->factory->bindings.resources)
   return GH_POOL_ARGUMENT;
  state->object=object;state->handle=handle;state->bindings=*bindings;state->stage=1;
 }
 uint8_t *actor=object->view.bytes;
 gh_om_init_state *init=object->initialization;
 state->frontier=0;
 /* 1A77F8 only writes the class vtable before entering 1B6F38.
  * Neither of the initialized shape owners exists before Init. */
 if(!init && state->stage==1)state->stage=3;
 if(state->stage==1){
  switch(om_kind(object)){
  case 0x300:case 0x30f:case 0x314:case 0x333:case 0x354:case 0x420:case 0x42d:case 0x423:case 0x428:put(actor+0x214,0x4292f0);break;
  case 0x303:put(actor+0x214,0x429c80);break;
  default:put(actor+0x214,class_vtable(object));break;
  }
  if(om_kind(object)==0x313||om_kind(object)==0x331)put(actor+0x214,0x4292f0); /* 1BBF00 */
  size_t box_field=om_kind(object)==0x42c?0x60c:gh_om_runtime_field_item(om_kind(object))?0x680:0x600;
  switch(om_kind(object)){
  case 0x304:box_field=0x604;break;
  case 0x41b:box_field=0x60c;break;
  case 0x410:case 0x419:case 0x41a:case 0x42e:case 0x41f:case 0x411:case 0x30a:case 0x33f:case 0x301:case 0x309:case 0x325:case 0x30b:case 0x30c:case 0x332:box_field=0x650;break;
  case 0x351:box_field=0x608;break;
  case 0x34f:box_field=0x764;break;
  case 0x35a:box_field=0x624;break;
  case 0x310:box_field=0x654;break;
  default:break;
  }
  if (om_kind(object) == 0x3b3) {
    gh_om3b3_state *box = (gh_om3b3_state *)init;
    if (!box->retirement_authorized) {
      if (gh_om3b3_registered_owner(&init->model, NULL) != object)
        return GH_POOL_ARGUMENT;
      box->retirement_authorized = 1;
    }
    if (gh_om3b3_release_collision_001b55a0(box))
      return fail(&state->frontier, init->frontier ? init->frontier : 0x1b55a0);
  } else if (om_kind(object) == 0x425) {
    gh_ol25_state *ol = (gh_ol25_state *)init;
    if (ol->effects != bindings->effects.effects)
      return GH_POOL_ARGUMENT;
    if (gh_ol25_release_effect_0017ec40(ol))
      return fail(&state->frontier, ol->common.frontier);
  } else if (om_kind(object) == 0x430 || om_kind(object) == 0x40c || om_kind(object) == 0x41c ||
             om_kind(object) == 0x357) {
    /* Both authored cloth class destructors call 2AD288 with mode2. */
    const size_t cloth = om_kind(object) == 0x430   ? 0xb10
                         : om_kind(object) == 0x40c ? 0x1ae0
                         : om_kind(object) == 0x357 ? 0xe40
                                                    : 0xd80;
    put(actor + cloth + 0x10, 0);
    put(actor + cloth + 0x14, 0);
  } else if (om_kind(object) == 0x412 || om_kind(object) == 0x413) {
    /* 175630/176CB8: B600, B604, A608, then1B6F38. */
    gh_om346_state *pair = (gh_om346_state *)init;
    if (word(actor + 0x600) || word(actor + 0x604) || word(actor + 0x608))
      return fail(&state->frontier, 0x1fe278);
    if (init->hitarea_created) {
      if (release_hitarea(&init->hitarea, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe278);
      init->hitarea_created = 0;
    }
    if (pair->b2_created) {
      if (release_hitarea(&pair->box_b2, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe278);
      pair->b2_created = 0;
    }
    if (pair->a_created) {
      if (release_hitarea(&pair->box_a, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      pair->a_created = 0;
    }
  } else if (om_kind(object) == 0x31f) {
    gh_om31f_state *press = (gh_om31f_state *)init;
    /* Original193FD8/194004/194024: B604 then A608. */
    if (word(actor + 0x604))
      return fail(&state->frontier, 0x1fe278);
    if (init->hitarea_created) {
      if (release_hitarea(&init->hitarea, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe278);
      init->hitarea_created = 0;
      put(actor + 0x604, 0);
    }
    if (word(actor + 0x608))
      return fail(&state->frontier, 0x1fe148);
    if (press->attack_created) {
      if (release_hitarea(&press->attack, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      press->attack_created = 0;
      put(actor + 0x608, 0);
    }
  } else if (om_kind(object) == 0x359) {
    gh_om359_state *arm = (gh_om359_state *)init;
    /* Original1A9938: B604, A608, then threeboxes, namedFX3/B/A, cOm. */
    if (word(actor + 0x604) || word(actor + 0x608))
      return fail(&state->frontier, 0x1fe278);
    if (init->hitarea_created) {
      if (release_hitarea(&init->hitarea, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe278);
      init->hitarea_created = 0;
    }
    if (arm->attack_created) {
      if (release_hitarea(&arm->attack, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      arm->attack_created = 0;
    }
  } else if (om_kind(object) == 0x3bb) {
    /* Fire state at +600 is not a HitArea. The destructor starts with
    * the group-zero release before it enters cOm. */
    if (init->hitarea_created)
      return fail(&state->frontier, 0x1b8140);
  } else if (om_kind(object) == 0x3bd) {
    /* Original 1B87F0 releases the B Take at 624 before the A Give at 620. */
    if (init->hitarea_created) {
      if (release_hitarea(&init->hitarea, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe278);
      init->hitarea_created = 0;
      put(actor + 0x624, 0);
    }
    if (init->catapult_attack_created) {
      if (release_hitarea(&init->catapult_attack, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      init->catapult_attack_created = 0;
      put(actor + 0x620, 0);
    }
  } else if (om_kind(object) == 0x364) {
    gh_om364_state *grenade = (gh_om364_state *)init;
    /*1B0D54 stops the actual668 handle before either HitArea.
     *Room death invokes this same destructor before the fuse explodes;
     *there is no original state3 prerequisite or synthetic explosion.*/
    const uint32_t fuse_handle = word(actor + 0x668);
    const gh_object_sound_binding *sound = bindings->sound_context;
    if (fuse_handle) {
      if (!sound || !sound->voices ||
          bindings->release_sound_slot != gh_sound_object_slot_release_002cb340 ||
          gh_se_voice_stop_actor_002cbba0(sound->voices, fuse_handle))
        return fail(&state->frontier, 0x2cbba0);
      put(actor + 0x668, 0);
    }
    for (unsigned i = 0; i < 2; i++) {
      if (!grenade->areas_created[i])
        continue;
      if (release_hitarea(&grenade->areas[i], &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      grenade->areas_created[i] = 0;
      grenade->areas[i] = (gh_hitarea_object){0};
      grenade->sphere_indices[i] = -1;
      put(actor + 0x66c + 4 * i, 0);
      put(actor + 0x674 + 4 * i, UINT32_MAX);
    }
    /*1B0DB4: original Kill(mode7,mask2), after both actual groups.*/
    if (!state->weapon_effect_released) {
      unsigned slot = 0;
      if (gh_game_effect_release_00306200(&bindings->effects, &object->view, 7, 2, &state->frontier, &slot))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x306200);
      state->weapon_effect_released = 1;
    }
    if (bindings->effects.effects &&
        gh_effect_om364_finish_fuse(bindings->effects.effects,&object->view))
      return fail(&state->frontier,0x305b90);
  } else if (om_kind(object) == 0x3be) {
    /* Original 1B9030 releases the two A-pool HitAreas before cOm's base. */
    gh_om3be_state *projectile = (gh_om3be_state *)init;
    gh_hitarea_object *const areas[] = {&projectile->attack, &projectile->contact};
    uint8_t *const present[] = {&projectile->attack_created, &projectile->contact_created};
    for (unsigned i = 0; i < 2; i++) {
      if (!*present[i])
        continue;
      if (release_hitarea(areas[i], &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      *present[i] = 0;
      *areas[i] = (gh_hitarea_object){0};
      put(actor + 0x604 + 8 * i, UINT32_MAX);
    }
  } else if (weapon_destructor(om_kind(object))) {
    gh_om382_state *weapon = (gh_om382_state *)init;
    if (word(actor + 0x650))
      return fail(&state->frontier, 0x1fe148);
    if (weapon->hit_owned & 1u) {
      if (release_hitarea(&weapon->hit[0], &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      weapon->hit_owned &= (uint8_t)~1u;
      weapon->hit[0] = (gh_hitarea_object){0};
      put(actor + 0x654, UINT32_MAX);
    }
  } else if (om_kind(object) == 0x350) {
    gh_om350_state *barrel = (gh_om350_state *)init;
    if (word(actor + 0x624) || word(actor + 0x620))
      return fail(&state->frontier, 0x1fe278);
    if (init->hitarea_created) {
      if (release_hitarea(&init->hitarea, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe278);
      init->hitarea_created = 0;
    }
    if (barrel->attack_created) {
      if (release_hitarea(&barrel->attack, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      barrel->attack_created = 0;
    }
  } else if (om_kind(object) == 0x311) {
    /* 190250 releases the four B slots at 600..60C, then the A anchor at 610. */
    gh_om311_state *fragment = (gh_om311_state *)init;
    for (unsigned i = 0; i < 4; i++) {
      if (word(actor + 0x600 + 4 * i))
        return fail(&state->frontier, 0x1fe278);
      if (!fragment->created[i])
        continue;
      if (release_hitarea(&fragment->boxes[i], &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe278);
      fragment->created[i] = 0;
    }
    if (word(actor + 0x610))
      return fail(&state->frontier, 0x1fe148);
    if (fragment->anchor_created) {
      if (release_hitarea(&fragment->anchor_box, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      fragment->anchor_created = 0;
    }
  } else if (om_kind(object) == 0x40a || om_kind(object) == 0x40d || om_kind(object) == 0x41d ||
             om_kind(object) == 0x424) {
    gh_om_door2_state *door = (gh_om_door2_state *)init;
    if (gh_om_door2_release_derived(door))
      return fail(&state->frontier, door->frontier ? door->frontier : 0x12ec58);
    put(actor + 0x214, 0x429420);
  } else if (om_kind(object) == 0x421) {
    gh_ol21_state *floating = (gh_ol21_state *)init;
    if (gh_ol21_release_derived_0017df88(floating))
      return fail(&state->frontier, init->frontier ? init->frontier : 0x12ec58);
  } else if (om_kind(object) == 0x422) {
    /*17E1C0 directly enters base1B6F38; +600 is a control byte. */
  } else if (om_kind(object) == 0x35e || om_kind(object) == 0x35f) {
    gh_om35ef_state *mechanism = (gh_om35ef_state *)init;
    if (gh_om35ef_release_derived(mechanism))
      return fail(&state->frontier, mechanism->frontier ? mechanism->frontier : 0x12ec58);
    if (om_kind(object) == 0x35f)
      put(actor + 0x214, 0x429420);
  } else if (om_kind(object) == 0x3da || r101_currency_item(object)) {
    /* 1C00C8 tests the original derived HitArea at +680. */
    if (word(actor + 0x680))
      return fail(&state->frontier, 0x1fe148);
  } else if (!gh_om_card_resource(object) && om_kind(object) != 0x3ea && om_kind(object) != 0x426 && om_kind(object) != 0x429 && om_kind(object) != 0x3eb &&
             om_kind(object) != 0x353 && om_kind(object) != 0x356 && om_kind(object) != 0x3b2 &&
             om_kind(object) != 0x427 && om_kind(object) != 0x3c6 && om_kind(object) != 0x3c7 && om_kind(object) != 0x358 &&
             om_kind(object) != 0x416 && om_kind(object) != 0x35b && om_kind(object) != 0x35c && om_kind(object) != 0x371 &&
             om_kind(object) != 0x34e && om_kind(object) != 0x40b && om_kind(object) != 0x40f &&
             om_kind(object) != 0x41e && om_kind(object) != 0x3b6 && word(actor + box_field))
    return fail(&state->frontier, om_kind(object) == 0x355 ? 0x12ec58 : 0x1fe278);
  if((om_kind(object)==0x3eb||om_kind(object)==0x353)&&init->hitarea_created)return fail(&state->frontier,0x1b6f38);
  if(init->hitarea_created){
   if(release_hitarea(&init->hitarea,&state->frontier))
    return fail(&state->frontier,state->frontier?state->frontier:0x1fe278);
   init->hitarea_created=0;
  }
  if(gh_om_fragment_effect_bank(om_kind(object))){
   gh_om_ol_fragment_state *ol=(gh_om_ol_fragment_state*)init;
   if(ol->effects!=bindings->effects.effects)return GH_POOL_ARGUMENT;
   if(gh_om_ol_fragment_release_effect(ol))return fail(&state->frontier,ol->fragment.frontier);
  }
  state->stage=2;
 }
 if(state->stage==2){
  if(om_kind(object)==0x350){
   gh_om350_state*barrel=(gh_om350_state*)init;
   if(gh_collision_solid_release_unit_001347e8(bindings->solids,&object->view,&state->frontier))return fail(&state->frontier,state->frontier?state->frontier:0x1347e8);
   barrel->solid_created=0;barrel->solid=NULL;barrel->sphere=NULL;
  }else if(om_kind(object)==0x371){
   gh_om371_state*dog=(gh_om371_state*)init;
   if(gh_collision_solid_release_unit_001347e8(bindings->solids,&object->view,&state->frontier))return fail(&state->frontier,state->frontier?state->frontier:0x1347e8);
   dog->solid_created=0;dog->solid=NULL;dog->sphere=NULL;
  }else if(om_kind(object)==0x300||om_kind(object)==0x30f||om_kind(object)==0x313||om_kind(object)==0x331||om_kind(object)==0x333||om_kind(object)==0x314||om_kind(object)==0x354||om_kind(object)==0x420||om_kind(object)==0x42d||om_kind(object)==0x423||om_kind(object)==0x428){
   if(gh_om_door_release_collision_001bd3f0(&init->geometry_state))
    return fail(&state->frontier,0x1bd3f0);
  }else if(om_kind(object)==0x355){
   /* Original 1A8380 unlinks exactly this +600 box with 12EC58. */
   gh_om_door_geometry *geometry=&init->geometry_state;
   if(geometry->box){
    gh_scene_dynamic_box_view box;
    if(geometry->object!=object||geometry->owner!=init->bindings->dynamic||
       gh_scene_dynamic_box_view_at(geometry->owner,geometry->box,&box)||box.size!=0x190||
       box.actor!=&object->view||word(box.bytes+0x5c)!=0x41d558||
       gh_scene_dynamic_box_abort(geometry->owner,geometry->box))
     return fail(&state->frontier,0x12ec58);
   }
  }else if(om_kind(object)==0x364){
   /*1B0DB4 issued the sole destructor Kill7 in stage1, after668 and
    *both HitAreas.1B0DC8 goes straight to cOm, with no second Kill. */
   if(!state->weapon_effect_released)return fail(&state->frontier,0x306200);
  } else if (om_kind(object) == 0x3bb) {
    /* 1B8140: release group zero, stop the stored voice and clear +608.
    * Retrying a suspended stop must not issue the release twice. */
    const uint32_t handle608 = word(actor + 0x608);
    const gh_object_sound_binding *sound = bindings->sound_context;
    if (handle608 &&
        (!sound || bindings->release_sound_slot != gh_sound_object_slot_release_002cb340 || !sound->voices))
      return fail(&state->frontier, 0x2cbba0);
    if (!state->weapon_effect_released) {
      unsigned slot = 0;
      if (gh_game_effect_release_00306200(&bindings->effects, &object->view, 0, 2, &state->frontier, &slot))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x306200);
      state->weapon_effect_released = 1;
    }
    if (handle608 && gh_se_voice_stop_actor_002cbba0(sound->voices, handle608))
      return fail(&state->frontier, 0x2cbba0);
    put(actor + 0x608, 0);
    /* Drop only this actor's borrowed 294898 receiver before arena reuse. */
    for (unsigned i = 0; i < 2; i++)
      if (init->bindings->init->enemy_rate_receivers[i] == &object->view)
        init->bindings->init->enemy_rate_receivers[i] = NULL;
    ((gh_om3bb_state *)init)->registered_rate = 0;
  } else if (om_kind(object) == 0x3be) {
    unsigned slot;
    if (gh_game_effect_release_00306200(&bindings->effects, &object->view, 0, 2, &state->frontier, &slot))
      return fail(&state->frontier, state->frontier ? state->frontier : 0x306200);
  } else if (weapon_destructor(om_kind(object))) {
    if (!state->weapon_effect_released) {
      unsigned slot;
      if (gh_game_effect_release_00306200(&bindings->effects, &object->view, 8, 2, &state->frontier, &slot))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x306200);
      state->weapon_effect_released = 1;
    }
    /* Complete the parent's retained registration after real 1C91B0 Kill8,
    * before cOm changes this model and before releasing its DAT pin. */
    if (om_kind(object) == 0x3b8 &&
        gh_om3b8_finish_deferred_bank(object, bindings->effects.effects, &state->frontier))
      return fail(&state->frontier, state->frontier ? state->frontier : 0x305778);
    if (om_kind(object) == 0x3ae) {
      gh_om382_state *pod = (gh_om382_state *)init;
      if (pod->pod_effects != bindings->effects.effects)
        return GH_POOL_ARGUMENT;
      if (gh_om3ae_release_bank_001c921c(pod))
        return fail(&state->frontier, pod->frontier ? pod->frontier : 0x305778);
    }
    if (word(actor + 0x68c))
      return fail(&state->frontier, 0x1b79b0);
  } else if (om_kind(object) == 0x3b5) {
    gh_om3b5_state *parent = (gh_om3b5_state *)init;
    if (word(actor + 0x604) || word(actor + 0x608))
      return fail(&state->frontier, 0x1b57a8);
    for (unsigned i = 0; i < 2; i++)
      if (parent->children[i]) {
        void *same = NULL;
        if (gh_room_object_lookup(bindings->factory->bindings.pools, parent->child_handle[i],
                                  GH_ROOM_OBJECT_OM, bindings->factory, &same) ||
            same != parent->children[i])
          return fail(&state->frontier, 0x1b57a8);
        gh_om_object *child = same;
        if (!child->initialization ||
            gh_om3b5_registered_owner(&child->initialization->model, NULL) != child ||
            !child->runtime_created)
          return fail(&state->frontier, 0x1b57a8);
        child->view.bytes[0x2f4] = 1;
      }
  } else if (om_kind(object) == 0x3b6) {
    if (word(actor + 0x620) || word(actor + 0x624))
      return fail(&state->frontier, 0x1fe278);
    if (init->catapult_attack_created) {
      if (release_hitarea(&init->catapult_attack, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      init->catapult_attack_created = 0;
    }
  } else if (om_kind(object) == 0x34f) {
    /* 1A43B8 releases B764 (above), then optional A768, then cOm. */
    if (word(actor + 0x768))
      return fail(&state->frontier, 0x1fe148);
  } else if (om_kind(object) == 0x35c) {
    /* 1ADBC0 calls cOm directly: +600 flags and +604/+608 borrowed arms
    * are not owned HitAreas and the original destructor does not delete arms. */
  } else if (om_kind(object) == 0x430 || om_kind(object) == 0x40c || om_kind(object) == 0x41c ||
             om_kind(object) == 0x357) {
    /* The base destructor follows the already cleared embedded cloth. */
  } else if (om_kind(object) == 0x307 || om_kind(object) == 0x346) {
    gh_hitarea_object *box_b2, *box_a;
    uint8_t *b2_created, *a_created;
    if (om_kind(object) == 0x307) {
      gh_om307_state *three = (gh_om307_state *)init;
      box_b2 = &three->box_b2;
      box_a = &three->box_a;
      b2_created = &three->b2_created;
      a_created = &three->a_created;
    } else {
      gh_om346_state *three = (gh_om346_state *)init;
      box_b2 = &three->box_b2;
      box_a = &three->box_a;
      b2_created = &three->b2_created;
      a_created = &three->a_created;
    }
    if (word(actor + 0x604))
      return fail(&state->frontier, 0x1fe278);
    if (*b2_created) {
      if (release_hitarea(box_b2, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe278);
      *b2_created = 0;
    }
    if (word(actor + 0x608))
      return fail(&state->frontier, 0x1fe148);
    if (*a_created) {
      if (release_hitarea(box_a, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      *a_created = 0;
    }
  } else if (om_kind(object) == 0x42c) {
    if (init->geometry_state.box)
      return fail(&state->frontier, 0x12ecf0);
  } else if (om_kind(object) == 0x42b || om_kind(object) == 0x421 || om_kind(object) == 0x422 ||
             om_kind(object) == 0x426 || om_kind(object) == 0x429 || om_kind(object) == 0x3b0 ||
             om_kind(object) == 0x425 || om_kind(object) == 0x353 || om_kind(object) == 0x356 ||
             om_kind(object) == 0x358 || om_kind(object) == 0x3b2 || om_kind(object) == 0x3b3 || om_kind(object) == 0x427 ||
             gh_om_r204_book_owner(object) ||
             om_kind(object) == 0x416 || om_kind(object) == 0x35b || om_kind(object) == 0x34e || om_kind(object) == 0x40b ||
             om_kind(object) == 0x40f || om_kind(object) == 0x41e || om_kind(object) == 0x35e ||
             om_kind(object) == 0x35f || om_kind(object) == 0x40a || om_kind(object) == 0x40d ||
             om_kind(object) == 0x41d || om_kind(object) == 0x424 || om_kind(object) == 0x3eb || gh_om_card_resource(object) ||
             om_kind(object) == 0x311 || om_kind(object) == 0x3bd ||
             gh_om_runtime_field_item(om_kind(object)) || om_kind(object) == 0x3da ||
             om_kind(object) == 0x308 || om_kind(object) == 0x351 || r101_currency_item(object)) {
    /* These classes reach 1B6F38 without a remaining derived HitArea. */
  } else if (om_kind(object) == 0x31f) {
    gh_om31f_state *press = (gh_om31f_state *)init;
    /* Cold/default cycle has no derived614 box. A future collapse box
    * must supply its own typed12EC58 owner before this branch expands. */
    if (word(actor + 0x614) || init->geometry_state.box)
      return fail(&state->frontier, 0x12ec58);
    int live = 0;
    if (gh_effect_create_actor_has_live_refs(press->effects, &object->view, &live) || live)
      return fail(&state->frontier, 0x305b90);
    if (press->bank_registered) {
      if (gh_game_effects_release_177_00305778(press->effects, press->effect_bank))
        return fail(&state->frontier, press->effects->frontier ? press->effects->frontier : 0x305778);
      press->bank_registered = 0;
    }
  } else if (om_kind(object) == 0x359) {
    gh_om359_state *arm = (gh_om359_state *)init;
    for (unsigned i = 0; i < 3; i++)
      if (arm->boxes[i]) {
        gh_scene_dynamic_box_view box;
        if (gh_scene_dynamic_box_view_at(init->bindings->dynamic, arm->boxes[i], &box) ||
            box.actor != &object->view || box.matrix != actor + 0x80 ||
            gh_scene_dynamic_box_abort(init->bindings->dynamic, arm->boxes[i]))
          return fail(&state->frontier, 0x12ec58);
      }
    static const int kinds[] = {3, 0xb, 0xa};
    while (arm->retire_effect < 3) {
      unsigned slot;
      if (gh_game_effect_release_00306200(&bindings->effects, &object->view, kinds[arm->retire_effect], 2,
                                          &state->frontier, &slot))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x306200);
      arm->retire_effect++;
    }
    if (arm->effects) {
      int live = 0;
      if (gh_effect_create_actor_has_live_refs(arm->effects, &object->view, &live) || live)
        return fail(&state->frontier, 0x306200);
    }
  } else if (om_kind(object) == 0x40e) {
    gh_ol0e_state *tower = (gh_ol0e_state *)init;
    if (gh_ol0e_release_derived(tower))
      return fail(&state->frontier, tower->frontier ? tower->frontier : 0x12ec58);
  } else if (om_kind(object) == 0x35a) {
    gh_om35a_state *door = (gh_om35a_state *)init;
    if (word(actor + 0x628))
      return fail(&state->frontier, 0x1fe148);
    if (door->attack_created) {
      if (release_hitarea(&door->attack, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      door->attack_created = 0;
    }
    /* Original1ABE08 does not destroy its room-owned scene box. The
    * actual12ECF0 room cleanup must clear this slot before actor retirement. */
    if (init->geometry_state.box)
      return fail(&state->frontier, 0x12ecf0);
  } else if (om_kind(object) == 0x35d) {
    if (word(actor + 0x604))
      return fail(&state->frontier, 0x1fe148);
  } else if (om_kind(object) == 0x304 || om_kind(object) == 0x310 || om_kind(object) == 0x349) {
    size_t sphere_field = om_kind(object) == 0x310 ? 0x658 : om_kind(object) == 0x349 ? 0x604 : 0x608;
    if (word(actor + sphere_field))
      return fail(&state->frontier, 0x1fe148);
    gh_om303_state *fragment = (gh_om303_state *)init;
    if (fragment->sphere_created) {
      if (release_hitarea(&fragment->sphere_unit, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      fragment->sphere_created = 0;
    }
    if (om_kind(object) == 0x310)
      put(actor + 0x214, 0x429dd8);
  } else if (gh_om_plank_kind(om_kind(object))) {
    if (word(actor + 0x604))
      return fail(&state->frontier, 0x1fe148);
    gh_om_plank_state *plank = (gh_om_plank_state *)init;
    if (plank->a_created) {
      if (release_hitarea(&plank->box_a, &state->frontier))
        return fail(&state->frontier, state->frontier ? state->frontier : 0x1fe148);
      plank->a_created = 0;
    }
  } else if (om_kind(object) == 0x42e || om_kind(object) == 0x41f || om_kind(object) == 0x41a ||
             om_kind(object) == 0x410 || om_kind(object) == 0x419 || om_kind(object) == 0x411 ||
             om_kind(object) == 0x30a || om_kind(object) == 0x33f || om_kind(object) == 0x309 ||
             om_kind(object) == 0x325 || om_kind(object) == 0x301 || om_kind(object) == 0x30b ||
             om_kind(object) == 0x30c || om_kind(object) == 0x332) {
    put(actor + 0x214, 0x429dd8); /* 1C7DE0 */
  } else if (gh_om_simple_box_kind(om_kind(object)) || om_kind(object) == 0x30e ||
             om_kind(object) == 0x324 || om_kind(object) == 0x326) {
    put(actor + 0x214, 0x4297d8); /* 1BFB00 */
  } else if (om_kind(object) == 0x3ea || om_kind(object) == 0x426 || om_kind(object) == 0x429) {
    /*17EE78 and 17F5A8 call 1B6F38 directly. Neither owns a HitArea. */
  } else if (om_kind(object) == 0x41b) {
    /*17AC30 directly enters1B6F38 after releasing its B60C. +604 is a timer. */
  } else {
    if (gh_om_fragment_profile_for(om_kind(object)) || om_kind(object) == 0x305 ||
        om_kind(object) == 0x320 || om_kind(object) == 0x31a || om_kind(object) == 0x317 ||
        om_kind(object) == 0x318 || om_kind(object) == 0x319 || om_kind(object) == 0x338 ||
        om_kind(object) == 0x339)
      put(actor + 0x214, 0x429c80);
    /* 1C286C reloads +600, just cleared, as the argument for the
    * +604-positive branch. 1FE278(NULL) returns. The sphere remains
    * associated until base 1FE370, which uses the correct A/B class. */
    if (word(actor + 0x604))
      return fail(&state->frontier, 0x1c286c);
  }
  state->stage=3;
 }
 if(state->stage==3){
  put(actor+0x214,0x428a20);
  uint64_t key;
  memcpy(&key,actor+0x540,8);
  uint32_t changed;
  if(gh_collision_scroll_set_key_enabled_001331b8(bindings->tables,bindings->scroll,key,0,&changed))
   return fail(&state->frontier,0x1331b8);
  state->stage=4;
 }
 if(state->stage==4){
  if(gh_collision_solid_release_unit_001347e8(bindings->solids,&object->view,&state->frontier))
   return fail(&state->frontier,state->frontier?state->frontier:0x1347e8);
  if(om_kind(object)==0x35e){gh_om35ef_state *solid=(gh_om35ef_state*)init;solid->solid_created=0;solid->solid=NULL;solid->sphere=NULL;}
  if(om_kind(object)==0x35d){
   gh_om35d_state *solid=(gh_om35d_state *)init;
   solid->solid_created=0;solid->solid_unit=NULL;solid->sphere=NULL;
  }
  /* The base destructor calls 312708 again here; signed +250 returns. */
  state->stage=5;
 }
 if(state->stage==5){
  const struct gh_om_initializer_bindings *owner=init?init->bindings:bindings->factory->bindings.initializer;
  if(!owner||release_remaining_hitareas(state,owner->init,&object->view))return GH_POOL_UNSUPPORTED;
  if(om_kind(object)==0x303||om_kind(object)==0x338||om_kind(object)==0x381||om_kind(object)==0x414||om_kind(object)==0x415||om_kind(object)==0x417||om_kind(object)==0x42f)((gh_om303_state *)init)->sphere_created=0;
  put(actor+0x214,0x44ae28);
  put(actor+0x214,0x41ebe8);
  put(actor+0x214,0x41eaf0);
  state->stage=6;
 }
 if(state->stage==6){
  if(release_resource(state))return GH_POOL_UNSUPPORTED;
  state->stage=7;
 }
 return fail(&state->frontier,0x1496c0);
}

static gh_room_pool_status retire_mode3(gh_om300_full_retirement *state,
 const gh_om300_retire_bindings *bindings)
{
 gh_om_factory *factory=state->factory;
 gh_room_pools *pools=factory->bindings.pools;
 gh_om_object *object=state->object;
 const uint32_t handle=state->handle;
 state->frontier=0;
 if(state->stage==1){
  gh_room_pool_status status=retire_prefix(&state->prefix,bindings,handle);
  if(status!=GH_POOL_UNSUPPORTED||state->prefix.stage!=7||state->prefix.frontier!=0x1496c0)
   return fail(&state->frontier,state->prefix.frontier?state->prefix.frontier:gh_om_retire_entry(om_kind(object)));
  state->stage=2;
 }
 if(state->stage==2){
  gh_om_init_state *init=object->initialization;
  const struct gh_om_initializer_bindings *owner = init ? init->bindings : factory->bindings.initializer;
  if (!owner || !owner->shapes || !owner->dynamic ||
      (init && gh_collision_pair_shapes_retire_model_native(owner->shapes->pairs, &init->model)) ||
      gh_hitarea_forget_actor_native(owner->init, &object->view))
    return fail(&state->frontier, 0x1496c0);
  gh_scene_dynamic_forget_sphere_actor(owner->dynamic,&object->view);
  state->stage=3;
 }
 if(state->stage==3){
  uint32_t frontier;
  if (!object->initialization) {
    /* 1496C0 takes the empty +238, node and part paths. */
    uint8_t *p = object->view.bytes;
    put(p + 0x214, 0x41ea90);
    memset(p + 0x260, 0, 24);
    put(p + 0x214, 0x41eca0);
  } else if (gh_actor_model_retire_001496c0(&object->initialization->model, &state->model, &frontier))
    return fail(&state->frontier, frontier ? frontier : 0x1496c0);
  if(gh_room_arena_free_002a9680(pools,object->allocation))return fail(&state->frontier,0x30f5a0);
  state->stage=4;
 }
 return GH_POOL_OK;
}

gh_room_pool_status gh_om_retire_0030f8b0(gh_om300_full_retirement *state,
 const gh_om300_retire_bindings *bindings,uint32_t handle)
{
 if(!state||!bindings||!bindings->factory||!bindings->tables||!bindings->scroll||
    !bindings->solids||!handle)return GH_POOL_ARGUMENT;
 if(state->stage&&(state->factory!=bindings->factory||state->handle!=handle))
  return GH_POOL_ARGUMENT;
 if(state->stage==5)return GH_POOL_OK;
 gh_om_factory *factory=bindings->factory;
 gh_room_pools *pools=factory->bindings.pools;
 if(!state->stage){
  gh_om_object *object=registered_om(factory,handle);
  if(!object)object=pending_room_mount(factory,handle);
  const gh_room_vector *primary,*dynamic;
  if(!object||word(object->view.bytes+0x214)!=class_vtable(object)||
     (word(object->view.bytes+0x250)&0xa0000000u)!=0xa0000000u||
     gh_room_registry_view(pools,0x754c30,&primary)||!primary->count||
     gh_room_registry_view(pools,0x754c58,&dynamic))
   return GH_POOL_ARGUMENT;
  const uint8_t *primary_entries=primary->allocation.pointer;
  uint32_t primary_index=0;
  while(primary_index<primary->count&&word(primary_entries+4*(size_t)primary_index)!=handle)
   ++primary_index;
  if(primary_index==primary->count)return GH_POOL_ARGUMENT;
  gh_actor_model *model=object->initialization?&object->initialization->model:NULL;
  if(model&&(model->external_owner||model->external_parts||model->external_borrowers||model->sound_borrowers))
   return fail(&state->frontier,0x1496c0);
  uint8_t *entries=dynamic->allocation.pointer;
  uint32_t i=0;
  while(i<dynamic->count&&word(entries+4*(size_t)i)!=handle)++i;
  if(i==dynamic->count)return fail(&state->frontier,0x30f9a4);
  state->factory=factory;state->object=object;state->handle=handle;
  --pools->vectors[3].count;
  memmove(entries+4*(size_t)i,entries+4*(size_t)(i+1),4*(size_t)(dynamic->count-i));
  state->stage=1;
 }
 state->frontier=0;
 gh_om_object *object=state->object;
 gh_room_pool_status status=retire_mode3(state,bindings);
 if(status)return status;
 if(gh_room_object_unregister(pools,handle,factory))return fail(&state->frontier,0x30fa08);
 free(object->initialization);
 memset(object,0,sizeof(*object));
 state->stage=5;
 return GH_POOL_OK;
}

static int placed_model_destructor(const gh_om_factory *factory,const gh_om_object *object)
{
 if(!object||!object->source.bytes||object->runtime_created)return 0;
 const unsigned kind=om_kind(object);
 if(kind==0x3ea)return factory&&factory->bindings.work&&factory->bindings.work->room==1&&gh_om3ea_resource(object);
 if(kind==0x3da&&gh_om_r301_key_casket(object))return 1;
 /* 195CA8 releases the same fragment base then1B6F38. Require the
  * live canonical OM320 which completed its shared state2/3 path. */
 if (kind == 0x320) {
   /* The destructor consumes the registered placed instance, not the
    * Move-only effect/sound capability. Trans has already unlinked its
    * secondary vector; retain the object registry until mode3 finishes. */
   const gh_om303_state *roof = (const gh_om303_state *)object->initialization;
   gh_actor_model *canonical = NULL;
   if (!factory || !factory->bindings.work || !roof || object->source.size < 64 ||
       object->source.type != gh_om_record_type(object->source.bytes, object->source.version) ||
       object->view.size != 0x800 || object->view.original_vtable214 != 0x424c30 ||
       object->view.bytes[0x2f4] != 3 || roof->stage != 5 || roof->sphere_created ||
       roof->segments != object->view.bytes + 0x620 || object->view.bytes[0x60c] != 5 ||
       !object->resource_manager || object->resource.kind != 0x320 || !object->resource.file_extent_known ||
       !object->resource.file_extent || object->resource.file_extent > object->resource.size ||
       gh_game_objects_validate_source(object->resource_manager, &object->resource.source,
                                       object->resource.bytes, object->resource.file_extent) ||
       gh_om_factory_model_at(factory, object->handle, &canonical) || canonical != &roof->common.model)
     return 0;
   return canonical->native_identity == canonical && canonical->bound && canonical->ready &&
          canonical->parts_ready && canonical->work == factory->bindings.work &&
          canonical->pools == factory->bindings.pools && canonical->root.bytes == object->view.bytes &&
          canonical->root.size == object->view.size && canonical->root.original_vtable214 == 0x424c30 &&
          canonical->root.alias_f0 == object->view.alias_f0 && canonical->part_count == 5;
 }
 /* The victory script changes the placed mast to Move state 2. OL16
  * marks it for the ordinary mode-3 sweep, and 178848 calls 1B6F38. */
 if (kind == 0x416) {
   const gh_actor_model *model = object->initialization ? &object->initialization->model : NULL;
   return factory && factory->bindings.work && factory->bindings.work->room == 0x301 &&
          object->source.type == 0x416 && object->source.size >= 64 && object->source.version >= 2 &&
          !memcmp(object->source.bytes + 0x30, "mast\0\0\0\0", 8) && object->view.bytes &&
          object->view.size == 0x610 && object->view.original_vtable214 == 0x421590 &&
          object->view.bytes[0x2f4] == 2 && object->resource.kind == 0x416 &&
          object->resource.file_extent_known && object->resource.file_extent == 126816u && model &&
          model->native_identity == model && model->work == factory->bindings.work &&
          model->root.bytes == object->view.bytes;
 }
 /* 1960E0 and 197708 differ only in the vtable loaded at +C.
  * Both groups finish before Trans detaches the actor. */
 if(gh_om_plank_kind(kind))
  return factory->bindings.work&&factory->bindings.work->room==0x100&&
      gh_om_plank_identity(kind,object->view.original_vtable214,object->view.size)&&
      word(object->view.bytes+0x2f4)==3&&(word(object->view.bytes+0x9d0)&0xc0000000u)==0xc0000000u;
 /* The placed R101 cylinder's 18DCE0 and the layered 19C610 release
  * the same +650 hit area before calling 1C7DE0. */
 /* R205 EA8 marks dr_01 with 312708 after moving the collision key.
  * Admit its 1B6F38 descriptor during the regular mode-3 sweep. */
 if (kind == 0x40f)
   return factory->bindings.work && factory->bindings.work->room == 0x205 && object->source.type == 0x40f &&
          object->view.bytes && object->view.size >= 0x5a4 && object->view.original_vtable214 == 0x428a20 &&
          (word(object->view.bytes + 0x5a0) & 1u) && object->initialization &&
          object->initialization->model.root.bytes == object->view.bytes;
 if(kind==0x40e)return gh_ol0e_registered_owner(&object->initialization->model,NULL)==object;
 if(kind==0x31f)return gh_om31f_registered_owner(&object->initialization->model,NULL)==object;
 if(kind==0x30b||kind==0x30c)return factory->bindings.work&&factory->bindings.work->room==0x101;
 /* R200 OM325 inherits the pushable destructor. 199074 releases its
  * +650 box before 199084 calls the 1C7DE0 base. */
 if(kind==0x301||kind==0x325)return factory->bindings.work!=NULL;
 /* 173A78 and 1818C0 release the +650 box before calling 1C7DE0.
  * Check the original vtable since the destructor rewrites the live one. */
 if (kind == 0x410 || kind == 0x42e) {
   const gh_om303_state *owner = (const gh_om303_state *)object->initialization;
   return factory->bindings.work &&
          (kind == 0x410 ? (factory->bindings.work->room == 0x801 || factory->bindings.work->room == 0x806)
                         : factory->bindings.work->room == 0x703) &&
          owner && object->view.size == 0x8a0 &&
          object->view.original_vtable214 == (kind == 0x410 ? 0x420fe0 : 0x422858) &&
          object->view.bytes[0x2f4] == 3 && owner->stage == 5 &&
          owner->segments == object->view.bytes + 0x660;
 }
 /* Matched18ECD0 clears the same +600 hitarea then calls1BFB00,
  * already implemented for30E/324/326 in retire_prefix. */
 return kind==0x42c||kind==0x42b||kind==0x421||kind==0x422||kind==0x426||kind==0x429||kind==0x420||kind==0x42d||kind==0x423||kind==0x428||kind==0x425||gh_om_is_ceramic_fragment(kind)||gh_om_fragment_profile_for(kind)||kind==0x30e||gh_om_simple_box_kind(kind)||(gh_om_placed_weapon_kind(kind)&&kind!=0x382)||kind==0x35a||kind==0x34f||kind==0x40a||kind==0x40d||kind==0x41d||kind==0x424;
}

int gh_om_r501_runtime_destroy_descriptor(gh_om_factory *factory, uint32_t handle,
                                          const gh_title_player_view *view, uint32_t entry, uint32_t vtable)
{
  gh_om_object *object = registered_om(factory, handle);
  return object && object->runtime_created &&
         (((om_kind(object) == 0x3b2 || om_kind(object) == 0x427) && factory->bindings.work &&
           (factory->bindings.work->room == 0x501 ||
            (factory->bindings.work->room == 0x301 && om_kind(object) == 0x3b2 && object->cannon3b2_factory == factory))) ||
          gh_om_r204_book_owner(object) == factory ||
          (om_kind(object) == 0x3b3 &&
           (gh_om3b3_registered_owner(&object->initialization->model, NULL) == object ||
            gh_om3b3_retirement_owner(&object->initialization->model) == object))) &&
         view && view->bytes == object->view.bytes && view->size == object->view.size &&
         entry == gh_om_retire_entry(om_kind(object)) && vtable == class_vtable(object);
}

int gh_om_fragment_destroy_descriptor(gh_om_factory *factory,uint32_t handle,
 const gh_title_player_view *view,uint32_t entry,uint32_t vtable)
{
 gh_om_object *object=registered_om(factory,handle);
 if(!view||!view->bytes||!placed_model_destructor(factory,object))return 0;
 /* Mode3 checks the initial raw vtable, then its prefix rewrites it.
  * Admission must allow retries of the same registered descriptor. */
 return entry==gh_om_retire_entry(om_kind(object))&&vtable==class_vtable(object)&&
    view->bytes==object->view.bytes&&
    view->size==object->view.size;
}

gh_room_pool_status gh_om_destroy_detached_mode3(gh_om300_full_retirement *state,
 const gh_om300_retire_bindings *bindings,uint32_t handle,const gh_title_player_view *actor,uint32_t original)
{
 if(!state||!bindings||!bindings->factory||!actor||!handle||
    (state->stage&&(state->factory!=bindings->factory||state->handle!=handle)))
  return GH_POOL_ARGUMENT;
 if(state->stage==5)return GH_POOL_OK;
 gh_om_factory *factory=bindings->factory;
 if(!state->stage){
  gh_om_object *object=registered_om(factory,handle);
  const int r101_placed=object&&factory->bindings.initializer&&
      factory->bindings.initializer->work&&factory->bindings.initializer->work->room==0x101&&
      ((!object->runtime_created&&om_kind(object)==0x330)||r101_currency_item(object));
  const int placed_fragment=placed_model_destructor(factory,object);
  const int placed_door=object&&om_kind(object)==0x333&&!object->runtime_created&&
      factory->bindings.work&&factory->bindings.work->room==0x102&&
      gh_om_door_break_room(&object->view)==0x102&&object->view.bytes[0x2f4]==3;
  if (!object ||
      (!r101_placed && !placed_fragment && !placed_door && om_kind(object) != 0x300 &&
       om_kind(object) != 0x30f && om_kind(object) != 0x304 && om_kind(object) != 0x305 &&
       om_kind(object) != 0x307 && om_kind(object) != 0x309 && om_kind(object) != 0x30a &&
       om_kind(object) != 0x411 && om_kind(object) != 0x410 && om_kind(object) != 0x419 &&
       om_kind(object) != 0x41a && om_kind(object) != 0x42e && om_kind(object) != 0x41f &&
       om_kind(object) != 0x41b && om_kind(object) != 0x430 && om_kind(object) != 0x412 &&
       om_kind(object) != 0x413 && om_kind(object) != 0x331 && om_kind(object) != 0x332 &&
       om_kind(object) != 0x33f && om_kind(object) != 0x346 && om_kind(object) != 0x313 &&
       om_kind(object) != 0x324 && om_kind(object) != 0x326 && om_kind(object) != 0x356 &&
       om_kind(object) != 0x416 && om_kind(object) != 0x358 && om_kind(object) != 0x35b && om_kind(object) != 0x34e &&
       om_kind(object) != 0x40b && om_kind(object) != 0x40f && om_kind(object) != 0x41e &&
       om_kind(object) != 0x35e && om_kind(object) != 0x35f && om_kind(object) != 0x40a &&
       om_kind(object) != 0x40d && om_kind(object) != 0x41d && om_kind(object) != 0x424 &&
       om_kind(object) != 0x35a && om_kind(object) != 0x40c && om_kind(object) != 0x359 &&
       om_kind(object) != 0x3ea && om_kind(object) != 0x35c && om_kind(object) != 0x371 && om_kind(object) != 0x34f &&
       om_kind(object) != 0x373 && om_kind(object) != 0x36a && om_kind(object) != 0x36e &&
       om_kind(object) != 0x363 && om_kind(object) != 0x365 && om_kind(object) != 0x37e &&
       om_kind(object) != 0x3b8 && om_kind(object) != 0x3b0 && om_kind(object) != 0x3b1 &&
       om_kind(object) != 0x376 && om_kind(object) != 0x382 && om_kind(object) != 0x3b4 &&
       om_kind(object) != 0x3b5 && om_kind(object) != 0x3b2 && om_kind(object) != 0x3b3 && om_kind(object) != 0x427 &&
       !gh_om_r204_book_owner(object) && !gh_om_book_ticket(object) && !gh_om_r301_key_casket(object) &&
       om_kind(object) != 0x3b6 && om_kind(object) != 0x3bb && om_kind(object) != 0x3bd &&
       om_kind(object) != 0x364 && om_kind(object) != 0x3be &&
       !gh_om_runtime_field_item(om_kind(object))) ||
      object->view.bytes != actor->bytes || object->view.size != actor->size ||
      word(actor->bytes + 0x214) != class_vtable(object) ||
      original != gh_om_retire_entry(om_kind(object)) ||
      (word(actor->bytes + 0x250) & 0xa0000000u) != 0xa0000000u)
    return GH_POOL_ARGUMENT;
  gh_actor_model *model=&object->initialization->model;
  if(model->external_owner||model->external_parts||model->external_borrowers||model->sound_borrowers)
   return fail(&state->frontier,0x1496c0);
  const gh_room_vector *primary,*secondary;
  if(gh_room_registry_view(factory->bindings.pools,0x754c30,&primary)||
     gh_room_registry_view(factory->bindings.pools,0x754c58,&secondary))
   return GH_POOL_ARGUMENT;
  unsigned found=0;
  for(unsigned i=0;i<primary->count;i++)
   found+=word((uint8_t *)primary->allocation.pointer+4*i)==handle;
  if(found!=1)return GH_POOL_ARGUMENT;
  for(unsigned i=0;i<secondary->count;i++)
   if(word((uint8_t *)secondary->allocation.pointer+4*i)==handle)
    return fail(&state->frontier,0x30f784);
  state->object=object;state->factory=factory;state->handle=handle;state->stage=1;
 }
 if(state->object->view.bytes!=actor->bytes||state->object->view.size!=actor->size||
    original!=gh_om_retire_entry(om_kind(state->object)))
  return GH_POOL_ARGUMENT;
 gh_room_pool_status status=retire_mode3(state,bindings);
 if(status)return status;
 /* Original Trans retains the registered handle until the destructor returns. */
 free(state->object->initialization);
 memset(state->object,0,sizeof(*state->object));
 state->stage=5;
 return GH_POOL_OK;
}

gh_room_pool_status gh_om300_mark_00312708(gh_om_factory *factory,uint32_t handle,
 gh_se_voice_engine *voices,uint32_t *frontier)
{
 gh_om_object *actor=registered_om(factory,handle);
 if(!actor||om_kind(actor)!=0x300)return GH_POOL_ARGUMENT;
 return gh_om_retire_mark_00312708(factory,handle,voices,frontier);
}

gh_room_pool_status gh_om300_retire_prefix_001867c0(gh_om300_retirement *state,
 const gh_om300_retire_bindings *bindings,uint32_t handle)
{
 gh_om_object *actor=bindings?registered_om(bindings->factory,handle):NULL;
 if(!actor||om_kind(actor)!=0x300)return GH_POOL_ARGUMENT;
 return retire_prefix(state,bindings,handle);
}

gh_room_pool_status gh_om300_retire_0030f8b0(gh_om300_full_retirement *state,
 const gh_om300_retire_bindings *bindings,uint32_t handle)
{
 gh_om_object *actor=bindings?registered_om(bindings->factory,handle):NULL;
 if((!state||!state->stage)&&(!actor||om_kind(actor)!=0x300))return GH_POOL_ARGUMENT;
 return gh_om_retire_0030f8b0(state,bindings,handle);
}
