/* Original149738 whole ordered node loop,14B640 boxunion and14BFE0.
 * Native semantic packetrefs replace PS2 DMA addresses; no skin execution. */
#include "game_actor_model_nodes.h"
#include "game_om3b3.h"
#include "game_enemy_3031.h"
#include "game_om_fragments.h"
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
typedef struct {uint32_t handle;uint8_t*bytes;gh_actor_node_packets packet;gh_model_mesh mesh;uint32_t program[2];} actor_node;
struct gh_actor_model_nodes {actor_node *entries;size_t allocated,complete,count;gh_r207_allocation object_allocation;size_t object_bytes,palette_offset[2],part_table_offset;gh_actor_object_packets object;uint8_t object_ready;};
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}static void put(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
static float add(float a,float b){volatile float n=a+b;return n;}static float sub(float a,float b){volatile float n=a-b;return n;}static float mul(float a,float b){volatile float n=a*b;return n;}
static gh_actor_model_status fail(gh_actor_model*s,uint32_t f,unsigned d,gh_actor_model_status e){s->frontier=f;s->detail=d;return e;}
static void merge(float*a,const float*b){for(unsigned k=0;k<3;k++){float l=sub(a[k],a[k+3]),r=add(a[k],a[k+3]),x=sub(b[k],b[k+3]),y=add(b[k],b[k+3]);if(l<x)x=l;if(y<r)y=r;float half=mul(sub(y,x),.5f);a[k]=add(half,x);a[k+3]=half;}}
static gh_actor_model_status append(gh_actor_model*s,actor_node*n){uint8_t*root=s->root.bytes,*node=n->bytes;gh_model_mesh*m=&n->mesh;
 put(node,0x414,0);if(m->alpha){put(node,0x380,w(node+0x380)|0x20000000);put(root,0x254,w(root+0x254)|0x20000000);}if(m->flags&0x2000)put(node,0x380,w(node+0x380)|0x40000000);node[0x40c]=m->layer;if(m->flags&0x100000)put(node,0x380,w(node+0x380)|0x800000);if(m->flags&8)put(node,0x410,w(node+0x410)|0x20000000);
 if((uint8_t)(root[0x2b1]+1)==1)memcpy(root+0x260,n->packet.box,24);else{fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TONEAREST))return fail(s,0x1f91d0,0,GH_ACTOR_MODEL_UNSUPPORTED);float box[6];memcpy(box,root+0x260,24);merge(box,n->packet.box);int ok=fesetenv(&saved);if(ok)return fail(s,0x1f91d0,0,GH_ACTOR_MODEL_UNSUPPORTED);memcpy(root+0x260,box,24);}root[0x2b1]=(uint8_t)(root[0x2b1]+1);return GH_ACTOR_MODEL_OK;}
