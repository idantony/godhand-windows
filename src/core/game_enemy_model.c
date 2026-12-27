#include "game_enemy_model.h"
#include "game_enemy_row2.h"
#include "game_enemy_late_boss.h"
#include "game_actor_model_material.h"
#include <string.h>
static uint32_t word(const uint8_t*p,size_t o){uint32_t v;memcpy(&v,p+o,4);return v;}
static uint16_t half(const uint8_t*p,size_t o){uint16_t v;memcpy(&v,p+o,2);return v;}
/* A reduction of fixed-width loads avoids two calls into the CRT for
 * every empty span. The directory need not be naturally aligned. */
enum { HOLES=32 };
static int empty_span(const uint8_t *offsets,const uint8_t *tags)
{
 uint64_t bits=0;
 for(size_t i=0;i<4*HOLES;i+=sizeof(uint64_t)){
  uint64_t offset_pair,tag_pair;
  memcpy(&offset_pair,offsets+i,sizeof(offset_pair));
  memcpy(&tag_pair,tags+i,sizeof(tag_pair));
  bits|=offset_pair|tag_pair;
 }
 return bits==0;
}
/* SearchData scans tags even when reserved directory holes have offset0.
 * Host extent ends at the next populated entry; no game bytes are relocated. */
gh_bundle_error gh_enemy_bundle_find(const uint8_t*b,size_t n,const char*tag,unsigned occurrence,gh_bundle_entry*out){
 if(!b||!tag||!out)return GH_BUNDLE_ARGUMENT;
 if(n<4)return GH_BUNDLE_BOUNDS;uint32_t count=word(b,0);if(!count||count>(n-4)/8)return GH_BUNDLE_BOUNDS;
 size_t directory=4+(size_t)count*8,previous=directory;uint32_t selected=UINT32_MAX;
 /* Sparse directories can contain thousands of consecutive holes.
  * Skip a block only when BOTH its offsets and tags are still zero.
  * Mixed blocks fall through to the ordered checks, including errors
  * after a match. Never cache a decision across a resource change. */
 const uint8_t *offsets=b+4,*tags=offsets+4*(size_t)count;
 for(uint32_t i=0;i<count;i++){
  const size_t pos=4*(size_t)i,offset=word(offsets,pos);
  const uint8_t *t=tags+pos;
  if(!offset&&count-i>=HOLES&&empty_span(offsets+pos,t)){i+=HOLES-1;continue;}
  if(t[0]&&t[1]&&t[2]&&t[3])return GH_BUNDLE_UNSUPPORTED;
  if(!offset){if(word(t,0))return GH_BUNDLE_BOUNDS;continue;}
  if(offset<previous||offset>n)return GH_BUNDLE_BOUNDS;previous=offset;
  if(selected==UINT32_MAX&&!strcmp((const char*)t,tag)){if(!occurrence)selected=i;else occurrence--;}
 }
 if(selected==UINT32_MAX){*out=(gh_bundle_entry){0};return GH_BUNDLE_NOT_FOUND;}
 size_t start=word(b,4+4*(size_t)selected),end=n;
 for(uint32_t i=selected+1;i<count;i++){size_t next=word(b,4+4*(size_t)i);if(next){end=next;break;}}
 *out=(gh_bundle_entry){b+start,start,end-start,{0}};memcpy(out->tag,b+4+4*(size_t)count+4*(size_t)selected,4);return GH_BUNDLE_OK;
}
static int stage5_model_row(const gh_title_player_view *root, const gh_boot_work *work)
{
  if (!root || !root->bytes || root->size < 0x1652 || !work)
    return 0;
  const uint8_t *p = root->bytes;
  gh_enemy_request r = {0};
  r.object_kind = half(p, 0x2fe);
  r.dependency_kind = word(p, 0x1648);
  r.flags = word(p, 0x1644);
  r.dependency_flags = word(p, 0x164c);
  r.appearance = p[0x1650];
  r.entry_number = p[0x1651];
  return gh_enemy_stage5_is_cem00_entry(&r, work->room) || gh_enemy_stage8_is_cem00_entry(&r, work->room) ||
         gh_enemy_mixed_is_cem00_entry(&r, work->room) || gh_enemy_em1f_clone_request(&r, work->room) ||
         /* The same authored row gate controls BOTH model occurrence and
          * DF1 TXE selection. Keep204/21E as MD selectors on retry after
          * the real material exchange has published22B/22F. */
         gh_enemy252_is_r302_reinforcement(&r, work->room);
}

