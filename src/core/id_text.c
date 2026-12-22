/* Actual message address/layout/normal-glyph consumers. Evidence from local
 * EE disassembly/Ghidra: analysis/id-text*.json. Source names/semantics also
 * MIT upstream001e4920.c/002aa6e0.c; notice LICENSE.upstream. */
#include "id_text.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
static uint16_t u16(const unsigned char *p){return (uint16_t)(p[0]|p[1]<<8);}
static uint32_t u32(const unsigned char *p){return (uint32_t)u16(p)|(uint32_t)u16(p+2)<<16;}
gh_id_error gh_id_text_palette_from_elf(const void *raw,size_t n,gh_id_view *out){
 const unsigned char *b=raw;uint32_t phoff;unsigned count,stride,i;
 if(!raw||!out)return GH_ID_ARGUMENT;if(n<52||memcmp(b,"\177ELF\1\1",6))return GH_ID_FORMAT;
 phoff=u32(b+28);stride=u16(b+42);count=u16(b+44);
 if(stride<32||phoff>n||count>(n-phoff)/stride)return GH_ID_BOUNDS;
 for(i=0;i<count;i++){
  const unsigned char *p=b+phoff+(size_t)i*stride;uint32_t off=u32(p+4),v=u32(p+8),len=u32(p+16);size_t delta;
  if(u32(p)!=1||v>0x3c23b0)continue;delta=(size_t)0x3c23b0-v;
  if(delta>len||200>len-delta)continue;
  if(off>n||len>n-off)return GH_ID_BOUNDS;
  out->bytes=b+off+delta;out->size=200;out->offset=off+delta;return GH_ID_OK;
 }
 return GH_ID_NOT_FOUND;
}
static gh_id_error fail(gh_id_text_result *r,uint16_t op,size_t off,uint32_t address){r->opcode=op;r->source_offset=off;r->frontier_address=address;r->glyph_count=0;return GH_ID_UNSUPPORTED;}
static gh_id_error message_view(const gh_id_view *table,unsigned index,gh_id_view *body){
 uint32_t count,off;size_t end;unsigned i;
 if(!table->bytes||table->size<4)return GH_ID_NOT_FOUND;
 count=u32(table->bytes);if(count>(table->size-4)/8)return GH_ID_BOUNDS;if(index>=count)return GH_ID_NOT_FOUND;
 off=u32(table->bytes+4+(size_t)index*8);if(off<4+(size_t)count*8||off>=table->size)return GH_ID_BOUNDS;
 end=table->size;
 for(i=0;i<count;i++)for(unsigned part=0;part<2;part++){uint32_t next=u32(table->bytes+4+(size_t)i*8+part*4);if(next>off&&next<end)end=next;}
 body->bytes=table->bytes+off;body->size=end-off;body->offset=table->offset+off;return GH_ID_OK;
}
static gh_id_error measure_insert(const gh_id_view *table,uint16_t message,int scroll,
 const gh_font_state *font,float sx,float sy,float spacing,gh_id_view *chapter,
 size_t *count,float *width,float *height)
{
 gh_id_error error=message_view(table,message&4095,chapter);
 if(error)return error;
 *count=0;*width=0;*height=0;
 for(size_t offset=0;offset+2<=chapter->size;offset+=2){
  const uint16_t code=u16(chapter->bytes+offset);
  if((code&0xff00)==0x8000){
   if(!*count)return GH_ID_UNSUPPORTED;
   *width-=spacing; /* 2B1090 omits trailing chapter spacing. */
   return GH_ID_OK;
  }
  /* The scroll's nested string can contain palette runs. 2B04C0
   * changes the draw color without consuming any glyph width. */
  if (scroll && code == 0xb301)
    continue;
  if (scroll && code == 0xb602) {
    if (chapter->size - offset < 4)
      return GH_ID_BOUNDS;
    if (u16(chapter->bytes + offset + 2) >= 5)
      return GH_ID_UNSUPPORTED;
    offset += 2;
    continue;
  }
  gh_font_glyph glyph;
  if(code<14||code>=0x1000||gh_font_glyph_at(font,code,&glyph)!=GH_FONT_OK||glyph.width<=0)
   return GH_ID_UNSUPPORTED;
  ++*count;
  *width+=(float)glyph.width*sx+spacing;
  const float glyph_height=((float)font->slots[code>>12].cell_height+12.0f)*sy;
  if(glyph_height>*height)*height=glyph_height;
 }
 return GH_ID_BOUNDS;
}

