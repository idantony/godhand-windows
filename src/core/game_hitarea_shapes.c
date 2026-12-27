#include "game_hitarea_shapes.h"
#include "game_hitarea_internal.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
static uint32_t w(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static void ww(uint8_t*p,uint32_t v){memcpy(p,&v,4);}
static gh_hitarea_status fail(uint32_t*f,uint32_t pc,gh_hitarea_status e){if(f)*f=pc;return e;}
static gh_hitarea_status add(const gh_hitarea_object*o,const gh_hitarea_shape_bindings*b,const uint8_t*matrix,const uint32_t*offset,const uint32_t*rotation,uint32_t radius,uint32_t height,int kind,const uint32_t*size,int*original,uint32_t*f){
 if(f)*f=0;if(!o||!b||!original)return GH_HITAREA_ARGUMENT;*original=-1;gh_title_player_view*actor=NULL;if(gh_hitarea_object_actor(o,&actor))return GH_HITAREA_ARGUMENT;(void)actor;if(!o->bytes[0x49])return GH_HITAREA_OK;
 gh_game_init_state*s=o->state;if(!s->hitarea_cold_constructed)return fail(f,0x1fde00,GH_HITAREA_UNSUPPORTED);if(w(o->bytes+0x50)!=(o->group==1?0x42c4b8u:0x42c498u))return fail(f,0x1fdaf0,GH_HITAREA_UNSUPPORTED);if(!s->hitarea_native||s->hitarea_native->owner!=s)return GH_HITAREA_ARGUMENT;
 unsigned count=o->group==1?160:512,slot=0;uint8_t*record=o->group==1?s->records_a[0]:s->records_b[0];for(;slot<count;slot++,record+=0x40)if(!record[0x2e])break;if(slot==count)return GH_HITAREA_OK;
 unsigned mode=o->bytes[0x48];uint32_t type=mode<4?mode*2+(o->bytes[0x49]==1?1u:2u):0;if(!type)return GH_HITAREA_OK;
 if(!matrix||!offset||!b->pairs||!b->math)return GH_HITAREA_ARGUMENT;gh_collision_shape_inputs in={0};in.matrix=matrix;memcpy(in.offset_xyz,offset,12);if(rotation)memcpy(in.rotation_xyz,rotation,12);in.math=b->math;in.policy=b->policy;in.owner=*o;in.type=type;in.radius_bits=radius;in.height_bits=height;if(size)memcpy(in.size_xyz,size,12);in.global_identity_matrix=(uint8_t)(matrix==(const uint8_t*)b->math->identity);
 gh_native_hitarea_node*node=&s->hitarea_native->nodes[slot+(o->group==1?0:160)];if(node->associated)return fail(f,0x1fe660,GH_HITAREA_UNSUPPORTED);gh_collision_pair_shape shape;int present=0;uint32_t pc=0;gh_pair_shape_status e=kind==4?gh_collision_pair_box_002ba020(b->pairs,&in,&shape,&present,&pc):kind==2?gh_collision_pair_cylinder_002b9ef0(b->pairs,&in,&shape,&present,&pc):gh_collision_pair_sphere_002b9df0(b->pairs,&in,&shape,&present,&pc);
 if(e)return fail(f,pc?pc:0x2b9df0,e==GH_PAIR_SHAPE_UNSUPPORTED?GH_HITAREA_UNSUPPORTED:GH_HITAREA_MEMORY);ww(record+0x28,0);if(!present)return GH_HITAREA_OK;
 const uint8_t*position;uint32_t*mode_pointer;if(gh_collision_pair_shape_position(&shape,&position)||gh_collision_pair_shape_mode_pointer(&shape,&mode_pointer))return fail(f,0x1fca38,GH_HITAREA_UNSUPPORTED);memcpy(record+0x10,position,12);memcpy(record,position,12);record[0x2e]=1;ww(record+0x20,0);ww(record+0x24,0);
 *node=(gh_native_hitarea_node){.link={NULL,mode_pointer},.object=*o,.shape=shape,.record=record,.associated=1};gh_game_damage_link**link=&s->object_links[o->index];size_t guard=0;while(*link){if(++guard>count)return fail(f,0x1fdaf0,GH_HITAREA_UNSUPPORTED);link=&(*link)->next;}*link=&node->link;ww(o->bytes+0x3c,0);uint16_t id=(uint16_t)(record[0x2c]|(unsigned)record[0x2d]<<8);*original=id<32768?(int)id:(int)id-65536;return GH_HITAREA_OK;
}
gh_hitarea_status gh_hitarea_add_sphere_001fdaf0(const gh_hitarea_object*o,const gh_hitarea_shape_bindings*b,const uint8_t*m,const uint32_t*x,uint32_t radius,int*original,uint32_t*f){return add(o,b,m,x,NULL,radius,0,0,NULL,original,f);}
gh_hitarea_status gh_hitarea_add_cylinder_001fdc00(const gh_hitarea_object*o,const gh_hitarea_shape_bindings*b,const uint8_t*m,const uint32_t*x,const uint32_t*r,uint32_t radius,uint32_t height,int*original,uint32_t*f){return add(o,b,m,x,r,radius,height,2,NULL,original,f);}
gh_hitarea_status gh_hitarea_add_box_001fd9d8(const gh_hitarea_object*o,const gh_hitarea_shape_bindings*b,const uint8_t*m,const uint32_t*x,const uint32_t*r,const uint32_t*size,int*original,uint32_t*f){if(!size)return GH_HITAREA_ARGUMENT;return add(o,b,m,x,r,0,0,4,size,original,f);}
static gh_hitarea_status set_active(const gh_hitarea_object *object,int enabled,
                                  const uint16_t *timer,uint32_t entry,uint32_t *frontier)
{
 if(frontier)*frontier=0;
 gh_title_player_view *actor=NULL;
 if(!object||gh_hitarea_object_actor(object,&actor))return GH_HITAREA_ARGUMENT;
 if(object->fallback)return GH_HITAREA_OK;
 gh_game_init_state *state=object->state;
 if(w(object->bytes+0x3c)&&!state->object_links[object->index])
  return fail(frontier,entry,GH_HITAREA_UNSUPPORTED);

 /* Check the chain before touching the shape or its original expiry timer. */
 size_t guard=0;
 for(gh_game_damage_link *link=state->object_links[object->index];link;link=link->next){
  if(++guard>672)return fail(frontier,entry,GH_HITAREA_UNSUPPORTED);
  int known=0;
  for(unsigned i=0;i<672;i++){
   const gh_native_hitarea_node *node=state->hitarea_native->nodes+i;
   if(node->associated&&&node->link==link&&node->object.index==object->index&&
      node->object.serial==object->serial){known=1;break;}
  }
  if(!known)return fail(frontier,entry,GH_HITAREA_UNSUPPORTED);
 }
 for(gh_game_damage_link *link=state->object_links[object->index];link;link=link->next){
  for(unsigned i=0;i<672;i++){
   gh_native_hitarea_node *node=state->hitarea_native->nodes+i;
   if(!node->associated||&node->link!=link)continue;
   uint8_t *shape=node->shape.record;
   ww(shape,enabled==1?w(shape)|2u:w(shape)&~2u);
   if(timer)memcpy(node->record+0x30,timer,sizeof(*timer));
   break;
  }
 }
 return GH_HITAREA_OK;
}

gh_hitarea_status gh_hitarea_object_set_active_001fd668(const gh_hitarea_object *object,
 int enabled,uint32_t *frontier)
{
 return set_active(object,enabled,NULL,0x1fd668,frontier);
}

gh_hitarea_status gh_hitarea_object_set_active_timed_001fd718(const gh_hitarea_object *object,
 int enabled,uint16_t timer,uint32_t *frontier)
{
 return set_active(object,enabled,&timer,0x1fd718,frontier);
}

gh_hitarea_status gh_hitarea_node_at(const gh_hitarea_object*o,unsigned ordinal,const uint8_t**record,gh_collision_pair_shape*shape){if(!o||!record||!shape)return GH_HITAREA_ARGUMENT;gh_title_player_view*actor=NULL;if(gh_hitarea_object_actor(o,&actor))return GH_HITAREA_ARGUMENT;if(o->fallback)return GH_HITAREA_BOUNDS;gh_game_damage_link*n=o->state->object_links[o->index];for(unsigned i=0;n&&i<ordinal;i++)n=n->next;if(!n)return GH_HITAREA_BOUNDS;for(unsigned i=0;i<672;i++){gh_native_hitarea_node*p=&o->state->hitarea_native->nodes[i];if(p->associated && &p->link==n){*record=p->record;*shape=p->shape;return GH_HITAREA_OK;}}return GH_HITAREA_UNSUPPORTED;}
gh_hitarea_status gh_hitarea_shapes_abort_object(gh_hitarea_object*o,uint32_t*f){
 if(f)*f=0;if(!o)return GH_HITAREA_ARGUMENT;gh_title_player_view*actor=NULL;if(gh_hitarea_object_actor(o,&actor))return GH_HITAREA_ARGUMENT;if(o->fallback)return GH_HITAREA_OK;gh_game_init_state*s=o->state;if(!s->hitarea_native)return GH_HITAREA_OK;if(w(o->bytes+0x3c)&&!s->object_links[o->index])return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);
 size_t guard=0;for(gh_game_damage_link*n=s->object_links[o->index];n;n=n->next){if(++guard>672)return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);int known=0;for(unsigned j=0;j<672;j++){gh_native_hitarea_node*p=&s->hitarea_native->nodes[j];if(p->associated && &p->link==n&&p->object.index==o->index&&p->object.serial==o->serial&&p->object.generation==o->generation){known=1;break;}}if(!known)return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);}
 s->object_links[o->index]=NULL;ww(o->bytes+0x3c,0);for(unsigned i=0;i<672;i++){gh_native_hitarea_node*n=&s->hitarea_native->nodes[i];if(n->associated&&n->object.index==o->index&&n->object.serial==o->serial&&n->object.generation==o->generation){uint32_t pc=0;if(gh_collision_pair_shape_abort(&n->shape,&pc))return fail(f,pc?pc:0x2bae98,GH_HITAREA_UNSUPPORTED);n->record[0x2e]=0;ww(n->record+0x20,0);ww(n->record+0x24,0);ww(n->record+0x28,0);*n=(gh_native_hitarea_node){0};}}return GH_HITAREA_OK;
}
gh_hitarea_status gh_hitarea_shapes_abort(gh_game_init_state*s,uint32_t*f){if(f)*f=0;if(!s)return GH_HITAREA_ARGUMENT;if(!s->hitarea_native)return GH_HITAREA_OK;if(s->hitarea_native->owner!=s)return GH_HITAREA_ARGUMENT;
 for(unsigned i=0;i<416;i++){uint8_t*raw=i<160?s->object_pool+(size_t)i*0x60:s->object_pool+0x3c00+(size_t)(i-160)*0x70;if(w(raw+0x3c)&&!s->object_links[i])return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);size_t guard=0;for(gh_game_damage_link*n=s->object_links[i];n;n=n->next){if(++guard>672)return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);int known=0;for(unsigned j=0;j<672;j++)if(s->hitarea_native->nodes[j].associated && &s->hitarea_native->nodes[j].link==n){known=1;break;}if(!known)return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);}}
 for(unsigned i=0;i<416;i++){s->object_links[i]=NULL;uint8_t*p=i<160?s->object_pool+(size_t)i*0x60:s->object_pool+0x3c00+(size_t)(i-160)*0x70;ww(p+0x3c,0);}
 for(unsigned i=0;i<672;i++){gh_native_hitarea_node*n=&s->hitarea_native->nodes[i];if(n->associated){uint32_t pc=0;gh_pair_shape_status e=gh_collision_pair_shape_abort(&n->shape,&pc);if(e)return fail(f,pc?pc:0x2bae98,GH_HITAREA_UNSUPPORTED);n->record[0x2e]=0;ww(n->record+0x28,0);*n=(gh_native_hitarea_node){0};}}return GH_HITAREA_OK;}