static int model_texture_exchange_supported(uint32_t dependency,uint32_t flags)
{unsigned occurrence=0;uint32_t runtime=dependency;return gh_enemy_texture_exchange_selection_002082c0(dependency,flags,&occurrence,&runtime);}
gh_actor_model_status gh_enemy_model_initialize_00208268(gh_enemy_model*s,const gh_title_player_view*root,
 const gh_object_view*resource,gh_boot_work*work,gh_room_pools*pools,gh_heap*heap,const void*fog,
 gh_static_transform_policy policy,int*original){
 if(!s||!root||!root->bytes||root->size<0x1650||!resource||!work||!pools||!heap||!fog||!original)return GH_ACTOR_MODEL_ARGUMENT;
 *original=0;s->frontier=0;
 uint32_t dependency=word(root->bytes,0x564);
 const unsigned kind=half(root->bytes,0x2fe);
 /* 208268 selects the EM00 exchange from the original dependency and
  * placement flag. Keep authored selection after runtime227/228/229 aliasing. */
 const uint32_t authored_dependency=word(root->bytes,0x1648);
 const int r200_exchange=((kind==0x201&&(work->room==0x200||work->room==0x205))||(kind==0x205&&work->room==0x204))&&
  (authored_dependency>=0x200&&authored_dependency<=0x202);
 const int stage3_exchange=kind==0x20b&&(work->room==0x300||work->room==0x304)&&
    (authored_dependency==0x204||authored_dependency==0x21e);
 const int later_exchange =
     (stage5_model_row(root, work) &&
      model_texture_exchange_supported(authored_dependency, word(root->bytes, 0x164c))) ||
     (kind == 0x20a && work->room == 0x405 &&
      (authored_dependency == 0x21d || authored_dependency == 0x248 || authored_dependency == 0x249 ||
       authored_dependency == 0x240)) ||
     (kind == 0x20a && (work->room == 0x402 || work->room == 0x404) &&
      (authored_dependency == 0x240 || authored_dependency == 0x249)) ||
     (kind == 0x210 && work->room == 0x400 &&
      (authored_dependency == 0x248 || authored_dependency == 0x21a || authored_dependency == 0x21d)) ||
     (kind == 0x20e && work->room == 0x500 &&
      (authored_dependency == 0x203 || authored_dependency == 0x216)) ||
     (kind == 0x20d && (work->room == 0x600 || work->room == 0x601) &&
      (authored_dependency == 0x201 || authored_dependency == 0x21a)) ||
     (kind == 0x225 && (work->room == 0x604 || work->room == 0x606) &&
      (authored_dependency == 0x201 || authored_dependency == 0x225)) ||
     (kind == 0x242 && work->room == 0x607 &&
      (authored_dependency == 0x242 || authored_dependency == 0x201 || authored_dependency == 0x21a ||
       authored_dependency == 0x225)) ||
     (kind == 0x21e && work->room == 0x702 &&
      (authored_dependency == 0x201 || authored_dependency == 0x225)) ||
     (kind == 0x21d && work->room == 0x701 &&
      (authored_dependency == 0x203 || authored_dependency == 0x225));
 unsigned txe_occurrence=0;uint32_t exchanged_dependency=0x227;
 if((r200_exchange||stage3_exchange||later_exchange)&&
    !gh_enemy_texture_exchange_selection_002082c0(authored_dependency,word(root->bytes,0x164c),
      &txe_occurrence,&exchanged_dependency)){
  txe_occurrence=0;exchanged_dependency=0x227;
 }
 const int arena_exchange=kind==0x204&&work->room==0x103&&root->size>=0x1652&&
  (root->bytes[0x1651]==8||root->bytes[0x1651]==9)&&authored_dependency==0x200&&
  word(root->bytes,0x1644)==0x04000000u&&word(root->bytes,0x164c)==1&&root->bytes[0x1650]==10;
 const int exchange=((kind==0x202&&authored_dependency==0x200)||r200_exchange||stage3_exchange||later_exchange||arena_exchange)&&
  (word(root->bytes,0x164c)&(authored_dependency==0x270?7u:1u))&&
  (dependency==authored_dependency||(s->stage&&dependency==exchanged_dependency));
 if(exchange)dependency=authored_dependency;
 unsigned occurrence;
 if ((kind != 0x220 && kind != 0x202 && !(kind == 0x204 && work->room == 0x103) &&
      !(kind == 0x201 && (work->room == 0x200 || work->room == 0x205)) &&
      !(kind == 0x205 && work->room == 0x204) && !(kind == 0x208 && work->room == 0x201) &&
      !(kind == 0x206 && (work->room == 0x203 ||
        (work->room == 0x403 && (dependency==0x20b||dependency==0x208||dependency==0x21c)))) &&
      !(kind == 0x20b && (work->room == 0x300 || work->room == 0x304)) &&
      !(kind == 0x278 && work->room == 0x303 && (dependency == 0x278 || dependency == 0x20f)) &&
      !(kind == 0x252 && work->room == 0x302 && dependency == 0x252) &&
      !gh_late_boss_pair(work->room, kind, dependency) && !(kind == 0x20c && work->room == 0x206) &&
      !(kind == 0x20a && (work->room == 0x402 || work->room == 0x404 || work->room == 0x405 ||
                          (work->room == 0x408 && (dependency == 0x240 || dependency == 0x21d)))) &&
      !(kind == 0x210 && work->room == 0x400) && !stage5_model_row(root, work) &&
      !(kind == 0x20e && work->room == 0x500) &&
      !(kind == 0x20d && (work->room == 0x600 || work->room == 0x601)) &&
      !(kind == 0x209 && (work->room == 0x600 || work->room == 0x604 || work->room == 0x702)) &&
      !(kind == 0x21e && work->room == 0x702) &&
      !(kind == 0x265 && dependency == 0x265 && work->room == 0x704 && resource->kind == 0x265 &&
        resource->file_extent_known && resource->file_extent == 2102208u &&
        resource->file_extent <= resource->size && word(root->bytes, 0x1644) == 0x440a0000u &&
        !word(root->bytes, 0x164c) && !root->bytes[0x1650] && !root->bytes[0x1651]) &&
      !(kind == 0x21f && dependency == 0x21f && work->room == 0x703 && !word(root->bytes, 0x1644) &&
        !word(root->bytes, 0x164c) && !root->bytes[0x1650] && !root->bytes[0x1651]) &&
      !(kind == 0x276 && work->room == 0x700) && !(kind == 0x242 && work->room == 0x607) &&
      !(kind == 0x21d && work->room == 0x701) &&
      !(kind == 0x225 && (work->room == 0x604 || work->room == 0x606)) &&
      !(kind == 0x214 && work->room == 0x608 &&
        (dependency == 0x20a || dependency == 0x20c || dependency == 0x20d || dependency == 0x247)) &&
      !(kind == 0x203 && ((work->room == 0x104 && dependency == 0x250) ||
                          (work->room == 0x202 && (dependency == 0x251 || dependency == 0x205))))) ||
     gh_enemy_model_occurrence_002ddea0(kind, dependency, &occurrence)) {
   s->frontier = 0x2ddea0;
   return GH_ACTOR_MODEL_UNSUPPORTED;
 }
 if(!exchange&&(dependency==0x200||dependency==0x202||dependency==0x203)&&(word(root->bytes,0x164c)&1)){
  s->frontier=0x149ad8;return GH_ACTOR_MODEL_UNSUPPORTED;
 }
 if(resource->kind!=kind||!resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size)return GH_ACTOR_MODEL_ARGUMENT;
 if(s->stage&&(s->resource!=resource->bytes||s->occurrence!=occurrence))return GH_ACTOR_MODEL_BUSY;
 if(!s->stage){
  gh_bundle_error e=gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",occurrence,&s->geometry);
  if(e&&e!=GH_BUNDLE_NOT_FOUND){s->frontier=0x31ccf0;return GH_ACTOR_MODEL_BOUNDS;}
  e=gh_enemy_bundle_find(resource->bytes,resource->file_extent,"TM3",occurrence,&s->texture);
  if(e&&e!=GH_BUNDLE_NOT_FOUND){s->frontier=0x31ccf0;return GH_ACTOR_MODEL_BOUNDS;}
  if(exchange){
   gh_bundle_entry txe;
   uint8_t replacement[16];
   e=gh_enemy_bundle_find(resource->bytes,resource->file_extent,"TXE",txe_occurrence,&txe);
   if(e||resource->file_extent<0x48+4*txe_occurrence||
      txe.offset!=word(resource->bytes,0x44+4*txe_occurrence)){
    s->frontier=0x149ad8;return GH_ACTOR_MODEL_UNSUPPORTED;
   }
   int applied;
   const gh_actor_model_status status=gh_actor_texture_exchange_00149ad8(
       &s->texture,&txe,authored_dependency==0x270?((word(root->bytes,0x164c)&4u)?2u:(word(root->bytes,0x164c)&2u)?1u:0u):0u,replacement,&applied);
   if(status||!applied){
    s->frontier=0x149ad8;
    return status?status:GH_ACTOR_MODEL_UNSUPPORTED;
   }
   uint8_t *actor=root->bytes;
   memcpy(actor+0x2d4,replacement,sizeof(replacement));
   uint32_t flags=word(actor,0x254)|0x10000000u;
   memcpy(actor+0x254,&flags,4);
   memcpy(actor+0x564,&exchanged_dependency,4);
  }
  s->resource=resource->bytes;s->occurrence=occurrence;s->stage=1;
 }
 /* 20A default and unexchanged 200 both use the selected spans. */
 if(!s->texture.bytes){s->stage=2;return GH_ACTOR_MODEL_OK;}
 gh_actor_model_status e=gh_actor_model_bind_packet_inputs(&s->model,heap,fog);if(e)return e;
 e=gh_actor_model_initialize_00149738(&s->model,root,work,pools,s->geometry.bytes?&s->geometry:NULL,&s->texture,0,0,policy,original);
 s->frontier=s->model.frontier;if(!e)s->stage=2;return e;
}
gh_actor_model_status gh_enemy_model_release_prefix(gh_enemy_model*s){if(!s)return GH_ACTOR_MODEL_ARGUMENT;gh_actor_model_status e=gh_actor_model_release(&s->model);if(e)return e;*s=(gh_enemy_model){0};return GH_ACTOR_MODEL_OK;}
