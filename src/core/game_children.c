/* Native readable recovery of1612C8/15FD98 and their9vtable-derivedmethods.
 * Exactmapping and unchangedbytes:game-children-evidence.json. */
#include "game_cockpit.h"
#include "game_roulette.h"
#include "game_prepare.h"
#include "game_core_gold.h"
#include "../assets/elf_file_span.h"
#include "game_subscreen_save.h"
#include "id_jobs.h"
#include "id_entry_reset.h"
#include <fenv.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game_player_frame.h"
#include "game_stage.h"
_Static_assert(offsetof(gh_boot_work,system_flags)==0x58c,"747A2C Work58C");
struct gh_game_children {uint8_t bytes[0xf18];const void *room_jump;
 gh_game_child_view pairs[9];gh_id_base bases[18];uint32_t count;
 const gh_game_child_view *initialized_child;
 /* Native ownership for161500/164FB0. Never write a host pointer into
  * the child's original+50 DVD-data field. */
 gh_r207_allocation pause_asset;
 gh_dvd_jobs *pause_dvd;
 gh_heap *pause_heap;
 gh_id_state *pause_manager;
 gh_id_pair pause_pair;
 uint32_t pause_job;
 size_t pause_asset_size;
 uint8_t pause_bound, pause_local, menu_bank;
 gh_id_base *menu_primary;
 gh_id_runtime *pause_runtime;
 /* One active child at a time borrows the MSD and font slot until Quit. */
 gh_font_state *menu_font;
 gh_packed_message_state *menu_messages;
 gh_font_slot prior_font;
 gh_packed_message_state prior_messages;
 gh_r207_allocation pause_photo;
 uint32_t pause_photo_job;
 size_t pause_photo_bytes;
 uint8_t pause_init_phase;
 gh_id_entry *pause_main_entries[31], *pause_secondary_entries[10];
 gh_id_entry *pause_common_entries[19], *pause_last_entries[6];
 gh_r207_allocation save_map_asset;
 gh_id_entry *save_map_entries[28];
 uint32_t save_map_job;
 uint16_t save_map_message,save_map_room,save_map_target;
 uint8_t save_map_bound,save_map_inited,save_map_active;
};
static void w16(uint8_t *p,size_t o,uint16_t v){p[o]=(uint8_t)v;p[o+1]=(uint8_t)(v>>8);}
static void w32(uint8_t *p,size_t o,uint32_t v){for(unsigned i=0;i<4;i++)p[o+i]=(uint8_t)(v>>(i*8));}
static void vec0(uint8_t *p){w32(p,0,0);w32(p,4,0);w32(p,8,0);w32(p,12,0x3f800000);}
static void construct_base(uint8_t *p){
 /*2A9DC0 storesVF0 vectors;2A9DF8 replaces them with actual3BD880 vec(0,0,0,1). */
 memset(p,0,16);p[0x18]=p[0x19]=0;w16(p,0x1a,0);p[0x1c]=p[0x1d]=p[0x1e]=0;
 vec0(p+0x20);vec0(p+0x30);w16(p,0x44,0x80);p[0x46]=6;w32(p,0x40,0x3c23d70a);
}
static const uint16_t base_offsets[]={0x60,0x160,0x1e0,0x290,0x310,0x480,0x5a0,0x620,0x730,0x880,0x960,0x9c0,0xa80,0xae0,0xba0,0xc40,0xd10,0xe50};
static const uint16_t offsets[]={0x60,0x310,0x620,0x730,0x880,0x9c0,0xba0,0xc40,0xae0};
static const uint8_t kinds[]={0,1,2,3,4,5,8,7,6};
static const uint32_t vtables[]={0x41f6c8,0x41ff30,0x41f388,0x41f5e0,0x41fb20,0x41fbe8,0x41fc60,0x41fdf8,0x41f200};
static const uint32_t methods[]={0x164ef8,0x16c238,0x161bb0,0x1627a0,0x166618,0x1673b0,0x167f70,0x168528,0x161688};
static const uint16_t sizes[]={0x2b0,0x310,0x110,0x150,0x140,0x120,0xa0,0x290,0xc0};
gh_child_status gh_game_children_create(const void *room_jump,gh_game_children **out){
 gh_game_children *s;if(!out)return GH_CHILD_ARGUMENT;*out=0;s=calloc(1,sizeof(*s));if(!s)return GH_CHILD_MEMORY;
 for(unsigned i=0;i<18;i++){construct_base(s->bytes+base_offsets[i]);gh_id_base_clear_002a9df8(&s->bases[i]);}
 vec0(s->bytes+0x580);vec0(s->bytes+0x830);vec0(s->bytes+0x840);vec0(s->bytes+0xe30);
 s->room_jump=room_jump; /*2BE968 original pointer; never truncatehostaddress*/
 for(unsigned i=0;i<9;i++)w32(s->bytes,offsets[i]+0x70,vtables[i]);
 *out=s;return GH_CHILD_OK;
}
const void *gh_game_children_room_jump(const gh_game_children *s){return s?s->room_jump:0;}
void gh_game_children_destroy(gh_game_children *s){free(s);}
static void initialize_child(uint8_t *p,unsigned kind){
 /*1614D0 commonbody; its repeated derivedbyteclears have no extra effects. */
 p[0x5d]=0;w32(p,0x60,0xffffffffu);p[0x58]=p[0x59]=0;w32(p,0x50,0);p[0x64]=0;
 p[0x5a]=p[0x5b]=p[0x5c]=0;
 if(kind==0)w32(p,0x298,0);else if(kind==1)w32(p,0x264,0);else if(kind==8)p[0x90]=0;
}
gh_child_status gh_game_children_initialize_0015fd98(gh_game_children *s){
 if(!s)return GH_CHILD_ARGUMENT;
 memset(s->bytes,0,0x48);memset(s->pairs,0,sizeof(s->pairs));s->count=0;s->initialized_child=NULL;
 for(unsigned i=0;i<9;i++){
  gh_game_child_view *v=&s->pairs[s->count++];
  v->bytes=s->bytes+offsets[i];v->size=sizes[i];v->original_offset=offsets[i];v->kind=kinds[i];
  v->vtable_address=vtables[i];v->init_entry=methods[i];
  for(unsigned j=0;j<18;j++)if(base_offsets[j]==offsets[i])v->native_base=&s->bases[j];
 }
 for(unsigned i=0;i<9;i++){initialize_child(s->bytes+s->pairs[i].original_offset,s->pairs[i].kind);s->pairs[i].initialized=1;}
 w16(s->bytes,0x50,0);w32(s->bytes,0x48,0xffffffffu);w32(s->bytes,0xed0,0);s->bytes[0xed4]=0;
 return gh_game_children_room_reset_0015fee0(s);
}
gh_child_status gh_game_children_room_reset_0015fee0(gh_game_children*s){
 if(!s)return GH_CHILD_ARGUMENT;for(unsigned i=0;i<9;i++)w32(s->bytes,0xf08-i*4,0xffffffffu);s->bytes[0xf15]=0;return GH_CHILD_OK;
}
gh_child_status gh_game_child_at(const gh_game_children *s,uint32_t n,gh_game_child_view *out){
 if(!s || !out)return GH_CHILD_ARGUMENT;if(n>=s->count)return GH_CHILD_BOUNDS;*out=s->pairs[n];return GH_CHILD_OK;
}
gh_child_status gh_game_children_manager_view(const gh_game_children *s,const uint8_t **data,size_t *size){
 if(!s || !data || !size)return GH_CHILD_ARGUMENT;*data=s->bytes;*size=sizeof(s->bytes);return GH_CHILD_OK;
}

gh_child_status gh_game_children_id_base(gh_game_children *s,uint32_t offset,gh_id_base **out){
 if(!s || !out)return GH_CHILD_ARGUMENT;*out=0;
 for(unsigned i=0;i<18;i++)if(base_offsets[i]==offset){*out=&s->bases[i];return GH_CHILD_OK;}
 return GH_CHILD_BOUNDS;
}

static uint32_t r32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static uint16_t r16(const uint8_t*p){return (uint16_t)(p[0]|(unsigned)p[1]<<8);}
static gh_child_status child_stop(uint32_t*f,uint32_t pc,gh_child_status e){if(f)*f=pc;return e;}
gh_child_status gh_game_children_active_00161288(const gh_game_children*s,const gh_game_child_view**out){
 if(!s||!out)return GH_CHILD_ARGUMENT;*out=NULL;if(s->count!=9)return GH_CHILD_BOUNDS;
 uint32_t kind=r32(s->bytes+0x48);if(kind==UINT32_MAX)return GH_CHILD_OK;
 for(unsigned i=0;i<s->count;i++)if(s->pairs[i].kind==kind){*out=&s->pairs[i];break;}return GH_CHILD_OK;
}
gh_child_status gh_game_children_alpha_step_00160c48(gh_game_children*s,uint32_t*f){
 if(f)*f=0;if(!s)return GH_CHILD_ARGUMENT;uint8_t*p=s->bytes;unsigned phase=p[0xed4];
 if(phase==0||phase==1)return GH_CHILD_OK;
 uint32_t count=r32(p+0xed8);
 if(phase==2||phase==3){
  if(count>4)return child_stop(f,0x160c48,GH_CHILD_UNSUPPORTED);
  uint32_t alpha=phase==2?count*32:128-count*32;
  w32(p,0xed0,(r32(p+0xed0)&0x00ffffffu)|(alpha<<24));
  if(count==4)p[0xed4]=(uint8_t)(phase==2?0:1);
 }
 w32(p,0xed8,count+1);return GH_CHILD_OK;
}
gh_child_status gh_game_children_move_001601d8(gh_game_children*s,gh_boot_work*work,uint32_t*f){
 return gh_game_children_move_with_cover_001601d8(s,work,NULL,NULL,f);
}

/* 160B68..74 and the cockpit tail both issue 2C7850(6,5). ATE=1,
 * ATST=NEVER, AFAIL=ZB_ONLY and ZTST=ALWAYS clear only the depth plane. */
gh_child_status gh_game_children_depth_clear_002c7850(gh_child_cover_submit submit,void *context,uint32_t *f)
{
 if(f)*f=0;
 if(!submit)return child_stop(f,0x2c7850,GH_CHILD_UNSUPPORTED);
 const gh_child_cover_quad quad={{{0,0,0,1},{512,0,0,1},{0,448,0,1},{512,448,0,1}},
   0x80808080u,1,6,5,0x20,UINT64_C(0x8000000044),UINT64_C(0x32001)};
 int emitted=-1;
 uint32_t pc=0;
 gh_child_status status=submit(context,&quad,&emitted,&pc);
 if(status)return child_stop(f,pc?pc:0x15b880,status);
 return emitted==0||emitted==1?GH_CHILD_OK:GH_CHILD_ARGUMENT;
}

gh_child_status gh_game_children_move_with_cover_001601d8(gh_game_children*s,gh_boot_work*work,
 gh_child_cover_submit submit,void *context,uint32_t*f){
  return gh_game_children_move_with_fade_001601d8(s, work, NULL, NULL, submit, context, f);
}

gh_child_status gh_game_children_move_with_fade_001601d8(gh_game_children *s, gh_boot_work *work,
                                                         gh_screen_fade *fade,
                                                         const gh_screen_fade_context *fade_context,
                                                         gh_child_cover_submit submit, void *context,
                                                         uint32_t *f)
{
  gh_save_map_bindings scene = {.work = work, .fade = fade_context ? fade : NULL};
  if (fade_context)
    scene.fade_context = *fade_context;
  return gh_game_children_bound_move_001601d8(s, &scene, submit, context, f);
}

static gh_child_status menu_sound(const gh_save_map_bindings *b, uint16_t program, uint32_t *frontier)
{
  if (!b->sound)
    return child_stop(frontier, 0x2cb8a0, GH_CHILD_UNSUPPORTED);
  return b->sound(b->sound_context, program, frontier);
}

static gh_child_status menu_fade(const gh_save_map_bindings *b, unsigned frames, int reverse,
                                 uint32_t *frontier)
{
  if (!b->fade || gh_screen_fade_start_00307208(b->fade, &b->fade_context, 0, reverse ? 8 : 10, 0,
                                                reverse ? 0xff000000 : 0, reverse ? 0 : 0xff000000,
                                                (int32_t)frames) != GH_FADE_OK)
    return child_stop(frontier, 0x307208, GH_CHILD_UNSUPPORTED);
  return GH_CHILD_OK;
}

static void menu_entry_show(gh_id_entry *entry, int show)
{
  if (show)
    entry->flags &= ~UINT32_C(0x08000000);
  else
    entry->flags |= UINT32_C(0x08000000);
}

/* 1FBFD0 is shared with the results map. The override cannot
 * turn an out-of-range stage into a valid one. */
static int menu_stage_cleared(const gh_save_map_bindings *b, unsigned stage)
{
  return stage < 9 && ((r32((const uint8_t *)b->work + 0x59c) & 0x80000u) ||
                       (r32(b->save.bytes + 0xa4) & (1u << stage)));
}

/* 1657E0..165968. The four signed counters are the displayed ranks.
 * 31ED08 truncates positive values and returns zero for a NaN. */
static void pause_rank_stats(gh_id_entry **entries, const uint8_t *save)
{
  static const unsigned rank[] = {1, 2, 3, 5};
  uint32_t count = 0;
  int32_t weighted = 0;
  for (unsigned i = 0; i < 4; ++i) {
    int16_t n = (int16_t)r16(save + 0x8c + 2 * (rank[i] - 1));
    entries[25 + i]->seed = (uint32_t)n;
    count += (uint32_t)n;
    weighted += (int32_t)rank[i] * n;
  }
  /* The signed 16-bit inputs keep all products and sums exact in
   * binary32. Round the division separately from the final multiply. */
  if (!count) {
    entries[7]->seed = weighted > 0 ? UINT32_MAX : 0;
    return;
  }
  volatile float average = (float)weighted / (float)count;
  volatile float tenths = average * 10.0f;
  entries[7]->seed = tenths > 0 ? (uint32_t)tenths : 0;
}