gh_actor_model_status gh_actor_model_build_nodes(gh_actor_model*s,gh_static_transform_policy policy,int*out){
 if(!s||!s->bound||s->stage<3||!s->packet_heap||!out)return GH_ACTOR_MODEL_ARGUMENT;*out=0;
 if(!s->nodes){struct gh_actor_model_nodes*n=calloc(1,sizeof(*n));if(!n)return GH_ACTOR_MODEL_MEMORY;n->count=s->script.mesh_count;n->entries=calloc(n->count,sizeof(*n->entries));if(!n->entries){free(n);return GH_ACTOR_MODEL_MEMORY;}s->nodes=n;n->entries[0].handle=s->first_node_handle;n->entries[0].bytes=s->first_node;n->allocated=1;}
 struct gh_actor_model_nodes*n=s->nodes;
 while(n->complete<n->count){size_t i=n->complete;actor_node*e=n->entries+i;if(i>=n->allocated){if(w((uint8_t*)s->work+0x594)&0x40000){s->work->flags|=0x400000;return fail(s,0x149310,(unsigned)i,GH_ACTOR_MODEL_MEMORY);}gh_room_block_pool*p=&s->pools->blocks[1];void*bytes=NULL;if(gh_room_block_take_002a97a0(p,w((uint8_t*)s->work+0x594),&e->handle,&bytes)||!bytes){s->work->flags|=0x400000;return fail(s,0x149310,(unsigned)i,GH_ACTOR_MODEL_MEMORY);}p->remaining1c--;if(p->remaining1c<p->limit24)p->limit24=p->remaining1c;e->bytes=bytes;memset(bytes,0,0x480);const unsigned ones[]={0x2a8,0x1b0,0x1c4,0x1d8,0x280,0x294};for(unsigned j=0;j<6;j++)put(bytes,ones[j],0x3f800000);n->allocated++;}
 if(gh_model_mesh_at(&s->script,i,&e->mesh))return fail(s,0x149738,(unsigned)i,GH_ACTOR_MODEL_BOUNDS);int original;gh_actor_model_status status=gh_actor_packets_build_00148420(&e->packet,e->bytes,0x480,&s->script,i,&s->texture,s->texture_flags|0x1080,s->packet_argument,s->packet_heap,policy,&original);if(status){if(status==GH_ACTOR_MODEL_MEMORY)s->work->flags|=0x200000;return fail(s,e->packet.frontier,(unsigned)i,status);}if(!original)return fail(s,0x148420,(unsigned)i,GH_ACTOR_MODEL_UNSUPPORTED);status=append(s,e);if(status)return status;n->complete++;}
 uint8_t*root=s->root.bytes;int special=0;for(size_t i=0;i<n->count;i++)if(n->entries[i].mesh.flags&0x1000000)special=1;if(!special)put(root,0x250,w(root+0x250)|0x400);
 if(!s->borrowed_fog_rgb)return fail(s,0x14bfe0,0,GH_ACTOR_MODEL_UNSUPPORTED);
 /*14BFE0 boundedpart palette. Original formulas assume <=42; larger source
  * would underflow the42-part VU window and remains explicitunsupported. */
 if(s->part_count>42)return fail(s,0x14bfe0,s->part_count,GH_ACTOR_MODEL_UNSUPPORTED);
 if(!n->object_ready){n->object_bytes=(size_t)s->part_count*0x84+0x3c0;if(!n->object_allocation.pointer&&gh_heap_allocate(s->packet_heap,n->object_bytes,64,&n->object_allocation)){s->work->flags|=0x200000;return fail(s,0x30ee08,0,GH_ACTOR_MODEL_MEMORY);}size_t stride=((size_t)s->part_count*4+1)*16;n->palette_offset[0]=0x3a0;n->palette_offset[1]=0x3a0+stride;n->part_table_offset=0x3a0+stride*2;if(n->part_table_offset+(size_t)s->part_count*4>n->object_bytes)return fail(s,0x14bfe0,0,GH_ACTOR_MODEL_BOUNDS);memcpy(&n->object.fog_rgb,s->borrowed_fog_rgb,4);n->object.fog_rgb&=0xffffffu;
 /* Raw238/220..234/278 pointers remainzero. Typed allocation and offsets are
  * canonical, not hostptrs embedded in PS2words. Programselectors reference
  * recovered native kernel identities, not an interpreter/DMA upload ack. */
 for(unsigned p=0;p<2;p++){n->object.object_program[p]=2;n->object.node_selector[p]=0x80000002u;n->object.header_offset[p]=(size_t)p*0x80;n->object.constants_offset[p]=0x100+(size_t)p*0x150;n->object.palette_offset[p]=n->palette_offset[p];for(size_t i=0;i<n->count;i++)n->entries[i].program[p]=0x80000002u;}n->object.parts=s->parts;n->object.part_count=s->part_count;n->object.part_table_offset=n->part_table_offset;n->object.bytes=n->object_bytes;n->object.palette_unpack=0x6c000000u|(s->part_count*4u)<<16;n->object.dma_constants=0x30000015;n->object.cycle=0x1000404;n->object.gif=UINT64_C(0x1000000000008001);n->object.gs_fog_register=0x3d;n->object.dma_palette=0x30000000u|(s->part_count*4u+1);n->object.ret=0x70000000;n->object.flush=0x11000000;n->object.direct=0x50000002;n->object.mscnt=0x11000000;n->object.ready=1;n->object_ready=1;}
 for(size_t i=0;i<n->count;i++)if(n->entries[i].mesh.flags&16)put(n->entries[i].bytes,0x380,w(n->entries[i].bytes+0x380)|1);
 s->stage=4;s->ready=1;s->frontier=0;s->detail=0;*out=1;return GH_ACTOR_MODEL_OK;
}
gh_actor_model_status gh_actor_model_node_at(const gh_actor_model*s,unsigned i,const uint8_t**out,size_t*mesh){if(!s||!out||!mesh||!s->nodes)return GH_ACTOR_MODEL_ARGUMENT;if(i>=s->nodes->complete)return GH_ACTOR_MODEL_BOUNDS;*out=s->nodes->entries[i].bytes;*mesh=i;return GH_ACTOR_MODEL_OK;}
gh_actor_model_status gh_actor_model_packet_at(const gh_actor_model*s,unsigned i,const gh_actor_node_packets**out){if(!s||!out||!s->nodes)return GH_ACTOR_MODEL_ARGUMENT;if(i>=s->nodes->complete)return GH_ACTOR_MODEL_BOUNDS;*out=&s->nodes->entries[i].packet;return GH_ACTOR_MODEL_OK;}
gh_actor_model_status gh_actor_model_release_nodes(gh_actor_model*s){if(!s)return GH_ACTOR_MODEL_ARGUMENT;struct gh_actor_model_nodes*n=s->nodes;if(!n)return GH_ACTOR_MODEL_OK;for(size_t i=n->allocated;i;i--){actor_node*e=n->entries+i-1;gh_actor_model_status status=gh_actor_packets_release(&e->packet);if(status)return status;if(i>1&&e->handle){if(gh_room_block_put_002a9800(&s->pools->blocks[1],e->handle))return GH_ACTOR_MODEL_BUSY;s->pools->blocks[1].remaining1c++;}}if(n->object_allocation.pointer&&gh_heap_release(s->packet_heap,n->object_allocation))return GH_ACTOR_MODEL_MEMORY;free(n->entries);free(n);s->nodes=NULL;s->root.bytes[0x2b1]=0;put(s->root.bytes,0x25c,0);return GH_ACTOR_MODEL_OK;}

