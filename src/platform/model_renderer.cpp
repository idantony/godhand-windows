#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>
#include <vector>
#include <memory>
#include <new>
#include <cmath>
#include <cfloat>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include "model_renderer.h"
#include "../core/game_r007_background.h"
#include "../core/game_effects_trans.h"
#include "model_raster_bounds.h"
#include "d3d11_adapter.h"
#include "model_readback_audit.h"
#include "native_stage_timing.h"
template<class T>struct Owned{T*p=nullptr;~Owned(){if(p)p->Release();}T**out(){return &p;}Owned()=default;Owned(const Owned&)=delete;};
struct Material{uint64_t identity;unsigned width,height;bool r007_background=false;Owned<ID3D11Texture2D> image;Owned<ID3D11ShaderResourceView> view;};
struct StructuredUpload {
    Owned<ID3D11Buffer> buffer;
    Owned<ID3D11ShaderResourceView> view;
};
struct Vertex{int32_t xyzd[4];float stq[4];uint32_t rgba[4];};
static_assert(sizeof(Vertex)==48,"structured shader input");
struct Parameters{uint32_t surface[4],state[4],blend[4],texture[4],raster[4];};
static_assert(sizeof(Parameters)==80,"shader constant buffer");
/* Opt-in CPU submission breakdown with resource time nested inside draw time. */
struct ModelSubmitTiming {
    bool enabled = false;
    uint64_t frames = 0, draws = 0, resources = 0;
    double draw_ms = 0, resource_ms = 0;

    ModelSubmitTiming() {
        const char *value = std::getenv("GODHAND_TRACE_STAGE_TIMING");
        enabled = value && std::strcmp(value, "1") == 0;
    }
    ~ModelSubmitTiming() { flush(); }

    void flush() {
        if (!enabled || !frames) return;
        std::fprintf(stderr,
            "NATIVE_MODEL_SUBMIT_TIMING {\"pid\":%lu,\"frames\":%llu,\"draws\":%llu,"
            "\"structured_uploads\":%llu,\"draw_ms\":%.6f,"
            "\"structured_upload_ms\":%.6f,\"gpu_ms\":null}\n",
            (unsigned long)GetCurrentProcessId(), (unsigned long long)frames,
            (unsigned long long)draws, (unsigned long long)resources, draw_ms, resource_ms);
        frames = draws = resources = 0;
        draw_ms = resource_ms = 0;
    }

    void frame() {
        if (!enabled) return;
        if (frames == 30) flush();
        ++frames;
    }

    struct Scope {
        ModelSubmitTiming &timing;
        bool resource;
        NativeStageTiming::Clock::time_point start{};

        Scope(ModelSubmitTiming &owner, bool upload) : timing(owner), resource(upload) {
            if (timing.enabled) start = NativeStageTiming::Clock::now();
        }
        ~Scope() {
            if (!timing.enabled) return;
            const double ms = NativeStageTiming::elapsed(start);
            if (resource) {
                ++timing.resources;
                timing.resource_ms += ms;
            } else {
                ++timing.draws;
                timing.draw_ms += ms;
            }
        }
    };
};
struct gh_model_renderer{
 unsigned width,height;DWORD thread;bool begun=false;
 ModelReadbackAudit audit;ModelReadbackStaging staging;
 Owned<ID3D11Device> device;Owned<ID3D11DeviceContext> context;Owned<ID3D11ComputeShader> shader;
 Owned<ID3D11Buffer> parameters;Owned<ID3D11Texture2D> color,depth,color_readback,depth_readback;
 Owned<ID3D11UnorderedAccessView> color_target,depth_target;
 std::vector<std::unique_ptr<Material>> materials;
 std::unique_ptr<Material> scene_capture,display_warp;
 std::vector<uint8_t> scene_capture_pixels;
 Material display_texel={};
 uint32_t display_texel_rgba=0;
 // Keep 64 ordered draw slots within 5.34MiB of GPU payload. Adjacent
 // dispatches use separate DEFAULT buffers to reduce update contention.
 StructuredUpload vertex_upload[64], index_upload[64];
 unsigned upload_cursor = 0;
 ModelSubmitTiming submit_timing;
};
#define GPU(call) do{HRESULT model_gpu_hr=(call);if(FAILED(model_gpu_hr)){std::fprintf(stderr,"model GPU failure %d %08lx\n",__LINE__,(unsigned long)model_gpu_hr);return GH_MODEL_GPU_FAILURE;}}while(0)
/* Authored bounded reference raster, independently tested against CPU math.
 * Integer packed format/GS register facts are documented in private evidence.
 * No PCSX2 renderer source or shader is included or linked. */