static unsigned pause_detail_count(gh_id_entry **entries, const gh_save_map_bindings *b,
                                   const uint8_t *rows)
{
  uint32_t time[3];
  gh_game_clock_parts_002d9d50(*b->stage_ticks, time);
  const uint32_t viewed = r32(b->save.bytes + 0xb90);
  unsigned count = 0;
  int unread = 0;
  for (unsigned i = 0; i < 24; ++i, rows += 0x24) {
    const unsigned stage = r16(rows + 0x20);
    if (stage != 1 && !menu_stage_cleared(b, stage - 1))
      continue;
    if (!menu_stage_cleared(b, stage) && !time[2] && time[1] < r16(rows + 0x22))
      continue;
    ++count;
    if (!(viewed & (1u << i)))
      unread = 1;
  }
  menu_entry_show(entries[21], count != 0);
  menu_entry_show(entries[30], unread);
  return count;
}

static uint64_t menu_repeat(const gh_boot_work *work)
{
  const uint8_t *w = (const uint8_t *)work;
  return (uint64_t)r32(w + 0x1b0) | ((uint64_t)r32(w + 0x1b4) << 32);
}

/* 165EB8 handles the two column presses independently, but the
 * forward detail press takes precedence over backward. A cancel
 * at 166150 can still replace a confirmation from the same tick. */
static gh_child_status pause_input_00165eb8(gh_game_children *s, const gh_save_map_bindings *b,
                                            uint32_t *frontier)
{
  uint8_t *p = s->bytes + 0x60;
  const uint64_t repeat = menu_repeat(b->work);
  const uint32_t press = r32((const uint8_t *)b->work + 0x1a0);
  gh_child_status status;
  if (repeat & UINT64_C(0x1000001000000)) {
    if ((status = menu_sound(b, 0x15f, frontier)))
      return status;
    p[0x5a] = p[0x5a] ? p[0x5a] - 1 : 4;
  }
  if (repeat & UINT64_C(0x2000002000000)) {
    if ((status = menu_sound(b, 0x15f, frontier)))
      return status;
    if (++p[0x5a] >= 5)
      p[0x5a] = 0;
  }
  if (!(p[0x2a2] & 2u) && (repeat & UINT64_C(0x11000000000))) {
    if ((status = menu_sound(b, 0x164, frontier)))
      return status;
    p[0x2a3] = 10;
    p[0x2a0] += (repeat & UINT64_C(0x10000000000)) ? 1 : -1;
    p[0x2a2] &= ~2u;
  }
  if ((int8_t)p[0x2a0] < 0)
    p[0x2a0] = p[0x2a4];
  else if (p[0x2a0] > p[0x2a4])
    p[0x2a0] = 0;
  if ((press & 0x10000000u) && !(p[0x2a2] & 1u)) {
    if ((status = menu_sound(b, 0x15e, frontier)))
      return status;
    w32(p, 0x60, p[0x5a] < 4 ? p[0x5a] + 1u : UINT32_MAX);
  }
  if (press & 0x20200000u) {
    if ((status = menu_sound(b, 0x161, frontier)))
      return status;
    w32(p, 0x60, UINT32_MAX);
  }
  return GH_CHILD_OK;
}

uint32_t gh_game_children_picture_generation(const gh_game_children *s)
{
  return s ? s->pause_photo_job : 0;
}

static gh_child_status release_picture(gh_game_children *s)
{
  if (s->pause_photo_job && gh_dvd_check(s->pause_dvd, s->pause_photo_job) &&
      !gh_dvd_cancel(s->pause_dvd, s->pause_photo_job))
    return GH_CHILD_UNSUPPORTED;
  if (s->pause_photo.pointer) {
    if (s->pause_main_entries[18])
      s->pause_main_entries[18]->texture = (gh_id_view){0};
    if (gh_heap_release(s->pause_heap, s->pause_photo) != GH_MEM_OK)
      return GH_CHILD_MEMORY;
  }
  s->pause_photo = (gh_r207_allocation){0};
  s->pause_photo_job = 0;
  s->pause_photo_bytes = 0;
  return GH_CHILD_OK;
}

/* 166540 stores an owned image and a DVD token. Resolve the path before
 * replacing an existing image. The decoded view ends at the file length,
 * not the sector-aligned allocation. Row zero is the status screen. */
static gh_child_status begin_picture_00166540(gh_game_children *s, const uint8_t *record,
                                              uint32_t *frontier)
{
  const char *path = (const char *)record;
  size_t index;
  gh_disc_entry file;
  if (!path || !*path || !memchr(path, 0, 32) || !s->pause_dvd || !s->pause_heap ||
      gh_disc_find(s->pause_dvd->disc, path, &index) != GH_DISC_OK ||
      gh_disc_entry_at(s->pause_dvd->disc, index, &file) != GH_DISC_OK || !file.size ||
      file.size > SIZE_MAX)
    return child_stop(frontier, 0x200cb0, GH_CHILD_UNSUPPORTED);
  gh_child_status released = release_picture(s);
  if (released)
    return child_stop(frontier, 0x166540, released);
  s->pause_photo_job = gh_dvd_read_alloc(s->pause_dvd, path, &s->pause_photo, s->pause_heap, 0, 0, 0, 0);
  w32(s->bytes + 0x60, 0x29c, s->pause_photo_job);
  if (!s->pause_photo_job)
    return child_stop(frontier, 0x200cb0,
                      s->pause_dvd->last_error == GH_DVD_MEMORY ? GH_CHILD_MEMORY : GH_CHILD_UNSUPPORTED);
  s->pause_photo_bytes = (size_t)file.size;
  return GH_CHILD_OK;
}

static gh_child_status bind_picture_00166540(gh_game_children *s, const uint8_t *record, uint32_t *frontier)
{
  gh_child_status status = begin_picture_00166540(s, record, frontier);
  if (status)
    return status;
  /* 201160 pumps pending jobs and returns without 201108's extra sleep. */
  while (gh_dvd_check(s->pause_dvd, s->pause_photo_job))
    if (gh_dvd_pump(s->pause_dvd) != GH_DVD_OK)
      return child_stop(frontier, 0x201160, GH_CHILD_UNSUPPORTED);
  if (s->pause_dvd->failed_id == s->pause_photo_job || !s->pause_photo.pointer)
    return child_stop(frontier, 0x201160, GH_CHILD_UNSUPPORTED);
  gh_id_view view = {s->pause_photo.pointer, s->pause_photo_bytes, 0};
  gh_id_texture image;
  if (gh_id_texture_open_view(&view, &image))
    return child_stop(frontier, 0x2aaef0, GH_CHILD_UNSUPPORTED);
  s->pause_main_entries[18]->texture = view;
  return GH_CHILD_OK;
}

static void menu_alpha(gh_id_entry *entry, unsigned alpha)
{
  entry->color_base = (entry->color_base & 0xffffffu) | ((uint32_t)alpha << 24);
}

static gh_child_status pause_page_00165af4(gh_game_children *s, const gh_save_map_bindings *b,
                                           const uint8_t *rows, uint32_t *frontier)
{
  uint8_t *p = s->bytes + 0x60;
  gh_id_entry **e = s->pause_main_entries;
  const unsigned cur = p[0x2a0], prev = p[0x2a1];
  if (cur > 24 || prev > 24 || s->pause_dvd != b->dvd || s->pause_heap != b->subscreen_heap)
    return child_stop(frontier, 0x165af4, GH_CHILD_UNSUPPORTED);
  gh_id_entry *overlay = e[23];
  int alpha = (int)(overlay->color_base >> 24);
  switch (p[0x5b]) {
  case 0:
    p[0x2a2] |= 1;
    p[0x5b] = 1;
    alpha = 0;
    /* fall through */
  case 1:
    alpha += 48;
    menu_entry_show(overlay, 1);
    if (!cur)
      menu_entry_show(e[18], 1);
    if (alpha > 128) {
      alpha = 128;
      p[0x5b] = 2;
    }
    break;
  case 2:
    menu_entry_show(e[18], !cur);
    if (!p[0x2a3])
      p[0x5b] = 3;
    return GH_CHILD_OK;
  case 3: {
    p[0x2a2] |= 2;
    gh_id_frontier detail = {0};
    if (gh_id_entry_reset_family_002ac9b8(&s->bases[0], e[21], 0, &detail))
      return child_stop(frontier, detail.address ? detail.address : 0x2ac9b8, GH_CHILD_UNSUPPORTED);
    if (cur) {
      if (!prev)
        menu_entry_show(e[18], 1);
      const gh_child_status status = bind_picture_00166540(s, rows + (cur - 1) * 0x24, frontier);
      if (status)
        return status;
    }
    p[0x5b] = 4;
  }
    /* fall through */
  case 4:
    menu_entry_show(overlay, 1);
    if (!prev)
      menu_entry_show(e[18], 1);
    alpha -= 32;
    /* 165CC8 keeps the zero-alpha sample for one tick. */
    if (alpha < 0) {
      alpha = 0;
      p[0x5b] = 5;
    }
    break;
  case 5:
    if (!prev)
      menu_entry_show(e[18], 1);
    menu_entry_show(overlay, 0);
    w32(b->save.bytes, 0xb90, r32(b->save.bytes + 0xb90) | (1u << cur));
    menu_alpha(overlay, 0);
    p[0x5b] = 0;
    p[0x2a1] = (uint8_t)cur;
    p[0x2a2] &= ~3u;
    return GH_CHILD_OK;
  default:
    return child_stop(frontier, 0x165af4, GH_CHILD_UNSUPPORTED);
  }
  menu_alpha(overlay, (unsigned)alpha);
  /* 165CDC multiplies by 1/128 then 64. Both powers of two are
     * exact for byte alpha, and cvt.w.s truncates the nonnegative sum. */
  menu_alpha(e[29], e[29]->source[0x53] + (unsigned)alpha / 2u);
  return GH_CHILD_OK;
}

/* 1603A4 and 160488 call the same child Move. The first invocation
 * follows Init directly and must not consume the opening Start press. */
static gh_child_status pause_move_00165638(gh_game_children *s, const gh_save_map_bindings *b,
                                           uint32_t *frontier)
{
  uint8_t *p = s->bytes + 0x60;
  gh_id_entry **entries = s->pause_main_entries;
  if (s->pause_init_phase != 15 || s->pause_runtime != b->id_runtime || !s->pause_bound || !b->stage ||
      !b->stage->skills.image || !b->save.bytes || b->save.size < GH_CORE_SAVE_BYTES || !b->world_ticks ||
      !b->stage_ticks || p[0x5a] >= 5)
    return child_stop(frontier, 0x165638, GH_CHILD_UNSUPPORTED);
  const uint8_t *y = gh_elf_file_span(b->boot_elf, b->boot_elf_bytes, 0x3bd9d8, 5 * 2);
  const uint8_t *rows = gh_elf_file_span(b->boot_elf, b->boot_elf_bytes, 0x41f718, 24 * 0x24);
  if (!y || !rows)
    return child_stop(frontier, !y ? 0x165698 : 0x1659f0, GH_CHILD_UNSUPPORTED);
  const unsigned column = p[0x5a];
  entries[5]->pos_y = (float)(int16_t)r16(y + 2 * column);
  for (unsigned i = 0; i < 5; ++i)
    menu_entry_show(entries[i], i == column);
  entries[6]->seed = (uint32_t)gh_core_save_get_gold_001fa710(b->save, b->work);
  entries[16]->message = entries[17]->message = (uint16_t)(0x2000 + column);
  uint32_t time[3];
  gh_game_clock_parts_002d9d50(*b->world_ticks, time);
  if (time[2] >= 101) {
    time[2] = 99;
    time[0] = time[1] = 59;
  }
  for (unsigned i = 0; i < 3; ++i)
    entries[13 + i]->seed = time[2 - i];
  unsigned owned = 0;
  for (unsigned i = 0; i < GH_REEL_EMPTY; ++i)
    owned += gh_reel_owned_001fb928(b->save, b->work, i);
  entries[11]->seed = owned - 2u;
  entries[12]->seed = 29;
  fenv_t env;
  if (feholdexcept(&env))
    return child_stop(frontier, 0x165944, GH_CHILD_UNSUPPORTED);
  if (fesetround(FE_TOWARDZERO)) {
    (void)fesetenv(&env);
    return child_stop(frontier, 0x165944, GH_CHILD_UNSUPPORTED);
  }
  pause_rank_stats(entries, b->save.bytes);
  entries[9]->seed = b->stage->skills.available;
  entries[10]->seed = 114;
  p[0x2a4] = (uint8_t)pause_detail_count(entries, b, rows);
  const unsigned page = p[0x2a0];
  menu_entry_show(entries[18], page && p[0x2a1]);
  if (page != p[0x2a1] || p[0x5b]) {
    const gh_child_status status=pause_page_00165af4(s,b,rows,frontier);
    if(status){(void)fesetenv(&env);return status;}
  }
  if(!page&&!p[0x2a1])menu_entry_show(entries[18],0);
  if ((int8_t)--p[0x2a3] < 0)
    p[0x2a3] = 0;
  entries[19]->seed = page;
  entries[22]->message = (uint16_t)(0x2005 + page);
  const uint32_t bits = 0x40c92f1bu;
  float turn;
  memcpy(&turn, &bits, 4);
  volatile float fraction = (float)page / (float)(p[0x2a4] + 1);
  entries[20]->rotation_speed = fraction * turn;
  if (fesetenv(&env))
    return child_stop(frontier, 0x165e40, GH_CHILD_UNSUPPORTED);
  /* 1661A0 moves the three embedded bases before the primary base. */
  static const unsigned order[] = {1, 2, 3, 0};
  for (unsigned i = 0; i < 4; ++i) {
    gh_id_frontier detail = {0};
    if (gh_id_jobs_move_reference_rotation(&s->bases[order[i]], NULL, NULL, &detail))
      return child_stop(frontier, detail.address ? detail.address : 0x2aaa40, GH_CHILD_UNSUPPORTED);
  }
  return GH_CHILD_OK;
}

