#ifndef GH_STARTUP_QA_WORLD_DRAW_TRACE_H
#define GH_STARTUP_QA_WORLD_DRAW_TRACE_H
#include "model_renderer.h"
#include <cstdint>
#include <cstdio>
#include <algorithm>
/* QA-only successful submission evidence. Bounds use referenced PACKED XY,
 * not raster coverage, depth/alpha results, GPU completion or presentation. */
struct GhQaWorldDrawTrace {
    uint64_t scene=0, ordinal=0; bool enabled=false;
    explicit GhQaWorldDrawTrace(const char *s) {
        if(!s||!*s)return;
        for(const char *p=s;*p;++p){
            if(*p<'0'||*p>'9')return;
            unsigned d=*p-'0';if(scene>(UINT64_MAX-d)/10)return;
            scene=scene*10+d;
        }
        enabled=true;
    }
    bool contains(uint64_t value)const{return enabled&&value==scene;}
    static bool bounds(const gh_static_gs_vertex *v,size_t vertices,const uint32_t *indices,
        size_t count,const gh_model_draw_state &state,int32_t out[4]) {
        if(!v||!indices||!count||state.xy_offset_x16>65535||state.xy_offset_y16>65535)return false;
        int32_t box[4]={INT32_MAX,INT32_MAX,INT32_MIN,INT32_MIN};
        for(size_t i=0;i<count;++i){
            if(indices[i]>=vertices)return false;
            const auto &p=v[indices[i]];
            int32_t x=(int32_t)((uint32_t)p.xyz_fixed4[0]&65535)-(int32_t)state.xy_offset_x16;
            int32_t y=(int32_t)((uint32_t)p.xyz_fixed4[1]&65535)-(int32_t)state.xy_offset_y16;
            box[0]=std::min(box[0],x);box[1]=std::min(box[1],y);
            box[2]=std::max(box[2],x);box[3]=std::max(box[3],y);
        }
        std::copy(box,box+4,out);return true;
    }
    void draw(FILE *stream,uint64_t tick,uint64_t actual,const char *kind,size_t traversal,
        size_t group,size_t packet,const char *identity,uint32_t handle,uint32_t program,
        uint32_t bank,uint32_t depth,size_t substream,size_t batch,uint64_t tex0,
        bool display_texel,const gh_stage_material *material,const gh_model_draw_state &state,
        const gh_static_gs_vertex *v,size_t vertices,const uint32_t *indices,size_t count) {
        if(!contains(actual))return; // no material/geometry access when disabled
        int32_t box[4];bool known=bounds(v,vertices,indices,count,state,box);
        std::fprintf(stream,"QA_WORLD_DRAW {\"tick\":%llu,\"scene\":%llu,\"ordinal\":%llu,\"kind\":\"%s\",\"world_rank\":%zu,\"group\":%zu,\"packet\":%zu,\"identity_kind\":\"%s\",\"identity\":%u,\"program\":%u,\"bank\":%u,\"depth\":%u,\"substream\":%zu,\"batch\":%zu,\"indices\":%zu,\"tex0\":\"%016llX\",\"texture_source\":\"%s\",\"frame_mask\":%u,\"test\":\"%016llX\",\"alpha\":\"%016llX\"",
            (unsigned long long)tick,(unsigned long long)actual,(unsigned long long)++ordinal,
            kind,traversal,group,packet,identity,handle,program,bank,depth,substream,batch,count,
            (unsigned long long)tex0,display_texel?"display-base0-1x1-texel":"decoded-material",
            state.frame_mask,(unsigned long long)state.test,(unsigned long long)state.alpha);
        if(!display_texel&&material)std::fprintf(stream,",\"material\":{\"cache_id\":%llu,\"source_tex0\":\"%016llX\",\"source_bytes\":%zu,\"rgba_bytes\":%zu,\"width\":%u,\"height\":%u,\"record_mode\":%u,\"cache_pool\":%u,\"psm\":%u}",
            (unsigned long long)material->cache_id,(unsigned long long)material->source_tex0,
            material->source_bytes,material->rgba_bytes,material->width,material->height,
            material->record_mode,material->cache_pool,material->psm);
        if(known)std::fprintf(stream,",\"referenced_xy_bounds_fixed4\":[%d,%d,%d,%d]",box[0],box[1],box[2],box[3]);
        std::fprintf(stream,"}\n");
    }
};
#endif
