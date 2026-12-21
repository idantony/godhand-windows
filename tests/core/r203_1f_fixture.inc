#include "game_hitarea_internal.h"
#include "game_enemy_damage.h"

/* Reuse a real C1 and the registered EMS body. Feed the same Give07 to
 * a survivor and a lethal receiver, and keep a malformed contact as control. */
static void r203_square_cases(gh_enemy_actor *enemy,gh_title_player_view *player)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 gh_game_init_state *init=entry->b.init;
 uint8_t *p=entry->object.view.bytes,*saved=malloc(entry->object.view.size);
 uint8_t take[0x64],heat[sizeof(init->heat)];
 C(saved&&body->size>=sizeof(take)&&init->hitarea_native);
 const gh_game_mt before=init->random;
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*prior=*source;
 const uint32_t action=word(player->bytes+0x2f4),kind=word(player->bytes+0x2fe);
 memcpy(saved,p,entry->object.view.size);memcpy(take,body->bytes,sizeof(take));memcpy(heat,init->heat,sizeof(heat));
 put(player->bytes+0x2fe,(kind&0xffff0000u)|0x100u);put(player->bytes+0x2f4,0x10b00);*source=player;
 put(body->bytes+0x40,0);put(body->bytes+0x44,0x70064);put(body->bytes+0x4c,3);put(body->bytes+0x60,3);
 for(unsigned trial=0;trial<4;trial++){
  memcpy(p,saved,entry->object.view.size);memcpy(init->heat,heat,sizeof(heat));
  const unsigned hp=trial==2?861:1;
  put(p+0x548,hp<<16|861);put(p+0x54c,0);put(p+0x5a8,0x3f800000);put(p+0x760,0);
  put(p+0x16d0,0x24200002);put(p+0x16d4,0x08001400);
  put(p+0x5b4,0);p[0x17bf]=0;p[0x17c1]=0;
  gh_game_mt_seed_0030f2b0(&init->random,10);
  gh_game_mt expected=init->random;
  gh_enemy202_hit_call hit={0};uint32_t pc=0;
  if(trial==0)p[0x17b9]=1;
  if(trial==1)put(body->bytes+0x4c,4);
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,1,&pc);
  if(trial<2){
   C(status&&pc==0x20a178&&!hit.phase&&word(p+0x548)==(hp<<16|861)&&
     !memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(heat,init->heat,sizeof(heat)));
   put(body->bytes+0x4c,3);continue;
  }
  C(!status&&hit.phase==5&&hit.reacted&&word(p+0x17ac)==hp&&word(p+0x17b4)==3&&
    word(p+0x548)==(trial==2?(858u<<16|861u):861u)&&word(p+0x2f4)==(trial==2?1u:2u));
  if(trial==2){
   uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&31)!=3);
   C(!gh_game_mt_next_0030f348(&expected,&draw)&&p[0x17bf]==1);
  }
  C(!memcmp(&init->random,&expected,sizeof(expected)));
  C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==10&&word(p+0x5b8)==0x42b40000);
  const gh_actor_motion_bindings *binding=&enemy->motion.motion.b;
  C(gh_actor_motion_r203_em0b_binding(binding)&&gh_actor_motion_r203_em0b_owner(binding)==(trial==2));
  const size_t first=trial==2?0x9b0u:0xaccu;
  const unsigned blend=trial==2?2u:5u;
  for(unsigned i=0;i<(trial==2?3u:2u);i++){
   const uint8_t *row=binding->resource+first+8*i;
   C(gh_actor_motion_parameters_supported(binding,word(row),word(row+4),0,blend,0));
   C(!gh_actor_motion_parameters_supported(binding,word(row),word(row+4),0,blend,2));
   C(!gh_actor_motion_parameters_supported(binding,word(row),word(row+4),0,7-blend,0));
   C(!gh_actor_motion_parameters_supported(binding,word(row),word(row+4)+4,0,blend,0));
  }
  hit.phase=9;
  C(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10);
 }
 memcpy(p,saved,entry->object.view.size);free(saved);
 memcpy(body->bytes,take,sizeof(take));memcpy(init->heat,heat,sizeof(heat));init->random=before;
 put(player->bytes+0x2fe,kind);put(player->bytes+0x2f4,action);*source=prior;
}