gh_actor_model_status gh_actor_model_object_packet(const gh_actor_model*s,const gh_actor_object_packets**out){if(!s||!out||!s->nodes)return GH_ACTOR_MODEL_ARGUMENT;*out=&s->nodes->object;return GH_ACTOR_MODEL_OK;}

gh_actor_model_status gh_actor_model_node_mask_flags(gh_actor_model*s,unsigned i,uint16_t offset,uint32_t and_mask,uint32_t or_mask){if(!s||!s->bound)return GH_ACTOR_MODEL_ARGUMENT;if(offset!=0x380&&offset!=0x410)return GH_ACTOR_MODEL_ARGUMENT;if(!s->ready||!s->nodes)return GH_ACTOR_MODEL_BUSY;if(i>=s->nodes->complete)return GH_ACTOR_MODEL_BOUNDS;uint8_t*p=s->nodes->entries[i].bytes;put(p,offset,(w(p+offset)&and_mask)|or_mask);return GH_ACTOR_MODEL_OK;}
gh_actor_model_status gh_actor_model_node_or_flags(gh_actor_model*s,unsigned i,uint16_t offset,uint32_t value){return gh_actor_model_node_mask_flags(s,i,offset,UINT32_MAX,value);}

gh_actor_model_status gh_actor_model_node_set_rgb(gh_actor_model *s,unsigned i,const uint32_t rgb_bits[3]) {
 if(!s||!rgb_bits||!s->bound||s->native_identity!=s)return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->ready||!s->nodes)return GH_ACTOR_MODEL_BUSY;
 if(i>=s->nodes->complete||!s->nodes->entries[i].bytes)return GH_ACTOR_MODEL_BOUNDS;
 memcpy(s->nodes->entries[i].bytes+0x3a0,rgb_bits,12);
 return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_actor_model_set_all_node_tints(gh_actor_model *s, const uint32_t rgba_bits[4]) {
 if(!s||!rgba_bits||s->native_identity!=s)return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->ready||!s->nodes||s->nodes->complete!=s->root.bytes[0x2b1])return GH_ACTOR_MODEL_BUSY;
 for(size_t i=0;i<s->nodes->complete;i++)if(!s->nodes->entries[i].bytes)return GH_ACTOR_MODEL_BOUNDS;
 for(size_t i=0;i<s->nodes->complete;i++)memcpy(s->nodes->entries[i].bytes+0x3a0,rgba_bits,16);
 return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_actor_model_object_span(gh_actor_model*s,size_t offset,size_t bytes,uint8_t**out){
 if(!s||!out||!s->bound||s->native_identity!=s)return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->ready||!s->nodes||!s->nodes->object_ready)return GH_ACTOR_MODEL_BUSY;
 struct gh_actor_model_nodes*n=s->nodes;
 if(!s->packet_heap||!n->object_allocation.pointer||n->object_allocation.owner!=s->packet_heap||n->object.bytes!=n->object_bytes)return GH_ACTOR_MODEL_BOUNDS;
 if(offset>n->object_bytes||bytes>n->object_bytes-offset)return GH_ACTOR_MODEL_BOUNDS;
 *out=(uint8_t*)n->object_allocation.pointer+offset;return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_actor_model_node_program_get(const gh_actor_model*s,unsigned index,unsigned parity,uint32_t*out){
 if(!s||!out||s->native_identity!=s||parity>1)return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->ready||!s->nodes||index>=s->nodes->complete)return GH_ACTOR_MODEL_BOUNDS;
 *out=s->nodes->entries[index].program[parity];return GH_ACTOR_MODEL_OK;
}
gh_actor_model_status gh_actor_model_node_program_set(gh_actor_model*s,unsigned index,unsigned parity,uint32_t selector){
 if(!s||s->native_identity!=s||parity>1)return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->ready||!s->nodes||index>=s->nodes->complete)return GH_ACTOR_MODEL_BOUNDS;
 unsigned program=selector&255u;
 if((selector&~UINT32_C(0x800000ff))||(program!=2&&program!=20&&program!=30&&program!=32))return GH_ACTOR_MODEL_UNSUPPORTED;
 s->nodes->entries[index].program[parity]=selector;return GH_ACTOR_MODEL_OK;
}
gh_actor_model_status gh_actor_model_object_program_reset(gh_actor_model*s,unsigned parity){
 if(!s||s->native_identity!=s||parity>1)return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->ready||!s->nodes||!s->nodes->object_ready)return GH_ACTOR_MODEL_BUSY;
 s->nodes->object.object_program[parity]=UINT32_C(0x80000000);return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_actor_model_aux_bind_constructor_empty_001495a0(gh_actor_model*s){
 if(!s||!s->bound||s->native_identity!=s||!s->root.bytes||s->root.size<0x29c)return GH_ACTOR_MODEL_ARGUMENT;
 if(!s->ready||!s->nodes||!s->nodes->object_ready)return GH_ACTOR_MODEL_BUSY;
 struct gh_actor_model_nodes*n=s->nodes;if(!s->packet_heap||!n->object_allocation.pointer||n->object_allocation.owner!=s->packet_heap)return GH_ACTOR_MODEL_ARGUMENT;
 gh_actor_object_packets*p=&n->object;
 if(p->auxiliary_constructor_bound&&(p->auxiliary_owner!=s||p->auxiliary_absent_mask!=15))return GH_ACTOR_MODEL_BUSY;
 if(!p->auxiliary_constructor_bound&&(p->auxiliary_owner||p->auxiliary_absent_mask))return GH_ACTOR_MODEL_BUSY;
 for(unsigned i=0;i<4;i++)if(w(s->root.bytes+0x28c+i*4)){if(p->auxiliary_constructor_bound)p->auxiliary_absent_mask=0;return GH_ACTOR_MODEL_UNSUPPORTED;}
 p->auxiliary_owner=s;p->auxiliary_absent_mask=15;p->auxiliary_constructor_bound=1;return GH_ACTOR_MODEL_OK;
}