/* 2A9F30 replaces the same text cursor and MST/MSA pair for every child.
 * Preserve their previous owners across retries and partial shutdown. */
static gh_child_status menu_bind_text(gh_game_children *s, const gh_save_map_bindings *b, gh_id_base *base,
                                      unsigned slot, int pack, uint32_t *f)
{
  if (!s->menu_font) {
    s->menu_font = b->font;
    s->menu_messages = b->packed;
    s->prior_font = b->font->slots[3];
    s->prior_messages = *b->packed;
  } else if (s->menu_font != b->font || s->menu_messages != b->packed) {
    return child_stop(f, 0x2a9f30, GH_CHILD_ARGUMENT);
  }
  int original;
  if (gh_packed_message_bind(base, b->manager, b->font, b->packed, b->language, b->work->language, slot,
                             pack, &original) != GH_ID_OK ||
      original != 1)
    return child_stop(f, 0x2a9f30, GH_CHILD_UNSUPPORTED);
  return GH_CHILD_OK;
}

static void menu_restore_text(gh_game_children *s)
{
  if (s->menu_font) {
    s->menu_font->slots[3] = s->prior_font;
    *s->menu_messages = s->prior_messages;
    s->menu_font = NULL;
    s->menu_messages = NULL;
  }
}

static gh_child_status pause_release_owned(gh_game_children *s);

/* 1655D8 calls 1615F0 before releasing +230, +100, main, +180
 * and slot 4. Only the completed in-game Quit resets the child result. */
static gh_child_status pause_quit_001655d8(gh_game_children *s, const gh_save_map_bindings *b,
                                           uint32_t *frontier)
{
  if (s->pause_init_phase != 15 || s->pause_runtime != b->id_runtime || s->pause_manager != b->manager ||
      s->pause_dvd != b->dvd || s->pause_heap != b->subscreen_heap)
    return child_stop(frontier, 0x1655d8, GH_CHILD_UNSUPPORTED);
  uint8_t *p = s->bytes + 0x60, *work = (uint8_t *)b->work;
  w32(work, 0x5d8, r32(p + 0x68));
  w32(work, 0x5e0, r32(p + 0x6c));
  const gh_child_status status = pause_release_owned(s);
  if (status)
    return child_stop(frontier, 0x2aa078, status);
  w32(p, 0x50, 0);
  w32(p, 0x60, UINT32_MAX);
  p[0x64] = 0;
  return GH_CHILD_OK;
}

static gh_child_status save_map_init(gh_game_children *, const gh_save_map_bindings *, int *, uint32_t *);
static gh_child_status save_map_update(gh_game_children *, const gh_save_map_bindings *, uint32_t *);
static gh_child_status save_map_input(gh_game_children *, const gh_save_map_bindings *, uint32_t *);
static gh_child_status save_map_release(gh_game_children *, const gh_save_map_bindings *, uint32_t *);

static gh_child_status pause_init(gh_game_children *s, const gh_save_map_bindings *b, int *ready,
                                  uint32_t *f)
{
  if (!b->id_runtime)
    return child_stop(f, 0x164f30, GH_CHILD_UNSUPPORTED);
  gh_child_status e = gh_game_children_pause_init_00164f30(s, b, f);
  *ready = s->pause_init_phase == 15;
  return e;
}

static gh_child_status reel_init_00161bd0(gh_game_children *, const gh_save_map_bindings *, int *,
                                          uint32_t *);
static gh_child_status menu_single_quit(gh_game_children *, const gh_save_map_bindings *, uint32_t *);
static gh_child_status reel_move_00161d08(gh_game_children *, const gh_save_map_bindings *, uint32_t *);
static gh_child_status reel_input_00162298(gh_game_children *, const gh_save_map_bindings *, uint32_t *);

/* Vtable +14/+1C/+24/+2C/+34, indexed by kind (not construction order).
 * Unsupported children stop before borrowing any IDs or changing player mode. */
typedef gh_child_status (*menu_call)(gh_game_children *, const gh_save_map_bindings *, uint32_t *);
typedef struct {
  uint32_t init_pc, trans_pc;
  gh_child_status (*init)(gh_game_children *, const gh_save_map_bindings *, int *, uint32_t *);
  menu_call quit, move, input;
} menu_methods;
static const menu_methods menu_children[] = {
    {0x164f30, 0x165e88, pause_init, pause_quit_001655d8, pause_move_00165638, pause_input_00165eb8},
    {.init_pc = 0x16c260, .trans_pc = 0x16dc18},
    {0x161bd0, 0x162278, reel_init_00161bd0, menu_single_quit, reel_move_00161d08, reel_input_00162298},
    {0x1627d8, 0x1640e8, save_map_init, save_map_release, save_map_update, save_map_input},
    {.init_pc = 0x166638, .trans_pc = 0x166b60},
    {.init_pc = 0x1673d0, .trans_pc = 0x1678b8},
    {.init_pc = 0x1616a8, .trans_pc = 0x161970},
    {.init_pc = 0x168560, .trans_pc = 0x16acd0},
    {.init_pc = 0x167fa8, .trans_pc = 0x1682a8}};

/* 160490..1605EC. +F15 includes the root. Back retains the saved argument
 * for the parent's Init and clears only the popped kind. */
static gh_child_status menu_request(gh_game_children *s, const gh_game_child_view *active, uint32_t *f)
{
  uint8_t *p = s->bytes;
  const uint32_t result = r32(active->bytes + 0x60);
  unsigned depth = p[0xf15];
  if (result == active->kind)
    return GH_CHILD_OK;
  if (result == UINT32_MAX || (result == 10 && depth == 1)) {
    w16(p, 0x50, 8);
    return GH_CHILD_OK;
  }
  if (result >= 12 && result <= 14) {
    static const uint8_t next[] = {10, 14, 17};
    w16(p, 0x50, next[result - 12]);
    w32(p, 0x4c, result);
    return GH_CHILD_OK;
  }
  if (result == 10) {
    if (depth < 2 || depth > 9)
      return child_stop(f, 0x1604ec, GH_CHILD_BOUNDS);
    uint8_t *slot = p + 0xee8 + 4 * --depth;
    w32(p, 0x4c, r32(slot));
    w32(slot, 0, UINT32_MAX);
    if (depth >= 3) {
      if (r32(slot - 4) == 3)
        p[0xc04] = 1;
    } else if (r32(p + 0x4c) == 3) {
      p[0x794] = 2;
    }
  } else {
    if (!depth || depth >= 9 || result >= sizeof menu_children / sizeof *menu_children)
      return child_stop(f, 0x160580, GH_CHILD_UNSUPPORTED);
    w32(p, 0xee8 + 4 * depth, active->kind);
    p[0xf0c + depth++] = active->bytes[0x64];
    w32(p, 0x4c, result);
    if (result == 8)
      p[0xc04] = 1;
    if (result == 1 && active->kind == 7)
      p[0x374] = 1;
  }
  p[0xf15] = (uint8_t)depth;
  w16(p, 0x50, 6);
  return GH_CHILD_OK;
}

gh_child_status gh_game_children_bound_move_001601d8(gh_game_children *s, const gh_save_map_bindings *b,
                                                     gh_child_cover_submit submit, void *context,
                                                     uint32_t *f)
{
  gh_boot_work *work = b ? b->work : NULL;
  gh_screen_fade *fade = b ? b->fade : NULL;
  const gh_game_child_view *active = NULL;
  if (f)
    *f = 0;
  if (!s || !work)
    return GH_CHILD_ARGUMENT;
  uint8_t *raw = (uint8_t *)work, *p = s->bytes;
  /* ActualLW747A2C = Work+58C, distinctfromflags584/systemflags5D8. */
  if (work->system_flags & 0x80000000u)
    return GH_CHILD_OK;
  gh_child_status e = gh_game_children_active_00161288(s, &active);
  if (e)
    return e;
  if (active && active->bytes[0x58])
    return GH_CHILD_OK;
  if (active && (active->kind >= sizeof menu_children / sizeof *menu_children ||
                 r32(active->bytes + 0x70) != active->vtable_address))
    return child_stop(f, 0x160388, GH_CHILD_UNSUPPORTED);
  const menu_methods *ops = active ? &menu_children[active->kind] : NULL;
  const int ready_child = active && active == s->initialized_child;
  const uint16_t state = r16(p + 0x50);
  const int door_task = s->save_map_active;
  switch (state) {
  case 0:
    break;
  case 1:
    /* Actual160248..1602C0 repeats these stores while the fade is pending. */
    w32(raw, 0x5d8, r32(raw + 0x5d8) | 0xf8040000u);
    w32(raw, 0x5e4, r32(raw + 0x5e4) | 0x08000000u);
    for (unsigned i = 0; i < s->count; i++) {
      uint8_t *child = p + s->pairs[i].original_offset;
      memset(child + 0x5a, 0, 4);
    }
    if (p[0xedc] & 1u) {
      p[0xed4] = 0;
      w16(p, 0x50, 2);
      break;
    }
    /* The enclosing scene ticks the fade once, including during DVD waits. */
    goto darken;
  case 2:
    if (active) {
      if (!ops->init)
        return child_stop(f, active->kind == 1 || active->kind == 7 ? 0x10b888 : ops->init_pc,
                          GH_CHILD_UNSUPPORTED);
      if (!ready_child) {
        int ready = 0;
        e = ops->init(s, b, &ready, f);
        if (e || !ready)
          return e;
        /* A retry of the first Move must never acquire the same bank twice. */
        s->initialized_child = active;
      }
      if ((e = ops->move(s, b, f)))
        return e;
    }
    w16(p, 0x50, 3);
    break;
  case 3:
    w16(p, 0x50, 4);
    break;
  case 4:
    if (!ready_child)
      return child_stop(f, 0x1601d8, GH_CHILD_UNSUPPORTED);
    /* The animated results route already advances during its reveal. */
    if (active->kind == 3 && active->bytes[0x64] == 1 && (e = ops->move(s, b, f)))
      return e;
    if ((p[0xedc] & 0x82u) == 2) {
      p[0xed4] = 0;
      w16(p, 0x50, 5);
      break;
    }
    if (!fade)
      return child_stop(f, 0x307208, GH_CHILD_UNSUPPORTED);
    if (!p[0xed4]) {
      if ((e = menu_fade(b, 15, 1, f)))
        return e;
      ++p[0xed4];
    }
    if (!gh_screen_fade_status_00307718(fade)) {
      w16(p, 0x50, 5);
      p[0xed4] = 0;
      p[0xedc] &= 0x7fu;
    }
    break;
  case 5:
    if ((r32(raw + 0x5dc) & 0x100000u) || !active)
      break;
    if (!ready_child)
      return child_stop(f, 0x1601d8, GH_CHILD_UNSUPPORTED);
    if ((e = ops->input(s, b, f)) || (e = ops->move(s, b, f)) || (e = menu_request(s, active, f)))
      return e;
    break;
  case 6:  /* Switch child. */
  case 8:  /* Close. */
  case 10: /* Save cursor. */
    if (!ready_child)
      return child_stop(f, 0x1601d8, GH_CHILD_UNSUPPORTED);
    if (state == 6)
      p[0xedc] |= 0x80;
  darken:
    if (state != 8 || !(p[0xedc] & 0x20u)) {
      if (!p[0xed4]) {
        if ((e = menu_fade(b, 15, 0, f)))
          return e;
        p[0xed4] = 1;
      }
      if (!fade)
        return child_stop(f, 0x307718, GH_CHILD_UNSUPPORTED);
      if (!(gh_screen_fade_status_00307718(fade) & 4u))
        break;
    }
    if (state == 10) {
      if ((e = ops->quit(s, b, f)))
        return e;
      w32(p, 0x48, r32(p + 0x4c));
      w16(p, 0x50, 12);
    } else {
      w16(p, 0x50, state + 1);
    }
    p[0xed4] = 0;
    break;
  case 7:
    if (r32(p + 0x4c) == 0xb)
      work->flags |= 0x8000;
    if (active) {
      if (!ready_child)
        return child_stop(f, 0x160654, GH_CHILD_UNSUPPORTED);
      if ((e = ops->quit(s, b, f)))
        return e;
      w16(p, 0x50, 2);
    }
    w32(p, 0x48, r32(p + 0x4c));
    break;
  case 9:
    if (active) {
      if (!ready_child)
        return child_stop(f, 0x1607a8, GH_CHILD_UNSUPPORTED);
      if ((e = ops->quit(s, b, f)))
        return e;
    }
    w32(raw, 0x5e0, r32(p + 0xee4));
    w32(p, 0x48, UINT32_MAX);
    w16(p, 0x50, 21);
    break;
  case 12:
    if (!s->save_map_active || !b->cursor)
      return child_stop(f, 0x160e78, GH_CHILD_UNSUPPORTED);
    if (!(r32(raw + 0x594) & 0x800) && !(r32(raw + 0x598) & 0x80000040u)) {
      if (!r16(p + 0x52)) {
        if (gh_scene_cursor_open_save_002bf1a0(b->cursor, work, 0) != GH_AUX_OK)
          return child_stop(f, 0x2bf1a0, GH_CHILD_UNSUPPORTED);
        w16(p, 0x52, 1);
      }
      if (r32(raw + 0x5e8) & 0x40000000)
        break;
      work->flags &= ~2u;
      w16(p, 0x52, 0);
    }
    w16(p, 0x50, 13);
    break;
  case 13:
    p[0x794] = 3;
    w16(p, 0x50, 2);
    w32(p, 0x48, 3);
    break;
  case 21:
    /* 16085C returns to the scene once the reverse fade has started.
     * The scene continues stepping it outside the paused child. */
    if (!(p[0xedc] & 0x10u)) {
      if (!p[0xed4]) {
        if ((e = menu_fade(b, 15, 1, f)))
          return e;
        p[0xed4] = 1;
      }
      if (!gh_screen_fade_status_00307718(fade))
        break;
    }
    w16(p, 0x50, 0);
    s->save_map_active = 0;
    w32(raw, 0x5e4, r32(raw + 0x5e4) & ~0x08000000u);
    w32(raw, 0x5d8, r32(p + 0xee0));
    p[0xed4] = 0;
    break;
  default:
    if (state < 0x16)
      return child_stop(f, 0x1601d8, GH_CHILD_UNSUPPORTED);
    break; /* actualout-of-range state also visits160C48 */
  }
  e = gh_game_children_alpha_step_00160c48(s, f);
  if (e)
    return e;
  if (!door_task && (work->flags & 0x20000u))
    return gh_game_children_depth_clear_002c7850(submit, context, f);
  return GH_CHILD_OK;
}