static const char *shader=R"(
struct Vertex{int4 xyzd;float4 stq;uint4 rgba;};
Texture2D<uint4> image:register(t0);StructuredBuffer<Vertex> vertices:register(t1);StructuredBuffer<uint> indices:register(t2);
RWTexture2D<uint4> colorTarget:register(u0);RWTexture2D<uint> depthTarget:register(u1);
cbuffer Parameters:register(b0){uint4 surface;uint4 state;uint4 blend;uint4 dimensions;uint4 rasterBounds;};
// PackedXY-offset is at most16 bits in magnitude; pixel differences are
// below73728 on this512x448 surface. The16-bit partial products therefore
// have no unsigned intermediate overflow. Keep exact signed64 coverage using
// two32-bit words, without requiring shader-model6/int64 or doubles.
uint2 wide_negate(uint2 v){uint low=0u-v.x;return uint2(low,~v.y+(low==0?1u:0u));}
uint2 wide_product(int a,int b){
 uint ua=uint(abs(a)),ub=uint(abs(b));uint low=(ua&65535u)*(ub&65535u);
 uint middle=(ua>>16)*(ub&65535u)+(ub>>16)*(ua&65535u),extra=middle<<16;
 uint result=low+extra,high=(ua>>16)*(ub>>16)+(middle>>16)+(result<low?1u:0u);
 uint2 value=uint2(result,high);return (a<0)!=(b<0)?wide_negate(value):value;
}
uint2 edge(int2 a,int2 b,int2 p){int2 d=b-a,v=p-a;uint2 x=wide_product(d.x,v.y),y=wide_product(d.y,v.x);return uint2(x.x-y.x,x.y-y.y-(x.x<y.x?1u:0u));}
bool wide_zero(uint2 v){return v.x==0&&v.y==0;}
bool wide_negative(uint2 v){return (v.y&0x80000000u)!=0;}
bool inclusive(int2 a,int2 b){int2 d=b-a;return d.y<0||(d.y==0&&d.x>0);}
float interpolate(float a,float b,float c,float3 w){precise float x=(b-a)*w.y;precise float y=(c-a)*w.z;precise float v=a+x;v=v+y;return v;}
int4 texel(int x,int y){return int4(image.Load(int3(x&int(dimensions.x-1),y&int(dimensions.y-1),0)));}
int4 linear16(int4 a,int4 b,int f){return a+(((b-a)*f)>>4);}
float project_texel(float coordinate,float q,uint size){
 // GS User's Manual 3.4.4: clamp projected texel coordinates before wrap.
 if(coordinate==0.0&&q==0.0)return 0.0;
 precise float texel_coordinate=(coordinate/q)*float(size);
 return clamp(texel_coordinate,-2047.0,2047.0);
}
int4 filtered_texel(float u_texel,float v_texel){
 int u=int(u_texel*65536.0),v=int(v_texel*65536.0);
 if(dimensions.z==0)return texel(u>>16,v>>16);
 u-=32768;v-=32768;int x=u>>16,y=v>>16,fu=(u>>12)&15,fv=(v>>12)&15;
 return linear16(linear16(texel(x,y),texel(x+1,y),fu),linear16(texel(x,y+1),texel(x+1,y+1),fu),fv);
}
bool alpha_pass(uint a){uint test=state.x;if((test&1)==0)return true;uint ref=(test>>4)&255,mode=(test>>1)&7;
 if(mode==0)return false;if(mode==1)return true;if(mode==2)return a<ref;if(mode==3)return a<=ref;
 if(mode==4)return a==ref;if(mode==5)return a>=ref;if(mode==6)return a>ref;return a!=ref;
}
int3 select_color(uint selector,int3 source,int3 destination){return selector==0?source:(selector==1?destination:int3(0,0,0));}
[numthreads(8,8,1)]void main(uint3 tid:SV_DispatchThreadID){
 if(tid.x>=rasterBounds.z||tid.y>=rasterBounds.w)return;
 uint2 p=tid.xy+rasterBounds.xy;if(p.x>=surface.x||p.y>=surface.y)return;int2 pixelPosition=int2(p)*16;
 bool framebufferMasked=(state.w&0x04000000u)!=0;
 uint4 destination=colorTarget[p];uint oldZ=depthTarget[p];
 [loop]for(uint i=0;i<surface.z;i+=3){
  // Bounds are exact integer minima/maxima of the same normalized vertices.
  // Do not fetch full vertex payloads or evaluate wide edges outside the box.
  if(surface.z>3){uint box=surface.z+(i/3)*4;
   int4 bounds=asint(uint4(indices[box],indices[box+1],indices[box+2],indices[box+3]));
   if(any(pixelPosition<bounds.xy)||any(pixelPosition>bounds.zw))continue;
  }
  Vertex a=vertices[indices[i]],b=vertices[indices[i+1]],c=vertices[indices[i+2]];
  uint4 flatColor=c.rgba; // GS IIP0: preserve the last submitted vertex before winding normalization.
  uint2 area=edge(a.xyzd.xy,b.xyzd.xy,c.xyzd.xy);if(wide_zero(area))continue;
  if(wide_negative(area)){Vertex tmp=b;b=c;c=tmp;area=wide_negate(area);}
  uint2 e0=edge(b.xyzd.xy,c.xyzd.xy,pixelPosition),e1=edge(c.xyzd.xy,a.xyzd.xy,pixelPosition),e2=edge(a.xyzd.xy,b.xyzd.xy,pixelPosition);
  if(wide_negative(e0)||wide_negative(e1)||wide_negative(e2)||(wide_zero(e0)&&!inclusive(b.xyzd.xy,c.xyzd.xy))||(wide_zero(e1)&&!inclusive(c.xyzd.xy,a.xyzd.xy))||(wide_zero(e2)&&!inclusive(a.xyzd.xy,b.xyzd.xy)))continue;
  // A triangle in a65535x65535 box has area below2^32. For an inside
  // sample each edge is in[0,area], so its high word is also zero. Convert
  // the exact unsigned low words once, preserving the existing float profile.
  precise float3 w=float3(e0.x,e1.x,e2.x)/float(area.x);
  // PSMZ16S limits the interpolated source Z before comparison and writeback.
  uint3 depths=asuint(int3(a.xyzd.z,b.xyzd.z,c.xyzd.z));
  // Full XYZ2 can include UINT_MAX. A large first corner would cancel
  // the opposite edge in the difference form used for ordinary XYZF2.
  precise float sourceZ;
  if(any(depths>0xffffffu))sourceZ=dot(float3(depths),w);
  else sourceZ=interpolate(float(depths.x),float(depths.y),float(depths.z),w);
  uint z=uint(clamp(sourceZ,0.0,65535.0));
  uint zmode=(state.x>>17)&3;
  if((state.x&65536)!=0&&(zmode==0||(zmode==2&&z<oldZ)||(zmode==3&&z<=oldZ)))continue;
  if((state.x&16384)!=0&&((destination.a>>7)&1)!=((state.x>>15)&1))continue;
  precise float q=interpolate(a.stq.z,b.stq.z,c.stq.z,w);
  precise float s=interpolate(a.stq.x,b.stq.x,c.stq.x,w);
  precise float t=interpolate(a.stq.y,b.stq.y,c.stq.y,w);
 int4 tex=filtered_texel(project_texel(s,q,dimensions.x),project_texel(t,q,dimensions.y)),tint=int4(flatColor);
 if((surface.w&8)!=0){
  [unroll]for(uint channel=0;channel<4;channel++)tint[channel]=int(interpolate(float(a.rgba[channel]),float(b.rgba[channel]),float(c.rgba[channel]),w));
 }
  int4 source;
  if(((state.w>>16)&3)==3){source.rgb=min(int3(255,255,255),((tex.rgb*tint.rgb)>>7)+tint.a);source.a=tex.a;}
  else source=min(int4(255,255,255,255),(tex*tint)>>7);
  if((state.w&0x02000000u)!=0)source.a=tint.a;
  bool alpha_ok=alpha_pass(uint(source.a));uint afail=(state.x>>12)&3;
  if(!alpha_ok&&afail==0)continue;bool writeColor=alpha_ok||afail!=2,writeZ=(alpha_ok||afail==2)&&state.y!=0;
  if(writeColor&&!framebufferMasked){
   if((surface.w&32)!=0){int fog=clamp(int(interpolate(float(a.xyzd.w),float(b.xyzd.w),float(c.xyzd.w),w)),0,255);
    int3 fc=int3(state.z&255,(state.z>>8)&255,(state.z>>16)&255);
    source.rgb=(fc*(256-fog)+source.rgb*fog)>>8;}
   int3 rgb=source.rgb;
   if((surface.w&64)!=0&&((state.w&1)==0||(source.a&128)!=0)){
    int3 ca=select_color(blend.x,source.rgb,int3(destination.rgb)),cb=select_color(blend.y,source.rgb,int3(destination.rgb));
    int factor=blend.z==0?source.a:(blend.z==1?int(destination.a):int(dimensions.w));
    rgb=(((ca-cb)*factor)>>7)+select_color(blend.w,source.rgb,int3(destination.rgb));}
   destination.rgb=uint3(clamp(rgb,0,255));
   if((state.w&0x01000000u)==0&&(alpha_ok||afail!=3))destination.a=uint(source.a)|((state.w>>1)&128);
  }
  if(writeZ)oldZ=z;
 }
 if(!framebufferMasked)colorTarget[p]=destination;
 depthTarget[p]=oldZ;
})";
extern "C" void gh_model_renderer_destroy(gh_model_renderer*r){delete r;}
extern "C" gh_model_gpu_error gh_model_renderer_create(unsigned width,unsigned height,gh_model_renderer**out){
 if(!out)return GH_MODEL_GPU_ARGUMENT;*out=nullptr;if(width!=512||height!=448)return GH_MODEL_GPU_UNSUPPORTED;
 auto r=std::unique_ptr<gh_model_renderer>(new(std::nothrow)gh_model_renderer);if(!r)return GH_MODEL_GPU_MEMORY;
 r->width=width;r->height=height;r->thread=GetCurrentThreadId();Owned<IDXGIFactory1> factory;GPU(CreateDXGIFactory1(__uuidof(IDXGIFactory1),(void**)factory.out()));
 Owned<IDXGIAdapter1> adapter;GPU(gh_d3d11_hardware_adapter(factory.p,adapter.out()));
 GPU(D3D11CreateDevice(adapter.p,D3D_DRIVER_TYPE_UNKNOWN,nullptr,0,nullptr,0,D3D11_SDK_VERSION,r->device.out(),nullptr,r->context.out()));
 Owned<ID3DBlob> code,errors;HRESULT compiled=D3DCompile(shader,std::strlen(shader),nullptr,nullptr,nullptr,"main","cs_5_0",D3DCOMPILE_ENABLE_STRICTNESS|D3DCOMPILE_IEEE_STRICTNESS,0,code.out(),errors.out());
 if(FAILED(compiled)){if(errors.p)std::fprintf(stderr,"%s",(const char*)errors.p->GetBufferPointer());return GH_MODEL_GPU_FAILURE;}
 GPU(r->device.p->CreateComputeShader(code.p->GetBufferPointer(),code.p->GetBufferSize(),nullptr,r->shader.out()));
 D3D11_BUFFER_DESC bd={};bd.ByteWidth=sizeof(Parameters);bd.Usage=D3D11_USAGE_DEFAULT;bd.BindFlags=D3D11_BIND_CONSTANT_BUFFER;GPU(r->device.p->CreateBuffer(&bd,nullptr,r->parameters.out()));
 D3D11_TEXTURE2D_DESC td={};td.Width=width;td.Height=height;td.MipLevels=1;td.ArraySize=1;td.SampleDesc.Count=1;td.Usage=D3D11_USAGE_DEFAULT;td.BindFlags=D3D11_BIND_UNORDERED_ACCESS;
 td.Format=DXGI_FORMAT_R8G8B8A8_UINT;GPU(r->device.p->CreateTexture2D(&td,nullptr,r->color.out()));GPU(r->device.p->CreateUnorderedAccessView(r->color.p,nullptr,r->color_target.out()));
 td.Format=DXGI_FORMAT_R32_UINT;GPU(r->device.p->CreateTexture2D(&td,nullptr,r->depth.out()));GPU(r->device.p->CreateUnorderedAccessView(r->depth.p,nullptr,r->depth_target.out()));
 td.Usage=D3D11_USAGE_STAGING;td.BindFlags=0;td.CPUAccessFlags=D3D11_CPU_ACCESS_READ;GPU(r->device.p->CreateTexture2D(&td,nullptr,r->depth_readback.out()));
 td.Format=DXGI_FORMAT_R8G8B8A8_UINT;GPU(r->device.p->CreateTexture2D(&td,nullptr,r->color_readback.out()));*out=r.release();return GH_MODEL_GPU_OK;
}
extern "C" void gh_model_renderer_reset_resources(gh_model_renderer*r){if(r&&r->thread==GetCurrentThreadId())r->materials.clear();}
static gh_model_gpu_error upload_material(gh_model_renderer*r,const gh_stage_material*m,uint32_t*out,bool r007_background){
 if(!r||!m||!out||r->thread!=GetCurrentThreadId()||!m->source||!m->rgba_gs||!m->cache_id)return GH_MODEL_GPU_ARGUMENT;
 // TEX0 TW/TH describe the texture, independently of the 512x448 target.
 constexpr unsigned gs_texture_limit=1024;
 unsigned w=m->width,h=m->height;
 if(!w||!h||w>gs_texture_limit||h>gs_texture_limit||(w&(w-1))||(h&(h-1))||
    m->rgba_bytes!=(size_t)w*h*4||m->draw_tcc!=(r007_background?0:1)||(m->draw_tfx!=0&&m->draw_tfx!=3)||
    (m->psm!=19&&m->psm!=20))return GH_MODEL_GPU_UNSUPPORTED;
 for (size_t i = 0; i < r->materials.size(); i++)
   if (r->materials[i]->identity == m->cache_id) {
     if (r->materials[i]->r007_background != r007_background)
       return GH_MODEL_GPU_UNSUPPORTED;
     *out = (uint32_t)i + 1;
     return GH_MODEL_GPU_OK;
   }
 if(r->materials.size()>=UINT32_MAX)return GH_MODEL_GPU_MEMORY;
 auto material = std::unique_ptr<Material>(new(std::nothrow) Material);
 if (!material)
   return GH_MODEL_GPU_MEMORY;
 material->identity = m->cache_id;
 material->width = w;
 material->height = h;
 material->r007_background = r007_background;
 D3D11_TEXTURE2D_DESC td={};td.Width=w;td.Height=h;td.MipLevels=1;td.ArraySize=1;td.SampleDesc.Count=1;td.Format=DXGI_FORMAT_R8G8B8A8_UINT;td.Usage=D3D11_USAGE_IMMUTABLE;td.BindFlags=D3D11_BIND_SHADER_RESOURCE;
 D3D11_SUBRESOURCE_DATA initial={m->rgba_gs,w*4,0};GPU(r->device.p->CreateTexture2D(&td,&initial,material->image.out()));GPU(r->device.p->CreateShaderResourceView(material->image.p,nullptr,material->view.out()));
 try{r->materials.push_back(std::move(material));}catch(const std::bad_alloc&){return GH_MODEL_GPU_MEMORY;}*out=(uint32_t)r->materials.size();return GH_MODEL_GPU_OK;
}
extern "C" gh_model_gpu_error gh_model_renderer_upload(gh_model_renderer *r, const gh_stage_material *m,
                                                       uint32_t *out)
{
  return upload_material(r, m, out, false);
}
extern "C" gh_model_gpu_error
gh_model_renderer_upload_r007_background(gh_model_renderer *r, const gh_stage_material *m, uint32_t *out)
{
  if (!r || !m || !out || r->thread != GetCurrentThreadId())
    return GH_MODEL_GPU_ARGUMENT;
  if (!gh_r007_background_material(m))
    return GH_MODEL_GPU_UNSUPPORTED;
  // The stage cache owns immutable pixels. Verify the original IDD member on
  // its first upload only; subsequent calls use the same nonrecycled cache ID.
  bool cached = false;
  for (const auto &entry : r->materials)
    if (entry->identity == m->cache_id) {
      if (!entry->r007_background)
        return GH_MODEL_GPU_UNSUPPORTED;
      cached = true;
      break;
    }
  if (!cached) {
    uint64_t hash = UINT64_C(14695981039346656037);
    for (size_t i = 0; i < m->source_bytes; i++)
      hash = (hash ^ m->source[i]) * UINT64_C(1099511628211);
    if (hash != UINT64_C(0xceb92532958ed69d) && hash != UINT64_C(0xfa92a5348a346bce) &&
        hash != UINT64_C(0x0b22467c0258a869))
      return GH_MODEL_GPU_UNSUPPORTED;
  }
  return upload_material(r, m, out, true);
}
extern "C" gh_model_gpu_error gh_model_renderer_begin(gh_model_renderer*r,uint32_t rgb,uint32_t z){
 if(!r||r->thread!=GetCurrentThreadId())return GH_MODEL_GPU_ARGUMENT;if(z>65535)return GH_MODEL_GPU_UNSUPPORTED;
 r->submit_timing.frame();
 UINT color[4]={rgb&255,(rgb>>8)&255,(rgb>>16)&255,0},depth[4]={z,0,0,0};
 r->context.p->ClearUnorderedAccessViewUint(r->color_target.p,color);r->context.p->ClearUnorderedAccessViewUint(r->depth_target.p,depth);r->begun=true;r->audit.write(true,true);return GH_MODEL_GPU_OK;
}
static gh_model_gpu_error structured(gh_model_renderer *r, const void *data,
    UINT stride, UINT count, UINT capacity, StructuredUpload &upload) {
    ModelSubmitTiming::Scope timing(r->submit_timing, true);
    if (!count || count > capacity) return GH_MODEL_GPU_ARGUMENT;

    // Immediate-context updates preserve earlier dispatch inputs. Fixed
    // capacities match draw_material's validated maxima, and each draw
    // overwrites its complete reachable payload before dispatch.
    // The shader's explicit limits bound indices to [0,n), triangle boxes
    // to [n,n+(n/3)*4), and vertices to [0,count). The complete original index
    // list is validated < count before this call. These bounds also cover
    // the smaller payloads inside each capacity-sized SRV.
    if (!upload.buffer.p) {
        D3D11_BUFFER_DESC descriptor = {};
        descriptor.ByteWidth = stride * capacity;
        descriptor.Usage = D3D11_USAGE_DEFAULT;
        descriptor.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        descriptor.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
        descriptor.StructureByteStride = stride;
        GPU(r->device.p->CreateBuffer(&descriptor, nullptr, upload.buffer.out()));
    }
    if (!upload.view.p) {
        D3D11_SHADER_RESOURCE_VIEW_DESC descriptor = {};
        descriptor.Format = DXGI_FORMAT_UNKNOWN;
        descriptor.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
        descriptor.Buffer.NumElements = capacity;
        GPU(r->device.p->CreateShaderResourceView(upload.buffer.p, &descriptor, upload.view.out()));
    }
    D3D11_BOX region = {0, 0, 0, stride * count, 1, 1};
    r->context.p->UpdateSubresource(upload.buffer.p, 0, &region, data, 0, 0);
    return GH_MODEL_GPU_OK;
}
static gh_model_gpu_error draw_material(gh_model_renderer*r,const gh_model_draw_state*s,const Material&m,
 const gh_static_gs_vertex*input,size_t count,const uint32_t*indices,size_t n,bool scene_warp,bool tcc0=false,
 bool trail_packet=false,const uint32_t *xyz2_z=nullptr){
 ModelSubmitTiming::Scope timing(r->submit_timing,false);
 if(!s||!input||!indices||!r->begun||r->thread!=GetCurrentThreadId()||count>1024||n>4096||!count||n%3)return GH_MODEL_GPU_ARGUMENT;
 const bool flat_strip = s->primitive == 0x54;
 const bool gouraud_strip = s->primitive == 0x5c;
 const bool esp25_grid = trail_packet && s->primitive==0x5b && count==n && count<=48 && count%6==0;
 unsigned prim=s->primitive&7;if((prim!=3&&prim!=4&&prim!=5)||(!(s->primitive&8)&&!flat_strip)||!(s->primitive&16)||(s->primitive&~0x7fu)||!s->native_float_reference||s->frame_psm||s->zbuf_psm!=58||s->dthe||s->colclamp!=1||s->clamp||s->fba>1||s->pabe>1||s->z_write>1||s->xy_offset_x16>65535||s->xy_offset_y16>65535||(s->texture_function!=0&&s->texture_function!=3))return GH_MODEL_GPU_UNSUPPORTED;
 if(s->frame_mask && s->frame_mask != UINT32_MAX &&
    ((!flat_strip&&!gouraud_strip&&!scene_warp&&!esp25_grid) || s->frame_mask != 0xff000000u))return GH_MODEL_GPU_UNSUPPORTED;
 if(trail_packet){
  if((!flat_strip&&!gouraud_strip&&!esp25_grid)||count!=n||count>GH_EFFECT_TRANS_TRAIL_VERTEX_CAPACITY)return GH_MODEL_GPU_UNSUPPORTED;
  for(size_t i=0;i<n;++i){
   if(indices[i]!=i)return GH_MODEL_GPU_ARGUMENT;
   const auto &color=input[i-i%3].rgba;
   if(flat_strip&&!std::equal(color,color+4,input[i].rgba))return GH_MODEL_GPU_UNSUPPORTED;
  }
 }else if (flat_strip || (gouraud_strip&&!scene_warp&&s->frame_mask == 0xff000000u)) {
   // XYZ3 can leave a single triangle in an ESP08 strip cell. The
   // producer packs it in strip order, keeping the provoking vertex last.
   const bool triangle = count == 3 && n == 3;
   const bool quad = count == 4 && n == 6 && indices[5] == 3 &&
                     ((indices[3] == 2 && indices[4] == 1) || (indices[3] == 1 && indices[4] == 2));
   if ((!triangle && !quad) || indices[0] != 0 || indices[1] != 1 || indices[2] != 2) {
     return GH_MODEL_GPU_UNSUPPORTED;
   }
 }
 unsigned mag=(unsigned)((s->tex1>>5)&1),min=(unsigned)((s->tex1>>6)&7);
 bool same_filter=mag?(min==1||min==4||min==5):(min==0||min==2||min==3);
 /* MXL0 clamps all mip choices to level0. Only equal base min/mag filters
  * are supported, so no missing LOD-dependent filter switch is concealed. */
 if(((s->tex1>>2)&7)!=0||!same_filter||(s->test&~UINT64_C(0x7ffff))||((s->alpha>>0)&3)>2||((s->alpha>>2)&3)>2||((s->alpha>>4)&3)>2||((s->alpha>>6)&3)>2)return GH_MODEL_GPU_UNSUPPORTED;
 std::vector<uint8_t> referenced;try{referenced.resize(count,0);}catch(const std::bad_alloc&){return GH_MODEL_GPU_MEMORY;}
 for(size_t i=0;i<n;i++){if(indices[i]>=count)return GH_MODEL_GPU_ARGUMENT;referenced[indices[i]]=1;}if(!n)return GH_MODEL_GPU_OK;
 // ESP03 uses Q=1 and the sprite scratch factors at 61B7A8 for S/T.
 // Keep the complete triangle affine. project_texel clamps after interpolation,
 // before wrapping. Bound the difference form and a 1024-texel scale.
 bool affine_list=s->primitive==0x5b;
 for(size_t i=0;affine_list&&i<count;i++)
  if(referenced[i]&&input[i].stq[2]!=1.0f)affine_list=false;
 const double st_limit=affine_list?FLT_MAX/8192.0:16.0;
 std::vector<Vertex> vertices;try{vertices.resize(count);}catch(const std::bad_alloc&){return GH_MODEL_GPU_MEMORY;}
 int32_t min_x=INT32_MAX,min_y=INT32_MAX,max_x=INT32_MIN,max_y=INT32_MIN;
 for(size_t i=0;i<count;i++){const auto&v=input[i];auto&out=vertices[i];
  // ADC/CLIP can leave unused carry vertices in a real batch. Their Q/XYZ
  // values do not enter any raster primitive, so do not consume them.
  if(!referenced[i])continue;
  out.xyzd[0]=(int32_t)((uint32_t)v.xyz_fixed4[0]&65535)-(int32_t)s->xy_offset_x16;out.xyzd[1]=(int32_t)((uint32_t)v.xyz_fixed4[1]&65535)-(int32_t)s->xy_offset_y16;
  uint32_t z=xyz2_z?xyz2_z[i]:((uint32_t)v.xyz_fixed4[2]>>4)&0xffffff;
  std::memcpy(&out.xyzd[2],&z,sizeof(z));out.xyzd[3]=(v.fog_fixed4>>4)&255;
  const float q_magnitude=std::fabs(v.stq[2]);
  if(!std::isfinite(q_magnitude)||q_magnitude<0.000001f||q_magnitude>1000000)return GH_MODEL_GPU_UNSUPPORTED;
  for(unsigned c=0;c<3;c++){if(!std::isfinite(v.stq[c])||(c<2&&std::fabs((double)v.stq[c]/v.stq[2])>st_limit))return GH_MODEL_GPU_UNSUPPORTED;out.stq[c]=v.stq[c];}
  for(unsigned c=0;c<4;c++){if(v.rgba[c]>255)return GH_MODEL_GPU_UNSUPPORTED;out.rgba[c]=v.rgba[c];}
  min_x=(std::min)(min_x,out.xyzd[0]);min_y=(std::min)(min_y,out.xyzd[1]);
  max_x=(std::max)(max_x,out.xyzd[0]);max_y=(std::max)(max_y,out.xyzd[1]);
 }
 const gh_model_raster_bounds raster=gh_model_raster_bounds_from_fixed4(min_x,min_y,max_x,max_y,r->width,r->height);
 // The shader returns before accessing color or depth when either dimension is zero.
 // Retain the state, index, and referenced-vertex checks above for clipped calls.
 if(!raster.width||!raster.height)return GH_MODEL_GPU_OK;
 std::vector<uint32_t> bounded_indices;const uint32_t*gpu_indices=indices;size_t gpu_count=n;
 if(n>3){
  try{bounded_indices.resize(n+(n/3)*4);}catch(const std::bad_alloc&){return GH_MODEL_GPU_MEMORY;}
  std::copy(indices,indices+n,bounded_indices.begin());
  for(size_t i=0;i<n/3;++i)for(unsigned axis=0;axis<2;++axis){
   const auto&a=vertices[indices[i*3]],&b=vertices[indices[i*3+1]],&c=vertices[indices[i*3+2]];
   bounded_indices[n+i*4+axis]=(uint32_t)(std::min)(a.xyzd[axis],(std::min)(b.xyzd[axis],c.xyzd[axis]));
   bounded_indices[n+i*4+axis+2]=(uint32_t)(std::max)(a.xyzd[axis],(std::max)(b.xyzd[axis],c.xyzd[axis]));
  }
  gpu_indices=bounded_indices.data();gpu_count=bounded_indices.size();
 }
 auto &vertex_upload = r->vertex_upload[r->upload_cursor];
 auto &index_upload = r->index_upload[r->upload_cursor];
 gh_model_gpu_error e = structured(r, vertices.data(), sizeof(Vertex), (UINT)count, 1024, vertex_upload);
 if (e) return e;
 e = structured(r, gpu_indices, 4, (UINT)gpu_count, 4096 + (4096 / 3) * 4, index_upload);
 if (e) return e;
 const uint32_t frame_flags=s->frame_mask==UINT32_MAX?0x04000000u:
                            s->frame_mask==0xff000000u?0x01000000u:0;
 Parameters p={{r->width,r->height,(uint32_t)n,s->primitive},{(uint32_t)s->test,s->z_write,s->fog_rgb,(uint32_t)s->pabe|((uint32_t)s->fba<<8)|((uint32_t)s->texture_function<<16)|frame_flags|(tcc0?0x02000000u:0u)},
  {(uint32_t)s->alpha&3,((uint32_t)s->alpha>>2)&3,((uint32_t)s->alpha>>4)&3,((uint32_t)s->alpha>>6)&3},{m.width,m.height,(uint32_t)((s->tex1>>5)&1),(uint32_t)(s->alpha>>32)&255},
  {raster.x,raster.y,raster.width,raster.height}};
 r->context.p->UpdateSubresource(r->parameters.p,0,nullptr,&p,0,0);ID3D11Buffer*constant=r->parameters.p;ID3D11ShaderResourceView*views[]={m.view.p,vertex_upload.view.p,index_upload.view.p};ID3D11UnorderedAccessView*targets[]={r->color_target.p,r->depth_target.p};
 r->context.p->CSSetShader(r->shader.p,nullptr,0);r->context.p->CSSetConstantBuffers(0,1,&constant);r->context.p->CSSetShaderResources(0,3,views);r->context.p->CSSetUnorderedAccessViews(0,2,targets,nullptr);
 r->context.p->Dispatch((raster.width+7)/8,(raster.height+7)/8,1);
 r->upload_cursor = (r->upload_cursor + 1) % 64;
 r->audit.write(true,true); // Conservative: dispatch may write either UAV, regardless of masks.
 ID3D11ShaderResourceView*emptyViews[3]={};ID3D11UnorderedAccessView*emptyTargets[2]={};r->context.p->CSSetShaderResources(0,3,emptyViews);r->context.p->CSSetUnorderedAccessViews(0,2,emptyTargets,nullptr);return GH_MODEL_GPU_OK;
}
extern "C" gh_model_gpu_error gh_model_renderer_draw(gh_model_renderer*r,const gh_model_draw_state*s,uint32_t texture,
 const gh_static_gs_vertex*input,size_t count,const uint32_t*indices,size_t n){
 if(!r||r->thread!=GetCurrentThreadId()||!texture||texture>r->materials.size())return GH_MODEL_GPU_ARGUMENT;
 if(r->materials[texture-1]->r007_background)return GH_MODEL_GPU_UNSUPPORTED;
 return draw_material(r,s,*r->materials[texture-1],input,count,indices,n,false);
}
extern "C" gh_model_gpu_error gh_model_renderer_draw_r007_background(gh_model_renderer *r,
                                                                     const gh_model_draw_state *s,
                                                                     uint32_t texture,
                                                                     const gh_static_gs_vertex v[4])
{
  if (!r || !s || !v || r->thread != GetCurrentThreadId() || !texture || texture > r->materials.size())
    return GH_MODEL_GPU_ARGUMENT;
  if (!r->materials[texture - 1]->r007_background || s->primitive != 0x54 || s->test != 0x3001d ||
      s->alpha != UINT64_C(0x8000000044) || s->tex1 != 0x60 || s->clamp || s->texture_function ||
      s->frame_mask || s->z_write != 1)
    return GH_MODEL_GPU_UNSUPPORTED;
  for (unsigned i = 0; i < 4; i++) {
    if (v[i].stq[0] != ((i & 1) ? 1.f : 0.f) || v[i].stq[1] != ((i & 2) ? .875f : 0.f) ||
        v[i].stq[2] != 1 || v[i].xyz_fixed4[2])
      return GH_MODEL_GPU_UNSUPPORTED;
    for (unsigned c = 0; c < 4; c++)
      if (v[i].rgba[c] != 128)
        return GH_MODEL_GPU_UNSUPPORTED;
  }
  if ((int64_t)v[1].xyz_fixed4[0] - v[0].xyz_fixed4[0] != 514 * 16 ||
      (int64_t)v[2].xyz_fixed4[1] - v[0].xyz_fixed4[1] != 449 * 16 ||
      v[0].xyz_fixed4[0] != v[2].xyz_fixed4[0] || v[1].xyz_fixed4[0] != v[3].xyz_fixed4[0] ||
      v[0].xyz_fixed4[1] != v[1].xyz_fixed4[1] || v[2].xyz_fixed4[1] != v[3].xyz_fixed4[1])
    return GH_MODEL_GPU_UNSUPPORTED;
  static const uint32_t indices[] = {0, 1, 2, 2, 1, 3};
  // Original TEX0.TCC0 uses vertex alpha128, independently of the texture's
  // alpha channel. Reuse the existing exact TCC0 shader path, not a TCC1 lie.
  return draw_material(r, s, *r->materials[texture - 1], v, 4, indices, 6, false, true);
}
extern "C" gh_model_gpu_error gh_model_renderer_draw_xyz2_sprite(gh_model_renderer *r,const gh_model_draw_state *state,
 uint32_t texture,const gh_static_gs_vertex vertices[4],const uint32_t xyz2_z[4])
{
 if(!r||r->thread!=GetCurrentThreadId()||!texture||texture>r->materials.size()||!state||!xyz2_z)
  return GH_MODEL_GPU_ARGUMENT;
 if(state->primitive!=0x54)return GH_MODEL_GPU_UNSUPPORTED;
 static const uint32_t indices[]={0,1,2,2,1,3};
 return draw_material(r,state,*r->materials[texture-1],vertices,4,indices,6,false,false,false,xyz2_z);
}
extern "C" gh_model_gpu_error gh_model_renderer_draw_trail(gh_model_renderer *r,const gh_model_draw_state *state,
 uint32_t texture,const gh_static_gs_vertex *vertices,size_t count,const uint32_t *indices)
{
 if(!r||r->thread!=GetCurrentThreadId()||!texture||texture>r->materials.size())return GH_MODEL_GPU_ARGUMENT;
 return draw_material(r,state,*r->materials[texture-1],vertices,count,indices,count,false,false,true);
}
extern "C" gh_model_gpu_error gh_model_renderer_draw_display_texel(gh_model_renderer *r,
 const gh_model_draw_state *state,uint32_t rgba,const gh_static_gs_vertex *vertices,size_t count,
 const uint32_t *indices,size_t index_count)
{
 if(!r||!state||r->thread!=GetCurrentThreadId()||!r->begun)return GH_MODEL_GPU_ARGUMENT;
 if(state->texture_function)return GH_MODEL_GPU_UNSUPPORTED;
 Material &texel=r->display_texel;
 if(!texel.view.p){
  D3D11_TEXTURE2D_DESC desc={};
  desc.Width=desc.Height=desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
  desc.Format=DXGI_FORMAT_R8G8B8A8_UINT;
  desc.Usage=D3D11_USAGE_DEFAULT;
  desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
  D3D11_SUBRESOURCE_DATA data={&rgba,4,0};
  Owned<ID3D11Texture2D> image;
  GPU(r->device.p->CreateTexture2D(&desc,&data,image.out()));
  GPU(r->device.p->CreateShaderResourceView(image.p,nullptr,texel.view.out()));
  texel.image.p=image.p;
  image.p=nullptr;
  texel.width=texel.height=1;
 }else if(r->display_texel_rgba!=rgba){
  r->context.p->UpdateSubresource(texel.image.p,0,nullptr,&rgba,4,0);
 }
 r->display_texel_rgba=rgba;
 return draw_material(r,state,texel,vertices,count,indices,index_count,false,true);
}
static gh_model_gpu_error draw_scene_warp(gh_model_renderer *r,
 const gh_model_draw_state *state,const uint8_t *capture,size_t bytes,uint64_t texa,
 const gh_static_gs_vertex vertices[6],bool display_base0)
{
 const unsigned width=display_base0?512:256,height=width,captured_height=display_base0?448:256;
 const size_t row_bytes=width*4;
 if(!r||!r->begun||!state||!capture||!vertices||r->thread!=GetCurrentThreadId()||
    bytes!=row_bytes*captured_height)return GH_MODEL_GPU_ARGUMENT;
 if(display_base0&&(r->width!=width||r->height!=captured_height))return GH_MODEL_GPU_UNSUPPORTED;
 if(texa!=0x80||state->primitive!=0x5d||state->test!=0x5000c||
    state->frame_mask!=0xff000000u||state->texture_function)return GH_MODEL_GPU_UNSUPPORTED;
 auto &cache=display_base0?r->display_warp:r->scene_capture;
 if(!cache){
  auto texture=std::unique_ptr<Material>(new(std::nothrow) Material{});
  if(!texture)return GH_MODEL_GPU_MEMORY;
  texture->width=width;
  texture->height=height;
  D3D11_TEXTURE2D_DESC td={};
  td.Width=width;td.Height=height;td.MipLevels=1;td.ArraySize=1;
  td.Format=DXGI_FORMAT_R8G8B8A8_UINT;td.SampleDesc.Count=1;
  td.Usage=D3D11_USAGE_DEFAULT;td.BindFlags=D3D11_BIND_SHADER_RESOURCE;
  GPU(r->device.p->CreateTexture2D(&td,nullptr,texture->image.out()));
  GPU(r->device.p->CreateShaderResourceView(texture->image.p,nullptr,texture->view.out()));
  cache=std::move(texture);
 }
 auto &pixels=r->scene_capture_pixels;
 try{pixels.resize(row_bytes*height);}catch(const std::bad_alloc&){return GH_MODEL_GPU_MEMORY;}
 const size_t known=bytes<pixels.size()?bytes:pixels.size();
 for(size_t i=0;i<known;i+=4){
  std::memcpy(pixels.data()+i,capture+i,3);
  pixels[i+3]=(uint8_t)texa;
 }
 const D3D11_BOX region={0,0,0,width,static_cast<UINT>(known/row_bytes),1};
 r->context.p->UpdateSubresource(cache->image.p,0,&region,pixels.data(),static_cast<UINT>(row_bytes),0);
 if(display_base0){
  // At FBW8, CT24 rows448..511 alias CT32 scene FRAME FBP0x70.
  // Snapshot the aliased RGB at this point in the ordering table.
  const D3D11_BOX aliased={0,0,0,width,height-captured_height,1};
  r->context.p->CopySubresourceRegion(cache->image.p,0,0,captured_height,0,r->color.p,0,&aliased);
 }
 static const uint32_t indices[]={0,1,2,0,2,3,0,3,4,0,4,5};
 // TEXA TA0=128 yields the vertex alpha exactly for this CT24 modulation.
 return draw_material(r,state,*cache,vertices,6,indices,12,true,display_base0);
}
extern "C" gh_model_gpu_error gh_model_renderer_draw_scene_warp(gh_model_renderer *r,
 const gh_model_draw_state *state,const uint8_t *capture,size_t bytes,uint64_t texa,
 const gh_static_gs_vertex vertices[6])
{
 return draw_scene_warp(r,state,capture,bytes,texa,vertices,false);
}
extern "C" gh_model_gpu_error gh_model_renderer_draw_display_warp(gh_model_renderer *r,
 const gh_model_draw_state *state,const uint8_t *capture,size_t bytes,uint64_t texa,
 const gh_static_gs_vertex vertices[6])
{
 return draw_scene_warp(r,state,capture,bytes,texa,vertices,true);
}
extern "C" gh_model_gpu_error gh_model_renderer_readback(gh_model_renderer*r,uint8_t*rgba,size_t bytes,uint32_t*z,size_t count){
 if(!r||!rgba||!r->begun||r->thread!=GetCurrentThreadId()||bytes!=(size_t)r->width*r->height*4||(z&&count!=(size_t)r->width*r->height))return GH_MODEL_GPU_ARGUMENT;
 bool reuse_color=r->staging.reusable(false,r->audit.color);
 if(!reuse_color)r->context.p->CopyResource(r->color_readback.p,r->color.p);D3D11_MAPPED_SUBRESOURCE map={};GPU(r->context.p->Map(r->color_readback.p,0,D3D11_MAP_READ,0,&map));
 for(unsigned y=0;y<r->height;y++)std::memcpy(rgba+(size_t)y*r->width*4,(const uint8_t*)map.pData+(size_t)y*map.RowPitch,r->width*4);r->context.p->Unmap(r->color_readback.p,0);r->staging.completed(false,r->audit.color);
 bool reuse_depth=z&&r->staging.reusable(true,r->audit.depth);
 if(z){if(!reuse_depth)r->context.p->CopyResource(r->depth_readback.p,r->depth.p);GPU(r->context.p->Map(r->depth_readback.p,0,D3D11_MAP_READ,0,&map));
  for(unsigned y=0;y<r->height;y++)std::memcpy(z+(size_t)y*r->width,(const uint8_t*)map.pData+(size_t)y*map.RowPitch,r->width*4);r->context.p->Unmap(r->depth_readback.p,0);r->staging.completed(true,r->audit.depth);}
 if(r->audit.active()){
 std::fprintf(stderr,"NATIVE_MODEL_READBACK_COPY {\"ordinal\":%llu,\"color_copy_reused\":%s,\"depth_copy_reused\":%s}\n",(unsigned long long)(r->audit.ordinal+1),reuse_color?"true":"false",reuse_depth?"true":"false");
 auto &a=r->audit;size_t n=(size_t)r->width*r->height*4;
 bool same_color=a.repeat(rgba,n,false),same_depth=z?a.repeat(z,n,true):false;
 std::fprintf(stderr,"NATIVE_MODEL_READBACK_AUDIT {\"tick\":%llu,\"frame\":%llu,\"ordinal\":%llu,\"site\":\"%s\",\"pc\":%u,\"kind\":%u,\"source\":%u,\"destination\":%u,\"width\":%u,\"height\":%u,\"color_bytes\":%llu,\"depth_bytes\":%llu,\"color_generation\":%llu,\"depth_generation\":%llu,\"color_fnv1a64\":\"%016llx\",\"depth_fnv1a64\":\"%016llx\",\"exact_same_frame_color_repeat\":%s,\"exact_same_frame_depth_repeat\":%s}\n",
 (unsigned long long)a.tick,(unsigned long long)a.frame,(unsigned long long)++a.ordinal,a.site,a.pc,a.kind,a.source,a.destination,r->width,r->height,(unsigned long long)n,(unsigned long long)(z?n:0),(unsigned long long)a.color,(unsigned long long)a.depth,(unsigned long long)a.hash(rgba,n),(unsigned long long)(z?a.hash(z,n):0),same_color?"true":"false",same_depth?"true":"false");
 }
 return GH_MODEL_GPU_OK;
}

