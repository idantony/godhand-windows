#include "sound_scene.h"
#include <stdio.h>
#include <string.h>
static uint32_t word(const uint8_t *bytes)
{
 uint32_t value;
 memcpy(&value,bytes,sizeof(value));
 return value;
}

static gh_sound_scene_status read_ts(const gh_bundle_entry *entry,gh_sound_ts_row rows[GH_SOUND_TS_ROWS],uint8_t *count)
{
 *count=0;
 if(!entry->bytes)return GH_SOUND_SCENE_OK;
 const uint8_t *data=entry->bytes;
 if(entry->size<16||word(data)!=0x5354)return GH_SOUND_SCENE_ASSET;
 const uint32_t version=word(data+4),declared=word(data+12);
 if(!version)return GH_SOUND_SCENE_OK;
 if(version!=0x3f8ccccdu||declared>GH_SOUND_TS_ROWS)return GH_SOUND_SCENE_UNSUPPORTED;
 size_t offset=word(data+8);
 for(uint32_t i=0;i<declared;++i){
  if(offset<16||offset%4||offset>entry->size||entry->size-offset<0x30||offset>UINT32_MAX)
   return GH_SOUND_SCENE_ASSET;
  const uint8_t *record=data+offset;
  const size_t stride=0x30+0x10*(size_t)record[0xe];
  if(stride>entry->size-offset||(word(record)!=0)!=(i+1<declared))return GH_SOUND_SCENE_ASSET;
  rows[i]=(gh_sound_ts_row){.offset=(uint32_t)offset,.volume10=(uint16_t)(record[0x10]|record[0x11]<<8),
      .flags0c=record[0xc]};
  offset+=stride;
 }
 *count=(uint8_t)declared;
 return GH_SOUND_SCENE_OK;
}

