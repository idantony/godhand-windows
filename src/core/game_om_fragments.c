/*Actual1C28A0,ONE sharedimplementation for303/305/320.*/
#include "game_om_fragments.h"
#include "game_om_base.h"
#include "game_actor_model_nodes.h"
#include <string.h>
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}static void put(uint8_t*p,size_t o,uint32_t n){memcpy(p+o,&n,4);}
static const gh_om_fragment_profile profiles[]={
    /* R703 chair. 317B20 -> 1825E0, 182690 creates the box and
     * inactive 2E attack sphere. 182818 delegates to 1C29D0. */
    {0x42f,0x920,0x317b20,0x422928,0x182668,0x182818,
     0,{0x404f5c29,0x3f800000,0x3f800000},8,0},
    /* R803 OM81:316230/1B2220, nine pieces; virtual Move1B2478 ->1C29D0. */
    {0x381,0x980,0x316230,0x4284a0,0x1b22a8,0x1b2478,
     0,{0x40333333,0x3fb33333,0x3fb33333},9,0},
    /* R500 SML, 3168C0 -> 16F3B0. OL00 has six pieces and no 5A0 bit 4. */
    {0x400,0x860,0x3168c0,0x420070,0x16f438,0x16f5e8,
     0,{0x3fcccccd,0x3f800000,0x3f99999a},6,0},
    /* 3169A0 ->16F988, original OL02, nine fragment records and one box. */
    {0x402,0x980,0x3169a0,0x420240,0x16fa10,0x16fbd8,
     0,{0x40266666,0x3fe66666,0x3f99999a},9,0},
    /* OL03..05: original 316A10/316A80/316AF0 constructors. The
     * extent tuple carries Cylinder F12 height / F13 radius, not a box.
     * Their virtual break uses the room EST (1:3/4/5), no embedded bank. */
    {0x403,0x860,0x316a10,0x420328,0x16fd08,0x16fe48,
     0,{0x40400000,0x3f4ccccd,0},6,0},
    {0x404,0x920,0x316a80,0x420410,0x16fff0,0x170130,
     0,{0x40800000,0x3f4ccccd,0},8,0},
    {0x405,0x920,0x316af0,0x4204f8,0x1702d8,0x170418,
     0,{0x40800000,0x3f4ccccd,0},8,0},
    /* R403 scrn panels. 187838 sets eight pieces, a type B box
     * and the secondary item 89 before the shared 1C28A0. */
    {0x302,0x920,0x313b40,0x423148,0x1877d8,0x187958,
     0,{0x40000000,0x40000000,0x3fcccccd},8,0},
    /* 178368/178618/178B20/178E18 all finish through1C28A0;
     * all four original Move wrappers directlycall1C29D0. */
    {0x414,0x860,0x3170a0,0x4213c0,0x178340,0x1784f8,
     0,{0x3f19999a,0x3fc00000,0x3f19999a},6,0},
    {0x415,0x920,0x317110,0x4214a8,0x1785f0,0x1787a0,
     0,{0,0,0},8,0},
    {0x417,0x920,0x3171f0,0x421658,0x178af8,0x178cc0,
     0,{0x406ccccd,0x3fc00000,0x3fad0e56},8,0},
    {0x418,0xce0,0x317260,0x421740,0x178db8,0x178f58,
     0,{0x4099999a,0x40400000,0x4099999a},18,1},
    /* R202 grave00..05. Their constructors, box extents and fragment
     * counts come in two families. Each Move delegates to 1C29D0. */
    {0x340,0x860,0x315580,0x4268c8,0x19ff30,0x1a00b0,
     0,{0x3f99999a,0x3fc00000,0x3f99999a},6,0},
    {0x341,0x800,0x3155f0,0x4269b0,0x1a01a8,0x1a0320,
     0,{0x3f800000,0x40000000,0x3f800000},5,0},
    {0x342,0x860,0x315660,0x426a98,0x1a0418,0x1a0598,
     0,{0x3f99999a,0x3fc00000,0x3f99999a},6,0},
    {0x343,0x860,0x3156d0,0x426b80,0x1a0690,0x1a0810,
     0,{0x3f99999a,0x3fc00000,0x3f99999a},6,0},
    {0x344,0x800,0x315740,0x426c68,0x1a0908,0x1a0a80,
     0,{0x3f800000,0x40000000,0x3f800000},5,0},
    {0x345,0x860,0x3157b0,0x426d50,0x1a0b78,0x1a0cf8,
     0,{0x3f99999a,0x3fc00000,0x3f99999a},6,0},
    /* R201 original19AA80/19AD00 share1C28A0/1C29D0, seven pieces. */
    {0x32b,0x8c0,0x314c50,0x425630,0x19aa20,0x19aba8,
     0,{0x40333333,0x3f800000,0x3fcccccd},7,0},
    {0x32c,0x8c0,0x314cc0,0x425718,0x19aca0,0x19ae28,
     0,{0x404ccccd,0x3f8ccccd,0x3fb33333},7,0},
    /* 349 has its own receiving cylinder and disabled attacking sphere;
     * ordinary enclosingMove remains original1C29D0. */
    {0x349,0x980,0x315970,0x427148,0x1a3d98,0x1a3fd8,
     0,{0,0,0},9,1},
    /* 314E10 -> 19BE28/19BF10. The Move wrapper delegates to 1C29D0. */
    {0x32f,0x920,0x314e10,0x4259d8,0x19beb0,0x19c030,
     0,{0x3fb33333,0x400ccccd,0x3fb33333},8,0},
    /* 193468/193550, 19D9C0/19DAA8, 19DC48/19DD30. */
    {0x31b,0x800,0x3145c0,0x424790,0x1934f0,0x1936a8,
     0x3eab851f,{0x3f970a3d,0x3fce147b,0x3f2b851f},5,1},
    {0x336,0x800,0x315120,0x425fb0,0x19da48,0x19dbd8,
     0,{0x3fa66666,0x3ff33333,0x3f4ccccd},5,0},
    {0x337,0x860,0x315190,0x426098,0x19dcd0,0x19de60,
     0x3ecccccd,{0x3f4ccccd,0x40933333,0x3f4ccccd},6,0},
};