gh_child_status gh_game_children_cover_00160d50(const gh_game_children*s,gh_render_draw_env*env,gh_child_cover_submit submit,void*context,uint32_t*f){
 if(f)*f=0;if(!s||!env)return GH_CHILD_ARGUMENT;
 if(!env->ready)return child_stop(f,0x2c54e8,GH_CHILD_UNSUPPORTED);
 if(!submit)return child_stop(f,0x15b880,GH_CHILD_UNSUPPORTED);
 const gh_child_cover_quad quad={{{-1,-1,0,1},{513,-1,0,1},{-1,449,0,1},{513,449,0,1}},r32(s->bytes+0xed0),1,6,5,1,UINT64_C(0x8000000044),UINT64_C(0x3001d)};
 int emitted=-1;uint32_t pc=0;gh_child_status e=submit(context,&quad,&emitted,&pc);
 if(e)return child_stop(f,pc?pc:0x15b880,e);
 if(emitted!=0&&emitted!=1)return GH_CHILD_ARGUMENT;
 if(gh_render_draw_init_002c54e8(env)!=GH_RENDER_STEP_OK)return child_stop(f,0x2c54e8,GH_CHILD_UNSUPPORTED);
 env->scalar.bank=7;env->scalar.depth=1;return GH_CHILD_OK;
}
static gh_child_status save_map_trans_001640e8(const gh_game_children *s,
    const gh_game_child_view *child,gh_save_map_trans_submit submit,void *context,
    uint32_t *frontier)
{
    const uint8_t variant=child->bytes[0x64];
    /* 164978 receives 00567D70 and immediately returns. Door map variants
     * 2 and 3 proceed directly to the IDBase Trans at 2AAC28. */
    if(!s->save_map_inited||variant>3||
       !child->native_base||!child->native_base->initialized)
        return child_stop(frontier,0x1640e8,GH_CHILD_UNSUPPORTED);
    uint32_t original_frontier=0;
    gh_child_status status=submit(context,child->native_base,s->save_map_message,&original_frontier);
    return status?child_stop(frontier,original_frontier?original_frontier:0x2aac28,status):GH_CHILD_OK;
}

/* 165E88 calls 1661D8, then Trans on the main IDBase. 1661D8
 * interleaves the same 15C410 fan used by the cockpit with its IDs. */
static gh_child_status pause_trans_00165e88(gh_game_children *s, const gh_cockpit_frame_callbacks *draw,
                                            uint32_t *f)
{
  if (!s || s->pause_init_phase != 15 || !s->pause_bound || !draw || !draw->trans || !draw->fan)
    return child_stop(f, 0x165e88, GH_CHILD_UNSUPPORTED);
  static const unsigned order[] = {3, 1, 2, 0};
  uint32_t pc = 0;
  for (unsigned i = 0; i < 4; ++i) {
    if (i == 1) {
      gh_cockpit_fan fan;
      float progress;
      if (gh_pause_fan_prepare(s->pause_manager, draw->save, &fan, &progress, &pc))
        return child_stop(f, pc ? pc : 0x1661d8, GH_CHILD_UNSUPPORTED);
      memcpy(s->bytes + 0x60 + 0x220, &progress, sizeof progress);
      if (draw->fan(draw->context, &fan, &pc))
        return child_stop(f, pc ? pc : 0x15c410, GH_CHILD_UNSUPPORTED);
    }
    if (draw->trans(draw->context, &s->bases[order[i]], &pc))
      return child_stop(f, pc ? pc : 0x2aac28, GH_CHILD_UNSUPPORTED);
  }
  return GH_CHILD_OK;
}

static gh_child_status draw_children(const gh_game_children *s, const gh_boot_work *w,
                                     gh_render_draw_env *env, gh_child_cover_submit submit,
                                     gh_save_map_trans_submit map_trans, gh_game_children *pause_owner,
                                     const gh_cockpit_frame_callbacks *pause, void *context, uint32_t *f)
{
 if(f)*f=0;if(!s||!w)return GH_CHILD_ARGUMENT;
 if((w->system_flags&0x80000000u)||(r32((const uint8_t*)w+0x5dc)&0x100000u))return GH_CHILD_OK;
 gh_child_status e=gh_game_children_cover_00160d50(s,env,submit,context,f);if(e)return e;
 const gh_game_child_view*active=NULL;e=gh_game_children_active_00161288(s,&active);if(e)return e;
 if(!active||active->bytes[0x59])return GH_CHILD_OK;
 uint16_t state=r16(s->bytes+0x50);
 if(state==4||state==5||state==6||state==8||state==10||state==14||state==17){
  if(r32(active->bytes+0x70)!=active->vtable_address)return child_stop(f,0x160c20,GH_CHILD_UNSUPPORTED);
  if (active->kind == 0 && pause)
    return pause_trans_00165e88(pause_owner, pause, f);
  if (active->kind == 2 && pause && pause->trans && s->initialized_child == active &&
      s->menu_primary == active->native_base && s->pause_bound) {
    uint32_t pc = 0;
    if (pause->trans(pause->context, s->menu_primary, &pc))
      return child_stop(f, pc ? pc : 0x2aac28, GH_CHILD_UNSUPPORTED);
    return GH_CHILD_OK;
  }
  if (active->kind == 3 && map_trans)
    return save_map_trans_001640e8(s, active, map_trans, context, f);
  return child_stop(f, menu_children[active->kind].trans_pc, GH_CHILD_UNSUPPORTED);
 }
 return GH_CHILD_OK;
}

gh_child_status gh_game_children_draw_with_save_map_00160b90(const gh_game_children *s,
                                                             const gh_boot_work *w, gh_render_draw_env *env,
                                                             gh_child_cover_submit submit,
                                                             gh_save_map_trans_submit map_trans,
                                                             void *context, uint32_t *f)
{
  return draw_children(s, w, env, submit, map_trans, NULL, NULL, context, f);
}

gh_child_status gh_game_children_draw_with_menus_00160b90(
    gh_game_children *s, const gh_boot_work *w, gh_render_draw_env *env, gh_child_cover_submit submit,
    gh_save_map_trans_submit map_trans, const gh_cockpit_frame_callbacks *pause, void *context, uint32_t *f)
{
  return draw_children(s, w, env, submit, map_trans, s, pause, context, f);
}

gh_child_status gh_game_children_draw_00160b90(const gh_game_children *s,
    const gh_boot_work *w,gh_render_draw_env *env,gh_child_cover_submit submit,
    void *context,uint32_t *f)
{
    return gh_game_children_draw_with_save_map_00160b90(s,w,env,submit,NULL,context,f);
}

gh_child_status gh_game_children_quit_001612a8(gh_game_children*s,gh_boot_work*w,uint32_t*f){
 if(f)*f=0;if(!s||!w)return GH_CHILD_ARGUMENT;
 if(r32((const uint8_t*)w+0x5e4)&0x8000000)return child_stop(f,0x15ff10,GH_CHILD_UNSUPPORTED);
 return GH_CHILD_OK;
}

static gh_id_base *save_map_base(gh_game_children *s)
{
    return s->pairs[3].native_base;
}

/* Readable MIT cSubScr_SubScrOn. The existing host callers bind pause0 and
 * SaveMap3; later active child operations keep their original frontiers. */
gh_child_status gh_game_children_open_00160020(gh_game_children *s,
 gh_boot_work *work,gh_game_title_player *player,unsigned kind,uint8_t selection,
 uint8_t argument,int *started,uint32_t *frontier)
{
 if(frontier)*frontier=0;
 if(!s||!work||!started||s->count!=9||(kind!=0&&kind!=3))return GH_CHILD_ARGUMENT;
 *started=0;
 uint8_t *w=(uint8_t*)work,*p=s->bytes;
 const uint32_t flags=r32(w+0x5e4);
 if((flags&UINT32_C(0x30200040))||(work->flags&8)||r16(p+0x50))return GH_CHILD_OK;
 if(!player||!player->ready||!player->view.bytes||player->view.size<0x550)
  return child_stop(frontier,0x2db6b0,GH_CHILD_UNSUPPORTED);
 p[0xedc]=argument;
 w32(p,0xee0,r32(w+0x5d8));w32(p,0xee4,r32(w+0x5e0));
 w32(p,0x48,kind);p[0xf15]=0;
 p[0x794]=kind==3?selection:0;
 w16(p,0x50,1);
 w32(player->view.bytes,0x54c,0x40a00000);
 w32(w,0x5d8,r32(w+0x5d8)|0xf8040000u);
 w32(w,0x5e0,r32(w+0x5e0)|0x02000000u);
 w32(w,0x5e4,flags|0x08000000u);
 w32(p,0xee8,kind);p[0xf15]++;
 *started=1;
 return GH_CHILD_OK;
}

gh_child_status gh_game_children_save_map_open_variant_00160020(gh_game_children *s,
 const gh_save_map_bindings *b,unsigned variant,int *started,uint32_t *frontier)
{
 if(frontier)*frontier=0;
 if(!b||(variant!=1&&variant!=2))return GH_CHILD_ARGUMENT;
 gh_child_status status=gh_game_children_open_00160020(s,b->work,b->player,3,
     (uint8_t)variant,0x11,started,frontier);
 if(!status&&*started){
  s->save_map_room=b->map_room;s->save_map_target=b->target_room;s->save_map_active=1;
 }
 return status;
}

gh_child_status gh_game_children_save_map_open_00160020(gh_game_children *s,
    const gh_save_map_bindings *b,int *started,uint32_t *frontier)
{
    return gh_game_children_save_map_open_variant_00160020(s,b,2,started,frontier);
}

/* Actual161500 ->2ACFA8 ->200CB0/201160, then164FB0 ->2ACCF8.
 * The localized IDD is a complete resource, not an additive overlay: the
 * matched2ACFA8 chooses US when present and otherwise the base filename.
 * The caller retains164F30's prior1615D0/bank1:12 initialization ordering.
 * Outer scene pumps DVD; waiting here never claims the child Init finished. */
static gh_child_status menu_resource_00161500(gh_game_children *s, const gh_save_map_bindings *b,
                                               unsigned kind, unsigned bank, const char *localized,
                                               const char *fallback, int *ready, uint32_t *frontier)
{
  if (frontier)
    *frontier = 0;
  if (!s || !b || !ready || !b->work)
    return GH_CHILD_ARGUMENT;
  *ready = 0;
  if (!b->dvd || !b->dvd->disc || !b->subscreen_heap || !b->manager || b->work->language != 1)
    return child_stop(frontier, 0x161500, GH_CHILD_UNSUPPORTED);
  if (s->count != 9 || r32(s->bytes + 0x48) != kind || r16(s->bytes + 0x50) != 2)
    return child_stop(frontier, menu_children[kind].init_pc, GH_CHILD_UNSUPPORTED);
  if (s->pause_job &&
      (s->pause_dvd != b->dvd || s->pause_heap != b->subscreen_heap || s->pause_manager != b->manager || s->menu_bank != bank))
    return child_stop(frontier, 0x161500, GH_CHILD_UNSUPPORTED);
  const gh_game_child_view *child = NULL;
  if (gh_game_children_active_00161288(s, &child) || !child || !child->native_base)
    return child_stop(frontier, 0x161500, GH_CHILD_ARGUMENT);
  if (!s->pause_job) {
    if (b->manager->pair[bank].bound)
      return child_stop(frontier, 0x2accf8, GH_CHILD_UNSUPPORTED);
    size_t index;
    gh_disc_error error = gh_disc_find(b->dvd->disc, localized, &index);
    if (error != GH_DISC_OK && error != GH_DISC_NOT_FOUND)
      return child_stop(frontier, 0x2acfa8, GH_CHILD_UNSUPPORTED);
    s->pause_local = error == GH_DISC_OK;
    const char *path = s->pause_local ? localized : fallback;
    gh_disc_entry file;
    if ((!s->pause_local && gh_disc_find(b->dvd->disc, path, &index) != GH_DISC_OK) ||
        gh_disc_entry_at(b->dvd->disc, index, &file) != GH_DISC_OK || !file.size || file.size > SIZE_MAX)
      return child_stop(frontier, 0x200cb0, GH_CHILD_UNSUPPORTED);
    s->pause_job = gh_dvd_read_alloc(b->dvd, path, &s->pause_asset, b->subscreen_heap, 0, 0, 0, 0);
    if (!s->pause_job)
      return child_stop(frontier, 0x200cb0,
                        b->dvd->last_error == GH_DVD_MEMORY ? GH_CHILD_MEMORY : GH_CHILD_UNSUPPORTED);
    s->pause_asset_size = (size_t)file.size;
    s->pause_dvd = b->dvd;
    s->pause_heap = b->subscreen_heap;
    s->pause_manager = b->manager;
    s->menu_bank = bank;
    s->menu_primary = child->native_base;
    /* Retain the guest-width job ID, but keep its data pointer native. */
    w32(s->bytes + child->original_offset, 0x54, s->pause_job);
    return GH_CHILD_OK;
  }
  if (gh_dvd_check(b->dvd, s->pause_job))
    return GH_CHILD_OK;
  if ((b->dvd->failed_id == s->pause_job && b->dvd->last_error == GH_DVD_IO) || !s->pause_asset.pointer ||
      !s->pause_asset_size)
    return child_stop(frontier, 0x201160, GH_CHILD_UNSUPPORTED);
  if (!s->pause_bound) {
    if (b->manager->pair[bank].bound)
      return child_stop(frontier, 0x2accf8, GH_CHILD_UNSUPPORTED);
    const gh_bundle_entry data = {.bytes = s->pause_asset.pointer, .size = s->pause_asset_size};
    /* Restore the unbound pair if2ACCF8 rejects either table, so malformed
         * data cannot leave a partially published bank. */
    gh_id_pair old = b->manager->pair[bank];
    if (gh_id_set_data_002accf8(b->manager, bank, &data) != GH_MENU_OK) {
      b->manager->pair[bank] = old;
      return child_stop(frontier, 0x2accf8, GH_CHILD_UNSUPPORTED);
    }
    s->pause_pair = b->manager->pair[bank];
    s->pause_bound = 1;
  }
  const gh_id_pair *pair = &b->manager->pair[bank];
  if (!pair->bound || pair->data.bytes != s->pause_pair.data.bytes ||
      pair->data.size != s->pause_pair.data.size ||
      pair->texture_data.bytes != s->pause_pair.texture_data.bytes ||
      pair->texture_data.size != s->pause_pair.texture_data.size)
    return child_stop(frontier, 0x2accf8, GH_CHILD_UNSUPPORTED);
  *ready = 1;
  return GH_CHILD_OK;
}

