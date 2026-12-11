/* A separate caller component on the real extra EMS transform actor. Give
 * geometry and Take publication use production collision/HitArea services;
 * the reused sound callback tests consumer availability, not PCM playback. */
static int check_registered_transform_player_take(gh_enemy_ems *owner,const gh_enemy_ems_live *live,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 gh_enemy_entry *entry=live->devil_entry;gh_game_init_state *init=b->entry.init;
 CHECK(entry&&live->devil&&!live->enemy202&&live->physical_row==64&&live->devil_hitareas&&
  live->actor==&entry->object&&gh_enemy_entry_has_registered_transform_resource(entry)&&
  gh_enemy_ems_transform_take_model(owner,&entry->object.view)==live->model);
 gh_title_player_view copied=entry->object.view;
 CHECK(!gh_enemy_ems_transform_take_model(owner,&copied)&&!gh_enemy_ems_transform_take_model(NULL,&entry->object.view));
 uint8_t *a=entry->object.view.bytes;uint8_t saved_actor[GH_EM202_BYTES];memcpy(saved_actor,a,sizeof(saved_actor));
 const gh_game_mt random=init->random;const int16_t room=b->entry.work->room;
 const uint32_t saved_ac=word((uint8_t*)b->entry.work+0xac),saved_b0=word((uint8_t*)b->entry.work+0xb0),
  saved_clock=word((uint8_t*)b->entry.work+0x210),saved_pause=word(init->object_pool+0xacd0);
 uint8_t saved_heat[sizeof(init->heat)],saved_save[GH_CORE_SAVE_BYTES];
 memcpy(saved_heat,init->heat,sizeof(saved_heat));memcpy(saved_save,b->entry.save.bytes,sizeof(saved_save));
 const int continues=init->continue_count;
 uint32_t cooldown[64]={0};
 struct {gh_collision_pair_shape shape;uint32_t flags;float offset[3];} shapes[260];unsigned shape_count=0;
 uint8_t give_before[4][0x70];
 for(unsigned i=0;i<4;++i){
  CHECK(live->devil_hitareas->created[i+1]&&live->devil_hitareas->units[i+1].size<=0x70);
  memcpy(give_before[i],live->devil_hitareas->units[i+1].bytes,live->devil_hitareas->units[i+1].size);
 }
 /* Preserve every preexisting Give activation. Only this source participates
  * in the controlled contact; no old room test inherits changed Give flags. */
 for(unsigned slot=0;slot<64;++slot){
  gh_game_title_player *actor=init->enemy_actors[slot];uint32_t handle;gh_enemy_ems_live other;
  if(!actor)continue;cooldown[slot]=word(actor->view.bytes+0x54c);
  if(gh_enemy_ems_handle_for_actor(owner,actor,&handle)||gh_enemy_ems_live_at(owner,handle,&other))continue;
  gh_enemy_hitareas *hits=other.devil?other.devil_hitareas:other.enemy202?&other.enemy202->hitareas:NULL;
  if(!hits)continue;
  for(unsigned unit=1;unit<5;++unit)if(hits->created[unit]){
   const uint8_t *node;gh_collision_pair_shape shape;
   CHECK(!gh_hitarea_node_at(&hits->units[unit],0,&node,&shape)&&shape_count<260);
   shapes[shape_count].shape=shape;shapes[shape_count].flags=word(shape.record);
   memcpy(shapes[shape_count].offset,shape.record+0x130,12);++shape_count;
   CHECK(!gh_hitarea_object_set_active_001fd668(&hits->units[unit],0,&handle));
  }
 }
 const uint8_t *node;gh_collision_pair_shape box;
 CHECK(!gh_hitarea_node_at(&live->devil_hitareas->units[4],0,&node,&box));
 float old_size[3];memcpy(old_size,box.record+0x1f0,12);
 b->entry.work->room=0x102;init->continue_count=0;
 memset(init->heat,0,sizeof(init->heat));memcpy(init->heat,&(float){100},4);
 memcpy(b->entry.save.bytes+0x1c,&(uint16_t){900},2);b->entry.save.bytes[0x1f]=1;
 gh_game_title_player player={0};uint8_t p[GH_TITLE_PLAYER_BYTES];
 CHECK(!gh_title_player_construct_00107e40(p,sizeof(p),&player.view));
 memcpy(p+0x548,&(uint32_t){0x00640064},4);memset(p+0x54c,0,4);
 memcpy(player.view.alias_f0,entry->object.view.alias_f0,16);
 memcpy(a+0x2f4,&(uint32_t){0x00011500},4);memcpy(a+0x3ac,&(uint16_t){1},2);
 memcpy(a+0x76c,&(uint32_t){0x3f800000},4);memset(a+0x16ec,0,4);
 const uint32_t give[5]={0,40,0x3e,UINT32_MAX,0};
 memcpy(a+0x1870,give,18);memcpy(a+0x1884,give,18);
 gh_enemy202_move producer={.runtime={.entry=entry,.bindings=b,.hitareas=live->devil_hitareas,.motion=live->devil_motion},
  .pending_ai_pc=0x21a538};
 CHECK(!gh_enemy_attack_area_00260b30(&producer)&&word(live->devil_hitareas->units[4].bytes+0x4c)==40);
 gh_hitarea_object take;int present,index;uint32_t pc=0;
 CHECK(!gh_hitarea_object_create_001fe218(init,&player.view,0,&take,&present,&pc)&&present);
 float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};memcpy(matrix+12,entry->object.view.alias_f0,12);
 const uint32_t offset[3]={0};
 CHECK(!gh_hitarea_add_sphere_001fdaf0(&take,&b->shapes,(const uint8_t*)matrix,offset,0x41200000,&index,&pc)&&index>=0);
 CHECK(!gh_hitarea_object_set_active_001fd668(&take,1,&pc)&&
  !gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 uint32_t pause[2];CHECK(!gh_hitarea_pause_words_from_elf(elf,elf_size,pause));
 gh_hitarea_frame ledger={0};const gh_hitarea_frame_bindings lb={.tables=b->actors,.boot_elf=elf,.boot_elf_size=elf_size,
  .current_player=&player.view,.player_pause_words=pause};
 memset((uint8_t*)b->entry.work+0xac,0,4);memset((uint8_t*)b->entry.work+0xb0,0,4);
 CHECK(!gh_frame_counter_advance(b->entry.work)&&!gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,
  GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;
 CHECK(!gh_hitarea_object_last_hit_actor(&take,&source)&&source==&entry->object.view&&
  word(take.bytes+0x4c)==40&&word(take.bytes+0x44)==0x003e0000&&
  word(take.bytes+0x40)==UINT32_MAX&&word(take.bytes+0x60)==3);
 /* Published data remains the input after the producer advances AI, power,
  * and its live scaling. No Take row or retained source pointer is forged. */
 memset(a+0x2f4,0,4);memcpy(a+0x1874,&(uint32_t){999},4);memset(a+0x76c,0,4);
 CHECK(gh_enemy_ems_transform_take_model(owner,source)==live->model);
 em00_take_probe sound={.program=0x6e};memcpy(p+0x1620,&(uint32_t){1},4);
 const gh_player_frame_bindings pb={.player=&player,.work=b->entry.work,.init=init,.save=b->entry.save,
  .elf=elf,.elf_bytes=elf_size,.take_binding_known=1,.take_object=&take,.enemies=owner,.model=live->model,
  .damage_sound=em00_take_sound,.damage_sound_context=&sound};
 gh_game_player_frame frame={.bound=1,.stage=10,.damage_stage=3,.b=pb};
 const int slot=entry->slot;gh_game_title_player *published=init->enemy_actors[slot];
 init->enemy_actors[slot]=NULL;
 CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12c0f8&&
  frame.damage_stage==4&&frame.pending_damage==30&&frame.pending_damage_kind==0x3e&&word(p+0x160c)==10&&
  word(p+0x548)==0x00640064&&!sound.sounds);
 init->enemy_actors[slot]=published;
 const gh_object_view resource=entry->resource;const gh_enemy_request request=entry->request;
 const gh_actor_model model=*live->model;const gh_bundle_entry texture=entry->initialize.model.texture;
 const gh_enemy_devil_entry *transform=entry->transform_owner;const uint8_t publication=entry->published;
 size_t registry=0;while(registry<entry->b.pools->object_slots&&entry->b.pools->objects[registry].handle!=entry->handle)++registry;
 CHECK(registry<entry->b.pools->object_slots);const void *registry_owner=entry->b.pools->objects[registry].owner;
 for(unsigned wrong=0;wrong<20;++wrong){
  if(wrong<3)memcpy(take.bytes+0x60,&(uint32_t){wrong},4);
  if(wrong==3)memset(take.bytes+0x40,0,4);
  if(wrong==4)memcpy(take.bytes+0x44,&(uint16_t){1},2);
  if(wrong==5)memcpy(take.bytes+0x46,&(uint16_t){0x37},2);
  if(wrong==6)memcpy(take.bytes+0x4c,&(uint32_t){41},4);
  if(wrong==7)frame.pending_damage=31;
  if(wrong==8)memcpy(p+0x160c,&(uint32_t){11},4);
  if(wrong==9)entry->initialize.model.resource=NULL;
  if(wrong==10)live->model->native_identity=NULL;
  if(wrong==11)entry->published=0;
  if(wrong==12)init->enemy_actors[slot]=NULL;
  if(wrong==13)entry->b.pools->objects[registry].owner=NULL;
  if(wrong==14)entry->resource.source.generation++;
  if(wrong==15)live->model->script.bytes++;
  if(wrong==16)entry->initialize.model.texture.bytes++;
  if(wrong==17)entry->transform_owner=NULL;
  if(wrong==18)entry->request.dependency_kind=0x221;
  if(wrong==19)entry->resource.file_extent=0;
  for(unsigned retry=0;retry<2;++retry){
   const gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&pb);
   if(status!=GH_PLAYER_FRAME_UNSUPPORTED||frame.frontier!=0x12c0f8)fprintf(stderr,"TRANSFORM_TAKE reject%u retry%u status%u pc%08X\n",wrong,retry,status,frame.frontier);
   CHECK(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12c0f8&&frame.damage_stage==4&&
    word(p+0x548)==0x00640064&&!word(init->heat+4)&&!sound.sounds&&
    (uint16_t)word(b->entry.save.bytes+0x1c)==900&&!memcmp(&random,&init->random,sizeof(random)));
  }
  memcpy(take.bytes+0x60,&(uint32_t){3},4);memcpy(take.bytes+0x40,&(uint32_t){UINT32_MAX},4);
  memcpy(take.bytes+0x44,&(uint32_t){0x003e0000},4);memcpy(take.bytes+0x4c,&(uint32_t){40},4);
  frame.pending_damage=30;memcpy(p+0x160c,&(uint32_t){10},4);
  entry->resource=resource;entry->request=request;*live->model=model;entry->initialize.model.texture=texture;
  entry->transform_owner=transform;entry->published=publication;entry->initialize.model.resource=resource.bytes;
  init->enemy_actors[slot]=published;entry->b.pools->objects[registry].owner=registry_owner;
 }
 for(unsigned retry=0;retry<2;++retry)CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
  frame.frontier==0x2cba48&&frame.damage_stage==6&&word(p+0x548)==0x00560064&&word(p+0x160c)==10&&
  (uint16_t)word(b->entry.save.bytes+0x1c)==580&&sound.sounds==retry+1&&!sound.successful_sounds&&
  !memcmp(&random,&init->random,sizeof(random)));
 const uint32_t heat_after=word(init->heat+4);CHECK(heat_after);
 sound.split=1;
 for(unsigned retry=0;retry<2;++retry)CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
  frame.frontier==0x2cbba0&&frame.damage_stage==8&&word(p+0x548)==0x00560064&&word(p+0x160c)==10&&
  word(init->heat+4)==heat_after&&(uint16_t)word(b->entry.save.bytes+0x1c)==580&&sound.sounds==3&&
  sound.successful_sounds==1&&!memcmp(&random,&init->random,sizeof(random)));
 memset(p+0x1620,0,4);
 for(unsigned retry=0;retry<2;++retry)CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
  frame.frontier==0x126770&&frame.damage_stage==11&&word(p+0x548)==0x00560064&&word(p+0x160c)==10&&
  word(init->heat+4)==heat_after&&(uint16_t)word(b->entry.save.bytes+0x1c)==580&&sound.sounds==3&&
  sound.successful_sounds==1&&!memcmp(&random,&init->random,sizeof(random)));
 CHECK(!gh_hitarea_object_clear_shapes_001fd580(&take,&present,&pc)&&
  !gh_hitarea_object_release_empty_001fe278(&take,&pc)&&!gh_hitarea_forget_actor_native(init,&player.view));
 for(unsigned i=0;i<shape_count;++i){
  CHECK(!gh_collision_pair_shape_offset_002bb258(&shapes[i].shape,shapes[i].offset,&pc));
  memcpy(shapes[i].shape.record,&shapes[i].flags,4);
 }
 CHECK(!gh_collision_pair_box_size_002baaa8(&box,old_size,&pc));
 for(unsigned i=0;i<4;++i)memcpy(live->devil_hitareas->units[i+1].bytes,give_before[i],live->devil_hitareas->units[i+1].size);
 memcpy(a,saved_actor,sizeof(saved_actor));
 for(unsigned i=0;i<64;++i)if(init->enemy_actors[i])memcpy(((gh_game_title_player*)init->enemy_actors[i])->view.bytes+0x54c,&cooldown[i],4);
 memcpy(init->heat,saved_heat,sizeof(saved_heat));memcpy(b->entry.save.bytes,saved_save,sizeof(saved_save));
 init->continue_count=continues;init->random=random;b->entry.work->room=room;
 memcpy((uint8_t*)b->entry.work+0xac,&saved_ac,4);memcpy((uint8_t*)b->entry.work+0xb0,&saved_b0,4);
 memcpy((uint8_t*)b->entry.work+0x210,&saved_clock,4);memcpy(init->object_pool+0xacd0,&saved_pause,4);
 puts("PASS actual extra EMS220 issued MD0/TM3 R102 Give3E/40 -> collision Take flags3/default0 -> immediate30/residual10; HP100->86 once, score900->580 once,20 parameter/source refusals x2, sound availability/1620/abort suffix retries, unchanged fullMT; PCM/complete reaction not claimed");
 return 0;
}
