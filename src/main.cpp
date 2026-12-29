#include "platform/render_warm_reset.h"
/* Native execution driver. Unrecovered original consumers remain explicit
 * frontiers; reaching one never means the game has finished or is playable. */
#include "platform/startup_host.h"
#ifdef GH_NATIVE_STARTUP_QA
#include "platform/startup_qa_game_over.h"
#include "platform/startup_qa_title_audio_hold.h"
#include "platform/startup_qa_draw_skip.h"
#include "platform/startup_qa_capture_scenes.h"
#include "platform/startup_qa_warp_trace.h"
#include "platform/startup_qa_world_draw_trace.h"
#include "platform/startup_qa_actor_draw_trace.h"
#ifdef GH_NATIVE_STARTUP_QA
#include "platform/startup_qa_tick_cap.h"
#endif
#include "platform/startup_qa_r100_pad_tape.h"
#include "platform/startup_qa_r102_walk.h"
#include "platform/startup_qa_r102_punch.h"
#include "platform/startup_qa_repeat_square.h"
#include "platform/startup_qa_title.h"
#include "platform/startup_qa_raw_pad_tape.h"
#include "platform/startup_qa_peripheral_input.h"
#include "platform/startup_qa_save_map_continue.h"
#endif
#include "platform/window_host.h"
#include "platform/mc_renderer.h"
#include "platform/ui_fade_renderer.h"
#include "platform/model_renderer.h"
#include "platform/native_effect_sprite.h"
#include "core/game_r007_background.h"
#include "platform/native_stage_timing.h"
#include "platform/native_enemy_observation_trace.h"
#include "platform/static_world_queue.h"
#include "platform/shadow_world_packet.h"
#include "platform/actor_world_queue.h"
#include "platform/effect_postprocess_reference.h"
#include "core/ui_order.h"
#include "platform/windows_utf8_argument.h"
#ifndef GH_NATIVE_STARTUP_QA
#include "platform/native_launch_paths.h"
#endif
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <memory>
#include <vector>
#include <string>
#include <utility>

struct ShadowEntry {gh_shadow_world_packet packet;const gh_stage_material *material;};
struct QueuedEffect {
    gh_effect_trans_packet packet;
    std::vector<gh_effect_trans_vertex> triangles;
#ifdef GH_NATIVE_STARTUP_QA
    size_t qa_ot_rank=0; bool qa_ot_known=false;
#endif
};
struct NativeApp {
    NativeStageTiming timing;
#ifdef GH_NATIVE_STARTUP_QA
    // A diagnostic interval owns no scene pixels. Let the host issue every
    // command, but avoid expanding vertex batches that will never be drawn.
    bool qa_skip_geometry=false;
    GhQaWarpTrace warp_trace{std::getenv("GODHAND_QA_WARP_TRACE_SCENES")};
    GhQaActorDrawTrace actor_draw_trace{std::getenv("GODHAND_QA_ACTOR_DRAW_TRACE")};
    GhQaWorldDrawTrace world_draw_trace{std::getenv("GODHAND_QA_WORLD_DRAW_SCENE")};
    uint64_t queued_pixels_tick=0;
    bool qa_trail_wide_depth=false;
#endif
    gh_startup_host *host=nullptr;
    gh_window_host *window=nullptr;
    gh_mc_renderer *renderer=nullptr;
    const gh_screen_textures *screen_textures=nullptr;
    gh_model_renderer *world_renderer=nullptr;
    gh_static_world_queue *world_queue=nullptr;
    gh_actor_world_queue *actor_queue=nullptr;
    gh_startup_snapshot snapshot={};
    gh_native_input_snapshot peripheral_latest={};uint64_t peripheral_latest_tick=0;
    bool trace_peripheral=false;
    std::vector<unsigned char> elf;
    std::vector<unsigned char> queued_pixels;
    std::vector<unsigned char> world_pixels;
    std::vector<gh_ui_order_group> groups;
    std::vector<ShadowEntry> shadow_queue;
    std::vector<QueuedEffect> effect_queue;
    bool frame_building=false,display_pending=false,building_scene=false,pending_scene=false;
    uint64_t prepared_mc_serial=0,pending_mc_serial=0,pending_fade_serial=0;
    uint64_t prepared_scene_serial=0,presented_scene=0;
    uint64_t resource_epoch=0,frame_serial=0,presented_mc=0,presented_movie=0;
    uint64_t scene_resource_epoch=0;
    uint64_t presented_fade_serial=0;
    uint32_t display_base0_rgb=0;
    bool display_base0_known=false;
    uint64_t last_sprite_scene=0, last_sprite_clamp=0;
    // Only a successful adjacent scene can supply persistent context1 TEX1.
    uint64_t last_tex1_scene=0,last_tex1_value=0;