gh_child_status gh_game_children_pause_resource_00161500(gh_game_children *s, const gh_save_map_bindings *b,
                                                         int *ready, uint32_t *frontier)
{
  return menu_resource_00161500(s, b, 0, 4, "id/local/US/idsubscrmenu_US.idd", "id/idsubscrmenu.idd", ready,
                                frontier);
}

/* Actual164F30 through the delay-slot store16514C. Native pointers stay
 * in sidecars; the four original cache ranges contain no truncated pointers. */
static gh_child_status pause_cache(gh_game_children *s, const gh_save_map_bindings *b, unsigned base_index,
                                   gh_id_entry **out, unsigned count, int restore, uint32_t *frontier)
{
  gh_id_base *base = &s->bases[base_index];
  for (unsigned i = 0; i < count; i++) {
    int fallback = 0;
    gh_id_entry *entry;
    if (gh_id_base_get_work_002aa410(b->id_runtime, base, (int)i, &entry, &fallback) != GH_ID_OK ||
        fallback)
      return child_stop(frontier, 0x2aa410, GH_CHILD_UNSUPPORTED);
    if (restore && gh_id_entry_restore_source_002aa2d0(base, entry) != GH_ID_OK)
      return child_stop(frontier, 0x2aa2d0, GH_CHILD_UNSUPPORTED);
    out[i] = entry;
  }
  return GH_CHILD_OK;
}
gh_child_status gh_game_children_pause_init_00164f30(gh_game_children *s, const gh_save_map_bindings *b,
                                                     uint32_t *frontier)
{
  if (frontier)
    *frontier = 0;
  if (!s || !b || !b->work)
    return GH_CHILD_ARGUMENT;
  if (s->count != 9 || r32(s->bytes + 0x48) != 0 || r16(s->bytes + 0x50) != 2)
    return child_stop(frontier, 0x164f30, GH_CHILD_UNSUPPORTED);
  if (!b->id_runtime)
    return child_stop(frontier, 0x2a9ea0, GH_CHILD_UNSUPPORTED);
  uint8_t *p = s->bytes + 0x60;
  int original = 0;
  gh_id_base *main = &s->bases[0], *secondary = &s->bases[1], *common = &s->bases[2], *last = &s->bases[3];
  if (s->pause_init_phase &&
      (s->pause_runtime != b->id_runtime ||
       (s->pause_job &&
        (s->pause_dvd != b->dvd || s->pause_heap != b->subscreen_heap || s->pause_manager != b->manager))))
    return child_stop(frontier, 0x164f30, GH_CHILD_UNSUPPORTED);
  if (!s->pause_init_phase) {
    s->pause_runtime = b->id_runtime;
    w32(p, 0x68, r32((const uint8_t *)b->work + 0x5d8));
    w32(p, 0x6c, r32((const uint8_t *)b->work + 0x5e0));
    s->pause_init_phase = 1;
  }
  if (s->pause_init_phase == 1) {
    if (gh_id_base_initialize_002a9ea0(b->id_runtime, common, 1, 12, NULL, NULL, &original) != GH_ID_OK ||
        original != 1)
      return child_stop(frontier, common->first_unported ? common->first_unported : 0x2a9ea0,
                        GH_CHILD_UNSUPPORTED);
    s->pause_init_phase = 2;
  }
  if (s->pause_init_phase == 2) {
    if (gh_id_base_restart_anim(common, NULL, NULL) != GH_ID_OK)
      return child_stop(frontier, common->first_unported ? common->first_unported : 0x2abbe8,
                        GH_CHILD_UNSUPPORTED);
    s->pause_init_phase = 3;
  }
  if (s->pause_init_phase == 3) {
    int ready = 0;
    gh_child_status e = gh_game_children_pause_resource_00161500(s, b, &ready, frontier);
    if (e || !ready)
      return e;
    s->pause_init_phase = 4;
  }
  gh_id_base *ordered[] = {main, secondary, last};
  while (s->pause_init_phase >= 4 && s->pause_init_phase < 7) {
    unsigned i = s->pause_init_phase - 4;
    gh_id_base *base = ordered[i];
    if (gh_id_base_initialize_002a9ea0(b->id_runtime, base, 4, (int)i, NULL, NULL, &original) != GH_ID_OK ||
        original != 1)
      return child_stop(frontier, base->first_unported ? base->first_unported : 0x2a9ea0,
                        GH_CHILD_UNSUPPORTED);
    s->pause_init_phase++;
  }
  if (s->pause_init_phase == 7) {
    if (!b->font || !b->packed)
      return child_stop(frontier, 0x2a9f30, GH_CHILD_ARGUMENT);
    gh_child_status bound = menu_bind_text(s, b, main, 4, 3, frontier);
    if (bound)
      return bound;
    s->pause_init_phase = 8;
  }
  while (s->pause_init_phase >= 8 && s->pause_init_phase < 11) {
    unsigned i = s->pause_init_phase - 8;
    gh_id_base *base = ordered[i];
    if (gh_id_base_restart_anim(base, NULL, NULL) != GH_ID_OK)
      return child_stop(frontier, base->first_unported ? base->first_unported : 0x2abbe8,
                        GH_CHILD_UNSUPPORTED);
    if (i)
      base->hide = 1;
    s->pause_init_phase++;
  }
  if (s->pause_init_phase == 11) {
    w32(p, 0x60, 0);
    gh_child_status e = pause_cache(s, b, 0, s->pause_main_entries, 31, 0, frontier);
    if (e)
      return e;
    e = pause_cache(s, b, 1, s->pause_secondary_entries, 10, 1, frontier);
    if (e)
      return e;
    e = pause_cache(s, b, 2, s->pause_common_entries, 19, 1, frontier);
    if (e)
      return e;
    e = pause_cache(s, b, 3, s->pause_last_entries, 6, 1, frontier);
    if (e)
      return e;
    for (unsigned i = 1; i <= 4; i++)
      s->pause_secondary_entries[i]->flags |= UINT32_C(0x08000000);
    s->pause_init_phase = 12;
  }
  if (s->pause_init_phase == 12) {
    /* 1FA010 uses the canonical mutable save; its level-four result is
         * folded to three, level-five to four, then converted to zero-based. */
    if (!b->save.bytes || b->save.size < GH_CORE_SAVE_BYTES)
      return child_stop(frontier, 0x1fa010, GH_CHILD_UNSUPPORTED);
    if (!b->player || !b->player->view.bytes || b->player->view.size < 0x54c)
      return child_stop(frontier, 0x2db6b0, GH_CHILD_UNSUPPORTED);
    int16_t hp;
    uint32_t pc = 0;
    if (gh_title_player_read_vitality(&b->player->view, &hp, &pc) != GH_PLAYER_OK)
      return child_stop(frontier, pc ? pc : 0x1651a8, GH_CHILD_UNSUPPORTED);
    int16_t maximum = (int16_t)r16(b->player->view.bytes + 0x548);
    if (maximum <= 0)
      return child_stop(frontier, 0x1651cc, GH_CHILD_UNSUPPORTED);
    if (!b->heat)
      return child_stop(frontier, 0x2a9c98, GH_CHILD_UNSUPPORTED);
    float heatmax, heatcurrent;
    memcpy(&heatmax, b->heat, 4);
    memcpy(&heatcurrent, b->heat + 4, 4);
    if (!isfinite(heatmax) || heatmax < 0 || !isfinite(heatcurrent))
      return child_stop(frontier, 0x2a9c98, GH_CHILD_UNSUPPORTED);
    int32_t save_maximum = (int32_t)r32(b->save.bytes + 0x80);
    /* Existing cockpit numeric domain for exact integer->binary32. */
    if (save_maximum < -16777216 || save_maximum > 16777216)
      return child_stop(frontier, 0x1fac80, GH_CHILD_UNSUPPORTED);
    unsigned level;
    if (gh_core_save_game_level_001fa010(b->save, b->boot_elf, b->boot_elf_bytes, &level) || !level ||
        level > 5)
      return child_stop(frontier, 0x1fa010, GH_CHILD_UNSUPPORTED);
    if (level == 4)
      level = 3;
    else if (level == 5)
      level = 4;
    level--;
    fenv_t env;
    if (feholdexcept(&env))
      return child_stop(frontier, 0x1651cc, GH_CHILD_UNSUPPORTED);
    if (fesetround(FE_TONEAREST)) {
      (void)fesetenv(&env);
      return child_stop(frontier, 0x1651cc, GH_CHILD_UNSUPPORTED);
    }
    volatile float hp_ratio = (float)hp / (float)maximum;
    volatile float heat_ratio = heatmax == 0 ? 0.0f : heatcurrent / heatmax;
    volatile float life_delta = (float)save_maximum - 100.0f;
    volatile float life_fraction = life_delta / 260.0f;
    float life_multiplier;
    uint32_t bits = 0x40266666u;
    memcpy(&life_multiplier, &bits, 4);
    volatile float life_product = life_fraction * life_multiplier;
    volatile float life_scale = life_product + 1.0f;
    volatile float heat_delta = heatmax - 120.0f;
    volatile float heat_fraction = heat_delta / 150.0f;
    volatile float heat_product = heat_fraction * 1.25f;
    volatile float heat_scale = heat_product + 1.0f;
    volatile float secondary_y = s->pause_secondary_entries[0]->pos_y - 60.0f;
    volatile float common_y = s->pause_common_entries[6]->pos_y - 60.0f;
    volatile float last_y = s->pause_last_entries[0]->pos_y - 60.0f;
    int numeric_ok = isfinite(hp_ratio) && isfinite(heat_ratio) && isfinite(life_scale) &&
                     isfinite(heat_scale) && isfinite(secondary_y) && isfinite(common_y) &&
                     isfinite(last_y);
    if (fesetenv(&env) || !numeric_ok)
      return child_stop(frontier, 0x1651cc, GH_CHILD_UNSUPPORTED);
    gh_id_entry **secondary = s->pause_secondary_entries, **last = s->pause_last_entries;
    secondary[level + 1]->flags &= ~UINT32_C(0x08000000);
    secondary[6]->scale_x = hp_ratio;
    secondary[7]->scale_x = heat_ratio;
    if (b->heat[0x10]) {
      secondary[8]->flags &= ~UINT32_C(0x08000000);
      secondary[8]->scale_x = heat_ratio;
    } else {
      float full_threshold;
      bits = 0x3f7ff972u;
      memcpy(&full_threshold, &bits, 4);
      if (heat_ratio > full_threshold)
        secondary[8]->flags &= ~UINT32_C(0x08000000);
      else
        secondary[7]->color_base = heatcurrent >= 240.0f   ? 0x80808080u
                                   : heatcurrent >= 120.0f ? 0x804e6060u
                                                           : 0x80744042u;
    }
    for (unsigned i = 2; i <= 4; i++)
      last[i]->flags |= UINT32_C(0x08000000);
    if (level == 3) {
      last[1]->flags &= ~UINT32_C(0x08000000);
      last[5]->flags |= UINT32_C(0x08000000);
      if (hp_ratio < .8f)
        last[2]->flags &= ~UINT32_C(0x08000000);
      if (hp_ratio < .5f)
        last[3]->flags &= ~UINT32_C(0x08000000);
      if (hp_ratio < .25f)
        last[4]->flags &= ~UINT32_C(0x08000000);
    } else {
      /* Original entry+84 is its integer seed, not f80 or message90. */
      last[5]->seed = level + 1;
      last[5]->flags &= ~UINT32_C(0x08000000);
      last[1]->flags |= UINT32_C(0x08000000);
    }
    unsigned owned = 0, capacity = b->save.bytes[0x156];
    /* 1FABB0 runs BEFORE 1FAEE0 may force capacity to six. */
    for (unsigned i = 0; i < 6 && i < capacity; i++)
      if (b->save.bytes[0xa8 + i])
        owned++;
    for (unsigned i = 0; i < 6; i++) {
      if (i < owned)
        s->pause_common_entries[i]->flags &= ~UINT32_C(0x08000000);
      else
        s->pause_common_entries[i]->flags |= UINT32_C(0x08000000);
      if (r32((const uint8_t *)b->work + 0x598) & 0x08000000u)
        b->save.bytes[0x156] = 6;
      capacity = b->save.bytes[0x156];
      if (i < capacity)
        s->pause_common_entries[i + 7]->flags &= ~UINT32_C(0x08000000);
      else
        s->pause_common_entries[i + 7]->flags |= UINT32_C(0x08000000);
    }
    secondary[0]->pos_y = secondary_y;
    s->pause_common_entries[6]->pos_y = common_y;
    last[0]->pos_y = last_y;
    secondary[5]->scale_x = life_scale;
    secondary[9]->scale_x = heat_scale;
    w32(p, 0x298, 0);
    s->pause_init_phase = 13;
  }
  /* 166540 uses a second DVD allocation, separate from the ID data.
     * A pending read retains the completed gauges and the same native owner. */
  if (s->pause_init_phase == 13) {
    if (!s->pause_photo_job) {
      const uint8_t *first=gh_elf_file_span(b->boot_elf,b->boot_elf_bytes,0x41f718,0x24);
      return begin_picture_00166540(s,first,frontier);
    }
    if (gh_dvd_check(b->dvd, s->pause_photo_job))
      return GH_CHILD_OK;
    if (b->dvd->failed_id == s->pause_photo_job || !s->pause_photo.pointer)
      return child_stop(frontier, 0x201160, GH_CHILD_UNSUPPORTED);
    p[0x2a2] = p[0x2a0] = p[0x2a1] = 0;
    s->pause_main_entries[22]->message = 0x2005;
    s->pause_main_entries[19]->seed = 0;
    uint8_t *work = (uint8_t *)b->work;
    w32(work, 0x5e0, r32(work + 0x5e0) | UINT32_C(0xfe200000));
    s->pause_init_phase = 14;
  }
  if (s->pause_init_phase == 14) {
    if (!b->stage || gh_stage_skills_initialize(&b->stage->skills, b->stage->core_bin,
                                                b->stage->core_bin_bytes, b->work, b->save) != GH_STAGE_OK)
      return child_stop(frontier, 0x2c8ef8, GH_CHILD_UNSUPPORTED);
    s->pause_init_phase = 15;
  }
  return GH_CHILD_OK;
}

