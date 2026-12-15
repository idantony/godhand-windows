#include "game_player_square_attack.h"
#include "game_actor_motion_step.h"

/* arena131's registered R103 stamp2 owner, with native Give production and
 * pair/Take publication. Initial pose/contact fields are component inputs;
 * this is not an independent raw-input playback or player-motion test. */
/* Sound is a component-boundary recorder, not an audio playback assertion. */
static gh_actor_motion_status r103_multiclock_sound(void *context,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *frontier)
{
 unsigned *count=context;
 if(!r||!r->actor||!r->sequence_owner)return GH_ACTOR_MOTION_ARGUMENT;
 ++*count;*handle=0;*frontier=0;return GH_ACTOR_MOTION_OK;
}
static int check_r103_effect19_take(gh_disc *disc,gh_enemy_ems *owner,
 const gh_enemy_actor_bindings *bindings,const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=bindings->entry.init;
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(bindings->entry.work->room==0x103&&
  !gh_enemy_manager_get_00290868(init,2,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
  !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 CHECK(entry->request.object_kind==0x204&&entry->request.dependency_kind==0x200&&
  entry->request.entry_number==2&&entry->published&&
  enemy->motion.motion.b.model==&entry->initialize.model.model&&
  gh_enemy_entry_model_is_registered(enemy->motion.motion.b.model)&&
  gh_enemy_ems_r103_em00_take_model(owner,&actor->view)==enemy->motion.motion.b.model);
 uint8_t *e=actor->view.bytes;const size_t bytes=actor->view.size;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 CHECK(enemy->hitareas.created[0]&&body->size>=0x64&&bytes>=0x1944);
 uint8_t *saved=malloc(bytes),*ready=malloc(bytes),*before=malloc(bytes);CHECK(saved&&ready&&before);
 memcpy(saved,e,bytes);uint8_t old_body[0x64];memcpy(old_body,body->bytes,sizeof(old_body));
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];
 const gh_game_mt old_random=init->random;
 uint8_t old_heat[sizeof(init->heat)],old_manager[sizeof(init->enemies)],old_save[GH_CORE_SAVE_BYTES];
 memcpy(old_heat,init->heat,sizeof(old_heat));memcpy(old_manager,init->enemies,sizeof(old_manager));
 memcpy(old_save,bindings->entry.save.bytes,sizeof(old_save));
 uint32_t old_clock=word((uint8_t*)bindings->entry.work+0x210),old_ac=word((uint8_t*)bindings->entry.work+0xac),old_b0=word((uint8_t*)bindings->entry.work+0xb0);
 const uint8_t *node,*center;gh_collision_pair_shape shape;
 CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 const uint32_t old_shape_flags=word(shape.record);
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 uint8_t *p=player.view.bytes;
 size_t pl_size;uint8_t *pl=load(disc,"pl/pl00.dat",&pl_size);CHECK(pl);
 gh_bundle pl_bundle;gh_bundle_entry md,texture;
 CHECK(!gh_bundle_open(pl,pl_size,&pl_bundle)&&!gh_bundle_find(&pl_bundle,"MD",0,&md)&&
  !gh_bundle_find(&pl_bundle,"TM3",0,&texture));
 gh_actor_model pl_model={0};int original;
 const gh_actor_model_status model_status=gh_actor_model_initialize_00149738(&pl_model,&player.view,bindings->entry.work,
  bindings->entry.pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original);

 CHECK((model_status==GH_ACTOR_MODEL_UNSUPPORTED||model_status==GH_ACTOR_MODEL_OK)&&pl_model.parts_ready&&pl_model.part_count==32);
 p[0x570]=p[0x571]=255;
 float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},xyz[3];
 memcpy(xyz,center,12);xyz[1]-=1.3f;xyz[2]-=.2f;
 memcpy(matrix+12,xyz,12);memcpy(p+0x80,matrix,64);memcpy(player.view.alias_f0,xyz,12);
 memcpy(p+0x2fe,&(uint16_t){0x100},2);memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);
 memcpy(p+0x548,&(uint32_t){0x00540064},4);
 memcpy(p+0x5e8,&(uint32_t){37},4);memcpy(p+0x15f4,&(uint32_t){0x520},4);
 memcpy(p+0x1610,&(float){1},4);memset(p+0x5fc,0,4);p[0x3ac]=1;
 CHECK(gh_player_combo_motion_shape_supported(37,0,7,0x19));
 for(unsigned side=0;side<2;++side){
  memcpy(p+0x1660+4*side,&(uint32_t){7},4);memcpy(p+0x1668+4*side,&(uint32_t){10},4);
  memcpy(p+0x1670+4*side,&(uint32_t){0x19},4);memset(p+0x1678+4*side,0,4);
  memcpy(p+0x1680+2*side,&(uint16_t){10},2);
 }
 /* Original107F58's four kind2 cylinders plus kind4 box, same native pool. */
 const uint32_t offsets[5][3]={{0,0x3f000000,0},{0,0x3fa66666,0x3e4ccccd},{0,0x3f4ccccd,0x3e4ccccd},{0,0x3f800000,0xbe4ccccd},{0,0x3fa66666,0}};
 const uint32_t rotations[5][3]={{0,0,0},{0x3fc90fdb,0,0},{0x3fc90fdb,0,0},{0xbfc90fdb,0,0},{0,0,0}};
 const uint32_t heights[4]={0x3f800000,0x3f000000,0x3f000000,0x40a00000};
 const uint32_t radii[4]={0x3f800000,0x3e4ccccd,0x3e4ccccd,0x3e99999a};
 gh_hitarea_object give[5]={0};
 for(unsigned i=0;i<5;++i){
  int present,index;
  CHECK(!gh_hitarea_object_create_001fe0e8(init,&player.view,0,give+i,&present,&pc)&&present);
  if(i<4)CHECK(!gh_hitarea_add_cylinder_001fdc00(give+i,&bindings->shapes,p+0x80,offsets[i],rotations[i],heights[i],radii[i],&index,&pc));
  else{const uint32_t size[3]={0x3f800000,0x3f000000,0x3f800000};
   CHECK(!gh_hitarea_add_box_001fd9d8(give+i,&bindings->shapes,p+0x80,offsets[i],rotations[i],size,&index,&pc));}
  memcpy(p+0x5b4+8*i,&index,4);
  CHECK(!gh_hitarea_object_set_active_001fd668(give+i,0,&pc));
 }
 memcpy(e+0x548,&(uint32_t){0x004a004a},4);memset(e+0x54c,0,4);
 memcpy(e+0x2f4,&(uint32_t){0x00010700},4);memset(e+0x3ac,0,2);
 memcpy(e+0x16c4,&(uint32_t){1},4);memcpy(e+0x16d0,&(uint32_t){0x04200402},4);
 memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
 e[0x17b9]=e[0x17ba]=e[0x17bb]=e[0x17bc]=1;e[0x17bf]=0;
 memcpy(e+0x760,&(uint32_t){0x3a3b5000},4);memset(e+0x17ac,0,4);memset(e+0x17b4,0,4);
 CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&
  !gh_player_attack_hitarea_0010a438(&player.view,give,&pc)&&
  !gh_collision_pairs_step_002b9d58(bindings->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 uint32_t pause[2];CHECK(!gh_hitarea_pause_words_from_elf(elf,elf_size,pause));
 gh_hitarea_frame ledger={0};gh_hitarea_frame_bindings lb={.tables=bindings->actors,
  .boot_elf=elf,.boot_elf_size=elf_size,.current_player=&player.view,.player_pause_words=pause};
 memset((uint8_t*)bindings->entry.work+0xac,0,8);CHECK(!gh_frame_counter_advance(bindings->entry.work));
 CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,bindings->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;
 CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player.view&&
  (word(body->bytes+0x44)>>16)==0x19&&(word(body->bytes+0x44)&0xffff)==10&&
  !word(body->bytes+0x40)&&word(body->bytes+0x4c)==10&&word(body->bytes+0x60)==3);
 uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));memcpy(ready,e,bytes);
 for(unsigned fault=0;fault<6;++fault){
  memcpy(e,ready,bytes);memcpy(body->bytes,published,sizeof(published));
  memcpy(init->heat,old_heat,sizeof(old_heat));memset(init->heat+4,0,4);init->heat[0x10]=0;
  memcpy(init->enemies,old_manager,sizeof(old_manager));memset(init->enemies+0x514,0,4);
  memcpy(bindings->entry.save.bytes,old_save,sizeof(old_save));
  memcpy(p+0x5e8,&(uint32_t){fault==1?36:37},4);
  if(fault==2)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(fault==3)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(fault==4)memcpy(body->bytes+0x60,&(uint32_t){2},4);
  gh_title_player_view counterfeit=player.view;
  const gh_title_player_view *consumer=fault==5?&counterfeit:&player.view;
  gh_game_mt_seed_0030f2b0(&init->random,7);const gh_game_mt initial=init->random;
  memcpy(before,e,bytes);uint8_t before_body[0x64],before_heat[sizeof(init->heat)],before_manager[sizeof(init->enemies)];
  memcpy(before_body,body->bytes,sizeof(before_body));memcpy(before_heat,init->heat,sizeof(before_heat));
  memcpy(before_manager,init->enemies,sizeof(before_manager));
  gh_enemy202_hit_call call={0};pc=0;
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,consumer,1,&pc);
  if(fault){
   CHECK(status&&pc==0x20a178&&!call.phase&&!memcmp(e,before,bytes)&&
    !memcmp(body->bytes,before_body,sizeof(before_body))&&!memcmp(init->heat,before_heat,sizeof(before_heat))&&
    !memcmp(init->enemies,before_manager,sizeof(before_manager))&&
    !memcmp(bindings->entry.save.bytes,old_save,sizeof(old_save))&&
    !memcmp(&initial,&init->random,sizeof(initial)));
  }else{
   gh_game_mt expected=initial;uint32_t draw;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!status&&!pc&&call.phase==5&&call.reacted&&(word(e+0x548)>>16)==64&&
    word(e+0x2f4)==0x0101&&word(e+0x54c)==0x40400000&&word(init->heat+4)==0x40000000&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,1,&pc)&&!pc&&
    (word(e+0x548)>>16)==64&&word(e+0x2f4)==0x0101&&word(init->heat+4)==0x40000000&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   /* 42FFF0[19-2] -> 208E48. The 200 dependency takes the single
    * 15/30 draw, followed by the three impact-position draws. */
   CHECK(call.effect==0x19&&!gh_game_mt_next_0030f348(&expected,&draw));
   const uint32_t stun=word(e+0x5b4)+(15u<<(draw&1));
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!pc&&word(e+0x5b4)==stun&&
    word(e+0x5b8)==0x42b40000&&!memcmp(&expected,&init->random,sizeof(expected)));
   call.phase=9;
   for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&!pc&&call.phase==10&&
    call.impact.bank==0x58&&call.impact.index==0x10&&call.impact.scale==1&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&!pc&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 /* The original game uses .5 for animation and canonical1 for HitArea.
  * Advance MTB3/SEQ itself; do not reproduce its clock or window arithmetic. */
 memcpy(e,ready,bytes);memcpy(body->bytes,published,sizeof(published));
 memcpy(p+0x5e8,&(uint32_t){37},4);
 memcpy(init->heat,old_heat,sizeof(old_heat));memset(init->heat+4,0,4);init->heat[0x10]=0;
 memcpy(init->enemies,old_manager,sizeof(old_manager));memset(init->enemies+0x514,0,4);
 memcpy(bindings->entry.save.bytes,old_save,sizeof(old_save));
 memcpy(e+0x5a8,&(float){1},4);
 const uint8_t saved_phase=bindings->entry.work->phase569;bindings->entry.work->phase569=2;
 gh_motion_ik_globals pl_ik={0};CHECK(!gh_motion_ik_globals_from_elf(&pl_ik,elf,elf_size));
 gh_frame_random sequence_random={0};CHECK(!gh_frame_seed_0031ceb8(&sequence_random,&init->random,GH_FRAME_CHOP_REFERENCE));
 unsigned sounds=0;
 gh_actor_motion_bindings motion_bindings={.model=&pl_model,.resource=pl,.resource_bytes=pl_size,
  .work=bindings->entry.work,.ik_globals=&pl_ik,.sequence_random=&sequence_random,
  .sound=r103_multiclock_sound,.sound_context=&sounds};
 gh_actor_motion motion={0};
 CHECK(!gh_actor_motion_begin_parameters_002a8578(&motion,&motion_bindings,
  word(pl+0x2f8),word(pl+0x300),0,7,0x40));
 unsigned contacts=0,closed_checked=0;
 for(unsigned tick=1;tick<=28;++tick){
  /* Boundary input, not a claimed EnemyMove execution: spin134's first
   * completed reaction frame publishes0101/phase1/variant0. This component
   * exercises PL00 motion/collision/Take; enemy animation/audio are separate. */
  if(tick==22){CHECK(word(e+0x2f4)==0x0101);e[0x2f6]=1;}
  /* Original10A2C8 runs before this frame's player action/Give. */
  for(unsigned i=0;i<5;++i)CHECK(!gh_hitarea_object_set_active_001fd668(give+i,0,&pc));
  float sample;memcpy(&sample,p+0x430,4);
  int ended=0;CHECK(!gh_actor_motion_step_00157c18(&motion,.5f,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  const unsigned active=p[0x3ac]&3u;
  CHECK(!gh_player_attack_hitarea_0010a438(&player.view,give,&pc)&&
   !gh_collision_pairs_step_002b9d58(bindings->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_frame_counter_advance(bindings->entry.work));
  ledger=(gh_hitarea_frame){0};
  CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,bindings->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
  source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source));
  if(tick<21)CHECK(!active&&!source&&(word(e+0x548)>>16)==74);
  if(tick==21||tick==24){
   CHECK(active==2&&source==&player.view);
   CHECK(sample==(tick==21?12.499999046325684f:13.999999046325684f));
   if(tick==21)gh_game_mt_seed_0030f2b0(&init->random,7);
   gh_enemy202_hit_call next={0};
   const gh_actor_motion_status take_status=gh_enemy202_hit_0020a178(&next,enemy,&player.view,1,&pc);
   fprintf(stderr,"MULTICLOCK tick%u sample%.9g take%d pc%08X phase%u state%08X hp%u seq%X power%u skill%u\n",tick,(double)sample,take_status,pc,next.phase,word(e+0x2f4),word(e+0x548)>>16,p[0x3ac],word(body->bytes+0x4c),word(p+0x5e8));
   CHECK(!take_status&&next.reacted&&next.phase==5);
   ++contacts;CHECK((word(e+0x548)>>16)==74-10*contacts&&word(e+0x54c)==0x40400000);
   const gh_game_mt consumed=init->random;
   CHECK(!gh_enemy202_hit_0020a178(&next,enemy,&player.view,1,&pc)&&
    (word(e+0x548)>>16)==74-10*contacts&&!memcmp(&consumed,&init->random,sizeof(consumed)));
  }
  if(tick==22||tick==23){
   CHECK(active==2&&!source&&(word(e+0x548)>>16)==64);
   CHECK(word(e+0x54c)==(tick==22?0x40000000u:0x3f800000u));
  }
  if(tick>=25){CHECK(!active&&!source&&(word(e+0x548)>>16)==54);if(tick>=27)CHECK(!word(e+0x54c));++closed_checked;}
 }
 CHECK(contacts==2&&closed_checked==4&&sounds>0);
 /* Exercise 124E58's distinct producer through the same native cylinders,
  * pair ledger and registered MD0 body. These are component pose inputs. */
 memcpy(e,ready,bytes);memset(body->bytes+0x60,0,4);
 memcpy(e+0x2f4,&(uint32_t){0x00011500},4);memcpy(e+0x3ac,&(uint16_t){0x840},2);
 memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
 memcpy(init->enemies+0x514,&(uint32_t){2},4);
 memcpy(p+0x2f4,&(uint32_t){0x00012000},4);memcpy(p+0x5e8,&(uint32_t){114},4);
 memcpy(matrix+12,center,12);matrix[13]-=.9f;matrix[14]-=.5f;
 memcpy(p+0x80,matrix,64);memcpy(player.view.alias_f0,matrix+12,12);
 p[0x1684]=1;p[0x3ac]=1;
 for(unsigned side=0;side<2;++side){
  memcpy(p+0x1660+side*4,&(uint32_t){0x16},4);memcpy(p+0x1668+side*4,&(uint32_t){50},4);
  memcpy(p+0x1670+side*4,&(uint32_t){0x22},4);
 }
 CHECK(!gh_player_attack_hitarea_0010a438(&player.view,give,&pc)&&
  !gh_collision_pairs_step_002b9d58(bindings->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_frame_counter_advance(bindings->entry.work));
 ledger=(gh_hitarea_frame){0};
 CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,bindings->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player.view&&
  word(body->bytes+0x44)==0x0022000a&&!word(body->bytes+0x40)&&
  word(body->bytes+0x4c)==50&&word(body->bytes+0x60)==3);
 memcpy(published,body->bytes,sizeof(published));memcpy(ready,e,bytes);
 for(unsigned trial=0;trial<11;++trial){
  memcpy(e,ready,bytes);memcpy(body->bytes,published,sizeof(published));
  const gh_actor_motion_bindings previous=enemy->motion.motion.b;
  if(trial==0)body->bytes[0x4c]++;
  if(trial==1)body->bytes[0x44]++;
  if(trial==2)body->bytes[0x40]++;
  if(trial==3)body->bytes[0x60]=1;
  if(trial==4)p[0x166c]++;
  if(trial==5)enemy->motion.motion.b.resource++;
  if(trial==6)e[0x3ac]|=8;
  if(trial==7)e[0x54a]=50;
  if(trial==8)e[0x17ba]=2;
  if(trial==9)e[0x3ad]|=1;
  gh_game_mt_seed_0030f2b0(&init->random,7);gh_game_mt expected=init->random;
  uint32_t draw;uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));memcpy(before,e,bytes);
  gh_enemy202_hit_call hit={0};
  const gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,enemy,&player.view,1,&pc);
  enemy->motion.motion.b=previous;if(trial==4)p[0x166c]--;
  if(trial<10){
   CHECK(result&&pc==(trial<6?0x20a178:0x20a394)&&!hit.phase&&!memcmp(before,e,bytes)&&
    !memcmp(heat,init->heat,sizeof(heat))&&!memcmp(&expected,&init->random,sizeof(expected)));
   continue;
  }
  if(result)fprintf(stderr,"Give22 result %d pc %08X phase %u\n",result,pc,hit.phase);
  CHECK(!result&&!pc&&hit.phase==5&&hit.reacted&&hit.effect==0x22&&word(e+0x2f4)==1&&
   word(e+0x17ac)==74&&word(e+0x17b4)==50&&(word(e+0x548)>>16)==24&&
   word(e+0x54c)==0x40400000&&e[0x17bf]==before[0x17bf]&&!memcmp(heat,init->heat,sizeof(heat)));
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player.view,1,&pc)&&!pc&&
   (word(e+0x548)>>16)==24&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const uint32_t stun=word(e+0x5b4)+(15u<<(draw&1));
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!pc&&word(e+0x5b4)==stun&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  hit.phase=9;
  for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player.view,&pc)&&!pc&&hit.phase==10&&
   !hit.impact.bank&&hit.impact.index==0xc&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 puts("PASS R103 command7 Give22 native collision, HP74 to 24, no Heat, CAC8 draw, stun, manager CORE0:C and ten refusals");
 bindings->entry.work->phase569=saved_phase;
 CHECK(!gh_actor_model_release(&pl_model));free(pl);
 puts("PASS original skill37 MTB3/SEQ .5 clock: samples12.5/14 repeat at3 canonical collision ticks, cooldown2/1 refuses, sample14.5 closes, both Take invocations idempotent");
 for(unsigned i=0;i<5;++i){int present;
  CHECK(!gh_hitarea_object_set_active_001fd668(give+i,0,&pc)&&
   !gh_hitarea_object_clear_shapes_001fd580(give+i,&present,&pc)&&
   !gh_hitarea_object_release_empty_001fe278(give+i,&pc));}
 CHECK(!gh_hitarea_forget_actor_native(init,&player.view));
 memcpy(e,saved,bytes);memcpy(body->bytes,old_body,sizeof(old_body));
 init->hitarea_native->last_hit_actors[body->index]=old_source;
 CHECK(!gh_hitarea_object_set_active_001fd668(body,!!(old_shape_flags&2),&pc));
 memcpy(init->heat,old_heat,sizeof(old_heat));memcpy(init->enemies,old_manager,sizeof(old_manager));
 memcpy(bindings->entry.save.bytes,old_save,sizeof(old_save));init->random=old_random;
 memcpy((uint8_t*)bindings->entry.work+0x210,&old_clock,4);memcpy((uint8_t*)bindings->entry.work+0xac,&old_ac,4);memcpy((uint8_t*)bindings->entry.work+0xb0,&old_b0,4);
 free(saved);free(ready);free(before);
 puts("PASS actual R103 EMS stamp2 MD0 skill37 Give19/10/0:10 native collision -> 20A178 HP74to64 0101p0, twoMT/Heat2/cooldown3, idempotence and five unconsumed source/packet refusals");
 return 0;
}
