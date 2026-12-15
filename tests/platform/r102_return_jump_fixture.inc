/* Exercise the actual R102 AT records and destination table at the service
 * boundary. No change to the player's location or to the room save. */
static gh_door_status r102_door_player_call(void *context,uint32_t address,uint32_t *frontier)
{
 unsigned *calls=context;
 CHECK(*calls<2&&address==(*calls?0x12b9f0u:0x12ac60u));
 ++*calls;*frontier=0;return GH_DOOR_OK;
}

static void r102_return_jump(context *c,gh_game_services_scene_view *scene)
{
 gh_boot_work *work=c->bindings.work,original_work=*work;
 const gh_scene_at_manager original_at=*scene->scene_at;
 const gh_game_action_buttons original_buttons=*scene->action_buttons;
 const gh_game_door original_door=*scene->door;
 const gh_room_pack original_pack=*scene->room_pack;
 size_t bytes;
 void *data=payload(c->disc,"st1/r102.dat",&bytes);
 *scene->room_pack=(gh_room_pack){.loaded=1,.room=0x102,.file_bytes=bytes,.allocation.pointer=data};
 gh_bundle bundle;
 CHECK(!gh_game_room_pack_bundle(scene->room_pack,&bundle));
 *scene->scene_at=(gh_scene_at_manager){0};
 CHECK(!gh_scene_at_initialize_units_002c0f90(scene->scene_at,&bundle,c->bindings.assets->heap,0x102,1));
 gh_at_native_unit jumps[3];
 const unsigned indices[]={1,2,5};
 for(unsigned i=0;i<3;++i)
  CHECK(!gh_scene_at_get_jump_002c2ae0(scene->scene_at,indices[i],&jumps[i])&&jumps[i].bytes);
 gh_game_door cold={0};
 CHECK(!gh_game_door_from_disc(&cold,c->disc));
 gh_screen_fade fade={0};gh_game_scene_step step={0};gh_task_manager scenario={0};
 gh_game_scene_ui messages={.root=c->bindings.menu,.ready=1,.active_head=-1};
 uint8_t actor[0x550]={0};
 gh_game_title_player player={.ready=1,.view={.bytes=actor,.size=sizeof(actor)}};
 unsigned calls=0;
 const gh_game_door_bindings bindings={.work=work,.display=&c->display,.fade=&fade,.scene_step=&step,
   .messages=&messages,.scenario.manager=&scenario,.player=&player,.external=r102_door_player_call,.context=&calls};
 gh_scene_at_task_request req={.group=4,.mode=0x20,.entry_address=0x2c2078,.argument_mode=2};
 uint32_t pc;
 *work=(gh_boot_work){.room=0x102};
 *scene->door=cold;
 gh_game_action_buttons_reset_001f72c0(scene->action_buttons);
 uint8_t copy[0x9c];memcpy(copy,jumps[0].bytes,sizeof(copy));
 for(unsigned i=0;i<6;++i){
  req.unit=i==0?jumps[2]:jumps[0];
  if(i==1)req.unit.bytes=copy;
  if(i==2)++req.unit.handle;
  if(i==3)req.unit.bytes[0x5e]=1;
  if(i==4)req.unit.bytes[0x34]&=~1u;
  if(i==5)req.unit.bytes[0x36]=5;
  CHECK(gh_game_services_r102_action_offer(c->services,&req,&pc)==GH_AT_UNSUPPORTED);
  if(i!=2)CHECK(gh_game_services_room_jump_action(c->services,&bindings,req.unit.bytes,&pc)==GH_ACTION_STEP_UNSUPPORTED);
  CHECK(!calls&&!(scene->action_buttons->entries[0].flags&1)&&!memcmp(scene->door,&cold,sizeof(cold)));
  if(i>=3)memcpy(req.unit.bytes,copy,sizeof(copy));
 }
 for(unsigned i=0;i<2;++i){
  req.unit=jumps[i];
  *work=(gh_boot_work){.room=0x102,.flags=8};
  *scene->door=cold;
  calls=0;
  gh_game_action_buttons_reset_001f72c0(scene->action_buttons);
  CHECK(!gh_game_services_r102_action_offer(c->services,&req,&pc)&&!pc);
  const gh_action_prompt *prompt=scene->action_buttons->entries;
  CHECK(prompt->callback_id10==0x2c2078&&prompt->callback_argument==req.unit.bytes&&prompt->kind==2);
  CHECK(!gh_game_services_room_jump_action(c->services,&bindings,prompt->callback_argument,&pc)&&!pc);
  CHECK(!calls&&!memcmp(scene->door,&cold,sizeof(cold)));
  work->flags=0;
  CHECK(!gh_game_services_room_jump_action(c->services,&bindings,prompt->callback_argument,&pc)&&!pc);
  CHECK(calls==2&&scene->door->target_room==(i?0x103:0x101)&&scene->door->point==0&&
        scene->door->kind==0&&scene->door->flags==2&&step.cooldown_1b0==30);
 }
 CHECK(!gh_scene_at_units_release(scene->scene_at));
 puts("PASS original R102 JMP1/JMP2 offers, locked actions, R101/R103 requests and invalid AT rejection");
 free(data);
 *scene->scene_at=original_at;*scene->room_pack=original_pack;
 *scene->action_buttons=original_buttons;*scene->door=original_door;*work=original_work;
}
