/* Original3173B0/17AAD8/17AC90 OL1B. Embedded Sub numeric records
 * retain no truncated native pointers; cold state does not activate them. */
#include "game_ol1b.h"
#include "game_om_base.h"
#include "game_om_frame.h"
#include <string.h>
static uint32_t word(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static void put(uint8_t*p,uint32_t v){memcpy(p,&v,4);}
static void vf0(uint8_t*p){memset(p,0,12);put(p+12,0x3f800000);}
gh_scene_placement_status gh_ol1b_construct_0017aad8(void *memory,size_t bytes,gh_title_player_view *out)
{
 if(!memory||!out)return GH_PLACE_ARGUMENT;if(bytes<0x8e0)return GH_PLACE_BOUNDS;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,bytes,out);if(status)return status;
 uint8_t*p=memory;put(p+0x214,0x421a08);out->original_vtable214=0x421a08;
 for(unsigned n=0;n<2;n++){
  uint8_t*sub=p+(n?0x770:0x610);for(unsigned v=0;v<14;v++)vf0(sub+0x50+16*v);
  sub[0]=sub[1]=sub[2]=0;put(sub+4,0);put(sub+8,0);
  for(unsigned v=0;v<8;v++)put(sub+0xc+4*v,0);
  for(unsigned v=0;v<4;v++){put(sub+0x30+4*v,0);put(sub+0x130+4*v,0);}
 }
 vf0(p+0x8d0);return GH_PLACE_OK;
}
static gh_scene_placement_status fail(gh_om303_state*s,uint32_t pc,gh_scene_placement_status e){s->frontier=pc;return e;}
gh_scene_placement_status gh_ol1b_initialize_0017ac90(gh_om303_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out)
{
 if(!s||!o||!b||!out||o->runtime_created||o->source.type!=0x41b||o->view.size!=0x8e0||o->view.original_vtable214!=0x421a08)return GH_PLACE_ARGUMENT;
 *out=0;int original=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&original);
 if(e)return fail(s,s->common.frontier,e);if(!original)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t*p=o->view.bytes;uint32_t pc=0;
 if(!s->stage){int present=0;if(!b->init)return fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);
  if(gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->common.hitarea,&present,&pc))return fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);
  s->common.hitarea_created=(uint8_t)present;put(p+0x60c,0);s->stage=1;
 }
 if(s->stage==1){
  if(s->common.hitarea_created&&s->common.model.part_count){
   if(!b->shapes)return fail(s,0x1fdaf0,GH_PLACE_UNSUPPORTED);
   const gh_actor_part*part;if(gh_actor_model_part_at(&s->common.model,0,&part))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
   const uint32_t center[]={0,0,0x4011eb85u};int index;
   if(gh_hitarea_add_sphere_001fdaf0(&s->common.hitarea,b->shapes,part->bytes+0x80,center,0x3f800000,&index,&pc))return fail(s,pc?pc:0x1fdaf0,GH_PLACE_UNSUPPORTED);
   put(s->common.hitarea.bytes,word(s->common.hitarea.bytes)|1u);
  }
  s->stage=2;
 }
 if(s->stage==2){
  const uint16_t hp=120;memcpy(p+0x548,&hp,2);memcpy(p+0x54a,&hp,2);
  put(p+0x250,word(p+0x250)|0x10000u);put(p+0x5b8,word(p+0x5b8)|8u);p[0x602]=p[0x600]=0;
  /* Original17B5E0: set both leaves' local pitch and mark the bridge open. */
  if(!p[0x601]){
   for(unsigned n=0;n<2;n++){const unsigned index=2*n;if(index>=s->common.model.part_count)continue;
    const gh_actor_part*part;if(gh_actor_model_part_at(&s->common.model,index,&part))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
    put(part->bytes+0x100,0xbfb2b8c2u);put(part->bytes+0x104,0);put(part->bytes+0x108,0);
   }
   p[0x601]=1;p[0x600]=0;memset(p+0x2f4,0,4);
  }
  if(s->common.model.part_count){const gh_actor_part*part;if(gh_actor_model_part_at(&s->common.model,0,&part))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);memcpy(p+0x608,part->bytes+0x100,4);}
  s->stage=5;
 }
 s->frontier=0;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol1b_target_position_0017b568(gh_om303_state*s,float out[3],uint32_t*pc)
{
 if(!s||!out||!pc||s->stage!=5||!s->common.object||s->common.object->source.type!=0x41b||
    gh_om_registered_model_owner(&s->common.model,NULL)!=s->common.object)return GH_PLACE_ARGUMENT;
 uint8_t*p=s->common.object->view.bytes;memcpy(p+0x8d0,s->common.model.root.alias_f0,12);
 float y;memcpy(&y,p+0x8d4,4);volatile float raised=y+4.1f;memcpy(p+0x8d4,(const void*)&raised,4);memcpy(out,p+0x8d0,12);*pc=0;return GH_PLACE_OK;
}

gh_scene_placement_status gh_ol1b_close_0017b6e8(gh_om_object *o,uint32_t *pc)
{
 if(!o||!pc||!o->registered||o->runtime_created||o->source.type!=0x41b||
    !o->view.bytes||o->view.size!=0x8e0||!o->initialization||
    gh_om_registered_model_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 *pc=0;if(o->view.bytes[0x601]==1){o->view.bytes[0x600]=1;put(o->view.bytes+0x2f4,2);}
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_ol1b_close_fix_0017b718(gh_om_object *o,uint32_t *pc)
{
 if(!o||!pc||!o->registered||o->runtime_created||o->source.type!=0x41b||
    !o->view.bytes||o->view.size!=0x8e0||!o->initialization||
    gh_om_registered_model_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 *pc=0;
 uint8_t *p=o->view.bytes;
 if(p[0x601]!=1)return GH_PLACE_OK;
 const gh_actor_model *model=&o->initialization->model;
 for(unsigned i=0;i<=2&&i<model->part_count;i+=2){
  const gh_actor_part *part;
  if(gh_actor_model_part_at(model,i,&part)){*pc=0x14bfe0;return GH_PLACE_BOUNDS;}
  put(part->bytes+0x100,0x3fb2b8c2u);
  put(part->bytes+0x104,0);put(part->bytes+0x108,0);
 }
 p[0x600]=p[0x601]=0;
 put(p+0x2f4,0);
 return GH_PLACE_OK;
}