/* Native shutdown, including a cancelled DVD or partially constructed
 * menu. In-game vtable Quit is a separate call. Unwind in pool LIFO order. */
static gh_child_status pause_release_owned(gh_game_children *s)
{
  if (!s)
    return GH_CHILD_ARGUMENT;
  if (!s->pause_init_phase && !s->pause_job)
    return GH_CHILD_OK;
  gh_child_status picture=release_picture(s);
  if(picture)return picture;
  if (s->pause_job && gh_dvd_check(s->pause_dvd, s->pause_job) &&
      !gh_dvd_cancel(s->pause_dvd, s->pause_job))
    return GH_CHILD_UNSUPPORTED;
  if (s->pause_bound) {
    const gh_id_pair *pair = &s->pause_manager->pair[s->menu_bank];
    if (!pair->bound || pair->data.bytes != s->pause_pair.data.bytes ||
        pair->texture_data.bytes != s->pause_pair.texture_data.bytes)
      return GH_CHILD_UNSUPPORTED;
  }
  /* 1655D8 releases the four pause bases in reverse allocation order.
   * 161CC0 and 161780 own only their primary base. */
  const unsigned order[] = {3, 1, 0, 2};
  const int single = s->menu_primary && s->menu_primary != &s->bases[0];
  for (unsigned i = 0; i < (single ? 1u : 4u); ++i) {
    gh_id_base *base = single ? s->menu_primary : &s->bases[order[i]];
    int released, reclaimed;
    if (base->entries &&
        gh_id_base_release_002aa078(s->pause_runtime, base, &released, &reclaimed) != GH_ID_OK)
      return GH_CHILD_UNSUPPORTED;
  }
  if (s->pause_bound) {
    s->pause_manager->pair[s->menu_bank] = (gh_id_pair){0};
    s->pause_bound = 0;
  }
  menu_restore_text(s);
  if (s->pause_asset.pointer && gh_heap_release(s->pause_heap, s->pause_asset) != GH_MEM_OK)
    return GH_CHILD_MEMORY;
  s->pause_asset = (gh_r207_allocation){0};
  s->pause_pair = (gh_id_pair){0};
  s->pause_job = 0;
  s->pause_runtime = NULL;
  s->menu_primary = NULL;
  s->menu_bank = 0;
  s->pause_init_phase = 0;
  s->initialized_child = NULL;
  return GH_CHILD_OK;
}

gh_child_status gh_game_children_pause_dispose(gh_game_children *s)
{
  return pause_release_owned(s);
}

static gh_child_status save_map_resource(gh_game_children *s,const gh_save_map_bindings *b,
    int *ready,uint32_t *frontier)
{
    *ready=0;
    if(!b->dvd||!b->dvd->disc||!b->subscreen_heap||!b->manager||!b->id_runtime||!b->font||
       !b->packed||!b->language||b->work->language!=1)
        return child_stop(frontier,0x161500,GH_CHILD_UNSUPPORTED);
    const char *path="id/local/US/idsubscrmap_US.idd";
    if(!s->save_map_job){
        if(b->manager->pair[7].bound)return child_stop(frontier,0x2accf8,GH_CHILD_UNSUPPORTED);
        s->save_map_job=gh_dvd_read_alloc(b->dvd,path,&s->save_map_asset,b->subscreen_heap,0,0,0,0);
        if(!s->save_map_job)return child_stop(frontier,0x200cb0,GH_CHILD_MEMORY);
        return GH_CHILD_OK;
    }
    if(gh_dvd_check(b->dvd,s->save_map_job))return GH_CHILD_OK;
    size_t index;
    gh_disc_entry file;
    if((b->dvd->failed_id==s->save_map_job&&b->dvd->last_error==GH_DVD_IO)||
       gh_disc_find(b->dvd->disc,path,&index)!=GH_DISC_OK||gh_disc_entry_at(b->dvd->disc,index,&file)!=GH_DISC_OK||
       !s->save_map_asset.pointer||file.size>SIZE_MAX)
        return child_stop(frontier,0x201160,GH_CHILD_UNSUPPORTED);
    gh_id_base *base=save_map_base(s);
    if(!s->save_map_bound){
        const gh_bundle_entry data={.bytes=s->save_map_asset.pointer,.size=(size_t)file.size};
        if(gh_id_set_data_002accf8(b->manager,7,&data)!=GH_MENU_OK)
            return child_stop(frontier,0x2accf8,GH_CHILD_UNSUPPORTED);
        s->save_map_bound=1;
    }
    int original;
    if(!base->initialized){
        if(gh_id_base_initialize_002a9ea0(b->id_runtime,base,7,0,NULL,NULL,&original)!=GH_ID_OK||original!=1)
            return child_stop(frontier,0x2a9ea0,GH_CHILD_UNSUPPORTED);
        if(gh_id_base_restart_anim(base,0,0)!=GH_ID_OK)
            return child_stop(frontier,0x2abbe8,GH_CHILD_UNSUPPORTED);
    }
    gh_child_status bound=menu_bind_text(s,b,base,7,1,frontier);
    if(bound)return bound;
    for(unsigned i=0;i<28;++i)
        if(gh_id_base_get_work_002aa410(b->id_runtime,base,(int)i,&s->save_map_entries[i],NULL)!=GH_ID_OK)
            return child_stop(frontier,0x2aa410,GH_CHILD_UNSUPPORTED);
    *ready=1;
    return GH_CHILD_OK;
}


static float menu_word_float(const uint8_t *p,size_t offset)
{
    float value;
    memcpy(&value,p+offset,sizeof(value));
    return value;
}

/* 161BD0 and 1616A8 borrow a single subscreen base. Preserve the
 * 1615D0 snapshot over DVD waits, then restart exactly once, before text. */
static gh_child_status menu_single_init(gh_game_children *s, const gh_save_map_bindings *b, unsigned kind,
                                        unsigned bank, const char *localized, const char *fallback,
                                        unsigned count, int pack, int *ready, uint32_t *f)
{
  const gh_game_child_view *child = NULL;
  *ready = 0;
  if (gh_game_children_active_00161288(s, &child) || !child || child->kind != kind || !b->id_runtime ||
      (pack >= 0 && (!b->packed || !b->font)) || (s->pause_init_phase && s->pause_runtime != b->id_runtime))
    return child_stop(f, menu_children[kind].init_pc, GH_CHILD_UNSUPPORTED);
  uint8_t *p = s->bytes + child->original_offset;
  if (!s->pause_init_phase) {
    s->pause_runtime = b->id_runtime;
    w32(p, 0x68, r32((const uint8_t *)b->work + 0x5d8));
    w32(p, 0x6c, r32((const uint8_t *)b->work + 0x5e0));
    s->pause_init_phase = 1;
  }
  int loaded = 0;
  gh_child_status status = menu_resource_00161500(s, b, kind, bank, localized, fallback, &loaded, f);
  if (status || !loaded)
    return status;
  gh_id_base *base = s->menu_primary;
  if (s->pause_init_phase == 1) {
    int original = 0;
    if (gh_id_base_initialize_002a9ea0(b->id_runtime, base, bank, 0, NULL, NULL, &original) ||
        original != 1)
      return child_stop(f, base->first_unported ? base->first_unported : 0x2a9ea0, GH_CHILD_UNSUPPORTED);
    s->pause_init_phase = 2;
  }
  if (s->pause_init_phase == 2) {
    /* 2ABA78 followed by an explicit playing=1, like 2ABBE8. */
    if (gh_id_base_restart_anim(base, NULL, NULL))
      return child_stop(f, base->first_unported ? base->first_unported : 0x2aba78, GH_CHILD_UNSUPPORTED);
    s->pause_init_phase = 3;
  }
  if (pack >= 0 && (status = menu_bind_text(s, b, base, bank, pack, f)))
    return status;
  w32(p, 0x60, kind);
  memset(p + 0x5a, 0, 4);
  status = pause_cache(s, b, (unsigned)(base - s->bases), s->pause_main_entries, count, 0, f);
  if (status)
    return status;
  *ready = 1;
  return GH_CHILD_OK;
}

static gh_child_status menu_single_quit(gh_game_children *s, const gh_save_map_bindings *b, uint32_t *f)
{
  if (!s->initialized_child || s->initialized_child->native_base != s->menu_primary ||
      b->id_runtime != s->pause_runtime || b->manager != s->pause_manager ||
      b->subscreen_heap != s->pause_heap || b->dvd != s->pause_dvd)
    return child_stop(f, 0x1615f0, GH_CHILD_ARGUMENT);
  uint8_t *p = s->bytes + s->initialized_child->original_offset;
  w32((uint8_t *)b->work, 0x5d8, r32(p + 0x68));
  w32((uint8_t *)b->work, 0x5e0, r32(p + 0x6c));
  gh_child_status status = pause_release_owned(s);
  if (status)
    return child_stop(f, 0x2aa078, status);
  w32(p, 0x50, 0);
  w32(p, 0x60, UINT32_MAX);
  p[0x64] = 0;
  return GH_CHILD_OK;
}

static gh_child_status reel_init_00161bd0(gh_game_children *s, const gh_save_map_bindings *b, int *ready,
                                          uint32_t *f)
{
  gh_child_status status = menu_single_init(s, b, 2, 6, "id/local/US/idsubscrgodreel_US.idd",
                                            "id/idsubscrgodreel.idd", 27, 1, ready, f);
  if (!status && *ready)
    memset(s->bytes + 0x620 + 0xec, 0, 4);
  return status;
}

static gh_child_status menu_single_move(gh_game_children *s, uint32_t *f)
{
  gh_id_frontier detail = {0};
  if (gh_id_jobs_move_reference_rotation(s->menu_primary, NULL, NULL, &detail))
    return child_stop(f, detail.address ? detail.address : 0x2aaa40, GH_CHILD_UNSUPPORTED);
  return GH_CHILD_OK;
}

enum { REEL_ROWS = 28, REEL_VISIBLE = 6 };

static void reel_label(gh_id_entry *entry, unsigned id)
{
  entry->b8b = id == GH_REEL_EMPTY ? 7 : 6;
  entry->message = id == GH_REEL_EMPTY ? 0x30c1 : (uint16_t)(0x30d1 + id);
}

