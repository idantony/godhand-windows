#include "../../src/platform/model_renderer.h"
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#define CHECK(x) do{if(!(x)){std::fprintf(stderr,"line%d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(int argc,char**argv){
    const bool many=argc==3&&std::strcmp(argv[2],"many")==0;
    constexpr unsigned width=512,height=448;
    gh_model_renderer*r=nullptr;
    CHECK(gh_model_renderer_create(width,height,&r)==GH_MODEL_GPU_OK);
    const uint8_t texel[]={11,33,55,177};gh_stage_material m={};
    m.source=m.rgba_gs=texel;m.source_bytes=m.rgba_bytes=4;m.width=m.height=1;m.psm=19;m.draw_tcc=1;m.cache_id=1;
    uint32_t texture=0;CHECK(gh_model_renderer_upload(r,&m,&texture)==GH_MODEL_GPU_OK);
    gh_model_draw_state state={};state.primitive=0x1b;state.test=0x50000;
    state.zbuf_psm=58;state.z_write=state.colclamp=state.native_float_reference=1;
    std::vector<gh_static_gs_vertex> vertices;std::vector<uint32_t> indices;
    for(unsigned i=0;i<100;++i){
        const int x=3+(i%10)*50,y=3+(i/10)*42;
        for(unsigned j=0;j<3;++j){gh_static_gs_vertex v={};v.xyz_fixed4[0]=(x+(j==1?10:0))*16;
            v.xyz_fixed4[1]=(y+(j==2?10:0))*16;v.xyz_fixed4[2]=160;v.stq[2]=1;
            for(auto&c:v.rgba)c=128;vertices.push_back(v);}
        const uint32_t base=i*3;indices.push_back(base);indices.push_back(base+(i%2?2:1));indices.push_back(base+(i%2?1:2));
    }
    std::vector<uint8_t> batched(width*height*4),separate(batched.size());
    std::vector<uint32_t> batch_z(width*height),separate_z(batch_z.size());
    CHECK(gh_model_renderer_begin(r,0x314159,0)==GH_MODEL_GPU_OK);
    CHECK(gh_model_renderer_draw(r,&state,texture,vertices.data(),vertices.size(),indices.data(),indices.size())==GH_MODEL_GPU_OK);
    CHECK(gh_model_renderer_readback(r,batched.data(),batched.size(),batch_z.data(),batch_z.size())==GH_MODEL_GPU_OK);
    CHECK(gh_model_renderer_begin(r,0x314159,0)==GH_MODEL_GPU_OK);
    for(unsigned i=0;i<100;++i){uint32_t triangle[]={0,indices[i*3+1]-i*3,indices[i*3+2]-i*3};
        CHECK(gh_model_renderer_draw(r,&state,texture,vertices.data()+i*3,3,triangle,3)==GH_MODEL_GPU_OK);}
    CHECK(gh_model_renderer_readback(r,separate.data(),separate.size(),separate_z.data(),separate_z.size())==GH_MODEL_GPU_OK);
    CHECK(batched==separate&&batch_z==separate_z);
    for(unsigned i=0;i<100;++i){const size_t pixel=(4+(i/10)*42)*width+4+(i%10)*50;
        CHECK(std::memcmp(batched.data()+pixel*4,texel,4)==0&&batch_z[pixel]==10);}
    const auto start=std::chrono::steady_clock::now();
    for(unsigned i=0;i<200;++i){
        CHECK(gh_model_renderer_begin(r,0x314159,0)==GH_MODEL_GPU_OK);
        if(many){for(unsigned j=0;j<100;++j){uint32_t triangle[]={0,indices[j*3+1]-j*3,indices[j*3+2]-j*3};
            CHECK(gh_model_renderer_draw(r,&state,texture,vertices.data()+j*3,3,triangle,3)==GH_MODEL_GPU_OK);}}
        else CHECK(gh_model_renderer_draw(r,&state,texture,vertices.data(),vertices.size(),indices.data(),indices.size())==GH_MODEL_GPU_OK);
        CHECK(gh_model_renderer_readback(r,separate.data(),separate.size(),separate_z.data(),separate_z.size())==GH_MODEL_GPU_OK);
        CHECK(batched==separate&&batch_z==separate_z);
    }
    const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
    if(argc>=2){FILE*f=std::fopen(argv[1],"wb");CHECK(f);
        CHECK(std::fwrite(batched.data(),1,batched.size(),f)==batched.size());
        CHECK(std::fwrite(batch_z.data(),sizeof(uint32_t),batch_z.size(),f)==batch_z.size());CHECK(std::fclose(f)==0);}
    gh_model_renderer_destroy(r);
    std::printf("{\"scope\":\"offscreen exact sparse batch and isolated triangles; CPU wall draw plus readback, not GPU timestamps\",\"many_draws\":%s,\"triangles\":100,\"measured_frames\":200,\"wall_ms\":%.6f}\n",many?"true":"false",ms);
    return 0;
}