gh_id_error gh_id_text_prepare_with_chapter(const gh_id_base *object,const gh_id_entry *entry,const gh_menu_state *menu,
 const gh_packed_message_state *packed,const gh_font_state *font,const gh_id_text_context *ctx,
 uint16_t chapter_message,gh_id_text_glyph *output,size_t capacity,gh_id_text_result *result){
 gh_id_view table,body,chapter={0};gh_id_error error;uint16_t message;unsigned bank,index,color_group,color_index,align;
 float sx,sy,spacing,line_gap,line_width=0,line_height=0,page_width=0,page_height=0,startx,starty,x,y;
 float size_factor=1.0f,line_metric=0,baseline_scale[8]={0},heights[8]={0};
 size_t offset,glyphs=0,lines=1,icons=0,chapter_count=0;float chapter_width=0,chapter_height=0;uint32_t default_color,color;int ended=0;
 if(!object||!entry||!menu||!font||!ctx||!result||(!output&&capacity))return GH_ID_ARGUMENT;
 memset(result,0,sizeof(*result));
 if(entry->kind!=2||ctx->language<1||ctx->language>6)return fail(result,0,0,0x2ab0b8);
 message=entry->message?entry->message:0x3000;bank=message>>12;index=message&4095;
 if(bank==0){table.bytes=menu->data.bytes;table.size=menu->data.size;table.offset=menu->data.offset;}
 else if(bank==1){table=object->room_messages;}
 else if(bank==3){table.bytes=menu->texture_data.bytes;table.size=menu->texture_data.size;table.offset=menu->texture_data.offset;}
 else if(bank==2){
  if(!packed)return GH_ID_ARGUMENT;
  table=packed->cursor;
 }else return fail(result,0,0,0x2aead0);
 error=message_view(&table,index,&body);if(error)return error;
 const int tutorial_scale=ctx->language==1&&object->resource_number==0x1d&&(message==0x2001||message==0x2002);
 color_group=entry->b8b%10;color_group=color_group>=1&&color_group<=7?color_group+2:2;color_index=entry->b8b/10;
 if(!ctx->palette.bytes||color_index>=5||(size_t)color_group*20+color_index*4+4>ctx->palette.size)return GH_ID_BOUNDS;
 const unsigned char *colors=ctx->palette.bytes+(size_t)color_group*20;
 default_color=color=u32(colors+color_index*4);
 sx=0.9f*entry->draw_scale_x;sy=entry->draw_scale_y;spacing=2.0f*entry->draw_scale_x;line_gap=(-entry->draw_scale_y*26.0f+8.0f)*entry->draw_scale_y;
 if(!isfinite(sx)||!isfinite(sy)||sx<=0||sy<=0||(entry->flags&4))return fail(result,0,0,0x2af728);
 // ActualmeasurePage/measureText: line width excludes trailing spacing;
 // ruby flag1 remains set despite languageRubyAddrNULL and adds12*zoomY.
 for(offset=0;offset+2<=body.size;offset+=2){
  uint16_t code=u16(body.bytes+offset);gh_font_glyph glyph;
  if((code&0xff00)==0x8000){ended=1;break;}
  if(code==0xa001){
   if(!line_height)return fail(result,code,offset,0x2b0700);
   if(tutorial_scale){
    if(lines>=sizeof(heights)/sizeof(heights[0]))return GH_ID_CAPACITY;
    heights[lines-1]=line_height;
    line_metric=0;
   }
   if(line_width-spacing>page_width)page_width=line_width-spacing;
   page_height+=line_height+line_gap;
   line_width=line_height=0;
   lines++;
   continue;
  }
  /* Actual 2B04C0 B000 family: the next halfword is unsigned percent.
   * Admit the paired 150/100 button runs of the authenticated US tutorials. */
  if(code==0xb002&&tutorial_scale){
   if(body.size-offset<4)return fail(result,code,offset,0x2b04c0);
   const uint16_t percent=u16(body.bytes+offset+2);
   if(percent!=100&&percent!=150)return fail(result,code,offset,0x2b04c0);
   size_factor=(float)percent/100.0f;
   offset+=2;
   continue;
  }
  if(code==0xa301||code==0xb301)continue;
  /* Original 2B04C0 B602 selects an index in the current palette group.
   * Neither it nor B301 consumes width or emits a primitive. */
  if(code==0xb602){
   if(body.size-offset<4)return fail(result,code,offset,0x2b04c0);
   unsigned index=u16(body.bytes+offset+2);
   if(index>=5||(size_t)color_group*20+index*4+4>ctx->palette.size)
    return fail(result,code,offset,0x2b04c0);
   offset+=2;continue;
  }
  /* 146A18 publishes the next scroll name in cMessage+BEE.
   * 2B0420 fetches that live number through 2B1290 on each frame. */
  const int scroll = object->resource_number == 1 && message == 0x30f0 && menu->current_message >= 0x304e &&
                     menu->current_message < 0x30f0;
  const int map = object->resource_number == 7 && message == 0x2022 && chapter_message >= 0x2023 &&
                  chapter_message <= 0x20a3;
  if (code == 0x9401 && ctx->language == 1 && (map || scroll)) {
    if (chapter_count)
      return fail(result, code, offset, 0x2b0420);
    if (scroll && ((size_t)color_group * 20 + 20 > ctx->palette.size))
      return GH_ID_BOUNDS;
    if (measure_insert(&table, scroll ? menu->current_message : chapter_message, scroll, font, sx, sy,
                       spacing, &chapter, &chapter_count, &chapter_width, &chapter_height) != GH_ID_OK)
      return fail(result, code, offset, 0x2afed0);
    glyphs += chapter_count;
    line_width += chapter_width;
    if (chapter_height > line_height)
      line_height = chapter_height;
    continue;
  }
  if(code&0x8000)return fail(result,code,offset,0x2b0028);
  if(code>=0x1000)return fail(result,code,offset,0x2a4cb0);
  if(code<14){
   if(tutorial_scale){
    line_width+=spacing;
    line_width+=(size_factor*0.9f)*entry->draw_scale_x*32.0f;
    const float scaled_y=size_factor*sy;
    const float height=32.0f*scaled_y+12.0f*sy;
    if(height>line_height)line_height=height;
    if(height>line_metric){line_metric=height;baseline_scale[lines-1]=scaled_y;}
   }else{
    line_width+=32.0f*sx+spacing; /* 2B12D8 with nonzero language */
    const float height=(32.0f+12.0f)*sy;
    if(height>line_height)line_height=height;
   }
   ++icons;++glyphs;continue;
  }
  if(gh_font_glyph_at(font,code,&glyph)!=GH_FONT_OK||glyph.width<=0)return fail(result,code,offset,0x2a4b20);
  if(tutorial_scale){
   line_width+=spacing;
   line_width+=((float)glyph.width*size_factor*0.9f)*entry->draw_scale_x;
   const float scaled_y=size_factor*sy;
   const float height=(float)font->slots[code>>12].cell_height*scaled_y+12.0f*sy;
   const float metric=(float)glyph.baseline_delta*scaled_y+12.0f*sy;
   if(height>line_height)line_height=height;
   if(metric>line_metric){line_metric=metric;baseline_scale[lines-1]=scaled_y;}
  }else{
   line_width+=(float)glyph.width*sx+spacing;
   const float height=((float)font->slots[code>>12].cell_height+12.0f)*sy;
   if(height>line_height)line_height=height;
  }
  glyphs++;
 }
 if(!ended)return GH_ID_BOUNDS;if(line_width-spacing>page_width)page_width=line_width-spacing;page_height+=line_height;
 result->width=page_width;result->height=page_height;result->line_count=lines;result->icon_count=icons;
 if(glyphs>capacity)return GH_ID_CAPACITY;
 align=entry->b89==0?3:entry->b89<=4?0:1;startx=entry->draw_x-((align&1)?page_width*0.5f:0);starty=entry->draw_y-((align&2)?page_height*0.5f:0);x=startx;y=starty;
 size_factor=1.0f;
 {size_t out=0,line=0;for(offset=0;offset+2<=body.size;offset+=2){
  uint16_t code=u16(body.bytes+offset);gh_font_glyph glyph;gh_font_draw_state draw;
  if((code&0xff00)==0x8000)break;if(code==0xa301)continue;
  if(code==0xb301){color=default_color;continue;}
  if(code==0xb602){color=u32(colors+u16(body.bytes+offset+2)*4);offset+=2;continue;}
  if(code==0xb002&&tutorial_scale){size_factor=(float)u16(body.bytes+offset+2)/100.0f;offset+=2;continue;}
  if(code==0xa001){
   x=startx;
   y+=(tutorial_scale?heights[line++]:((float)font->slots[0].cell_height+12.0f)*sy)+line_gap;
   continue;
  }
  if(code==0x9401){
   const float chapter_x=x;
   draw=(gh_font_draw_state){.scale_x=sx,.scale_y=sy,.alignment_flags=9,
    .screen_width=ctx->screen_width,.screen_height=ctx->screen_height,
    .gs_y_origin=ctx->gs_y_origin,.rgba=color};
   /* The complete nested stream was checked by measure_insert. */
   for (size_t i = 0, rendered = 0; rendered < chapter_count; i += 2) {
     if (i + 2 > chapter.size)
       return GH_ID_BOUNDS;
     const uint16_t nested = u16(chapter.bytes + i);
     if (nested == 0xb301) {
       draw.rgba = default_color;
       continue;
     }
     if (nested == 0xb602) {
       if (chapter.size - i < 4)
         return GH_ID_BOUNDS;
       const unsigned index = u16(chapter.bytes + i + 2);
       if (index >= 5)
         return GH_ID_BOUNDS;
       draw.rgba = u32(colors + index * 4);
       i += 2;
       continue;
     }
     ++rendered;
     if (gh_font_glyph_at(font, nested, &glyph) != GH_FONT_OK)
       return GH_ID_BOUNDS;
     output[out].code = nested;
     output[out].x = x;
     output[out].y = y + 12.0f * sy;
     output[out].icon_extent = 0;
     if (gh_font_draw_quad(font, &draw, nested, x, output[out].y, 65535, &output[out].quad) !=
         GH_FONT_DRAW_OK)
       return fail(result, code, offset, 0x2a53a8);
     x += (float)glyph.width * sx + spacing;
     ++out;
   }
   x=chapter_x+chapter_width+spacing; /* Outer 2AF728 advance. */
   continue;
  }
  if(code<14){
   memset(&output[out],0,sizeof(output[out]));
   output[out].code=code;output[out].x=x;output[out].y=y+12.0f*sy+3.0f;
   output[out].icon_extent=26.0f*(size_factor*sy);
   x+=tutorial_scale?32.0f*(size_factor*sy):32.0f*sx+spacing;
   ++out;continue;
  }
  if(gh_font_glyph_at(font,code,&glyph)!=GH_FONT_OK)return GH_ID_BOUNDS;
  draw.scale_x=tutorial_scale?(size_factor*0.9f)*entry->draw_scale_x:sx;draw.scale_y=size_factor*sy;draw.alignment_flags=9;draw.screen_width=ctx->screen_width;draw.screen_height=ctx->screen_height;draw.gs_y_origin=ctx->gs_y_origin;draw.rgba=color;
  const float glyph_y=y+(tutorial_scale?(baseline_scale[line]*32.0f-draw.scale_y*32.0f):0)+12.0f*sy;
  output[out].code=code;output[out].x=x;output[out].y=glyph_y;output[out].icon_extent=0;
  if(gh_font_draw_quad(font,&draw,code,x,glyph_y,65535,&output[out].quad)!=GH_FONT_DRAW_OK)return fail(result,code,offset,0x2a53a8);
  x+=(tutorial_scale?(((float)glyph.width*size_factor*0.9f)*entry->draw_scale_x):(float)glyph.width*sx)+spacing;out++;
 }result->glyph_count=out;}
 return GH_ID_OK;
}


