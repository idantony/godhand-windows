/* Original 001C9268, bounded to the original 361–363 weapon class. */
#include "game_enemy_weapon.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r804_entry.h"
#include "game_actor_model_nodes.h"
#include "game_actor_external_parent.h"
#include "game_event_player_reset.h"
#include <string.h>

enum {
    RESOURCES_READY=1, MODEL_READY, RECEIVER_CREATED, RECEIVER_SHAPED,
    RECEIVER_DISABLED, ATTACKER_CREATED, ATTACKER_SHAPED, ATTACKER_DISABLED,
    HIDE_LAYER, COMPLETE
};

static uint32_t word(const uint8_t *bytes)
{
    uint32_t result;
    memcpy(&result,bytes,4);
    return result;
}

static void put(uint8_t *bytes,uint32_t value)
{
    memcpy(bytes,&value,4);
}

static void half(uint8_t *bytes,uint16_t value)
{
    memcpy(bytes,&value,2);
}

static gh_actor_model_status stop(gh_enemy_weapon_init *s,uint32_t pc,gh_actor_model_status error)
{
    s->frontier=pc;
    return error;
}

static gh_actor_model_status sphere_error(uint32_t *frontier,gh_hitarea_status status,
    uint32_t pc,uint32_t fallback)
{
    *frontier=pc?pc:fallback;
    return status==GH_HITAREA_MEMORY?GH_ACTOR_MODEL_MEMORY:
        status==GH_HITAREA_BOUNDS?GH_ACTOR_MODEL_BOUNDS:GH_ACTOR_MODEL_UNSUPPORTED;
}

