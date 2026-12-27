#include "game_enemy_2a2_final.h"
#include "game_actor_model_nodes.h"
#include "game_actor_external_parent.h"
#include "game_event_player_reset.h"
#include "game_om382.h"
#include "game_om300_retire.h"
#include "game_enemy_entry.h"
#include <string.h>

enum {DRAW_TIMER=1, LOOKUP_NODES, HIDE_NODES, SHOW_NODES, DRAW_LOOT, DRAW_BONUS, FINISHED};

static uint32_t word(const uint8_t *bytes)
{
    uint32_t value;
    memcpy(&value,bytes,sizeof(value));
    return value;
}

static unsigned half(const uint8_t *bytes)
{
    return bytes[0] | ((unsigned)bytes[1]<<8);
}

static void put(uint8_t *bytes,uint32_t value)
{
    memcpy(bytes,&value,sizeof(value));
}

gh_player_nodes_status gh_enemy2a2_node_names_from_elf(gh_enemy2a2_node_names *out,
    const void *raw,size_t extent)
{
    if (!out || !raw || out->initialized) return GH_PLAYER_NODES_ARGUMENT;
    if (extent<52) return GH_PLAYER_NODES_BOUNDS;
    const uint8_t *elf=raw;
    if (memcmp(elf,"\177ELF\1\1\1",7) || half(elf+18)!=8) return GH_PLAYER_NODES_UNSUPPORTED;
    size_t table=word(elf+28);
    unsigned stride=half(elf+42),count=half(elf+44);
    if (stride<32 || table>extent || count>(extent-table)/stride) return GH_PLAYER_NODES_BOUNDS;
    const uint8_t *names=NULL;
    for (unsigned i=0;i<count;i++) {
        const uint8_t *ph=elf+table+(size_t)i*stride;
        if (word(ph)!=1) continue;
        uint32_t offset=word(ph+4),base=word(ph+8),size=word(ph+16);
        if (base>0x448a28 || (uint64_t)base+size<0x448a68) continue;
        if (names || offset>extent || size>extent-offset) return GH_PLAYER_NODES_BOUNDS;
        names=elf+offset+(0x448a28-base);
    }
    if (!names) return GH_PLAYER_NODES_BOUNDS;
    gh_enemy2a2_node_names next={0};
    memcpy(next.names,names,sizeof(next.names));
    next.initialized=1;
    *out=next;
    return GH_PLAYER_NODES_OK;
}

static gh_actor_model_status stop(gh_enemy2a2_final *s,uint32_t frontier,
    gh_actor_model_status status)
{
    s->frontier=frontier;
    return status;
}