/* Enter the original 225E30 component with an actual R203 EMS/MD2 owner.
 * With the original impact factory unbound this fixture deliberately stops: no
 * effect or sound is accepted synthetically beyond the real first-frame queue. */
static void verify_r203_far_attack(gh_enemy_ems*owner,const gh_enemy_actor_bindings*b,
 const gh_bundle*room,const void*elf,size_t elf_bytes)
{
 gh_game_init_state*init=b->entry.init;gh_boot_work*work=b->entry.work;uint32_t handle=0,pc=0;
 gh_game_title_player*object=NULL;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(init,0,&object)&&object&&
   !gh_enemy_ems_handle_for_actor(owner,object,&handle)&&handle&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor*e=live.enemy202;gh_actor_motion*m=&e->motion.motion;uint8_t*p=object->view.bytes;
 C(gh_actor_motion_r203_em0b_owner(&m->b));
 gh_game_title_player player={0};int present;C(!gh_game_player_construct_00312f00(&player,b->entry.pools,work,&present)&&present);
 const int16_t hp=100;memcpy(player.view.bytes+0x54a,&hp,2);const float xyz[]={20,0,-20};
 memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,xyz,12);
 gh_scene_nearcheck nav={0};gh_bundle_entry pfd;gh_scene_at_manager areas={0};
 C(!gh_bundle_find(room,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&
   !gh_scene_at_initialize_units_002c0f90(&areas,room,b->entry.room_heap,0x203,1));
 gh_game_pl_camera camera={0};gh_game_camera*prior=init->active_camera;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;memcpy(camera.fields+0x200,xyz,12);memcpy(camera.fields+0x210,xyz,12);
 const gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 gh_motion_sound_consumer old_sound=m->b.sound;void*old_context=m->b.sound_context;
 gh_motion_effect_consumer old_effect=m->b.effect;void*old_effect_context=m->b.context;
 gh_game_effects*effects=b->entry.effects;
 const gh_effect_release_bindings release={.effects=effects,.esp=effects->esp_storage,.esp_bytes=effects->esp_storage_bytes,
  .emitters=effects->emitter_storage,.emitter_bytes=effects->emitter_storage_bytes};
 m->b.effect=stage2_release_weapon_effect;m->b.context=(void*)&release;
 m->b.sound=NULL;m->b.sound_context=NULL;gh_game_mt saved_mt=init->random;
 const uint16_t old_heat=(uint16_t)(b->entry.save.bytes[0x1c]|(unsigned)b->entry.save.bytes[0x1d]<<8);
 const unsigned heat_values[]={0,1000,3000,4000},waits[]={33,35,39,44};
 const uint8_t mirror_values[]={0,1,255};
 /* Range is squared at 12A578. At one unit a low bit chooses the
  * short pair. At two units the third row consumes no random word. */
 for(unsigned high=0;high<2;high++)for(unsigned choice=0;choice<3;choice++){
  const unsigned heat=high?4000:0;
  b->entry.save.bytes[0x1c]=(uint8_t)heat;b->entry.save.bytes[0x1d]=(uint8_t)(heat>>8);
  const uint16_t rows[]={0x1db4,0x1dfc,0x1e08},gives[]={0x3e,0x37,0x3c};
  const unsigned times[][3]={{18,30,33},{25,40,45}};
  const size_t row=rows[choice];
  unsigned seed=0;uint32_t draw=0;gh_game_mt expected={0};
  do{gh_game_mt_seed_0030f2b0(&expected,++seed);C(!gh_game_mt_next_0030f348(&expected,&draw));}
  while((draw&1u)!=(choice&1u));
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  if(choice==2)expected=init->random;
  float target[3];memcpy(target,object->view.alias_f0,12);target[2]+=choice==2?2.0f:1.0f;
  memcpy(player.view.alias_f0,target,12);memcpy(player.view.bytes+0x630,target,12);
  put(p+0x2f4,0x1500);p[0x17c3]=(uint8_t)high;put(p+0x16d0,word(p+0x16d0)&~0x20000000u);
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&
   !gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  const gh_motion_ik_globals*ik=m->b.ik_globals;m->b.ik_globals=NULL;
  for(unsigned attempt=0;attempt<2;attempt++){
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes);
   /* Missing IK rejects Open before it can publish the new call. */
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x156d70&&
     !move.substate67_motion.active&&move.reaction_resource_offset==row&&
     word(p+0x5f0)==times[high][choice]&&word(p+0x5f4)==(choice==1)&&!memcmp(&init->random,&expected,sizeof(expected)));
   for(unsigned o=0x1870;o<=0x1884;o+=0x14)
    C(!word(p+o)&&word(p+o+4)==(choice==1?10u:20u)&&word(p+o+8)==gives[choice]&&!word(p+o+12)&&(word(p+o+16)&0xffffu)==0x111);
  }
  m->b.ik_globals=ik;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes);
  if(status&&move.frontier!=0x306528)fprintf(stderr,"R203 melee choice %u heat %u status %d frontier %x\n",choice,heat,status,move.frontier);
  C((choice==2?(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306528):
       (!status&&move.original_returned))&&
    word(p+0x2f4)==0x11500&&word(p+0x5f0)==times[high][choice]-1&&m->original_call.complete&&
    m->original_call.motion_offset==word(m->b.resource+row)&&m->original_call.release_previous&&
    m->original_call.flags==2*high&&m->original_call.blend_frames==10&&
    m->original_call.candidate_offset==word(m->b.resource+row+(high?8:4))&&
    !memcmp(&init->random,&expected,sizeof(expected)));
 }
 memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,xyz,12);
 unsigned checked=0;
 for(unsigned rank=0;rank<4;rank++)for(unsigned odd=0;odd<(rank?2u:1u);odd++)for(unsigned mirror=0;mirror<3;mirror++){
  const unsigned heat=heat_values[rank];b->entry.save.bytes[0x1c]=(uint8_t)heat;b->entry.save.bytes[0x1d]=(uint8_t)(heat>>8);
  uint32_t draw=0;unsigned seed=0;gh_game_mt expected;
  do{gh_game_mt_seed_0030f2b0(&expected,++seed);C(!gh_game_mt_next_0030f348(&expected,&draw));}while((draw&1u)!=odd);
  gh_game_mt_seed_0030f2b0(&init->random,seed);if(!rank)expected=init->random;
  put(p+0x2f4,0x1f00);p[0x17c3]=mirror_values[mirror];
  put(p+0x16d0,word(p+0x16d0)&~0x20000000u);put(p+0x5f0,0x12345678);put(p+0x5fc,1);put(p+0x5f8,99);
  const size_t row=odd?0x1df0:0x1de4,seq=row+(rank==3?8:4);const uint16_t flags=mirror?2:0;
  /* The two charge exits are single pairs, independent of Heat. */
  for(unsigned finish=0;finish<2;finish++){
   const size_t own=finish?0x1e2c:0x96c,other=finish?0x96c:0x1e2c;
   put(p+0x2f4,finish?0x61b00:0x41b00);
   const uint32_t mtb=word(m->b.resource+own),candidate=word(m->b.resource+own+4);
   C(gh_actor_motion_parameters_supported(&m->b,mtb,candidate,0,3,flags));
   C(!gh_actor_motion_parameters_supported(&m->b,mtb,candidate,0,3,flags^2u));
   C(!gh_actor_motion_parameters_supported(&m->b,mtb,candidate,0,10,flags));
   C(!gh_actor_motion_parameters_supported(&m->b,mtb,word(m->b.resource+other+4),0,3,flags));
   C(!gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+other),candidate,0,3,flags));
  }
  /* Both actual heat SEQs, including 1B's shared mirror certificate. */
  for(unsigned action=0;action<3;action++){
   put(p+0x2f4,action==2?0x21b00:action?0x1b00:0x1f00);
   const size_t r=action==2?0x1e20:action?0x1e14:row;
   const uint32_t blend=action?3:10;
   if(action){
    size_t other=action==2?0x1e14:0x1e20;
    C(!gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+other),word(m->b.resource+other+4),0,blend,flags));
   }
   C(gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+r),word(m->b.resource+r+4),0,blend,flags)&&
     gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+r),word(m->b.resource+r+8),0,blend,flags));
   C(!gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+r),word(m->b.resource+r+4),0,blend,flags^2u)&&
     !gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+r),word(m->b.resource+r+4),0,blend+1,flags)&&
     !gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+r),word(m->b.resource+r+4),0x3f800000,blend,flags)&&
     !gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+r),word(m->b.resource+0x82c),0,blend,flags));
  }
  put(p+0x2f4,0x1f00);
  const uint32_t placement=e->entry.request.flags;e->entry.request.flags^=8;
  C(!gh_actor_motion_r203_em0b_owner(&m->b));e->entry.request.flags=placement;
  const uint8_t*resource=m->b.resource;m->b.resource=resource+16;C(!gh_actor_motion_r203_em0b_owner(&m->b));m->b.resource=resource;
  const uint16_t stamp=(uint16_t)(word(p+0x640)&0xffffu);p[0x640]=1;C(!gh_actor_motion_r203_em0b_owner(&m->b));p[0x640]=(uint8_t)stamp;
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  const gh_motion_ik_globals*old_ik=m->b.ik_globals;m->b.ik_globals=NULL;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes);
  C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x156d70&&word(p+0x2f4)==0x1f00&&
    word(p+0x5f0)==0x12345678&&!memcmp(&expected,&init->random,sizeof(expected)));
  const uint32_t pending_length=word(p+0x5f4);
  C(gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==0x156d70&&word(p+0x5f4)==pending_length&&!memcmp(&expected,&init->random,sizeof(expected)));
  m->b.ik_globals=old_ik;
  status=gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes);
  if(status!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x306528)fprintf(stderr,"R203 1F first rank%u odd%u mirror%u e%d pc%X state%X sub%u\n",rank,odd,mirror,status,move.frontier,word(p+0x2f4),move.substate67_stage);
  C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306528&&!move.original_returned&&
    word(p+0x2f4)==0x11f00&&word(p+0x5f0)==waits[rank]-1&&
    word(p+0x5f4)==(odd?102u:44u)&&!word(p+0x5f8)&&!word(p+0x5fc)&&!p[0x1864]&&p[0x186a]==2&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  const gh_actor_motion_invocation*call=&m->original_call;
  C(call->complete&&call->release_previous&&call->model==m->b.model&&call->resource==m->b.resource&&
    !call->start_frame_bits&&call->blend_frames==10&&call->flags==flags&&
    call->motion_offset==word(m->b.resource+row)&&call->candidate_offset==word(m->b.resource+seq));
  for(unsigned o=0x1870;o<=0x1884;o+=0x14)C(!word(p+o)&&word(p+o+4)==40&&word(p+o+8)==0x3e&&!word(p+o+12)&&(word(p+o+16)&0xffffu)==0x111);
  /* 14FB48 sees the actual frame-zero EST63 request, not an empty queue. */
  C((word(p+0x3ae)&0xffffu)==1&&p[0x3b0]==0x63&&
    p[0x3b1]==(odd?(rank==3?4u:3u):(rank==3?2u:1u))&&
    !word(p+0x3b4)&&p[0x3b8]==0xff&&p[0x3b9]==7&&
    !word(p+0x41c)&&!m->step_stage&&!m->sequence_stage&&!m->sequence_pending);
  uint8_t*snapshot=malloc(object->view.size);C(snapshot);memcpy(snapshot,p,object->view.size);
  C(gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306528&&
    !memcmp(snapshot,p,object->view.size)&&!memcmp(&expected,&init->random,sizeof(expected)));free(snapshot);
  ++checked;
 }
 b->entry.save.bytes[0x1c]=(uint8_t)old_heat;b->entry.save.bytes[0x1d]=(uint8_t)(old_heat>>8);
 init->random=saved_mt;m->b.sound=old_sound;m->b.sound_context=old_context;m->b.effect=old_effect;m->b.context=old_effect_context;
 init->active_camera=prior;C(!gh_scene_at_quit_002c1270(&areas,&pc));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
 C(checked==21);puts("PASS R203 trueEM06 1F 21 heat/MT/mirror entries, 1B shared C1 domain, fullMove to authentic EST63 queue/missingfactory retry");
}
