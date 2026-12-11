/* Real factory/model/resource; park36 stamp17 state 00020500. */
{
 uint8_t snapshot[GH_EM2A2_BYTES];memcpy(snapshot,bytes,sizeof(snapshot));
 const gh_actor_motion old_motion=call->motion;const gh_game_mt old_random=init->random;
 const uint16_t old_room=work.room;work.room=0x102;
 uint8_t rows[60]={0};rows[8]=2;rows[12+0x13]=16;rows[12+0x14]=1;rows[36+0x13]=17;
 gh_room_record record={.room=0x102};gh_room_state room={.record=&record,.active=rows,.size=sizeof(rows)};
 uint8_t saved_counts[4];memcpy(saved_counts,save_bytes+0x96,2);memcpy(saved_counts+2,save_bytes+0xbb6,2);
 memcpy(save_bytes+0x96,&(uint16_t){0xffff},2);memcpy(save_bytes+0xbb6,&(uint16_t){41},2);
 memcpy(bytes+0x2f4,&(uint32_t){0x00020500},4);memcpy(bytes+0x640,&(uint16_t){17},2);
 memcpy(bytes+0x54a,&(uint16_t){0},2);memcpy(bytes+0x564,&(uint32_t){0x2a2},4);
 for(unsigned bad=0;bad<3;++bad){
  if(bad==0)bytes[0x2f6]=4;
  if(bad==1)memcpy(bytes+0x640,&(uint16_t){16},2);
  if(bad==2)memcpy(bytes+0x564,&(uint32_t){0x2a3},4);
  gh_enemy_other_move reject={.stage=5};
  CHECK(gh_enemy2a2_move_002856c0(&reject,&full,&actor.view)==GH_ACTOR_MOTION_UNSUPPORTED&&reject.frontier==0x287090);
  CHECK(!rows[36+0x14]&&half(save_bytes+0xbb6)==41&&!memcmp(&old_random,&init->random,sizeof(old_random)));
  bytes[0x2f6]=2;memcpy(bytes+0x640,&(uint16_t){17},2);memcpy(bytes+0x564,&(uint32_t){0x2a2},4);
 }
 gh_enemy_other_move move={.stage=5};CHECK(!gh_enemy_other_move_bind_death(&move,&room,save,unexpected_release,NULL));
 const gh_object_view original_resource=call->resource;call->resource.file_extent=0x11f;
 CHECK(gh_enemy2a2_move_002856c0(&move,&full,&actor.view)==GH_ACTOR_MOTION_BOUNDS&&move.frontier==0x2871c8);
 CHECK(!rows[36+0x14]&&half(save_bytes+0xbb6)==41&&!memcmp(&old_random,&init->random,sizeof(old_random)));
 call->resource=original_resource;
 gh_actor_motion_status status=gh_enemy2a2_move_002856c0(&move,&full,&actor.view);
 fprintf(stderr,"POISON_DEATH status%u pc%X stage%u phase%u row%u count%u\n",status,move.frontier,move.stage,bytes[0x2f6],rows[36+0x14],half(save_bytes+0xbb6));
 CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&bytes[0x2f6]==2);
 CHECK(rows[12+0x14]==1&&rows[36+0x14]==1&&half(save_bytes+0x96)==0&&half(save_bytes+0xbb6)==42);
 CHECK(call->motion.original_call.complete&&call->motion.original_call.motion_offset==word(original_resource.bytes+0x118)&&call->motion.original_call.blend_frames==0&&call->motion.original_call.release_previous==0&&!memcmp(&old_random,&init->random,sizeof(old_random)));
 CHECK(gh_enemy2a2_move_002856c0(&move,&full,&actor.view)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48);
 CHECK(half(save_bytes+0xbb6)==42&&!memcmp(&old_random,&init->random,sizeof(old_random)));
 unsigned sounds=0;move.sound=poison_death_sound;move.sound_context=&sounds;
 status=gh_enemy2a2_move_002856c0(&move,&full,&actor.view);
 fprintf(stderr,"POISON_DEATH_COMPLETE status%u pc%X stage%u phase%u returned%u\n",status,move.frontier,move.stage,bytes[0x2f6],move.original_returned);
 CHECK(!status&&move.original_returned&&bytes[0x2f6]==3&&sounds==1&&half(save_bytes+0xbb6)==42);
 CHECK(!memcmp(&old_random,&init->random,sizeof(old_random)));
 for(unsigned tick=0;tick<4;++tick){
  gh_enemy_other_move next={.stage=5,.sound=poison_death_sound,.sound_context=&sounds};
  CHECK(!gh_enemy_other_move_bind_death(&next,&room,save,unexpected_release,NULL));
  CHECK(!gh_enemy2a2_move_002856c0(&next,&full,&actor.view)&&next.original_returned);
  CHECK(bytes[0x2f6]==3&&sounds==1&&half(save_bytes+0xbb6)==42&&!memcmp(&old_random,&init->random,sizeof(old_random)));
 }
 memcpy(bytes,snapshot,sizeof(snapshot));call->motion=old_motion;work.room=old_room;
 memcpy(save_bytes+0x96,saved_counts,2);memcpy(save_bytes+0xbb6,saved_counts+2,2);
}