gh_actor_model_status gh_om_weapon_spheres_001c9268(gh_actor_model *model,gh_title_player_view *actor,gh_game_init_state *init,
    const gh_hitarea_shape_bindings *shapes,gh_hitarea_object hit[2],int index[2],
    uint8_t *owned,uint8_t *phase,uint32_t *frontier)
{
    if(!model||!actor||actor->bytes!=model->root.bytes||!init||!shapes||!shapes->pairs||!shapes->math||!shapes->math->initialized||
       !hit||!index||!owned||!phase||*phase>7||!frontier)return GH_ACTOR_MODEL_ARGUMENT;
    *frontier=0;
    const gh_actor_part *root;
    if(gh_actor_model_part_at(model,0,&root)||!root->bytes){
        *frontier=0x1fdaf0;
        return GH_ACTOR_MODEL_BOUNDS;
    }
    for(unsigned i=0;i<2;i++){
        const unsigned first=3*i;
        uint32_t pc=0;
        if(*phase==first){
            int present;
            gh_hitarea_status status=gh_hitarea_object_create_001fe0e8(init,actor,
                (uint8_t)(1-i),&hit[i],&present,&pc);
            if(status)return sphere_error(frontier,status,pc,0x1fe0e8);
            if(!present){
                if(!i){
                    *frontier=0x1fdaf0;
                    return GH_ACTOR_MODEL_UNSUPPORTED;
                }
                *phase=7;
                break;
            }
            if(!hit[i].fallback)*owned|=(uint8_t)(1u<<i);
            (*phase)++;
        }
        if(*phase==first+1){
            const uint32_t xyz[3]={0};
            gh_hitarea_status status=gh_hitarea_add_sphere_001fdaf0(&hit[i],shapes,root->bytes+0x80,
                xyz,i?0x3ecccccd:0x3e99999a,&index[i],&pc);
            if(status)return sphere_error(frontier,status,pc,0x1fdaf0);
            (*phase)++;
        }
        if(*phase==first+2){
            gh_hitarea_status status=gh_hitarea_object_set_active_001fd668(&hit[i],0,&pc);
            if(status)return sphere_error(frontier,status,pc,0x1fd668);
            if(i){
                half(hit[i].bytes+0x46,0x2f);
                put(hit[i].bytes+0x4c,50);
                memcpy(hit[i].bytes+0x10,shapes->math->zero_vector,12);
                put(hit[i].bytes+0x40,UINT32_MAX);
                half(hit[i].bytes+0x44,0);
            }
            (*phase)++;
        }
    }
    return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_om_weapon_spheres_release(gh_hitarea_object hit[2],uint8_t *owned,
    uint32_t *frontier)
{
    if(!hit||!owned||!frontier)return GH_ACTOR_MODEL_ARGUMENT;
    *frontier=0;
    for(unsigned i=2;i>0;i--){
        gh_hitarea_object *unit=&hit[i-1];
        if(!(*owned&(1u<<(i-1))))continue;
        uint32_t pc=0;
        gh_hitarea_status status=gh_hitarea_shapes_abort_object(unit,&pc);
        if(status)return sphere_error(frontier,status,pc,0x1fd580);
        status=gh_hitarea_object_release_empty_001fe278(unit,&pc);
        if(status)return sphere_error(frontier,status,pc,0x1fe148);
        *owned&=(uint8_t)~(1u<<(i-1));
        *unit=(gh_hitarea_object){0};
    }
    return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_enemy_weapon_initialize_001c9268(gh_enemy_weapon_init *s,
    gh_enemy_weapon *weapon,const gh_hitarea_shape_bindings *shapes,int *original)
{
    if(!s||!weapon||!shapes||!original||!weapon->handle||!weapon->object.view.bytes||
        !weapon->bindings.init||!weapon->bindings.packet_heap||!weapon->bindings.fog_rgb||
        !shapes->pairs||!shapes->math||!shapes->math->initialized)
        return GH_ACTOR_MODEL_ARGUMENT;
    *original=0;
    if(s->weapon&&(s->weapon!=weapon||s->shapes.pairs!=shapes->pairs||
        s->shapes.math!=shapes->math||s->shapes.policy!=shapes->policy))
        return GH_ACTOR_MODEL_BUSY;
    gh_title_player_view *object=&weapon->object.view;
    uint8_t *p=object->bytes;
    const uint16_t kind=weapon->kind;
    const int shield=kind==0x366;
    const int r200_weapon=kind==0x368;
    const int weapon3b7=kind==0x3b7;
    const int weapon379 = kind == 0x379;
    if (((kind < 0x361 || kind > 0x363) && !shield && !r200_weapon && !weapon3b7 && !weapon379) ||
        object->size < GH_ENEMY_WEAPON_363_BYTES || object->original_vtable214 != 0x42aa98 ||
        (word(p + 0x2fc) >> 16) != kind)
      return stop(s, 0x1c9268, GH_ACTOR_MODEL_UNSUPPORTED);
    void *identity=NULL;
    if(gh_room_object_lookup(weapon->bindings.pools,weapon->handle,GH_ROOM_OBJECT_ENEMY_WEAPON,
        weapon,&identity)||identity!=&weapon->object)return GH_ACTOR_MODEL_BUSY;
    s->weapon=weapon;
    s->shapes=*shapes;
    s->frontier=0;

    if(!s->stage){
        gh_object_view resource;
        if(!weapon->resource_owner||gh_game_objects_find(weapon->resource_owner,kind,&resource)||
            resource.bytes!=weapon->resource.bytes||!resource.file_extent_known||
            resource.file_extent>resource.size)return stop(s,0x31ccf0,GH_ACTOR_MODEL_BOUNDS);
        gh_bundle bundle;
        if(gh_bundle_open(resource.bytes,resource.file_extent,&bundle))
            return stop(s,0x31ccf0,GH_ACTOR_MODEL_BOUNDS);
        if(gh_bundle_find(&bundle,"MD",0,&s->geometry))
            return stop(s,0x149738,GH_ACTOR_MODEL_UNSUPPORTED);
        gh_bundle_error result=gh_bundle_find(&bundle,"TM3",0,&s->texture);
        if(result==GH_BUNDLE_NOT_FOUND){
            s->texture_mode=1;
            result=gh_bundle_find(&bundle,"T3L",0,&s->texture);
            if(result==GH_BUNDLE_NOT_FOUND){
                s->texture_mode=0;
                result=gh_bundle_find(&bundle,"T32",0,&s->texture);
            }
        }
        if(result&&result!=GH_BUNDLE_NOT_FOUND)
            return stop(s,0x31ccf0,GH_ACTOR_MODEL_BOUNDS);
        gh_actor_model_status status=gh_actor_model_bind_packet_inputs(&s->model,
            weapon->bindings.packet_heap,weapon->bindings.fog_rgb);
        if(status)return stop(s,0x149738,status);
        s->stage=RESOURCES_READY;
    }

    if(s->stage==RESOURCES_READY){
        int initialized;
        gh_actor_model_status status=gh_actor_model_initialize_00149738(&s->model,object,
            weapon->bindings.work,weapon->bindings.pools,&s->geometry,&s->texture,0,
            s->texture_mode,weapon->bindings.policy,&initialized);
        if(status)return stop(s,s->model.frontier,status);
        if(!initialized)return stop(s,0x312708,GH_ACTOR_MODEL_UNSUPPORTED);
        if(word(p+0x5e0))return stop(s,0x1b7de8,GH_ACTOR_MODEL_UNSUPPORTED);
        p[0x140]=0;
        put(p+0x5b8,word(p+0x5b8)|0x40);
        put(p+0x254,word(p+0x254)|0x88000000u);
        put(p+0x4a8,word(p+0x4a8)|0x10000000);
        half(p+0x570,0xffff);
        put(p+0x574,2);
        put(p+0x3a8,0x3f800000);
        put(p+0x600,0);
        put(p+0x604,0);
        put(p+0x630,0);
        /* 429FBC ->1C92E4 stores150 for0368; shared Init still runs fully. */
        /* 429FA0[3B7-361] ->1C92EC stores40. */
        put(p+0x668,weapon379?90u:weapon3b7?40u:r200_weapon?150u:shield?100u:(uint32_t)(120-30*(kind-0x361)));
        s->stage=MODEL_READY;
    }

    if(s->stage>=MODEL_READY&&s->stage<ATTACKER_DISABLED){
        uint8_t phase=(uint8_t)(s->stage-MODEL_READY);
        gh_actor_model_status status=gh_om_weapon_spheres_001c9268(&s->model,object,weapon->bindings.init,
            shapes,s->hit,s->shape_index,&s->hit_owned,&phase,&s->frontier);
        s->stage=(uint8_t)(MODEL_READY+phase);
        if(status)return status;
    }

    if(s->stage==ATTACKER_DISABLED||s->stage==HIDE_LAYER){
        for(unsigned i=0;i<s->model.script.mesh_count;i++){
            const gh_actor_node_packets *node;
            gh_actor_model_status status=gh_actor_model_packet_at(&s->model,i,&node);
            if(status)return stop(s,0x14b6f8,status);
            if(node->node[0x40c]==0x40){
                status=gh_actor_model_node_or_flags(&s->model,i,0x380,1);
                if(status)return stop(s,0x1b7280,status);
            }
        }
        p[0x2f4]=0;
        p[0x2f5]=0;
        p[0x2f6]=2;
        p[0x2f7]=0;
        put(p+0x5b8,word(p+0x5b8)&~0x40u);
        p[0x688]=0;
        put(p+0x68c,0);
        s->stage=COMPLETE;
    }
    *original=1;
    return GH_ACTOR_MODEL_OK;
}

/* Native proof of the original R200 flag10 producer, before the parent ctor
 * completes. Model publication/immutable request, not AI phase, authenticates it. */
static int weapon_368_parent(const gh_actor_model *model,const gh_title_player_view *parent)
{
    return gh_enemy_entry_model_requests_weapon(model,0x368)&&
        parent==&model->enemy_entry->object.view;
}

gh_actor_model_status gh_om_weapon_bind_0026ab20(const gh_event_weapon_attachment *a,
    uint16_t kind,const void *owner,gh_game_scene_tables *actors,gh_collision_scroll_mutation *scroll,
    gh_static_transform_policy policy,uint8_t *stage,uint32_t *frontier)
{
    if(!stage||!frontier)return GH_ACTOR_MODEL_ARGUMENT;
    *frontier=0;
    if(!a||!a->weapon||!a->weapon->bytes||a->weapon->size<0x665||!a->weapon_model||
       a->weapon_model->root.bytes!=a->weapon->bytes||!a->parent||!a->parent_model||
       a->parent_model->root.bytes!=a->parent->bytes||!owner||!actors||!scroll||
       (a->parent_part!=10&&a->parent_part!=16)||
       ((kind<0x361||kind>0x363)&&kind!=0x366&&kind!=0x368&&kind!=0x3b7&&kind!=0x379)||*stage>5)
        return GH_ACTOR_MODEL_ARGUMENT;
    if((kind==0x3b7||kind==0x379)&&(!gh_enemy_entry_model_requests_weapon(a->parent_model,kind)||
       a->parent!=&a->parent_model->enemy_entry->object.view))
        return GH_ACTOR_MODEL_ARGUMENT;
    if(kind==0x368&&!weapon_368_parent(a->parent_model,a->parent))
        return GH_ACTOR_MODEL_ARGUMENT;
    uint8_t *p=a->weapon->bytes;
    gh_actor_model *model=a->weapon_model;
    if(*stage>=2&&(model->external_owner!=owner||model->external_parent!=a->parent_model||
       model->external_parent_index!=(uint32_t)a->parent_part))return GH_ACTOR_MODEL_BUSY;
    if(*stage<=1){
        const gh_actor_part *hand,*child;
        *frontier=0x1cf160;
        if(gh_actor_model_part_at(a->parent_model,(unsigned)a->parent_part,&hand)||
           gh_actor_model_part_at(model,0,&child)||!hand->bytes||!child->bytes||!child->alias_d0)
            return GH_ACTOR_MODEL_UNSUPPORTED;
        const gh_actor_model_status status=gh_actor_model_bind_external_parent(model,0,
            a->parent_model,(unsigned)a->parent_part,owner);
        if(status)return status;
        const uint32_t xyz_standard[]={0x3e4ccccd,0xbcf5c28f,0x3e99999a};
        const uint32_t xyz_363[]={0x3e99999a,0xbd8f5c29,0x3f19999a};
        uint32_t xyz[3];
        memcpy(xyz,kind==0x363?xyz_363:xyz_standard,sizeof(xyz));
        uint32_t angles[]={0,0x3eb2b8c2,0};
        if(a->parent_part==10){
            xyz[0]^=0x80000000u;
            angles[1]^=0x80000000u;
        }
        if(kind==0x366){
            /* 445454 selects 26AC00, preserving the chosen hand and zeroing its transform. */
            memset(xyz,0,sizeof(xyz));
            memset(angles,0,sizeof(angles));
        }
        memcpy(child->alias_d0,xyz,12);
        memcpy(child->bytes+0x100,angles,12);
        put(p+0x604,(unsigned)a->parent_part);
        memcpy(p+0x610,xyz,12);
        memcpy(p+0x620,angles,12);
        p[0x2f4]=0;
        p[0x2f5]=1;
        p[0x2f6]=p[0x2f7]=p[0x664]=0;
        *stage=2;
    }
    if(*stage==2){
        const gh_game_event_status status=gh_event_weapon_follow_001cf3a8(a,policy,frontier);
        if(status){
            if(!*frontier)*frontier=0x1cf3a8;
            return GH_ACTOR_MODEL_UNSUPPORTED;
        }
        *stage=3;
    }
    if(*stage==3){
        const gh_actor_model_status status=gh_actor_model_update_hierarchy_00149eb8(model,policy);
        if(status){
            *frontier=model->frontier?model->frontier:0x149eb8;
            return status;
        }
        *stage=4;
    }
    if(*stage==4){
        char name[9]={0};
        uint32_t changed;
        memcpy(name,p+0x540,8);
        if(gh_collision_scroll_set_enabled_001332d0(actors,scroll,name,0,&changed)){
            *frontier=0x1331b8;
            return GH_ACTOR_MODEL_UNSUPPORTED;
        }
        *stage=5;
    }
    *frontier=0;
    return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_enemy_weapon_attach_0026ab20(gh_enemy_weapon_init *s,
    const gh_title_player_view *parent,gh_actor_model *parent_model,
    gh_game_scene_tables *actors,gh_collision_scroll_mutation *scroll)
{
    if(!s||s->stage!=COMPLETE||!s->weapon||!parent||!parent->bytes||parent->size<=0x17c3||
        !parent->alias_f0||!parent_model||parent_model->root.bytes!=parent->bytes||!actors||!scroll)
        return GH_ACTOR_MODEL_ARGUMENT;
    if(s->attach_stage&&(s->parent!=parent||s->parent_model!=parent_model||
        s->actors!=actors||s->scroll!=scroll))return GH_ACTOR_MODEL_BUSY;
    const uint32_t parent_kind=word(parent->bytes+0x564);
    const int stage6_weapon=s->weapon->kind==0x363&&
        s->weapon->bindings.work==parent_model->work&&s->weapon->bindings.pools==parent_model->pools&&
        gh_enemy_entry_model_requests_weapon(parent_model,0x363)&&parent==&parent_model->enemy_entry->object.view;
    const int em79_blade=s->weapon->kind==0x362&&parent_model->motion_owner&&
        gh_r804_side4a_pair(parent_model->motion_owner)&&parent==&parent_model->enemy_entry->object.view&&
        s->weapon->bindings.work==parent_model->work&&s->weapon->bindings.pools==parent_model->pools;
    const int standard_weapon=s->weapon->kind==0x361&&
        (parent_kind==0x200||parent_kind==0x203||
         (s->weapon->bindings.work==parent_model->work&&s->weapon->bindings.pools==parent_model->pools&&
          gh_enemy_entry_model_requests_weapon(parent_model,0x361)&&parent==&parent_model->enemy_entry->object.view));
    const int shield =
        s->weapon->kind == 0x366 &&
        (parent_kind == 0x21a || parent_kind == 0x21c || parent_kind == 0x21e || parent_kind == 0x22f ||
         parent_kind == 0x21d || parent_kind == 0x22c || parent_kind == 0x24c ||
         (parent_kind == 0x22e && parent_model->enemy_entry && parent_model->work &&
          gh_enemy_mixed_is_cem00_entry(&parent_model->enemy_entry->request, parent_model->work->room)) ||
         ((parent_kind == 0x21b || parent_kind == 0x22d) && parent_model->work &&
          parent_model->enemy_entry &&
          gh_enemy_stage5_is_cem00_entry(&parent_model->enemy_entry->request, parent_model->work->room))) &&
        gh_enemy_entry_model_requests_weapon(parent_model, 0x366) &&
        parent == &parent_model->enemy_entry->object.view;
    const int weapon3b7=(s->weapon->kind==0x3b7||s->weapon->kind==0x379)&&
        s->weapon->bindings.work==parent_model->work&&s->weapon->bindings.pools==parent_model->pools&&
        gh_enemy_entry_model_requests_weapon(parent_model,s->weapon->kind)&&parent==&parent_model->enemy_entry->object.view;
    if((s->weapon->kind==0x3b7||s->weapon->kind==0x379)&&!weapon3b7)return GH_ACTOR_MODEL_ARGUMENT;
    const int r200_weapon=s->weapon->kind==0x368&&
        s->weapon->bindings.work==parent_model->work&&s->weapon->bindings.pools==parent_model->pools&&
        weapon_368_parent(parent_model,parent);
    if(s->weapon->kind==0x368&&!r200_weapon)
        return GH_ACTOR_MODEL_ARGUMENT;
    if((parent_kind!=0x202&&!standard_weapon&&!shield&&!r200_weapon&&!weapon3b7&&!stage6_weapon&&!em79_blade)||
        (s->weapon->kind==0x363&&parent->bytes[0x17c3]))
        return stop(s,0x26acdc,GH_ACTOR_MODEL_UNSUPPORTED);

    gh_title_player_view *weapon=&s->weapon->object.view;
    if(!s->attach_stage){
        memmove(weapon->alias_f0,parent->alias_f0,12);
        memmove(weapon->bytes+0x490,weapon->alias_f0,12);
        memset(weapon->bytes+0x100,0,12);
        s->parent=parent;
        s->parent_model=parent_model;
        s->actors=actors;
        s->scroll=scroll;
        s->attach_stage=1;
    }
    const gh_event_weapon_attachment attachment={weapon,&s->model,parent,parent_model,
        parent->bytes[0x17c3]?10:16};
    const gh_actor_model_status status=gh_om_weapon_bind_0026ab20(&attachment,
        s->weapon->kind,s,actors,scroll,s->weapon->bindings.policy,&s->attach_stage,&s->frontier);
    if(!status&&shield) {
        /* 26ADB0 arms selector 06 through 1D04D0 before retaining the shield. */
        weapon->bytes[0x2f5]=6;
    }
    return status;
}

gh_actor_model_status gh_enemy_weapon_release_init(gh_enemy_weapon_init *s)
{
    if(!s)return GH_ACTOR_MODEL_ARGUMENT;
    if(s->attach_stage>=2&&s->model.external_owner){
        gh_actor_model_status status=gh_actor_model_clear_external_parent(&s->model,s);
        if(status)return stop(s,0x1cf160,status);
    }
    gh_actor_model_status status=gh_om_weapon_spheres_release(s->hit,&s->hit_owned,&s->frontier);
    if(status)return status;
    status=gh_actor_model_release(&s->model);
    if(status)return stop(s,0x149738,status);
    if(s->weapon&&s->weapon->loose_model==&s->model){
        s->weapon->loose_model=NULL;s->weapon->loose_source_handle=0;
    }
    *s=(gh_enemy_weapon_init){0};
    return GH_ACTOR_MODEL_OK;
}