gh_hitarea_status gh_hitarea_object_clear_shapes_001fd580(gh_hitarea_object*o,int*original,uint32_t*f){
 if(f)*f=0;if(!o||!original)return GH_HITAREA_ARGUMENT;*original=0;gh_title_player_view*actor=NULL;if(gh_hitarea_object_actor(o,&actor))return GH_HITAREA_ARGUMENT;
 if(o->fallback){if(w(o->bytes+0x3c))return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);*original=1;return GH_HITAREA_OK;}
 gh_game_init_state*s=o->state;if(w(o->bytes+0x3c)&&!s->object_links[o->index])return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);
 size_t guard=0;while(s->object_links[o->index]){if(++guard>672)return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);gh_game_damage_link*head=s->object_links[o->index];gh_native_hitarea_node*n=NULL;
 if(s->hitarea_native)for(unsigned i=0;i<672;i++){gh_native_hitarea_node*p=&s->hitarea_native->nodes[i];if(p->associated&&&p->link==head&&p->object.index==o->index&&p->object.serial==o->serial&&p->object.generation==o->generation){n=p;break;}}
 if(!n)return fail(f,0x1fcba0,GH_HITAREA_UNSUPPORTED);uint32_t pc=0;if(gh_collision_pair_shape_remove_001fcba0(&n->shape,o,&pc))return fail(f,pc?pc:0x1fcba0,GH_HITAREA_UNSUPPORTED);
 n->record[0x2e]=0;ww(n->record+0x28,0);s->object_links[o->index]=head->next;ww(o->bytes+0x3c,0);
 /* Original 1FC7F8 resets only words20/24/28 and halfword30. */
 ww(n->record+0x24,0);ww(n->record+0x28,0);n->record[0x30]=n->record[0x31]=0;ww(n->record+0x20,0);*n=(gh_native_hitarea_node){0};}
 *original=1;return GH_HITAREA_OK;
}

