#include "../../src/platform/mc_renderer.h"
#include "../../src/core/game_cockpit.h"
#include "../../src/core/ui_order.h"
#include "../../src/platform/disc.h"
#include <vector>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include "../../src/assets/tim2.h"
#include "../../src/core/id_number.h"
#include "../../src/core/id_animation.h"
#include "../../src/core/id_texture_polygon.h"
#define C(x) do{if(!(x)){std::fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);std::exit(1);}}while(0)
struct OwnedID {gh_id_base base;gh_id_entry entry;uint32_t consumer;size_t index;};
struct Fixture {std::vector<OwnedID> rects;gh_mc_renderer*r;gh_id_render_view view;std::vector<gh_ui_order_group>groups;size_t ids=0,fans=0;gh_id_entry zero={};gh_id_base zero_base={};bool has_zero=false;gh_child_cover_quad cover={};gh_cockpit_fan tex1_fan={};};
static gh_id_error trans(void*p,gh_id_base*b,uint32_t*f){auto&q=*(Fixture*)p;q.view.base=b;gh_id_draw_job jobs[512];size_t count;gh_id_frontier frontier={};gh_id_error e=gh_id_jobs_collect_visible(b,jobs,512,&count,&frontier);if(e){*f=frontier.address;return e;}
 for(size_t i=0;i<count;i++){gh_id_texture_quad rect={};gh_id_entry positive=*jobs[i].entry;positive.draw_scale_x=positive.draw_scale_y=1;
 if(positive.kind==0&&!gh_id_texture_quad_prepare(q.view.manager,b,&positive,&rect)&&rect.x1>rect.x0&&rect.y1>rect.y0)q.rects.push_back({*b,positive,jobs[i].consumer_address,jobs[i].entry_index});if(jobs[i].entry->kind==0&&jobs[i].entry->b8a==1&&jobs[i].entry->b8b==12){q.zero=*jobs[i].entry;q.zero_base=*b;q.has_zero=true;}gh_ui_ot_tag tag;e=gh_mc_renderer_queue_view(q.r,&q.view,jobs+i,&tag);if(e){*f=jobs[i].consumer_address;std::fprintf(stderr,"queue base%d index%u kind%u consumer%08X error%d\n",b->id,jobs[i].entry_index,jobs[i].entry->kind,*f,e);return e;}if(tag.index!=SIZE_MAX)q.groups.push_back({tag.bank,(uint32_t)tag.depth,tag.index});q.ids++;}return GH_ID_OK;
}
static gh_id_error fan(void*p,const gh_cockpit_fan*v,uint32_t*f){auto&q=*(Fixture*)p;gh_ui_ot_tag tag;auto temporary=*v;q.tex1_fan=*v;gh_id_error e=gh_mc_renderer_queue_fan(q.r,&temporary,&tag);temporary.x[0]=2000;if(e){*f=0x15c410;return e;}q.groups.push_back({tag.bank,(uint32_t)tag.depth,tag.index});q.fans++;return GH_ID_OK;}
static gh_child_status cover(void*p,const gh_child_cover_quad*v,int*emitted,uint32_t*f){auto&q=*(Fixture*)p;*emitted=0;gh_ui_ot_tag tag;gh_id_error e=gh_mc_renderer_queue_cover(q.r,v,&tag);if(e){*f=0x15b880;return GH_CHILD_UNSUPPORTED;}q.groups.push_back({tag.bank,(uint32_t)tag.depth,tag.index});q.cover=*v;*emitted=1;return GH_CHILD_OK;}
static int fd(int n,int d){return n>=0?n/d:-((-n+d-1)/d);}
static int lerp(int a,int b,int f){return a+fd((b-a)*f,16);}
static int sample(const std::vector<unsigned char>&t,int x,int y,unsigned c){int v=t[((y&127)*128+(x&127))*4+c];return c==3?(v==255?128:v/2):v;}
static size_t number_oracle(std::vector<unsigned char>&dst,const gh_id_texture_quad&q,const std::vector<unsigned char>&tex){
 int left=(int)(q.x0*16),right=(int)(q.x1*16),top=(int)(q.y0*16),bottom=(int)(q.y1*16);C(right>left&&bottom>top);int u0=(int)(q.u0*128*65536),u1=(int)(q.u1*128*65536),v0=(int)(q.v0*128*65536),v1=(int)(q.v1*128*65536);size_t count=0;
 for(int y=0;y<448;y++)for(int x=0;x<512;x++){if(x*16<left||x*16>=right||y*16<top||y*16>=bottom)continue;
  int u=u0+(int)((int64_t)(u1-u0)*(x*16-left)/(right-left))-32768,v=v0+(int)((int64_t)(v1-v0)*(y*16-top)/(bottom-top))-32768,tx=fd(u,65536),ty=fd(v,65536),fu=(u-tx*65536)/4096,fv=(v-ty*65536)/4096,p[4];
  for(unsigned k=0;k<4;k++)p[k]=lerp(lerp(sample(tex,tx,ty,k),sample(tex,tx+1,ty,k),fu),lerp(sample(tex,tx,ty+1,k),sample(tex,tx+1,ty+1,k),fu),fv);
  int alpha=p[3]*(int)(q.color>>24)/128;if(alpha>255)alpha=255;if(alpha<=1)continue;count++;size_t o=((size_t)y*512+x)*4;
  for(unsigned k=0;k<3;k++){int src=p[k]*(int)((q.color>>(k*8))&255)/128;if(src>255)src=255;int value=dst[o+k]+fd((src-dst[o+k])*alpha,128);dst[o+k]=(unsigned char)(value<0?0:value>255?255:value);}dst[o+3]=(unsigned char)alpha;
 }
 return count;
}
// Differential reference keeps the real ISO material/base/entry identity, but
// makes overlap and order observable with explicit unit-consumer geometry/UV.
// No extra Move is inserted into the real cockpit frame. Queue owns scalar snapshots.
static void check_rect_groups(const std::vector<unsigned char>&elf,Fixture&q){
 C(q.rects.size()>=2);gh_mc_renderer *direct=nullptr,*batch=nullptr;
 C(!gh_mc_renderer_create(elf.data(),elf.size(),1,&direct)&&!gh_mc_renderer_create(elf.data(),elf.size(),1,&batch));
 C(!gh_mc_renderer_enable_reference_polygons(direct,1)&&!gh_mc_renderer_enable_reference_polygons(batch,1));
 for(unsigned scenario=0;scenario<8;scenario++){
  std::vector<OwnedID> owned;for(unsigned i=0;i<5;i++){
   OwnedID item=q.rects[i%q.rects.size()];item.entry.draw_x=120.0f+i*4;item.entry.draw_y=100.0f+i*3;
   item.entry.draw_rotation=0;item.entry.draw_scale_x=item.entry.draw_scale_y=1;
   item.entry.f70[0]=item.entry.f70[1]=0;item.entry.f70[2]=item.entry.f70[3]=.75f;
   item.entry.color=(0x40u+i*8u)<<24|0x00808080u;owned.push_back(item);
  }
  if(scenario==1)std::swap(owned[1],owned[3]);
  if(scenario==2){owned[2].entry.b8a=1;owned[2].entry.b8b=19;owned[2].entry.texture={};
   // Original radar arrow TBL1 item20 is accepted by the polygon consumer.
   owned[2].entry.draw_rotation=.125f;owned[2].entry.b89=0;gh_id_texture_polygon polygon={};
   C(!gh_id_texture_polygon_prepare(q.view.manager,&owned[2].base,&owned[2].entry,&polygon));}
  const bool failed=(scenario>=3&&scenario<=5)||scenario==7;size_t failed_index=scenario==3?0:scenario==4||scenario==7?2:4;

  std::vector<size_t>order={4,2,0,3,1};if(scenario!=1)order={0,1,2,3,4};
  gh_mc_renderer_begin(direct);size_t bytes=0;const auto *initial=gh_mc_renderer_pixels(direct,&bytes);
  std::vector<unsigned char>background(initial,initial+bytes);
  // Complete a separate queue flush so each candidate rectangle is resident.
  gh_mc_renderer_begin(batch);std::vector<size_t>warm_order;
  for(size_t i=0;i<owned.size();i++){auto item=owned[i];item.entry.draw_rotation=0;
   auto view=q.view;view.base=&item.base;gh_id_draw_job job={(uint32_t)item.index,&item.entry,item.consumer};gh_ui_ot_tag tag;
   C(!gh_mc_renderer_queue_view(batch,&view,&job,&tag));warm_order.push_back(tag.index);}
  C(!gh_mc_renderer_flush_queued_on_background(batch,warm_order.data(),warm_order.size(),background.data(),background.size()));
  if(scenario==7)owned[failed_index].entry.h8e=4;else if(failed)owned[failed_index].entry.f80=2;
  gh_mc_renderer_begin(batch);std::vector<gh_ui_ot_tag>tags(owned.size());
  for(size_t i=0;i<owned.size();i++){auto view=q.view;view.base=&owned[i].base;gh_id_draw_job job={(uint32_t)owned[i].index,&owned[i].entry,owned[i].consumer};
   if(scenario==6){size_t count=0;C(!gh_mc_renderer_queue_view_groups_at_z(batch,&view,&job,&tags[i],1,&count,65535)&&count==1);}
   else C(!gh_mc_renderer_queue_view(batch,&view,&job,&tags[i]));C(tags[i].index==i);}
  auto snapshots=owned;
  // The resource records are immutable borrowed ISO data, not queued commands.
  std::vector<std::vector<unsigned char>>raw;
  for(const auto &item:owned)raw.emplace_back(item.base.source_records.bytes,item.base.source_records.bytes+item.base.source_records.size);

  for(auto &item:owned){item.entry.draw_x=490;item.entry.color=0;item.base.id=-999;item.base.resource_number=-999;}
  const auto direct_commands=snapshots;
  gh_id_error expected=GH_ID_OK;size_t completed=0;
  for(size_t index:order){auto&item=snapshots[index];auto view=q.view;view.base=&item.base;
   gh_id_draw_job job={(uint32_t)item.index,&item.entry,item.consumer};expected=gh_mc_renderer_draw_view(direct,&view,&job);
   if(expected)break;++completed;
  }
  std::vector<uint32_t>depth(512*448,0);const auto depth_before=depth;
  const auto actual=scenario==6?gh_mc_renderer_flush_queued_on_background_with_depth(batch,order.data(),order.size(),background.data(),background.size(),depth.data(),depth.size()):
   gh_mc_renderer_flush_queued_on_background(batch,order.data(),order.size(),background.data(),background.size());
  C(depth==depth_before);
  for(size_t i=0;i<snapshots.size();i++)C(!std::memcmp(&snapshots[i].entry,&direct_commands[i].entry,sizeof(gh_id_entry))&&
   !std::memcmp(&snapshots[i].base,&direct_commands[i].base,sizeof(gh_id_base)));
  gh_mc_render_status a={},b={};gh_mc_renderer_inspect(direct,&a);gh_mc_renderer_inspect(batch,&b);
  C(actual==expected&&a.jobs==completed&&b.jobs==completed&&a.id_error==b.id_error&&a.gpu_error==b.gpu_error&&
    a.consumer==b.consumer&&a.frontier==b.frontier&&a.opcode==b.opcode&&a.glyphs==b.glyphs);
  const auto *reference=gh_mc_renderer_pixels(direct,&bytes);size_t actual_bytes=0;const auto *pixels=gh_mc_renderer_pixels(batch,&actual_bytes);
  C(bytes==actual_bytes&&!std::memcmp(reference,pixels,bytes));
  C(!a.sprite_batches&&!a.batched_sprites);
  const size_t batches=scenario==2?2:scenario==3||scenario==7?0:1;
  const size_t sprites=scenario==2||scenario==5?4:scenario==3||scenario==7?0:scenario==4?2:5;
  C(b.sprite_batches==batches&&b.batched_sprites==sprites);
  for(size_t i=0;i<owned.size();i++)C(owned[i].entry.draw_x==490&&owned[i].entry.color==0&&owned[i].base.id==-999);
  for(size_t i=0;i<snapshots.size();i++)C(!std::memcmp(raw[i].data(),snapshots[i].base.source_records.bytes,raw[i].size()));
  if(failed)C(actual!=GH_ID_OK&&completed==failed_index);
  else C(!actual&&completed==snapshots.size()&&std::memcmp(background.data(),pixels,bytes));
 }
 gh_mc_renderer_destroy(batch);gh_mc_renderer_destroy(direct);
 std::puts("PASS actual ISO ordinary ID order/overlap/rotation and first/middle/last preparation and GPU-argument failure; depth fallback: draw_view pixels/status equal queued snapshots");
}
// Scene callbacks provide an observable Z plane without exposing renderer internals.
// One marker after every command forces the unchanged single-command reference.
struct DepthCapture {
 std::vector<size_t> markers;
 std::vector<std::vector<unsigned char>> rgba;
 std::vector<std::vector<uint32_t>> z;
};
static gh_id_error capture_depth(void *opaque,size_t marker,unsigned char *rgba,size_t bytes,uint32_t *z,size_t count){
 auto &c=*(DepthCapture*)opaque;c.markers.push_back(marker);
 c.rgba.emplace_back(rgba,rgba+bytes);c.z.emplace_back(z,z+count);return GH_ID_OK;
}
static void check_depth_rect_groups(const std::vector<unsigned char>&elf,Fixture&q){
 C(q.rects.size()>=2);
 for(unsigned scenario=0;scenario<4;++scenario){
  gh_mc_renderer *single=nullptr,*batch=nullptr;
  C(!gh_mc_renderer_create(elf.data(),elf.size(),1,&single)&&!gh_mc_renderer_create(elf.data(),elf.size(),1,&batch));
  std::vector<OwnedID> owned;
  for(unsigned i=0;i<5;++i){auto item=q.rects[i%q.rects.size()];
   item.entry.draw_x=120.0f+4*i;item.entry.draw_y=100.0f+3*i;item.entry.draw_rotation=0;
   item.entry.draw_scale_x=item.entry.draw_scale_y=1;
   item.entry.f70[0]=item.entry.f70[1]=0;item.entry.f70[2]=item.entry.f70[3]=.75f;
   item.entry.color=((0x40u+8*i)<<24)|0x00808080u;owned.push_back(item);}
  std::vector<unsigned char> back(512*448*4,0x39);
  std::vector<uint32_t> depth(512*448);for(size_t i=0;i<depth.size();++i)depth[i]=(uint32_t)(1000+i%17);
  const auto initial_depth=depth;
  const size_t order[]={0,1,2,3,4};DepthCapture reference,actual;
  for(unsigned pass=0;pass<2;++pass){auto *r=pass?batch:single;
   // Warm actual ISO textures in a separate flush, not in the measured run.
   gh_mc_renderer_begin(r);
   for(auto &item:owned){auto view=q.view;view.base=&item.base;
    gh_id_draw_job job={(uint32_t)item.index,&item.entry,item.consumer};gh_ui_ot_tag tag;
    C(!gh_mc_renderer_queue_view(r,&view,&job,&tag));}
   C(!gh_mc_renderer_flush_queued_on_background(r,order,5,back.data(),back.size()));
   gh_mc_renderer_begin(r);
   for(size_t i=0;i<owned.size();++i){auto &item=owned[i];auto view=q.view;view.base=&item.base;
    gh_id_draw_job job={(uint32_t)item.index,&item.entry,item.consumer};gh_ui_ot_tag tag;size_t count=0;
    const uint32_t z=scenario==1?(i<2?17:i<4?43:99):0;
    if(scenario==3&&i==2)C(!gh_mc_renderer_queue_view(r,&view,&job,&tag));
    else C(!gh_mc_renderer_queue_view_groups_at_z(r,&view,&job,&tag,1,&count,z)&&count==1);
    C(tag.index==i);}
   std::vector<gh_mc_scene_draw> markers;
   if(!pass)for(size_t i=1;i<=5;++i)markers.push_back({i,i});
   else {if(scenario==2)markers.push_back({2,2});markers.push_back({5,5});}
   auto &capture=pass?actual:reference;
   const auto result=gh_mc_renderer_flush_queued_with_scene_draws(r,order,5,back.data(),back.size(),depth.data(),depth.size(),markers.data(),markers.size(),capture_depth,&capture);
   C(depth==initial_depth);
   gh_mc_render_status status={};gh_mc_renderer_inspect(r,&status);
   if(scenario==3){C(result==GH_ID_UNSUPPORTED&&capture.markers.empty()&&!status.jobs&&!status.sprite_batches);}
   else {C(result==GH_ID_OK&&status.jobs==5);
    C(status.sprite_batches==(pass?(scenario==0?1:2):0));
    C(status.batched_sprites==(pass?(scenario==1?4:5):0));}
  }
  if(scenario!=3){
   C(actual.markers.size()==(scenario==2?2u:1u));
   for(size_t i=0;i<actual.markers.size();++i){const size_t ref=actual.markers[i]-1;
    C(reference.markers[ref]==actual.markers[i]);
    C(reference.rgba[ref]==actual.rgba[i]&&reference.z[ref]==actual.z[i]);}
   C(actual.rgba.back()!=back&&actual.z.back()!=initial_depth);
   C(actual.z.back()[0]==initial_depth[0]);
  }
  gh_mc_renderer_destroy(batch);gh_mc_renderer_destroy(single);
 }
 std::puts("PASS resident sprite Z=0/mixed-Z runs: exact RGBA/Z, scene callback boundaries, unknown-Z rejection");
}
/* Actual cockpit-produced records exercise the query's three states.
 * No synthetic sampler defaults, queue mutation or additional ID Move. */