gh_id_error gh_id_text_prepare(const gh_id_base *object,const gh_id_entry *entry,
 const gh_menu_state *menu,const gh_packed_message_state *packed,const gh_font_state *font,
 const gh_id_text_context *ctx,gh_id_text_glyph *output,size_t capacity,gh_id_text_result *result)
{
 return gh_id_text_prepare_with_chapter(object,entry,menu,packed,font,ctx,0,output,capacity,result);
}

gh_id_error gh_id_text_icon_quad(const gh_id_state *manager,const gh_id_text_glyph *icon,
    gh_id_texture_quad *out)
{
    static const uint8_t columns[]={0,1,2,3,2,0,3,1,1,0,3,2,1,0};
    static const uint8_t rows[]   ={0,0,0,0,1,1,1,1,2,2,2,2,3,3};
    if(!manager||!icon||!out||icon->code>=14||
       !isfinite(icon->x)||!isfinite(icon->y)||!isfinite(icon->icon_extent)||icon->icon_extent<=0)
        return GH_ID_ARGUMENT;
    gh_id_texture_quad quad={0};
    gh_id_error status=gh_id_texture_open(manager,1,24,&quad.texture);
    if(status)return status;
    if(quad.texture.tex0!=GH_ID_PAD_ICON_TEX0)return GH_ID_UNSUPPORTED;
    const unsigned code=icon->code;
    quad.x0=icon->x;quad.x1=icon->x+icon->icon_extent;
    quad.y0=icon->y;quad.y1=icon->y+icon->icon_extent;
    quad.u0=columns[code]*0.25f;quad.u1=quad.u0+0.25f;
    quad.v0=rows[code]*0.25f;quad.v1=quad.v0+0.25f;
    quad.color=UINT32_C(0x80808080);quad.color_mode=6;quad.font_mode=5;
    *out=quad;
    return GH_ID_OK;
}
