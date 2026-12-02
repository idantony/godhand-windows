/* Deterministic asset-free paired D3D11 benchmark; invoked by tools/benchmark-model-renderer.py.
 * Candidate renderer is included only in this harness to read its timestamp queries.
 * The tool verifies identical private renderer layout before exposing the baseline. */
#ifndef GH_MODEL_BENCH_CANDIDATE_SOURCE
#define GH_MODEL_BENCH_CANDIDATE_SOURCE "../../src/platform/model_renderer.cpp"
#endif
#include GH_MODEL_BENCH_CANDIDATE_SOURCE
#include <vector>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
extern "C" {
gh_model_gpu_error baseline_gh_model_renderer_create(unsigned,unsigned,gh_model_renderer**);
void baseline_gh_model_renderer_destroy(gh_model_renderer*);
gh_model_gpu_error baseline_gh_model_renderer_upload(gh_model_renderer*,const gh_stage_material*,uint32_t*);
gh_model_gpu_error baseline_gh_model_renderer_begin(gh_model_renderer*,uint32_t,uint32_t);
gh_model_gpu_error baseline_gh_model_renderer_draw(gh_model_renderer*,const gh_model_draw_state*,uint32_t,const gh_static_gs_vertex*,size_t,const uint32_t*,size_t);
gh_model_gpu_error baseline_gh_model_renderer_readback(gh_model_renderer*,uint8_t*,size_t,uint32_t*,size_t);
}
#define C(x) do{if(!(x)){std::fprintf(stderr,"failure line%d\n",__LINE__);return 1;}}while(0)
struct Api{decltype(&gh_model_renderer_create)create;decltype(&gh_model_renderer_destroy)destroy;decltype(&gh_model_renderer_upload)upload;decltype(&gh_model_renderer_begin)begin;decltype(&gh_model_renderer_draw)draw;decltype(&gh_model_renderer_readback)readback;};
int main(int argc,char**argv){
C(argc==4);const unsigned pairs=(unsigned)std::strtoul(argv[1],nullptr,10),warmup=(unsigned)std::strtoul(argv[2],nullptr,10),triangles=(unsigned)std::strtoul(argv[3],nullptr,10);C(pairs>=2&&pairs<=10000&&warmup<=1000&&triangles>=1&&triangles<=100);
Api api[2]={{baseline_gh_model_renderer_create,baseline_gh_model_renderer_destroy,baseline_gh_model_renderer_upload,baseline_gh_model_renderer_begin,baseline_gh_model_renderer_draw,baseline_gh_model_renderer_readback},{gh_model_renderer_create,gh_model_renderer_destroy,gh_model_renderer_upload,gh_model_renderer_begin,gh_model_renderer_draw,gh_model_renderer_readback}};
gh_model_renderer*r[2]={};uint32_t texture[2]={};const uint8_t texel[]={11,33,55,177};gh_stage_material m={};m.source=m.rgba_gs=texel;m.source_bytes=m.rgba_bytes=4;m.width=m.height=1;m.psm=19;m.draw_tcc=1;m.cache_id=1;
for(unsigned k=0;k<2;++k){C(!api[k].create(512,448,&r[k]));C(!api[k].upload(r[k],&m,&texture[k]));}
Owned<ID3D11Query> disjoint[2],begin[2],end[2];
for(unsigned k=0;k<2;++k){D3D11_QUERY_DESC d={D3D11_QUERY_TIMESTAMP_DISJOINT,0};C(SUCCEEDED(r[k]->device.p->CreateQuery(&d,disjoint[k].out())));d.Query=D3D11_QUERY_TIMESTAMP;C(SUCCEEDED(r[k]->device.p->CreateQuery(&d,begin[k].out())));C(SUCCEEDED(r[k]->device.p->CreateQuery(&d,end[k].out())));}
gh_model_draw_state state={};state.primitive=0x1b;state.test=0x50000;state.zbuf_psm=58;state.z_write=state.colclamp=state.native_float_reference=1;
std::vector<gh_static_gs_vertex>v;std::vector<uint32_t>indices;
for(unsigned i=0;i<triangles;++i){int x=3+(i%10)*50,y=3+(i/10)*42;for(unsigned j=0;j<3;++j){gh_static_gs_vertex p={};p.xyz_fixed4[0]=(x+(j==1?10:0))*16;p.xyz_fixed4[1]=(y+(j==2?10:0))*16;p.xyz_fixed4[2]=160;p.stq[2]=1;for(auto&c:p.rgba)c=128;v.push_back(p);}indices.push_back(i*3);indices.push_back(i*3+(i%2?2:1));indices.push_back(i*3+(i%2?1:2));}
std::vector<uint8_t>pixels[2]={std::vector<uint8_t>(512*448*4),std::vector<uint8_t>(512*448*4)};std::vector<uint32_t>z[2]={std::vector<uint32_t>(512*448),std::vector<uint32_t>(512*448)};
for(unsigned pair=0;pair<pairs+warmup;++pair){double ms[2]={},gpu[2]={};for(unsigned visit=0;visit<2;++visit){unsigned k=(pair+visit)%2;auto start=std::chrono::steady_clock::now();r[k]->context.p->Begin(disjoint[k].p);r[k]->context.p->End(begin[k].p);C(!api[k].begin(r[k],0x314159,0));C(!api[k].draw(r[k],&state,texture[k],v.data(),v.size(),indices.data(),indices.size()));r[k]->context.p->End(end[k].p);r[k]->context.p->End(disjoint[k].p);C(!api[k].readback(r[k],pixels[k].data(),pixels[k].size(),z[k].data(),z[k].size()));ms[k]=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();D3D11_QUERY_DATA_TIMESTAMP_DISJOINT d={};UINT64 a=0,b=0;C(r[k]->context.p->GetData(disjoint[k].p,&d,sizeof(d),0)==S_OK&&!d.Disjoint&&d.Frequency);C(r[k]->context.p->GetData(begin[k].p,&a,sizeof(a),0)==S_OK);C(r[k]->context.p->GetData(end[k].p,&b,sizeof(b),0)==S_OK);gpu[k]=double(b-a)*1000/d.Frequency;}C(pixels[0]==pixels[1]&&z[0]==z[1]);if(pair>=warmup)std::printf("{\"pair\":%u,\"first\":%u,\"baseline_ms\":%.9f,\"candidate_ms\":%.9f,\"baseline_gpu_interval_ms\":%.9f,\"candidate_gpu_interval_ms\":%.9f}\n",pair-warmup,pair%2,ms[0],ms[1],gpu[0],gpu[1]);}
for(unsigned k=0;k<2;++k)api[k].destroy(r[k]);return 0;
}