static void check_tex1_three_states(const std::vector<unsigned char>&elf,Fixture&q,
 const gh_fade_draw &fade,const gh_ui_fade_context &fade_context)
{
 C(!q.rects.empty()&&q.fans==1);
 gh_mc_renderer *probe=nullptr;C(!gh_mc_renderer_create(elf.data(),elf.size(),1,&probe));
 uint64_t value=UINT64_C(0xfeedfacecafebeef);
 C(gh_mc_renderer_queued_tex1_write(probe,0,&value)==-1&&value==UINT64_C(0xfeedfacecafebeef));
 C(gh_mc_renderer_queued_tex1_write(nullptr,0,&value)==-1&&value==UINT64_C(0xfeedfacecafebeef));
 gh_mc_renderer_begin(probe);gh_ui_ot_tag fade_tag{},cover_tag{},fan_tag{},id_tag{};
 C(!gh_mc_renderer_queue_fade(probe,&fade,&fade_context,&fade_tag));
 C(gh_mc_renderer_queued_tex1_write(probe,fade_tag.index,&value)==0&&value==UINT64_C(0xfeedfacecafebeef));
 C(!gh_mc_renderer_queue_cover(probe,&q.cover,&cover_tag));
 C(gh_mc_renderer_queued_tex1_write(probe,cover_tag.index,&value)==0&&value==UINT64_C(0xfeedfacecafebeef));
 C(!gh_mc_renderer_queue_fan(probe,&q.tex1_fan,&fan_tag));
 C(gh_mc_renderer_queued_tex1_write(probe,fan_tag.index,&value)==-1&&value==UINT64_C(0xfeedfacecafebeef));
 auto actual=q.rects.front();auto view=q.view;view.base=&actual.base;
 gh_id_draw_job job={(uint32_t)actual.index,&actual.entry,actual.consumer};
 C(!gh_mc_renderer_queue_view(probe,&view,&job,&id_tag)&&id_tag.index!=SIZE_MAX);
 C(gh_mc_renderer_queued_tex1_write(probe,id_tag.index,&value)==1&&value==0x60);
 // Earlier unknown commands do not become known merely because a later
 // command proves a write. Conversely, the later real ID can reestablish it.
 value=UINT64_C(0x123456789abcdef0);
 C(gh_mc_renderer_queued_tex1_write(probe,fan_tag.index,&value)==-1&&value==UINT64_C(0x123456789abcdef0));
 C(gh_mc_renderer_queued_tex1_write(probe,fade_tag.index,&value)==0&&value==UINT64_C(0x123456789abcdef0));
 C(gh_mc_renderer_queued_tex1_write(probe,id_tag.index,&value)==1&&value==0x60);
 C(gh_mc_renderer_queued_tex1_write(probe,id_tag.index,nullptr)==-1);
 value=UINT64_C(0x123456789abcdef0);
 C(gh_mc_renderer_queued_tex1_write(probe,SIZE_MAX,&value)==-1&&value==UINT64_C(0x123456789abcdef0));
 // A new frame discards the old queue proof; no stale index/history survives.
 gh_mc_renderer_begin(probe);
 C(gh_mc_renderer_queued_tex1_write(probe,id_tag.index,&value)==-1&&value==UINT64_C(0x123456789abcdef0));
 gh_mc_renderer_destroy(probe);
}
/* The same real card prompt (two icons and text) can be resolved on
 * the standalone load surface or in the scene ordering table. */
