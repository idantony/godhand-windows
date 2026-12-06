/* Original R101 MD4 and MD1 factory/lenders in the existing canonical EMS.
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
static void registered_long_pair_fixture(gh_disc *disc,gh_enemy_ems **owner,
 gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes,unsigned stamp,const gh_enemy_retire_bindings *retire)
{
 unsigned physical=0;const uint8_t count=room->active[8];
 while(physical<count&&room->active[12+physical*24+0x13]!=stamp)physical++;
 C(physical<count);uint8_t *row=room->active+12+physical*24;
 C(row[0x10]==(stamp?4:1)&&row[0x11]==(stamp?2:3)&&row[0x12]==2);const uint8_t enabled=row[11];row[11]&=0x7f;
 uint32_t pc=0;gh_enemy_ems_set_call set={0};gh_game_title_player *attacker=NULL;
 C(!gh_enemy_ems_set_002952d0(*owner,&set,(int)stamp,&attacker,&pc)&&attacker);
 row[11]=enabled;
 uint32_t handle=0;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(init,(uint8_t)stamp,&attacker)&&attacker&&
   !gh_enemy_ems_handle_for_actor(*owner,attacker,&handle)&&handle&&
   !gh_enemy_ems_live_at(*owner,handle,&live)&&live.enemy202&&live.model&&
   live.enemy202->entry.initialize.model.occurrence==(stamp?4u:1u)&&gh_enemy_entry_model_is_default_counter(live.model)&&
   gh_enemy_ems_default_long_grab_model(*owner,&attacker->view)==live.model);
 gh_enemy_entry *entry=&live.enemy202->entry;const gh_object_view resource=entry->resource;
 const gh_enemy_request original_request=entry->request;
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
 for(unsigned bad=0;bad<(stamp?14u:16u);++bad){
  memcpy(attacker->view.bytes,saved_actor,attacker->view.size);
  entry->request=original_request;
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
  if(bad>=14){
   /* A self-consistent native MD1 with the old R100 stamp19 metadata must
    * not evade a failed resource proof through that legacy raw branch.
    * This is an explicit adversarial metadata fixture, not a new factory. */
   work->room=0x100;entry->request.entry_number=19;entry->request.appearance=5;
   entry->request.flags=0x04000000u;put(attacker->view.bytes+0x640,19);
   attacker->view.bytes[0x1650]=5;
   if(bad==14)live.model->script.bytes++;
   else entry->resource.file_extent=0;
   b.grab_resource=entry->resource;
   C(gh_enemy_entry_model_is_registered(live.model)&&
     !gh_enemy_ems_default_long_grab_model(*owner,&attacker->view));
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
 entry->request=original_request;entry->published=1;entry->resource=resource;live.model->script=script;live.model->native_identity=live.model;
 memcpy(attacker->view.bytes,saved_actor,attacker->view.size);free(saved_actor);
 work->room=original_room;
 registered_long_death_fixture(*owner,room,init,work,&live,&player,&model,elf,elf_bytes,retire,stamp);
 model.motion_owner=NULL;C(!gh_actor_model_release(&model));free(pl);free(p);
 printf("PASS original R101 factory stamp%u MD%u type3 paired808/80C C1 across rooms, two positives and%u negatives including stale identities/borrowed resources/forced-legacy metadata; no HP/MT change; existing retired-clip lifetime remains independent\n",stamp,stamp?4u:1u,stamp?12u:14u);
}