    unsigned surface_kind=0; /*1=actual UI512448,2=Movie640448*/
    gh_window_error window_error=GH_WINDOW_OK;
    gh_model_gpu_error world_gpu_error=GH_MODEL_GPU_OK;
    uint32_t world_frontier=0,world_vu_pc=0;
    uint64_t world_packets=0,effect_post_packets=0,effect_sprite_packets=0;
    gh_effect_post_status effect_post_error=GH_EFFECT_POST_OK;
    gh_fade_draw frame_fade={};bool frame_fade_seen=false;
};
static gh_display_field_status sample_desktop_field(void *context,uint64_t tick,int16_t inter,
 gh_display_field_sample *out)
{
 auto &app=*static_cast<NativeApp*>(context);(void)tick;(void)inter;
 if(!app.window)return GH_FIELD_UNAVAILABLE;
 const uintptr_t hwnd=gh_window_native_handle(app.window);
 return hwnd?gh_display_field_wait(hwnd,out):GH_FIELD_UNAVAILABLE;
}
static gh_input_poll_status live_peripheral_input(void *context,uint64_t tick,uint64_t ordinal,
 const gh_boot_work *work,gh_native_input_snapshot *out)
{
 auto &app=*static_cast<NativeApp*>(context);gh_native_gamepad_sample physical={};
 app.window_error=gh_window_poll_device_observe(app.window,work,out,&physical);
 if(app.window_error==GH_WINDOW_CLOSED)return GH_INPUT_POLL_CLOSED;
 if(app.window_error!=GH_WINDOW_OK)return GH_INPUT_POLL_FAILED;
 app.peripheral_latest=*out;app.peripheral_latest_tick=tick;
 if(app.trace_peripheral)std::fprintf(stderr,
  "NATIVE_PERIPHERAL_INPUT {\"tick\":%llu,\"ordinal\":%llu,\"input\":{\"synthetic\":false,\"focused\":%d,\"connected\":%d,"
  "\"held\":%u,\"pressed\":%u,\"released\":%u,\"analog_valid\":%u,\"digital\":%u,\"wire\":[%u,%u,%u,%u],\"axes\":[%d,%d,%d,%d]},"
  "\"physical_gamepad\":[%u,%d,%d,%d,%d,%u,%u,%u]}\n",
  (unsigned long long)tick,(unsigned long long)ordinal,out->focused,out->connected,
  out->raw_held,out->raw_pressed,out->raw_released,(unsigned)out->analog_valid,out->analog.digital_raw,
  (unsigned)out->analog.wire[0],(unsigned)out->analog.wire[1],(unsigned)out->analog.wire[2],(unsigned)out->analog.wire[3],
  (int)out->analog.axes[0],(int)out->analog.axes[1],(int)out->analog.axes[2],(int)out->analog.axes[3],
  (unsigned)physical.buttons,(int)physical.left_x,(int)physical.left_y,(int)physical.right_x,
  (int)physical.right_y,(unsigned)physical.left_trigger,(unsigned)physical.right_trigger,(unsigned)physical.connected);
 return GH_INPUT_POLL_OK;
}
static constexpr uint64_t world_identity=UINT64_C(1)<<63;
static constexpr uint64_t shadow_identity=UINT64_C(1)<<62;
static constexpr uint64_t actor_identity=UINT64_C(1)<<61;
static constexpr uint64_t effect_identity=UINT64_C(1)<<60;
static gh_id_error initialize_display(void *opaque,const gh_screen_textures *table,uint32_t *frontier)
{
 if(!opaque||!frontier)return GH_ID_ARGUMENT;
 if(gh_screen_textures_validate_native(table)){*frontier=0x30cf10;return GH_ID_UNSUPPORTED;}
 auto &app=*(NativeApp*)opaque;
 if(!app.renderer){*frontier=0x30cf10;return GH_ID_ARGUMENT;}
 /* Register the descriptors before the first frame. The first world draw
  * creates its own renderer once a command actually needs a world surface. */
 app.screen_textures=table;*frontier=0;return GH_ID_OK;
}
static gh_id_error reset_render_warm(void *opaque,const gh_host_render_reset_request *request,uint32_t *frontier)
{
 if(!opaque||!request||!frontier||request->build_parity!=(request->frame_counter&1u))return GH_ID_ARGUMENT;
 *frontier=0;
 return gh_render_reset_current_build(*(NativeApp*)opaque);
}
static gh_id_error begin_mc(void *opaque)
{
    auto &app=*(NativeApp*)opaque;gh_startup_snapshot s={};
    if(gh_startup_host_snapshot(app.host,&s)!=GH_HOST_OK)return GH_ID_ARGUMENT;
    if(s.mc_ui_epoch!=app.resource_epoch){gh_mc_renderer_reset_resources(app.renderer);app.resource_epoch=s.mc_ui_epoch;}
    gh_mc_renderer_begin(app.renderer);gh_static_world_queue_reset(app.world_queue);gh_actor_world_queue_reset(app.actor_queue);app.shadow_queue.clear();app.effect_queue.clear();app.groups.clear();app.world_pixels.clear();app.frame_fade_seen=false;app.frame_building=true;app.building_scene=false;app.surface_kind=1;return GH_ID_OK;
}
static gh_id_error begin_scene(void *opaque,uint32_t *)
{
    auto &app=*(NativeApp*)opaque;gh_startup_snapshot s={};
    if(gh_startup_host_snapshot(app.host,&s)!=GH_HOST_OK)return GH_ID_ARGUMENT;
    if(s.mc_ui_epoch!=app.resource_epoch||s.ui_resource_epoch!=app.scene_resource_epoch){
        gh_mc_renderer_reset_resources(app.renderer);gh_model_renderer_reset_resources(app.world_renderer);app.resource_epoch=s.mc_ui_epoch;app.scene_resource_epoch=s.ui_resource_epoch;}
    gh_mc_renderer_begin(app.renderer);gh_static_world_queue_reset(app.world_queue);gh_actor_world_queue_reset(app.actor_queue);app.shadow_queue.clear();app.effect_queue.clear();app.groups.clear();app.world_pixels.clear();app.frame_fade_seen=false;app.frame_building=true;app.building_scene=true;app.surface_kind=1;return GH_ID_OK;
}
#ifdef GH_NATIVE_STARTUP_QA
static void qa_float_bits(const char *name,const float *values,size_t count)
{
    std::fprintf(stderr,",\"%s\":[",name);
    for(size_t i=0;i<count;i++){uint32_t bits;std::memcpy(&bits,values+i,4);std::fprintf(stderr,"%s\"%08X\"",i?",":"",bits);}
    std::fprintf(stderr,"]");
}
static void qa_static_failure(const gh_object_static_command *command)
{
    if(!command->object)return;
    const auto &d=command->object->descriptor;
    // Private runtime constants only; source assets remain on the user's disc.
    std::fprintf(stderr,"QA_STATIC_INPUT {\"object_index\":%llu,\"handle\":%u,\"program\":%u,\"script_index\":%u,\"mesh_index\":%u,\"node_flags\":\"%08X\",\"streams\":%u",
        (unsigned long long)command->object_index,command->handle,command->selected_program,d.script_index,d.mesh_index,d.node_flags,command->material_count);
    qa_float_bits("screen_bits",command->packet.inputs.screen_matrix,16);
    qa_float_bits("clip_bits",command->packet.inputs.clip_matrix,16);
    qa_float_bits("projection_bits",command->packet.projection,16);
    qa_float_bits("uv_offset_bits",command->packet.inputs.uv_offset,2);
    qa_float_bits("color_scale_bits",command->packet.inputs.color_scale,4);
    qa_float_bits("fog_bits",command->packet.inputs.fog,2);
    std::fprintf(stderr,"}\n");
}
template<class Packet>
static void qa_model_gpu_packet(const Packet &p,const gh_model_draw_state &s)
{
    std::fprintf(stderr,",\"triangles\":%llu,\"vertex_count\":%llu,\"test\":\"%016llX\",\"alpha\":\"%016llX\",\"tex1\":\"%016llX\",\"clamp\":\"%016llX\",\"frame_mask\":\"%08X\",\"primitive\":%u,\"texture_function\":%u,\"offset_x\":%u,\"offset_y\":%u,\"fog_rgb\":%u,\"texture_width\":%u,\"texture_height\":%u,\"texture_psm\":%u,\"indices\":[",
        (unsigned long long)p.triangles,(unsigned long long)p.vertex_count,
        (unsigned long long)s.test,(unsigned long long)s.alpha,(unsigned long long)s.tex1,(unsigned long long)s.clamp,s.frame_mask,s.primitive,s.texture_function,s.xy_offset_x16,s.xy_offset_y16,s.fog_rgb,
        p.material?p.material->width:1,p.material?p.material->height:1,p.material?p.material->psm:0);
    for(size_t i=0;i<p.triangles*3;i++)std::fprintf(stderr,"%s%u",i?",":"",p.indices[i]);
    std::fprintf(stderr,"],\"vertices\":[");
    for(size_t i=0;i<p.vertex_count;i++){
        const auto &v=p.vertices[i];uint32_t q[3];std::memcpy(q,v.stq,12);
        std::fprintf(stderr,"%s{\"stq_bits\":[\"%08X\",\"%08X\",\"%08X\"],\"rgba\":[%u,%u,%u,%u],\"xyz_fixed4\":[%d,%d,%d],\"fog_fixed4\":%u,\"control\":%u,\"clip\":%u,\"adc\":%u}",
            i?",":"",q[0],q[1],q[2],v.rgba[0],v.rgba[1],v.rgba[2],v.rgba[3],v.xyz_fixed4[0],v.xyz_fixed4[1],v.xyz_fixed4[2],v.fog_fixed4,v.raw_control,v.clip_flags,v.adc);
    }
    std::fprintf(stderr,"]}\n");
}
static void qa_actor_gpu_failure(const gh_actor_world_group &g,const gh_actor_world_packet &p,const gh_model_draw_state &s)
{
    std::fprintf(stderr,"QA_ACTOR_GPU_INPUT {\"node_index\":%llu,\"program\":%u,\"bank\":%u,\"depth\":%u,\"tex0\":\"%016llX\"",
        (unsigned long long)g.command.node_index,g.command.selected_program,g.command.bank,g.command.depth,(unsigned long long)p.tex0);
    qa_model_gpu_packet(p,s);
}
static void qa_static_gpu_failure(const gh_static_world_group &g,const gh_static_world_packet &p,const gh_model_draw_state &s)
{
    std::fprintf(stderr,"QA_STATIC_GPU_INPUT {\"object_index\":%llu,\"handle\":%u,\"program\":%u,\"bank\":%u,\"depth\":%u,\"substream\":%llu,\"batch\":%llu,\"material_index\":%u,\"samples_display_base0\":%u",
        (unsigned long long)g.command.object_index,g.command.handle,g.command.selected_program,g.command.bank,g.command.depth,
        (unsigned long long)p.substream,(unsigned long long)p.batch,p.material_index,p.samples_display_base0);
    qa_model_gpu_packet(p,s);
}
#endif
static gh_object_step_status queue_world(void *opaque,const gh_object_static_command *command,uint32_t *frontier)
{
    auto &app=*(NativeApp*)opaque;
    if(!command||!app.frame_building||!app.building_scene)return GH_OBJSTEP_ARGUMENT;
#ifdef GH_NATIVE_STARTUP_QA
    if(app.qa_skip_geometry)return GH_OBJSTEP_OK;
#endif
    try {
        app.groups.reserve(app.groups.size()+1);size_t index=0;gh_static_transform_frontier f={};
        gh_static_world_status e=gh_static_world_queue_append(app.world_queue,command,&index,&f);
        if(e){
#ifdef GH_NATIVE_STARTUP_QA
            qa_static_failure(command);
#endif
            app.world_frontier=f.ee_entry;app.world_vu_pc=f.vu_byte_pc;if(frontier)*frontier=f.ee_entry;return e==GH_WORLD_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;}
        app.groups.push_back({command->bank,command->depth,world_identity|index});return GH_OBJSTEP_OK;
    }catch(const std::bad_alloc&){return GH_OBJSTEP_CALLEE;}
}
static gh_actor_model_status queue_shadow(void *opaque,const gh_shadow_group *group,uint32_t *frontier)
{
    auto &app=*(NativeApp*)opaque;
    if(!group||!app.frame_building||!app.building_scene)return GH_ACTOR_MODEL_ARGUMENT;
    try {
        app.groups.reserve(app.groups.size()+1);app.shadow_queue.reserve(app.shadow_queue.size()+1);
        ShadowEntry entry={};uint32_t f=0;
        gh_shadow_packet_status e=gh_shadow_world_packet_capture(group,&entry.packet,&f);
        if(e){app.world_frontier=f;if(frontier)*frontier=f;return e==GH_SHADOW_PACKET_UNSUPPORTED?GH_ACTOR_MODEL_UNSUPPORTED:GH_ACTOR_MODEL_ARGUMENT;}
        if(gh_startup_host_resolve_tex0(app.host,group->tex0,&entry.material)!=GH_HOST_OK){app.world_frontier=0x151368;if(frontier)*frontier=0x151368;return GH_ACTOR_MODEL_UNSUPPORTED;}
        size_t index=app.shadow_queue.size();app.shadow_queue.push_back(entry);
        app.groups.push_back({group->bank,group->depth,world_identity|shadow_identity|index});return GH_ACTOR_MODEL_OK;
    }catch(const std::bad_alloc&){return GH_ACTOR_MODEL_MEMORY;}
}
static gh_actor_model_status queue_actor(void *opaque,const gh_actor_draw_command *command,uint32_t *frontier)
{
    auto &app=*(NativeApp*)opaque;
    if(!command||!app.frame_building||!app.building_scene)return GH_ACTOR_MODEL_ARGUMENT;
#ifdef GH_NATIVE_STARTUP_QA
    if(app.qa_skip_geometry)return GH_ACTOR_MODEL_OK;
#endif
    try {
        app.groups.reserve(app.groups.size()+1);size_t index=0;gh_static_transform_frontier f={};
        gh_actor_world_status e=gh_actor_world_queue_append(app.actor_queue,command,&index,&f);
        if(e){app.world_frontier=f.ee_entry;app.world_vu_pc=f.vu_byte_pc;if(frontier)*frontier=f.ee_entry;return e==GH_ACTOR_WORLD_UNSUPPORTED?GH_ACTOR_MODEL_UNSUPPORTED:GH_ACTOR_MODEL_BOUNDS;}
        app.groups.push_back({command->bank,command->depth,world_identity|actor_identity|index});return GH_ACTOR_MODEL_OK;
    }catch(const std::bad_alloc&){return GH_ACTOR_MODEL_MEMORY;}
}
static gh_effect_status queue_effect(void *opaque,const gh_effect_trans_packet *packet)
{
    auto &app=*(NativeApp*)opaque;
    if(!packet||!app.frame_building||!app.building_scene)return GH_EFFECT_ARGUMENT;
    try {
        // Reserve both before publishing either; retry owns one packet.
        app.groups.reserve(app.groups.size()+1);
        app.effect_queue.reserve(app.effect_queue.size()+1);
        size_t index=app.effect_queue.size();
        QueuedEffect item{*packet,{}};
        if(packet->triangle_vertices){
            if(!packet->triangles||packet->triangle_vertices>744||packet->triangle_vertices%3)
                return GH_EFFECT_ARGUMENT;
            item.triangles.assign(packet->triangles,packet->triangles+packet->triangle_vertices);
            item.packet.triangles=item.triangles.data();
        }
        app.effect_queue.push_back(std::move(item));
        app.groups.push_back({packet->order.bank,packet->order.depth,world_identity|effect_identity|index});
        return GH_EFFECT_OK;
    }catch(const std::bad_alloc&){return GH_EFFECT_BOUNDS;}
}
static gh_id_error draw_mc(void *opaque,const gh_id_draw_job *job)
{
    auto &app=*(NativeApp*)opaque;gh_startup_snapshot s={};
    if(gh_startup_host_snapshot(app.host,&s)!=GH_HOST_OK)return GH_ID_ARGUMENT;
    gh_id_render_view view={s.font,s.menu,s.id,s.mc_ui,s.mc_messages};gh_ui_ot_tag tags[10];size_t count=0;
    gh_id_error error=gh_mc_renderer_queue_view_groups(app.renderer,&view,job,tags,10,&count);
    if(error==GH_ID_OK){try {for(size_t i=0;i<count;++i)app.groups.push_back({tags[i].bank,(uint32_t)tags[i].depth,(uint64_t)tags[i].index});}
        catch(const std::bad_alloc&){return GH_ID_MEMORY;}}
    return error;
}
static gh_id_error queue_scene_id(void *opaque,const gh_id_base *base,const gh_id_draw_job *job,
    const gh_packed_message_state *messages,uint16_t chapter_message,uint32_t *frontier)
{
    auto &app=*(NativeApp*)opaque;gh_startup_snapshot s={};
    if(gh_startup_host_snapshot(app.host,&s)!=GH_HOST_OK)return GH_ID_ARGUMENT;
    gh_id_render_view view={s.font,s.menu,s.id,base,messages};gh_ui_ot_tag tags[10];size_t count=0;
    gh_id_error error=messages?
        gh_mc_renderer_queue_view_groups_with_chapter(app.renderer,&view,job,chapter_message,tags,10,&count):
        s.id_vertex_z_known?
        gh_mc_renderer_queue_view_groups_at_z(app.renderer,&view,job,tags,10,&count,s.id_vertex_z):
        gh_mc_renderer_queue_view_groups(app.renderer,&view,job,tags,10,&count);
    if(error==GH_ID_OK){try {for(size_t i=0;i<count;++i)app.groups.push_back({tags[i].bank,(uint32_t)tags[i].depth,(uint64_t)tags[i].index});}
        catch(const std::bad_alloc&){return GH_ID_MEMORY;}}
    else if(frontier){gh_mc_render_status status={};gh_mc_renderer_inspect(app.renderer,&status);*frontier=status.frontier?status.frontier:job->consumer_address;}
    return error;
}
static gh_id_error draw_scene(void *opaque,const gh_id_base *base,const gh_id_draw_job *job,uint32_t *frontier)
{
    return queue_scene_id(opaque,base,job,nullptr,0,frontier);
}
static gh_id_error draw_fan(void *opaque,const gh_cockpit_fan *fan,uint32_t *frontier)
{
    auto &app=*(NativeApp*)opaque;gh_ui_ot_tag tag={};
    gh_id_error error=gh_mc_renderer_queue_fan(app.renderer,fan,&tag);
    if(error==GH_ID_OK){try {app.groups.push_back({tag.bank,(uint32_t)tag.depth,(uint64_t)tag.index});}
        catch(const std::bad_alloc&){return GH_ID_MEMORY;}}
    else if(frontier)*frontier=0x15c410;return error;
}
static gh_id_error draw_radar(void *opaque,const gh_cockpit_radar_quad *quad,uint32_t *frontier)
{
    auto &app=*(NativeApp*)opaque;
    if(!app.frame_building||!app.building_scene)return GH_ID_ARGUMENT;
    if(frontier)*frontier=0x15bcf0;
    try {
        app.groups.reserve(app.groups.size()+1);
        gh_ui_ot_tag tag={};
        gh_id_error error=gh_mc_renderer_queue_radar(app.renderer,quad,&tag);
        if(error)return error;
        app.groups.push_back({tag.bank,(uint32_t)tag.depth,(uint64_t)tag.index});
        if(frontier)*frontier=0;
        return GH_ID_OK;
    }catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
static gh_id_error draw_cover(void *opaque,const gh_child_cover_quad *quad,uint32_t *frontier)
{
    auto &app=*(NativeApp*)opaque;gh_ui_ot_tag tag={};
    gh_id_error error=gh_mc_renderer_queue_cover(app.renderer,quad,&tag);
    if(error==GH_ID_OK){try {app.groups.push_back({tag.bank,(uint32_t)tag.depth,(uint64_t)tag.index});}
        catch(const std::bad_alloc&){return GH_ID_MEMORY;}}
    else if(frontier)*frontier=0x15b880;return error;
}
static gh_scene_ui_status draw_scene_message(void *opaque,const gh_scene_message_glyph_pair *pair,uint32_t *frontier)
{
    auto &app=*(NativeApp*)opaque;
    if(!app.frame_building||!app.building_scene)return GH_SCENE_UI_ARGUMENT;
    try{
        if(pair&&pair->panel_count){
            app.groups.reserve(app.groups.size()+pair->panel_count);
            gh_ui_ot_tag panel[10]={};
            const gh_id_error status=gh_mc_renderer_queue_caption_panel(app.renderer,pair,panel);
            if(status){*frontier=0x15d168;return GH_SCENE_UI_UNSUPPORTED;}
            for(const auto &tag:panel)app.groups.push_back({tag.bank,static_cast<uint32_t>(tag.depth),tag.index});
            *frontier=0;
            return GH_SCENE_UI_OK;
        }
        app.groups.reserve(app.groups.size()+2);
        gh_ui_ot_tag tags[2]={};
        gh_id_error status=gh_mc_renderer_queue_message(app.renderer,pair,tags);
        if(status){
            *frontier=0x2a5930;
            return status==GH_ID_MEMORY||status==GH_ID_CAPACITY?GH_SCENE_UI_BOUNDS:GH_SCENE_UI_UNSUPPORTED;
        }
        for(const auto &tag:tags)app.groups.push_back({tag.bank,(uint32_t)tag.depth,(uint64_t)tag.index});
        *frontier=0;
        return GH_SCENE_UI_OK;
    }catch(const std::bad_alloc&){return GH_SCENE_UI_BOUNDS;}
}
static gh_id_error post_mc(void *,uint16_t message)
{
    std::fprintf(stderr,"Unrecovered original ID postMessage %04X\n",message);
    return GH_ID_UNSUPPORTED;
}
static int suspend_movie_output(void *opaque,int paused)
{
    auto &app=*(NativeApp*)opaque;
    const gh_host_error error=gh_startup_host_set_movie_paused(app.host,paused);
    if(error!=GH_HOST_OK){
        (void)gh_startup_host_snapshot(app.host,&app.snapshot);
        std::fprintf(stderr,"Movie output suspension failed: %u\n",(unsigned)error);
        return 0;
    }
    return 1;
}
static int present_movie(void *opaque,const unsigned char *rgba,size_t bytes,unsigned width,unsigned height,uint64_t)
{
    auto &app=*(NativeApp*)opaque;
    app.window_error=app.timing.measure(NativeStageTiming::MoviePresent,[&]{return gh_window_present_when_ready(app.window,rgba,bytes,width,height,4,3);});
    if(app.window_error!=GH_WINDOW_OK)return 0;
    app.surface_kind=2;++app.presented_movie;return 1;
}
static gh_id_error draw_fade(void *opaque,const gh_fade_draw *draw)
{
    auto &app=*(NativeApp*)opaque;
    if(!draw||app.surface_kind!=1||!app.frame_building)return GH_ID_UNSUPPORTED;
    gh_startup_snapshot s={};if(gh_startup_host_snapshot(app.host,&s)!=GH_HOST_OK)return GH_ID_ARGUMENT;
    const gh_display_state *display=s.display;float aspect=0;
    if(!app.screen_textures||gh_screen_textures_validate_native(app.screen_textures)||!display||!display->initialized||display->screen_width!=app.screen_textures->slot[0].width||display->screen_lines!=app.screen_textures->slot[0].height)return GH_ID_UNSUPPORTED;
    std::memcpy(&aspect,&display->pixel_aspect_bits,4);
    gh_ui_fade_context context={512,448,display->gs_y_origin,aspect,1,1,0,0,0};gh_ui_ot_tag tag={};
    gh_id_error error=gh_mc_renderer_queue_fade(app.renderer,draw,&context,&tag);
    if(error==GH_ID_OK){app.frame_fade=*draw;app.frame_fade_seen=true;}
    if(error==GH_ID_OK){try {app.groups.push_back({tag.bank,(uint32_t)tag.depth,(uint64_t)tag.index});}
        catch(const std::bad_alloc&){return GH_ID_MEMORY;}}
    return error;
}
// One context-1 sampler at this part of the original OT. UI writes are
// accounted for explicitly; unknown commands and skipped scenes break proof.
struct WorldSampler {
    uint64_t tex1=0,clamp=0;
    bool tex1_known=false,clamp_known=false;
    void write_tex1(uint64_t t){tex1=t;tex1_known=true;}
    void write(uint64_t t,uint64_t c){write_tex1(t);clamp=c;clamp_known=true;}
    bool known()const{return tex1_known&&clamp_known;}
};
struct PostFrame {
    std::vector<uint8_t> pixels[4];
    std::vector<uint8_t> warp_capture;
    std::vector<uint8_t> display_copy;
    uint32_t capture_serial=0,capture_slot=0;
    int capture_first_row_known=0;
    gh_effect_post_context context={};
    unsigned cleared=0;
    void initialize(uint32_t x,uint32_t y){
        if(context.visible_width)return;
        for(unsigned i=0;i<4;i++){
            unsigned w=i?128:512,h=i?128:448;
            pixels[i].resize((size_t)w*h*4);
            context.surfaces[i]={pixels[i].data(),pixels[i].size(),(size_t)w*4,w,h};
        }
        context.xy_offset_x16=x;context.xy_offset_y16=y;
        context.visible_width=512;context.visible_height=448;context.colclamp=1;
    }
};
#ifdef GH_NATIVE_STARTUP_QA
static void report_scene_warp_bounds(const NativeApp &app,const gh_effect_trans_packet &packet,
    uint64_t tex1,uint64_t clamp,const char *stage)
{
    std::fprintf(stderr,"QA_WARP_BOUNDS {\"stage\":\"%s\",\"scene_serial\":%llu,\"slot\":%u,\"serial\":%u,"
        "\"pc\":\"%08X\",\"tex0\":\"%016llX\",\"tex1\":\"%016llX\",\"clamp\":\"%016llX\","
        "\"test\":\"%016llX\",\"alpha\":\"%016llX\",\"zbuf\":\"%016llX\",\"vertices\":[",
        stage,(unsigned long long)app.snapshot.scene_frame_serial,packet.slot,packet.serial,packet.original_callee,
        (unsigned long long)packet.tex0,(unsigned long long)tex1,(unsigned long long)clamp,
        (unsigned long long)packet.test,(unsigned long long)packet.alpha,(unsigned long long)packet.zbuf);
    for(unsigned i=0;i<6;++i){
        const auto &point=packet.quads[0].vertices[i];uint32_t bits[3];
        const float stq[]={point.s,point.t,point.q};
        std::memcpy(bits,stq,sizeof(bits));
        std::fprintf(stderr,"%s{\"xy\":[%d,%d],\"stq_bits\":[\"%08X\",\"%08X\",\"%08X\"],\"z\":%u,\"rgba\":\"%08X\"}",
            i?",":"",point.x12_4,point.y12_4,bits[0],bits[1],bits[2],point.z,point.rgba);
    }
    std::fprintf(stderr,"]}\n");
}
#endif
#ifdef GH_NATIVE_STARTUP_QA
static void trace_warp_source(const NativeApp &app,const gh_effect_trans_packet &packet,
    const unsigned char *source,size_t bytes,bool display_base0,bool ordered)
{
    if(!app.warp_trace.contains(app.snapshot.scene_frame_serial))return;
    size_t index=0;bool found=false;
    for(;index<app.effect_queue.size();++index)if(&app.effect_queue[index].packet==&packet){found=true;break;}
    const auto *entry=found?&app.effect_queue[index]:nullptr;
    std::fprintf(stderr,"QA_WARP_SOURCE {\"tick\":%llu,\"scene\":%llu,\"source_kind\":\"%s\","
        "\"source_scene\":%llu,\"source_mc\":%llu,\"source_tick\":%llu,\"source_bytes\":%zu,"
        "\"source_fnv1a64\":\"%016llX\",\"slot\":%u,\"serial\":%u,\"pc\":\"%08X\","
        "\"effect_index\":%zu,\"ot_known\":%s,\"ot_rank\":%zu,\"ordered_ui\":%s}\n",
        (unsigned long long)app.snapshot.ticks,(unsigned long long)app.snapshot.scene_frame_serial,
        display_base0?"previous-composite-display-base0":"current-world-capture-3c00",
        (unsigned long long)(display_base0?(app.pending_scene?app.prepared_scene_serial:0):app.snapshot.scene_frame_serial),
        (unsigned long long)(display_base0&&!app.pending_scene?app.prepared_mc_serial:0),
        (unsigned long long)(display_base0?app.queued_pixels_tick:app.snapshot.ticks),bytes,
        (unsigned long long)gh_qa_warp_fnv1a64(source,bytes),packet.slot,packet.serial,packet.original_callee,
        index,entry&&entry->qa_ot_known?"true":"false",entry?entry->qa_ot_rank:0,ordered?"true":"false");
    /* Existing packet dump preserves exact screen XY and STQ bit patterns and GS state. */
}
#endif
static gh_id_error consume_scene_warp(NativeApp &app,const gh_effect_trans_packet &packet,
    WorldSampler &sampler,PostFrame &post,uint32_t x,uint32_t y,bool ordered)
{
    if(!sampler.known()||!packet.inherited_sampler)return GH_ID_UNSUPPORTED;
    if(packet.kind==GH_EFFECT_PASS_SCENE_CAPTURE){
        if(packet.writes_clamp||packet.writes_texa||!packet.serial)return GH_ID_UNSUPPORTED;
        post.initialize(x,y);
        post.warp_capture.resize(256*256*4);
        auto &scene=post.pixels[0];
        gh_model_renderer_audit_context(app.world_renderer,app.snapshot.ticks,app.snapshot.scene_frame_serial,"scene-capture",packet.original_callee,(uint32_t)packet.kind,(uint32_t)packet.source,(uint32_t)packet.destination);
        app.world_gpu_error=app.timing.measure(ordered?NativeStageTiming::OrderedReadback:NativeStageTiming::EffectReadback,[&]{
            return gh_model_renderer_readback(app.world_renderer,scene.data(),scene.size(),nullptr,0);});
        if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
        gh_effect_post_surface target={post.warp_capture.data(),post.warp_capture.size(),256*4,256,224};
        const gh_effect_post_sampler state={sampler.tex1,sampler.clamp,1,GH_EFFECT_SAMPLE_NATIVE_SEPARABLE_4BIT};
        uint32_t wrapped_row[256];
        const bool linear=(sampler.tex1&0x20)!=0;
        if(linear&&gh_startup_host_read_scene_wrap_row(app.host,wrapped_row)!=GH_HOST_OK){
            app.effect_post_error=GH_EFFECT_POST_BOUNDS;
            return GH_ID_UNSUPPORTED;
        }
        app.effect_post_error=gh_effect_postprocess_capture_scene(&packet,&state,&post.context.surfaces[0],&target,
            x,y,linear?wrapped_row:nullptr,&post.capture_first_row_known);
        if(app.effect_post_error!=GH_EFFECT_POST_OK)return GH_ID_UNSUPPORTED;
        // 2FA620 leaves the final 32 texture rows untouched. CT24
        // sampling can reach them at the lower edge of a distorted fan.
        if(gh_startup_host_read_warp_tail(app.host,post.warp_capture.data()+256*224*4,256*32*4)!=GH_HOST_OK){
            app.effect_post_error=GH_EFFECT_POST_BOUNDS;
            return GH_ID_UNSUPPORTED;
        }
        post.capture_serial=packet.serial;
        post.capture_slot=packet.slot;
    }else{
        const bool impact=packet.original_callee==0x2e9d48;
        const bool display_base0=packet.source==GH_EFFECT_SURFACE_DISPLAY_BASE0;
        if((!impact&&packet.original_callee!=0x2f02b8)||!packet.serial||!packet.writes_tex0||!packet.writes_texa||packet.texa!=0x80||
           packet.destination!=GH_EFFECT_SURFACE_SCENE_COLOR||packet.quad_count!=1||
           packet.quads[0].vertex_count!=6||!packet.restores_scene_target||
           packet.restore_frame_mask||packet.restore_zbuf!=(impact?0u:0x3a0000f8u)||
           (impact?(!packet.writes_clamp||packet.clamp):packet.writes_clamp)||
           (packet.zbuf!=0x3a0000f8&&packet.zbuf!=UINT64_C(0x13a0000f8)))
            return GH_ID_UNSUPPORTED;
        const uint64_t clamp=impact?packet.clamp:sampler.clamp;
        if(display_base0){
            if(packet.tex0!=UINT64_C(0x2000000664120000)||!app.display_base0_known||clamp){
#ifdef GH_NATIVE_STARTUP_QA
                report_scene_warp_bounds(app,packet,sampler.tex1,clamp,
                    !app.display_base0_known?"unknown_display":clamp?"display_clamp":"display_tex0");
#endif
                return GH_ID_UNSUPPORTED;
            }
        }else if(packet.tex0!=UINT64_C(0x2000000620113c00)||packet.source!=GH_EFFECT_SURFACE_3C00||
                 post.capture_serial!=packet.serial||post.capture_slot!=packet.slot){
#ifdef GH_NATIVE_STARTUP_QA
            report_scene_warp_bounds(app,packet,sampler.tex1,clamp,"capture_pair");
            std::fprintf(stderr,"QA_WARP_CAPTURE_OWNER serial=%u slot=%u\n",post.capture_serial,(unsigned)post.capture_slot);
#endif
            return GH_ID_UNSUPPORTED;
        }
        gh_static_gs_vertex vertices[6]={};
        const bool capture_affine=!display_base0&&!impact;
        const float capture_q=packet.quads[0].vertices[0].q;
        const bool capture_projected=capture_affine&&capture_q!=1.0f;
        for(unsigned i=0;i<6;i++){
            const auto &v=packet.quads[0].vertices[i];
            if(v.u12_4||v.v12_4||
               !gh_native_warp_depth_fixed4(v.z,(display_base0&&!impact)||capture_projected,&vertices[i].xyz_fixed4[2])){
#ifdef GH_NATIVE_STARTUP_QA
                report_scene_warp_bounds(app,packet,sampler.tex1,clamp,"vertex_range");
#endif
                return GH_ID_UNSUPPORTED;
            }
            // The projected display warp samples a 512-row texture. Its
            // renderer supplies the aliased rows and validates perspective Q.
            float sample_s=v.s,sample_t=v.t;
            if(capture_affine){
                if(!gh_native_capture_warp_stq(v.s,v.t,v.q,capture_q,&sample_s,&sample_t))return GH_ID_UNSUPPORTED;
            }else if(impact&&v.q!=1)return GH_ID_UNSUPPORTED;
            vertices[i].stq[0]=sample_s;vertices[i].stq[1]=sample_t;vertices[i].stq[2]=capture_affine?1.0f:v.q;
            vertices[i].xyz_fixed4[0]=v.x12_4;vertices[i].xyz_fixed4[1]=v.y12_4;
            for(unsigned channel=0;channel<4;channel++)vertices[i].rgba[channel]=(v.rgba>>(channel*8))&255;
        }
        const gh_effect_post_sampler source_sampler={sampler.tex1,clamp,1,
            GH_EFFECT_SAMPLE_NATIVE_SEPARABLE_4BIT};
        app.effect_post_error=display_base0&&!impact?GH_EFFECT_POST_OK:
            gh_effect_postprocess_warp_source_known(&packet,&source_sampler,512,448,x,y,
                post.capture_first_row_known,1);
        if(app.effect_post_error!=GH_EFFECT_POST_OK){
#ifdef GH_NATIVE_STARTUP_QA
            report_scene_warp_bounds(app,packet,sampler.tex1,clamp,"sample_bounds");
#endif
            return GH_ID_UNSUPPORTED;
        }
        gh_model_draw_state state={};
        state.test=packet.test;state.alpha=packet.alpha;state.tex1=sampler.tex1;state.clamp=clamp;
        state.primitive=(uint16_t)packet.prim;state.frame_mask=packet.frame_mask;
        state.xy_offset_x16=x;state.xy_offset_y16=y;state.zbuf_psm=58;
        state.z_write=(uint8_t)((packet.zbuf>>32)==0);state.colclamp=state.native_float_reference=1;
#ifdef GH_NATIVE_STARTUP_QA
        if(app.warp_trace.contains(app.snapshot.scene_frame_serial)){
            const auto &source=display_base0?app.queued_pixels:post.warp_capture;
            trace_warp_source(app,packet,source.data(),source.size(),display_base0,ordered);
            report_scene_warp_bounds(app,packet,sampler.tex1,clamp,"source_trace");
        }
#endif
        if(display_base0){
            if(post.display_copy.empty()){
                post.display_copy.resize(512*448*4);
                if(gh_display_copy_base0_surface_0030b870(app.queued_pixels.data(),app.queued_pixels.size(),
                    post.display_copy.data(),post.display_copy.size()))return GH_ID_UNSUPPORTED;
            }
            app.world_gpu_error=gh_model_renderer_draw_display_warp(app.world_renderer,&state,post.display_copy.data(),
                post.display_copy.size(),packet.texa,vertices);
        }else{
            app.world_gpu_error=gh_model_renderer_draw_scene_warp(app.world_renderer,&state,post.warp_capture.data(),
                post.warp_capture.size(),packet.texa,vertices);
            post.capture_serial=0;
        }
        if(app.world_gpu_error!=GH_MODEL_GPU_OK){
#ifdef GH_NATIVE_STARTUP_QA
            report_scene_warp_bounds(app,packet,sampler.tex1,clamp,"gpu_draw");
#endif
            return GH_ID_UNSUPPORTED;
        }
        if(impact){sampler.clamp=clamp;sampler.clamp_known=true;}
    }
    ++app.effect_post_packets;
    app.world_frontier=0;
    return GH_ID_OK;
}
static gh_id_error consume_effect(NativeApp &app,const gh_effect_trans_packet &p,WorldSampler &sampler,
    PostFrame &post,uint32_t x,uint32_t y,uint32_t scene_frame_mask,bool ordered=false)
{
    app.world_frontier=p.original_callee;
    if(p.kind==GH_EFFECT_PASS_SCENE_CAPTURE||p.kind==GH_EFFECT_PASS_SCENE_WARP)
        return consume_scene_warp(app,p,sampler,post,x,y,ordered);
    if(p.kind==GH_EFFECT_PASS_SPRITE){
        // 15BCF0 writes TEX1_1/CLAMP_1 and inherits the scene target.
        // ESP 2FEC38 instead inherits TEX1_1 and restores FRAME/ZBUF.
        const bool marker=p.original_callee==0x15bcf0;
        const bool esp25=p.original_callee==0x2f8f30;
        const bool trail=p.original_callee==0x2ec398||p.original_callee==0x2edf70||esp25;
        const bool wave=p.original_callee==0x2eaf70;
        const bool aura=p.original_callee==0x2e4e70;
        if(!p.writes_clamp||p.clamp||!p.writes_tex0||!gh_native_effect_sprite_primitive(p.original_callee,p.prim)||
            p.source!=GH_EFFECT_SURFACE_MATERIAL||p.destination!=GH_EFFECT_SURFACE_SCENE_COLOR||
            !p.material||p.tex0!=p.material->source_tex0||
            (trail?p.quad_count>GH_EFFECT_TRANS_QUAD_CAPACITY:
                   !(p.quad_count==1||(wave&&p.quad_count&&p.quad_count<=GH_EFFECT_TRANS_QUAD_CAPACITY)||(aura&&!p.quad_count))))
            return GH_ID_UNSUPPORTED;
        if(marker){
            if(!p.inherits_scene_target||!p.writes_tex1||p.tex1!=0x60||p.inherited_sampler||
                (!gh_r007_background_packet(&p)&&(p.order.bank!=6||p.test!=0x5000d))||p.alpha!=UINT64_C(0x8000000044)||
                p.frame_mask||p.zbuf||p.restores_scene_target)
                return GH_ID_UNSUPPORTED;
            sampler.write(p.tex1,p.clamp);
        }else if(wave){
          if (!p.inherits_scene_target || !p.inherited_sampler || p.writes_tex1 ||
              p.restores_scene_target ||
              // 2EAF70 selects ALPHA independently of the screen-space bucket.
              // R806 uses the second atlas blend on a bank 4 wave.
              !((p.order.bank == 4 && p.order.depth == 10 &&
                 (p.alpha == UINT64_C(0x8000000044) || p.alpha == UINT64_C(0x8000000048))) ||
                (p.order.bank == 2 && p.order.depth > 0 && p.order.depth <= 1020 &&
                 (p.alpha == UINT64_C(0x8000000048) || p.alpha == UINT64_C(0x8000000041) ||
                  p.alpha == UINT64_C(0x8000000044)))) ||
              p.test != 0x5000d || p.frame_mask || p.zbuf != UINT64_C(0x13a0000f8) ||
              p.restore_zbuf != 0x3a0000f8)
            return GH_ID_UNSUPPORTED;
          sampler.clamp = p.clamp;
          sampler.clamp_known = true;
        }else{
            if(!p.inherited_sampler||p.inherits_scene_target||p.writes_tex1||
                !p.restores_scene_target||p.restore_frame_mask)
                return GH_ID_UNSUPPORTED;
            if (esp25) {
              if (p.quad_count > 8 || p.prim != 0x5b ||
                  !((p.order.bank == 2 && p.order.depth >= 1 && p.order.depth <= 1020) ||
                    (p.order.bank == 4 && p.order.depth == 10)) ||
                  (p.frame_mask && p.frame_mask != 0xff000000u) ||
                  (p.test != 0x5000c && p.test != 0x3000c) || p.restore_zbuf != 0x0a0000f8 ||
                  p.zbuf != UINT64_C(0x10a0000f8))
                return GH_ID_UNSUPPORTED;
            } else if (trail) {
              if ((p.order.bank != 2 && p.order.bank != 3) ||
                  (p.frame_mask && p.frame_mask != 0xff000000u) ||
                  (p.test != 0x5000d && p.test != 0x3000d) || p.restore_zbuf != 0x0a0000f8 ||
                  (p.zbuf != 0x0a0000f8 && p.zbuf != UINT64_C(0x10a0000f8)))
                return GH_ID_UNSUPPORTED;
            } else if (aura) {
              if (p.order.bank != 2 || p.frame_mask || p.alpha != UINT64_C(0x8000000048) ||
                  (p.test != 0x5000c && p.test != 0x3000c) || p.restore_zbuf != 0x0a0000f8 ||
                  (p.zbuf != 0x0a0000f8 && p.zbuf != UINT64_C(0x10a0000f8)))
                return GH_ID_UNSUPPORTED;
            } else if (p.restore_zbuf != 0x3a0000f8 ||
                       (p.zbuf != 0x3a0000f8 && p.zbuf != UINT64_C(0x13a0000f8))) {
              return GH_ID_UNSUPPORTED;
            }
            sampler.clamp=p.clamp;sampler.clamp_known=true;
        }
        if(!sampler.known())return GH_ID_UNSUPPORTED;
        gh_model_draw_state state={};state.test=p.test;state.alpha=p.alpha;
        state.tex1=sampler.tex1;state.clamp=sampler.clamp;state.primitive=(uint16_t)p.prim;
        state.xy_offset_x16=x;state.xy_offset_y16=y;state.frame_mask=marker||wave?scene_frame_mask:p.frame_mask;
        state.texture_function=(uint8_t)((p.tex0>>35)&3);
        state.zbuf_psm=58;state.z_write=(uint8_t)((p.zbuf>>32)==0);state.colclamp=state.native_float_reference=1;
        if(aura){
            if(!p.triangles||!p.triangle_vertices||p.triangle_vertices>744||p.triangle_vertices%3)
                return GH_ID_UNSUPPORTED;
            gh_static_gs_vertex vertices[744];
            uint32_t indices[744];
            for(unsigned i=0;i<p.triangle_vertices;++i){
                const auto &v=p.triangles[i];
                if(v.q!=1||v.z>65535||v.u12_4||v.v12_4)return GH_ID_UNSUPPORTED;
                auto &out=vertices[i];out={};
                out.stq[0]=v.s;out.stq[1]=v.t;out.stq[2]=v.q;
                out.xyz_fixed4[0]=v.x12_4;out.xyz_fixed4[1]=v.y12_4;out.xyz_fixed4[2]=(int32_t)(v.z<<4);
                for(unsigned c=0;c<4;++c)out.rgba[c]=(v.rgba>>(8*c))&255;
                indices[i]=i;
            }
            uint32_t texture=0;
            app.world_gpu_error=gh_model_renderer_upload(app.world_renderer,p.material,&texture);
            if(app.world_gpu_error==GH_MODEL_GPU_OK)
                app.world_gpu_error=gh_model_renderer_draw(app.world_renderer,&state,texture,vertices,
                    p.triangle_vertices,indices,p.triangle_vertices);
            if(app.world_gpu_error!=GH_MODEL_GPU_OK){
#ifdef GH_NATIVE_STARTUP_QA
                float max_st=0;
                for(unsigned i=0;i<p.triangle_vertices;++i)
                    for(unsigned k=0;k<2;++k){
                        const float coord=vertices[i].stq[k];
                        if(!(coord>=-max_st&&coord<=max_st))max_st=coord<0?-coord:coord;
                    }
                std::fprintf(stderr,"QA_AURA_FAILURE stage=%s vertices=%u texture=%ux%u psm=%u tcc=%u tfx=%u tex0=%llX tex1=%llX max_st=%g\n",
                    texture?"draw":"upload",(unsigned)p.triangle_vertices,(unsigned)p.material->width,
                    (unsigned)p.material->height,(unsigned)p.material->psm,(unsigned)p.material->draw_tcc,
                    (unsigned)p.material->draw_tfx,(unsigned long long)p.tex0,(unsigned long long)state.tex1,max_st);
#endif
                return GH_ID_UNSUPPORTED;
            }
            ++app.effect_sprite_packets;app.world_frontier=0;return GH_ID_OK;
        }
        if(trail){
            if(p.quad_count){
                gh_static_gs_vertex vertices[GH_EFFECT_TRANS_TRAIL_VERTEX_CAPACITY];
                uint32_t indices[GH_EFFECT_TRANS_TRAIL_VERTEX_CAPACITY];
                size_t count=0;
                for(unsigned i=0;i<p.quad_count;++i){
                    const auto &segment=p.quads[i];
                    if(esp25?segment.vertex_count!=6:(segment.vertex_count!=3&&segment.vertex_count!=6))return GH_ID_UNSUPPORTED;
                    for(unsigned j=0;j<segment.vertex_count;++j){
                        const auto &v=segment.vertices[j];
                        auto &out=vertices[count];out={};
                        if(v.q!=1||v.u12_4||v.v12_4||!gh_native_trail_depth_fixed4(v.z,&out.xyz_fixed4[2]))
                            return GH_ID_UNSUPPORTED;
#ifdef GH_NATIVE_STARTUP_QA
                        if(v.z>65535&&!app.qa_trail_wide_depth){
                            app.qa_trail_wide_depth=true;
                            std::fprintf(stderr,"QA_TRAIL_DEPTH scene=%llu tick=%llu pc=%08X segment=%u vertex=%u z=%u\n",
                                (unsigned long long)app.snapshot.scene_frame_serial,(unsigned long long)app.snapshot.ticks,
                                p.original_callee,i,j,v.z);
                        }
#endif
                        out.stq[0]=v.s;out.stq[1]=v.t;out.stq[2]=v.q;
                        out.xyz_fixed4[0]=v.x12_4;out.xyz_fixed4[1]=v.y12_4;
                        for(unsigned c=0;c<4;++c)out.rgba[c]=(v.rgba>>(8*c))&255;
                        indices[count]=(uint32_t)count;
                        ++count;
                    }
                }
                uint32_t texture=0;
                app.world_gpu_error=gh_model_renderer_upload(app.world_renderer,p.material,&texture);
                if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
                app.world_gpu_error=gh_model_renderer_draw_trail(app.world_renderer,&state,texture,vertices,count,indices);
                if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
            }
            ++app.effect_sprite_packets;app.world_frontier=0;return GH_ID_OK;
        }
        // 2EAF70 restarts the strip at each row boundary. Core packets
        // retain cells in order, including any suppressed by the XYZ3 mask.
        // Both 15BCF0 and 2FEC38 submit one XYZ2 strip. A positive
        // projected Z can exceed 24 bits before the GS depth conversion.
        const bool xyz2=marker||p.original_callee==0x2fec38;
        uint32_t xyz2_z[4]={};
        gh_static_gs_vertex vertices[GH_EFFECT_TRANS_QUAD_CAPACITY][4]={};
        for(unsigned i=0;i<p.quad_count;++i){
            const auto count=p.quads[i].vertex_count;
            if(count!=4&&!(wave&&(count==0||count==3)))return GH_ID_UNSUPPORTED;
            for(unsigned k=0;k<count;++k){
                const auto &v=p.quads[i].vertices[k];auto &dest=vertices[i][k];
                if(xyz2)xyz2_z[k]=v.z;
                else if(v.z>0xffffffu)return GH_ID_UNSUPPORTED;
                dest.stq[0]=v.s;dest.stq[1]=v.t;dest.stq[2]=v.q;
                dest.xyz_fixed4[0]=v.x12_4;dest.xyz_fixed4[1]=v.y12_4;dest.xyz_fixed4[2]=xyz2?0:(int32_t)(v.z<<4);
                for(unsigned c=0;c<4;c++)dest.rgba[c]=(v.rgba>>(8*c))&255;
            }
        }
        const bool r007_background = marker && gh_r007_background_packet(&p);
        uint32_t texture = 0;
        app.world_gpu_error =
            r007_background
                ? gh_model_renderer_upload_r007_background(app.world_renderer, p.material, &texture)
                : gh_model_renderer_upload(app.world_renderer, p.material, &texture);
        if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
        static const uint32_t indices[]={0,1,2,2,1,3};
        for(unsigned i=0;i<p.quad_count;++i){
            const auto count=p.quads[i].vertex_count;
            if(!count)continue;
            app.world_gpu_error=r007_background?
                gh_model_renderer_draw_r007_background(app.world_renderer,&state,texture,vertices[i]):xyz2?
                gh_model_renderer_draw_xyz2_sprite(app.world_renderer,&state,texture,vertices[i],xyz2_z):
                gh_model_renderer_draw(app.world_renderer,&state,texture,vertices[i],count,indices,count==3?3:6);
            if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
        }
        ++app.effect_sprite_packets;app.world_frontier=0;return GH_ID_OK;
    }
    if(p.writes_clamp||(unsigned)p.source>=4||(unsigned)p.destination>=4)return GH_ID_UNSUPPORTED;
    post.initialize(x,y);
    if(p.kind!=GH_EFFECT_PASS_CLEAR){
        if((p.source&&!(post.cleared&(1u<<p.source)))||
           (p.destination&&!(post.cleared&(1u<<p.destination))))return GH_ID_UNSUPPORTED;
        if(p.source==GH_EFFECT_SURFACE_SCENE_COLOR||p.destination==GH_EFFECT_SURFACE_SCENE_COLOR){
            auto &scene=post.pixels[0];
            gh_model_renderer_audit_context(app.world_renderer,app.snapshot.ticks,app.snapshot.scene_frame_serial,"postprocess",p.original_callee,(uint32_t)p.kind,(uint32_t)p.source,(uint32_t)p.destination);
            app.world_gpu_error=app.timing.measure(ordered?NativeStageTiming::OrderedReadback:NativeStageTiming::EffectReadback,[&]{
                return gh_model_renderer_readback(app.world_renderer,scene.data(),scene.size(),nullptr,0);});
            if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
        }
    }
    gh_effect_post_sampler current={sampler.tex1,sampler.clamp,(uint8_t)sampler.known(),GH_EFFECT_SAMPLE_NATIVE_SEPARABLE_4BIT};
    gh_effect_post_receipt receipt={};
    app.effect_post_error=gh_effect_postprocess_apply(&p,&current,&post.context,&receipt,&app.world_frontier);
    if(app.effect_post_error!=GH_EFFECT_POST_OK)return GH_ID_UNSUPPORTED;
    app.world_frontier=p.original_callee;
    if(p.kind==GH_EFFECT_PASS_CLEAR){
        if(receipt.covered_fragments!=128*128||receipt.color_writes!=128*128)return GH_ID_UNSUPPORTED;
        post.cleared|=1u<<p.destination;
    }
    if(p.destination==GH_EFFECT_SURFACE_SCENE_COLOR){
        const auto &scene=post.pixels[0];
        app.world_gpu_error=gh_model_renderer_replace_color(app.world_renderer,scene.data(),scene.size());
        if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
    }
    ++app.effect_post_packets;app.world_frontier=0;return GH_ID_OK;
}
struct OrderedSpriteDraw {
    NativeApp &app;
    WorldSampler sampler;
    uint32_t x, y;
};

static gh_id_error draw_ordered_sprite(void *opaque,size_t index,uint8_t *rgba,size_t bytes,
    uint32_t *depth,size_t depth_count)
{
    auto &draw=*static_cast<OrderedSpriteDraw *>(opaque);
    auto &app=draw.app;
    const auto &packet=app.effect_queue[index].packet;
    app.world_frontier=packet.original_callee;
    app.world_gpu_error=gh_model_renderer_replace_surface(app.world_renderer,rgba,bytes,depth,depth_count);
    if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
    // 15BCF0 writes TEX1. 2FEC38 inherits it across the cover strip.
    WorldSampler &sampler=draw.sampler;
    PostFrame post;
    auto error=consume_effect(app,packet,sampler,post,draw.x,draw.y,0,true);
    if(error!=GH_ID_OK)return error;
    gh_model_renderer_audit_context(app.world_renderer,app.snapshot.ticks,app.snapshot.scene_frame_serial,"ordered-final",packet.original_callee,(uint32_t)packet.kind,(uint32_t)packet.source,(uint32_t)packet.destination);
    app.world_gpu_error=app.timing.measure(NativeStageTiming::OrderedReadback,[&]{
        return gh_model_renderer_readback(app.world_renderer,rgba,bytes,depth,depth_count);});
    if(app.world_gpu_error!=GH_MODEL_GPU_OK){
        app.world_frontier=packet.original_callee;
        return GH_ID_UNSUPPORTED;
    }
    return GH_ID_OK;
}

static gh_id_error prepare_ui_display(NativeApp &app,bool scene)
{
    NativeStageTiming::Scope timing(app.timing,NativeStageTiming::Build);
    try {
#ifdef GH_NATIVE_STARTUP_QA
    auto failure=[&](const char *step,gh_id_error code,size_t index=0,size_t limit=0){
        gh_mc_render_status status={};
        gh_mc_renderer_inspect(app.renderer,&status);
        std::fprintf(stderr,"QA_OT_FAILURE scene=%llu tick=%llu step=%s error=%u index=%zu limit=%zu groups=%zu actor=%zu static=%zu shadow=%zu effect=%zu building=%u sceneBuilding=%u consumer=%08X frontier=%08X gpu=%u jobs=%zu\n",
            (unsigned long long)app.snapshot.scene_frame_serial,(unsigned long long)app.snapshot.ticks,step,(unsigned)code,index,limit,
            app.groups.size(),gh_actor_world_queue_count(app.actor_queue),gh_static_world_queue_count(app.world_queue),
            app.shadow_queue.size(),app.effect_queue.size(),(unsigned)app.frame_building,(unsigned)app.building_scene,
            status.consumer,status.frontier,status.gpu_error,(size_t)status.jobs);
        return code;
    };
#else
    auto failure=[](const char *,gh_id_error code,size_t=0,size_t=0){return code;};
#endif
    size_t written=0,omitted=0;uint32_t clear=0;
    if(!app.snapshot.work||!app.frame_building)return failure("frame",GH_ID_ARGUMENT);
    std::vector<size_t> order(app.groups.size());
    if(gh_ui_order_indices(app.groups.data(),app.groups.size(),app.snapshot.flags,(uint32_t)app.snapshot.work->mode,
        order.data(),order.size(),&written,&omitted)!=GH_UI_ORDER_OK||omitted||written!=order.size())return GH_ID_UNSUPPORTED;
    std::memcpy(&clear,(const unsigned char*)app.snapshot.work+0x60c,4);
    std::vector<size_t> ui_order,world_order;
    std::vector<uint32_t> world_depth;
    std::vector<gh_mc_scene_draw> ordered_sprites;
    size_t world_prefix_count=0;
    bool only_covers=true;
#ifdef GH_NATIVE_STARTUP_QA
    if(app.warp_trace.contains(app.snapshot.scene_frame_serial)){
        for(size_t rank=0;rank<order.size();++rank){
            const auto identity=app.groups[order[rank]].identity;
            if((identity&world_identity)&&(identity&effect_identity)){
                size_t index=(size_t)(identity&~(world_identity|effect_identity));
                if(index<app.effect_queue.size()){
                    app.effect_queue[index].qa_ot_rank=rank;app.effect_queue[index].qa_ot_known=true;
                }
            }
        }
    }
#endif
    for(size_t i:order){const auto &g=app.groups[i];
        if(g.identity&world_identity){
            size_t encoded=(size_t)(g.identity&~world_identity);
            if(ui_order.empty())++world_prefix_count;
            else{
                size_t effect_index=encoded&~effect_identity;
                if(!(encoded&effect_identity)||effect_index>=app.effect_queue.size())
                    return GH_ID_UNSUPPORTED;
                const auto &packet=app.effect_queue[effect_index].packet;
                const bool after_cover=only_covers && packet.original_callee==0x2fec38 &&
                    packet.order.bank==6 && packet.order.depth==3;
                if((packet.original_callee!=0x15bcf0&&!after_cover)||packet.kind!=GH_EFFECT_PASS_SPRITE){
                    app.world_frontier=packet.original_callee;
                    return GH_ID_UNSUPPORTED;
                }
                ordered_sprites.push_back({ui_order.size(),effect_index});
            }
            world_order.push_back(encoded);
        } else {
          only_covers = only_covers && gh_mc_renderer_queued_is_cover(app.renderer, (size_t)g.identity);
          ui_order.push_back((size_t)g.identity);
        }
    }
    if(world_order.size()!=gh_static_world_queue_count(app.world_queue)+app.shadow_queue.size()+
       gh_actor_world_queue_count(app.actor_queue)+app.effect_queue.size())return failure("world-count",GH_ID_ARGUMENT,world_order.size(),app.groups.size());
    // Validate the entire ONEOT, including sprites deferred to the UI traversal.
    std::vector<unsigned char> world_seen(gh_static_world_queue_count(app.world_queue),0),shadow_seen(app.shadow_queue.size(),0),
        actor_seen(gh_actor_world_queue_count(app.actor_queue),0),effect_seen(app.effect_queue.size(),0),ui_seen(ui_order.size(),0);
    for(size_t encoded:world_order){
        bool shadow=(encoded&shadow_identity)!=0,actor=(encoded&actor_identity)!=0,effect=(encoded&effect_identity)!=0;
        if((unsigned)shadow+(unsigned)actor+(unsigned)effect>1)return failure("world-kind",GH_ID_ARGUMENT,encoded);
        size_t i=encoded&~(shadow_identity|actor_identity|effect_identity);
        auto &seen=shadow?shadow_seen:actor?actor_seen:effect?effect_seen:world_seen;
        if(i>=seen.size()||seen[i])return failure("world-index",GH_ID_ARGUMENT,encoded,seen.size());seen[i]=1;}
    for(size_t i:ui_order){if(i>=ui_seen.size()||ui_seen[i])return failure("ui-index",GH_ID_ARGUMENT,i,ui_seen.size());ui_seen[i]=1;}
    int message_depth=0;
    gh_id_error depth_status=gh_mc_renderer_queued_message_depth(app.renderer,ui_order.data(),ui_order.size(),&message_depth);
    if(depth_status!=GH_ID_OK)return failure("ui-depth",depth_status,ui_order.size());
    // A depth-tested full-screen Fade still consumes the cleared scene Z
    // plane when the chapter map contributes only UI commands to the OT.
    const bool fade_depth=app.frame_fade_seen&&app.frame_fade.test==0x70000;
    const bool world_surface=!world_order.empty()||message_depth||fade_depth;
    OrderedSpriteDraw sprite_draw{app,{},0,0};
    if(world_surface){
        {
        NativeStageTiming::Scope timing(app.timing,NativeStageTiming::WorldSubmit);
        const gh_display_state *display=app.snapshot.display;
        if(!app.screen_textures||gh_screen_textures_validate_native(app.screen_textures)||!scene||!display||!display->initialized||display->screen_width!=app.screen_textures->slot[0].width||display->screen_lines!=app.screen_textures->slot[0].height||display->gs_y_origin!=1824)return GH_ID_UNSUPPORTED;
        if(!app.world_renderer)app.world_gpu_error=gh_model_renderer_create(512,448,&app.world_renderer);
        if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
        app.world_gpu_error=gh_model_renderer_begin(app.world_renderer,clear,0);
        if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
        gh_static_world_group setup={};bool has_setup=false;
        uint32_t fog_rgb=0;bool fog_known=false;
        WorldSampler &sampler=sprite_draw.sampler;PostFrame post;
        if(app.last_tex1_scene&&app.last_tex1_scene+1==app.snapshot.scene_frame_serial)
            sampler.write_tex1(app.last_tex1_value);

        const uint64_t scene_frame=0x70u|((uint64_t)(display->screen_width/64)<<16);
        uint32_t frame_mask=0;
        uint64_t gs_test=0,gs_alpha=0;bool tests_known=false;
        const uint32_t x=(2048-display->screen_width/2)*16,y=display->gs_y_origin*16;
        sprite_draw.x=x;
        sprite_draw.y=y;
        for(size_t wi=0;wi<world_prefix_count;++wi){
            size_t encoded=world_order[wi];
            if(encoded&effect_identity){
                const auto &packet=app.effect_queue[encoded&~effect_identity].packet;
                auto e=consume_effect(app,packet,sampler,post,x,y,frame_mask);
#ifdef GH_NATIVE_STARTUP_QA
                if(e)std::fprintf(stderr,"QA_EFFECT_FAILURE slot=%zu pc=%08X frontier=%08X gpu=%u prim=%X bank=%u sampler=%u quads=%u mask=%08X test=%llX alpha=%llX zbuf=%llX restore=%llX\n",
                    encoded&~effect_identity,packet.original_callee,app.world_frontier,(unsigned)app.world_gpu_error,
                    (unsigned)packet.prim,(unsigned)packet.order.bank,(unsigned)sampler.known(),(unsigned)packet.quad_count,
                    (unsigned)packet.frame_mask,(unsigned long long)packet.test,(unsigned long long)packet.alpha,
                    (unsigned long long)packet.zbuf,(unsigned long long)packet.restore_zbuf);
#endif
                if(e)return failure("world-effect",e,encoded);
#ifdef GH_NATIVE_STARTUP_QA
                if(app.world_draw_trace.contains(app.snapshot.scene_frame_serial))
                    std::fprintf(stderr,"QA_WORLD_EFFECT {\"tick\":%llu,\"scene\":%llu,\"world_rank\":%zu,\"effect_index\":%zu,\"pc\":\"%08X\",\"kind\":%u,\"source\":%u,\"destination\":%u}\n",
                        (unsigned long long)app.snapshot.ticks,(unsigned long long)app.snapshot.scene_frame_serial,
                        wi,encoded&~effect_identity,packet.original_callee,(unsigned)packet.kind,
                        (unsigned)packet.source,(unsigned)packet.destination);
#endif
                if(packet.restores_scene_target)frame_mask=packet.restore_frame_mask;
                if(packet.kind!=GH_EFFECT_PASS_SCENE_CAPTURE){
                    gs_test=packet.test;gs_alpha=packet.alpha;tests_known=true;
                }
                continue;
            }
            if(encoded&shadow_identity){
                const ShadowEntry &entry=app.shadow_queue[encoded&~shadow_identity];const auto &packet=entry.packet;const auto &g=packet.group;
                // A zero-fragment shadow group still executes TEX1_1/CLAMP_1.
                sampler.write(g.tex1,g.clamp);
                gs_test=g.test;gs_alpha=g.alpha;tests_known=true;
                if(!packet.triangles)continue;
                uint32_t texture=0;app.world_gpu_error=gh_model_renderer_upload(app.world_renderer,entry.material,&texture);
                if(app.world_gpu_error!=GH_MODEL_GPU_OK){app.world_frontier=0x151368;return GH_ID_UNSUPPORTED;}
                gh_model_draw_state state={};state.test=g.test;state.alpha=g.alpha;state.tex1=g.tex1;state.clamp=g.clamp;state.primitive=g.primitive;
                state.xy_offset_x16=(2048-display->screen_width/2)*16;state.xy_offset_y16=display->gs_y_origin*16;
                // Original shadow ZBUF_1=13A0000F8 disables Z writes; its
                // trailing3A0000F8 restores them for subsequent groups.
                state.zbuf_psm=58;state.z_write=0;state.colclamp=state.native_float_reference=1;
                state.frame_mask=frame_mask;
                app.world_gpu_error=gh_model_renderer_draw(app.world_renderer,&state,texture,packet.vertices,packet.vertex_count,packet.indices,packet.triangles*3);
                if(app.world_gpu_error!=GH_MODEL_GPU_OK){app.world_frontier=0x15ec60;return GH_ID_UNSUPPORTED;}
                #ifdef GH_NATIVE_STARTUP_QA
                app.world_draw_trace.draw(stderr,app.snapshot.ticks,app.snapshot.scene_frame_serial,
                    "shadow",wi,encoded&~shadow_identity,0,"unavailable",0,0,g.bank,g.depth,0,0,g.tex0,
                    false,entry.material,state,packet.vertices,packet.vertex_count,packet.indices,packet.triangles*3);
#endif
                ++app.world_packets;continue;
            }
            if(encoded&actor_identity){
                size_t i=encoded&~actor_identity;gh_actor_world_group g={};
                if(gh_actor_world_queue_group_at(app.actor_queue,i,&g)!=GH_ACTOR_WORLD_OK)return failure("actor-group",GH_ID_ARGUMENT,i);
                const auto &command=g.command;
                // The original OT prepends the mask and secondary geometry,
                // then the FRAME unmask, ahead of the normal actor draw.
                if(command.kind==GH_ACTOR_DRAW_OPACITY_SETUP){
                    if(g.packets||command.frame!=(scene_frame|(UINT64_C(0xffffffff)<<32))){
                        app.world_frontier=0x15b0f0;return GH_ID_UNSUPPORTED;
                    }
                    frame_mask=UINT32_MAX;
                    gs_test=command.test;gs_alpha=command.alpha;tests_known=true;
                    sampler.write_tex1(command.tex1);
                    continue;
                }
                if(command.kind==GH_ACTOR_DRAW_OPACITY_FRAME){
                    if(g.packets||command.frame!=scene_frame){
                        app.world_frontier=0x15b0f0;return GH_ID_UNSUPPORTED;
                    }
                    frame_mask=0;
                    continue;
                }
                const bool opacity=command.kind==GH_ACTOR_DRAW_OPACITY_GEOMETRY;
                // The normal setup changes only the current FOGCOL. The
                // masked geometry inherits TEX1/CLAMP, TEST and ALPHA.
                if(command.kind==GH_ACTOR_DRAW_SETUP){fog_rgb=command.fog_rgb;fog_known=true;continue;}
                if(!opacity){
                    gs_test=command.test;gs_alpha=command.alpha;tests_known=true;
                    sampler.write(command.tex1,command.clamp);
                }else{
                    // 15B0F0 writes TEX1 but leaves CLAMP_1 alone. A masked actor can
                    // be the first geometry after the previous frame's HUD.
                    if(!sampler.clamp_known && sampler.tex1_known && tests_known &&
                       frame_mask==UINT32_MAX && app.last_sprite_scene &&
                       app.last_sprite_scene+1==app.snapshot.scene_frame_serial){
                        sampler.clamp=app.last_sprite_clamp;
                        sampler.clamp_known=true;
                    }
                    if(!tests_known||!sampler.known()){
                        app.world_frontier=0x14b9a0;
                        return failure("opacity-state",GH_ID_UNSUPPORTED,i,g.packets);
                    }
                }
                for(size_t j=0;j<g.packets;j++){
                    gh_actor_world_packet packet={};
                    if(gh_actor_world_queue_packet_at(app.actor_queue,i,j,&packet)!=GH_ACTOR_WORLD_OK)return failure("actor-packet",GH_ID_ARGUMENT,i,j);
                    if(frame_mask!=UINT32_MAX&&(packet.primitive&32)&&!fog_known){app.world_frontier=0x14c5a0;return GH_ID_UNSUPPORTED;}
                    gh_model_draw_state state={};state.test=gs_test;state.alpha=gs_alpha;
                    state.tex1=sampler.tex1;state.clamp=sampler.clamp;state.primitive=packet.primitive;
                    state.frame_mask=frame_mask;
                    state.texture_function=(uint8_t)((packet.tex0>>35)&3);
                    state.xy_offset_x16=(2048-display->screen_width/2)*16;state.xy_offset_y16=display->gs_y_origin*16;state.fog_rgb=fog_rgb;
                    state.zbuf_psm=58;state.z_write=state.colclamp=state.native_float_reference=1;
                    if(packet.samples_display_base0){
                        if(!app.display_base0_known){app.world_frontier=0x30b870;return GH_ID_UNSUPPORTED;}
                        app.world_gpu_error=gh_model_renderer_draw_display_texel(app.world_renderer,&state,app.display_base0_rgb,
                            packet.vertices,packet.vertex_count,packet.indices,packet.triangles*3);
                    }else{
                        uint32_t texture=0;
                        app.world_gpu_error=gh_model_renderer_upload(app.world_renderer,packet.material,&texture);
                        if(app.world_gpu_error!=GH_MODEL_GPU_OK){app.world_frontier=0x151368;return GH_ID_UNSUPPORTED;}
                        app.world_gpu_error=gh_model_renderer_draw(app.world_renderer,&state,texture,packet.vertices,packet.vertex_count,packet.indices,packet.triangles*3);
                    }
                    if(app.world_gpu_error!=GH_MODEL_GPU_OK){
#ifdef GH_NATIVE_STARTUP_QA
                        qa_actor_gpu_failure(g,packet,state);
#endif
                        app.world_frontier=0x31a650;return GH_ID_UNSUPPORTED;}
#ifdef GH_NATIVE_STARTUP_QA
                    app.actor_draw_trace.draw(app.snapshot.ticks,app.snapshot.scene_frame_serial,wi,i,j,command,state,packet);
                    app.world_draw_trace.draw(stderr,app.snapshot.ticks,app.snapshot.scene_frame_serial,
                        "actor",wi,i,j,"model-first-node-handle",command.model->first_node_handle,
                        command.selected_program,command.bank,command.depth,packet.stream,packet.batch,packet.tex0,
                        packet.samples_display_base0!=0,packet.material,state,packet.vertices,packet.vertex_count,
                        packet.indices,packet.triangles*3);
#endif
                    if(packet.triangles)++app.world_packets;
                }
                continue;
            }
            size_t i=encoded;gh_static_world_group g={};
            if(gh_static_world_queue_group_at(app.world_queue,i,&g)!=GH_WORLD_OK)return failure("static-group",GH_ID_ARGUMENT,i);
            if(g.command.kind==GH_OBJECT_SETUP){
                setup=g;has_setup=true;fog_rgb=g.captured_fog_rgb;fog_known=true;
                gs_test=g.command.test;gs_alpha=g.command.alpha;tests_known=true;
                continue;
            }
            if(!has_setup||setup.command.handle!=g.command.handle||setup.command.object!=g.command.object){app.world_frontier=0x14c6b8;return GH_ID_UNSUPPORTED;}
            sampler.write(g.command.tex1,g.command.clamp);
            for(size_t j=0;j<g.packets;j++){gh_static_world_packet packet={};
                if(gh_static_world_queue_packet_at(app.world_queue,i,j,&packet)!=GH_WORLD_OK)return failure("static-packet",GH_ID_ARGUMENT,i,j);
                gh_model_draw_state state={};state.test=gs_test;state.alpha=gs_alpha;
                state.tex1=sampler.tex1;state.clamp=sampler.clamp;state.primitive=packet.primitive;
                state.frame_mask=frame_mask;
                state.xy_offset_x16=(2048-display->screen_width/2)*16;state.xy_offset_y16=display->gs_y_origin*16;
                state.fog_rgb=fog_rgb;
                // Explicit native CT32/Z16S/FBA0 initial surface reference,
                // shared with the bounded startup UI backend, not boot GS proof.
                state.zbuf_psm=58;state.z_write=state.colclamp=state.native_float_reference=1;
                if(packet.samples_display_base0){
                    if(!app.display_base0_known){app.world_frontier=0x30b870;return GH_ID_UNSUPPORTED;}
                    app.world_gpu_error=gh_model_renderer_draw_display_texel(app.world_renderer,&state,app.display_base0_rgb,
                        packet.vertices,packet.vertex_count,packet.indices,packet.triangles*3);
                }else{
                    uint32_t texture=0;
                    app.world_gpu_error=gh_model_renderer_upload(app.world_renderer,packet.material,&texture);
                    if(app.world_gpu_error!=GH_MODEL_GPU_OK){app.world_frontier=0x151368;return GH_ID_UNSUPPORTED;}
                    app.world_gpu_error=gh_model_renderer_draw(app.world_renderer,&state,texture,
                        packet.vertices,packet.vertex_count,packet.indices,packet.triangles*3);
                }
                if(app.world_gpu_error!=GH_MODEL_GPU_OK){
#ifdef GH_NATIVE_STARTUP_QA
                    qa_static_gpu_failure(g,packet,state);
#endif
                    app.world_frontier=0x14b810;
                    return GH_ID_UNSUPPORTED;
                }
#ifdef GH_NATIVE_STARTUP_QA
                app.world_draw_trace.draw(stderr,app.snapshot.ticks,app.snapshot.scene_frame_serial,
                    "static",wi,i,j,"object-handle",g.command.handle,g.command.selected_program,
                    g.command.bank,g.command.depth,packet.substream,packet.batch,
                    packet.samples_display_base0?0:packet.material->source_tex0,
                    packet.samples_display_base0!=0,packet.material,state,packet.vertices,packet.vertex_count,
                    packet.indices,packet.triangles*3);
#endif
                if(packet.triangles)++app.world_packets;
            }
        }
        if(frame_mask){app.world_frontier=0x15b0f0;return GH_ID_UNSUPPORTED;}
        }
        app.world_pixels.resize(512*448*4);
        if(message_depth||fade_depth||!ordered_sprites.empty())world_depth.resize(512*448);
        gh_model_renderer_audit_context(app.world_renderer,app.snapshot.ticks,app.snapshot.scene_frame_serial,"world-final",0,0,0,0);
        app.world_gpu_error=app.timing.measure(NativeStageTiming::WorldReadback,[&]{return
            gh_model_renderer_readback(app.world_renderer,app.world_pixels.data(),app.world_pixels.size(),
                world_depth.empty()?nullptr:world_depth.data(),world_depth.size());});
        if(app.world_gpu_error!=GH_MODEL_GPU_OK)return GH_ID_UNSUPPORTED;
    }
    // Inspect the actual final command before flush consumes the queue.
    // A trailing scene marker, skipped scene or failed submission cannot seed the next frame.
    // Follow the same actual ONEOT sequence, including interleaved scene
    // sprites. An unknown UI consumer invalidates TEX1 until a proved later
    // write; neither a failed flush nor a skipped frame publishes history.
    uint64_t final_tex1 = sprite_draw.sampler.tex1;
    bool final_tex1_known = sprite_draw.sampler.tex1_known;
    size_t sampler_scene_cursor = 0;
    for (size_t i = 0; i <= ui_order.size(); ++i) {
      while (sampler_scene_cursor < ordered_sprites.size() &&
             ordered_sprites[sampler_scene_cursor].before_ui_index == i) {
        const auto &packet = app.effect_queue[ordered_sprites[sampler_scene_cursor].marker_id].packet;
        if (packet.writes_tex1) {
          final_tex1 = packet.tex1;
          final_tex1_known = true;
        }
        ++sampler_scene_cursor;
      }
      if (i == ui_order.size())
        break;
      uint64_t value = 0;
      const int write = gh_mc_renderer_queued_tex1_write(app.renderer, ui_order[i], &value);
      if (write > 0) {
        final_tex1 = value;
        final_tex1_known = true;
      } else if (write < 0)
        final_tex1_known = false;
    }
    uint64_t final_clamp=0;
    const bool final_sprite=scene&&!ui_order.empty()&&
        (ordered_sprites.empty()||ordered_sprites.back().before_ui_index<ui_order.size())&&
        gh_mc_renderer_queued_sprite_clamp(app.renderer,ui_order.back(),&final_clamp);
    gh_id_error error;
    {
    NativeStageTiming::Scope timing(app.timing,NativeStageTiming::UiFlush);
    if(!ordered_sprites.empty()){
        app.world_frontier=0x15bcf0;
        error=gh_mc_renderer_flush_queued_with_scene_draws(app.renderer,ui_order.data(),ui_order.size(),
            app.world_pixels.data(),app.world_pixels.size(),world_depth.data(),world_depth.size(),
            ordered_sprites.data(),ordered_sprites.size(),draw_ordered_sprite,&sprite_draw);
        if(error==GH_ID_OK)app.world_frontier=0;
    }else error=!world_surface?gh_mc_renderer_flush_queued(app.renderer,ui_order.data(),ui_order.size(),clear):
        world_depth.empty()?gh_mc_renderer_flush_queued_on_background(app.renderer,ui_order.data(),ui_order.size(),
            app.world_pixels.data(),app.world_pixels.size()):
        gh_mc_renderer_flush_queued_on_background_with_depth(app.renderer,ui_order.data(),ui_order.size(),
            app.world_pixels.data(),app.world_pixels.size(),world_depth.data(),world_depth.size());
    }
#ifdef GH_NATIVE_STARTUP_QA
    if(app.frame_fade_seen&&app.frame_fade.test==0x70000)
        std::fprintf(stderr,"QA_FADE_DEPTH scene%llu state%02X test%05llX uiGroups%llu depthPixels%llu result%u\n",
            (unsigned long long)app.snapshot.scene_frame_serial,(unsigned)(app.snapshot.fade?app.snapshot.fade->state:0),
            (unsigned long long)app.frame_fade.test,(unsigned long long)ui_order.size(),(unsigned long long)world_depth.size(),(unsigned)error);
#endif
    if(error!=GH_ID_OK)return failure("ui-flush",error,ui_order.size(),world_depth.size());
    size_t bytes=0;const unsigned char *base=gh_mc_renderer_pixels(app.renderer,&bytes);
    if(!base||bytes!=512*448*4)return GH_ID_UNSUPPORTED;
    app.queued_pixels.assign(base,base+bytes);app.display_pending=true;
    app.last_sprite_scene=final_sprite?app.snapshot.scene_frame_serial:0;
    app.last_sprite_clamp=final_clamp;
    app.last_tex1_scene=scene&&final_tex1_known?app.snapshot.scene_frame_serial:0;
    app.last_tex1_value=final_tex1;

#ifdef GH_NATIVE_STARTUP_QA
    app.queued_pixels_tick=app.snapshot.ticks;
#endif
    app.pending_scene=scene;app.pending_fade_serial=app.snapshot.fade_draw_serial;
    app.pending_mc_serial=app.snapshot.mc_frame_serial;
    if(scene)app.prepared_scene_serial=app.snapshot.scene_frame_serial;
    else app.prepared_mc_serial=app.snapshot.mc_frame_serial;
    app.frame_building=false;return GH_ID_OK;
    }catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
static void write_native_enemy_observation(const NativeApp &app)
{
    const char *setting=std::getenv("GODHAND_TRACE_NATIVE_ENEMIES");
    if(setting&&!std::strcmp(setting,"1"))
        gh_native_enemy_observation_trace(app.host,app.snapshot);
}

static void write_native_input_trace(const NativeApp &app, const gh_native_input_snapshot &input,
                                     bool synthetic_input)
{
    const auto &s = app.snapshot;
    uint32_t position[3];
    std::memcpy(position, s.player_world_position, sizeof(position));
    std::fprintf(stderr,
        "NATIVE_INPUT {\"tick\":%llu,\"room\":%u,\"next_room\":%u,\"game_state\":%u,"
        "\"scene_serial\":%llu,\"scene_presents\":%llu,\"event_number\":%d,\"event_state\":%u,\"frontier\":\"%08X\","
        "\"host_phase\":%u,\"rng\":[%u,%u],"
        "\"title\":{\"live\":%u,\"mode\":%u,\"phase\":%u,\"subphase\":%u,\"timer\":%u,\"selection\":%u,\"level\":%u},"
        "\"card\":{\"phase\":%u,\"subphase\":%u,\"load_mode\":%u,\"load_phase\":%u,\"present_mask\":%u},"
        "\"save_map\":{\"active\":%u,\"phase\":%u,\"selected\":%u},"
        "\"player\":{\"ready\":%u,\"updates\":%llu,\"state_entry\":%u,\"hp\":%u,\"position_bits\":[%u,%u,%u],\"state\":[%u,%u,%u]},"
        "\"input\":{\"synthetic\":%s,\"focused\":%d,\"connected\":%d,\"held\":%u,\"pressed\":%u,"
        "\"released\":%u,\"analog_valid\":%u,\"axes\":[%d,%d,%d,%d],"
        "\"digital\":%u,\"wire\":[%u,%u,%u,%u]}}\n",
        (unsigned long long)s.ticks, (unsigned)s.current_room, (unsigned)s.next_room, (unsigned)s.game_state,
        (unsigned long long)s.scene_frame_serial, (unsigned long long)app.presented_scene,
        s.event_number, (unsigned)s.event_state, s.unavailable_entry,
        (unsigned)s.phase, s.gameplay_random_index, s.gameplay_random_block_word,
        (unsigned)s.title_live, (unsigned)s.title_mode, (unsigned)s.title_phase,
        (unsigned)s.title_subphase, s.title_timer, s.title_game_selection, s.title_level,
        s.mc_phase, s.mc_subphase, (unsigned)s.mc_load_mode, (unsigned)s.mc_load_phase, s.mc_present_mask,
        (unsigned)s.save_map_active, (unsigned)s.save_map_phase, (unsigned)s.save_map_selected,
        (unsigned)s.player_pose_ready, (unsigned long long)s.player_updates_completed,
        s.player_state_entry, (unsigned)s.player_hp, position[0], position[1], position[2],
        (unsigned)s.player_state[0], (unsigned)s.player_state[1], (unsigned)s.player_state[2],
        synthetic_input ? "true" : "false", input.focused, input.connected,
        input.raw_held, input.raw_pressed, input.raw_released, (unsigned)input.analog_valid,
        input.analog.axes[0], input.analog.axes[1], input.analog.axes[2], input.analog.axes[3],
        input.analog.digital_raw, (unsigned)input.analog.wire[0], (unsigned)input.analog.wire[1],
        (unsigned)input.analog.wire[2], (unsigned)input.analog.wire[3]);
}

static void usage()
{
    std::fprintf(stderr,"usage: godhand-windows --iso ISO --profile DIRECTORY [--ffmpeg EXE] [--show|--hidden] [--muted] [--prefix] [--max-ticks N]\n");
    std::fprintf(stderr,"       --trace-native-input  emit input and resulting state to stderr\n");
#ifdef GH_NATIVE_STARTUP_QA
    std::fprintf(stderr,"       --qa-game-over-retry --qa-capture FILE [--qa-r003-controlled | --qa-r102-capture]\n");
    std::fprintf(stderr,"       --qa-r102-walk [--qa-load] --qa-capture FILE [--qa-capture-count 36]\n");
    std::fprintf(stderr,"       --qa-load --qa-raw-r200-tape FILE --qa-capture FILE --qa-capture-scenes SCENE,SCENE,...\n");
    std::fprintf(stderr,"       --qa-new-game --qa-pad-tape FILE --qa-capture FILE --qa-capture-scenes SCENE,SCENE,...\n");
    std::fprintf(stderr,"       --qa-r102-punch [--qa-load] --qa-capture FILE --qa-capture-count 32\n");
    std::fprintf(stderr,"       --qa-load --qa-raw-r200-tape TAPE  replay bounded physical samples; trace packet state/RNG\n");
    std::fprintf(stderr,"       --qa-hold-title-audio-ready TICK ROOM  QA-only: delay exposing actual title-exit audio completion; ROOM decimal or 0xHEX\n");
    std::fprintf(stderr,"       --qa-pad-tape CSV [--qa-level-confirm-tick N] [--qa-after-victory-frames N]\n");
#endif
}
#ifdef GH_NATIVE_STARTUP_QA
static constexpr unsigned qa_max_capture_count=120;

struct QAControlProbe {
    const char *mode=nullptr;
    bool saw_event=false,neutral_started=false,pressed=false,reported_motion=false;
    uint64_t neutral_updates=0,press_tick=0,press_updates=0,last_observation=0,motion_scene=0;
    uint32_t player_handle=0;
    float origin_x=0,origin_z=0;
    bool square_edge=false,square_sample_known=false;
    float square_previous_sample=0,square_presented_sample=0;
    bool approach_started=false;
    uint64_t approach_updates=0;

    bool approach() const { return !std::strcmp(mode,"approach-square"); }
    bool attacks() const { return approach()||!std::strcmp(mode,"square"); }

    gh_native_gamepad_sample sample(const gh_startup_snapshot &s)
    {
        if(!mode)return {};
        if(s.current_room==0x100&&s.event_number==1&&s.event_state)saw_event=true;
        uint32_t flags=0;
        if(s.work)std::memcpy(&flags,reinterpret_cast<const uint8_t*>(s.work)+0x5d8,4);
        if(!saw_event||s.current_room!=0x100||s.game_state!=4||s.event_state||s.event_motion_camera_active||
           !s.player_pose_ready||!s.work||(flags&0x82000000u))return {};
        if(!neutral_started){
            neutral_started=true;
            neutral_updates=s.player_updates_completed;
        }
        if(s.player_updates_completed<neutral_updates+2)return {};
        if(approach()&&!pressed){
            if(!approach_started){
                approach_started=true;
                approach_updates=s.player_updates_completed;
                player_handle=s.player_handle;
            }
            if(s.player_handle!=player_handle)return {};
            const uint64_t moved=s.player_updates_completed-approach_updates;
            if(moved<27){
                // R100 spawn to the first AT1 enemy, through the original stick path.
                gh_native_gamepad_sample pad={};pad.connected=1;
                pad.left_x=moved<7?28000:0;
                pad.left_y=moved<7?18000:32767;
                return pad;
            }
            if(s.player_state[0]||s.player_state[1])return {};
        }
        if(!pressed){
            pressed=true;
            press_tick=s.ticks;
            press_updates=s.player_updates_completed;
            player_handle=s.player_handle;
            origin_x=s.player_world_position[0];origin_z=s.player_world_position[2];
        }
        if(s.player_handle!=player_handle||s.player_updates_completed>=press_updates+12)return {};
        if(attacks()){
            gh_native_gamepad_sample pad={};
            if(s.ticks==press_tick){pad.connected=1;pad.buttons=0x4000;}
            return pad;
        }
        gh_native_gamepad_sample pad={};pad.connected=1;
        pad.left_y=!std::strcmp(mode,"walk")?17408:32767;
        return pad;
    }

    void observe(const gh_startup_snapshot &s,const gh_native_input_snapshot &input)
    {
        if(!pressed||s.player_handle!=player_handle||s.player_updates_completed>press_updates+13)return;
        if(s.ticks==press_tick+1||s.player_updates_completed!=last_observation){
            std::fprintf(stderr,"QA_CONTROL mode=%s tick=%llu updates=%llu handle=%u raw=%08X logical=%016llX axes=%d,%d state=%02X/%02X entry=%08X frontier=%08X square=%u xz=%.7g,%.7g phase=%u sample=%.9g target=%u\n",
                mode,(unsigned long long)s.ticks,(unsigned long long)s.player_updates_completed,player_handle,
                input.raw_pressed,(unsigned long long)input.pressed,(int)input.analog.axes[0],(int)input.analog.axes[1],
                (unsigned)s.player_state[0],(unsigned)s.player_state[1],s.player_state_entry,s.player_update_frontier,
                (unsigned)s.player_square_buffer,(double)s.player_world_position[0],(double)s.player_world_position[2],
                (unsigned)s.player_state[2],(double)s.player_motion_sample,s.player_attack_target);
            if(approach()&&s.r100_first_enemy_handle)
                std::fprintf(stderr,"QA_COMBAT tick=%llu scene=%llu enemy=%u stamp=19 hp=%u player_hit_kind=%u player_hit_power=%d xz=%.7g,%.7g\n",
                    (unsigned long long)s.ticks,(unsigned long long)s.scene_frame_serial,s.r100_first_enemy_handle,
                    (unsigned)s.r100_first_enemy_hp,(unsigned)s.r100_first_enemy_player_hit_kind,
                    (int)s.r100_first_enemy_player_hit_power,(double)s.r100_first_enemy_position[0],(double)s.r100_first_enemy_position[2]);
            last_observation=s.player_updates_completed;
        }
        if(attacks()){
            // The injected XInput X bit 0x4000 maps to the original Work Square bit 0x80.
            if(s.ticks==press_tick+1&&(input.raw_pressed&0x80u))square_edge=true;
            if(!square_edge||reported_motion||motion_scene||!s.scene_frame_ready||
                s.player_updates_completed<=press_updates||s.player_update_frontier)return;
            if(s.player_state_entry!=0x10d3a8u||s.player_state[0]||s.player_state[1]!=0x0b||
                s.player_state[2]!=1||!std::isfinite(s.player_motion_sample)||s.player_motion_sample<0){
                square_sample_known=false;
                return;
            }
            if(square_sample_known&&s.player_motion_sample>square_previous_sample){
                square_presented_sample=s.player_motion_sample;
                motion_scene=s.scene_frame_serial;
            }else{
                square_previous_sample=s.player_motion_sample;
                square_sample_known=true;
            }
            return;
        }
        const bool walk=!std::strcmp(mode,"walk"),run=!std::strcmp(mode,"run");
        if((!walk&&!run)||reported_motion||motion_scene||!s.scene_frame_ready||s.player_updates_completed<=press_updates||
           !input.analog_valid||input.analog.axes[1]!=(walk?67:127)||
           s.player_state_entry!=(walk?0x10c300u:0x10c5a8u))return;
        const float x=s.player_world_position[0],z=s.player_world_position[2];
        if(std::isfinite(x)&&std::isfinite(z)&&std::isfinite(origin_x)&&std::isfinite(origin_z)&&(x!=origin_x||z!=origin_z))
            motion_scene=s.scene_frame_serial;
    }

    void presented(uint64_t serial)
    {
        if(motion_scene&&serial==motion_scene&&!reported_motion){
            reported_motion=true;
            if(attacks())
                std::fprintf(stderr,"QA_CONTROL_PRESENTED mode=%s handle=%u scene=%llu entry=0010D3A8 sample_before=%.9g sample=%.9g\n",
                    mode,player_handle,(unsigned long long)serial,(double)square_previous_sample,(double)square_presented_sample);
            else
                std::fprintf(stderr,"QA_CONTROL_PRESENTED mode=%s handle=%u scene=%llu\n",mode,player_handle,(unsigned long long)serial);
        }
    }
};

static std::string qa_capture_path(const char *base,unsigned captured,uint64_t serial)
{
    std::string path(base);
    if(!captured)return path;
    const std::string suffix=".scene-"+std::to_string(serial)+".rgba";
    constexpr size_t extension_size=5;
    if(path.size()>=extension_size&&path.compare(path.size()-extension_size,extension_size,".rgba")==0)
        path.resize(path.size()-extension_size);
    return path+suffix;
}

static bool qa_write_capture(const std::string &path,const std::vector<unsigned char> &pixels)
{
    FILE *file=_wfopen(std::filesystem::u8path(path).c_str(),L"wbx");
    if(!file)return false;
    bool complete=std::fwrite(pixels.data(),1,pixels.size(),file)==pixels.size();
    return std::fclose(file)==0&&complete;
}
#endif
static int run_native_application(int argc,char **argv)
{
    const char *iso=nullptr,*profile=nullptr,*ffmpeg=nullptr;
    bool show=false,muted=false,prefix=false,trace_native_input=false;uint64_t max_ticks=0;
#ifdef GH_NATIVE_STARTUP_QA
    QAPeripheralInput qa_peripheral;
    QADrawSkip qa_draw_skip;QACaptureScenes qa_capture_scenes;QATickCap qa_tick_cap;bool qa_capture_range_explicit=false;
    bool qa_confirm=false,qa_new_game=false,qa_load=false;unsigned qa_captured=0,qa_capture_count=1;gh_native_input qa_input={};
    bool qa_r003=false,qa_r102=false;
    uint64_t qa_r102_first=0,qa_r102_last=0,qa_r102_frames=0;
    uint64_t qa_r003_handoff=0,qa_r003_first=0,qa_r003_last=0,qa_r003_frames=0;
    int qa_r003_cut=-1;
    uint64_t qa_r002_first=0,qa_r002_last=0,qa_r002_frames=0,qa_ev04_first_cut=0;
    int qa_r002_cut=-1;
    uint64_t qa_r105_first=0,qa_r105_last=0,qa_r105_frames=0;
    QAStartupTitleProbe qa_title;
    QASaveMapContinueProbe qa_save_map;
    QAR102WalkProbe qa_r102_walk;
    QAR102PunchProbe qa_r102_punch;
    bool qa_r102_punch_fast=false;
    QAControlProbe qa_control;
    QARepeatSquareProbe qa_repeat_square;
    QAGameOverRetryProbe qa_retry;
    QAR100PadTape qa_pad_tape;
    const char *qa_pad_tape_path=nullptr;
    const char *qa_raw_tape_path=nullptr;
    gh_qa_title_audio_checkpoint qa_title_audio_hold={};
    std::vector<gh_native_gamepad_sample> qa_raw_tape;
    uint64_t qa_after_victory=0,qa_postwin_frames=0,qa_postwin_scene=0;
    const char *qa_capture=nullptr;uint64_t qa_capture_frame=1,qa_last_capture_scene=0;
    uint32_t qa_title_trace=UINT32_MAX,qa_load_trace=UINT32_MAX;
#endif
    for(int i=1;i<argc;++i){
        if(!std::strcmp(argv[i],"--show"))show=true;
        else if(!std::strcmp(argv[i],"--hidden"))show=false;
        else if(!std::strcmp(argv[i],"--trace-native-input"))trace_native_input=true;
#ifdef GH_NATIVE_STARTUP_QA
        else if(!std::strcmp(argv[i],"--qa-new-game")){qa_new_game=true;qa_confirm=true;}
        else if(!std::strcmp(argv[i],"--qa-skip-draw-ticks")&&i+2<argc){
            uint64_t first,end;
            if(!QADrawSkip::number(argv[i+1],first)||!QADrawSkip::number(argv[i+2],end)||
               !qa_draw_skip.append(first,end))return 2;
            i+=2;
        }
        else if(!std::strcmp(argv[i],"--qa-load")){qa_load=true;qa_confirm=true;}
        else if(!std::strcmp(argv[i],"--qa-r003-controlled")){qa_r003=true;qa_new_game=true;qa_confirm=true;}
        else if(!std::strcmp(argv[i],"--qa-r102-capture")||!std::strcmp(argv[i],"--qa-r102-walk")){
            qa_r102=true;qa_confirm=true;
            qa_r102_walk.enabled=!std::strcmp(argv[i],"--qa-r102-walk");
        }
        else if(!std::strcmp(argv[i],"--qa-r102-punch")||!std::strcmp(argv[i],"--qa-r102-punch-fast")){
            qa_r102=true;qa_confirm=true;qa_r102_punch.enabled=true;
            qa_r102_punch_fast=!std::strcmp(argv[i],"--qa-r102-punch-fast");
        }
        else if(!std::strcmp(argv[i],"--qa-hold-title-audio-ready")){
            if(qa_title_audio_hold.tick || i+2>=argc ||
               !gh_qa_title_hold_parse(argv[i+1],argv[i+2],&qa_title_audio_hold)){
                usage();return 2;
            }
            i+=2;
        }
        else if(!std::strcmp(argv[i],"--qa-raw-r200-tape")&&i+1<argc)qa_raw_tape_path=argv[++i];
        else if(!std::strcmp(argv[i],"--qa-pad-tape")&&i+1<argc){qa_pad_tape_path=argv[++i];qa_new_game=qa_confirm=true;}
        else if(!std::strcmp(argv[i],"--qa-after-victory-frames")&&i+1<argc){
            const char *value=argv[++i];char *end=nullptr;
            qa_after_victory=std::strtoull(value,&end,10);
            if(value[0]<'1'||value[0]>'9'||*end||qa_after_victory>100000){usage();return 2;}
        }
        else if(!std::strcmp(argv[i],"--qa-level-confirm-tick")&&i+1<argc){
            const char *value=argv[++i];
            char *end=nullptr;
            qa_title.level_confirm_tick=std::strtoull(value,&end,10);
            if(value[0]<'1'||value[0]>'9'||*end||qa_title.level_confirm_tick>100000){usage();return 2;}
        }
        else if(!std::strcmp(argv[i],"--qa-game-over-retry")){qa_retry.enabled=true;qa_new_game=true;qa_confirm=true;}
        else if(!std::strcmp(argv[i],"--qa-control")&&i+1<argc){
            const char *mode=argv[++i];
            qa_repeat_square.continue_after_pair=!std::strcmp(mode,"repeat-triangle-pair-continue");
            qa_repeat_square.pair=qa_repeat_square.continue_after_pair||!std::strcmp(mode,"repeat-triangle-pair");
            qa_repeat_square.triangle=qa_repeat_square.pair||!std::strcmp(mode,"repeat-triangle");
            qa_repeat_square.enabled=qa_repeat_square.triangle||!std::strcmp(mode,"repeat-square");
            qa_control.mode=qa_repeat_square.enabled?nullptr:mode;
            if(qa_control.mode&&std::strcmp(qa_control.mode,"walk")&&std::strcmp(qa_control.mode,"run")&&!qa_control.attacks()){
                std::fprintf(stderr,"QA control mode must be walk, run, square, approach-square, repeat-square, repeat-triangle, repeat-triangle-pair or repeat-triangle-pair-continue.\n");return 2;
            }
        }
        else if(!std::strcmp(argv[i],"--qa-capture")&&i+1<argc)qa_capture=argv[++i];
        else if(!std::strcmp(argv[i],"--qa-capture-frame")&&i+1<argc){qa_capture_range_explicit=true;qa_capture_frame=std::strtoull(argv[++i],nullptr,10);}
        else if(!std::strcmp(argv[i],"--qa-capture-scenes")&&i+1<argc){if(!qa_capture_scenes.parse(argv[++i])){usage();return 2;}}
        else if(!std::strcmp(argv[i],"--qa-capture-count")&&i+1<argc){
            qa_capture_range_explicit=true;
            char *end=nullptr;
            const auto value=std::strtoull(argv[++i],&end,10);
            if(!value||value>qa_max_capture_count||!end||*end){usage();return 2;}
            qa_capture_count=static_cast<unsigned>(value);
        }
#endif
        else if(!std::strcmp(argv[i],"--muted"))muted=true;
        else if(!std::strcmp(argv[i],"--prefix"))prefix=true;
#ifdef GH_NATIVE_STARTUP_QA
        else if(!std::strcmp(argv[i],"--qa-confirm"))qa_confirm=true;
#endif
        else if((!std::strcmp(argv[i],"--iso")||!std::strcmp(argv[i],"--profile")||!std::strcmp(argv[i],"--ffmpeg")||!std::strcmp(argv[i],"--max-ticks"))&&i+1<argc){
            const char *key=argv[i++];
            if(!std::strcmp(key,"--iso"))iso=argv[i];
            else if(!std::strcmp(key,"--profile"))profile=argv[i];
            else if(!std::strcmp(key,"--ffmpeg"))ffmpeg=argv[i];
            else {char *end=nullptr;max_ticks=std::strtoull(argv[i],&end,10);if(!max_ticks||!end||*end){usage();return 2;}}
        }else {usage();return 2;}
    }
    if(!iso||!profile){usage();return 2;}
#ifdef GH_NATIVE_STARTUP_QA
    if(qa_r102&&!qa_load){qa_r003=true;qa_new_game=true;}
    if(qa_confirm&&(!muted||show||!max_ticks)){std::fprintf(stderr,"Synthetic input QA requires --muted --hidden and --max-ticks.\n");return 2;}
    if(qa_title_audio_hold.tick && ((!qa_load&&!qa_new_game) || !max_ticks || qa_title_audio_hold.tick>=max_ticks)){
        std::fprintf(stderr,"Title audio ready hold requires --qa-load or --qa-new-game and a later bounded --max-ticks.\n");
        return 2;
    }
    if(qa_raw_tape_path&&(!qa_load||!max_ticks||qa_new_game||qa_r003||qa_r102||
        qa_retry.enabled||qa_pad_tape_path||qa_repeat_square.enabled||qa_control.mode||prefix||
        !qa_load_tick_pad_tape(qa_raw_tape_path,qa_raw_tape)||qa_raw_tape.size()<max_ticks)){
        std::fprintf(stderr,"Raw QA tape requires --qa-load, a bounded tick range and exclusive controller ownership.\n");
        return 2;
    }
    if(qa_load&&(qa_new_game||prefix)){std::fprintf(stderr,"QA load requires the full title flow and a separate profile.\n");return 2;}
    if(qa_capture_scenes.enabled){
        const bool recorded_load=qa_load&&qa_raw_tape_path&&!qa_new_game&&!qa_pad_tape_path;
        const bool recorded_new_game=qa_new_game&&qa_pad_tape_path&&!qa_load&&!qa_raw_tape_path&&
            !qa_title.level_confirm_tick&&!qa_title_audio_hold.tick;
        if(qa_capture_range_explicit||!qa_capture||!max_ticks||prefix||(!recorded_load&&!recorded_new_game)||
           qa_r003||qa_r102||qa_retry.enabled||qa_control.mode||qa_repeat_square.enabled){
            std::fprintf(stderr,"Sparse scene capture requires a bounded Load or New Game tape without a capture range or scripted probe.\n");return 2;
        }
        qa_capture_count=static_cast<unsigned>(qa_capture_scenes.scenes.size());
    }
    if(qa_r102&&(prefix||qa_control.mode||qa_repeat_square.enabled||!qa_capture)){
        std::fprintf(stderr,"R102 QA requires a capture path and its own gameplay input.\n");return 2;
    }
    if(qa_r102_punch.enabled&&(qa_r102_walk.enabled||qa_capture_count!=QAR102PunchProbe::capture_count)){
        std::fprintf(stderr,"R102 punch QA requires its 32 consecutive capture frames.\n");return 2;
    }
    if(qa_r003&&(prefix||qa_control.mode||qa_repeat_square.enabled)){
        std::fprintf(stderr,"Controlled R003 QA requires a standalone title handoff.\n");return 2;
    }
    if(qa_pad_tape_path&&(qa_r003||qa_retry.enabled||prefix||!qa_capture||
                        qa_control.mode||qa_repeat_square.enabled||
                        !qa_pad_tape.load(std::filesystem::u8path(qa_pad_tape_path)))){
        std::fprintf(stderr,"Pad tape QA requires a valid tape and standalone New Game capture.\n");
        return 2;
    }
    if(qa_title.level_confirm_tick&&(!qa_pad_tape_path||qa_title.level_confirm_tick>=max_ticks)){
        std::fprintf(stderr,"Timed level confirmation requires a pad tape and a later tick cap.\n");
        return 2;
    }
    if(qa_after_victory&&(!qa_pad_tape_path||qa_after_victory>=max_ticks)){
        std::fprintf(stderr,"Post-victory capture requires a pad tape and a later tick cap.\n");
        return 2;
    }
    if(qa_retry.enabled&&(prefix||!qa_capture)){
        std::fprintf(stderr,"Game Over retry QA requires --qa-capture and the full New Game flow.\n");return 2;
    }
    if((qa_control.mode||qa_repeat_square.enabled)&&(!qa_new_game||prefix)){
        std::fprintf(stderr,"QA control requires the full --qa-new-game path.\n");return 2;
    }
#endif
    bool synthetic_input=false;
#ifdef GH_NATIVE_STARTUP_QA
    synthetic_input=qa_confirm;
#endif
#ifdef GH_NATIVE_STARTUP_QA
    if(qa_draw_skip.enabled){
        const char *draw_movie=std::getenv("GODHAND_QA_MOVIE0_POLL_SCHEDULE");
        const char *draw_sound=std::getenv("GODHAND_QA_SOUND_EXIT_TAPE");
        bool draw_measured=false;
        if(draw_movie&&*draw_movie&&draw_sound&&*draw_sound){
            try{
                std::error_code movie_error,sound_error;
                draw_measured=std::filesystem::is_regular_file(std::filesystem::u8path(draw_movie),movie_error)&&
                    std::filesystem::is_regular_file(std::filesystem::u8path(draw_sound),sound_error)&&
                    !movie_error&&!sound_error&&!std::getenv("GODHAND_QA_SOUND_EXIT_EXTEND")&&!qa_title_audio_hold.tick;
            }catch(const std::exception&){draw_measured=false;}
        }
        const bool draw_raw_load=qa_load&&!qa_new_game&&qa_raw_tape_path&&!qa_r003&&!qa_r102&&
            !qa_control.mode&&!qa_repeat_square.enabled&&!qa_retry.enabled&&!qa_pad_tape.enabled&&
            !qa_r102_walk.enabled&&!qa_r102_punch.enabled;
        const bool draw_new_game=qa_new_game&&!qa_load&&qa_pad_tape.enabled&&!qa_raw_tape_path&&
            !qa_r003&&!qa_r102&&!qa_retry.enabled&&!qa_control.mode&&!qa_repeat_square.enabled&&
            !qa_r102_walk.enabled&&!qa_r102_punch.enabled&&!qa_title.level_confirm_tick;
        if(!qa_draw_skip.valid(max_ticks,draw_raw_load||draw_new_game,draw_measured,!show&&muted,trace_native_input)){
            std::fprintf(stderr,"QA draw skip requires bounded recorded replay, measured media, hidden mute, trace and 16 final drawn ticks.\n");return 2;
        }
    }
#endif
    NativeApp app;gh_disc *disc=nullptr;int result=1;gh_host_error host_error=GH_HOST_OK;
    gh_frame_clock clock={};
    do {
        const char *disc_operation="open the ISO";
        gh_disc_error disc_error=gh_disc_open(iso,&disc);
        if(disc_error==GH_DISC_OK){
            disc_operation="read the ISO boot executable";
            app.elf.resize((size_t)gh_disc_boot_elf_size(disc));
            disc_error=app.elf.empty()?GH_DISC_FORMAT:
                gh_disc_read_boot_elf(disc,0,app.elf.data(),app.elf.size());
        }
        if(disc_error!=GH_DISC_OK){
            host_error=GH_HOST_DISC;
            app.snapshot.subsystem_error=(int)disc_error;
            std::fprintf(stderr,"Could not %s (disc error %u).\n",disc_operation,(unsigned)disc_error);
            break;
        }
        gh_disc_close(disc);disc=nullptr;
        gh_window_config window={};window.width=640;window.height=480;window.show=show;
        window.title="God Hand native source port";window.xinput_index=0;
        gh_native_input_defaults(&window.input);
        // Actual US boot language1, phase569=2: second original mapping table,
        // repeat multiplier1. Other language/boot modes need their own profile.
        if(!gh_native_input_map_from_elf(app.elf.data(),app.elf.size(),1,&window.map))break;
#ifdef GH_NATIVE_STARTUP_QA
        if(qa_confirm){
            if(!gh_native_input_init(&qa_input,&window.input,window.map))break;
            gh_native_input_focus(&qa_input,1);
            std::fprintf(stderr,"QA fixture: synthetic digital keys through the original ELF mapping; no user input claimed.\n");
        }
#endif
        app.window_error=gh_window_create(&window,&app.window);
        if(app.window_error!=GH_WINDOW_OK)break;
        if(gh_mc_renderer_create(app.elf.data(),app.elf.size(),1,&app.renderer)!=GH_ID_OK)break;
        if(gh_mc_renderer_enable_reference_polygons(app.renderer,1)!=GH_ID_OK)break;
        if(gh_static_world_queue_create(&app.world_queue)!=GH_WORLD_OK)break;
        if(gh_actor_world_queue_create(&app.actor_queue)!=GH_ACTOR_WORLD_OK)break;
        host_error=gh_startup_host_create_with_profile(iso,profile,1,0,64*1024*1024,&app.host);
        if(host_error!=GH_HOST_OK)break;
        app.trace_peripheral=trace_native_input;
#ifdef GH_NATIVE_STARTUP_QA
        if(qa_confirm){
            if(!qa_peripheral.load(&qa_input,std::getenv("GODHAND_QA_PERIPHERAL_INPUT_TAPE")))break;
            host_error=gh_startup_host_set_peripheral_input(app.host,QAPeripheralInput::poll,&qa_peripheral);
        }else
#endif
            host_error=gh_startup_host_set_peripheral_input(app.host,live_peripheral_input,&app);
        if(host_error!=GH_HOST_OK)break;
        app.window_error=gh_window_set_output_suspension(app.window,suspend_movie_output,&app);
        if(app.window_error!=GH_WINDOW_OK)break;
#ifdef GH_NATIVE_STARTUP_QA
        if(qa_title_audio_hold.tick){
            host_error=gh_startup_host_qa_set_title_audio_hold(app.host,qa_title_audio_hold);
            if(host_error!=GH_HOST_OK)break;
        }
        if(qa_r102&&!qa_load){
            host_error=gh_startup_host_qa_enable_r105_exit_fixture(app.host);
            if(host_error!=GH_HOST_OK)break;
        }
#endif
        host_error=gh_startup_host_set_mc_consumers(app.host,draw_mc,&app,post_mc,&app);
        if(host_error!=GH_HOST_OK)break;
        host_error=gh_startup_host_set_display_initialize(app.host,initialize_display,&app);
        if(host_error!=GH_HOST_OK)break;
        host_error=gh_startup_host_set_display_field_sampler(app.host,sample_desktop_field,&app);
        if(host_error!=GH_HOST_OK)break;
        host_error=gh_startup_host_set_render_warm_reset(app.host,reset_render_warm,&app);
        if(host_error!=GH_HOST_OK)break;
        host_error=gh_startup_host_set_mc_frame_begin(app.host,begin_mc,&app);
        if(host_error!=GH_HOST_OK)break;
        host_error=gh_startup_host_set_fade_consumer(app.host,draw_fade,&app);
        if(host_error!=GH_HOST_OK)break;
        gh_host_scene_ui_callbacks scene_callbacks={&app,begin_scene,draw_scene,draw_fan,draw_cover,draw_scene_message,draw_radar,queue_scene_id};
        host_error=gh_startup_host_set_scene_ui_consumers(app.host,&scene_callbacks);
        if(host_error!=GH_HOST_OK)break;
        host_error=gh_startup_host_set_world_consumer(app.host,queue_world,&app);
        if(host_error!=GH_HOST_OK)break;
        host_error=gh_startup_host_set_shadow_consumer(app.host,queue_shadow,&app);
        if(host_error!=GH_HOST_OK)break;
        host_error=gh_startup_host_set_actor_consumer(app.host,queue_actor,&app);
        if(host_error!=GH_HOST_OK)break;
        host_error=gh_startup_host_set_effect_consumer(app.host,queue_effect,&app);
        if(host_error!=GH_HOST_OK)break;
        if(!prefix){
            gh_startup_continuation config={};config.enabled=1;config.muted=muted;
            config.audio_dsp_policy=GH_SE_DSP_NATIVE_LINEAR_REFERENCE;
            config.ffmpeg_path=ffmpeg;config.movie_present=present_movie;config.movie_present_context=&app;
            host_error=gh_startup_host_set_continuation(app.host,&config);
            if(host_error!=GH_HOST_OK)break;
        }
        if(!gh_frame_clock_init(&clock,GH_STARTUP_RATE_NUMERATOR,GH_STARTUP_RATE_DENOMINATOR))break;
        host_error=gh_startup_host_snapshot(app.host,&app.snapshot);if(host_error!=GH_HOST_OK)break;
#ifdef GH_NATIVE_STARTUP_QA
        auto finish_qa_tick_cap=[&](bool drained){
            const int code=QATickCap::exit_code(qa_capture!=nullptr,qa_captured,qa_capture_count);
            std::fprintf(stderr,"QA_TICK_CAP_END {\"tick\":%llu,\"cap\":%llu,\"drained\":%s,\"scene\":%llu,\"prepared_scene\":%llu,\"scene_presents\":%llu,\"mc_presents\":%llu,\"exit\":%d}\n",
                (unsigned long long)app.snapshot.ticks,(unsigned long long)max_ticks,drained?"true":"false",
                (unsigned long long)app.snapshot.scene_frame_serial,(unsigned long long)app.prepared_scene_serial,
                (unsigned long long)app.presented_scene,(unsigned long long)app.presented_mc,code);
            return code;
        };
#endif
        for(;;){
            NativeStageTiming::Loop timing_loop(app.timing,app.snapshot.ticks,app.snapshot.scene_frame_serial,
                app.snapshot.current_room,app.snapshot.game_state,(unsigned)app.snapshot.phase);
            gh_native_input_snapshot input={};app.window_error=app.timing.measure(NativeStageTiming::Poll,[&]{return gh_window_poll_device(app.window,app.snapshot.work,&input);});
            if(app.window_error!=GH_WINDOW_OK){result=app.window_error==GH_WINDOW_CLOSED?0:1;break;}
            // The original outer loop submits the previous parity's OT before
            // updating tasks. Keep the completed bitmap, not borrowed resources.
            if(app.display_pending){
                app.window_error=app.timing.measure(NativeStageTiming::Present,[&]{return gh_window_present_when_ready(app.window,app.queued_pixels.data(),app.queued_pixels.size(),512,448,4,3);});
                if(app.window_error!=GH_WINDOW_OK){result=app.window_error==GH_WINDOW_CLOSED?0:1;break;}
                // The original display copy follows the complete frame OT.
                // Its base-zero texel is visible to the following frame.
                const gh_boot_work *work=app.snapshot.work;
                uint32_t filter_flags=0;
                if(work)std::memcpy(&filter_flags,reinterpret_cast<const uint8_t*>(work)+0x5d8,4);
                app.display_base0_known=work&&work->mode==0&&!(work->flags&0x10000000u)&&!(filter_flags&0x8000u);
                if(app.display_base0_known)
                    app.display_base0_rgb=gh_display_copy_base0_0030b870(app.queued_pixels.data(),app.queued_pixels.data()+512*4);
                app.frame_serial=app.pending_mc_serial;app.presented_fade_serial=app.pending_fade_serial;
                if(app.pending_scene)++app.presented_scene;else ++app.presented_mc;
#ifdef GH_NATIVE_STARTUP_QA
                if(app.pending_scene&&trace_native_input)
                    std::fprintf(stderr,"QA_SCENE_PRESENT_WORLD {\"tick\":%llu,\"scene_serial\":%llu,\"scene_presents\":%llu,\"world_bytes\":%llu}\n",
                        (unsigned long long)app.snapshot.ticks,(unsigned long long)app.prepared_scene_serial,
                        (unsigned long long)app.presented_scene,(unsigned long long)app.world_pixels.size());
                const auto qa_cap_present=qa_tick_cap.after_present(app.snapshot.ticks,app.pending_scene,
                    app.pending_scene?app.prepared_scene_serial:app.pending_mc_serial,
                    app.pending_scene?app.presented_scene:app.presented_mc);
                if(qa_cap_present==QATickCap::invalid){result=5;break;}
                if(app.pending_scene)qa_draw_skip.present(app.snapshot.ticks,app.prepared_scene_serial);
                if(app.pending_scene){
                    if(qa_retry.enabled){
                        const auto capture=qa_retry.presented(app.snapshot,gh_startup_host_qa_game_over_state(app.host),
                            !app.frame_fade_seen||!(app.frame_fade.rgba>>24));
                        if(capture!=QAGameOverRetryProbe::Capture::none){
                            const bool reloaded=capture==QAGameOverRetryProbe::Capture::reloaded;
                            std::string path(qa_capture);
                            if(path.size()>=5&&path.compare(path.size()-5,5,".rgba")==0)path.resize(path.size()-5);
                            path+=reloaded?".retry.rgba":".game-over.rgba";
                            if(!qa_write_capture(path,app.queued_pixels)){
                                std::fprintf(stderr,"Game Over QA capture failed.\n");break;
                            }
                            std::fprintf(stderr,"QA_GAME_OVER_CAPTURE %s scene=%llu room=%04X\n",
                                reloaded?"retry":"menu",(unsigned long long)app.prepared_scene_serial,
                                (unsigned)app.snapshot.current_room);
                        }
                    }
                    if(qa_r003_handoff&&app.snapshot.current_room==3&&app.snapshot.game_state==4){
                        qa_r003_last=app.prepared_scene_serial;
                        if(!qa_r003_first)qa_r003_first=qa_r003_last;
                        ++qa_r003_frames;
                        const int cut=app.snapshot.event_number==2?app.snapshot.event_cut:-1;
                        if(cut>=0&&cut!=qa_r003_cut){
                            qa_r003_cut=cut;
                            std::fprintf(stderr,"QA_R003_PRESENTED cut=%d scene=%llu\n",cut,
                                (unsigned long long)qa_r003_last);
                        }
                    }
                    if(qa_r003_last&&!qa_retry.handoff_tick&&app.snapshot.current_room==0x105&&app.snapshot.game_state==4){
                        qa_r105_last=app.prepared_scene_serial;
                        if(!qa_r105_first){
                            qa_r105_first=qa_r105_last;
                            std::fprintf(stderr,"QA_R105_PRESENTED scene=%llu tick=%llu\n",
                                (unsigned long long)qa_r105_first,(unsigned long long)app.snapshot.ticks);
                        }
                        ++qa_r105_frames;
                    }
                    if(qa_r003&&app.snapshot.current_room==2&&app.snapshot.game_state==4){
                        qa_r002_last=app.prepared_scene_serial;
                        if(!qa_r002_first)qa_r002_first=qa_r002_last;
                        ++qa_r002_frames;
                        const int cut=app.snapshot.event_number==4?app.snapshot.event_cut:-1;
                        if(cut>=0&&cut!=qa_r002_cut){
                            qa_r002_cut=cut;
                            if(cut==0)qa_ev04_first_cut=qa_r002_last;
                            std::fprintf(stderr,"QA_R002_PRESENTED event=4 cut=%d scene=%llu tick=%llu\n",cut,
                                (unsigned long long)qa_r002_last,(unsigned long long)app.snapshot.ticks);
                        }
                    }
                    if(qa_r102&&app.snapshot.current_room==0x102&&app.snapshot.game_state==4){
                        qa_r102_last=app.prepared_scene_serial;
                        if(!qa_r102_first)qa_r102_first=qa_r102_last;
                        ++qa_r102_frames;
                        qa_r102_walk.observe_frame(app.snapshot,qa_r102_last,qa_r102_frames);
                        qa_r102_punch.presented(qa_r102_last);
                    }
                    qa_control.presented(app.prepared_scene_serial);
                    qa_repeat_square.presented(app.prepared_scene_serial);
                    if(qa_capture_scenes.enabled?(qa_last_capture_scene&&qa_last_capture_scene==app.prepared_scene_serial):
                       app.prepared_scene_serial>=qa_capture_frame&&app.prepared_scene_serial<=qa_last_capture_scene){
                        std::fprintf(stderr,"QA_CAPTURE_PRESENTED %llu\n",(unsigned long long)app.prepared_scene_serial);
                    }
                    if(qa_cap_present==QATickCap::complete){
                        app.display_pending=false;result=finish_qa_tick_cap(true);break;
                    }
                    if(qa_r102_walk.complete){result=0;break;}
                    if(qa_r102_punch.applies(app.snapshot)&&qa_r102_punch.press_room_frame&&
                       qa_r102_frames==qa_r102_punch.press_room_frame+QAR102PunchProbe::capture_count){
                        result=qa_r102_punch.hit_scene&&qa_r102_last>=qa_r102_punch.hit_scene+10&&
                            qa_captured==qa_capture_count?0:5;
                        break;
                    }
                    if(qa_pad_tape.presented(app.snapshot,app.prepared_scene_serial)){
                        const std::string victory=std::string(qa_capture)+".battle-won.rgba";
                        if(!qa_write_capture(victory,app.queued_pixels)||
                           !qa_write_capture(victory+".world.rgba",app.world_pixels)){
                            std::fprintf(stderr,"R100 victory QA capture failed.\n");break;
                        }
                        if(!qa_after_victory){result=0;break;}
                    }else if(qa_after_victory&&qa_pad_tape.victory_scene&&++qa_postwin_frames==qa_after_victory&&
                             app.snapshot.current_room==0x100&&app.snapshot.game_state==4&&
                             app.snapshot.player_hp&&app.snapshot.player_hp<0x8000){
                        const std::string followthrough=std::string(qa_capture)+".post-victory.rgba";
                        if(!qa_write_capture(followthrough,app.queued_pixels)||
                           !qa_write_capture(followthrough+".world.rgba",app.world_pixels)){
                            std::fprintf(stderr,"R100 post-victory QA capture failed.\n");break;
                        }
                        qa_postwin_scene=app.prepared_scene_serial;
                        result=0;
                        break;
                    }
                    if((!qa_retry.enabled&&qa_repeat_square.complete())||qa_retry.reloaded_scene){result=0;break;}
                }
                if(qa_cap_present==QATickCap::complete){
                    app.display_pending=false;result=finish_qa_tick_cap(true);break;
                }
#endif
                app.display_pending=false;
            }
#ifdef GH_NATIVE_STARTUP_QA
            if(qa_confirm){
                qa_title.sample(app.snapshot,qa_input,qa_new_game,qa_load&&!qa_raw_tape_path);
                const bool retry_confirm=qa_retry.enabled&&
                    qa_retry.wants_confirm(app.snapshot,gh_startup_host_qa_game_over_state(app.host));
                if(retry_confirm)gh_native_input_key(&qa_input,'Z',1);
                const bool retry_owns_input=qa_retry.enabled&&(qa_retry.menu_scene||app.snapshot.player_state[0]==2);
                gh_native_gamepad_sample pad={};
                if(qa_raw_tape_path)pad=qa_raw_tape.at(static_cast<size_t>(app.snapshot.ticks));
                else if(qa_pad_tape.enabled)pad=qa_pad_tape.sample(app.snapshot);
                else if(!retry_owns_input)
                    pad=qa_repeat_square.enabled?qa_repeat_square.sample(app.snapshot):qa_control.sample(app.snapshot);
                if(qa_r003&&app.snapshot.current_room==0x105&&app.snapshot.game_state==4&&
                   app.snapshot.scene_frame_ready&&app.snapshot.ticks>3326&&(app.snapshot.ticks&1)){
                    pad.connected=1;
                    pad.buttons=0x2000;
                }
                if(qa_r003&&app.snapshot.current_room==2&&app.snapshot.game_state==4&&app.snapshot.save_map_active)
                    pad=qa_save_map.sample(app.snapshot,qa_r002_last);
                if(qa_r102&&qa_load&&app.snapshot.current_room==0x20&&app.snapshot.save_map_active)
                    pad=qa_save_map.sample(app.snapshot,app.prepared_scene_serial);
                if(qa_r102_walk.applies(app.snapshot))pad=qa_r102_walk.sample(app.snapshot,qa_r102_frames);
                if(qa_r102_punch.applies(app.snapshot))pad=qa_r102_punch.sample_live(app.host,app.snapshot,qa_r102_frames);
                if(!gh_native_input_tick_device(&qa_input,app.snapshot.work,&pad,&input))break;
                if(qa_raw_tape_path)qa_trace_raw_pad(app.snapshot.ticks,pad);
                if(retry_confirm)qa_retry.record_confirm(app.snapshot.ticks,input);
            }
#endif
            host_error=gh_startup_host_set_input(app.host,&input);if(host_error!=GH_HOST_OK)break;
#ifdef GH_NATIVE_STARTUP_QA
            app.qa_skip_geometry=qa_pad_tape.enabled&&qa_draw_skip.contains(app.snapshot.ticks+1);
#endif
            gh_host_phase phase=app.timing.measure(NativeStageTiming::Host,[&]{return gh_startup_host_tick(app.host);});
            if(app.window_error==GH_WINDOW_CLOSED){result=0;break;}
            host_error=gh_startup_host_snapshot(app.host,&app.snapshot);if(host_error!=GH_HOST_OK)break;
            if(app.peripheral_latest_tick==app.snapshot.ticks)input=app.peripheral_latest;
#ifdef GH_NATIVE_STARTUP_QA
            if(qa_confirm)qa_peripheral.trace_input(app.snapshot.ticks,input);
#endif
            if(trace_native_input)write_native_input_trace(app,input,synthetic_input);
            write_native_enemy_observation(app);
#ifdef GH_NATIVE_STARTUP_QA
            if(qa_raw_tape_path)qa_trace_native_state(app.host,app.snapshot,input);
#endif
#ifdef GH_NATIVE_STARTUP_QA
            if(qa_r003&&!qa_r003_handoff&&app.snapshot.current_room==0x20&&
               app.snapshot.game_state==5&&app.snapshot.next_room==0x100){
                host_error=gh_startup_host_qa_r003_title_handoff(app.host);
                if(host_error!=GH_HOST_OK){std::fprintf(stderr,"QA R003 handoff mismatch.\n");break;}
                qa_r003_handoff=app.snapshot.ticks;
            }
            qa_r102_punch.observe(app.host,app.snapshot,input);
            qa_control.observe(app.snapshot,input);
            qa_repeat_square.observe(app.snapshot,input);
            if(qa_retry.enabled&&qa_retry.confirm_edge)
                qa_retry.observe(app.snapshot,gh_startup_host_qa_game_over_state(app.host));
            if(qa_load&&app.snapshot.mc_load_mode){
                const uint32_t trace=(uint32_t)app.snapshot.mc_load_phase<<16|
                    app.snapshot.mc_phase<<8|app.snapshot.mc_subphase;
                if(trace!=qa_load_trace){
                    std::fprintf(stderr,"QA Title Load tick%llu mode-phase%u control%u/%u slots%08X done%d\n",
                        (unsigned long long)app.snapshot.ticks,(unsigned)app.snapshot.mc_load_phase,
                        app.snapshot.mc_phase,app.snapshot.mc_subphase,app.snapshot.mc_present_mask,app.snapshot.mc_done);
                    qa_load_trace=trace;
                }
            }
            if(app.snapshot.title_live){uint32_t trace=(uint32_t)app.snapshot.title_mode<<16|(uint32_t)app.snapshot.title_phase<<8|app.snapshot.title_subphase;
                if(trace!=qa_title_trace){std::fprintf(stderr,"QA Title tick%llu move%llu mode%u phase%u sub%u timer%u selection%u level%u\n",
                    (unsigned long long)app.snapshot.ticks,(unsigned long long)app.snapshot.title_move_serial,
                    app.snapshot.title_mode,app.snapshot.title_phase,app.snapshot.title_subphase,
                    app.snapshot.title_timer,app.snapshot.title_game_selection,app.snapshot.title_level);qa_title_trace=trace;}
            }
#endif
#ifdef GH_NATIVE_STARTUP_QA
            const bool qa_skip_drawing=qa_draw_skip.contains(app.snapshot.ticks);
            if(qa_pad_tape.enabled&&app.qa_skip_geometry!=qa_skip_drawing){
                std::fprintf(stderr,"Diagnostic geometry interval lost tick alignment.\n");result=5;break;
            }
            if(qa_skip_drawing){
                if(!app.snapshot.scene_frame_ready||app.snapshot.game_state!=4||app.snapshot.current_room==0x20||app.display_pending){
                    std::fprintf(stderr,"QA draw skip reached non-gameplay or pending display boundary.\n");result=5;break;
                }
                qa_draw_skip.skip(app.snapshot.ticks,app.snapshot.scene_frame_serial,app.prepared_scene_serial);
                // Never certify retained pixels as this skipped frame's display history.
                app.display_base0_known=false;app.frame_building=false;
            }else
#endif
            if(app.snapshot.mc_frame_ready&&app.snapshot.mc_frame_serial!=app.prepared_mc_serial){
                gh_id_error error=prepare_ui_display(app,false);
                if(error!=GH_ID_OK){std::fprintf(stderr,"Native MC OT preparation failed: %u\n",(unsigned)error);break;}
            }else if(app.snapshot.scene_frame_ready&&app.snapshot.scene_frame_serial!=app.prepared_scene_serial){
                gh_id_error error=prepare_ui_display(app,true);
                if(error!=GH_ID_OK){std::fprintf(stderr,"Native scene OT preparation failed: %u\n",(unsigned)error);break;}
#ifdef GH_NATIVE_STARTUP_QA
                const bool controlled_scene=qa_r003_handoff&&app.snapshot.current_room==2&&
                    app.snapshot.game_state==4&&app.snapshot.event_number==4&&
                    app.snapshot.event_cut==1&&app.snapshot.event_cut_frame>=8.0f;
                const bool r102_scene=(qa_r003_handoff||qa_load)&&app.snapshot.current_room==0x102&&app.snapshot.game_state==4;
                const bool capture_due=!qa_r102_punch.enabled||qa_r102_punch.press_room_frame;
                if(qa_capture_scenes.missed(app.snapshot.scene_frame_serial,qa_captured)){
                    std::fprintf(stderr,"Sparse capture scene was not drawn at its exact publication.\n");result=5;break;
                }
                if(qa_capture&&capture_due&&qa_captured<qa_capture_count&&
                   (qa_capture_scenes.enabled?qa_capture_scenes.due(app.snapshot.scene_frame_serial,qa_captured):app.snapshot.scene_frame_serial>=qa_capture_frame)&&
                   (qa_r102?r102_scene:!qa_r003||controlled_scene)){
                    if((qa_capture_count>1||qa_capture_scenes.enabled)&&app.world_pixels.empty()){
                        std::fprintf(stderr,"QA capture range requires the matching pre-UI world frame\n");break;
                    }
                    const std::string path=qa_capture_path(qa_capture,qa_captured,app.snapshot.scene_frame_serial);
                    if(!qa_write_capture(path,app.queued_pixels)){
                        std::fprintf(stderr,"QA scene capture failed\n");break;
                    }
                    if(!app.world_pixels.empty()&&!qa_write_capture(path+".world.rgba",app.world_pixels)){
                        std::fprintf(stderr,"QA pre-UI world capture failed\n");break;
                    }
                    ++qa_captured;qa_last_capture_scene=app.snapshot.scene_frame_serial;
                    std::fprintf(stderr,"QA_WORLD_CAPTURE {\"scene_serial\":%llu,\"world_bytes\":%llu,\"fade_visible\":%u,\"fade_rgba\":\"%08X\",\"fade_alpha\":\"%016llX\",\"presentation_tracking\":true}\n",
                        (unsigned long long)app.snapshot.scene_frame_serial,(unsigned long long)app.world_pixels.size(),app.frame_fade_seen?1u:0u,app.frame_fade.rgba,(unsigned long long)app.frame_fade.alpha);
                    std::fprintf(stderr,"QA scene capture: frame%llu, 512x448 rawRGBA\n",(unsigned long long)app.snapshot.scene_frame_serial);
                    if(controlled_scene)std::fprintf(stderr,
                        "QA_EV04_CAPTURE scene=%llu cut=1 frame=%g\n",
                        (unsigned long long)app.snapshot.scene_frame_serial,(double)app.snapshot.event_cut_frame);
                }
#endif
            }
            if(phase!=GH_HOST_RUNNING){
                // Prefix mode is a bounded developer check. Full execution
                // must report a frontier as unfinished, not successful play.
                result=prefix&&phase==GH_HOST_FRONTIER&&app.presented_mc>0?0:4;break;
            }
            if(max_ticks&&app.snapshot.ticks>=max_ticks){
#ifdef GH_NATIVE_STARTUP_QA
                const auto qa_cap_update=qa_tick_cap.after_update(app.snapshot.ticks,max_ticks,
                    app.display_pending,app.pending_scene,
                    app.pending_scene?app.prepared_scene_serial:app.pending_mc_serial,
                    app.pending_scene?app.presented_scene:app.presented_mc);
                if(qa_cap_update==QATickCap::drain)continue;
                if(qa_cap_update==QATickCap::invalid){result=5;break;}
                result=finish_qa_tick_cap(false);break;
#endif
                result=3;break;
            }
#ifdef GH_NATIVE_STARTUP_QA
            if(qa_draw_skip.contains(app.snapshot.ticks))continue;
            // The fast QA route retains the normal startup and movie pacing.
            if(qa_r102_punch_fast&&(qa_r003_handoff||qa_r102_frames))continue;
#endif
            app.window_error=app.timing.measure(NativeStageTiming::Wait,[&]{return gh_window_wait_frame(app.window,&clock);});
            if(app.window_error!=GH_WINDOW_OK){result=app.window_error==GH_WINDOW_CLOSED?0:1;break;}
        }
    }while(false);
#ifdef GH_NATIVE_STARTUP_QA
    qa_draw_skip.finish();
#endif
    app.timing.flush("loop-exit");
    if(disc)gh_disc_close(disc);
    gh_mc_render_status renderer={};gh_mc_renderer_inspect(app.renderer,&renderer);
    uint32_t system_flags5d8=0,work_flags588=0,work_flags58c=0,work_flags594=0,work_flags598=0,work_flags5e0=0,work_flags5e4=0;
    if(app.snapshot.work){const unsigned char*w=(const unsigned char*)app.snapshot.work;
        std::memcpy(&system_flags5d8,w+0x5d8,4);std::memcpy(&work_flags588,w+0x588,4);std::memcpy(&work_flags58c,w+0x58c,4);std::memcpy(&work_flags594,w+0x594,4);
        std::memcpy(&work_flags598,w+0x598,4);std::memcpy(&work_flags5e0,w+0x5e0,4);std::memcpy(&work_flags5e4,w+0x5e4,4);}

    std::printf("{\"scope\":\"native original startup execution; unfinished source port\","
        "\"playable_game_verified\":false,\"hidden\":%s,\"muted\":%s,\"prefix_mode\":%s,\"synthetic_input\":%s,"
        "\"ticks\":%llu,\"host_phase\":%u,\"host_error\":%u,\"subsystem_error\":%d,"
        "\"frontier_module\":\"%s\",\"frontier\":\"%08X\","
        "\"mc_frames_presented\":%llu,\"mc_frame_serial\":%llu,\"mc_ui_live\":%s,\"mc_ui_epoch\":%llu,"
        "\"movie_frames_presented\":%llu,\"movie_eof\":%s,\"movie_audio_done\":%s,\"movie_complete\":%s,"
        "\"mc_phase\":%u,\"mc_subphase\":%u,\"mc_error\":%d,\"mc_present_mask\":\"%08X\",\"mc_load_mode\":%u,\"mc_load_phase\":%u,"
        "\"game_state\":%u,\"assets_loaded\":%s,\"room\":\"%04X\",\"next_room\":\"%04X\","
        "\"work_flags584\":\"%08X\",\"work_flags588\":\"%08X\",\"system_flags5d8\":\"%08X\","
        "\"work_flags58c\":\"%08X\",\"work_flags594\":\"%08X\",\"work_flags598\":\"%08X\",\"work_flags5e0\":\"%08X\",\"work_flags5e4\":\"%08X\","
        "\"scene_frames_presented\":%llu,\"scene_frame_serial\":%llu,"
        "\"renderer_error\":%u,\"renderer_frontier\":\"%08X\",\"world_gpu_error\":%u,\"world_frontier\":\"%08X\",\"world_vu_pc\":\"%08X\",\"world_packets_submitted\":%llu,\"effect_post_packets\":%llu,\"effect_sprite_packets\":%llu,\"effect_post_error\":%u,\"window_error\":%u,\"exit_code\":%d,"
        "\"player_updates_completed\":%llu,\"child_updates_completed\":%llu,\"om_updates_completed\":%llu,\"last_move_handle\":%u,\"last_move_entry\":\"%08X\",\"player_update_stage\":%u,\"child_update_stage\":%u,"
        "\"child_update_frontier\":\"%08X\",\"child_forces_complete\":%u,\"child_angles_complete\":%u,\"child_distances_complete\":%u,\"child_finish_complete\":%u,"
        "\"emitter_active\":%u,\"esp_active\":%u,"
        "\"hitarea_diagnostic_ready\":%s,\"scene_stage\":%u,\"hitarea_phase\":%u,\"hitarea_slot\":%u,\"hitarea_node\":%u,"
        "\"hitarea_shape_index\":%u,\"hitarea_shape_flags\":\"%08X\",\"hitarea_shape_kind\":%u,\"hitarea_hit_count\":%d,"
        "\"hitarea_hit_samples\":%u,\"hitarea_hit_indices\":[%u,%u,%u,%u],\"hitarea_hit_kinds\":[%u,%u,%u,%u],\"hitarea_hit_distance_bits\":[%u,%u,%u,%u]}\n",
        show?"false":"true",muted?"true":"false",prefix?"true":"false",synthetic_input?"true":"false",
        (unsigned long long)app.snapshot.ticks,(unsigned)app.snapshot.phase,
        (unsigned)(host_error!=GH_HOST_OK?host_error:app.snapshot.error),app.snapshot.subsystem_error,
        app.snapshot.frontier_module?app.snapshot.frontier_module:"main ELF",app.snapshot.unavailable_entry,
        (unsigned long long)app.presented_mc,(unsigned long long)app.snapshot.mc_frame_serial,
        app.snapshot.mc_ui_live?"true":"false",(unsigned long long)app.snapshot.mc_ui_epoch,
        (unsigned long long)app.presented_movie,app.snapshot.movie_video.video_eof?"true":"false",
        app.snapshot.movie_video.audio_done?"true":"false",app.snapshot.movie_video.complete?"true":"false",
        app.snapshot.mc_phase,app.snapshot.mc_subphase,app.snapshot.mc_error,app.snapshot.mc_present_mask,
        (unsigned)app.snapshot.mc_load_mode,(unsigned)app.snapshot.mc_load_phase,(unsigned)app.snapshot.game_state,
        app.snapshot.game_assets_loaded?"true":"false",app.snapshot.current_room,app.snapshot.next_room,app.snapshot.flags,work_flags588,system_flags5d8,
        work_flags58c,work_flags594,work_flags598,work_flags5e0,work_flags5e4,
        (unsigned long long)app.presented_scene,(unsigned long long)app.snapshot.scene_frame_serial,(unsigned)renderer.id_error,renderer.frontier,
        (unsigned)app.world_gpu_error,app.world_frontier,app.world_vu_pc,(unsigned long long)app.world_packets,
        (unsigned long long)app.effect_post_packets,(unsigned long long)app.effect_sprite_packets,(unsigned)app.effect_post_error,
        (unsigned)app.window_error,result,
        (unsigned long long)app.snapshot.player_updates_completed,(unsigned long long)app.snapshot.child_updates_completed,(unsigned long long)app.snapshot.om_updates_completed,
        app.snapshot.last_move_handle,app.snapshot.last_move_entry,app.snapshot.player_update_stage,app.snapshot.child_update_stage,
        app.snapshot.child_update_frontier,app.snapshot.child_forces_complete,app.snapshot.child_angles_complete,app.snapshot.child_distances_complete,app.snapshot.child_finish_complete,
        app.snapshot.emitter_active,app.snapshot.esp_active,
        app.snapshot.hitarea_diagnostic_ready?"true":"false",
        app.snapshot.scene_stage,app.snapshot.hitarea_phase,app.snapshot.hitarea_slot,app.snapshot.hitarea_node,
        app.snapshot.hitarea_shape_index,app.snapshot.hitarea_shape_flags,app.snapshot.hitarea_shape_kind,app.snapshot.hitarea_hit_count,
        (unsigned)app.snapshot.hitarea_hit_samples,
        app.snapshot.hitarea_hit_indices[0],app.snapshot.hitarea_hit_indices[1],app.snapshot.hitarea_hit_indices[2],app.snapshot.hitarea_hit_indices[3],
        app.snapshot.hitarea_hit_kinds[0],app.snapshot.hitarea_hit_kinds[1],app.snapshot.hitarea_hit_kinds[2],app.snapshot.hitarea_hit_kinds[3],
        app.snapshot.hitarea_hit_distance_bits[0],app.snapshot.hitarea_hit_distance_bits[1],app.snapshot.hitarea_hit_distance_bits[2],app.snapshot.hitarea_hit_distance_bits[3]);
#ifdef GH_NATIVE_STARTUP_QA
    if(qa_confirm&&!qa_peripheral.finish()){
        std::fprintf(stderr,"QA peripheral input tape was not fully consumed\n");result=1;
    }
#endif
    const char *voice_tag=trace_native_input?"NATIVE_ATTACHED_VOICE_FAILURE":nullptr;
    if(trace_native_input&&app.snapshot.player_frontier_line&&app.snapshot.player_update_frontier&&
       app.snapshot.player_update_frontier==app.snapshot.unavailable_entry)
        std::fprintf(stderr,"NATIVE_PLAYER_FRAME_STOP {\"file\":\"game_player_frame.c\",\"line\":%u,"
            "\"pc\":\"%08X\",\"state_entry\":\"%08X\",\"stage\":%u}\n",
            app.snapshot.player_frontier_line,app.snapshot.player_update_frontier,
            app.snapshot.player_state_entry,app.snapshot.player_update_stage);
#ifdef GH_NATIVE_STARTUP_QA
    if(qa_confirm)voice_tag="QA_ATTACHED_VOICE_FAILURE";
#endif
    const auto &voice_failure=app.snapshot.attached_voice_failure;
    if(voice_tag&&voice_failure.frontier&&voice_failure.frontier==app.snapshot.unavailable_entry)
        std::fprintf(stderr,"%s {\"pc\":\"%08X\",\"bank\":%d,\"program\":%d,\"part\":%d,"
            "\"flags\":\"%08X\",\"delay\":%d,\"status\":%d,\"update\":%u,\"position_mode\":%u,"
            "\"actor_kind\":%u,\"actor_dependency\":%u,\"actor_stamp\":%d,\"combat_profile\":%u,\"actor_state_known\":%u,\"actor_state\":%u,\"actor_phase\":%u,\"actor_variant\":%u}\n",
            voice_tag,voice_failure.frontier,voice_failure.bank,voice_failure.program,voice_failure.part_index,
            voice_failure.flags,voice_failure.delay,(int)voice_failure.status,(unsigned)voice_failure.during_update,
            (unsigned)voice_failure.position_mode,(unsigned)voice_failure.actor_kind,voice_failure.actor_dependency,
            voice_failure.actor_stamp,(unsigned)voice_failure.combat_profile,(unsigned)voice_failure.actor_state_known,
            (unsigned)voice_failure.actor_state,(unsigned)voice_failure.actor_phase,(unsigned)voice_failure.actor_variant);
#ifdef GH_NATIVE_STARTUP_QA
    qa_repeat_square.report();
    qa_pad_tape.report();
    if(qa_after_victory)std::fprintf(stderr,"QA_R100_POST_VICTORY {\"frames\":%llu,\"scene\":%llu,"
        "\"player_hp\":%u,\"scenario_flags\":%u}\n",
        (unsigned long long)qa_postwin_frames,(unsigned long long)qa_postwin_scene,
        unsigned(app.snapshot.player_hp),app.snapshot.r100_scenario_flags);
    if(qa_retry.enabled)
        std::fprintf(stderr,"QA_GAME_OVER_STATUS {\"room\":%u,\"menu_scene\":%llu,\"menu_epoch\":%llu,"
            "\"press_tick\":%llu,\"confirm_edge\":%u,\"continue_tick\":%llu,\"continues_before\":%u,"
            "\"continues_after\":%u,\"handoff_tick\":%llu,\"first_reloaded_scene\":%llu,"
            "\"reloaded_scene\":%llu,\"reloaded_epoch\":%llu,\"player_hp\":%u}\n",
            (unsigned)qa_retry.room,(unsigned long long)qa_retry.menu_scene,(unsigned long long)qa_retry.menu_epoch,
            (unsigned long long)qa_retry.press_tick,(unsigned)qa_retry.confirm_edge,
            (unsigned long long)qa_retry.continue_tick,qa_retry.continues_before,qa_retry.continues_after,
            (unsigned long long)qa_retry.handoff_tick,(unsigned long long)qa_retry.first_reloaded_scene,
            (unsigned long long)qa_retry.reloaded_scene,(unsigned long long)qa_retry.reloaded_epoch,
            (unsigned)qa_retry.player_hp);
    if(qa_r003){
        std::fprintf(stderr,"QA_R003_STATUS {\"handoff_tick\":%llu,\"first_scene\":%llu,\"last_scene\":%llu,"
            "\"frames\":%llu,\"last_ev02_cut\":%d}\n",(unsigned long long)qa_r003_handoff,
            (unsigned long long)qa_r003_first,(unsigned long long)qa_r003_last,
            (unsigned long long)qa_r003_frames,qa_r003_cut);
        std::fprintf(stderr,"QA_R105_STATUS {\"first_scene\":%llu,\"last_scene\":%llu,\"frames\":%llu}\n",
            (unsigned long long)qa_r105_first,(unsigned long long)qa_r105_last,(unsigned long long)qa_r105_frames);
        std::fprintf(stderr,"QA_R002_STATUS {\"first_scene\":%llu,\"last_scene\":%llu,\"frames\":%llu,\"first_cut_scene\":%llu}\n",
            (unsigned long long)qa_r002_first,(unsigned long long)qa_r002_last,
            (unsigned long long)qa_r002_frames,(unsigned long long)qa_ev04_first_cut);
    }
    if(qa_r102)
        std::fprintf(stderr,"QA_R102_STATUS {\"first_scene\":%llu,\"last_scene\":%llu,\"frames\":%llu}\n",
            (unsigned long long)qa_r102_first,(unsigned long long)qa_r102_last,(unsigned long long)qa_r102_frames);
    qa_r102_walk.report("QA_R102_WALK",qa_r102_frames);
    qa_r102_punch.report("QA_R102_PUNCH");
    if(qa_control.mode)
        std::fprintf(stderr,"QA_CONTROL_STATUS mode=%s saw_event=%u pressed=%u motion_presented=%u\n",
            qa_control.mode,(unsigned)qa_control.saw_event,(unsigned)qa_control.pressed,(unsigned)qa_control.reported_motion);
    const bool gameplay_qa=qa_new_game||qa_load;
    if(gameplay_qa&&app.snapshot.fade){
        const auto &d=app.snapshot;const auto &fade=*d.fade;uint32_t shift=0;
        if(d.work)std::memcpy(&shift,(const uint8_t*)d.work+0x564,4);
        std::fprintf(stderr,"QA_EVENT_BOUNDARY number%d flags%08X state%u phase%u config%08X callee%d clearStage%u clearDetail%d audioFlags%X cameraCuts%u actorRecords%u timingRows%u actorHandle%u actorParts%u actorsInitialized%u accessoryHandle%u jacketAttached%u fadeState%02X count%u time%u from%08X to%08X shift%u\n",
            d.event_number,d.event_flags,(unsigned)d.event_state,(unsigned)d.event_phase,d.event_config_flags,d.event_callee_error,
            d.event_clear_stage,d.event_clear_detail,d.event_audio_flags,d.event_camera_cuts,d.event_actor_records,d.event_timing_rows,
            d.event_actor_handle,d.event_actor_parts,d.event_actors_initialized,d.event_actor_accessory_handle,
            (unsigned)d.event_actor_jacket_attached,(unsigned)fade.state,(unsigned)fade.count,(unsigned)fade.time,
            fade.color_from,fade.color_to,shift);
        std::fprintf(stderr,"QA_EVENT_PLAYBACK cut%d frame%.3f motionCamera%u\n",
            d.event_cut,(double)d.event_cut_frame,(unsigned)d.event_motion_camera_active);
        if(d.scenario_task_failed)std::fprintf(stderr,
            "QA_SCENARIO_TASK {\"slot\":%d,\"stage\":%u}\n",
            d.scenario_task_slot,(unsigned)d.scenario_task_stage);
        if(d.effect_frontier)std::fprintf(stderr,
            "QA_EFFECT_FRONTIER {\"pc\":\"%08X\",\"emitter_slot\":%u,\"emitter_serial\":%u,"
            "\"emitter_mode\":%u,\"particle_class\":%u,\"emitter_step\":%u,\"esp_slot\":%u,\"esp_step\":%u,"
            "\"bank\":%u,\"index\":%u,\"est_flags\":\"%08X\",\"flags\":\"%08X\",\"part_override\":%u,\"est_part\":%u,"
            "\"actor_kind\":%u,\"actor_dependency\":%u,\"actor_stamp\":%u}\n",
            d.effect_frontier,d.effect_emitter_slot,d.effect_emitter_serial,d.effect_emitter_mode,
            d.effect_emitter_class,d.effect_emitter_step,d.effect_esp_slot,d.effect_esp_step,
            d.effect_emitter_bank,d.effect_emitter_index,d.effect_emitter_est_flags,d.effect_emitter_flags,
            d.effect_emitter_part_override,d.effect_emitter_est_part,d.effect_emitter_actor_kind,
            d.effect_emitter_actor_dependency,d.effect_emitter_actor_stamp);
    }
    if(gameplay_qa)for(unsigned i=0;i<app.snapshot.emitter_samples;i++)std::fprintf(stderr,"QA Emitter slot%u bank%u kind%u flags%08X known%u type%u\n",app.snapshot.emitter_slots[i],app.snapshot.emitter_banks[i],app.snapshot.emitter_kinds[i],app.snapshot.emitter_flags[i],app.snapshot.emitter_known[i],app.snapshot.emitter_types[i]);
    if(gameplay_qa&&app.snapshot.current_actor_ready){
        const auto&d=app.snapshot;std::fprintf(stderr,"QA CurrentActor kind%04X flags250%08X state%04X 5B0%08X 5B4%08X 5B8%08X HP548%04X HP54A%04X cooldown54C%08X 5C0XYZ%08X,%08X,%08X\n",d.current_actor_kind,d.current_actor_flags,d.current_actor_state,d.current_actor_5b0,d.current_actor_5b4,d.current_actor_5b8,d.current_actor_hp548,d.current_actor_hp54a,d.current_actor_54c,d.current_actor_5c0[0],d.current_actor_5c0[1],d.current_actor_5c0[2]);
        if(d.current_enemy_placement_ready)std::fprintf(stderr,
            "QA_ENEMY_PLACEMENT {\"handle\":%u,\"stamp\":%u,\"dependency\":\"%04X\","
            "\"appearance\":%u,\"spawn_flags\":\"%08X\",\"phase\":%u,\"variant\":%u,\"serial\":%u,"
            "\"distance_xz_squared_bits\":\"%08X\",\"route_distance_bits\":\"%08X\","
            "\"home_reason\":%u,\"home_timer_bits\":\"%08X\","
            "\"flags_3ac\":\"%04X\",\"flags_16d0\":\"%08X\",\"flags_16d4\":\"%08X\",\"reaction_set_17bd\":%u}\n",
            d.last_move_handle,d.current_enemy_stamp,d.current_enemy_dependency,d.current_enemy_appearance,
            d.current_enemy_spawn_flags,d.current_enemy_phase,d.current_enemy_variant,d.current_enemy_serial,
            d.current_enemy_distance_bits,d.current_enemy_route_bits,d.current_enemy_home_reason,
            d.current_enemy_home_timer_bits,d.current_enemy_flags_3ac,
            d.current_enemy_flags_16d0,d.current_enemy_flags_16d4,d.current_enemy_reaction_set_17bd);
        for(unsigned i=0;i<d.current_b_samples;i++){std::fprintf(stderr,"QA CurrentB index%u group%u generation%u serial%u source_present%u source_known%u source_kind%04X words00..6C",d.current_b_index[i],d.current_b_group[i],d.current_b_generation[i],d.current_b_serial[i],d.current_b_source_present[i],d.current_b_source_known[i],d.current_b_source_kind[i]);for(unsigned j=0;j<28;j++)std::fprintf(stderr," %08X",d.current_b_words[i][j]);std::fprintf(stderr,"\n");}
    }
    if(gameplay_qa&&app.snapshot.hitarea_diagnostic_ready){
        std::fprintf(stderr,"QA HitArea source slot%u actor_present%u actor_kind%04X flags250%08X cooldown54C%08X unitflags%08X excluded38%08X sameplayer%u\n",app.snapshot.hitarea_slot,app.snapshot.hitarea_actor_present,app.snapshot.hitarea_actor_kind,
            app.snapshot.hitarea_actor_flags,app.snapshot.hitarea_actor_cooldown_bits,app.snapshot.hitarea_source_unit_flags,app.snapshot.hitarea_source_excluded_token,app.snapshot.hitarea_source_is_player);
        for(unsigned i=0;i<app.snapshot.hitarea_hit_samples;i++)std::fprintf(stderr,"QA HitArea target%u shape%u unit_known%u slot%u actor_present%u actor_kind%04X raw30%08X flags250%08X cooldown54C%08X same_source_actor%u\n",
            i,app.snapshot.hitarea_hit_indices[i],app.snapshot.hitarea_hit_unit_known[i],app.snapshot.hitarea_hit_unit_slots[i],
            app.snapshot.hitarea_hit_actor_present[i],app.snapshot.hitarea_hit_actor_kinds[i],app.snapshot.hitarea_hit_actor_tokens[i],
            app.snapshot.hitarea_hit_actor_flags[i],app.snapshot.hitarea_hit_actor_cooldown_bits[i],app.snapshot.hitarea_hit_same_actor[i]);
    }
#endif
    if(app.host){gh_host_error cleanup=gh_startup_host_destroy(app.host);if(cleanup!=GH_HOST_OK){std::fprintf(stderr,"Native host cleanup failed: %u\n",(unsigned)cleanup);result=1;}}
    gh_static_world_queue_destroy(app.world_queue);gh_actor_world_queue_destroy(app.actor_queue);gh_model_renderer_destroy(app.world_renderer);
    gh_mc_renderer_destroy(app.renderer);gh_window_destroy(app.window);
    return result;
}

int wmain(int argc, wchar_t **argv)
{
#ifndef GH_NATIVE_STARTUP_QA
    std::vector<std::wstring> defaults;
    std::vector<wchar_t *> default_argv;
    if (argc == 1) {
        std::filesystem::path executable;
        gh_native_launch_paths paths;
        std::wstring error;
        if (!gh_native_executable_path(executable, error) ||
            !gh_native_default_launch(executable, paths, error)) {
            std::unique_ptr<char, decltype(&std::free)> message(
                gh_windows_utf8_argument(error.c_str()), &std::free);
            std::fprintf(stderr, "Cannot start without arguments: %s\n"
                "Place one top-level ISO and ffmpeg.exe beside the executable, or use the project's fixed main build\n"
                "with one ISO in the project root and one .tools/ffmpeg-*/bin/ffmpeg.exe.\n"
                "Default card: saves/slot0 under the selected resource directory.\n",
                message ? message.get() : "Windows path discovery failed.");
            usage();
            return 2;
        }
        defaults = {argv[0], L"--iso", paths.iso.wstring(), L"--profile", paths.profile.wstring(),
                    L"--ffmpeg", paths.ffmpeg.wstring(), L"--show"};
        const char *trace = std::getenv("GODHAND_TRACE_NATIVE_INPUT");
        if (trace && std::strcmp(trace, "1") == 0)
            defaults.emplace_back(L"--trace-native-input");
        const char *test_mute = std::getenv("GODHAND_TEST_MUTED");
        if (test_mute && std::strcmp(test_mute, "1") == 0)
            defaults.emplace_back(L"--muted");
        for (auto &argument : defaults) default_argv.push_back(argument.data());
        argc = static_cast<int>(default_argv.size());
        argv = default_argv.data();
    }
#endif
    std::vector<std::unique_ptr<char, decltype(&std::free)>> arguments;
    arguments.reserve(argc);
    std::vector<char *> utf8_argv(static_cast<size_t>(argc) + 1, nullptr);
    for (int index = 0; index < argc; ++index) {
        arguments.emplace_back(gh_windows_utf8_argument(argv[index]), &std::free);
        if (!arguments.back()) {
            std::fprintf(stderr, "Cannot decode Windows command-line argument %d as UTF-8.\n", index);
            return 2;
        }
        utf8_argv[index] = arguments.back().get();
    }
    return run_native_application(argc, utf8_argv.data());
}