static void check_packed_menu_depth(Fixture &q, const char *iso, const gh_bundle &language)
{
  gh_disc *disc = nullptr;
  size_t index;
  gh_disc_entry file;
  C(!gh_disc_open(iso, &disc) && !gh_disc_find(disc, "id/local/US/idsavecore_US.idd", &index) &&
    !gh_disc_entry_at(disc, index, &file));
  std::vector<unsigned char> data((size_t)file.size);
  C(!gh_disc_read(disc, index, 0, data.data(), data.size()));
  gh_disc_close(disc);
  auto manager = std::make_unique<gh_id_state>();
  auto fonts = std::make_unique<gh_font_state>();
  gh_bundle_entry idd = {};
  gh_id_runtime *runtime = nullptr;
  C(!gh_id_find_language_data(&language, &idd) && !gh_id_system_init_002acc70(manager.get(), &idd) &&
    !gh_font_initialize(fonts.get(), &language, 1));
  idd.bytes = data.data();
  idd.size = data.size();
  C(!gh_id_set_data_002accf8(manager.get(), 11, &idd) && !gh_id_runtime_create(manager.get(), 1, &runtime));
  gh_id_base base = {};
  gh_packed_message_state packed = {};
  int original = 0, reclaimed = 0;
  C(!gh_id_base_initialize_002a9ea0(runtime, &base, 11, 0, nullptr, nullptr, &original) && original == 1);
  C(!gh_packed_message_bind(&base, manager.get(), fonts.get(), &packed, &language, 1, 11, 1, &original) &&
    original == 1);
  gh_id_entry *entry = nullptr;
  C(!gh_id_base_get_work_002aa410(runtime, &base, 2, &entry, nullptr) && entry->source_index == 20);
  entry->message = 0x20a4;
  entry->draw_x = 40;
  entry->draw_y = 47;
  entry->draw_scale_x = entry->draw_scale_y = .7f;
  gh_id_render_view view = {fonts.get(), q.view.menu, manager.get(), &base, &packed};
  const gh_id_draw_job job = {20, entry, 0x2ab0b8};
  for (bool scene : {false, true}) {
    gh_mc_renderer_begin(q.r);
    gh_ui_ot_tag tags[3];
    size_t count = 0;
    C(!(scene ? gh_mc_renderer_queue_view_groups_at_z(q.r, &view, &job, tags, 3, &count, 1234)
              : gh_mc_renderer_queue_view_groups(q.r, &view, &job, tags, 3, &count)));
    C(count == 3 && tags[0].depth == (scene ? 5 : 2) && tags[1].depth == 5 && tags[2].depth == 5);
    const size_t order[] = {tags[0].index, tags[1].index, tags[2].index};
    int depth = -1;
    C(!gh_mc_renderer_queued_message_depth(q.r, order, 3, &depth) && depth == (int)scene);
    if (!scene)
      C(!gh_mc_renderer_flush_queued(q.r, order, count, 0x123456));
  }
  gh_mc_renderer_begin(q.r);
  C(!gh_id_base_release_002aa078(runtime, &base, &original, &reclaimed) && !gh_id_runtime_destroy(runtime));
  std::puts("PASS real save prompt with icons on both card and scene surfaces");
}

