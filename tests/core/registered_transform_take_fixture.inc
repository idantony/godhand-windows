static gh_actor_motion_status transform_take_unused_selector(void *context,uint32_t *pc)
{(void)context;*pc=0x2125b0;return GH_ACTOR_MOTION_UNSUPPORTED;}
/* A separate caller component on the real extra EMS transform actor. Give
 * geometry and Take publication use production collision/HitArea services;
 * the reused sound callback tests consumer availability, not PCM playback. */
static int registered_transform_strike(gh_enemy_ems *owner,const gh_enemy_ems_live *live,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size,int boosted)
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
 struct {gh_collision_pair_shape shape;uint32_t flags,dimensions[3];float offset[3];} shapes[260];unsigned shape_count=0;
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
   memcpy(shapes[shape_count].offset,shape.record+0x130,12);
   shapes[shape_count].dimensions[0]=word(shape.record+0x1c4);
   memcpy(shapes[shape_count].dimensions+1,shape.record+0x1f0,8);++shape_count;
   CHECK(!gh_hitarea_object_set_active_001fd668(&hits->units[unit],0,&handle));
  }
 }
 const uint8_t *node;gh_collision_pair_shape box;
 CHECK(!gh_hitarea_node_at(&live->devil_hitareas->units[4],0,&node,&box));
 float old_size[3];memcpy(old_size,box.record+0x1f0,12);
 /* Mode2 reuses this real extra-EMS fixture for the consumer component:
  * temporarily room400/attack scale1.6, fully restored below. It does not
  * claim an authored R400 spawn/registration fixture. */
 b->entry.work->room=boosted==2?0x400:0x102;init->continue_count=0;
 memset(init->heat,0,sizeof(init->heat));memcpy(init->heat,&(float){100},4);
 memcpy(b->entry.save.bytes+0x1c,&(uint16_t){900},2);b->entry.save.bytes[0x1f]=1;
 gh_game_title_player player={0};uint8_t p[GH_TITLE_PLAYER_BYTES];
 CHECK(!gh_title_player_construct_00107e40(p,sizeof(p),&player.view));
 memcpy(p+0x548,&(uint32_t){0x00640064},4);memset(p+0x54c,0,4);
 memcpy(player.view.alias_f0,entry->object.view.alias_f0,16);
 memcpy(a+0x2f4,&(uint32_t){0x00011500},4);memcpy(a+0x3ac,&(uint16_t){1},2);
 const uint32_t published_power=boosted==2?64:boosted?60:40,tail=boosted==2?16:boosted?15:10;
 const int32_t immediate=boosted==2?48:boosted?45:30;
 const uint32_t hurt_hp=boosted==2?0x004e0064:boosted?0x00500064:0x00560064;
 memcpy(a+0x76c,&(uint32_t){boosted==2?0x3fcccccd:0x3f800000},4);memcpy(a+0x16ec,&(uint32_t){boosted==1?150:0},4);
 const uint32_t give[5]={0,40,0x3e,UINT32_MAX,0};
 memcpy(a+0x1870,give,18);memcpy(a+0x1884,give,18);
 gh_enemy202_move producer={.runtime={.entry=entry,.bindings=b,.hitareas=live->devil_hitareas,.motion=live->devil_motion},
  .pending_ai_pc=0x21a538};
 CHECK(!gh_enemy_attack_area_00260b30(&producer)&&word(live->devil_hitareas->units[4].bytes+0x4c)==published_power);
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
  word(take.bytes+0x4c)==published_power&&word(take.bytes+0x44)==0x003e0000&&
  word(take.bytes+0x40)==UINT32_MAX&&word(take.bytes+0x60)==3);
 /* Published data remains the input after the producer advances AI, power,
  * and its live scaling. No Take row or retained source pointer is forged. */
 memset(a+0x2f4,0,4);memcpy(a+0x1874,&(uint32_t){999},4);memset(a+0x76c,0,4);memset(a+0x16ec,0,4);
 CHECK(gh_enemy_ems_transform_take_model(owner,source)==live->model);
 em00_take_probe sound={.program=0x6e};memcpy(p+0x1620,&(uint32_t){1},4);
 const gh_player_frame_bindings pb={.player=&player,.work=b->entry.work,.init=init,.save=b->entry.save,
  .elf=elf,.elf_bytes=elf_size,.take_binding_known=1,.take_object=&take,.enemies=owner,.model=live->model,
  .damage_sound=em00_take_sound,.damage_sound_context=&sound};
 gh_game_player_frame frame={.bound=1,.stage=10,.damage_stage=3,.b=pb};
 const int slot=entry->slot;gh_game_title_player *published=init->enemy_actors[slot];
 init->enemy_actors[slot]=NULL;
 CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12c0f8&&
  frame.damage_stage==4&&frame.pending_damage==immediate&&frame.pending_damage_kind==0x3e&&word(p+0x160c)==tail&&
  word(p+0x548)==0x00640064&&!sound.sounds);
 init->enemy_actors[slot]=published;
 const gh_object_view resource=entry->resource;const gh_enemy_request request=entry->request;
 const gh_actor_model model=*live->model;const gh_bundle_entry texture=entry->initialize.model.texture;
 const gh_enemy_devil_entry *transform=entry->transform_owner;const uint8_t publication=entry->published;
 size_t registry=0;while(registry<entry->b.pools->object_slots&&entry->b.pools->objects[registry].handle!=entry->handle)++registry;
 CHECK(registry<entry->b.pools->object_slots);const void *registry_owner=entry->b.pools->objects[registry].owner;
 for(unsigned wrong=0;wrong<(boosted==2?22u:20u);++wrong){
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
  if(wrong==20)b->entry.work->room=0x102;
  if(wrong==21){memcpy(take.bytes+0x4c,&(uint32_t){65},4);frame.pending_damage=49;}
  for(unsigned retry=0;retry<2;++retry){
   const gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&pb);
   if(status!=GH_PLAYER_FRAME_UNSUPPORTED||frame.frontier!=0x12c0f8)fprintf(stderr,"TRANSFORM_TAKE reject%u retry%u status%u pc%08X\n",wrong,retry,status,frame.frontier);
   CHECK(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12c0f8&&frame.damage_stage==4&&
    word(p+0x548)==0x00640064&&!word(init->heat+4)&&!sound.sounds&&
    (uint16_t)word(b->entry.save.bytes+0x1c)==900&&!memcmp(&random,&init->random,sizeof(random)));
  }
  memcpy(take.bytes+0x60,&(uint32_t){3},4);memcpy(take.bytes+0x40,&(uint32_t){UINT32_MAX},4);
  memcpy(take.bytes+0x44,&(uint32_t){0x003e0000},4);memcpy(take.bytes+0x4c,&published_power,4);
  frame.pending_damage=immediate;memcpy(p+0x160c,&tail,4);
  b->entry.work->room=boosted==2?0x400:0x102;
  entry->resource=resource;entry->request=request;*live->model=model;entry->initialize.model.texture=texture;
  entry->transform_owner=transform;entry->published=publication;entry->initialize.model.resource=resource.bytes;
  init->enemy_actors[slot]=published;entry->b.pools->objects[registry].owner=registry_owner;
 }
 /* Isolate the three 221C4C packet variants on the same EMS ledger.
  * The long attack above and the retained source stay the baseline. */
 const uint32_t original_flags=word(a+0x1644);
 for(unsigned standing=0;!boosted&&standing<2;standing++)
 for(unsigned phase=3;phase<=7;phase+=2){
  if(standing){
   entry->request.flags=0;memset(a+0x1644,0,4);
   CHECK(gh_enemy_entry_standing_transform(entry));
  }
  const int heavy=phase==7;
  const unsigned kind=heavy?0x3e:0x3d,power=heavy?10:5;
  uint8_t image[sizeof(p)],meter[sizeof(init->heat)],save[GH_CORE_SAVE_BYTES];
  memcpy(image,p,sizeof(p));memcpy(meter,init->heat,sizeof(meter));memcpy(save,b->entry.save.bytes,sizeof(save));
  memcpy(a+0x2f4,&(uint32_t){0x1600u+(phase<<16)},4);
  memcpy(take.bytes+0x44,&(uint32_t){kind<<16},4);memcpy(take.bytes+0x4c,&power,4);
  em00_take_probe probe={.program=0x6e};
  gh_player_frame_bindings cb=pb;cb.damage_sound_context=&probe;
  gh_game_player_frame hit={.bound=1,.stage=10,.damage_stage=3,.b=cb};
  entry->resource.source.generation++;
  CHECK(gh_game_player_frame_00108ab0(&hit,&cb)==GH_PLAYER_FRAME_UNSUPPORTED&&
   hit.frontier==0x12c0f8&&hit.damage_stage==4&&!probe.sounds&&word(p+0x548)==0x00640064&&
   hit.pending_damage==(heavy?8:5)&&word(p+0x160c)==(heavy?2u:0u));
  entry->resource=resource;
  a[0x2f6]=4;
  CHECK(gh_game_player_frame_00108ab0(&hit,&cb)==GH_PLAYER_FRAME_UNSUPPORTED&&hit.frontier==0x12c0f8&&
   hit.damage_stage==4&&word(p+0x548)==0x00640064&&!probe.sounds);
  a[0x2f6]=(uint8_t)phase;
  for(unsigned retry=0;retry<2;retry++){
   int rc=gh_game_player_frame_00108ab0(&hit,&cb);
   if(hit.frontier!=0x2cba48)fprintf(stderr,"EM20 combo phase%u pc%X stage%u HP%u score%u flags%X/%X\n",
     phase,hit.frontier,hit.damage_stage,word(p+0x548)>>16,(uint16_t)word(b->entry.save.bytes+0x1c),
     request.flags,word(a+0x1644));
   CHECK(rc==GH_PLAYER_FRAME_UNSUPPORTED&&hit.frontier==0x2cba48&&hit.damage_stage==6&&
    (word(p+0x548)>>16)==(heavy?96u:98u)&&probe.sounds==retry+1&&!probe.successful_sounds&&
    (uint16_t)word(b->entry.save.bytes+0x1c)==(heavy?580:740)&&!memcmp(&random,&init->random,sizeof(random)));
  }
  memcpy(p,image,sizeof(p));memcpy(init->heat,meter,sizeof(meter));memcpy(b->entry.save.bytes,save,sizeof(save));
  entry->request=request;memcpy(a+0x1644,&original_flags,4);
  memset(a+0x2f4,0,4);memcpy(take.bytes+0x44,&(uint32_t){0x003e0000},4);memcpy(take.bytes+0x4c,&(uint32_t){40},4);
 }
 for(unsigned retry=0;retry<2;++retry)CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
  frame.frontier==0x2cba48&&frame.damage_stage==6&&word(p+0x548)==hurt_hp&&word(p+0x160c)==tail&&
  (uint16_t)word(b->entry.save.bytes+0x1c)==580&&sound.sounds==retry+1&&!sound.successful_sounds&&
  !memcmp(&random,&init->random,sizeof(random)));
 const uint32_t heat_after=word(init->heat+4);CHECK(heat_after);
 sound.split=1;
 for(unsigned retry=0;retry<2;++retry)CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
  frame.frontier==0x2cbba0&&frame.damage_stage==8&&word(p+0x548)==hurt_hp&&word(p+0x160c)==tail&&
  word(init->heat+4)==heat_after&&(uint16_t)word(b->entry.save.bytes+0x1c)==580&&sound.sounds==3&&
  sound.successful_sounds==1&&!memcmp(&random,&init->random,sizeof(random)));
 memset(p+0x1620,0,4);
 for(unsigned retry=0;retry<2;++retry)CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
  frame.frontier==0x126770&&frame.damage_stage==11&&word(p+0x548)==hurt_hp&&word(p+0x160c)==tail&&
  word(init->heat+4)==heat_after&&(uint16_t)word(b->entry.save.bytes+0x1c)==580&&sound.sounds==3&&
  sound.successful_sounds==1&&!memcmp(&random,&init->random,sizeof(random)));
 /* Same genuine extra EMS owner, now resume original23D7D0 at Give49.
  * Motion/effect/F6 prefix has separate component coverage. */
 if(!boosted){
  const gh_actor_motion saved_motion=*live->devil_motion;
  CHECK(b->spawn_effect);live->devil_motion->b.effect=release_stamp19_effect;live->devil_motion->b.context=(void*)b->spawn_effect;
  memcpy(a+0x2f4,&(uint32_t){0x6f00},4);memset(a+0x6ec,0,4);memset(a+0x6f0,0,4);memset(a+0x708,0,4);
  memset(a+0x1734,0,4);a[0x17c3]=0;memcpy(a+0x54a,&(uint16_t){330},2);
  memset(b->entry.save.bytes+0x1c,0,2);
  for(unsigned unit=1;unit<5;++unit)CHECK(!gh_hitarea_object_set_active_001fd668(&live->devil_hitareas->units[unit],0,&pc));
  gh_actor_motion_call bind={0};const uint8_t *r=entry->resource.bytes;
  gh_actor_motion_status bound=gh_actor_motion_call_open_parameters_002a8578(&bind,live->devil_motion,&live->devil_motion->b,
   word(r+0x1d60),word(r+0x1d64),0,1,0,1);
  if(!bound)bound=gh_actor_motion_call_step_002a8578(&bind);
  fprintf(stderr,"TRANSFORM_DEFLECT_BIND status%u pc%X complete%u\n",bound,bind.frontier,bind.complete);
  CHECK(!bound&&bind.complete);
  gh_enemy202_move deflect={.stage=10,.pending_ai_pc=0x23d7d0,.substate67_stage=104,.player_aux_698_known=1,.devil_selector=transform_take_unused_selector};
  gh_enemy_timers *timers=live->devil_hitareas->behavior->timers;CHECK(timers&&timers->nodes);
  const gh_enemy_move_actor runtime={entry,b,timers->nodes,live->devil_hitareas,live->devil_motion,timers};
  const gh_actor_motion_status produced=gh_enemy_devil_move_00208be0(&deflect,&runtime,&player.view,elf,elf_size);
  fprintf(stderr,"TRANSFORM_DEFLECT_GIVE status%u pc%X state%X\n",produced,deflect.frontier,word(a+0x2f4));
  CHECK(word(a+0x2f4)==0x00016f00&&death_half(live->devil_hitareas->units[3].bytes+0x46)==0x49&&
   !word(live->devil_hitareas->units[3].bytes+0x4c));
  /* Use the live Give49 owner and original 1D60 call above. Stop on
   * the first fade operand after the decision and check a suspended retry. */
  {
   const gh_game_mt old_random=init->random;
   uint8_t original[GH_EM202_BYTES];memcpy(original,a,sizeof(original));
   const uint16_t old_score=(uint16_t)death_half(b->entry.save.bytes+0x1c);
   const uint16_t score[]={0,1000,3000,4000};
   for(unsigned tier=0;tier<4;tier++){
    unsigned seen=0;
    for(unsigned seed=0;seed<256;seed++){
     gh_game_mt_seed_0030f2b0(&init->random,seed);
     gh_game_mt expected=init->random;uint32_t draw;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
     if(!(draw&3u))continue; /* isolate the direct 23E524 dispatch */
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
     unsigned choice=0x01001200u;
     if(draw%6u){
      choice=0x1500;
      if(tier){
       CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
       if(tier==3?draw%6u!=0:!(draw&3u))choice=0x1600;
      }
     }
     const unsigned bit=choice==0x01001200u?1u:choice==0x1500?2u:4u;
     if(seen&bit)continue;
     memcpy(a,original,sizeof(original));memcpy(b->entry.save.bytes+0x1c,score+tier,2);
     memcpy(a+0x16d0,&(uint32_t){0x04202502},4);memcpy(a+0x1704,&(uint32_t){0x7fc00000},4);
     memcpy(a+0x3ac,&(uint16_t){0x10},2);memcpy(a+0x16dc,&(uint32_t){1},4);
     gh_enemy202_move decide={.stage=10,.pending_ai_pc=0x23d7d0,.substate67_stage=107,
      .player_aux_698_known=1,.devil_selector=transform_take_unused_selector};
     for(unsigned retry=0;retry<2;retry++){
      const gh_actor_motion_status state=gh_enemy_devil_move_00208be0(&decide,&runtime,&player.view,elf,elf_size);
      if(decide.frontier!=0x26ea50)fprintf(stderr,"deflect rank tier%u choice%X retry%u pc%X stage%u state%X\n",
       tier,choice,retry,decide.frontier,decide.substate67_stage,word(a+0x2f4));
      CHECK(state==GH_ACTOR_MOTION_UNSUPPORTED&&decide.frontier==0x26ea50&&
       decide.substate67_phase==0x6f&&decide.substate67_stage==5&&word(a+0x2f4)==choice&&
       death_half(a+0x17ca)==30&&!word(a+0x16dc)&&!memcmp(&expected,&init->random,sizeof(expected)));
     }
     seen|=bit;
     if(seen==(tier?7u:3u))break;
    }
    CHECK(seen==(tier?7u:3u));
   }
   init->random=old_random;memcpy(a,original,sizeof(original));memcpy(b->entry.save.bytes+0x1c,&old_score,2);
   puts("PASS 220 deflect retreat and both melee choices at all reachable score tiers, suspended fade and full MT");
  }
  CHECK(!gh_title_player_construct_00107e40(p,sizeof(p),&player.view));memcpy(p+0x548,&(uint32_t){0x00640064},4);
  memcpy(player.view.alias_f0,entry->object.view.alias_f0,16);memset(p+0x54c,0,4);
  memset(init->heat,0,sizeof(init->heat));memcpy(init->heat,&(float){100},4);
  memcpy(b->entry.save.bytes+0x1c,&(uint16_t){900},2);
  gh_hitarea_frame next_ledger={0};
  CHECK(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_frame_counter_advance(b->entry.work)&&!gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,
    GH_STATIC_BINARY32_REFERENCE,&next_ledger,&lb,&pc));
  CHECK(!gh_hitarea_object_last_hit_actor(&take,&source)&&source==&entry->object.view&&
   death_half(take.bytes+0x46)==0x49&&!word(take.bytes+0x4c)&&word(take.bytes+0x40)==UINT32_MAX&&
   !death_half(take.bytes+0x44)&&word(take.bytes+0x60)==3);
  sound=(em00_take_probe){.program=0x6e};frame=(gh_game_player_frame){.bound=1,.stage=10,.damage_stage=3,.b=pb};
  init->enemy_actors[slot]=NULL;
  CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12c0f8&&
   frame.damage_stage==4&&!frame.pending_damage&&frame.pending_damage_kind==0x49);
  init->enemy_actors[slot]=published;
  CHECK(!memcmp(&random,&init->random,sizeof(random)));
  const gh_game_mt deflect_random=init->random;
  for(unsigned wrong=0;wrong<14;++wrong){
   if(wrong==0)entry->resource.source.generation++;
   if(wrong==1)entry->transform_owner=NULL;if(wrong==2)live->model->native_identity=NULL;
   if(wrong==3)entry->published=0;if(wrong==4)init->enemy_actors[slot]=NULL;
   if(wrong==5)entry->b.pools->objects[registry].owner=NULL;if(wrong==6)entry->request.dependency_kind=0x221;
   if(wrong==7)live->model->script.bytes++;if(wrong==8)memcpy(a+0x2f4,&(uint32_t){0x00026f00},4);
   if(wrong==9)memcpy(a+0x2f4,&(uint32_t){0x01016f00},4);
   if(wrong==10)memcpy(take.bytes+0x60,&(uint32_t){1},4);
   if(wrong==11)memcpy(take.bytes+0x4c,&(uint32_t){1},4);
   if(wrong==12)memset(take.bytes+0x40,0,4);if(wrong==13)frame.pending_damage=1;
   CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12c0f8&&
    frame.damage_stage==4&&word(p+0x548)==0x00640064&&!sound.sounds&&!word(init->heat+4)&&
    death_half(b->entry.save.bytes+0x1c)==900&&!memcmp(&deflect_random,&init->random,sizeof(deflect_random)));
   entry->resource=resource;entry->transform_owner=transform;entry->request=request;*live->model=model;
   entry->published=publication;init->enemy_actors[slot]=published;entry->b.pools->objects[registry].owner=registry_owner;
   memcpy(a+0x2f4,&(uint32_t){0x00016f00},4);memcpy(take.bytes+0x60,&(uint32_t){3},4);
   memset(take.bytes+0x4c,0,4);memcpy(take.bytes+0x40,&(uint32_t){UINT32_MAX},4);frame.pending_damage=0;
  }
  CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cba48&&
   frame.damage_stage==6&&word(p+0x548)==0x00640064&&!word(init->heat+4)&&
   death_half(b->entry.save.bytes+0x1c)==900&&sound.sounds==1&&!memcmp(&deflect_random,&init->random,sizeof(deflect_random)));
  /* Real ELF01/02 suffix requests CORECF before the missing player motion. */
  gh_player_frame_bindings suffix=pb;suffix.auxiliary_bindings_known=1;memset(p+0x6a0,0,4);
  memcpy(p+0x2f4,&(uint32_t){0x201},4);memset(p+0x54c,0,4);sound=(em00_take_probe){.program=0xcf};
  frame=(gh_game_player_frame){.bound=1,.stage=14,.state_entry=0x11a820,.b=suffix};
  CHECK(gh_game_player_frame_00108ab0(&frame,&suffix)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cba48&&
   frame.state_entry==0x11ac80&&frame.hurt_phase==1&&sound.sounds==1&&word(p+0x2f4)==0x201);
  sound.split=1;
  CHECK(gh_game_player_frame_00108ab0(&frame,&suffix)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2a8578&&
   frame.hurt_phase==2&&sound.sounds==2&&word(p+0x548)==0x00640064&&
   !word(init->heat+4)&&death_half(b->entry.save.bytes+0x1c)==900&&!memcmp(&deflect_random,&init->random,sizeof(deflect_random)));
  gh_actor_motion_call release={0};CHECK(!gh_actor_motion_call_open_release_002a84a8(&release,live->devil_motion,
   live->devil_motion->b.effect,live->devil_motion->b.context)&&!gh_actor_motion_call_release_step_002a84a8(&release));
  *live->devil_motion=saved_motion;
  puts("PASS real extra EMS own220 Give49 -> collision PL00 Take0, HP/Heat/score/fullMT unchanged,14 identity/packet refusals and ELF01/02 CORECF suffix retry");
 }
 CHECK(!gh_hitarea_object_clear_shapes_001fd580(&take,&present,&pc)&&
  !gh_hitarea_object_release_empty_001fe278(&take,&pc)&&!gh_hitarea_forget_actor_native(init,&player.view));
 for(unsigned i=0;i<shape_count;++i){
  CHECK(!gh_collision_pair_shape_offset_002bb258(&shapes[i].shape,shapes[i].offset,&pc));
  memcpy(shapes[i].shape.record,&shapes[i].flags,4);
  memcpy(shapes[i].shape.record+0x1c4,shapes[i].dimensions,4);
  memcpy(shapes[i].shape.record+0x1f0,shapes[i].dimensions+1,8);
 }
 CHECK(!gh_collision_pair_box_size_002baaa8(&box,old_size,&pc));
 for(unsigned i=0;i<4;++i)memcpy(live->devil_hitareas->units[i+1].bytes,give_before[i],live->devil_hitareas->units[i+1].size);
 memcpy(a,saved_actor,sizeof(saved_actor));
 for(unsigned i=0;i<64;++i)if(init->enemy_actors[i])memcpy(((gh_game_title_player*)init->enemy_actors[i])->view.bytes+0x54c,&cooldown[i],4);
 memcpy(init->heat,saved_heat,sizeof(saved_heat));memcpy(b->entry.save.bytes,saved_save,sizeof(saved_save));
 init->continue_count=continues;init->random=random;b->entry.work->room=room;
 memcpy((uint8_t*)b->entry.work+0xac,&saved_ac,4);memcpy((uint8_t*)b->entry.work+0xb0,&saved_b0,4);
 memcpy((uint8_t*)b->entry.work+0x210,&saved_clock,4);memcpy(init->object_pool+0xacd0,&saved_pause,4);
 return 0;
}

