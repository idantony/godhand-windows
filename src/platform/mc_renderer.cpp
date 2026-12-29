#include "mc_renderer.h"
#include "render_warm_reset.h"
#include "ui_text_renderer.h"
#include "ui_sprite_renderer.h"
#include "ui_polygon_renderer.h"
#include "../core/id_number.h"
#include "../assets/tim2.h"
#include "../assets/font_texture.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <memory>
#include <vector>
#include <cmath>

struct CachedTexture {const unsigned char *source;uint32_t handle;};
struct QueuedID {
    gh_id_render_view view;
    gh_id_base base;
    gh_id_entry entry;
    uint32_t entry_index,consumer;
    uint16_t z=0;bool z_known=false;
};
enum class CommandKind {ID,FAN,FADE,NUMBER,COVER,MESSAGE,RADAR,CAPTION_PANEL,TITLE_TEXT,PAD_ICON,DEPTH_TEXT,TUTORIAL_PAD_ICON};
struct QueuedMessage {
    gh_id_text_glyph glyph={};
    std::shared_ptr<const std::vector<uint8_t>> atlas;
};
struct QueuedCommand {
    CommandKind kind=CommandKind::ID;
    QueuedID id={};gh_cockpit_fan fan={};gh_fade_draw fade={};gh_ui_fade_context fade_context={};gh_id_texture_quad number={};gh_child_cover_quad cover={};
    std::vector<QueuedMessage> messages;
    size_t message_glyph_count=0;
    gh_id_texture_quad radar={};
    std::vector<gh_id_text_glyph> title_glyphs;
    std::vector<QueuedMessage> tutorial_glyphs;
};
struct gh_mc_renderer {
    gh_ui_text_renderer *text=nullptr;
    gh_ui_sprite_renderer *sprite=nullptr;
    gh_ui_polygon_renderer *polygon=nullptr;
    gh_ui_fade_renderer *fade=nullptr;
    const unsigned char *font_mst=nullptr,*font_msa=nullptr;
    const unsigned char *message_mst=nullptr,*message_msa=nullptr;
    std::shared_ptr<const std::vector<uint8_t>> message_atlas[2];
    const unsigned char *tutorial_mst=nullptr,*tutorial_msa=nullptr;
    std::shared_ptr<const std::vector<uint8_t>> tutorial_atlas[2];
    std::vector<unsigned char> palette,frame,next;
    std::vector<gh_id_text_glyph> glyphs;
    std::vector<CachedTexture> textures;
    std::vector<CachedTexture> polygon_textures;
    std::vector<CachedTexture> fan_textures;
    std::vector<CachedTexture> number_textures;
    std::vector<QueuedCommand> queued;
    gh_mc_render_status status={};
    int32_t language=1;
    bool begun=false;
    bool reference_polygons=false;
    bool flushing=false,queue_failed=false;
};
static bool null_texture(const gh_id_render_view*s,const gh_id_entry*e)
{return e->kind==0&&!e->texture.bytes&&(e->b8a==33||(e->b8a<32&&!s->manager->pair[e->b8a].texture_data.bytes));}
static gh_ui_sprite_state sprite_state(bool original_icon,bool caption_panel)
{
    return {UINT64_C(0x8000000044),caption_panel?0x5001du:original_icon?0x50000u:0x3001du,0x54,0x60,0,1,1,0,0,0};
}
static uint32_t cached_sprite_texture(const gh_mc_renderer *r,const gh_id_texture_quad &quad)
{
    for(const auto &texture:r->textures)
        if(texture.source==quad.texture.source.bytes)return texture.handle;
    return 0;
}
static gh_id_error render_sprite(gh_mc_renderer *r,const gh_id_texture_quad &quad,
    gh_ui_error *gpu,const gh_ui_depth_write *depth,bool original_icon=false,bool caption_panel=false)
{
    if(!r->sprite)*gpu=gh_ui_sprite_create(512,448,&r->sprite);
    if(*gpu!=GH_UI_OK)return GH_ID_UNSUPPORTED;

    gh_ui_sprite_item item={};
    item.quad=quad;
    item.texture=cached_sprite_texture(r,quad);
    if(!item.texture){
        std::vector<unsigned char> rgba((size_t)quad.texture.width*quad.texture.height*4);
        gh_id_error error=gh_id_texture_rgba(&quad.texture,rgba.data(),rgba.size());
        if(error)return error;
        *gpu=gh_ui_sprite_upload(r->sprite,&quad.texture,rgba.data(),rgba.size(),&item.texture);
        if(*gpu!=GH_UI_OK)return GH_ID_UNSUPPORTED;
        r->textures.push_back({quad.texture.source.bytes,item.texture});
    }
    const auto state=sprite_state(original_icon,caption_panel);
    *gpu=gh_ui_sprite_batch_with_depth(r->sprite,&state,&item,1,r->frame.data(),r->next.data(),r->next.size(),depth);
    return *gpu==GH_UI_OK?GH_ID_OK:GH_ID_UNSUPPORTED;
}
static gh_id_error render_indexed_quad(gh_mc_renderer*r,const gh_id_texture_quad&q,gh_ui_error*gpu,
 const gh_ui_depth_write *depth,bool pad_icon=false)
{
    if(!r->polygon)*gpu=gh_ui_polygon_create(512,448,&r->polygon);gh_ui_polygon_item p={};
    for(const auto&t:r->number_textures)if(t.source==q.texture.source.bytes){p.texture=t.handle;break;}
    if (*gpu == GH_UI_OK && !p.texture) {
      std::vector<unsigned char> rgba((size_t)q.texture.width * q.texture.height * 4);
      gh_id_error e = pad_icon ? gh_id_texture_rgba(&q.texture, rgba.data(), rgba.size())
                               : gh_id_number_texture_rgba(&q.texture, rgba.data(), rgba.size());
      if (e)
        return e;
      *gpu =
          gh_ui_polygon_upload_indexed_atlas(r->polygon, &q.texture, rgba.data(), rgba.size(), &p.texture);
      if (*gpu == GH_UI_OK)
        r->number_textures.push_back({q.texture.source.bytes, p.texture});
    }
    /* Number fields slide in from outside the viewport. A complete miss
     * has no color or depth samples, even when the far edge is beyond
     * the polygon kernel's fixed-point input range. */
    if (*gpu == GH_UI_OK && std::isfinite(q.x0) && std::isfinite(q.x1) && std::isfinite(q.y0) &&
        std::isfinite(q.y1) &&
        (q.x0 == q.x1 || q.y0 == q.y1 ||
         (!pad_icon && !q.clip && q.color_mode == 6 && q.font_mode == 5 && q.x0 < q.x1 && q.y0 < q.y1 &&
          (q.x1 <= 0.f || q.y1 <= 0.f || q.x0 >= 512.f || q.y0 >= 448.f)))) {
      r->next = r->frame;
      return GH_ID_OK;
    }
    if(*gpu==GH_UI_OK){auto&v=p.polygon;v.texture=q.texture;v.color=q.color;v.color_mode=q.color_mode;v.font_mode=q.font_mode;v.clip=q.clip;v.alignment=0;
        const float x[]={q.x0,q.x1,q.x0,q.x1},y[]={q.y0,q.y0,q.y1,q.y1},u[]={q.u0,q.u1,q.u0,q.u1},t[]={q.v0,q.v0,q.v1,q.v1};
        std::memcpy(v.x,x,sizeof(x));std::memcpy(v.y,y,sizeof(y));std::memcpy(v.u,u,sizeof(u));std::memcpy(v.v,t,sizeof(t));
        gh_ui_sprite_state state={UINT64_C(0x8000000044),0x3001d,0x54,0x60,0,1,1,0,0,0};
        *gpu=gh_ui_polygon_batch_with_depth(r->polygon,&state,&p,1,r->frame.data(),r->next.data(),r->next.size(),depth);}
    return *gpu==GH_UI_OK?GH_ID_OK:GH_ID_UNSUPPORTED;
}
static gh_id_error zero_texture(gh_mc_renderer*r,const gh_id_render_view*s,const gh_id_entry*e)
{
    /* Current canonical finite geometry only. No inference from guest heap
     * initialization and no substitute visibility/color policy. */
    // The original rotated quad paths collapse coincident corners before rasterization.
    if(e->kind||e->f80!=1||e->b89>4||!std::isfinite(e->draw_rotation)||
       (e->draw_rotation!=0&&e->b89!=0&&e->b89!=3)||
       !std::isfinite(e->f68)||!std::isfinite(e->f6c)||!std::isfinite(e->draw_scale_x)||!std::isfinite(e->draw_scale_y)||!std::isfinite(e->draw_x)||!std::isfinite(e->draw_y))return GH_ID_UNSUPPORTED;
    float w=e->f68*e->draw_scale_x,h=e->f6c*e->draw_scale_y;if(!std::isfinite(w)||!std::isfinite(h)||(w!=0&&h!=0))return GH_ID_UNSUPPORTED;
    if((s->base->mode==6?e->b8d:s->base->mode)!=6||e->h8e!=5)return GH_ID_UNSUPPORTED;
    /* CLAMP0 permits repeat coordinates outside0..1; no sample is taken for
     * zero coverage, but nonfinite serialized ST remains unsupported. */
    for(float uv:e->f70)if(!std::isfinite(uv))return GH_ID_UNSUPPORTED;
    if(e->texture.bytes){
        gh_id_texture texture={};
        const auto error=gh_id_roulette_option_texture(s->base,e,&texture);
        if(error)return error;
        r->next=r->frame;
        return GH_ID_OK;
    }
    if(e->b8a>=32)return GH_ID_BOUNDS;
    const auto&table=s->manager->pair[e->b8a].texture_data;
    auto word=[](const unsigned char*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;};
    if(table.bytes&&table.size>=4){uint32_t count=word(table.bytes),index=(uint32_t)e->b8b+1;
        if(count>(table.size-4)/4||index>count)return GH_ID_BOUNDS;uint32_t offset=word(table.bytes+index*4);size_t end=table.size;
        if(offset<4+(size_t)count*4||offset>=end)return GH_ID_BOUNDS;
        for(uint32_t i=1;i<=count;i++){uint32_t next=word(table.bytes+i*4);if(next&&(next<4+(size_t)count*4||next>table.size))return GH_ID_BOUNDS;if(next>offset&&next<end)end=next;}
        if(end-offset>=4&&!std::memcmp(table.bytes+offset,"TIM2",4)){gh_tim2_picture p={};gh_tim2_error te=gh_tim2_first(table.bytes+offset,end-offset,&p);
            if(te)return te==GH_TIM2_BOUNDS?GH_ID_BOUNDS:GH_ID_UNSUPPORTED;
            unsigned psm=(unsigned)((p.tex0>>20)&63),tw=(unsigned)((p.tex0>>26)&15),th=(unsigned)((p.tex0>>30)&15);
            if(p.clut_type!=3||((p.tex0>>35)&3)||((p.tex0>>51)&63)||((p.tex0>>56)&31)||tw>9||th>9||p.width!=(1u<<tw)||p.height!=(1u<<th)||
               !((p.image_type==4&&psm==20&&p.colors==16&&p.image_size==(size_t)p.width*p.height/2)||(p.image_type==5&&psm==19&&p.colors==256&&p.image_size==(size_t)p.width*p.height)))return GH_ID_UNSUPPORTED;
            for(unsigned i=0;i<p.colors;i++)if(p.clut[i*4+3]>128)return GH_ID_UNSUPPORTED;
            /* Header/upload validated; zero coverage samples no CLUT entry.
             * This is NOT an implementation of positive-area TIM2/T8 decode. */
            r->next=r->frame;return GH_ID_OK;
        }
        if(end-offset>=48&&!(word(table.bytes+offset)&0x80000000u)){
            const unsigned char*bytes=table.bytes+offset;uint64_t tex0=(uint64_t)word(bytes+32)|(uint64_t)word(bytes+36)<<32;
            unsigned psm=(unsigned)((tex0>>20)&63),tw=(unsigned)((tex0>>26)&15),th=(unsigned)((tex0>>30)&15);
            if((psm!=19&&psm!=20)||tw>9||th>9||((tex0>>35)&3)||((tex0>>51)&63)||((tex0>>56)&31))return GH_ID_UNSUPPORTED;
            gh_font_slot packet={};packet.bound=1;packet.mst=bytes;packet.mst_size=end-offset;
            for(unsigned i=0;i<2;i++){packet.table_offset[i]=word(bytes+8+i*4);packet.table_count[i]=(uint16_t)(bytes[16+i*2]|(unsigned)bytes[17+i*2]<<8);if(packet.table_count[i]!=1)return GH_ID_UNSUPPORTED;}
            gh_font_transfer image={},clut={};if(gh_font_transfer_at(&packet,0,0,&image)||gh_font_transfer_at(&packet,1,0,&clut))return GH_ID_UNSUPPORTED;
            size_t expected=((size_t)1<<tw)*((size_t)1<<th)/(psm==20?2:1);
            if(image.width!=64||image.buffer_width!=1||image.destination_base||image.pixel_bytes!=expected||clut.width!=16||clut.height!=16||clut.destination_base)return GH_ID_UNSUPPORTED;
            for(unsigned i=0;i<256;i++)if(clut.pixels[i*4+3]>128)return GH_ID_UNSUPPORTED;
            r->next=r->frame;return GH_ID_OK; /* validated CT32 upload, no sampler needed */
        }
    }
    gh_id_texture t={};bool number=false;gh_id_error error=gh_id_polygon_texture_open(s->manager,e->b8a,(uint32_t)e->b8b+1,&t);
    if(error==GH_ID_UNSUPPORTED){error=gh_id_number_texture_open(s->manager,e->b8a,(uint32_t)e->b8b+1,&t);number=error==GH_ID_OK;}
    if(error)return error;
    std::vector<unsigned char>pixels((size_t)t.width*t.height*4);error=number?gh_id_number_texture_rgba(&t,pixels.data(),pixels.size()):gh_id_polygon_texture_rgba(&t,pixels.data(),pixels.size());if(error)return error;
    r->next=r->frame;return GH_ID_OK; /* GS zero-area strip has no color/Z samples. */
}
extern "C" gh_id_error gh_mc_renderer_create(const void *elf,size_t bytes,int32_t language,gh_mc_renderer **out)
{
    if(!out||language<0||language>6)return GH_ID_ARGUMENT;
    *out=nullptr;gh_id_view palette={};
    gh_id_error e=gh_id_text_palette_from_elf(elf,bytes,&palette);
    if(e!=GH_ID_OK)return e;
    try {
        auto *r=new gh_mc_renderer;
        try {
            r->palette.assign(palette.bytes,palette.bytes+palette.size);r->language=language;
            r->frame.resize(512*448*4);r->next.resize(r->frame.size());r->glyphs.resize(8192);
        }catch(...){delete r;throw;}
        *out=r;return GH_ID_OK;
    }catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
extern "C" void gh_mc_renderer_reset_resources(gh_mc_renderer *r)
{
    if(!r)return;
    gh_ui_text_destroy(r->text);r->text=nullptr;
    gh_ui_sprite_destroy(r->sprite);r->sprite=nullptr;
    gh_ui_polygon_destroy(r->polygon);r->polygon=nullptr;
    gh_ui_fade_destroy(r->fade);r->fade=nullptr;
    r->font_mst=r->font_msa=nullptr;r->textures.clear();r->polygon_textures.clear();r->fan_textures.clear();r->number_textures.clear();
    r->message_mst=r->message_msa=nullptr;
    for(auto &atlas:r->message_atlas)atlas.reset();
    r->tutorial_mst=r->tutorial_msa=nullptr;
    for(auto &atlas:r->tutorial_atlas)atlas.reset();
}
extern "C" gh_id_error gh_mc_renderer_enable_reference_polygons(gh_mc_renderer *r,int enabled)
{if(!r||(enabled!=0&&enabled!=1))return GH_ID_ARGUMENT;if(r->begun)return GH_ID_BUSY;r->reference_polygons=enabled!=0;return GH_ID_OK;}
extern "C" void gh_mc_renderer_destroy(gh_mc_renderer *r)
{if(r){gh_mc_renderer_reset_resources(r);delete r;}}
extern "C" void gh_mc_renderer_begin(gh_mc_renderer *r)
{
    if(!r)return;
    std::fill(r->frame.begin(),r->frame.end(),0);
    for(size_t i=3;i<r->frame.size();i+=4)r->frame[i]=128;
    r->status={};r->begun=true;r->queued.clear();r->queue_failed=false;
}
extern "C" gh_id_error gh_mc_renderer_warm_reset(gh_mc_renderer *r)
{return r?gh_render_reset_ui_builder(*r):GH_ID_ARGUMENT;}
static gh_id_error render_font_group(gh_mc_renderer *r,const gh_font_state *fonts,
    const gh_id_text_glyph *glyphs,size_t count,gh_ui_error *gpu)
{
    const auto &font=fonts->slots[0];
    if(r->text&&(r->font_mst!=font.mst||r->font_msa!=font.msa))gh_mc_renderer_reset_resources(r);
    if(!r->text){
        *gpu=gh_ui_text_create(&font,512,448,&r->text);
        if(*gpu==GH_UI_OK){r->font_mst=font.mst;r->font_msa=font.msa;}
    }
    if(*gpu==GH_UI_OK){
        gh_ui_gs_state state={};
        state.alpha=UINT64_C(0x8000000044);state.test=0x3001d;
        state.tex0=UINT64_C(0x2000000625420000);state.prim=0x156;
        state.colclamp=state.prmodecont=1;
        *gpu=gh_ui_text_batch(r->text,&state,28672,29184,glyphs,count,
            r->frame.data(),r->next.data(),r->next.size());
        if(*gpu==GH_UI_OK)r->status.glyphs+=count;
    }
    return *gpu==GH_UI_OK?GH_ID_OK:GH_ID_UNSUPPORTED;
}

static gh_id_error draw_view(gh_mc_renderer *r,const gh_id_render_view *s,const gh_id_draw_job *job,const gh_ui_depth_write *depth)
{
    if(!r||!r->begun||!s||!job||!job->entry||!s->base||!s->manager)return GH_ID_ARGUMENT;
    if(!r->flushing&&!r->queued.empty())return GH_ID_BUSY;
    gh_id_error error=GH_ID_UNSUPPORTED;gh_ui_error gpu=GH_UI_OK;
    r->status.consumer=job->consumer_address;r->status.opcode=0;r->status.frontier=0;
    if(null_texture(s,job->entry)){r->status.id_error=GH_ID_OK;r->status.gpu_error=0;return GH_ID_OK;}
    try {
        if(job->entry->kind==2){
            if(!s->font||!s->menu)return GH_ID_ARGUMENT;
            gh_id_text_result result={};
            gh_id_text_context context={r->language,512,448,1824,{r->palette.data(),r->palette.size(),0}};
            error=gh_id_text_prepare(s->base,job->entry,s->menu,s->messages,s->font,&context,r->glyphs.data(),r->glyphs.size(),&result);
            r->status.opcode=result.opcode;r->status.frontier=result.frontier_address;
            if(error==GH_ID_OK){
                if(result.icon_count){
                    error=GH_ID_UNSUPPORTED;
                    r->status.frontier=0x2b1300; /* requires plural OT groups */
                }else error=render_font_group(r,s->font,r->glyphs.data(),result.glyph_count,&gpu);
            }
        }else if(job->entry->kind==1){
            gh_id_texture_quad q[10];size_t n=0;error=gh_id_number_prepare(s->manager,s->base,job->entry,q,10,&n,&r->status.frontier);
            if(error==GH_ID_OK&&n!=1){error=GH_ID_UNSUPPORTED;r->status.frontier=0x2c70a8;}
            if(error==GH_ID_OK)error=render_indexed_quad(r,q[0],&gpu,depth);
        }else if(job->entry->kind==0){
            gh_id_texture_quad quad={};
            error=gh_id_texture_quad_prepare(s->manager,s->base,job->entry,&quad);
            if(error==GH_ID_OK)error=render_sprite(r,quad,&gpu,depth);
            else if(error==GH_ID_UNSUPPORTED&&r->reference_polygons){
                gh_ui_polygon_item polygon={};
                error=gh_id_texture_polygon_prepare(s->manager,s->base,job->entry,&polygon.polygon);
                if(error==GH_ID_OK){
                    if(!r->polygon)gpu=gh_ui_polygon_create(512,448,&r->polygon);
                    bool found=false;
                    for(const auto &t:r->polygon_textures)if(t.source==polygon.polygon.texture.source.bytes){polygon.texture=t.handle;found=true;break;}
                    if(gpu==GH_UI_OK&&!found){
                        std::vector<unsigned char> rgba((size_t)polygon.polygon.texture.width*polygon.polygon.texture.height*4);
                        error=gh_id_polygon_texture_rgba(&polygon.polygon.texture,rgba.data(),rgba.size());
                        if(error==GH_ID_OK){gpu=gh_ui_polygon_upload(r->polygon,&polygon.polygon.texture,rgba.data(),rgba.size(),&polygon.texture);
                            if(gpu==GH_UI_OK)r->polygon_textures.push_back({polygon.polygon.texture.source.bytes,polygon.texture});}
                    }
                    if(error==GH_ID_OK&&gpu==GH_UI_OK){
                        gh_ui_sprite_state state={};state.alpha=UINT64_C(0x8000000044);state.test=0x3001d;
                        state.prim=0x54;state.tex1=0x60;state.colclamp=state.prmodecont=1;
                        gpu=gh_ui_polygon_batch_with_depth(r->polygon,&state,&polygon,1,r->frame.data(),r->next.data(),r->next.size(),depth);
                    }
                }
            }
        }
        if(error==GH_ID_UNSUPPORTED&&gpu==GH_UI_OK&&job->entry->kind==0)error=zero_texture(r,s,job->entry);
        if(gpu!=GH_UI_OK)error=GH_ID_UNSUPPORTED;
        if(error==GH_ID_OK){r->frame.swap(r->next);++r->status.jobs;}
    }catch(const std::bad_alloc&){error=GH_ID_MEMORY;}
    r->status.id_error=error;r->status.gpu_error=(unsigned)gpu;if(error!=GH_ID_OK&&!r->status.frontier)r->status.frontier=job->consumer_address;
#if defined(GH_NATIVE_STARTUP_QA)
    if(error!=GH_ID_OK){const auto&e=*job->entry;std::fprintf(stderr,"QA ID render error%d gpu%u base%d resource%d entry%u source%u kind%u consumer%08X frontier%08X slot%u item%u align%u rot%.9g f80%.9g xy%.9g,%.9g scale%.9g,%.9g dim%.9g,%.9g UV%.9g,%.9g,%.9g,%.9g color%08X bank%u depth%d overrideBytes%zu\n",(int)error,(unsigned)gpu,s->base->id,s->base->resource_number,job->entry_index,e.source_index,e.kind,job->consumer_address,r->status.frontier,e.b8a,(unsigned)e.b8b+1,e.b89,(double)e.draw_rotation,(double)e.f80,(double)e.draw_x,(double)e.draw_y,(double)e.draw_scale_x,(double)e.draw_scale_y,(double)e.f68,(double)e.f6c,(double)e.f70[0],(double)e.f70[1],(double)e.f70[2],(double)e.f70[3],e.color,e.b8d,e.h8e,e.texture.size);}
#endif
    return error;
}
extern "C" gh_id_error gh_mc_renderer_draw_view(gh_mc_renderer *r,const gh_id_render_view *s,const gh_id_draw_job *job)
{return draw_view(r,s,job,nullptr);}
/* DogRace's original three IDBase runs (0/45,1/29,2/6) all submit
 * through 2AAC28. 2AAC78 sets the sprite/digit local Z to zero;
 * text takes its own signed entry+8E via 2AB140..2AB158 instead. */
static bool dograce_native_panel(const gh_id_render_view *view, const gh_id_draw_job *job)
{
  if (view->base->resource_number != 0x14 || view->base->id < 0 || view->base->id > 2)
    return false;
  const unsigned counts[3] = {45, 29, 6};
  return job->entry->source_index < counts[view->base->id];
}
extern "C" gh_id_error gh_mc_renderer_queue_view(gh_mc_renderer *r,const gh_id_render_view *view,const gh_id_draw_job *job,gh_ui_ot_tag *tag)
{
    if(!r||!r->begun||!view||!view->base||!view->manager||!job||!job->entry||!tag)return GH_ID_ARGUMENT;
    if(r->flushing||r->queue_failed||r->status.jobs)return GH_ID_BUSY;
    if(null_texture(view,job->entry)){*tag={0,0,SIZE_MAX};return GH_ID_OK;}
    uint32_t bank;int32_t depth;
    if(job->entry->kind==2){bank=6;depth=2;}
    else if(job->entry->kind==0||job->entry->kind==1){bank=view->base->mode==6?job->entry->b8d:view->base->mode;depth=job->entry->h8e;}
    else return GH_ID_UNSUPPORTED;
    if(r->queued.size()>=8192)return GH_ID_CAPACITY;
    try {
        QueuedCommand command;command.id={*view,*view->base,*job->entry,job->entry_index,job->consumer_address};
        // 2AAC28 creates its own 2C54E8 draw environment for tutorial sprites.
        if(view->base->resource_number==0x1d&&job->entry->kind==0&&job->consumer_address==0x2aaef0){
            command.id.z=65535;
            command.id.z_known=true;
        }
        // 1406C4 and 1406F4 draw the middle-boss bars and backdrop
        // through 2AAC28. Its local +30 is zeroed at 2AAC78 before
        // 2C5EA8 fetches Z for each vertex of the textured strip.
        // 13F330 creates the shared backdrop with ID 0 and each actor's bar with ID 1.
        const bool boss_panel =
            bank == 6 && depth == 5 &&
            ((view->base->resource_number == 3 && view->base->id == 0) ||
             (view->base->resource_number == 0x0d && (view->base->id == 0 || view->base->id == 1)));
        // R501's resource 18h submits sprites, digits and room labels together.
        // 2AAC78 clears local +30 before 2AAEF0 and 2AAFF0 share it.
        const bool cannon = view->base->resource_number == 0x18;
        if ((view->base->resource_number == 7 || boss_panel || cannon || dograce_native_panel(view,job)) && job->entry->kind == 0 &&
            job->consumer_address == 0x2aaef0) {
          // Chapter map 1640E8 and single-boss Trans 13CF20 call 2AAC28,
          // which writes zero to its local draw environment +30.
          command.id.z = 0;
          command.id.z_known = true;
        }
        if(job->entry->kind==1){gh_id_texture_quad digits[10];size_t n=0;gh_id_error e=gh_id_number_prepare(view->manager,view->base,job->entry,digits,10,&n,&r->status.frontier);if(e)return e;
            if(n!=1){r->status.frontier=0x2c70a8;return GH_ID_UNSUPPORTED;}command.kind=CommandKind::NUMBER;command.number=digits[0];}
        r->queued.push_back(command);*tag={bank,depth,r->queued.size()-1};
        return GH_ID_OK;
    }catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
extern "C" gh_id_error gh_mc_renderer_queue_fan(gh_mc_renderer*r,const gh_cockpit_fan*fan,gh_ui_ot_tag*tag)
{
    if(!r||!r->begun||!fan||!fan->ready||!tag)return GH_ID_ARGUMENT;
    if(r->flushing||r->queue_failed||r->status.jobs)return GH_ID_BUSY;
    if(fan->bank!=6||fan->depth!=5||fan->texture.width!=16||fan->texture.height!=16||!fan->texture.source.bytes)return GH_ID_UNSUPPORTED;
    if(r->queued.size()>=8192)return GH_ID_CAPACITY;
    try {QueuedCommand c;c.kind=CommandKind::FAN;c.fan=*fan;r->queued.push_back(c);*tag={6,5,r->queued.size()-1};return GH_ID_OK;}
    catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
static gh_id_error append_tutorial_glyph(gh_mc_renderer *r,const gh_font_slot &font,
    const gh_id_text_glyph &glyph,std::vector<QueuedMessage> &output)
{
    const unsigned parity=glyph.quad.palette_parity;
    if(!font.bound||!font.mst||!font.msa||parity>1||glyph.quad.slot)
        return GH_ID_UNSUPPORTED;
    if(font.mst!=r->tutorial_mst||font.msa!=r->tutorial_msa){
        for(auto &atlas:r->tutorial_atlas)atlas.reset();
        r->tutorial_mst=font.mst;
        r->tutorial_msa=font.msa;
    }
    auto &atlas=r->tutorial_atlas[parity];
    if(!atlas){
        auto decoded=std::make_shared<std::vector<uint8_t>>(512*256*4);
        if(gh_font_atlas_bank_rgba(&font,parity,decoded->data(),decoded->size()))
            return GH_ID_UNSUPPORTED;
        atlas=std::move(decoded);
    }
    int discarded=0;
    if(gh_scene_message_glyph_discarded(&glyph,atlas->data(),atlas->size(),&discarded))
        return GH_ID_UNSUPPORTED;
    if(!discarded)output.push_back({glyph,atlas});
    return GH_ID_OK;
}

/* Original 2AB11C selects the ID bank at depth 5. 2AB154 supplies
 * the entry's signed +8E as vertex Z, including the cockpit prompts. */
static bool results_unlock_message(const gh_id_render_view *view, const gh_id_draw_job *job)
{
  return view->base->resource_number == 0x1a && view->base->id == 0 && job->entry->kind == 2 &&
         job->entry->message >= 0x1000 && job->entry->message <= 0x1002 &&
         job->consumer_address == 0x2ab0b8;
}

static bool cockpit_prompt(const gh_id_render_view *view, const gh_id_draw_job *job)
{
  return view->base->resource_number == 1 && view->base->id == 4 && job->entry->kind == 2 &&
         job->consumer_address == 0x2ab0b8;
}

static bool packed_label(const gh_id_render_view *view, const gh_id_draw_job *job)
{
  if (job->consumer_address != 0x2ab0b8 || job->entry->kind != 2 || !view->base->packed.bytes)
    return false;
  // 2AEAD0 switches the text source, not the depth of the font packet.
  const unsigned bank = job->entry->message >> 12;
  if (bank == 3)
    return view->menu && view->menu->texture_data.bytes;
  return bank == 2 && view->messages && view->messages->initialized && view->messages->cursor.bytes;
}

static gh_id_error queue_text_groups(gh_mc_renderer *r,const gh_id_render_view *view,
    const gh_id_draw_job *job,uint16_t chapter_message,gh_ui_ot_tag *tags,size_t capacity,size_t *count)
{
    if(!view->font||!view->menu)return GH_ID_ARGUMENT;
    gh_id_text_result result={};
    const gh_id_text_context context={r->language,512,448,1824,{r->palette.data(),r->palette.size(),0}};
    gh_id_error status=gh_id_text_prepare_with_chapter(view->base,job->entry,view->menu,view->messages,view->font,
        &context,chapter_message,r->glyphs.data(),r->glyphs.size(),&result);
    if(status){r->status.opcode=result.opcode;r->status.frontier=result.frontier_address;return status;}
    const bool has_font=result.glyph_count>result.icon_count;
    const size_t group_count=result.icon_count+(has_font?1u:0u);
    if(group_count>capacity||group_count>8192-r->queued.size())return GH_ID_CAPACITY;
    if(group_count&&!tags)return GH_ID_ARGUMENT;
    const bool tutorial=view->base->resource_number==0x1d;
    const bool chapter_map=view->base->resource_number==7&&job->consumer_address==0x2ab0b8;
    const bool cannon=view->base->resource_number==0x18&&job->entry->message>=0x1002&&
        job->entry->message<=0x1004&&job->consumer_address==0x2ab0b8;
    const bool entry_z=(!tutorial && !chapter_map && packed_label(view,job)) ||
        cannon||cockpit_prompt(view,job)||results_unlock_message(view,job)||
        (dograce_native_panel(view,job)&&job->entry->kind==2&&job->consumer_address==0x2ab0b8);
    const uint32_t font_bank=(tutorial||entry_z)?(view->base->mode==6?job->entry->b8d:view->base->mode):6;
    if(font_bank>=10)return GH_ID_UNSUPPORTED;
    try {
        std::vector<QueuedCommand> groups;
        groups.reserve(group_count);
        if(has_font){
            QueuedCommand text;
            text.kind=(tutorial||chapter_map||entry_z)?CommandKind::DEPTH_TEXT:CommandKind::TITLE_TEXT;
            text.id={*view,*view->base,*job->entry,job->entry_index,job->consumer_address};
            text.title_glyphs.reserve(result.glyph_count-result.icon_count);
            for(size_t i=0;i<result.glyph_count;++i){
                const auto &glyph=r->glyphs[i];
                if(glyph.icon_extent)continue;
                if (tutorial || chapter_map || entry_z) {
                  auto native_glyph = glyph;
                  if (entry_z) {
                    if (job->entry->h8e < 0)
                      return GH_ID_UNSUPPORTED;
                    native_glyph.quad.z = (uint32_t)job->entry->h8e;
                  }
                  status =
                      append_tutorial_glyph(r, view->font->slots[0], native_glyph, text.tutorial_glyphs);
                  if (status) {
                    r->status.frontier = 0x2a53a8;
                    return status;
                  }
                } else
                  text.title_glyphs.push_back(glyph);
            }
            groups.push_back(std::move(text));
        }
        for(size_t i=0;i<result.glyph_count;++i){
            if(!r->glyphs[i].icon_extent)continue;
            QueuedCommand icon;
            icon.kind=tutorial?CommandKind::TUTORIAL_PAD_ICON:CommandKind::PAD_ICON;
            status=gh_id_text_icon_quad(view->manager,&r->glyphs[i],&icon.number);
            if(status){r->status.frontier=0x2b1300;return status;}
            icon.id={*view,*view->base,*job->entry,job->entry_index,job->consumer_address};
            icon.id.z=65535;icon.id.z_known=true;
            groups.push_back(std::move(icon));
        }
        // Original inline icon packets are submitted before 2A5930 closes
        // the font packet. Same-depth ordering remains with the shared OT.
        if(tutorial&&has_font)std::rotate(groups.begin(),groups.begin()+1,groups.end());
        const size_t first=r->queued.size();
        r->queued.reserve(first+groups.size());
        for(size_t i=0;i<groups.size();++i){
            const bool font_group=groups[i].kind==CommandKind::TITLE_TEXT||
                groups[i].kind==CommandKind::DEPTH_TEXT;
            const int32_t depth=font_group&&!tutorial&&!entry_z?2:5;
            r->queued.push_back(std::move(groups[i]));
            tags[i]={font_group?font_bank:6,depth,first+i};
        }
        *count=groups.size();
        return GH_ID_OK;
    }catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}

static gh_id_error queue_view_groups(gh_mc_renderer*r,const gh_id_render_view*view,
    const gh_id_draw_job*job,uint16_t chapter_message,gh_ui_ot_tag*tags,size_t capacity,size_t*count,
    bool scene_messages)
{
    if(!r||!r->begun||!view||!view->base||!view->manager||!job||!job->entry||!count)return GH_ID_ARGUMENT;
    if(r->flushing||r->queue_failed||r->status.jobs)return GH_ID_BUSY;
    if(null_texture(view,job->entry)){*count=0;return GH_ID_OK;}
    if(cockpit_prompt(view,job)||results_unlock_message(view,job)||
       (dograce_native_panel(view,job)&&job->entry->kind==2&&job->consumer_address==0x2ab0b8))
        return queue_text_groups(r,view,job,0,tags,capacity,count);
    /* Original 2AB11C selects base mode/entry bank and depth5;
     * 2AB154 supplies entry h8e as the font Z. Reuse the resident font
     * atlas and depth-preserving native glyph consumer for room labels. */
    if (job->entry->kind == 2 && view->base->resource_number == 0x18 && job->entry->message >= 0x1002 &&
        job->entry->message <= 0x1004 && job->consumer_address == 0x2ab0b8)
      return queue_text_groups(r, view, job, 0, tags, capacity, count);
    if(job->entry->kind==2&&view->base->resource_number==11&&
       (job->entry->message==0x20a4||job->entry->message==0x20a5))
        return queue_text_groups(r,view,job,0,tags,capacity,count);
    /* Direct labels and 9401 insertions both use the scene depth plane.
     * Only the text decoder consumes the chapter number, on an insertion. */
    if (scene_messages && packed_label(view, job))
      return queue_text_groups(r, view, job, chapter_message, tags, capacity, count);
    if(job->entry->kind==2&&view->base->id==25&&view->base->resource_number==1&&
       job->entry->source_index==3&&job->consumer_address==0x2ab0b8)
        return queue_text_groups(r,view,job,0,tags,capacity,count);
    if(job->entry->kind!=1){if(!capacity)return GH_ID_CAPACITY;if(!tags)return GH_ID_ARGUMENT;gh_ui_ot_tag tag;gh_id_error e=gh_mc_renderer_queue_view(r,view,job,&tag);if(e)return e;tags[0]=tag;*count=1;return GH_ID_OK;}
    gh_id_texture_quad digits[10];size_t n=0;gh_id_error e=gh_id_number_prepare(view->manager,view->base,job->entry,digits,10,&n,&r->status.frontier);if(e)return e;
    if(n>capacity||n>8192-r->queued.size())return GH_ID_CAPACITY;if(n&&!tags)return GH_ID_ARGUMENT;
    try {
        size_t first=r->queued.size();r->queued.reserve(first+n);
        for(size_t i=0;i<n;i++){
            QueuedCommand command;command.kind=CommandKind::NUMBER;command.number=digits[i];
            command.id={*view,*view->base,*job->entry,job->entry_index,job->consumer_address};
            if ((view->base->resource_number==7 || view->base->resource_number==0x18 || dograce_native_panel(view,job)) &&
                job->consumer_address==0x2aaff0)
                command.id.z_known=true; /* Same local +30 through 2AAFF0. */
            r->queued.push_back(command);
        }
        for(size_t i=0;i<n;i++)tags[i]={digits[i].color_mode,digits[i].font_mode,first+i};*count=n;return GH_ID_OK;
    }catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
extern "C" gh_id_error
gh_mc_renderer_queue_view_groups_with_chapter(gh_mc_renderer *r, const gh_id_render_view *view,
                                              const gh_id_draw_job *job, uint16_t chapter_message,
                                              gh_ui_ot_tag *tags, size_t capacity, size_t *count)
{
  /* Scene messages share the world depth plane. The boot card caller uses
     * a standalone surface even when both callers resolve the same bank. */
  return queue_view_groups(r, view, job, chapter_message, tags, capacity, count, true);
}
extern "C" gh_id_error gh_mc_renderer_queue_view_groups(gh_mc_renderer *r,const gh_id_render_view *view,
    const gh_id_draw_job *job,gh_ui_ot_tag *tags,size_t capacity,size_t *count)
{
    return queue_view_groups(r,view,job,0,tags,capacity,count,false);
}
extern "C" gh_id_error gh_mc_renderer_queue_view_groups_at_z(gh_mc_renderer *r,const gh_id_render_view *view,
 const gh_id_draw_job *job,gh_ui_ot_tag *tags,size_t capacity,size_t *count,uint16_t z)
{
    // This entry point is used by scene Trans, including text resolved
    // directly from cMenu (3xxx). It does not borrow the packed MSD.
    gh_id_error error = queue_view_groups(r, view, job, 0, tags, capacity, count, true);
    /* Scene Trans (2AAC28) constructs a local draw environment, then
     * clears +30 at 2AAC78. Both 2AAEF0 sprites and the 2AAFF0 digit
     * packets inherit it. Preserve explicit values set by their callers. */
    if (error == GH_ID_OK && ((job->entry->kind == 0 && job->consumer_address == 0x2aaef0) ||
                              (job->entry->kind == 1 && job->consumer_address == 0x2aaff0))) {
      const bool outer =
          view->base->resource_number == 1 || (view->base->resource_number == 0x1a && view->base->id == 0);
      for (size_t i = 0; i < *count; ++i) {
        auto &id = r->queued[tags[i].index].id;
        if (id.z_known)
          continue;
        id.z = outer ? z : 0;
        id.z_known = true;
      }
    }
    return error;
}
extern "C" gh_id_error gh_mc_renderer_queue_radar(gh_mc_renderer *r,
    const gh_cockpit_radar_quad *quad,gh_ui_ot_tag *tag)
{
    if(!r||!r->begun||!quad||!tag)return GH_ID_ARGUMENT;
    if(r->flushing||r->queue_failed||r->status.jobs)return GH_ID_BUSY;
    if(r->queued.size()>=8192)return GH_ID_CAPACITY;

    gh_id_texture_quad sprite={};
    gh_id_error error=gh_id_texture_open_view(&quad->texture,&sprite.texture);
    if(error)return error;
    const bool map_route=sprite.texture.tex0==GH_ID_TIM2_64X64_PSMT8_TEX0&&
        sprite.texture.width==64&&sprite.texture.height==64&&quad->rgba==0x80808080;
    if(sprite.texture.tex0!=GH_ID_RADAR_TEX0&&!map_route)return GH_ID_UNSUPPORTED;
    for(unsigned i=0;i<4;++i){
        const float xy=quad->xy[i],uv=quad->uv[i];
        if(!std::isfinite(xy)||xy<-512||xy>1024||!std::isfinite(uv)||uv<0||uv>1)
            return GH_ID_UNSUPPORTED;
    }
    // 15BCF0 mode1 adds the live XYOFFSET after VFTOI4. Sprite parameters
    // use the resulting screen-relative 12.4 coordinates and separable ST.
    if((int)(quad->xy[0]*16)>=(int)(quad->xy[2]*16)||
       (int)(quad->xy[1]*16)>=(int)(quad->xy[3]*16))return GH_ID_UNSUPPORTED;
    sprite.x0=quad->xy[0];sprite.y0=quad->xy[1];
    sprite.x1=quad->xy[2];sprite.y1=quad->xy[3];
    sprite.u0=quad->uv[0];sprite.v0=quad->uv[1];
    sprite.u1=quad->uv[2];sprite.v1=quad->uv[3];
    sprite.color=quad->rgba;sprite.color_mode=6;sprite.font_mode=5;
    try {
        QueuedCommand command;
        command.kind=CommandKind::RADAR;
        command.radar=sprite;
        r->queued.push_back(command);
        *tag={6,5,r->queued.size()-1};
        return GH_ID_OK;
    }catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
extern "C" gh_id_error gh_mc_renderer_queue_fade(gh_mc_renderer*r,const gh_fade_draw*draw,const gh_ui_fade_context*context,gh_ui_ot_tag*tag)
{
    if(!r||!r->begun||!draw||!context||!tag||!draw->visible)return GH_ID_ARGUMENT;
    if(r->flushing||r->queue_failed||r->status.jobs)return GH_ID_BUSY;
    if(draw->ot_min>=10||!draw->ot_max||draw->ot_max>INT32_MAX)return GH_ID_UNSUPPORTED;
    uint16_t xy[8];if(gh_ui_fade_geometry(draw,context,xy)!=GH_UI_OK)return GH_ID_UNSUPPORTED;
    if(r->queued.size()>=8192)return GH_ID_CAPACITY;
    try {QueuedCommand c;c.kind=CommandKind::FADE;c.fade=*draw;c.fade_context=*context;r->queued.push_back(c);*tag={draw->ot_min,(int32_t)draw->ot_max,r->queued.size()-1};return GH_ID_OK;}
    catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
extern "C" gh_id_error gh_mc_renderer_queue_cover(gh_mc_renderer*r,const gh_child_cover_quad*cover,gh_ui_ot_tag*tag)
{
    if(!r||!r->begun||!cover||!tag)return GH_ID_ARGUMENT;
    if(r->flushing||r->queue_failed||r->status.jobs)return GH_ID_BUSY;
    static const float xyzw[4][4]={{-1,-1,0,1},{513,-1,0,1},{-1,449,0,1},{513,449,0,1}};
    static const float clear[4][4]={{0,0,0,1},{512,0,0,1},{0,448,0,1},{512,448,0,1}};
    const bool z_only=cover->mode==1&&cover->descriptor_flags==0x20&&cover->bank==6&&cover->depth==5&&
        cover->alpha==UINT64_C(0x8000000044)&&cover->test_override==0x32001&&cover->rgba==0x80808080u&&
        !std::memcmp(cover->vertices,clear,sizeof(clear));
    bool known=cover->mode==1&&cover->descriptor_flags==1&&cover->bank==6&&cover->depth==5&&cover->alpha==UINT64_C(0x8000000044)&&cover->test_override==0x3001d;
    for(unsigned i=0;i<4;i++)for(unsigned k=0;k<4;k++)if(cover->vertices[i][k]!=xyzw[i][k])known=false;
    if(!z_only&&(!known||(cover->rgba>>24)>1)){r->status.frontier=0x15b880;return GH_ID_UNSUPPORTED;}
    if(r->queued.size()>=8192)return GH_ID_CAPACITY;
    try {QueuedCommand c;c.kind=CommandKind::COVER;c.cover=*cover;r->queued.push_back(c);*tag={6,5,r->queued.size()-1};return GH_ID_OK;}
    catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
extern "C" gh_id_error gh_mc_renderer_queue_caption_panel(gh_mc_renderer *r,
    const gh_scene_message_glyph_pair *pair,gh_ui_ot_tag tags[10])
{
    if(!r||!r->begun||!pair||!pair->panel||pair->panel_count!=10||!tags)return GH_ID_ARGUMENT;
    if(r->flushing||r->queue_failed||r->status.jobs)return GH_ID_BUSY;
    if(pair->bank!=6||pair->depth!=2||r->queued.size()>8182)return GH_ID_UNSUPPORTED;
    try{
        r->queued.reserve(r->queued.size()+10);
        for(unsigned i=0;i<10;++i){
            QueuedCommand command;
            command.kind=CommandKind::CAPTION_PANEL;
            command.radar=pair->panel[i];
            if(command.radar.x0>command.radar.x1){
                std::swap(command.radar.x0,command.radar.x1);
                std::swap(command.radar.u0,command.radar.u1);
            }
            if(command.radar.y0>command.radar.y1){
                std::swap(command.radar.y0,command.radar.y1);
                std::swap(command.radar.v0,command.radar.v1);
            }
            tags[i]={6,2,r->queued.size()};
            r->queued.push_back(std::move(command));
        }
        return GH_ID_OK;
    }catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}

extern "C" gh_id_error gh_mc_renderer_queue_message(gh_mc_renderer *r,
    const gh_scene_message_glyph_pair *pair, gh_ui_ot_tag tags[2])
{
    if(!r||!r->begun||!pair||!pair->font||!tags)return GH_ID_ARGUMENT;
    if(r->flushing||r->queue_failed||r->status.jobs)return GH_ID_BUSY;
    const auto &font=*pair->font;
    if(pair->bank!=6||pair->depth!=2||pair->font_mode!=0x21||!font.bound||!font.mst||!font.msa)
        return GH_ID_UNSUPPORTED;
    if(r->queued.size()>8190)return GH_ID_CAPACITY;
    const size_t count=pair->count?pair->count:1;
    const gh_id_text_glyph *runs[]={pair->count?pair->normal_run:&pair->normal,
                                   pair->count?pair->shadow_run:&pair->shadow};
    if(count>512||!runs[0]||!runs[1])return GH_ID_ARGUMENT;
    try{
        if(r->message_mst!=font.mst||r->message_msa!=font.msa){
            for(auto &atlas:r->message_atlas)atlas.reset();
            r->message_mst=font.mst;
            r->message_msa=font.msa;
        }
        QueuedCommand commands[2];
        for(auto &command:commands){
            command.kind=CommandKind::MESSAGE;
            command.message_glyph_count=count;
            command.messages.reserve(count);
        }
        for(size_t j=0;j<count;j++){
            const auto parity=runs[0][j].quad.palette_parity;
            if(parity>1||runs[0][j].code!=runs[1][j].code||
               runs[1][j].quad.palette_parity!=parity)return GH_ID_UNSUPPORTED;
            auto &current_atlas=r->message_atlas[parity];
            if(!current_atlas){
                gh_font_transfer clut={};
                if(gh_font_transfer_at(&font,1,0,&clut)!=GH_FONT_OK)return GH_ID_UNSUPPORTED;
                for(size_t i=3;i<clut.pixel_bytes;i+=4)if(clut.pixels[i]>128)return GH_ID_UNSUPPORTED;
                auto atlas=std::make_shared<std::vector<uint8_t>>(512*256*4);
                if(gh_font_atlas_bank_rgba(&font,parity,atlas->data(),atlas->size()))return GH_ID_UNSUPPORTED;
                current_atlas=std::move(atlas);
            }
            for(unsigned i=0;i<2;i++){
                int discarded=0;
                if(gh_scene_message_glyph_discarded(&runs[i][j],current_atlas->data(),current_atlas->size(),&discarded))
                    return GH_ID_UNSUPPORTED;
                if(!discarded)commands[i].messages.push_back({runs[i][j],current_atlas});
            }
        }
        const size_t first=r->queued.size();
        r->queued.reserve(first+2);
        r->queued.push_back(std::move(commands[0]));
        r->queued.push_back(std::move(commands[1]));
        tags[0]={pair->bank,(int32_t)pair->depth,first};
        tags[1]={pair->bank,(int32_t)pair->depth,first+1};
        return GH_ID_OK;
    }catch(const std::bad_alloc&){return GH_ID_MEMORY;}
}
static gh_id_error draw_fan(gh_mc_renderer*r,const gh_cockpit_fan&fan,const gh_ui_depth_write *depth)
{
    gh_id_error error=GH_ID_OK;gh_ui_error gpu=GH_UI_OK;r->status.consumer=0x15c410;r->status.frontier=0;r->status.opcode=0;
    try {
        if(!r->polygon)gpu=gh_ui_polygon_create(512,448,&r->polygon);uint32_t handle=0;
        for(const auto&t:r->fan_textures)if(t.source==fan.texture.source.bytes){handle=t.handle;break;}
        if(gpu==GH_UI_OK&&!handle){std::vector<unsigned char> rgba(16*16*4);error=gh_cockpit_fan_texture_rgba(&fan.texture,rgba.data(),rgba.size());
            if(error==GH_ID_OK){gpu=gh_ui_polygon_upload_fan16(r->polygon,&fan.texture,rgba.data(),rgba.size(),&handle);if(gpu==GH_UI_OK)r->fan_textures.push_back({fan.texture.source.bytes,handle});}}
        if(error==GH_ID_OK&&gpu==GH_UI_OK){gh_ui_sprite_state state={UINT64_C(0x8000000044),0x3001d,0x55,0x60,0,1,1,0,0,0};
            gpu=depth?gh_ui_polygon_fan_with_depth(r->polygon,&state,handle,&fan,r->frame.data(),r->next.data(),r->next.size(),depth):
                gh_ui_polygon_fan(r->polygon,&state,handle,&fan,r->frame.data(),r->next.data(),r->next.size());}
        if(gpu!=GH_UI_OK)error=GH_ID_UNSUPPORTED;if(error==GH_ID_OK){r->frame.swap(r->next);++r->status.jobs;}
    }catch(const std::bad_alloc&){error=GH_ID_MEMORY;}
    r->status.id_error=error;r->status.gpu_error=(unsigned)gpu;if(error!=GH_ID_OK)r->status.frontier=0x15c410;return error;
}
static gh_id_error draw_fade(gh_mc_renderer*r,const gh_fade_draw&draw,const gh_ui_fade_context&context,
 const uint32_t *z,size_t z_count)
{
    gh_ui_error gpu=GH_UI_OK;r->status.consumer=0x307388;r->status.opcode=0;r->status.frontier=0;
    if(!r->fade)gpu=gh_ui_fade_create(&r->fade);if(gpu==GH_UI_OK)gpu=gh_ui_fade_apply_with_depth(r->fade,&draw,&context,r->frame.data(),r->next.data(),r->next.size(),z,z_count);
    gh_id_error e=gpu==GH_UI_OK?GH_ID_OK:GH_ID_UNSUPPORTED;if(e==GH_ID_OK){r->frame.swap(r->next);++r->status.jobs;}else r->status.frontier=0x15c928;
    r->status.id_error=e;r->status.gpu_error=(unsigned)gpu;return e;
}
static bool tracks_depth(const QueuedCommand &command)
{
    return command.kind==CommandKind::COVER || command.kind==CommandKind::MESSAGE ||
        command.kind==CommandKind::RADAR || command.kind==CommandKind::CAPTION_PANEL || command.kind==CommandKind::FAN || command.kind==CommandKind::PAD_ICON ||
        command.kind==CommandKind::DEPTH_TEXT || command.kind==CommandKind::TUTORIAL_PAD_ICON ||
        ((command.kind==CommandKind::ID || command.kind==CommandKind::NUMBER) && command.id.z_known);
}

static gh_id_error message_depth_unavailable(gh_mc_renderer *r)
{
    r->status.consumer=0x2a5930;
    r->status.frontier=0x2a53a8;
    r->status.opcode=0;
    r->status.gpu_error=0;
    return r->status.id_error=GH_ID_UNSUPPORTED;
}

extern "C" int gh_mc_renderer_queued_sprite_clamp(const gh_mc_renderer *r, size_t index, uint64_t *clamp)
{
    if (!r || !r->begun || !clamp || index >= r->queued.size()) return 0;
    const auto &command = r->queued[index];
    const auto &id = command.id;
    if (command.kind != CommandKind::ID || id.entry.kind != 0 || id.consumer != 0x2aaef0 ||
        !id.view.manager || null_texture(&id.view, &id.entry)) return 0;
    gh_id_texture_quad quad{};
    if (gh_id_texture_quad_prepare(id.view.manager, &id.base, &id.entry, &quad) != GH_ID_OK) return 0;
    *clamp = sprite_state(false, false).clamp;
    return 1;
}

extern "C" int gh_mc_renderer_queued_tex1_write(const gh_mc_renderer *r, size_t index, uint64_t *tex1)
{
  if (!r || !r->begun || !tex1 || index >= r->queued.size())
    return -1;
  const auto &command = r->queued[index];
  // Their original untextured packets do not address TEX1_1.
  if (command.kind == CommandKind::FADE || command.kind == CommandKind::COVER)
    return 0;
  uint64_t clamp = 0;
  if (gh_mc_renderer_queued_sprite_clamp(r, index, &clamp)) {
    *tex1 = sprite_state(false, false).tex1;
    return 1;
  }
  if (command.kind == CommandKind::NUMBER) {
    if (!command.number.texture.source.bytes)
      return -1;
    *tex1 = sprite_state(false, false).tex1;
    return 1;
  }
  // Actual 2A53A8 writes AD {0x60,0x14} at2A54C8/54CC/5504/5508;
  // 2A5930 submits that packet. Empty glyph groups emit no such write.
  if (command.kind == CommandKind::DEPTH_TEXT) {
    if (command.tutorial_glyphs.empty())
      return 0;
    *tex1 = 0x60;
    return 1;
  }
  if (command.kind == CommandKind::TITLE_TEXT) {
    if (command.title_glyphs.empty())
      return 0;
    *tex1 = 0x60;
    return 1;
  }
  return -1;
}
extern "C" int gh_mc_renderer_queued_is_cover(const gh_mc_renderer *r, size_t index)
{
  return r && r->begun && index < r->queued.size() && r->queued[index].kind == CommandKind::COVER;
}

extern "C" gh_id_error gh_mc_renderer_queued_message_depth(gh_mc_renderer *r,
    const size_t *order,size_t count,int *required)
{
    if(!r||!r->begun||!required||(!order&&count)||count!=r->queued.size())return GH_ID_ARGUMENT;
    bool tracked=true;
    int needed=0;
    for(size_t i=0;i<count;++i){
        if(order[i]>=count)return GH_ID_ARGUMENT;
        const auto &command=r->queued[order[i]];
        if(command.kind==CommandKind::TUTORIAL_PAD_ICON||command.kind==CommandKind::DEPTH_TEXT||command.kind==CommandKind::CAPTION_PANEL){
            if(!tracked)return message_depth_unavailable(r);
            needed=1;
        }
        if(command.kind==CommandKind::MESSAGE&&!command.messages.empty()){
            if(!tracked)return message_depth_unavailable(r);
            needed=1;
        }
        if(!tracks_depth(command))tracked=false;
    }
    *required=needed;
    return GH_ID_OK;
}

/* Preserve OT order while paying one upload and readback for a consecutive
 * run. Only consume already resident textures. First use, polygon fallback,
 * runs stop at scene markers and at changes in the shared depth value. */
static size_t cached_sprite_run(gh_mc_renderer *r,const size_t *order,size_t count,gh_ui_error *gpu,const gh_ui_depth_write *depth)
{
    if(!r->sprite||count<2)return 0;
    constexpr size_t capacity=32;
    gh_ui_sprite_item items[capacity];
    size_t n=0;
    for(;n<count&&n<capacity;++n){
        const auto &command=r->queued[order[n]];
        const auto &id=command.id;
        if(command.kind!=CommandKind::ID||id.entry.kind!=0||!id.view.manager||
           null_texture(&id.view,&id.entry))break;
        if(depth&&(!id.z_known||id.z!=depth->z))break;
        auto &item=items[n];
        if(gh_id_texture_quad_prepare(id.view.manager,&id.base,&id.entry,&item.quad)!=GH_ID_OK)break;
        item.texture=cached_sprite_texture(r,item.quad);
        if(!item.texture)break;
    }
    if(n<2)return 0;
    const auto state=sprite_state(false,false);
    *gpu=gh_ui_sprite_batch_with_depth(r->sprite,&state,items,n,r->frame.data(),r->next.data(),r->next.size(),depth);
    // Argument and format checks precede GPU submission. Replay those
    // individually to preserve the exact offending job and prefix.
    if(*gpu==GH_UI_UNSUPPORTED||*gpu==GH_UI_ARGUMENT)return 0;
    const auto &id=r->queued[order[*gpu==GH_UI_OK?n-1:0]].id;
    r->status.consumer=id.consumer;
    r->status.opcode=0;
    r->status.frontier=*gpu==GH_UI_OK?0:id.consumer;
    r->status.gpu_error=(unsigned)*gpu;
    r->status.id_error=*gpu==GH_UI_OK?GH_ID_OK:GH_ID_UNSUPPORTED;
    if(*gpu==GH_UI_OK){
        r->frame.swap(r->next);
        r->status.jobs+=n;
        ++r->status.sprite_batches;
        r->status.batched_sprites+=n;
    }
    return n;
}

static gh_id_error flush_queued(gh_mc_renderer *r,const size_t *order,size_t count,uint32_t clear_rgb,const uint8_t *background,size_t background_bytes,const uint32_t *depth,size_t depth_count,
    const gh_mc_scene_draw *draws=nullptr,size_t draw_count=0,
    gh_mc_scene_draw_callback draw_scene=nullptr,void *draw_context=nullptr)
{
    if(!r||!r->begun||(!order&&count)||count!=r->queued.size())return GH_ID_ARGUMENT;
    if((background&&background_bytes!=r->frame.size())||(!background&&background_bytes))return GH_ID_ARGUMENT;
    if(depth?(!background||depth_count!=r->frame.size()/4):depth_count!=0)return GH_ID_ARGUMENT;
    if(r->flushing||r->queue_failed)return GH_ID_BUSY;
    if(draw_count&&(!draws||!draw_scene||!depth))return GH_ID_ARGUMENT;
    try {
        std::vector<unsigned char> seen(count,0);
        for(size_t i=0;i<count;++i){if(order[i]>=count||seen[order[i]])return GH_ID_ARGUMENT;seen[order[i]]=1;}
        for(size_t i=0;i<draw_count;++i){
            if(draws[i].before_ui_index>count||
               (i&&draws[i].before_ui_index<draws[i-1].before_ui_index))return GH_ID_ARGUMENT;
        }
        if(draw_count){
            for(size_t i=0;i<draws[draw_count-1].before_ui_index;++i){
                const auto &command=r->queued[order[i]];
                if(command.kind==CommandKind::FADE||!tracks_depth(command))return GH_ID_UNSUPPORTED;
            }
        }
        int message_depth=0;
        gh_id_error preflight=gh_mc_renderer_queued_message_depth(r,order,count,&message_depth);
        if(preflight!=GH_ID_OK)return preflight;
        if(message_depth&&!depth)return message_depth_unavailable(r);
#ifdef GH_NATIVE_STARTUP_QA
        if(depth)for(size_t i=0;i<count;i++){
            const auto &c=r->queued[order[i]];
            std::fprintf(stderr,"QA_UI_DEPTH_PREFIX seq%llu type%u idKind%u base%d resource%d entry%u consumer%08X bank%u depth%d test%llX zKnown%u z%u\n",
                (unsigned long long)i,(unsigned)c.kind,(unsigned)c.id.entry.kind,c.id.base.id,c.id.base.resource_number,c.id.entry_index,c.id.consumer,
                (unsigned)c.id.entry.b8d,c.id.entry.h8e,(unsigned long long)c.fade.test,
                (unsigned)c.id.z_known,(unsigned)c.id.z);
        }
#endif
        if(background)std::copy(background,background+background_bytes,r->frame.begin());
        else for(size_t i=0;i<r->frame.size();i+=4){
            r->frame[i]=(unsigned char)clear_rgb;r->frame[i+1]=(unsigned char)(clear_rgb>>8);
            r->frame[i+2]=(unsigned char)(clear_rgb>>16);r->frame[i+3]=0;
        }
        std::vector<uint32_t> depth_samples;
        if(depth)depth_samples.assign(depth,depth+depth_count);
        r->flushing=true;
        bool depth_known=depth!=nullptr;
        size_t scene_cursor=0;
        for(size_t i=0;;++i){
            while(scene_cursor<draw_count&&draws[scene_cursor].before_ui_index==i){
                auto error=draw_scene(draw_context,draws[scene_cursor].marker_id,r->frame.data(),
                    r->frame.size(),depth_samples.data(),depth_samples.size());
                if(error!=GH_ID_OK){r->flushing=false;r->queue_failed=true;return error;}
                ++scene_cursor;
            }
            if(i==count)break;
            auto &command=r->queued[order[i]];gh_id_error error;
            if(command.kind==CommandKind::ID&&(!depth_known||command.id.z_known)){
                gh_ui_error gpu=GH_UI_OK;
                // A scene callback observes both planes at its exact OT boundary.
                const size_t boundary=scene_cursor<draw_count?draws[scene_cursor].before_ui_index:count;
                gh_ui_depth_write plane={depth_samples.data(),depth_samples.size(),command.id.z};
                const size_t run=cached_sprite_run(r,order+i,boundary-i,&gpu,depth_known?&plane:nullptr);
                if(run){
                    if(gpu!=GH_UI_OK){r->flushing=false;r->queue_failed=true;return r->status.id_error;}
                    i+=run-1;
                    continue;
                }
            }
            if(command.kind==CommandKind::FAN){
                gh_ui_depth_write plane={depth_samples.data(),depth_samples.size(),0};
                error=draw_fan(r,command.fan,depth_known?&plane:nullptr);
            }
            else if(command.kind==CommandKind::FADE){
                bool known_terminal=depth_known&&i+1==count;
                error=draw_fade(r,command.fade,command.fade_context,known_terminal?depth_samples.data():nullptr,known_terminal?depth_samples.size():0);
            }
            else if(command.kind==CommandKind::DEPTH_TEXT){
                r->status.consumer=0x2a5930;
                r->status.frontier=0;
                r->status.gpu_error=0;
                error=GH_ID_OK;
                for(const auto &item:command.tutorial_glyphs){
                    if(!gh_scene_message_glyph_blit(&item.glyph,item.atlas->data(),item.atlas->size(),
                        r->frame.data(),r->frame.size(),depth_known?depth_samples.data():nullptr,
                        depth_known?depth_samples.size():0))continue;
                    r->status.frontier=0x2a53a8;
                    error=GH_ID_UNSUPPORTED;
                    break;
                }
                if(!error){r->status.glyphs+=command.tutorial_glyphs.size();++r->status.jobs;}
                r->status.id_error=error;
            }
            else if(command.kind==CommandKind::TITLE_TEXT||command.kind==CommandKind::PAD_ICON||
                    command.kind==CommandKind::TUTORIAL_PAD_ICON){
                const bool tutorial_icon=command.kind==CommandKind::TUTORIAL_PAD_ICON;
                const bool icon=command.kind==CommandKind::PAD_ICON||tutorial_icon;
                gh_ui_error gpu=GH_UI_OK;
                gh_ui_depth_write plane={depth_samples.data(),depth_samples.size(),65535};
                if(tutorial_icon)error=render_sprite(r,command.number,&gpu,depth_known?&plane:nullptr,true);
                else if(icon)error=render_indexed_quad(r,command.number,&gpu,depth_known?&plane:nullptr,true);
                else error=render_font_group(r,command.id.view.font,command.title_glyphs.data(),command.title_glyphs.size(),&gpu);
                r->status.consumer=0x2ab0b8;r->status.opcode=0;r->status.gpu_error=(unsigned)gpu;
                r->status.id_error=error;r->status.frontier=error?(icon?0x2b1300:0x2a53a8):0;
                if(error==GH_ID_OK){r->frame.swap(r->next);++r->status.jobs;}
            }
            else if(command.kind==CommandKind::NUMBER){gh_ui_error gpu=GH_UI_OK;r->status.consumer=0x2aaff0;r->status.frontier=0;r->status.opcode=0;
                gh_ui_depth_write plane={depth_samples.data(),depth_samples.size(),command.id.z};
                error=render_indexed_quad(r,command.number,&gpu,depth_known&&command.id.z_known?&plane:nullptr);r->status.id_error=error;r->status.gpu_error=(unsigned)gpu;
                if(error==GH_ID_OK){r->frame.swap(r->next);++r->status.jobs;}else r->status.frontier=0x2c6d48;}
            else if(command.kind==CommandKind::COVER){
                const bool z_only=command.cover.test_override==0x32001;
                /* 2C7850 emits a full 512x448 strip at Z=0. TEST=32001
                 * writes only Z. The 160D50 cover uses KEEP and discards both. */
                if(z_only&&depth_known)std::fill(depth_samples.begin(),depth_samples.end(),0u);
                r->status.consumer=z_only?0x2c7850:0x160d50;
                r->status.frontier=0;r->status.opcode=0;r->status.id_error=GH_ID_OK;
                r->status.gpu_error=0;++r->status.jobs;error=GH_ID_OK;
            }
            else if(command.kind==CommandKind::MESSAGE){
                r->status.consumer=0x2a5930;r->status.frontier=0;r->status.opcode=0;
                r->status.gpu_error=0;error=GH_ID_OK;
                for(const auto &message:command.messages){
                    if(!gh_scene_message_glyph_blit(&message.glyph,message.atlas->data(),
                        message.atlas->size(),r->frame.data(),r->frame.size(),
                        depth_known?depth_samples.data():nullptr,depth_known?depth_samples.size():0))continue;
                    r->status.frontier=0x2a53a8;
                    error=GH_ID_UNSUPPORTED;
                    break;
                }
                if(error==GH_ID_OK){r->status.glyphs+=command.message_glyph_count;++r->status.jobs;}
                r->status.id_error=error;
            }
            else if(command.kind==CommandKind::CAPTION_PANEL){
                gh_ui_error gpu=GH_UI_OK;
                gh_ui_depth_write plane={depth_samples.data(),depth_samples.size(),65535};
                error=depth_known?render_sprite(r,command.radar,&gpu,&plane,false,true):GH_ID_UNSUPPORTED;
                r->status.consumer=0x15d168;
                r->status.frontier=error?0x15d168:0;
                r->status.opcode=0;
                r->status.id_error=error;
                r->status.gpu_error=static_cast<unsigned>(gpu);
                if(!error){r->frame.swap(r->next);++r->status.jobs;}
            }
            else if(command.kind==CommandKind::RADAR){
                gh_ui_error gpu=GH_UI_OK;
                gh_ui_depth_write plane={depth_samples.data(),depth_samples.size(),0};
                error=render_sprite(r,command.radar,&gpu,depth_known?&plane:nullptr);
                r->status.consumer=0x15bcf0;
                r->status.frontier=error?0x15bcf0:0;
                r->status.opcode=0;
                r->status.id_error=error;
                r->status.gpu_error=(unsigned)gpu;
                if(!error){r->frame.swap(r->next);++r->status.jobs;}
            }
            else {auto view=command.id.view;view.base=&command.id.base;
                gh_id_draw_job job={command.id.entry_index,&command.id.entry,command.id.consumer};
                gh_ui_depth_write plane={depth_samples.data(),depth_samples.size(),command.id.z};
                error=draw_view(r,&view,&job,depth_known&&command.id.z_known?&plane:nullptr);}
            if(error!=GH_ID_OK){r->flushing=false;r->queue_failed=true;return error;}
            if(!tracks_depth(command))depth_known=false;
        }
        r->flushing=false;r->queued.clear();return GH_ID_OK;
    }catch(const std::bad_alloc&){r->flushing=false;r->queue_failed=true;return GH_ID_MEMORY;}
}
extern "C" gh_id_error gh_mc_renderer_flush_queued(gh_mc_renderer *r,const size_t *order,size_t count,uint32_t clear_rgb)
{return flush_queued(r,order,count,clear_rgb,nullptr,0,nullptr,0);}
extern "C" gh_id_error gh_mc_renderer_flush_queued_on_background(gh_mc_renderer *r,const size_t *order,size_t count,const uint8_t *rgba,size_t bytes)
{if(!rgba)return GH_ID_ARGUMENT;return flush_queued(r,order,count,0,rgba,bytes,nullptr,0);}
extern "C" gh_id_error gh_mc_renderer_flush_queued_on_background_with_depth(gh_mc_renderer*r,const size_t *order,size_t count,
 const uint8_t *rgba,size_t bytes,const uint32_t *z,size_t z_count)
{if(!rgba||!z)return GH_ID_ARGUMENT;return flush_queued(r,order,count,0,rgba,bytes,z,z_count);}

extern "C" gh_id_error gh_mc_renderer_flush_queued_with_scene_draws(gh_mc_renderer *r,
    const size_t *order,size_t count,const uint8_t *rgba,size_t bytes,const uint32_t *depth,
    size_t depth_count,const gh_mc_scene_draw *draws,size_t draw_count,
    gh_mc_scene_draw_callback draw_scene,void *draw_context)
{
    if(!rgba||!depth)return GH_ID_ARGUMENT;
    return flush_queued(r,order,count,0,rgba,bytes,depth,depth_count,draws,draw_count,draw_scene,draw_context);
}
extern "C" gh_id_error gh_mc_renderer_draw(gh_mc_renderer *r,const gh_startup_snapshot *s,const gh_id_draw_job *job)
{
    if(!s)return GH_ID_ARGUMENT;
    gh_id_render_view view={s->font,s->menu,s->id,s->mc_ui,s->mc_messages};
    return gh_mc_renderer_draw_view(r,&view,job);
}
extern "C" const unsigned char *gh_mc_renderer_pixels(const gh_mc_renderer *r,size_t *bytes)
{if(!r||!bytes)return nullptr;*bytes=r->frame.size();return r->frame.data();}
extern "C" void gh_mc_renderer_inspect(const gh_mc_renderer *r,gh_mc_render_status *out)
{if(r&&out)*out=r->status;}