static gh_sound_scene_status fail(gh_sound_scene*s,uint32_t f,int d,gh_sound_scene_status e){s->frontier=f;s->detail=d;return e;}
gh_sound_scene_status gh_sound_scene_from_startup(gh_sound_scene*s,gh_sound_control*c,gh_audio_registry*r){
 if(!s||!c||!r||!c->initialized)return GH_SOUND_SCENE_ARGUMENT;
 if(s->startup_bound)return GH_SOUND_SCENE_BUSY;
 if(!gh_audio_startup_ready(r,0,0,0))return GH_SOUND_SCENE_ASSET;
 /* Actual5FEE60/74/88 ratios and5FEE9C/A0,5FEF18/1C/20 remainBSS0
  * through2C9F58. Its2CA220 call has NOcSndargument: it configuresADX,
  * not these arrays. Later2CABE8 writes1/defaultstep/current=-1/-2/-1.
  * Bindthis singleowner early so original2CAF28 can pumpthose realzeros. */
 *s=(gh_sound_scene){0};c->ts_head2c=NULL;s->control=c;s->registry=r;s->startup_bound=1;
 return GH_SOUND_SCENE_OK;
}
gh_sound_scene_status gh_sound_scene_release_loading(gh_sound_scene*s,gh_dvd_jobs*d,gh_heap*h){
 if(!s||!d||!h)return GH_SOUND_SCENE_ARGUMENT;
 if(s->job&&gh_dvd_check(d,s->job))return GH_SOUND_SCENE_BUSY;
 if(s->loading.pointer&&gh_heap_release(h,s->loading)!=GH_MEM_OK)return GH_SOUND_SCENE_ASSET;
 s->loading=(gh_r207_allocation){0};s->job=0;s->file_bytes=0;return GH_SOUND_SCENE_OK;
}
gh_sound_scene_status gh_sound_scene_initialize_002cabe8(gh_sound_scene*s,
 const gh_bundle*b,gh_boot_work*w,gh_dvd_jobs*d,gh_heap*h,gh_task_threads*t){
 gh_bundle_entry e;gh_bundle_error be;gh_disc_entry de;size_t index;char path[32];
 gh_sound_span programs,sys,samples,afd;gh_dvd_error dr;gh_audio_status ar;
 gh_bundle_entry ts={0};gh_sound_ts_row ts_rows[GH_SOUND_TS_ROWS];uint8_t ts_count;
 if(!s||!s->startup_bound||!b||!w||!d||!d->disc||!h||!t)return GH_SOUND_SCENE_ARGUMENT;
 if(s->ready||s->loading.pointer)return GH_SOUND_SCENE_BUSY;s->frontier=0;s->detail=0;
 /* Original stores BMH before SEH. Keep each verified present view even if the
  * next consumer is not recovered. Never treat malformed lookup as absent. */
 be=gh_bundle_find(b,"BMH",0,&e);if(be==GH_BUNDLE_OK)s->bmh=e;else if(be!=GH_BUNDLE_NOT_FOUND)return fail(s,0x31ccf0,be,GH_SOUND_SCENE_ASSET);
 be=gh_bundle_find(b,"SEH",0,&e);if(be==GH_BUNDLE_OK)s->seh=e;else if(be!=GH_BUNDLE_NOT_FOUND)return fail(s,0x31ccf0,be,GH_SOUND_SCENE_ASSET);
 if(s->bmh.bytes)return fail(s,0x2d2cf0,0,GH_SOUND_SCENE_UNSUPPORTED);
 /* 2CAC50..2CAC88 keeps only SEH version 1.1. Missing or mismatched
  * headers use the default budget and the two group-zero rows. */
 uint32_t group=0;
 s->sample_budget=0xc8000;
 if(s->seh.bytes){
  if(s->seh.size<8)return fail(s,0x2cac58,0,GH_SOUND_SCENE_ASSET);
  if(word(s->seh.bytes+4)!=0x3f8ccccdu)s->seh=(gh_bundle_entry){0};
  else{
   if(s->seh.size<0x14)return fail(s,0x2cac7c,0,GH_SOUND_SCENE_ASSET);
   group=word(s->seh.bytes+0x10);
   s->sample_budget=word(s->seh.bytes+0xc);
  }
 }
 gh_voice_status config=gh_audio_effect_select_002ca390(&s->control->effects,group);
 if(config)return fail(s,0x2ca390,config,GH_SOUND_SCENE_UNSUPPORTED);
 be=gh_bundle_find(b,"TS",0,&ts);
 if(be!=GH_BUNDLE_OK&&be!=GH_BUNDLE_NOT_FOUND)return fail(s,0x31ccf0,be,GH_SOUND_SCENE_ASSET);
 if(be==GH_BUNDLE_NOT_FOUND)ts=(gh_bundle_entry){0};
 const gh_sound_scene_status ts_status=read_ts(&ts,ts_rows,&ts_count);
 if(ts_status)return fail(s,0x2cb080,0,ts_status);
 /* An already occupied bank requires its original
  * release/update path; preserve registry generation rather than guessing. */
 ar=gh_audio_bank_views(s->registry,2,&programs,&sys,&samples,&afd);
 if(ar!=GH_AUDIO_NOT_FOUND)return fail(s,0x2cf600,ar,GH_SOUND_SCENE_UNSUPPORTED);
 /* The DVD read can suspend. Keep the identity used to build the path. */
 const uint16_t room_at_read = (uint16_t)w->room;
 (void)snprintf(path,sizeof(path),"se/r%03x.ses",(unsigned)room_at_read&0xfffu);
 const int room_file = gh_disc_find(d->disc,path,&index)==GH_DISC_OK;
 if(!room_file){
  memcpy(path,"se/r100.ses",11);
  if(gh_disc_find(d->disc,path,&index)!=GH_DISC_OK)return fail(s,0x2cb6a0,GH_AUDIO_NOT_FOUND,GH_SOUND_SCENE_ASSET);
 }
 if(gh_disc_entry_at(d->disc,index,&de)!=GH_DISC_OK||de.size>SIZE_MAX)return fail(s,0x2cf600,0,GH_SOUND_SCENE_ASSET);
 s->file_bytes=(size_t)de.size;
 s->job=gh_dvd_read_alloc(d,path,&s->loading,h,0,0,0,0);
 if(!s->job)return fail(s,0x200cb0,d->last_error,GH_SOUND_SCENE_ASSET);
 dr=gh_dvd_check_wait_frame(d,s->job,t);if(dr)return fail(s,0x2cb778,dr,GH_SOUND_SCENE_ASSET);
 {gh_sound_bank bank;
  if(gh_sound_bank_open(s->loading.pointer,s->file_bytes,&bank)!=GH_SOUND_OK)return fail(s,0x2cf600,0,GH_SOUND_SCENE_ASSET);
  /* External index is loaded and validated below through the same registry. */
  if(bank.sections[3].size>s->sample_budget)return fail(s,0x2cd7c8,0,GH_SOUND_SCENE_ASSET);
 }
 /* A missing file uses the original R100 fallback. It is not the
  * requested room's authored sample directory. */
 ar = room_file ? gh_audio_commit_room_se(s->registry, room_at_read, s->loading.pointer, s->file_bytes,
                                          d->disc, &s->bank2)
                : gh_audio_commit_se_with_external_index(s->registry, 2, s->loading.pointer, s->file_bytes,
                                                         d->disc, &s->bank2);
 if(ar)return fail(s,0x2cfbc0,ar,GH_SOUND_SCENE_ASSET);
 if(!gh_audio_token_complete(s->registry,s->bank2))return fail(s,0x2cb778,0,GH_SOUND_SCENE_ASSET);
 /* Native SPU-allocation replacement now owns a fresh room bank; keep the
  * SAME heap companion/registry identity and generation, not a cold reset. */
 s->control->room_heaps[1].closed=0;
 /* 2CB080 adds rows at the head, so traversal starts from the last.
  * The first source word is a nonzero continuation, never a host pointer. */
 s->ts=ts;s->ts_count=ts_count;s->ts_update_remaining=0;
 memcpy(s->ts_rows,ts_rows,(size_t)ts_count*sizeof(*ts_rows));
 s->control->ts_head2c=ts_count?&s->ts_rows[ts_count-1]:NULL;
 {uint32_t v;memcpy(&v,(uint8_t*)w+0x5e4,4);v&=~0x800u;memcpy((uint8_t*)w+0x5e4,&v,4);}
 s->fade_ratio_bits=0x3f800000;s->default_ratio_bits=0x3c9374bc;
 for(unsigned i=0;i<5;i++){s->ratios60[i]=s->fade_ratio_bits;s->ratios74[i]=s->fade_ratio_bits;s->ratios88[i]=s->default_ratio_bits;}
 s->current_weight120=-1;s->current_request11c=-2;s->current_bank118=-1;s->ready=1;
 return gh_sound_scene_release_loading(s,d,h);
}