extern "C" gh_model_gpu_error gh_model_renderer_replace_color(
    gh_model_renderer *renderer, const uint8_t *rgba, size_t rgba_bytes) {
    if (!renderer || !rgba || !renderer->begun || renderer->thread != GetCurrentThreadId()) {
        return GH_MODEL_GPU_ARGUMENT;
    }
    const UINT row_bytes = renderer->width * 4u;
    if (rgba_bytes != static_cast<size_t>(row_bytes) * renderer->height) {
        return GH_MODEL_GPU_ARGUMENT;
    }

    // draw() unbinds its UAVs. The immediate context orders the upload after
    // previous draws and before subsequent dispatches on the same texture.
    renderer->context.p->UpdateSubresource(renderer->color.p, 0, nullptr, rgba, row_bytes, 0);
    renderer->audit.write(true,false);
    GPU(renderer->device.p->GetDeviceRemovedReason());
    return GH_MODEL_GPU_OK;
}

extern "C" gh_model_gpu_error gh_model_renderer_replace_surface(
    gh_model_renderer *renderer, const uint8_t *rgba, size_t rgba_bytes,
    const uint32_t *depth, size_t depth_count) {
    if (!renderer || !rgba || !depth || !renderer->begun ||
        renderer->thread != GetCurrentThreadId()) {
        return GH_MODEL_GPU_ARGUMENT;
    }
    const size_t pixels = static_cast<size_t>(renderer->width) * renderer->height;
    if (rgba_bytes != pixels * 4 || depth_count != pixels) {
        return GH_MODEL_GPU_ARGUMENT;
    }

    const UINT row_bytes = renderer->width * 4u;
    renderer->context.p->UpdateSubresource(renderer->color.p, 0, nullptr, rgba, row_bytes, 0);
    renderer->audit.write(true,false);
    renderer->context.p->UpdateSubresource(renderer->depth.p, 0, nullptr, depth, row_bytes, 0);
    renderer->audit.write(false,true);
    GPU(renderer->device.p->GetDeviceRemovedReason());
    return GH_MODEL_GPU_OK;
}

extern "C" void gh_model_renderer_audit_context(gh_model_renderer *r,uint64_t tick,uint64_t frame,const char *site,uint32_t pc,uint32_t kind,uint32_t source,uint32_t destination){
 if(!r||r->thread!=GetCurrentThreadId())return;
 static const bool enabled=[](){char value[4]={};return GetEnvironmentVariableA("GODHAND_TRACE_MODEL_READBACK",value,sizeof(value))==1&&value[0]=='1';}();
 if(!enabled)return;auto &a=r->audit;a.enabled=true;a.tick=tick;a.frame=frame;a.site=site;a.pc=pc;a.kind=kind;a.source=source;a.destination=destination;
}
