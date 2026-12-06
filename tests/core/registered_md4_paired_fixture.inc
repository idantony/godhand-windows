/* Additional original R101 MD4 factory/lender in the existing canonical EMS.
 * A suspended original player Begin observes identity/parameters only; the
 * full paired pose/SEQ is exercised by the unchanged-pad CPU replay. */
typedef struct {const gh_object_view *resource;const gh_game_title_player *player;unsigned calls;} md4_pair_probe;
static gh_player_init_status md4_pair_begin(void *opaque,const gh_player_motion_request *r,uint32_t *pc)
{
 md4_pair_probe *p=opaque;++p->calls;
 C(r->player==p->player&&r->resource==p->resource->bytes&&r->resource_bytes==p->resource->size&&
   r->motion_offset==word(r->resource+0x808)&&r->sequence_candidate_offset==word(r->resource+0x80c)&&
   !r->start_frame_bits&&!r->blend_frames&&!r->flags&&r->release_previous_sequence==1);
 *pc=0x2a8578;return GH_PLAYER_INIT_UNSUPPORTED;
}
static void registered_md4_pair_fixture(gh_disc *disc,gh_enemy_ems **owner,
 gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes)
{
 unsigned physical=0;const uint8_t count=room->active[8];
 while(physical<count&&room->active[12+physical*24+0x13]!=5)physical++;
 C(physical<count);uint8_t *row=room->active+12+physical*24;
 C(row[0x10]==4&&row[0x11]==2&&row[0x12]==2);const uint8_t enabled=row[11];row[11]&=0x7f;
 uint32_t pc=0;gh_enemy_ems_set_call set={0};gh_game_title_player *attacker=NULL;
 C(!gh_enemy_ems_set_002952d0(*owner,&set,5,&attacker,&pc)&&attacker);
 row[11]=enabled;
 uint32_t handle=0;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(init,5,&attacker)&&attacker&&
   !gh_enemy_ems_handle_for_actor(*owner,attacker,&handle)&&handle&&
   !gh_enemy_ems_live_at(*owner,handle,&live)&&live.enemy202&&live.model&&
   live.enemy202->entry.initialize.model.occurrence==4&&gh_enemy_entry_model_is_default_counter(live.model));
 gh_enemy_entry *entry=&live.enemy202->entry;const gh_object_view resource=entry->resource;
 const gh_model_view script=live.model->script;
 uint8_t *saved_actor=malloc(attacker->view.size);C(saved_actor);memcpy(saved_actor,attacker->view.bytes,attacker->view.size);
 const uint32_t hp=word(attacker->view.bytes+0x548);const gh_game_mt random=init->random;
 const int16_t original_room=work->room;
 uint8_t *p=calloc(1,GH_TITLE_PLAYER_BYTES);C(p);
 gh_game_title_player player={0};C(!gh_title_player_construct_00107e40(p,GH_TITLE_PLAYER_BYTES,&player.view));
 put(p+0x2fc,0x01000000);put(p+0x54a,11);put(p+0x2f4,0x0b01);
 gh_actor_model model={0};size_t pn;uint8_t *pl=load(disc,"pl/pl00.dat",&pn);
 gh_bundle bundle;gh_bundle_entry md,tm;C(!gh_bundle_open(pl,pn,&bundle)&&
   !gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&tm));
 int original;C(gh_actor_model_initialize_00149738(&model,&player.view,work,entry->b.pools,&md,&tm,0,0,
   GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
 for(unsigned bad=0;bad<14;++bad){
  memcpy(attacker->view.bytes,saved_actor,attacker->view.size);
  entry->published=1;entry->resource=resource;live.model->script=script;live.model->native_identity=live.model;
  work->room=bad==1?0x105:0x101;put(p+0x2f4,0x0b01);
  md4_pair_probe probe={.resource=&resource,.player=&player};
  gh_player_frame_bindings b={.player=&player,.work=work,.init=init,.enemies=*owner,
   .model=&model,.auxiliary_bindings_known=1,.grab_attacker=&attacker->view,.grab_attacker_handle=handle,.grab_resource=resource,
   .initialize_motion=md4_pair_begin,.motion_context=&probe,.elf=elf,.elf_bytes=elf_bytes};
  if(bad==2)b.grab_attacker_handle=handle+1;
  if(bad==3)entry->published=0;
  if(bad==4)live.model->script.bytes++;
  if(bad==5)b.grab_resource.bytes++;
  if(bad==6)b.grab_resource.file_extent--;
  if(bad==7)b.grab_resource.size++;
  if(bad==8)live.model->native_identity=NULL;
  if(bad==9)entry->resource.file_extent_known=0;
  if(bad==10)b.grab_attacker_handle=handle^0x01000000u;
  gh_title_player_view copy=attacker->view;if(bad==11)b.grab_attacker=&copy;
  if(bad==12){
   /* These raw bytes match the old R100 wave fallback, but contradict the
    * retained native owner. The known-invalid path must remain rejected. */
   work->room=0x100;attacker->view.bytes[0x640]=29;attacker->view.bytes[0x641]=0;
   attacker->view.bytes[0x1650]=0;put(attacker->view.bytes+0x16c4,2);
  }
  if(bad==13){
   work->room=0x100;put(attacker->view.bytes+0x564,0x203);
   attacker->view.bytes[0x640]=19;attacker->view.bytes[0x641]=0;
   attacker->view.bytes[0x1650]=0;put(attacker->view.bytes+0x16c4,0);
  }
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x11c608,.hurt_phase=2};
  gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&b);
  if(bad<2){
   if(frame.frontier!=0x2a8578)fprintf(stderr,"MD4 pair positive%u status%u pc%08X\n",bad,status,frame.frontier);
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2a8578&&probe.calls==1);
   C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&probe.calls==2);
  }else C(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x11c608&&!probe.calls);
  C(word(attacker->view.bytes+0x548)==hp&&word(p+0x54a)==11&&!memcmp(&random,&init->random,sizeof(random)));
 }
 entry->published=1;entry->resource=resource;live.model->script=script;live.model->native_identity=live.model;
 memcpy(attacker->view.bytes,saved_actor,attacker->view.size);free(saved_actor);
 work->room=original_room;model.motion_owner=NULL;C(!gh_actor_model_release(&model));free(pl);free(p);
 puts("PASS original R101 factory MD4 type3 paired808/80C C1 across rooms, paused Begin, twelve stale-handle/epoch/model/resource/copied-view and both forced-legacy-fallback guards; no HP/MT change; existing retired-clip lifetime remains independent");
}
