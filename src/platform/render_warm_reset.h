#ifndef GH_RENDER_WARM_RESET_H
#define GH_RENDER_WARM_RESET_H
#include "mc_renderer.h"
#include "static_world_queue.h"
#include "actor_world_queue.h"
/* Native current-build ownership only. The independently owned completed
 * frame/next planes, texture caches and presentation serials are untouched. */
template<class Builder> gh_id_error gh_render_reset_ui_builder(Builder &r)
{
 if(r.flushing)return GH_ID_BUSY;
 r.queued.clear();r.status={};r.begun=true;r.queue_failed=false;
 return GH_ID_OK;
}
/* NativeApp's single mutable packet builder is distinct from queued_pixels,
 * display_pending and pending_scene/serials: those are the previous parity's
 * completed flat image. Never erase them or infer a DMA/present completion. */
template<class App> gh_id_error gh_render_reset_current_build(App &app)
{
 if(!app.renderer||!app.world_queue||!app.actor_queue)return GH_ID_ARGUMENT;
 gh_id_error e=gh_mc_renderer_warm_reset(app.renderer);if(e)return e;
 gh_static_world_queue_reset(app.world_queue);gh_actor_world_queue_reset(app.actor_queue);
 app.shadow_queue.clear();app.effect_queue.clear();app.groups.clear();app.world_pixels.clear();
 app.frame_fade_seen=false;app.frame_building=true;app.building_scene=false;app.surface_kind=1;
 return GH_ID_OK;
}
#endif
