/* 23D7D0 -> 23DC58 -> 21FD50. Keep the registered object, real
 * motion rows, body and four Give nodes through the C1 retry. */
static gh_actor_motion_status combo_cue(void *opaque,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 unsigned *count=opaque;(void)frontier;
 /* The sound table places all CORE entries before the enemy bank.
  * Playback interleaves them by sample time. */
 static const uint8_t ordered[][3]={{5,0,170},{12,0,170},{15,1,5},{18,0,133},
  {23,1,5},{24,0,133},{29,1,5},{30,0,133},{36,1,5},{38,0,133},{51,1,6},{54,0,132}};
 C(*count<sizeof(ordered)/sizeof(*ordered)&&request->sequence_owner&&
   request->sequence_owner->sequence_time==ordered[*count][0]&&
   request->bank==ordered[*count][1]&&request->program==ordered[*count][2]);
 ++*count;*handle=1;return GH_ACTOR_MOTION_OK;
}
static void registered_deflect_combo(const uint8_t *elf,size_t elf_bytes,gh_enemy_actor *enemy,
 const gh_title_player_view *player,const gh_motion_ik_globals *ik,gh_heap *heap)
{
 gh_enemy_entry *e=&enemy->entry;gh_boot_work *work=e->b.work;
 gh_actor_model *model=&e->initialize.model.model;
 uint8_t *p=model->root.bytes;const uint8_t *r=e->resource.bytes;
 gh_actor_motion *m=&enemy->motion.motion;uint32_t pc=0;
 gh_game_math_globals math={0};gh_collision_pairs pairs={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&
   !gh_game_math_static_initialize_003079c8(&math,work,1,0xffff)&&
   !gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_hitarea_shape_bindings b={.pairs=&pairs,.math=&math,.policy=GH_STATIC_BINARY32_REFERENCE};
 enemy->tail.entry=e;enemy->hp.tail=&enemy->tail;enemy->motion.hp=&enemy->hp;
 enemy->pose.motion=&enemy->motion;enemy->shadow.pose=&enemy->pose;enemy->solids.shadow=&enemy->shadow;
 enemy->nodes.solids=&enemy->solids;enemy->timers.nodes=&enemy->nodes;
 enemy->behavior.timers=&enemy->timers;enemy->behavior.stage=2;
 C(!gh_hitarea_objects_construct_001fde00(e->b.init,&pc)&&!gh_game_object_pool_reset_001fdea8(e->b.init));
 word_at(p+0x118,0x3f800000);
 C(gh_enemy_hitareas_initialize_00207018(&enemy->hitareas,&enemy->behavior,&b)==GH_ACTOR_MOTION_UNSUPPORTED&&
   enemy->hitareas.stage==4&&enemy->hitareas.frontier==0x26b9e8);
 unsigned cues=0;
 landing_release_probe release={.actor=&model->root,.reject=1};
 work->canonical_rate574=1;enemy->b.canonical_rate=&work->canonical_rate574;
 word_at((uint8_t *)work+0x55c,0x3f800000);
 *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=model,.work=work,.resource=r,
  .resource_bytes=e->resource.file_extent,.ik_globals=ik,.effect=landing_release,.context=&release,
  .sound=combo_cue,.sound_context=&cues}};
 model->motion_owner=m;word_at(p+0x570,0xffff);word_at(p+0x5a8,0x3f800000);
 word_at(p+0x16c4,3);word_at(p+0x16d0,0x24200202);word_at(p+0x16d4,0x08000000);
 memset(p+0x17b9,1,5);p[0x17c3]=0;
 word_at(p+0x548,(29u<<16)|74u);word_at(p+0x17ac,29);word_at(p+0x17b4,3);
 word_at(p+0x2f4,0x16f00);word_at(p+0x618,0x40000000);
 gh_actor_motion_call old={0};int ended=0;
 C(!gh_actor_motion_call_open_parameters_002a8578(&old,m,&m->b,read_word(r+0x3bc),read_word(r+0x3c0),
    0,1,0,1)&&!gh_actor_motion_call_step_002a8578(&old));
 memcpy(p+0x430,&(float){10},4);
 C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&p[0x3ac]==0x10);
 word_at(p+0x2f4,0x1600);word_at(p+0x570,7);word_at(p+0x574,2);
 const gh_game_mt before=e->b.init->random;
 uint8_t raw[GH_EM202_BYTES];memcpy(raw,p,sizeof(raw));
 for(unsigned bad=0;bad<10;bad++){
  gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x21fd50};
  const gh_actor_motion saved=*m;
  switch(bad){
  case 0:p[0x640]^=1;break;
  case 1:p[0x2f7]=1;break;
  case 2:m->original_call.candidate_offset++;break;
  case 3:m->original_call.release_previous=0;break;
  case 4:m->sequence_time=9;memcpy(p+0x41c,&m->sequence_time,4);break;
  case 5:p[0x3ac]=0;break;
  case 6:word_at(p+0x6ec,0x361);break;
  case 7:enemy->timers.room_weapon_handle=3;break;
  case 8:m->original_call.blend_frames=3;break;
  case 9:p[0x17c3]=1;break;
  }
  C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes)&&denied.frontier==0x21fd50&&
    !denied.substate67_stage&&!release.attempts&&!memcmp(&before,&e->b.init->random,sizeof(before)));
  *m=saved;memcpy(p,raw,sizeof(raw));enemy->timers.room_weapon_handle=0;
 }
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x21fd50};
 gh_actor_motion_call *call=&move.substate67_motion;
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x306200&&
   release.attempts==1&&call->release_previous&&!call->start_frame_bits&&!call->flags&&call->blend_frames==10&&
   call->motion_offset==read_word(r+0x138)&&call->candidate_offset==read_word(r+0x13c)&&
   read_word(p+0x5f0)==50&&read_word(p+0x1874)==5&&read_word(p+0x1878)==0x3d&&
   read_word(p+0x1888)==10&&read_word(p+0x188c)==0x37);
 call->candidate_offset++;
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x21fd50&&release.attempts==1);
 call->candidate_offset--;release.reject=0;
 for(unsigned frame=0;frame<64;frame++){
  if(frame)move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x21fd50};
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes));
  if(move.frontier!=0x2db6b0)fprintf(stderr,"combo frame%u pc%X stage%u time%g\n",
    frame,move.frontier,move.substate67_stage,m->sequence_time);
  const unsigned hit=frame==55||frame==56?2u:frame>=18&&frame<=40&&(frame-18)%7<=1?1u:0u;
  C(move.frontier==0x2db6b0&&release.accepted==1&&m->sequence_time==(float)frame&&
    read_word(p+0x2f4)==0x11600&&read_word(p+0x5f0)==(frame<50?49-frame:0)&&
    (p[0x3ac]&3u)==hit&&read_word(p+0x5fc)==(frame>=18));
  if(hit)C(enemy->hitareas.units[4].bytes[0x46]==(hit==1?0x3d:0x37));
 }
 C(cues==12&&release.attempts==2&&!memcmp(&before,&e->b.init->random,sizeof(before)));
 C(!gh_enemy_hitareas_abort_prefix(&enemy->hitareas)&&!gh_collision_pairs_release(&pairs));
 puts("PASS registered deflect to unarmed combo, release retry, tracking, both Gives and teardown");
}