gh_hitarea_status gh_hitarea_pool_slot_clear_001fd580(gh_game_init_state*s,unsigned slot,uint32_t*f){
 if(f)*f=0;if(!s||slot>=416)return GH_HITAREA_ARGUMENT;
 if(!s->hitarea_native||s->hitarea_native->owner!=s)return fail(f,0x1fd580,GH_HITAREA_UNSUPPORTED);
 unsigned group=slot<160?1:2;uint8_t*b=group==1?s->object_pool+(size_t)slot*0x60:s->object_pool+0x3c00+(size_t)(slot-160)*0x70;
 gh_hitarea_object o={s,b,group==1?0x60:0x70,s->hitarea_generation,(uint16_t)slot,(uint8_t)group,0,s->hitarea_native->serials[slot]};int original;
 return gh_hitarea_object_clear_shapes_001fd580(&o,&original,f);
}
/* Validate original Unit+3C chain against SAME native node registrations. */
static gh_hitarea_status selected_node(const gh_hitarea_object*o,int16_t index,gh_native_hitarea_node**out,uint32_t*f){*out=NULL;gh_title_player_view*actor;if(gh_hitarea_object_actor(o,&actor))return GH_HITAREA_ARGUMENT;if(o->fallback)return GH_HITAREA_OK;gh_game_init_state*s=o->state;if(w(o->bytes+0x3c)&&!s->object_links[o->index])return fail(f,0x1fd610,GH_HITAREA_UNSUPPORTED);size_t guard=0;for(gh_game_damage_link*link=s->object_links[o->index];link;link=link->next){if(++guard>672||!s->hitarea_native)return fail(f,0x1fd610,GH_HITAREA_UNSUPPORTED);gh_native_hitarea_node*node=NULL;for(unsigned i=0;i<672;i++){gh_native_hitarea_node*n=&s->hitarea_native->nodes[i];if(n->associated&&&n->link==link&&n->object.index==o->index&&n->object.serial==o->serial&&n->object.generation==o->generation){node=n;break;}}if(!node)return fail(f,0x1fd610,GH_HITAREA_UNSUPPORTED);uint16_t original_index;memcpy(&original_index,node->record+0x2c,2);if(!*out&&original_index==(uint16_t)index)*out=node;}return GH_HITAREA_OK;}
gh_hitarea_status gh_hitarea_object_set_node_active_001fd610(const gh_hitarea_object*o,int16_t index,int enabled,uint32_t*f){if(f)*f=0;if(!o)return GH_HITAREA_ARGUMENT;gh_native_hitarea_node*n;gh_hitarea_status e=selected_node(o,index,&n,f);if(e||!n)return e;uint32_t flags=w(n->shape.record);ww(n->shape.record,enabled==1?flags|2u:flags&~2u);return GH_HITAREA_OK;}
gh_hitarea_status gh_hitarea_object_set_node_active_timed_001fd6b8(const gh_hitarea_object *object,
                                                                   int16_t index, int enabled,
                                                                   int16_t timer, uint32_t *frontier)
{
  if (frontier)
    *frontier = 0;
  if (!object)
    return GH_HITAREA_ARGUMENT;
  gh_native_hitarea_node *node = NULL;
  gh_hitarea_status status = selected_node(object, index, &node, frontier);
  if (status || !node)
    return status;
  const uint32_t flags = w(node->shape.record);
  ww(node->shape.record, enabled == 1 ? flags | 2u : flags & ~2u);
  memcpy(node->record + 0x30, &timer, 2);
  return GH_HITAREA_OK;
}
gh_hitarea_status gh_hitarea_object_set_node_scalar_001fd7b0(const gh_hitarea_object*o,int16_t index,uint32_t scalar,uint32_t*f){if(f)*f=0;if(!o)return GH_HITAREA_ARGUMENT;gh_native_hitarea_node*n;gh_hitarea_status e=selected_node(o,index,&n,f);if(e||!n)return e;uint8_t*g=n->shape.record+0xe0;uint32_t kind=w(g),vt=w(g+0x100);float value;memcpy(&value,&scalar,4);if(kind==4&&vt==0x44bb20)return GH_HITAREA_OK; /*actualbase2BA468 jrra*/
 if(!isfinite(value))return fail(f,0x1fd7b0,GH_HITAREA_UNSUPPORTED);if(kind==0&&vt==0x44bd60){ww(g+0x110,scalar);ww(g+0xe4,scalar);return GH_HITAREA_OK;}if(kind!=2||vt!=0x44bca0)return fail(f,0x1fd7b0,GH_HITAREA_UNSUPPORTED);float height;uint32_t hb=w(g+0x110);memcpy(&height,&hb,4);if(!isfinite(height))return fail(f,0x2ba7b8,GH_HITAREA_UNSUPPORTED);fenv_t env;if(feholdexcept(&env))return GH_HITAREA_UNSUPPORTED;if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_HITAREA_UNSUPPORTED;}volatile float sum=height+value;float bound=sum;uint32_t result;memcpy(&result,&bound,4);int valid=isfinite(bound);if(fesetenv(&env)||!valid)return fail(f,0x2ba7b8,GH_HITAREA_UNSUPPORTED);ww(g+0x114,scalar);ww(g+0xe4,result);return GH_HITAREA_OK;}