gh_actor_model_status gh_enemy2a2_finalize_0028540c(gh_enemy2a2_final *s,
    gh_enemy2a2_pose *pose,const gh_enemy2a2_node_names *names,gh_em_numeric_policy policy,
    int *original_return)
{
    if (!s || !pose || !pose->prefix || pose->frontier!=0x31d000 || !pose->sphere ||
        !names || !names->initialized || !original_return) return GH_ACTOR_MODEL_ARGUMENT;
    *original_return=0;
    if (s->stage && (s->pose!=pose || s->names!=names)) return GH_ACTOR_MODEL_BUSY;
    if (policy!=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)
        return stop(s,0x31d000,GH_ACTOR_MODEL_UNSUPPORTED);
    gh_enemy2a2_init *prefix=pose->prefix;
    gh_actor_model *model=&prefix->model.model;
    if (!model->ready || prefix->bindings.random!=&pose->bindings.init->random ||
        prefix->root->bytes!=model->root.bytes) return GH_ACTOR_MODEL_ARGUMENT;
    uint8_t *bytes=prefix->root->bytes;
    gh_game_mt *random=prefix->bindings.random;
    s->frontier=0;
    if (!s->stage) {
        s->pose=pose;
        s->names=names;
        s->stage=DRAW_TIMER;
    }
    if (s->stage==DRAW_TIMER) {
        uint32_t timer;
        if (gh_game_mt_next_0030f348(random,&s->timer_word))
            return stop(s,0x31d000,GH_ACTOR_MODEL_ARGUMENT);
        if (gh_enemy2a2_mt_timer_reference(s->timer_word,policy,&timer))
            return stop(s,0x31d000,GH_ACTOR_MODEL_UNSUPPORTED);
        put(bytes+0x15bc,timer);
        s->stage=LOOKUP_NODES;
    }
    if (s->stage==LOOKUP_NODES) {
        for (;s->cursor<8;s->cursor++) {
            const unsigned i=s->cursor;
            int nonnull;
            if (gh_actor_model_find_mesh_0014b730(model,names->names[i],8,&s->nodes[i],&nonnull))
                return stop(s,0x14b730,GH_ACTOR_MODEL_UNSUPPORTED);
            put(bytes+0x15cc+i*4,0); /* Retain original pointer in the typed view. */
        }
        s->cursor=0;
        s->stage=HIDE_NODES;
    }
    if (s->stage==HIDE_NODES) {
        for (;s->cursor<8;s->cursor++) {
            const gh_player_mesh_reference *node=&s->nodes[s->cursor];
            if (node->bytes && gh_actor_model_node_or_flags(model,(unsigned)node->mesh_index,0x380,1))
                return stop(s,0x2854d8,GH_ACTOR_MODEL_UNSUPPORTED);
        }
        s->cursor=0;
        s->stage=SHOW_NODES;
    }
    if (s->stage==SHOW_NODES) {
        const unsigned visible[]={0,4};
        for (;s->cursor<2;s->cursor++) {
            const gh_player_mesh_reference *node=&s->nodes[visible[s->cursor]];
            if (node->bytes && gh_actor_model_node_mask_flags(model,(unsigned)node->mesh_index,0x380,~1u,0))
                return stop(s,0x285588,GH_ACTOR_MODEL_UNSUPPORTED);
        }
        bytes[0x1604]=1;
        s->stage=DRAW_LOOT;
    }
    if (s->stage==DRAW_LOOT) {
        if (gh_game_mt_next_0030f348(random,&s->loot_words[0]))
            return stop(s,0x31cfe0,GH_ACTOR_MODEL_ARGUMENT);
        uint32_t low=s->loot_words[0]&15;
        put(bytes+0x560,low<7?0x3c1:low<13?0x3c8:low<15?0x3d1:0x3d0);
        s->stage=DRAW_BONUS;
    }
    if (s->stage==DRAW_BONUS) {
        if (gh_game_mt_next_0030f348(random,&s->loot_words[1]))
            return stop(s,0x31cfe0,GH_ACTOR_MODEL_ARGUMENT);
        if (!(s->loot_words[1]&7)) put(bytes+0x560,0x3d8);
        if (word(bytes+0x1554)&0x10000000u) put(bytes+0x15b0,word(bytes+0x15b0)|0x40u);
        put(bytes+0x15c0,0x43160000);
        s->stage=FINISHED;
        s->complete=1;
    }
    *original_return=1;
    return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_enemy2a2_bind_drinking_services(gh_enemy2a2_virtual_init *s,
 gh_om_factory *factory,const gh_effect_create_bindings *effects,gh_enemy_entry *entry)
{
 if(!s||!entry)return GH_ACTOR_MODEL_ARGUMENT;
 if(s->drinking_bound&&(s->drinking_factory!=factory||s->drinking_effect_bindings!=effects||s->drinking_entry!=entry))return GH_ACTOR_MODEL_BUSY;
 s->drinking_factory=factory;s->drinking_effect_bindings=effects;s->drinking_entry=entry;s->drinking_bound=1;return GH_ACTOR_MODEL_OK;
}

/* No cached cup dereference until the same handle/factory generation resolves. */
static gh_om_object *drinking_object(gh_enemy2a2_virtual_init *s)
{
 gh_om_factory *f=s->drinking_factory;gh_om_object *o=NULL;
 if(!f||!f->bound||!s->drinking_handle||f->bindings.pools!=s->prefix.bindings.pools||
    f->bindings.work!=s->prefix.bindings.work||
    gh_room_object_lookup(f->bindings.pools,s->drinking_handle,GH_ROOM_OBJECT_OM,f,(void**)&o)||
    o!=s->drinking_create.object)return NULL;
 if(!o->registered||!o->runtime_created||o->runtime_kind!=0x3b1||o->runtime_resource_id!=0xffff||
    o->handle!=s->drinking_handle||o->view.original_vtable214!=0x42aa98||o->view.size!=0x790)return NULL;
 return o;
}

static gh_actor_model_status drinking_initialize_00284eb8(gh_enemy2a2_virtual_init *s)
{
 gh_enemy2a2_init *p=&s->prefix;gh_om_factory *f=s->drinking_factory;uint8_t *raw=p->root->bytes;
 gh_enemy_entry *e=s->drinking_entry;
 if(!s->drinking_bound||!e||!e->published||&e->object.view!=p->root||
    e->b.work!=p->bindings.work||e->b.pools!=p->bindings.pools||
    e->resource.bytes!=p->resource.bytes||e->resource.file_extent!=p->resource.file_extent){s->frontier=0x30fa98;return GH_ACTOR_MODEL_UNSUPPORTED;}
 p->model.model.enemy_entry=e;e->heavy_model=&p->model.model;
 if(!gh_enemy_entry_model_is_registered_heavy(&p->model.model)){s->frontier=0x30fa98;return GH_ACTOR_MODEL_UNSUPPORTED;}
 if(!s->drinking_stage){
  if(!f||!f->bound||f->bindings.pools!=p->bindings.pools||f->bindings.work!=p->bindings.work){s->frontier=0x30fa98;return GH_ACTOR_MODEL_UNSUPPORTED;}
  gh_om_object *o=NULL;gh_scene_placement_status x=gh_om_factory_create_0030fa98(f,&s->drinking_create,0x3b1,0xffff,&o);
  if(x){s->frontier=f->frontier?f->frontier:0x30fa98;return GH_ACTOR_MODEL_UNSUPPORTED;}
  s->drinking_handle=o?o->handle:0;put(raw+0x15ec,s->drinking_handle);s->drinking_stage=o?1:4;
 }
 gh_om_object *o=s->drinking_handle?drinking_object(s):NULL;
 if(s->drinking_handle&&!o){s->frontier=0x30fa98;return GH_ACTOR_MODEL_UNSUPPORTED;}
 if(s->drinking_stage==1){
  gh_scene_placement_status x=gh_om_factory_initialize_runtime_weapon_001c9268(f,o);
  if(x){s->frontier=f->frontier?f->frontier:0x1c9268;return GH_ACTOR_MODEL_UNSUPPORTED;}
  s->drinking_stage=2;
 }
 if(s->drinking_stage==2){
  gh_actor_model *model=&o->initialization->model;const gh_actor_part *part;
  if(gh_actor_model_part_at(model,0,&part)||!part->alias_d0){s->frontier=0x14bfe0;return GH_ACTOR_MODEL_UNSUPPORTED;}
  gh_actor_model_status x=gh_actor_model_bind_external_parent(model,0,&p->model.model,2,o);
  if(x){s->frontier=0x1cf160;return x;}
  memcpy(o->view.alias_f0,p->root->alias_f0,12);memcpy(o->view.bytes+0x490,p->root->alias_f0,12);memset(o->view.bytes+0x100,0,12);
  const uint32_t position[]={0xbdcccccd,0x3d4ccccd,0},rotation[]={0,0,0x3f19999a};
  memcpy(part->alias_d0,position,12);memcpy(part->bytes+0x100,rotation,12);
  memcpy(o->view.bytes+0x610,position,12);memcpy(o->view.bytes+0x620,rotation,12);put(o->view.bytes+0x604,2);
  memset(o->view.bytes+0x2f4,0,4);o->view.bytes[0x2f5]=1;o->view.bytes[0x664]=0;
  s->drinking_stage=3;
 }
 if(s->drinking_stage==3){
  const gh_event_weapon_attachment attachment={&o->view,&o->initialization->model,p->root,&p->model.model,2};
  uint32_t pc=0;if(gh_event_weapon_follow_001cf3a8(&attachment,p->bindings.policy,&pc)){s->frontier=pc?pc:0x1cf3a8;return GH_ACTOR_MODEL_UNSUPPORTED;}
  if(gh_actor_model_update_hierarchy_00149eb8(&o->initialization->model,p->bindings.policy)){s->frontier=o->initialization->model.frontier;return GH_ACTOR_MODEL_UNSUPPORTED;}
  s->drinking_stage=4;
 }
 if(s->drinking_stage==4){
  const gh_effect_create_bindings *b=s->drinking_effect_bindings;
  if(!b||!b->storage.effects||b->storage.effects!=e->b.effects||b->work!=p->bindings.work||b->random!=p->bindings.random){s->frontier=0x306528;return GH_ACTOR_MODEL_UNSUPPORTED;}
  if(!s->drinking_effect.active){const gh_effect_create_request request={.bank=1,.index=2,.actor=p->root,.mode=0,.selector=-1};
   if(gh_effect_create_begin(&s->drinking_effect,&request)){s->frontier=0x306528;return GH_ACTOR_MODEL_UNSUPPORTED;}}
  gh_effect_create_bindings fx=*b;fx.model=&p->model.model;
  gh_effect_status x=gh_game_effect_create_00306528(&s->drinking_effect,&fx);
  if(x||!s->drinking_effect.complete){s->frontier=s->drinking_effect.frontier?s->drinking_effect.frontier:0x306528;return GH_ACTOR_MODEL_UNSUPPORTED;}
  s->drinking_stage=5;
 }
 p->frontier=0x157c18;return GH_ACTOR_MODEL_OK;
}

gh_actor_motion_status gh_enemy2a2_drinking_mark_00285678(gh_enemy2a2_virtual_init *s,
 gh_se_voice_engine *voices,uint32_t *frontier)
{
 if(!s||!frontier||!s->prefix.root)return GH_ACTOR_MOTION_ARGUMENT;
 uint8_t *raw=s->prefix.root->bytes;if(!word(raw+0x15ec))return GH_ACTOR_MOTION_OK;
 gh_om_object *o=drinking_object(s);
 if(!o||word(raw+0x15ec)!=s->drinking_handle||!o->initialization||
    !gh_enemy2a2_is_r500_entry(&s->prefix.request,s->prefix.bindings.work->room))return GH_ACTOR_MOTION_UNSUPPORTED;
 gh_actor_model *m=&o->initialization->model;
 if(m->external_owner!=o||m->external_parent!=&s->prefix.model.model||m->external_parent_index!=2){*frontier=0x1b79b0;return GH_ACTOR_MOTION_UNSUPPORTED;}
 if(gh_om_retire_mark_00312708(s->drinking_factory,s->drinking_handle,voices,frontier))return GH_ACTOR_MOTION_UNSUPPORTED;
 /* Host lifetime equivalent: a marked child cannot keep a dying parent
  * model borrowed while the original separate child mode3 awaits traversal. */
 if(gh_actor_model_clear_external_parent(m,o)){*frontier=0x1b79b0;return GH_ACTOR_MOTION_UNSUPPORTED;}
 put(raw+0x15ec,0);*frontier=0;return GH_ACTOR_MOTION_OK;
}

gh_actor_model_status gh_enemy2a2_initialize_00284af8(gh_enemy2a2_virtual_init *s,
    gh_title_player_view *actor,const gh_enemy_request *request,uint32_t argument,
    const gh_object_view *resource,const gh_enemy2a2_init_bindings *init_bindings,
    const gh_enemy2a2_pose_bindings *pose_bindings,const gh_enemy2a2_node_names *names,
    gh_em_numeric_policy policy,int *original_return)
{
    if (!s || !original_return) return GH_ACTOR_MODEL_ARGUMENT;
    *original_return=0;
    int result;
    gh_actor_model_status status=gh_enemy2a2_initialize_prefix_00284af8(&s->prefix,actor,
        request,argument,resource,init_bindings,&result);
    s->frontier=s->prefix.frontier;
    if(gh_enemy2a2_is_r500_entry(request,init_bindings->work->room)&&status==GH_ACTOR_MODEL_UNSUPPORTED&&s->frontier==0x30fa98){
        status=drinking_initialize_00284eb8(s);if(status)return status;
        status=GH_ACTOR_MODEL_UNSUPPORTED;s->frontier=0x157c18;
    }
    if (status!=GH_ACTOR_MODEL_UNSUPPORTED || s->frontier!=0x157c18) return status;
    status=gh_enemy2a2_pose_continue_002851b8(&s->pose,&s->prefix,pose_bindings);
    s->frontier=s->pose.frontier;
    if (status!=GH_ACTOR_MODEL_UNSUPPORTED || s->frontier!=0x31d000) return status;
    status=gh_enemy2a2_finalize_0028540c(&s->final,&s->pose,names,policy,original_return);
    s->frontier=s->final.frontier;
    return status;
}

gh_actor_model_status gh_enemy2a2_release_native(gh_enemy2a2_virtual_init *s)
{
    if (!s) return GH_ACTOR_MODEL_ARGUMENT;
    if(s->prefix.root&&s->drinking_bound){
        int live=0;const gh_effect_create_bindings *fx=s->drinking_effect_bindings;
        if(fx&&fx->storage.effects&&(gh_effect_create_actor_has_live_refs(fx->storage.effects,s->prefix.root,&live)||live)){s->frontier=0x305b90;return GH_ACTOR_MODEL_BUSY;}
        if(word(s->prefix.root->bytes+0x15ec)){
            gh_om_object *o=drinking_object(s);if(!o||!o->initialization){s->frontier=0x1cf6e0;return GH_ACTOR_MODEL_BUSY;}
            gh_actor_model *m=&o->initialization->model;
            if(m->external_owner&&gh_actor_model_clear_external_parent(m,o)){s->frontier=0x1cf6e0;return GH_ACTOR_MODEL_BUSY;}
            put(s->prefix.root->bytes+0x15ec,0);
        }
    }
    gh_actor_model_status status=gh_enemy2a2_pose_release_prefix(&s->pose);
    if (status) {s->frontier=s->pose.frontier;return status;}
    status=gh_enemy2a2_init_release_prefix(&s->prefix);
    if (status) {s->frontier=s->prefix.model.frontier;return status;}
    *s=(gh_enemy2a2_virtual_init){0};
    return GH_ACTOR_MODEL_OK;
}

/* EMA5 cancellation uses shared typed allocation cleanup only. */
gh_actor_model_status gh_enemy_ema5_release_native(gh_enemy2a2_virtual_init *s)
{
  if (!s)
    return GH_ACTOR_MODEL_ARGUMENT;
  if (s->drinking_bound || s->drinking_stage)
    return GH_ACTOR_MODEL_BUSY;
  gh_actor_model_status status = gh_enemy2a2_pose_release_prefix(&s->pose);
  if (status) {
    s->frontier = s->pose.frontier;
    return status;
  }
  status = gh_enemy2a2_init_release_prefix(&s->prefix);
  if (status) {
    s->frontier = s->prefix.model.frontier;
    return status;
  }
  *s = (gh_enemy2a2_virtual_init){0};
  return GH_ACTOR_MODEL_OK;
}

#include "game_enemy_ema5_final.inc"