#include "game_om346.h"
#include "game_enemy_critical_sound.h"
/* A real placed R100 OM346 supplies its authored Give53 box. Only the
 * geometric overlap and receiver input fields are controlled; publication,
 * owner registration and the entire Take entry stay native. */
static int registered_transform_breakup(gh_disc *disc, gh_enemy_ems *owner, const gh_enemy_ems_live *live,
                                        const gh_enemy_actor_bindings *b, const void *elf, size_t elf_size)
{
  gh_enemy_entry *entry = live->devil_entry;
  gh_game_init_state *init = b->entry.init;
  /* The EMS fixture preloads its DATs and supplies only sound hooks in
  * entry.resources. Its real caller owns the ISO; an optional DVD loader
  * is neither the resource registry nor a prerequisite for that fixture. */
  CHECK(entry && live->devil_hitareas && entry->b.init == b->entry.init && entry->b.work == b->entry.work &&
        entry->b.pools == b->entry.pools);
  CHECK(gh_enemy_entry_has_registered_transform_resource(entry));
  CHECK(disc && b->entry.work && b->entry.work->room == 0x100);
  gh_hitarea_object *body = &live->devil_hitareas->units[0];
  uint8_t *a = entry->object.view.bytes;
  uint8_t *saved = malloc(entry->object.view.size), *takes = malloc(256 * 0x70);
  CHECK(saved && takes && body->index >= 160 && body->size == 0x70);
  memcpy(saved, a, entry->object.view.size);
  uint8_t *take_base = body->bytes - (body->index - 160) * 0x70;
  uint8_t present[256];
  uint32_t cooldowns[256];
  gh_title_player_view *sources[256];
  gh_player_give_record producers[256];
  for (unsigned i = 0; i < 256; i++) {
    gh_title_player_view *receiver_view = init->hitarea_native->actors[160 + i];
    present[i] = receiver_view != NULL;
    cooldowns[i] = receiver_view && receiver_view->bytes && receiver_view->size >= 0x550
                       ? word(receiver_view->bytes + 0x54c)
                       : 0;
    memcpy(takes + i * 0x70, take_base + i * 0x70, 0x70);
    sources[i] = init->hitarea_native->last_hit_actors[160 + i];
    producers[i] = init->hitarea_native->player_give[i];
  }
  uint32_t *masks[672], mask_values[672];
  unsigned mask_count = 0, pc = 0;
  for (unsigned i = 0; i < 672; i++) {
    gh_native_hitarea_node *node = init->hitarea_native->nodes + i;
    if (!node->associated || node->object.group != 1)
      continue;
    CHECK(mask_count < 672 && !gh_collision_pair_shape_mode_pointer(&node->shape, masks + mask_count));
    mask_values[mask_count] = *masks[mask_count];
    ++mask_count;
  }
  for (unsigned i = 0; i < 672; i++) {
    gh_native_hitarea_node *node = init->hitarea_native->nodes + i;
    if (node->associated && node->object.group == 1)
      CHECK(!gh_hitarea_object_set_active_001fd668(&node->object, 0, &pc));
  }
  const gh_game_mt random = init->random;
  uint8_t heat[sizeof(init->heat)];
  memcpy(heat, init->heat, sizeof(heat));
  const uint32_t clock = word((uint8_t *)b->entry.work + 0x210),
                 pause_word = word(init->object_pool + 0xacd0);
  const uint32_t ac = word((uint8_t *)b->entry.work + 0xac), b0 = word((uint8_t *)b->entry.work + 0xb0);
  size_t room_bytes, object_bytes;
  uint8_t *room_data = load(disc, "st1/r100.dat", &room_bytes),
          *object_data = load(disc, "om/om46.dat", &object_bytes);
  gh_bundle room_bundle;
  CHECK(!gh_bundle_open(room_data, room_bytes, &room_bundle));
  gh_game_prepare *prepare = calloc(1, sizeof(*prepare));
  gh_room_state room = {0};
  CHECK(prepare && !gh_room_state_select_002bebc8(prepare, 0x100, 0, &room));
  gh_stage_slots slots = {0};
  gh_game_objects *objects = NULL;
  int original = 0;
  CHECK(!gh_game_objects_create(&slots, 0, &objects) && !gh_stage_slots_reset(&slots, NULL) &&
        !gh_game_objects_add_pinned_001fece0(objects, 0x346, object_data, object_bytes, &original) &&
        original && !gh_game_objects_set_file_extent(objects, 0x346, object_data, object_bytes));
  gh_game_title_player player = {0};
  uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
  CHECK(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
  gh_scene_dynamic_owner dynamic = {0};
  gh_om_door_shared shared = {0};
  CHECK(!gh_scene_dynamic_bind(&dynamic, b->actors, b->entry.packet_heap) &&
        !gh_om_door_shared_from_elf(&shared, elf, elf_size));
  const gh_om_initializer_bindings initializer = {.work = b->entry.work,
                                                  .packet_heap = b->entry.packet_heap,
                                                  .fog_rgb = b->entry.fog_rgb,
                                                  .init = init,
                                                  .shapes = &b->shapes,
                                                  .dynamic = &dynamic,
                                                  .door_shared = &shared,
                                                  .player = &player.view};
  uint8_t serial = 0;
  gh_object_resource_bindings resources = {0};
  const gh_om_factory_bindings bindings = {.pools = b->entry.pools,
                                           .work = b->entry.work,
                                           .room_state = &room,
                                           .objects = objects,
                                           .room_objects = b->entry.room_objects,
                                           .factory_serial = &serial,
                                           .resources = &resources,
                                           .initializer = &initializer};
  gh_om_factory factory = {0};
  gh_bundle_entry oms;
  gh_om_scene_placements placements = {0};
  gh_om_placement_record row = {0};
  CHECK(!gh_om_factory_bind(&factory, &bindings, 1) && !gh_bundle_find(&room_bundle, "OMS", 0, &oms) &&
        gh_om_scene_bind_001c3cb8(&placements, &oms, &original) == GH_PLACE_UNSUPPORTED);
  for (unsigned i = 0; i < placements.count; i++) {
    CHECK(!gh_om_scene_record_at(&placements, i, &row));
    if (row.type == 0x346)
      break;
  }
  CHECK(row.type == 0x346 && !gh_om_factory_create_record(&factory, &row, &original) && original &&
        factory.count == 1);
  gh_om_object *om = factory.objects;
  gh_om346_state *state = (gh_om346_state *)om->initialization;
  CHECK(om->registered && state && state->stage == 8 && state->a_created && state->box_a.group == 1 &&
        death_half(state->box_a.bytes + 0x46) == 0x53 && word(state->box_a.bytes + 0x4c) == 10);
  /* Arrange the receiving actor before collision publication, not only
  * before Take. 1FCF20 skips cooling or suspended targets. This fresh
  * EMS body also needs its native shape transform refreshed before its
  * center can be used to position the real OM346 anchor. */
  CHECK(!gh_enemy_ems_set_actor_suspend_00275308(owner, init, &entry->object, 0, &pc));
  memcpy(a + 0x2f4, &(uint32_t){0x11500}, 4);
  memcpy(a + 0x54a, &(uint16_t){6}, 2);
  memset(a + 0x54c, 0, 4);
  memcpy(a + 0x3ac, &(uint16_t){0x940}, 2);
  memset(a + 0x17ca, 0, 2);
  CHECK(!(word(a + 0x250) & 0x8000u) && !word(a + 0x54c) &&
        !gh_hitarea_object_set_active_001fd668(body, 1, &pc) &&
        !gh_collision_pairs_step_002b9d58(b->shapes.pairs, GH_STATIC_BINARY32_REFERENCE, &pc));
  const uint8_t *node, *center;
  gh_collision_pair_shape receiver;
  CHECK(!gh_hitarea_node_at(body, 0, &node, &receiver) &&
        !gh_collision_pair_shape_position(&receiver, &center));
  const unsigned anchor = shared.ranges346[4];
  CHECK(anchor < state->common.model.part_count);
  uint8_t *matrix = state->common.model.parts[anchor].bytes + 0x80;
  memset(matrix, 0, 64);
  for (unsigned i = 0; i < 4; i++)
    memcpy(matrix + i * 20, &(float){1}, 4);
  memcpy(matrix + 0x30, center, 12);
  memcpy(om->view.bytes + 0x2f4, &(uint32_t){0x102}, 4);
  CHECK(!gh_hitarea_object_set_active_001fd668(body, 1, &pc) &&
        !gh_hitarea_object_set_active_001fd668(&state->box_a, 1, &pc) &&
        !gh_collision_pairs_step_002b9d58(b->shapes.pairs, GH_STATIC_BINARY32_REFERENCE, &pc));
  uint32_t pause[2];
  CHECK(!gh_hitarea_pause_words_from_elf(elf, elf_size, pause));
  const gh_hitarea_frame_bindings lb = {.tables = b->actors,
                                        .boot_elf = elf,
                                        .boot_elf_size = elf_size,
                                        .current_player = &player.view,
                                        .player_pause_words = pause};
  gh_hitarea_frame ledger = {0};
  memset((uint8_t *)b->entry.work + 0xac, 0, 4);
  memset((uint8_t *)b->entry.work + 0xb0, 0, 4);
  CHECK(!gh_frame_counter_advance(b->entry.work) &&
        !gh_hitarea_frame_resume_bound_001fdfd8(init, b->entry.work, 1, GH_STATIC_BINARY32_REFERENCE,
                                                &ledger, &lb, &pc));
  const gh_title_player_view *source = NULL;
  CHECK(!gh_hitarea_object_last_hit_actor(body, &source) && source == &om->view &&
        word(body->bytes + 0x40) == UINT32_MAX && !death_half(body->bytes + 0x44) &&
        death_half(body->bytes + 0x46) == 0x53 && word(body->bytes + 0x4c) == 10 &&
        word(body->bytes + 0x60) == 3);
  for (unsigned timed = 0; timed < 2; timed++) {
    memcpy(a, saved, entry->object.view.size);
    CHECK(!gh_enemy_ems_set_actor_suspend_00275308(owner, init, &entry->object, 0, &pc));
    memset(init->heat, 0, sizeof(init->heat));
    memcpy(a + 0x2f4, &(uint32_t){0x11500}, 4);
    memcpy(a + 0x54a, &(uint16_t){6}, 2);
    memset(a + 0x54c, 0, 4);
    memset(a + 0x770, 0, 4);
    memset(a + 0x1734, 0, 4);
    memset(a + 0x1740, 0, 4);
    memcpy(a + 0x3ac, &(uint16_t){0x940}, 2);
    memcpy(a + 0x17ca, &(uint16_t){timed}, 2);
    uint8_t *before = malloc(entry->object.view.size);
    CHECK(before);
    memcpy(before, a, entry->object.view.size);
    const gh_game_mt prior = init->random;
    uint8_t prior_heat[sizeof(init->heat)];
    memcpy(prior_heat, init->heat, sizeof(prior_heat));
    for (unsigned bad = 0; bad < 2; bad++) {
      gh_enemy202_hit_call refused = {0};
      if (!bad)
        om->registered = 0;
      else
        init->hitarea_native->last_hit_actors[body->index] = NULL;
      for (unsigned retry = 0; retry < 2; retry++)
        CHECK(gh_enemy_devil_hit_0020a178(&refused, entry, live->devil_hitareas, b->actors, &player.view, 1,
                                          &pc) == GH_ACTOR_MOTION_UNSUPPORTED &&
              pc == 0x20a178 && !refused.phase && !gh_enemy_hit_paid_contact(&refused, entry) &&
              !memcmp(before, a, entry->object.view.size) &&
              !memcmp(&prior, &init->random, sizeof(prior)) &&
              !memcmp(prior_heat, init->heat, sizeof(prior_heat)));
      om->registered = 1;
      init->hitarea_native->last_hit_actors[body->index] = &om->view;
    }
    gh_enemy202_hit_call hit = {0};
    const int status =
        gh_enemy_devil_hit_0020a178(&hit, entry, live->devil_hitareas, b->actors, &player.view, 1, &pc);
    if (status)
      fprintf(stderr, "OM346 transform Give53 timed%u status%d pc%X phase%u hp%u\n", timed, status, pc,
              hit.phase, death_half(a + 0x54a));
    CHECK(!status && !pc && hit.phase == 5 && hit.reacted && hit.effect == 0x53 && !death_half(a + 0x54a) &&
          word(a + 0x2f4) == 0x202 && word(a + 0x17ac) == 6 && word(a + 0x17b4) == (timed ? 10u : 20u) &&
          !memcmp(&prior, &init->random, sizeof(prior)) &&
          !memcmp(prior_heat, init->heat, sizeof(prior_heat)));
    memcpy(before, a, entry->object.view.size);
    for (unsigned retry = 0; retry < 2; retry++)
      CHECK(!gh_enemy_devil_hit_0020a178(&hit, entry, live->devil_hitareas, b->actors, &player.view, 1,
                                         &pc) &&
            hit.phase == 5 && !memcmp(before, a, entry->object.view.size) &&
            !memcmp(&prior, &init->random, sizeof(prior)) &&
            !memcmp(prior_heat, init->heat, sizeof(prior_heat)));
    /* The completed payment is receiver-owned. A later frame may replace
     * the collision packet and retire its OM producer without undoing it. */
    CHECK(gh_enemy_hit_paid_contact(&hit, entry));
    gh_enemy202_hit_call paid_copy = hit;
    CHECK(gh_enemy_hit_paid_contact(&paid_copy, entry));
    const gh_object_view paid_resource = entry->resource;
    uint8_t paid_packet[0x64];
    memcpy(paid_packet, body->bytes, sizeof(paid_packet));
    gh_title_player_view *paid_source = init->hitarea_native->last_hit_actors[body->index];
    /* Compare original post-Take geometry against the same completed
     * receipt after its producer and B packet have gone away. */
    const size_t rank_offset = 0x3bf160 - 0xff000;
    CHECK(rank_offset + 20 <= elf_size && b->entry.save.bytes);
    uint8_t *post_actor = malloc(entry->object.view.size), *post_save = malloc(b->entry.save.size);
    CHECK(post_actor && post_save);
    memcpy(post_save, b->entry.save.bytes, b->entry.save.size);
    gh_enemy202_hit_call reference = hit;
    CHECK(!gh_enemy_devil_take_post_00208be0(&reference, entry, live->devil_hitareas, &player.view,
                                             (const uint8_t *)elf + rank_offset, &pc) &&
          !pc && reference.phase == 10 && reference.impact.index);
    memcpy(post_actor, a, entry->object.view.size);
    const gh_game_mt post_random = init->random;
    gh_game_mt expected_post = prior;
    uint32_t post_draw;
    for (unsigned draw_index = 0; draw_index < 4; ++draw_index)
      CHECK(!gh_game_mt_next_0030f348(&expected_post, &post_draw));
    CHECK(!memcmp(&expected_post, &post_random, sizeof(post_random)));
    memcpy(a, before, entry->object.view.size);
    memcpy(b->entry.save.bytes, post_save, b->entry.save.size);
    init->random = prior;
    const uint32_t paid_clock = word((uint8_t *)b->entry.work + 0x210);
    CHECK(!gh_frame_counter_advance(b->entry.work));
    om->registered = 0;
    init->hitarea_native->last_hit_actors[body->index] = NULL;
    memset(body->bytes + 0x40, 0, 0x24);
    for (unsigned coord = 0; coord < 3; ++coord)
      memcpy(body->bytes + 0x20 + 4 * coord, &(uint32_t){0x7fc00000}, 4);
    gh_enemy202_hit_call retired_post = hit;
    CHECK(!gh_enemy_devil_take_post_00208be0(&retired_post, entry, live->devil_hitareas, &player.view,
                                             (const uint8_t *)elf + rank_offset, &pc) &&
          !pc && retired_post.phase == 10 &&
          !memcmp(&retired_post.impact, &reference.impact, sizeof(reference.impact)) &&
          !memcmp(a, post_actor, entry->object.view.size) &&
          !memcmp(&post_random, &init->random, sizeof(post_random)));
    for (unsigned post_retry = 0; post_retry < 2; ++post_retry)
      CHECK(!gh_enemy_devil_take_post_00208be0(&retired_post, entry, live->devil_hitareas, &player.view,
                                               (const uint8_t *)elf + rank_offset, &pc) &&
            retired_post.phase == 10 &&
            !memcmp(&retired_post.impact, &reference.impact, sizeof(reference.impact)) &&
            !memcmp(a, post_actor, entry->object.view.size) &&
            !memcmp(&post_random, &init->random, sizeof(post_random)));
    memcpy(a, before, entry->object.view.size);
    memcpy(b->entry.save.bytes, post_save, b->entry.save.size);
    init->random = prior;
    free(post_actor);
    free(post_save);
    CHECK(gh_enemy_hit_paid_contact(&hit, entry) && gh_enemy_hit_paid_contact(&paid_copy, entry));
    uint8_t *invalid_image = malloc(entry->object.view.size);
    CHECK(invalid_image);
    for (unsigned bad_receipt = 0; bad_receipt < 4; ++bad_receipt) {
      if (!bad_receipt)
        entry->resource.source.generation++;
      if (bad_receipt == 1)
        memcpy(a + 0x17ac, &(uint32_t){7}, 4);
      if (bad_receipt == 2)
        memcpy(a + 0x17b4, &(uint32_t){(timed ? 10u : 20u) + 1u}, 4);
      if (bad_receipt == 3)
        memcpy(a + 0x54a, &(uint16_t){1}, 2);
      memcpy(invalid_image, a, entry->object.view.size);
      CHECK(!gh_enemy_hit_paid_contact(&hit, entry) && !gh_enemy_hit_paid_contact(&paid_copy, entry) &&
            !memcmp(invalid_image, a, entry->object.view.size) &&
            !memcmp(&prior, &init->random, sizeof(prior)) &&
            !memcmp(prior_heat, init->heat, sizeof(prior_heat)));
      entry->resource = paid_resource;
      memcpy(a, before, entry->object.view.size);
    }
    const uint32_t paid_handle = entry->handle;
    entry->handle++;
    CHECK(!gh_enemy_hit_paid_contact(&hit, entry));
    entry->handle = paid_handle;
    for (unsigned ledger_word = 0; ledger_word < 2; ++ledger_word) {
      memcpy(a + (ledger_word ? 0x17a8 : 0x17a4),
             &(uint32_t){word(before + (ledger_word ? 0x17a8 : 0x17a4)) + 1u}, 4);
      CHECK(!gh_enemy_hit_paid_contact(&hit, entry));
      memcpy(a, before, entry->object.view.size);
    }
    paid_copy.phase = 12;
    CHECK(!gh_enemy_hit_paid_contact(&paid_copy, entry));
    CHECK(!memcmp(before, a, entry->object.view.size) && !memcmp(&prior, &init->random, sizeof(prior)) &&
          !memcmp(prior_heat, init->heat, sizeof(prior_heat)));
    free(invalid_image);
    CHECK(gh_enemy_hit_paid_contact(&hit, entry) && !memcmp(before, a, entry->object.view.size) &&
          !memcmp(&prior, &init->random, sizeof(prior)) &&
          !memcmp(prior_heat, init->heat, sizeof(prior_heat)));
    memcpy(body->bytes, paid_packet, sizeof(paid_packet));
    init->hitarea_native->last_hit_actors[body->index] = paid_source;
    om->registered = 1;
    memcpy((uint8_t *)b->entry.work + 0x210, &paid_clock, 4);
    /* Both synchronous cues belong to the charged Take. The recorder
     * still rejects unrelated requests and a stale receiver resource. */
    gh_enemy202_move move = {
        .stage = 2,
        .damage = hit,
        .player = &player.view,
        .runtime = {
            .entry = entry, .bindings = b, .hitareas = live->devil_hitareas, .motion = live->devil_motion}};
    gh_motion_sound_request cue = {.model = &entry->initialize.model.model, .actor = &entry->object.view};
    for (unsigned i = 0; i < 2; i++) {
      move.damage.phase = i ? 62 : 17;
      cue.program = i ? 0x121 : 1;
      CHECK(gh_enemy_critical_sound_owner(&move, entry, live->devil_motion, &cue) == !timed);
      cue.program = i ? 1 : 0x121;
      CHECK(!gh_enemy_critical_sound_owner(&move, entry, live->devil_motion, &cue));
      cue.program = i ? 0x121 : 1;
      om->registered = 0;
      CHECK(gh_enemy_critical_sound_owner(&move, entry, live->devil_motion, &cue) == !timed);
      entry->resource.source.generation++;
      CHECK(!gh_enemy_critical_sound_owner(&move, entry, live->devil_motion, &cue));
      entry->resource = paid_resource;
      om->registered = 1;
    }
    CHECK(!memcmp(before, a, entry->object.view.size) && !memcmp(&prior, &init->random, sizeof(prior)));
    free(before);
  }
  CHECK(!gh_om_factory_release(&factory) && !gh_scene_dynamic_release(&dynamic));
  gh_game_objects_destroy(objects);
  free(object_data);
  free(room_data);
  free(prepare);
  for (unsigned i = 0; i < mask_count; i++)
    *masks[i] = mask_values[i];
  for (unsigned i = 0; i < 256; i++)
    if (present[i]) {
      memcpy(take_base + i * 0x70, takes + i * 0x70, 0x70);
      init->hitarea_native->last_hit_actors[160 + i] = sources[i];
      init->hitarea_native->player_give[i] = producers[i];
      gh_title_player_view *receiver_view = init->hitarea_native->actors[160 + i];
      if (receiver_view && receiver_view->bytes && receiver_view->size >= 0x550)
        memcpy(receiver_view->bytes + 0x54c, cooldowns + i, 4);
    }
  memcpy(a, saved, entry->object.view.size);
  memcpy(init->heat, heat, sizeof(heat));
  init->random = random;
  memcpy((uint8_t *)b->entry.work + 0x210, &clock, 4);
  memcpy((uint8_t *)b->entry.work + 0xac, &ac, 4);
  memcpy((uint8_t *)b->entry.work + 0xb0, &b0, 4);
  memcpy(init->object_pool + 0xacd0, &pause_word, 4);
  free(saved);
  free(takes);
  puts(
      "PASS registered transform real OM346 Give53 collision, HP6 to0, SEQ940 power20/10, rejected unregistered/source ledger and idempotent Take");
  return 0;
}

static int check_registered_transform_player_take(gh_disc *disc, gh_enemy_ems *owner,
                                                  const gh_enemy_ems_live *live,
                                                  const gh_enemy_actor_bindings *b, const void *elf,
                                                  size_t elf_size)
{
  CHECK(!registered_transform_breakup(disc, owner, live, b, elf, elf_size));
  CHECK(!registered_transform_strike(owner, live, b, elf, elf_size, 1));
  CHECK(!registered_transform_strike(owner, live, b, elf, elf_size, 0));
  CHECK(!registered_transform_strike(owner, live, b, elf, elf_size, 2));
  puts(
      "PASS extra EMS220 Give3E via real collision,40/60 and room400 consumer64->48+16: original HP/score once, 20/22 refusals x2, full MT and fixture restored");
  return 0;
}
