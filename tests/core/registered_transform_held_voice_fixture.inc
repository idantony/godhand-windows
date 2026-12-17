/* Original EM20 1DA0/1DA4 lent to PL00 by 11CEE8. */
typedef struct {gh_actor_attached_sound *source;gh_enemy_entry *entry;unsigned calls;uint32_t handle;} held_voice_probe;
static gh_actor_motion_status held_voice_sound(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 held_voice_probe *f=opaque;gh_actor_motion *motion=(gh_actor_motion*)r->sequence_owner;
 gh_sequence_sound_proof proof;C(gh_actor_motion_sequence_sound_proof(r,&proof));
 C(!proof.source_bank&&!proof.variations&&!proof.source_flags&&
   proof.source_program==(f->calls?0x11c:0xd1));
 const gh_actor_motion saved=*motion;const gh_object_view resource=f->entry->resource;
 const unsigned before=submissions;const gh_game_mt random=*f->source->b.random;
 const uint32_t owner_state=word(f->entry->object.view.bytes+0x2f4);
 for(unsigned bad=0;bad<14;bad++){
  *motion=saved;f->entry->resource=resource;memcpy(f->entry->object.view.bytes+0x2f4,&owner_state,4);
  gh_motion_sound_request copy=*r;
  if(bad==1)motion->motion.offset+=4;if(bad==2)motion->sequence_offset+=4;
  if(bad==3)motion->start_frame_bits=0x3f800000;if(bad==4)motion->blend_frames=1;
  if(bad==5)motion->flags=2;if(bad==6)motion->b.borrowed_resource_handle++;
  if(bad==7)motion->b.borrowed_resource_owner=NULL;
  if(bad==8)f->entry->resource.source.generation++;
  if(bad==9)motion->b.resource_bytes--;
  if(bad==10)f->entry->object.view.bytes[0x2f5]=0x69;
  if(bad==11)f->entry->object.view.bytes[0x2f6]=2;
  if(bad==12)f->entry->object.view.bytes[0x2f7]=1;
  if(bad==13)motion->b.borrowed_resource_pools=NULL;
  uint32_t h=0,p=0;C(gh_actor_attached_sound_motion(f->source,bad?r:&copy,&h,&p)&&!h&&p==0x2cbf78);
  C(submissions==before&&!memcmp(&random,f->source->b.random,sizeof(random)));
 }
 *motion=saved;f->entry->resource=resource;memcpy(f->entry->object.view.bytes+0x2f4,&owner_state,4);
 gh_actor_motion_status status=gh_actor_attached_sound_motion(f->source,r,handle,pc);
 if(!status){f->handle=*handle;f->calls++;}return status;
}
static void verify_transform_held_voice(gh_enemy_entry *e,gh_disc *disc,
 gh_actor_attached_sound *source,const gh_actor_attached_sound_bindings *binding,gh_game_scene_tables *geometry,
 gh_se_voice_engine *voices)
{
 const uint32_t gain=binding->scene->ratios60[1];binding->scene->ratios60[1]=0x3f800000u;
 const int16_t room=e->b.work->room;gh_actor_model *owner=&e->initialize.model.model;
 const uint32_t state=word(owner->root.bytes+0x2f4),flags=word(owner->root.bytes+0x1644);
 memcpy(owner->root.bytes+0x2f4,&(uint32_t){0x00015000},4);memcpy(owner->root.bytes+0x1644,&e->request.flags,4);
 size_t size;uint8_t *data=read_file(disc,"pl/pl00.dat",&size);gh_bundle bundle;gh_bundle_entry md,tm3;
 C(!gh_bundle_open(data,size,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&tm3));
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;gh_actor_model model={0};int original;
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010d01},4);store(raw+0x5a8,1);
 C(!gh_actor_model_bind_packet_inputs(&model,e->b.packet_heap,e->b.fog_rgb)&&
  !gh_actor_model_initialize_00149738(&model,&player,e->b.work,e->b.pools,&md,&tm3,0,1,GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 C(word(e->resource.bytes+0x1da0)==0x129dc0&&word(e->resource.bytes+0x1da4)==0x12c6c0);
 const int street=e->request.dependency_kind==0x221;
 const unsigned rooms=street?1:3;
 unsigned played=0;
 for(unsigned where=0;where<rooms;where++){
  e->b.work->room=street?0x101:where==0?0x100:where==1?0x102:0x104;
  C(gh_enemy_entry_devil_hold_source(e));
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,geometry));
  held_voice_probe probe={.source=source,.entry=e};
  gh_actor_motion motion={.b={.model=&model,.work=e->b.work,.resource=e->resource.bytes,.resource_bytes=e->resource.size,
    .borrowed_resource_owner=owner,.borrowed_resource_entry=e,.borrowed_resource_pools=e->b.pools,
    .borrowed_resource_handle=e->handle,.sound=held_voice_sound,.sound_context=&probe},
    .bound=1,.complete=1,.sequence_valid=1,.sequence_offset=word(e->resource.bytes+0x1da4)};
  C(!gh_motion_open_mtb3(e->resource.bytes,e->resource.size,word(e->resource.bytes+0x1da0),&motion.motion));model.motion_owner=&motion;
  const gh_game_mt random=*binding->random;
  for(unsigned cue=0;cue<2;cue++){
   store(raw+0x430,cue?38:3);store(raw+0x41c,-1);store(raw+0x444,1);store(raw+0x440,1);store(raw+0x3a8,1);
   const unsigned before=submissions;uint32_t pc=0;
   C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&probe.calls==cue+1&&probe.handle);
   gh_voice_status update=gh_se_voice_update(voices);if(update)fprintf(stderr,"HELD update%u pc%08X cue%u room%X calls%u\n",update,gh_se_voice_frontier(voices),cue,(unsigned)e->b.work->room,probe.calls);C(!update);gh_se_voice_info info;C(!gh_se_voice_query(voices,probe.handle,&info)&&info.native_voice&&!info.pending&&
     info.bank==(cue?0:3)&&info.program==(cue?0x11c:9)&&submissions==before+1);
   ++played;
   const unsigned calls=probe.calls;C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&probe.calls==calls);
  }
  C(!memcmp(&random,binding->random,sizeof(random))&&!gh_actor_attached_sound_abort(source)&&!model.sound_borrowers);
 }
 model.motion_owner=NULL;C(!gh_actor_model_release(&model));free(data);e->b.work->room=room;binding->scene->ratios60[1]=gain;
 memcpy(owner->root.bytes+0x2f4,&state,4);memcpy(owner->root.bytes+0x1644,&flags,4);
 C(played==2*rooms);
 printf("PASS own%X borrowed 1DA0 PL00 D01 CORE D1/11C through PCM, rooms tested %u, %u submissions, provenance refusals and full MT\n",e->request.dependency_kind,rooms,played);
}