int main(int argc,char**argv){
 C(argc==2||argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t i;gh_disc_entry de;C(!gh_disc_find(d,"etc/core_usa.bin",&i)&&!gh_disc_entry_at(d,i,&de));std::vector<unsigned char>lang((size_t)de.size);C(!gh_disc_read(d,i,0,lang.data(),lang.size()));std::vector<unsigned char>elf((size_t)gh_disc_boot_elf_size(d));C(!gh_disc_read_boot_elf(d,0,elf.data(),elf.size()));gh_disc_close(d);
 auto manager=std::make_unique<gh_id_state>();gh_bundle language;gh_bundle_entry idd;C(!gh_bundle_open(lang.data(),lang.size(),&language)&&!gh_id_find_language_data(&language,&idd)&&!gh_id_system_init_002acc70(manager.get(),&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(manager.get(),1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 auto fonts=std::make_unique<gh_font_state>();C(!gh_font_initialize(fonts.get(),&language,1));gh_menu_state menu={};C(!gh_menu_load_tables_002ae990(&menu,&language));gh_packed_message_state messages={};
 unsigned char bytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={bytes,sizeof(bytes)};gh_boot_work work={};C(!gh_core_save_system_init(save)&&!gh_core_save_game_init(save,&work));gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,1);gh_game_cockpit*c;C(!gh_game_cockpit_create(runtime,manager.get(),&random,&c)&&!gh_game_cockpit_initialize_00140c88(c,save));unsigned char heat[0x18]={};C(!gh_game_cockpit_room_reset_00140de0(c,save,&work,heat)&&!gh_game_cockpit_bind_frame_elf(c,elf.data(),elf.size()));uint32_t flags=0xf00c6000;std::memcpy((unsigned char*)&work+0x5d8,&flags,4);
 Fixture q={};q.view={fonts.get(),&menu,manager.get(),nullptr,&messages};C(!gh_mc_renderer_create(elf.data(),elf.size(),1,&q.r)&&!gh_mc_renderer_enable_reference_polygons(q.r,1));gh_mc_renderer_begin(q.r);gh_cockpit_frame_callbacks callbacks={};callbacks.context=&q;callbacks.trans=trans;callbacks.fan=fan;callbacks.save=save;
 C(!gh_game_cockpit_move_00140e58(c,&work,&callbacks));gh_id_error result=gh_game_cockpit_trans_001410a8(c,&work,&callbacks);if(result)std::fprintf(stderr,"Cockpit %d frontier%08X\n",result,gh_game_cockpit_frontier(c));C(!result&&q.ids==49&&q.fans==1);
 gh_game_children*children;C(!gh_game_children_create(nullptr,&children)&&!gh_game_children_initialize_0015fd98(children)&&!gh_game_children_room_reset_0015fee0(children));gh_render_draw_env env={};C(!gh_render_draw_env_from_elf(&env,elf.data(),elf.size()));uint32_t cover_frontier;C(!gh_game_children_draw_00160b90(children,&work,&env,cover,&q,&cover_frontier));gh_game_children_destroy(children);C(q.cover.rgba==0&&q.cover.test_override==0x3001d);
 gh_screen_fade state={};gh_screen_fade_context context={512,1824,0,0};C(!gh_screen_fade_start_00307208(&state,&context,0,10,0,0xff000000,0xff000000,1));gh_fade_draw draw={};C(!gh_screen_fade_step_00307388(&state,&context,&draw)&&draw.visible);gh_ui_fade_context gpucontext={512,448,1824,448.0f/480.0f,1,1,0,0,0};gh_ui_ot_tag tag;C(!gh_mc_renderer_queue_fade(q.r,&draw,&gpucontext,&tag));q.groups.push_back({tag.bank,(uint32_t)tag.depth,tag.index});
 C(!gh_mc_renderer_queued_is_cover(q.r,tag.index));
 C(!gh_mc_renderer_queued_is_cover(q.r,SIZE_MAX));
 check_tex1_three_states(elf,q,draw,gpucontext);
 draw.rgba=0xffffffff;gpucontext.width=0; /* queued scalars/context are owned */
 size_t n,omitted;std::vector<size_t>order(q.groups.size());C(!gh_ui_order_indices(q.groups.data(),q.groups.size(),0,0,order.data(),order.size(),&n,&omitted)&&n==q.groups.size()&&!omitted);
 auto invalid=order;if(invalid.size()>1)invalid[1]=invalid[0];C(gh_mc_renderer_flush_queued(q.r,invalid.data(),invalid.size(),0x123456)==GH_ID_ARGUMENT);
 result=gh_mc_renderer_flush_queued(q.r,order.data(),order.size(),0x123456);gh_mc_render_status status={};gh_mc_renderer_inspect(q.r,&status);if(result)std::fprintf(stderr,"flush %d consumer%08X frontier%08X opcode%04X gpu%u doneGroups%zu\n",result,status.consumer,status.frontier,status.opcode,status.gpu_error,status.jobs);C(!result&&status.jobs==q.groups.size());
 size_t size;const unsigned char*pixels=gh_mc_renderer_pixels(q.r,&size);C(size==512*448*4);for(size_t k=0;k<size;k+=4)C(!pixels[k]&&!pixels[k+1]&&!pixels[k+2]&&pixels[k+3]==255);
 if(argc==3){FILE*out=std::fopen(argv[2],"wbx");C(out&&std::fwrite(pixels,1,size,out)==size&&!std::fclose(out));}
 gh_mc_renderer_begin(q.r);
 auto badcover = q.cover;
 badcover.rgba = 0x02000000;
 C(gh_mc_renderer_queue_cover(q.r, &badcover, &tag) == GH_ID_UNSUPPORTED);
 badcover = q.cover;
 badcover.test_override = 0x30000;
 C(gh_mc_renderer_queue_cover(q.r, &badcover, &tag) == GH_ID_UNSUPPORTED);
 C(!gh_mc_renderer_queue_cover(q.r, &q.cover, &tag) && tag.index != SIZE_MAX);
 badcover = q.cover;
 badcover.rgba = 0x01000000;
 C(!gh_mc_renderer_queue_cover(q.r, &badcover, &tag));
 C(gh_mc_renderer_queued_is_cover(q.r, 0) && gh_mc_renderer_queued_is_cover(q.r, 1));
 C(!gh_mc_renderer_queued_is_cover(q.r, 2));
 size_t one = 0;
 size_t two[] = {0, 1};
 C(!gh_mc_renderer_flush_queued(q.r, two, 2, 0x654321));
 pixels = gh_mc_renderer_pixels(q.r, &size);
 for (size_t k = 0; k < size; k += 4)
   C(pixels[k] == 0x21 && pixels[k + 1] == 0x43 && pixels[k + 2] == 0x65 && pixels[k + 3] == 0);
 // Actual TIM2 material accepts zero geometry and positive rectangles;
 // malformed f80/rotation and foreign materials must still be rejected.
 C(q.has_zero);gh_mc_renderer_begin(q.r);q.view.base=&q.zero_base;gh_id_entry z=q.zero;gh_id_draw_job job={z.source_index,&z,0x2aaef0};std::vector<unsigned char>before(gh_mc_renderer_pixels(q.r,&size),gh_mc_renderer_pixels(q.r,&size)+size);
 z.draw_scale_x=0;z.draw_scale_y=1;C(!gh_mc_renderer_draw_view(q.r,&q.view,&job));C(!std::memcmp(before.data(),gh_mc_renderer_pixels(q.r,&size),size));
 z.draw_scale_x=1;z.draw_scale_y=0;C(!gh_mc_renderer_draw_view(q.r,&q.view,&job)&&!std::memcmp(before.data(),gh_mc_renderer_pixels(q.r,&size),size));
 z.draw_scale_y=1;C(!gh_mc_renderer_draw_view(q.r,&q.view,&job));z.draw_scale_x=0;z.f80=2;C(gh_mc_renderer_draw_view(q.r,&q.view,&job)==GH_ID_UNSUPPORTED);z.f80=1;z.draw_rotation=std::numeric_limits<float>::quiet_NaN();C(gh_mc_renderer_draw_view(q.r,&q.view,&job)==GH_ID_UNSUPPORTED);z.draw_rotation=0;
 auto foreign=std::make_unique<gh_id_state>(*manager);const unsigned char bad[]={1,0,0,0,8,0,0,0,'N','O','P','E'};foreign->pair[1].texture_data={};foreign->pair[1].texture_data.bytes=bad;foreign->pair[1].texture_data.size=sizeof(bad);q.view.manager=foreign.get();z.b8b=0;C(gh_mc_renderer_draw_view(q.r,&q.view,&job)!=GH_ID_OK);
 // Isolated actualID19 Move establishes positive digit geometry. This is an
 // API/unit consumer QA, not an extra Move inserted into the R020 frame.
 gh_id_base*money;C(!gh_game_cockpit_base(c,0x1ae0,&money));gh_id_animation_profile profile={1,0};C(!gh_id_jobs_move_reference(money,nullptr,nullptr,&profile,nullptr));q.view.manager=manager.get();q.view.base=money;gh_id_entry digit=money->entries[3];digit.seed=0;gh_id_texture_quad quads[10];size_t digits;uint32_t frontier;C(!gh_id_number_prepare(manager.get(),money,&digit,quads,10,&digits,&frontier)&&digits==1);std::vector<unsigned char>tex(128*128*4);C(!gh_id_number_texture_rgba(&quads[0].texture,tex.data(),tex.size()));
 gh_mc_renderer_begin(q.r);job={digit.source_index,&digit,0x2aaff0};gh_ui_ot_tag tags[10];size_t written=99;C(!gh_mc_renderer_queue_view_groups(q.r,&q.view,&job,tags,10,&written)&&written==1);uint64_t number_tex1=UINT64_C(0xfeedface);C(gh_mc_renderer_queued_tex1_write(q.r,tags[0].index,&number_tex1)==1&&number_tex1==0x60);std::vector<unsigned char>expected(512*448*4);for(size_t k=0;k<expected.size();k+=4){expected[k]=0x30;expected[k+1]=0x20;expected[k+2]=0x10;}size_t numeric_pixels=number_oracle(expected,quads[0],tex);C(numeric_pixels>0&&!gh_mc_renderer_flush_queued(q.r,&one,1,0x102030));pixels=gh_mc_renderer_pixels(q.r,&size);C(!std::memcmp(expected.data(),pixels,size));
 gh_mc_renderer_begin(q.r);digit.seed=103;written=99;C(gh_mc_renderer_queue_view_groups(q.r,&q.view,&job,tags,2,&written)==GH_ID_CAPACITY&&written==99);C(!gh_mc_renderer_queue_view_groups(q.r,&q.view,&job,tags,10,&written)&&written==3);C(!gh_id_number_prepare(manager.get(),money,&digit,quads,10,&digits,&frontier)&&digits==3);size_t reversed[]={2,1,0};C(!gh_mc_renderer_flush_queued(q.r,reversed,3,0x102030));
 for(size_t k=0;k<expected.size();k+=4){expected[k]=0x30;expected[k+1]=0x20;expected[k+2]=0x10;expected[k+3]=0;}for(int k=2;k>=0;k--)numeric_pixels+=number_oracle(expected,quads[k],tex);pixels=gh_mc_renderer_pixels(q.r,&size);C(!std::memcmp(expected.data(),pixels,size));
 check_rect_groups(elf,q);
 check_depth_rect_groups(elf,q);
 check_packed_menu_depth(q,argv[1],language);
 gh_mc_renderer_destroy(q.r);C(!gh_game_cockpit_destroy(c)&&!gh_id_runtime_destroy(runtime));std::printf("PASS actualR020 49IDcalls+fan+Cover+Fade sorted%zu nativegroups (%zu NULLreturns), actualGPUfan/Fade; zero/cover-discard+material-rejection; numeric0/103GPU %zu samples exactCPU/pluralatomic\n",q.groups.size(),52-q.groups.size(),numeric_pixels);return 0;
}