const gh_om_fragment_profile *gh_om_fragment_profile_for(uint32_t kind)
{
    for(size_t i=0;i<sizeof(profiles)/sizeof(profiles[0]);i++)
        if(profiles[i].kind==kind)return &profiles[i];
    return NULL;
}

gh_scene_placement_status gh_om_fragment_construct(const gh_om_fragment_profile *profile,
    void *memory,size_t size,gh_title_player_view *out)
{
    if(!profile||!memory||!out)return GH_PLACE_ARGUMENT;
    if(size<profile->bytes)return GH_PLACE_BOUNDS;
    gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,size,out);
    if(status)return status;
    uint8_t *actor=memory;
    put(actor,0x214,profile->vtable);
    out->original_vtable214=profile->vtable;
    const uint32_t vf0[4]={0,0,0,0x3f800000};
    for(unsigned i=0;i<profile->fragments;i++){
        uint8_t *fragment=actor+0x620+(size_t)i*0x60;
        for(unsigned j=0;j<5;j++)memcpy(fragment+j*16,vf0,sizeof(vf0));
        fragment[0x54]=0;
    }
    return GH_PLACE_OK;
}

/* 16F5A8 / 16FB90 passes the bounded EFF member addressed by original DATword3.
 * Registration follows1C28A0 and does not consume MT. Retain the exact asset
 * and table across retries; a different host effects owner is never adopted. */