static gh_actor_model_status retirement_error(uint32_t *frontier,uint32_t entry)
{
 if(frontier)*frontier=entry;
 return GH_ACTOR_MODEL_BUSY;
}

/* Factory, Move and retirement use the same fragment class table.
 * The base destructor has already replaced the live vtable at +214. */
static int fragment_root(const gh_title_player_view *root)
{
 if(!root->bytes||root->size<0x300)return 0;
 const gh_om_fragment_profile *p=gh_om_fragment_profile_for(w(root->bytes+0x2fc)>>16);
 return p&&root->size>=p->bytes&&p->vtable==root->original_vtable214;
}

gh_actor_model_status gh_actor_model_retire_001496c0(gh_actor_model *model,
 gh_actor_model_retirement *state,uint32_t *frontier)
{
 if(frontier)*frontier=0;
 if(!model||!state||(state->owner&&state->owner!=model))return GH_ACTOR_MODEL_ARGUMENT;
 if(state->stage==4)return GH_ACTOR_MODEL_OK;
 if (model->native_identity != model || !model->root.bytes ||
     (model->root.original_vtable214 != 0x41d220 && model->root.original_vtable214 != 0x41b6a0 &&
      model->root.original_vtable214 != 0x422f90 && model->root.original_vtable214 != 0x423230 &&
      model->root.original_vtable214 != 0x423338 && model->root.original_vtable214 != 0x423400 &&
      model->root.original_vtable214 != 0x423608 && model->root.original_vtable214 != 0x420fe0 &&
      model->root.original_vtable214 != 0x421848 && model->root.original_vtable214 != 0x421938 &&
      model->root.original_vtable214 != 0x422858 && model->root.original_vtable214 != 0x421d68 &&
      model->root.original_vtable214 != 0x421a08 && model->root.original_vtable214 != 0x422a80 &&
      model->root.original_vtable214 != 0x4210d0 && model->root.original_vtable214 != 0x4211d8 &&
      model->root.original_vtable214 != 0x4212e8 && model->root.original_vtable214 != 0x4205e0 &&
      model->root.original_vtable214 != 0x4206b0 && model->root.original_vtable214 != 0x420780 &&
      model->root.original_vtable214 != 0x420850 && model->root.original_vtable214 != 0x4238d8 &&
      model->root.original_vtable214 != 0x423c70 && model->root.original_vtable214 != 0x423d40 &&
      model->root.original_vtable214 != 0x423e48 && model->root.original_vtable214 != 0x423f58 &&
      /* OL16 reaches the same base destructor on room unload and mast removal. */
      !(model->root.original_vtable214 == 0x421590u && model->root.size == 0x610u && model->work &&
        model->work->room == 0x301 && model->root.bytes[0x2f4] <= 2 &&
        (w(model->root.bytes + 0x2fc) >> 16) == 0x416u &&
        w(model->root.bytes + 0x214) == (state->stage ? 0x41ea90u : 0x41eaf0u)) &&
      /* OM3B2 uses the same model retirement after its class destructor.
      * Verify the factory allocation and kind, as the live vtable has changed. */
      !gh_om3b3_registered_owner(model, NULL) && !gh_om3b3_retirement_owner(model) &&
      !(model->root.original_vtable214 == 0x428650u && model->root.size == 0x770u &&
        (w(model->root.bytes + 0x2fc) >> 16) == 0x3b2u) &&
      model->root.original_vtable214 != 0x424128 && model->root.original_vtable214 != 0x4241f0 &&
      !fragment_root(&model->root) && model->root.original_vtable214 != 0x425c78 &&
      model->root.original_vtable214 != 0x425d48 && model->root.original_vtable214 != 0x424b68 &&
      model->root.original_vtable214 != 0x424c30 && model->root.original_vtable214 != 0x424e18 &&
      model->root.original_vtable214 != 0x424f28 && model->root.original_vtable214 != 0x425000 &&
      model->root.original_vtable214 != 0x4250f0 && model->root.original_vtable214 != 0x4251c0 &&
      model->root.original_vtable214 != 0x4479c8 && model->root.original_vtable214 != 0x448ca0 &&
      !(model->root.original_vtable214 == 0x448e20 && model->root.size == 0x1600 &&
        /* The EMS destructor has already stepped through cEm00 and
         * cGameObj before 1496C0. Keep the original typed identity. */
        (w(model->root.bytes + 0x214) == 0x448e20 ||
         (w(model->root.bytes + 0x214) == 0x41eaf0 && model->work && model->work->room <= 1 &&
          model->root.original_kind4ac == 0x448db0)) &&
        w(model->root.bytes + 0x4ac) == 0x448db0 && (w(model->root.bytes + 0x2fc) >> 16) == 0x2a5) &&
      !gh_enemy3031_model_retained(model) && model->root.original_vtable214 != 0x44a528 &&
      model->root.original_vtable214 != 0x4267f8 && model->root.original_vtable214 != 0x426e78 &&
      model->root.original_vtable214 != 0x4275c8 && model->root.original_vtable214 != 0x427690 &&
      model->root.original_vtable214 != 0x428090 && model->root.original_vtable214 != 0x428588 &&
      model->root.original_vtable214 != 0x428160 && model->root.original_vtable214 != 0x428228 &&
      model->root.original_vtable214 != 0x420ef0 && model->root.original_vtable214 != 0x420920 &&
      model->root.original_vtable214 != 0x420d68 && model->root.original_vtable214 != 0x421c80 &&
      model->root.original_vtable214 != 0x422308 && model->root.original_vtable214 != 0x422498 &&
      model->root.original_vtable214 != 0x422770 && model->root.original_vtable214 != 0x4226a8 &&
      model->root.original_vtable214 != 0x422560 && model->root.original_vtable214 != 0x4220b0 &&
      model->root.original_vtable214 != 0x422178 && model->root.original_vtable214 != 0x4223d0 &&
      model->root.original_vtable214 != 0x421e38 && model->root.original_vtable214 != 0x421f20 &&
      model->root.original_vtable214 != 0x421fe8 && model->root.original_vtable214 != 0x4237e8 &&
      model->root.original_vtable214 != 0x423700 && model->root.original_vtable214 != 0x423078 &&
      model->root.original_vtable214 != 0x4239c8 && model->root.original_vtable214 != 0x423ab8 &&
      model->root.original_vtable214 != 0x4243f0 && model->root.original_vtable214 != 0x4244d8 &&
      model->root.original_vtable214 != 0x4245c0 && model->root.original_vtable214 != 0x425ac0 &&
      model->root.original_vtable214 != 0x425b90 && model->root.original_vtable214 != 0x427400 &&
      model->root.original_vtable214 != 0x427a58 && model->root.original_vtable214 != 0x428b58 &&
      model->root.original_vtable214 != 0x428c20 && model->root.original_vtable214 != 0x4282f0 &&
      model->root.original_vtable214 != 0x4290c8 && model->root.original_vtable214 != 0x4296f0 &&
      model->root.original_vtable214 != 0x429b88 && model->root.original_vtable214 != 0x420ca0 &&
      model->root.original_vtable214 != 0x421bb8 && model->root.original_vtable214 != 0x4246a8 &&
      model->root.original_vtable214 != 0x426180 && model->root.original_vtable214 != 0x426268 &&
      model->root.original_vtable214 != 0x422240 && model->root.original_vtable214 != 0x4277b8 &&
      model->root.original_vtable214 != 0x427880 && model->root.original_vtable214 != 0x427b20 &&
      model->root.original_vtable214 != 0x4272f8 && model->root.original_vtable214 != 0x4283d8 &&
      model->root.original_vtable214 != 0x427cf0 && model->root.original_vtable214 != 0x427f48 &&
      model->root.original_vtable214 != 0x427230 && model->root.original_vtable214 != 0x427e60 &&
      model->root.original_vtable214 != 0x428a20 && model->root.original_vtable214 != 0x428840 &&
      /* 183380 / 1BE8F0 / 1C8FC8 already retired the derived OM.
       * The factory identity survives the base vtable replacement. */
      !(model->work && model->root.size == 0x610 && w(model->root.bytes + 0x214) == 0x41eaf0 &&
        ((model->work->room == 0 && model->root.original_vtable214 == 0x422b48 &&
          (w(model->root.bytes + 0x2fc) >> 16) == 0x431) ||
         (model->work->room == 1 && model->root.original_vtable214 == 0x429620 &&
          (w(model->root.bytes + 0x2fc) >> 16) == 0x3ea) ||
         (model->work->room == 7 && model->root.original_vtable214 == 0x429ec8 &&
          (w(model->root.bytes + 0x2fc) >> 16) >= 0x3e4 &&
          (w(model->root.bytes + 0x2fc) >> 16) <= 0x3e8))) &&
      model->root.original_vtable214 != 0x428928 && model->root.original_vtable214 != 0x42aa98) ||
     model->external_owner || model->external_parts || model->external_borrowers || model->sound_borrowers)
   return retirement_error(frontier, 0x1496c0);
 struct gh_actor_model_nodes *nodes=model->nodes;
 if(!state->stage){
  if(!model->ready||!nodes||nodes->allocated!=nodes->complete||
     nodes->complete!=model->root.bytes[0x2b1]||
     !nodes->allocated||nodes->entries[0].handle!=model->first_node_handle||
     model->parts_allocated!=model->part_count)return retirement_error(frontier,0x1496c0);
  for(unsigned i=0;i<model->part_count;++i)
   if(!model->parts[i].bytes||w(model->parts[i].bytes+0x214)!=0x41eca0)
    return retirement_error(frontier,0x1505a8);
  state->owner=model;
  model->ready=0;
  put(model->root.bytes,0x214,0x41ea90);
  state->stage=1;
 }
 if(state->stage==1){
  if(nodes->object_allocation.pointer&&gh_heap_release(model->packet_heap,nodes->object_allocation))
   return retirement_error(frontier,0x2a9680);
  nodes->object_allocation=(gh_r207_allocation){0};
  nodes->object.ready=0;
  state->stage=2;
 }
 if(state->stage==2){
  gh_room_block_pool *pool=&model->pools->blocks[1];
  while(state->node<nodes->allocated){
   actor_node *node=&nodes->entries[state->node];
   if(!state->node_started){
    --model->root.bytes[0x2b1];
    ++pool->remaining1c;
    state->node_started=1;
   }
   if(gh_actor_packets_release(&node->packet))return retirement_error(frontier,0x1483c8);
   if(gh_room_block_put_002a9800(pool,node->handle))return retirement_error(frontier,0x2a9800);
   if(!state->node){model->first_node_handle=0;model->first_node=NULL;}
   ++state->node;
   state->node_started=0;
  }
  free(nodes->entries);
  free(nodes);
  model->nodes=NULL;
  put(model->root.bytes,0x25c,0);
  memset(model->root.bytes+0x260,0,24);
  state->stage=3;
 }
 gh_room_block_pool *pool=&model->pools->blocks[0];
 while(state->part<model->parts_allocated){
  gh_actor_part *part=&model->parts[state->part];
  if(!state->part_started){
   ++pool->remaining1c;
   /* Part VT41ECA0 +C is 150048; mode2 retains its storage until pool put. */
   put(part->bytes,0x214,0x41eca0);
   state->part_started=1;
  }
  if(gh_room_block_put_002a9800(pool,part->handle))return retirement_error(frontier,0x2a9800);
  ++state->part;
  state->part_started=0;
 }
 put(model->root.bytes,0x144,0);
 put(model->root.bytes,0x214,0x41eca0);
 *model=(gh_actor_model){0};
 state->stage=4;
 return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_actor_model_retire_pl00_001496c0(gh_actor_model *model,
 gh_actor_model_retirement *state,uint32_t *frontier)
{
 if(!model||!state||(state->stage!=4&&model->root.original_vtable214!=0x41d220))
  return GH_ACTOR_MODEL_ARGUMENT;
 return gh_actor_model_retire_001496c0(model,state,frontier);
}
