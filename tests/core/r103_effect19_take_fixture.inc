#include "game_player_square_attack.h"

/* arena131's registered R103 stamp2 owner, with native Give production and
 * pair/Take publication. Initial pose/contact fields are component inputs;
 * this is not an independent raw-input playback or player-motion test. */
static int check_r103_effect19_take(gh_enemy_ems *owner,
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
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES];
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 uint8_t *p=player.view.bytes;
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