static gh_scene_placement_status ol_fragment_register(gh_om303_state *base,gh_om_object *o,
 const gh_om_initializer_bindings *b)
{
 gh_om_ol_fragment_state *s=(gh_om_ol_fragment_state*)base;const gh_object_view *r=&o->resource;
 if(!o->registered||o->runtime_created||!gh_om_fragment_effect_bank(o->source.type)||r->kind!=o->source.type||
    !r->bytes||!r->file_extent_known||!o->resource_manager||
    gh_game_objects_validate_source(o->resource_manager,&r->source,r->bytes,r->file_extent))return GH_PLACE_ARGUMENT;
 if(!b->effects||!b->init||!b->effects->storage.effects||b->effects->work!=b->work||
    b->effects->random!=&b->init->random||(b->effects->model&&b->effects->model!=&base->common.model)){
  base->frontier=0x305758;return GH_PLACE_UNSUPPORTED;
 }
 if(s->effects&&(s->effects!=b->effects->storage.effects||r->bytes!=s->resource.bytes||
    r->file_extent!=s->resource.file_extent||
    gh_game_objects_validate_source(o->resource_manager,&s->resource.source,s->resource.bytes,s->resource.file_extent))){
  base->frontier=0x305758;return GH_PLACE_UNSUPPORTED;
 }
 if(s->bank_registered)return GH_PLACE_OK;
 gh_bundle bundle;gh_bundle_entry eff;
 if(r->file_extent<16||gh_bundle_open(r->bytes,r->file_extent,&bundle)||
    gh_bundle_find(&bundle,"EFF",0,&eff)||w(r->bytes+12)!=eff.offset){base->frontier=0x305758;return GH_PLACE_BOUNDS;}
 s->effects=b->effects->storage.effects;s->effect_data=(gh_effect_view){eff.bytes,eff.size};s->resource=*r;
 gh_effect_status status=gh_game_effects_register_ol_fragment_00305758(s->effects,
  gh_om_fragment_effect_bank(r->kind),s->effect_data);
 if(status){base->frontier=s->effects->frontier?s->effects->frontier:0x305758;return GH_PLACE_UNSUPPORTED;}
 s->bank_registered=1;return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_ol_fragment_release_effect(gh_om_ol_fragment_state *s)
{
 if(!s)return GH_PLACE_ARGUMENT;if(!s->bank_registered)return GH_PLACE_OK;
 gh_effect_status status=gh_game_effects_release_ol_fragment_00305778(s->effects,
  gh_om_fragment_effect_bank(s->resource.kind),s->effect_data);
 if(status){s->fragment.frontier=s->effects->frontier?s->effects->frontier:0x305778;return GH_PLACE_UNSUPPORTED;}
 s->bank_registered=0;return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_ol_fragment_abort(gh_om_ol_fragment_state *s)
{
 if(!s)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status e=gh_om_ol_fragment_release_effect(s);if(e)return e;
 return gh_om303_abort(&s->fragment);
}

static int fragment_ol_room_cylinder(unsigned kind)
{return kind>=0x403&&kind<=0x405;}

static int fragment_has_sphere(unsigned kind)
{return kind==0x381||kind==0x349||kind==0x414||kind==0x415||kind==0x417||kind==0x42f;}

static gh_scene_placement_status fragment_fail(gh_om303_state *s,uint32_t frontier,
    gh_scene_placement_status status)
{
    s->frontier=frontier;
    return status;
}

gh_scene_placement_status gh_om_fragment_initialize(const gh_om_fragment_profile *profile,
    gh_om303_state *s,gh_om_object *object,const gh_om_initializer_bindings *b,int *out)
{
    if(!profile||!s||!object||!b||!out||object->source.type!=profile->kind)
        return GH_PLACE_ARGUMENT;
    *out=0;
    int inherited;
    gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(
        &s->common,object,b,&inherited);
    if(status)return fragment_fail(s,s->common.frontier,status);
    if(!inherited)return fragment_fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
    uint8_t *actor=object->view.bytes;
    if(!s->stage){
        uint32_t frontier;
        int created;
        if(!b->init)return fragment_fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);
        if(gh_hitarea_object_create_001fe218(b->init,&object->view,2,
            &s->common.hitarea,&created,&frontier))
            return fragment_fail(s,frontier?frontier:0x1fe218,GH_PLACE_UNSUPPORTED);
        s->common.hitarea_created=(uint8_t)created;
        put(actor,0x600,0);
        s->stage=1;
    }
    if(s->stage==1){
        if(s->common.hitarea_created){
            const uint32_t center[3]={0,profile->box_y,0}, rotation[3]={0};
            uint32_t frontier;
            int index;
            if(!b->shapes)return fragment_fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);
            const gh_hitarea_status shape=(profile->kind==0x349||profile->kind==0x415||fragment_ol_room_cylinder(profile->kind))?
                gh_hitarea_add_cylinder_001fdc00(&s->common.hitarea,b->shapes,
                    actor+0x80,center,rotation,fragment_ol_room_cylinder(profile->kind)?profile->box_extent[0]:profile->kind==0x415?0x3f800000:0x400ccccd,fragment_ol_room_cylinder(profile->kind)?profile->box_extent[1]:profile->kind==0x415?0x3f800000:0x3f4ccccd,&index,&frontier):
                gh_hitarea_add_box_001fd9d8(&s->common.hitarea,b->shapes,
                    actor+0x80,center,rotation,profile->box_extent,&index,&frontier);
            if(shape)
                return fragment_fail(s,frontier?frontier:0x1fd9d8,GH_PLACE_UNSUPPORTED);
            if(profile->receiver_flag){
                uint8_t *unit=s->common.hitarea.bytes;
                put(unit,0,w(unit)|1u);
            }
        }
        s->stage=2;
    }
    if(s->stage==2&&fragment_has_sphere(profile->kind)){
        uint32_t frontier=0;int present=0;
        if(gh_hitarea_object_create_001fe0e8(b->init,&object->view,0,&s->sphere_unit,&present,&frontier))
            return fragment_fail(s,frontier?frontier:0x1fe0e8,GH_PLACE_UNSUPPORTED);
        s->sphere_created=(uint8_t)(present&&!s->sphere_unit.fallback);
        put(actor,0x604,0);s->stage=3;
    }
    if(s->stage==3&&fragment_has_sphere(profile->kind)){
        if(s->sphere_unit.bytes){
            const uint32_t center[3]={0,profile->kind==0x381?0x3f800000:profile->kind==0x349?0x40400000:0,0};uint32_t frontier=0;int index;
            if(gh_hitarea_add_sphere_001fdaf0(&s->sphere_unit,b->shapes,actor+0x80,
                center,profile->kind==0x381?0x40400000:profile->kind==0x414?0x3f800000:profile->kind==0x415?0x40400000:(profile->kind==0x417||profile->kind==0x42f)?0x40000000:0x3fc00000,&index,&frontier))
                return fragment_fail(s,frontier?frontier:0x1fdaf0,GH_PLACE_UNSUPPORTED);
            const uint16_t attack=profile->kind==0x381?0x32:profile->kind==0x349?0x52:0x2e;memcpy(s->sphere_unit.bytes+0x46,&attack,2);
            put(s->sphere_unit.bytes,0x4c,profile->kind==0x349?20:0);
            if(gh_hitarea_object_set_active_001fd668(&s->sphere_unit,0,&frontier))
                return fragment_fail(s,frontier?frontier:0x1fd668,GH_PLACE_UNSUPPORTED);
            if(profile->kind==0x381)put(s->sphere_unit.bytes,0,w(s->sphere_unit.bytes)|1u);
        }
        s->stage=4;
    }
    const unsigned bank=gh_om_fragment_effect_bank(profile->kind);
    if(s->stage==2||s->stage==4){
        put(actor,0x5e4,profile->kind==0x349?1:0);
        put(actor,0x5e8,bank);
        const int grave=profile->kind>=0x340&&profile->kind<=0x345;
        put(actor,0x5ec,fragment_ol_room_cylinder(profile->kind)?0:bank?1:(grave||profile->kind==0x302||profile->kind==0x418)?0x11:profile->kind==0x349?2:7);
        put(actor,0x5f0,bank);
        const uint16_t no_collision=profile->kind==0x349?0x2d:0xffff, health=profile->kind==0x349?50:1, secondary=profile->kind==0x403?0xffff:profile->kind==0x302?0x89:profile->kind==0x418?5:(grave||profile->kind==0x349)?0x2e:0;
        memcpy(actor+0x5f4,&no_collision,2);
        memcpy(actor+0x5f6,&secondary,2);
        memcpy(actor+0x548,&health,2);
        memcpy(actor+0x54a,&health,2);
        put(actor,0x608,0);
        s->segments=actor+0x620;
        actor[0x60c]=profile->fragments;
        if(profile->kind==0x418)put(actor,0x5b8,w(actor+0x5b8)|0x800u);
        status=gh_om_fragments_initialize_001c28a0(&s->common);
        if(status)return fragment_fail(s,s->common.frontier,status);
        if(profile->kind==0x349)put(actor,0x5b8,w(actor+0x5b8)|0x180u);
        s->stage=5;
    }
    if(bank){
        status=ol_fragment_register(s,object,b);if(status)return status;
        if(profile->kind==0x402)put(actor,0x5a0,w(actor+0x5a0)|0x10u);
    }
    s->frontier=0;
    *out=1;
    return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_fragments_initialize_001c28a0(gh_om_init_state*s){if(!s||!s->object||!s->model.ready||s->model.root.bytes!=s->object->view.bytes||s->object->view.size<0x612)return GH_PLACE_ARGUMENT;uint8_t*p=s->object->view.bytes;s->frontier=0;if(p[0x2b4]!=s->model.part_count){s->frontier=0x14bfe0;return GH_PLACE_BOUNDS;}uint16_t value=30;memcpy(p+0x610,&value,2);for(unsigned i=0;i<s->model.script.mesh_count;i++){const gh_actor_node_packets*packet;if(gh_actor_model_packet_at(&s->model,i,&packet)){s->frontier=0x14b6f8;return GH_PLACE_BOUNDS;}uint8_t*n=packet->node;if(n[0x40c]==0)put(n,0x380,w(n+0x380)&~1u);else if(n[0x40c]==0x40)put(n,0x380,w(n+0x380)|1u);}int limit=p[0x60c]<128?p[0x60c]:(int)p[0x60c]-256;for(unsigned i=1;(int)i<limit&&i<s->model.part_count;i++){const gh_actor_part*part;if(gh_actor_model_part_at(&s->model,i,&part)){s->frontier=0x14bfe0;return GH_PLACE_BOUNDS;}put(part->bytes,0x154,w(part->bytes+0x154)|0x18u);}return GH_PLACE_OK;}