static gh_child_status reel_move_00161d08(gh_game_children *s, const gh_save_map_bindings *b, uint32_t *f)
{
  const uint8_t *list = gh_elf_file_span(b->boot_elf, b->boot_elf_bytes, 0x3bd938, 4 * REEL_ROWS);
  const uint8_t *anchors = gh_elf_file_span(b->boot_elf, b->boot_elf_bytes, 0x41f3e0, 0x38);
  uint8_t *p = s->bytes + 0x620;
  gh_id_entry **e = s->pause_main_entries;
  const int row = (int8_t)p[0xec];
  const unsigned column = p[0xed], cursor = p[0xee], scroll = p[0xef];
  if (!list || !anchors || row < -1 || row >= 5 || column >= 2 || cursor >= REEL_VISIBLE ||
      scroll > REEL_ROWS - REEL_VISIBLE || !s->menu_primary || !e[24]->source)
    return child_stop(f, 0x161d08, GH_CHILD_BOUNDS);
  e[0]->pos_x = menu_word_float(anchors, 0x18 + column * 4);
  if (row >= 0)
    e[0]->pos_y = menu_word_float(anchors, row * 4);
  e[1]->pos_y = menu_word_float(anchors, 0x20 + cursor * 4);
  e[22]->message = e[23]->message = 0x20bb;
  /* Cache table indices, not technique IDs. Rebuild after each assignment
   * so the replaced reel reappears in its original position. */
  uint8_t *available = p + 0xf1;
  unsigned count = 0;
  for (unsigned i = 0; i < REEL_ROWS; ++i) {
    const unsigned id = r32(list + 4 * i);
    if (gh_reel_owned_001fb928(b->save, b->work, id) && !gh_reel_equipped(b->save, id))
      available[count++] = i;
  }
  p[0xf0] = count;
  for (unsigned i = 0; i < GH_REEL_SLOTS; ++i)
    reel_label(e[2 + i], gh_reel_at_001fc198(b->save, i));
  for (unsigned i = 0; i < REEL_VISIBLE; ++i)
    reel_label(e[12 + i], scroll + i < count ? r32(list + 4 * available[scroll + i]) : GH_REEL_EMPTY);

  menu_entry_show(e[20], row == -1);
  menu_entry_show(e[0], row >= 0 && !p[0x5a]);
  menu_entry_show(e[1], row >= 0 && p[0x5a]);
  if (row == -1) {
    e[0]->flags |= 8;
  } else {
    e[0]->flags &= ~8u;
    e[21]->flags &= ~8u;
    if (p[0x5a] && e[12 + cursor]->b8b != 6)
      e[22]->message = e[23]->message = 0x20bc;
  }
  gh_id_entry *bar = e[24];
  bar->scale_y = 1.0f;
  bar->pos_y = menu_word_float(bar->source, 0xc);
  if (count > REEL_VISIBLE) {
    fenv_t env;
    if (feholdexcept(&env))
      return child_stop(f, 0x1620a8, GH_CHILD_UNSUPPORTED);
    if (fesetround(FE_TOWARDZERO)) {
      (void)fesetenv(&env);
      return child_stop(f, 0x1620a8, GH_CHILD_UNSUPPORTED);
    }
    bar->scale_y = 6.0f / (float)count;
    volatile float travel = menu_word_float(bar->source, 0x18) * (1.0f - bar->scale_y);
    volatile float fraction = (float)scroll / (float)(count - REEL_VISIBLE);
    volatile float offset = travel * fraction;
    bar->pos_y += offset;
    if (fesetenv(&env))
      return child_stop(f, 0x162120, GH_CHILD_UNSUPPORTED);
  }
  unsigned id = GH_REEL_EMPTY;
  if (row >= 0) {
    if (!p[0x5a])
      id = gh_reel_at_001fc198(b->save, row + 5 * column);
    else if (cursor + scroll < count)
      id = r32(list + 4 * available[cursor + scroll]);
  }
  e[25]->message = e[26]->message = id == GH_REEL_EMPTY ? 0x2000 : (uint16_t)(0x2085 + id);
  return menu_single_move(s, f);
}

static void reel_back_00162720(uint8_t *p)
{
  if (p[0x64] <= 1)
    w32(p, 0x60, p[0x64] ? UINT32_MAX : 10u);
}

static gh_child_status reel_input_00162298(gh_game_children *s, const gh_save_map_bindings *b, uint32_t *f)
{
  uint8_t *p = s->bytes + 0x620;
  const uint64_t repeat = menu_repeat(b->work);
  const uint32_t press = r32((const uint8_t *)b->work + 0x1a0);
  const int up = !!(repeat & UINT64_C(0x1000001000000));
  const int down = !!(repeat & UINT64_C(0x2000002000000));
  gh_child_status status;
  /* The two directions are separate repeat checks on both panels. */
  if (up && (status = menu_sound(b, 0x15f, f)))
    return status;
  if (down && (status = menu_sound(b, 0x15f, f)))
    return status;
  if (!p[0x5a]) {
    int row = (int8_t)p[0xec] - up + down;
    if ((repeat & UINT64_C(0xc00000c000000)) && row != -1) {
      if ((status = menu_sound(b, 0x15f, f)))
        return status;
      p[0xed] ^= 1;
    }
    p[0xec] = (uint8_t)(row < -1 ? 4 : row >= 5 ? -1 : row);
    if (press & 0x10000000u) {
      if ((status = menu_sound(b, 0x15e, f)))
        return status;
      if (p[0xec] == 0xff)
        reel_back_00162720(p);
      else
        p[0x5a] = 1;
    }
    if (press & 0x20000000u) {
      if ((status = menu_sound(b, 0x161, f)))
        return status;
      reel_back_00162720(p);
    }
  } else {
    int cursor = p[0xee], scroll = p[0xef], count = p[0xf0];
    if (up && --cursor < 0) {
      cursor = 0;
      if (--scroll < 0) {
        cursor = REEL_VISIBLE - 1;
        scroll = count > REEL_VISIBLE ? count - REEL_VISIBLE : 0;
      }
    }
    if (down && ++cursor >= REEL_VISIBLE) {
      cursor = REEL_VISIBLE - 1;
      if (++scroll + cursor >= count)
        cursor = scroll = 0;
    }
    if (cursor >= REEL_VISIBLE || count > REEL_ROWS || scroll > REEL_ROWS - REEL_VISIBLE)
      return child_stop(f, 0x1625d8, GH_CHILD_BOUNDS);
    p[0xee] = cursor;
    p[0xef] = scroll;
    if (press & 0x10000000u) {
      const int selectable = s->pause_main_entries[12 + cursor]->b8b == 6;
      if ((status = menu_sound(b, selectable ? 0x15e : 0x160, f)))
        return status;
      if (selectable) {
        const uint8_t *list = gh_elf_file_span(b->boot_elf, b->boot_elf_bytes, 0x3bd938, 4 * REEL_ROWS);
        if (!list || scroll + cursor >= count || p[0xf1 + scroll + cursor] >= REEL_ROWS || p[0xec] >= 5 ||
            p[0xed] >= 2)
          return child_stop(f, 0x16265c, GH_CHILD_BOUNDS);
        gh_reel_set_001fc170(b->save, p[0xec] + 5 * p[0xed], r32(list + 4 * p[0xf1 + scroll + cursor]));
      }
    }
    if (press & 0x20000000u) {
      if ((status = menu_sound(b, 0x161, f)))
        return status;
      p[0x5a] = 0;
    }
  }
  if (press & 0x200000u) {
    if ((status = menu_sound(b, 0x161, f)))
      return status;
    w32(p, 0x60, UINT32_MAX);
  }
  return GH_CHILD_OK;
}

static void map_store_float(uint8_t *p,size_t offset,float value)
{
    memcpy(p+offset,&value,sizeof(value));
}

static void map_variant1_reveal(gh_id_entry **entries,unsigned stage)
{
    static const uint8_t markers[]={0,1,2,3,4,5,7,8,0};
    menu_entry_show(entries[stage+8],1);
    if(markers[stage])menu_entry_show(entries[markers[stage]],1);
    if(stage==5)menu_entry_show(entries[6],1);
}

/* Original static initializer 164980 and interpolator 1646C0. The table
 * stores each route knot and the matching endpoint tangent. */
static void map_variant1_position(gh_id_entry *marker,float cursor)
{
    static const float point[16][2]={
        {102,276},{165,210},{116,178},{133,105},{168,121},{187,172},{235,138},{279,160},
        {310,204},{335,185},{312,151},{325,97},{358,93},{376,128},{404,106},{454,57}
    };
    static const float tangent[16][2]={
        {11,-35},{3,-13},{-63,-43},{63,-55},{-8,32},{91,16},{35,-71},{0,44},
        {55,-15},{3,-21},{-64,-46},{11,-8},{10,35},{13,1},{44,-97},{11,-26}
    };
    unsigned index=(unsigned)cursor;
    const float t=cursor-(float)index;
    if(index==15)index=14;
    const float cube=t*t*t,square=t*t;
    const float basis[]={2*cube-3*square+1,-2*cube+3*square,cube-2*square+t,cube-square};
    float position[2];
    for(unsigned i=0;i<2;++i)
        position[i]=point[index][i]*basis[0]+point[index+1][i]*basis[1]+
            tangent[index][i]*basis[2]+tangent[index+1][i]*basis[3];
    marker->pos_x=position[0];
    marker->pos_y=position[1]-16.0f;
}

/* 1645E0's target selection uses the contiguous cleared-stage bits. */
static unsigned save_map_stage(const gh_save_map_bindings *b)
{
  /* 16460C starts the 1FBFD0 query at one. Bit zero is the
     * starting stage and never advances the results destination. */
  unsigned stage = 0;
  while (stage < 8 && menu_stage_cleared(b, stage + 1))
    ++stage;
  return stage;
}

static uint16_t save_map_next_room(unsigned stage)
{
    const gh_stage_route *route=gh_game_stage_route(stage);
    return route?route->destination:0;
}

/* 163C58 draws both halves of the highlighted route before IDBase Trans. */
gh_child_status gh_game_children_save_map_route_quads(const gh_game_children *s,
    const gh_id_state *manager,gh_cockpit_radar_quad quads[2],size_t *count,
    uint32_t *frontier)
{
    if(!s||!manager||!quads||!count)return GH_CHILD_ARGUMENT;
    *count=0;
    const uint8_t *p=s->bytes+0x730;
    if(!s->save_map_active||!s->save_map_inited||p[0x64]!=1||p[0x5b]!=1)
        return GH_CHILD_OK;
    const unsigned stage=p[0xf0];
    if(!stage)return GH_CHILD_OK;
    if(stage>7)return child_stop(frontier,0x163c58,GH_CHILD_UNSUPPORTED);
    const gh_id_entry *route=s->save_map_entries[stage+8];
    for(unsigned i=0;i<2;++i){
        const size_t offset=i?0x110:0x100;
        const float x=menu_word_float(p,offset),y=menu_word_float(p,offset+4);
        const float reveal=menu_word_float(p,offset+8);
        const float width=route->f68*reveal,height=route->f6c*reveal;
        if(reveal==0.0f)continue; /* Zero-area sprite before its reveal starts. */
        gh_id_texture texture;
        if(gh_id_texture_open(manager,7,i+4,&texture)!=GH_ID_OK||
           texture.tex0!=GH_ID_TIM2_64X64_PSMT8_TEX0)
            return child_stop(frontier,0x2acdc8,GH_CHILD_UNSUPPORTED);
        gh_cockpit_radar_quad quad={.texture=texture.source,
            .xy={i?x:x-width,y,i?x+width:x,y+height},
            .uv={i?0:1-reveal,0,i?reveal:1,reveal},.rgba=0x80808080};
        quads[(*count)++]=quad;
    }
    return GH_CHILD_OK;
}

static uint16_t map_room_message(uint16_t room)
{
  const unsigned chapter = room >> 8;
  const unsigned id = chapter ? 0x2013 + chapter * 16 + (room & 255) : 0x20a3;
  return (uint16_t)(id > 0x20a3 ? 0x20a3 : id);
}

static uint16_t pause_map_room(const gh_save_map_bindings *b)
{
  return r16((const uint8_t *)b->work + (*b->scenario_room_override ? 0x5b6 : 0x5b0));
}

/* 162B18 and 1633A0 use the same chapter coordinates as 1630E8. */
static void map_position(gh_id_entry *marker, uint16_t room)
{
  static const float positions[9][2] = {{254, 289}, {102, 266}, {167, 195}, {134, 92}, {235, 126},
                                        {320, 190}, {320, 88},  {408, 88},  {455, 47}};
  const unsigned chapter = room >> 8;
  if (chapter <= 8) {
    marker->pos_x = positions[chapter][0];
    marker->pos_y = positions[chapter][1];
  }
}

static void save_map_init_variant1(gh_game_children *s,const gh_save_map_bindings *b)
{
    static const float start[]={0,0,1,3,6,8,11.1f,14,15};
    static const float end[]={0,1,3,6,8,11.1f,14,15,15};
    uint8_t *p=s->bytes+0x730;
    unsigned stage=save_map_stage(b);
    w16(p,0x134,save_map_next_room(stage));
    if(stage>7)stage=7;
    p[0xf0]=(uint8_t)stage;
    for(unsigned i=1;i<=8;++i){
        menu_entry_show(s->save_map_entries[i+8],0);
        if(i<stage)map_variant1_reveal(s->save_map_entries,i);
    }
    map_store_float(p,0x120,start[stage]);
    map_store_float(p,0x124,end[stage]);
    map_variant1_position(s->save_map_entries[0],start[stage]);
    s->save_map_message=map_room_message(s->save_map_room);
    s->save_map_entries[25]->message=s->save_map_entries[26]->message=0x2022;
    w16(p,0x130,0);
    w32(p,0x60,3);
    s->save_map_inited=1;
}

