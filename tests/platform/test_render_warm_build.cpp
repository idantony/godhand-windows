#include "../../src/platform/render_warm_reset.h"
#include <vector>
#include <cstdio>
#include <cstdlib>
#define C(x) do{if(!(x)){std::fprintf(stderr,"line%d %s\n",__LINE__,#x);return 1;}}while(0)
struct UI {bool flushing=false,begun=false,queue_failed=true;gh_mc_render_status status={};
 std::vector<int> queued{1,2},frame{11,12},next{21,22},textures{31};};
static UI ui;static unsigned world_resets=0,actor_resets=0;
extern "C" gh_id_error gh_mc_renderer_warm_reset(gh_mc_renderer*){return gh_render_reset_ui_builder(ui);}
extern "C" void gh_static_world_queue_reset(gh_static_world_queue*){++world_resets;}
extern "C" void gh_actor_world_queue_reset(gh_actor_world_queue*){++actor_resets;}
struct App {gh_mc_renderer *renderer;gh_static_world_queue *world_queue;gh_actor_world_queue *actor_queue;
 std::vector<int> shadow_queue{1},effect_queue{2},groups{3},world_pixels{4};
 bool frame_fade_seen=true,frame_building=false,building_scene=true;unsigned surface_kind=2;
 std::vector<int> queued_pixels{90,91};bool display_pending=true,pending_scene=true;
 unsigned pending_mc_serial=17,pending_fade_serial=19,prepared_scene_serial=23,presented_scene=29;
};
int main(){
 int marker=0;App app{reinterpret_cast<gh_mc_renderer*>(&marker),reinterpret_cast<gh_static_world_queue*>(&marker),reinterpret_cast<gh_actor_world_queue*>(&marker)};
 ui.status.jobs=7;ui.flushing=true;
 C(gh_render_reset_current_build(app)==GH_ID_BUSY&&ui.queued.size()==2&&ui.status.jobs==7);
 C(!world_resets&&!actor_resets&&app.groups.size()==1&&app.world_pixels.size()==1&&!app.frame_building);
 ui.flushing=false;C(!gh_render_reset_current_build(app));
 C(ui.queued.empty()&&!ui.status.jobs&&ui.begun&&!ui.queue_failed);
 C(ui.frame==std::vector<int>({11,12})&&ui.next==std::vector<int>({21,22})&&ui.textures==std::vector<int>({31}));
 C(world_resets==1&&actor_resets==1&&app.shadow_queue.empty()&&app.effect_queue.empty()&&app.groups.empty()&&app.world_pixels.empty());
 C(app.frame_building&&!app.building_scene&&!app.frame_fade_seen&&app.surface_kind==1);
 C(app.queued_pixels==std::vector<int>({90,91})&&app.display_pending&&app.pending_scene);
 C(app.pending_mc_serial==17&&app.pending_fade_serial==19&&app.prepared_scene_serial==23&&app.presented_scene==29);
 C(!gh_render_reset_current_build(app)&&app.queued_pixels.size()==2&&app.pending_scene);
 app.actor_queue=nullptr;C(gh_render_reset_current_build(app)==GH_ID_ARGUMENT&&world_resets==2);
 std::puts("PASS shared native builder reset: live flush refusal, current queues cleared, completed planes/pending presentation/scene/serials/cache preserved; no device");return 0;
}
