/* R101 REL0224 (init, including Retry) and REL1564 (both side doors).
 * The checkpoint at 1508 already contains the side bit. Only the delayed
 * D68 task writes bit 29. Resume failures after the last completed call. */
static gh_door_status room_r101_layers_00001580(gh_game_services *s,uint32_t *frontier)
{
 const uint8_t *flags=s->room_state.active+4;
 const int side=(u32(flags)&0x40000000u)!=0;
 uint8_t *stage=&s->r101_layer_stage;
 *frontier=0;
 if(*stage==0){
  if(side){
   const gh_door_status status=room_release_enemies_002908c0(s,0,frontier);
   if(status){if(!*frontier)*frontier=0x2908c0;return status;}
  }
  *stage=1;
 }
 if(*stage==1){
  if(side&&!(u32(flags)&0x20000000u)){
   const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};
   int32_t slot;
   if(gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r101_arena_00000d68,s,0,&slot,frontier)){
    if(!*frontier)*frontier=0x1628;
    return GH_DOOR_UNSUPPORTED;
   }
  }
  *stage=2;
 }
 /* Both branches set scroll 0..3, then OM 2 and 1, then hide scroll 4. */
 while(*stage<9){
  if(*stage==6||*stage==7){
   const unsigned layer=*stage==6?2:1;
   if(room_r101_om_layer(s,layer,layer==1?side:!side)){
    *frontier=0x2db478;return GH_DOOR_UNSUPPORTED;
   }
  }else{
   const unsigned layer=*stage==8?4:*stage-2;
   const int shown=layer<4&&(layer&1u)==(unsigned)side;
   if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,layer,shown,frontier)){
    if(!*frontier)*frontier=0x2db2b0;
    return GH_DOOR_UNSUPPORTED;
   }
  }
  ++*stage;
 }
 *stage=0;
 return GH_DOOR_OK;
}