static gh_child_status save_map_init(gh_game_children *s,const gh_save_map_bindings *b,
    int *ready,uint32_t *frontier)
{
    uint8_t *p=s->bytes+0x730;
    if(!s->save_map_job){
        const uint8_t *w=(const uint8_t*)b->work;
        w32(p,0x68,r32(w+0x5d8));
        w32(p,0x6c,r32(w+0x5e0));
        w16(p,0x134,0);
        w16(p,0x136,0);
    }
    gh_child_status status=save_map_resource(s,b,ready,frontier);
    if(status||!*ready)return status;
    const int from_load=(b->work->flags&0x40)!=0;
    if(!b->save.bytes||b->save.size<0xa8)
        return child_stop(frontier,0x1627d8,GH_CHILD_UNSUPPORTED);
    if(p[0x64]==1){
        save_map_init_variant1(s,b);
        return GH_CHILD_OK;
    }
    if(p[0x64]>3)
        return child_stop(frontier,0x1627d8,GH_CHILD_UNSUPPORTED);
    if(!p[0x64]&&!b->scenario_room_override)
        return child_stop(frontier,0x162b18,GH_CHILD_UNSUPPORTED);
    gh_id_entry **entries=s->save_map_entries;
    const uint32_t unlock=r32(b->save.bytes+0xa4);
    const int debug=(r32((const uint8_t*)b->work+0x59c)&0x80000)!=0;
    static const uint8_t marker[]={0,1,2,3,4,5,7,8,0};
    for(unsigned chapter=1;chapter<=8;++chapter){
        const int unlocked=debug||(unlock&(1u<<chapter));
        menu_entry_show(entries[chapter+8],unlocked);
        if(unlocked&&marker[chapter])menu_entry_show(entries[marker[chapter]],1);
        if(unlocked&&chapter==5)menu_entry_show(entries[6],1);
    }
    if (!p[0x64]) {
      const uint16_t room = pause_map_room(b);
      w16(p, 0x130, 0);
      s->save_map_message = map_room_message(room);
      entries[25]->message = entries[26]->message = s->save_map_message;
      map_position(entries[0], room);
      w32(p, 0x60, 3);
      s->save_map_inited = 1;
      return GH_CHILD_OK;
    }
    w16(p,0x130,(uint16_t)from_load);
    if(from_load&&gh_game_cockpit_load_map_heat_001434a8(b->cockpit,b->save,b->heat)!=GH_ID_OK)
        return child_stop(frontier,0x1434a8,GH_CHILD_UNSUPPORTED);
    map_position(entries[0],s->save_map_room);
    memcpy(p+0x128,&entries[0]->pos_x,4);
    memcpy(p+0x12c,&entries[0]->pos_y,4);
    s->save_map_message=map_room_message(s->save_map_room);
    entries[25]->message=entries[26]->message=0x2022;
    w32(p,0x60,3);
    s->save_map_inited=1;
    return GH_CHILD_OK;
}

/* The highlighted route (163598) precedes the marker travel and prompt
 * (163840). Use child +5B/+5C, which the original Trans reads directly. */
static void save_map_move_variant1(gh_game_children *s,const gh_save_map_bindings *b)
{
    uint8_t *p=s->bytes+0x730;
    gh_id_entry **entries=s->save_map_entries;
    switch(p[0x5b]){
    case 0:
        menu_entry_show(entries[24],0);
        p[0x5c]=0;
        ++p[0x5b];
        break;
    case 1:
        if(!p[0xf0]){++p[0x5b];break;}
        if(!p[0x5c]){
            const gh_id_entry *route=entries[p[0xf0]+8];
            map_store_float(p,0x100,route->pos_x+route->f68*route->scale_x);
            map_store_float(p,0x104,route->pos_y);
            map_store_float(p,0x108,0);
            map_store_float(p,0x110,route->pos_x);
            map_store_float(p,0x114,route->pos_y);
            map_store_float(p,0x118,0);
            ++p[0x5c];
            break;
        }
        if(p[0x5c]<=2){
            const size_t offset=p[0x5c]==1?0x108:0x118;
            const float value=menu_word_float(p,offset)+0.1f;
            map_store_float(p,offset,value>1?1:value);
            if(value>1)++p[0x5c];
        }else{
            map_variant1_reveal(entries,p[0xf0]);
            p[0x5c]=0;
            ++p[0x5b];
        }
        break;
    case 2: {
        uint8_t phase=p[0x5c];
        if(!phase){
            map_store_float(p,0x138,0);
            phase=++p[0x5c];
        }
        float motion=menu_word_float(p,0x138);
        if(phase==1){
            const float start=menu_word_float(p,0x120),end=menu_word_float(p,0x124);
            map_variant1_position(entries[0], start+(end-start)*motion);
            motion+=0.01f;
            if(motion>1){
                map_store_float(p,0x128,entries[0]->pos_x);
                map_store_float(p,0x12c,entries[0]->pos_y);
                ++p[0x5c];
            }
        }else if(phase==2){
            static const float y[2][4]={{21,65,109,155},{22,66,110,156}};
            const unsigned selected=r16(p+0x130);
            const unsigned row=r32((const uint8_t *)b->work+0x56c)!=0;
            menu_entry_show(entries[24],1);
            menu_entry_show(entries[17],1);
            for(unsigned i=0;i<4;++i)menu_entry_show(entries[19+i],i==selected);
            entries[18]->pos_y=y[row][selected];
            p[0x132]=(uint8_t)(selected>=2);
            entries[0]->pos_x=selected<2?menu_word_float(p,0x128):255.0f;
            entries[0]->pos_y=selected<2?menu_word_float(p,0x12c):283.0f;
            if(r32((const uint8_t *)b->work+0x1a0)&0x10000000u)++p[0x5c];
        }else if(phase==3)++p[0x5c];
        else if(phase==4){p[0x5c]=0;++p[0x5b];}
        if(p[0x5c]!=1)motion+=0.01f;
        float origin;
        memcpy(&origin,entries[23]->source+8,sizeof(origin));
        entries[23]->pos_x=origin+motion*623.0f;
        map_store_float(p,0x138,motion>2.0f?0.0f:motion);
        break;
    }
    case 3: ++p[0x5b];break;
    case 4: p[0x5b]=0;++p[0x5a];break;
    }
}

static gh_child_status save_map_update(gh_game_children *s,const gh_save_map_bindings *b,
    uint32_t *frontier)
{
    uint8_t *p=s->bytes+0x730;
    gh_id_entry **e=s->save_map_entries;
    const uint16_t selected=r16(p+0x130);
    if(!s->save_map_inited||selected>=4)return GH_CHILD_ARGUMENT;
    e[24]->seed=r32(b->save.bytes+0x20);
    menu_entry_show(e[25], 1);
    if (!p[0x64]) {
      if (!b->scenario_room_override)
        return child_stop(frontier, 0x1633a0, GH_CHILD_UNSUPPORTED);
      map_position(e[0], pause_map_room(b));
    } else if (p[0x64] == 1) {
      save_map_move_variant1(s, b);
    } else {
      if (r32((const uint8_t *)b->work + 0x594) & 0x02000000) {
        e[24]->seed = 999999;
        w32(b->save.bytes, 0x20, e[24]->seed);
      }
      menu_entry_show(e[17], 1);
      for (unsigned i = 19; i <= 22; ++i)
        menu_entry_show(e[i], i == 19u + selected);
      static const float selection_y[] = {22, 66, 110, 156};
      e[18]->pos_y = selection_y[selected];
      p[0x132] = (uint8_t)(selected >= 2);
      if (selected < 2) {
        memcpy(&e[0]->pos_x, p + 0x128, 4);
        memcpy(&e[0]->pos_y, p + 0x12c, 4);
      } else {
        e[0]->pos_x = 255;
        e[0]->pos_y = 283;
      }
      if (b->work->flags & 0x40)
        menu_entry_show(e[27], 0);
    }
    gh_id_frontier id_frontier={0};
    if(gh_id_jobs_move_reference_rotation(save_map_base(s),NULL,NULL,&id_frontier)!=GH_ID_OK)
        return child_stop(frontier,id_frontier.address?id_frontier.address:0x2aaa40,GH_CHILD_UNSUPPORTED);
    return GH_CHILD_OK;
}


static gh_child_status save_map_input(gh_game_children *s,const gh_save_map_bindings *b,uint32_t *frontier)
{
    uint8_t *p=s->bytes+0x730;
    if(p[0x64]==1 && (p[0x5b]!=2 || p[0x5c]!=2))return GH_CHILD_OK;
    const uint8_t *w=(const uint8_t*)b->work;
    const uint64_t repeat = menu_repeat(b->work);
    gh_child_status status;
    if (!p[0x64]) {
      const uint32_t press = r32(w + 0x1a0);
      if (press & 0x20000000u)
        w32(p, 0x60, 10);
      if (press & 0x00200000u) {
        if ((status = menu_sound(b, 0x161, frontier)))
          return status;
        w32(p, 0x60, UINT32_MAX);
      }
      return GH_CHILD_OK;
    }
    int selection=r16(p+0x130);
    if(repeat&UINT64_C(0x1000001000000)){
        if((status=menu_sound(b,0x15f,frontier)))return status;
        --selection;
    }
    if(repeat&UINT64_C(0x2000002000000)){
        if((status=menu_sound(b,0x15f,frontier)))return status;
        ++selection;
    }
    const int first_selection=(b->work->flags&0x40)?1:0;
    if(selection<first_selection)selection=3;
    else if(selection>3)selection=first_selection;
    w16(p,0x130,(uint16_t)selection);
    if(!(r32(w+0x1a0)&0x10000000u))return GH_CHILD_OK;
    if((status=menu_sound(b,0x15e,frontier)))return status;
    w32(p,0x60,selection==0?0xc:UINT32_MAX);
    if(selection==0)w16(p,0x134,0xffff);
    else if(selection==1){
      /* The short R021 results menu calls 1645E0 too (1645A4).
         * Ordinary room doors retain their backed-up destination. */
      if (p[0x64] != 1 && b->work->room != 0x21)
        w16(p, 0x134, s->save_map_target);
      else {
        const unsigned stage = save_map_stage(b);
        if (stage)
          w16(p, 0x134, save_map_next_room(stage));
      }
    }
    else{
        w16(p,0x134,0);
        w16(p,0x136,(uint16_t)(selection==2));
    }
    return GH_CHILD_OK;
}

static gh_child_status save_map_release(gh_game_children *s,const gh_save_map_bindings *b,
    uint32_t *frontier)
{
    uint8_t *w=(uint8_t*)b->work,*p=s->bytes+0x730;
    w32(w,0x5d8,r32(p+0x68));
    w32(w,0x5e0,r32(p+0x6c));
    int original,reclaimed;
    gh_id_base *base=save_map_base(s);
    if(base->entries&&gh_id_base_release_002aa078(b->id_runtime,base,&original,&reclaimed)!=GH_ID_OK)
        return child_stop(frontier,0x2aa078,GH_CHILD_UNSUPPORTED);
    if(s->save_map_bound){
        memset(&b->manager->pair[7],0,sizeof(b->manager->pair[7]));
        s->save_map_bound=0;
    }
    menu_restore_text(s);
    if(s->save_map_asset.pointer&&gh_heap_release(b->subscreen_heap,s->save_map_asset)!=GH_MEM_OK)
        return child_stop(frontier,0x2a94f0,GH_CHILD_MEMORY);
    memset(&s->save_map_asset,0,sizeof(s->save_map_asset));
    memset(s->save_map_entries,0,sizeof(s->save_map_entries));
    s->save_map_job=0;
    s->save_map_inited=0;
    s->initialized_child=NULL;
    w32(p,0x60,UINT32_MAX);
    p[0x64]=0;
    return GH_CHILD_OK;
}


gh_child_status gh_game_children_save_map_move_001601d8(gh_game_children *s,
    const gh_save_map_bindings *b,uint32_t *frontier)
{
    if(frontier)*frontier=0;
    if(!s||!b||!b->work||!b->fade||!b->cursor||s->count!=9)return GH_CHILD_ARGUMENT;
    if(!r16(s->bytes+0x50)||b->work->system_flags&0x80000000u)return GH_CHILD_OK;
    if(!s->save_map_active||(s->bytes[0xedc]&0x7f)!=0x11)
        return child_stop(frontier,0x1601d8,GH_CHILD_UNSUPPORTED);
    return gh_game_children_bound_move_001601d8(s, b, NULL, NULL, frontier);
}

gh_child_status gh_game_children_save_map_quit_0015ff10(gh_game_children *s,
    const gh_save_map_bindings *b,uint32_t *frontier)
{
    if(frontier)*frontier=0;
    if(!s||!b||!b->work||s->count!=9)return GH_CHILD_ARGUMENT;
    if(!s->save_map_active&&!s->save_map_job)return GH_CHILD_OK;
    uint8_t *w=(uint8_t*)b->work,*p=s->bytes;
    const uint32_t mask=r32(w+0x5e0)&0x40000;
    if(s->save_map_job){
        if(!b->dvd||!b->id_runtime||!b->manager||!b->subscreen_heap||!b->packed)
            return GH_CHILD_ARGUMENT;
        if(gh_dvd_check(b->dvd,s->save_map_job)&&!gh_dvd_cancel(b->dvd,s->save_map_job))
            return child_stop(frontier,0x201160,GH_CHILD_UNSUPPORTED);
        gh_child_status status=save_map_release(s,b,frontier);
        if(status)return status;
    }
    w32(w,0x5d8,r32(p+0xee0));
    w32(w,0x5e0,(r32(p+0xee4)&~0x40000u)|mask);
    w32(w,0x5e4,r32(w+0x5e4)&~0x08000000u);
    w32(p,0x48,UINT32_MAX);
    p[0xed4]=0;
    w16(p,0x50,0);
    s->save_map_active=0;
    return gh_game_children_room_reset_0015fee0(s);
}

gh_child_status gh_game_children_save_map_room(const gh_game_children *s,uint16_t *room)
{
    if(!s||!room||!s->save_map_active)return GH_CHILD_ARGUMENT;
    *room=s->save_map_room;
    return GH_CHILD_OK;
}

gh_child_status gh_game_children_save_map_view(const gh_game_children *s,gh_save_map_view *out)
{
    if(!s||!out||s->count!=9)return GH_CHILD_ARGUMENT;
    const uint8_t *child=s->bytes+0x730;
    const uint16_t state=r16(s->bytes+0x50);
    *out=(gh_save_map_view){.base=s->pairs[3].native_base,.chapter_message=s->save_map_message,
        .selected=r16(child+0x130),.target=r16(child+0x134),.exit_kind=r16(child+0x136),
        .variant=child[0x64],.active=s->save_map_active,.resource_pending_or_owned=s->save_map_job!=0,
        .visible=(uint8_t)(s->save_map_inited&&(state==4||state==5||state==6||state==8||state==10))};
    return GH_CHILD_OK;
}
