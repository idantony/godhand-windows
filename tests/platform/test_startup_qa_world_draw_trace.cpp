#include "../../src/platform/startup_qa_world_draw_trace.h"
#include <cassert>
#include <cstring>
#include <string>
int main(){
    const char *invalid[]={nullptr,"","1:2","-1"," 1","1 ","18446744073709551616"};
    for(auto s:invalid){GhQaWorldDrawTrace t(s);assert(!t.enabled&&!t.contains(1));}
    GhQaWorldDrawTrace t("1604"),zero("0"),limit("18446744073709551615");
    assert(t.contains(1604)&&!t.contains(1603)&&!t.contains(1605));
    assert(zero.contains(0)&&limit.contains(UINT64_MAX));
    gh_static_gs_vertex v[4]={};uint32_t indices[]={0,2,1};
    v[0].xyz_fixed4[0]=28672;v[0].xyz_fixed4[1]=29184;
    v[1].xyz_fixed4[0]=28672+512*16;v[1].xyz_fixed4[1]=29184+448*16;
    v[2].xyz_fixed4[0]=28672-16;v[2].xyz_fixed4[1]=29184+8;
    v[3].xyz_fixed4[0]=65535; // unreferenced carry must not inflate bounds
    gh_model_draw_state state={};state.xy_offset_x16=28672;state.xy_offset_y16=29184;
    int32_t out[]={1,2,3,4};assert(t.bounds(v,4,indices,3,state,out));
    assert(out[0]==-16&&out[1]==0&&out[2]==8192&&out[3]==7168);
    uint32_t bad[]={4};assert(!t.bounds(v,4,bad,1,state,out)&&out[0]==-16);
    assert(!t.bounds(v,4,indices,0,state,out));
    state.xy_offset_x16=65536;assert(!t.bounds(v,4,indices,3,state,out));state.xy_offset_x16=28672;
    // PACKED XY wraps to low16; signed/large host values are not screen coords.
    v[0].xyz_fixed4[0]=0x10000+28672;assert(t.bounds(v,4,indices,3,state,out)&&out[0]==-16);
    FILE *f=std::tmpfile();assert(f);
    auto emit=[&](uint64_t scene,const gh_stage_material *m){t.draw(f,1756,scene,"actor",8,3,0,
        "model-first-node-handle",81,2,1,40,0,0,123,false,m,state,v,4,indices,3);};
    auto original=v[0];emit(1603,reinterpret_cast<const gh_stage_material *>(uintptr_t(1)));
    assert(std::ftell(f)==0&&t.ordinal==0); // disabled scene never touches invalid borrowed material
    gh_stage_material m={};m.cache_id=55;m.width=64;m.height=32;m.source_tex0=123;
    emit(1604,&m);assert(t.ordinal==1&&!std::memcmp(&original,&v[0],sizeof(original)));
    std::rewind(f);char buffer[4096]={};assert(std::fread(buffer,1,sizeof(buffer)-1,f)>0);
    std::string row(buffer);assert(row.find("\"ordinal\":1")!=std::string::npos);
    assert(row.find("\"cache_id\":55")!=std::string::npos);
    assert(row.find("[-16,0,8192,7168]")!=std::string::npos);
    assert(row.find("source_pointer")==std::string::npos);std::fclose(f);
}
