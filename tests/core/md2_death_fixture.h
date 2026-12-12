#include "selected_currency_drop_fixture.inc"
typedef struct {const gh_actor_model *model;const gh_title_player_view *actor;unsigned calls;} md2_death_sound_probe;
static gh_actor_motion_status md2_death_sound(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 md2_death_sound_probe *p=context;*handle=0;*frontier=0x2cba48;
 if(request->model!=p->model||request->actor!=p->actor||request->bank!=1||
    request->program!=(int16_t)(death_half(p->actor->bytes+0x424)+8u)||request->part||
    request->other_actor||request->argument7||request->argument8)return GH_ACTOR_MOTION_ARGUMENT;
 ++p->calls;
 fprintf(stderr,"MD2_DEATH_SOUND bank%u program%d part_present%u call%u\n",
  (unsigned)request->bank,(int)request->program,(unsigned)(request->part!=NULL),p->calls);
 return GH_ACTOR_MOTION_CALLEE; /* Test refusal; real sound service not exercised. */
}
static int check_md2_death_leaves(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size)
{
 CHECK(!check_selected_currency_drop(enemy));
 gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *motion=&enemy->motion.motion;
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *p=entry->object.view.bytes;
 const size_t bytes=entry->object.view.size,part_bytes=(size_t)model->part_count*0x220;
 uint8_t *original=malloc(bytes),*bound=malloc(bytes),*parts=malloc(part_bytes),*bound_parts=malloc(part_bytes);
 CHECK(original&&bound&&parts&&bound_parts);memcpy(original,p,bytes);
 const gh_actor_motion factory_motion=*motion;const gh_actor_model factory_model=*model;
 const gh_game_mt original_random=entry->b.init->random;const uint8_t manager=entry->b.init->enemies[0x53e];
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+(size_t)i*0x220,model->parts[i].bytes,0x220);
 r102_square_stun_probe release={model,&entry->object.view,0,0};
 md2_death_sound_probe cue={model,&entry->object.view,0};
 motion->b.effect=r102_square_stun_effect;motion->b.context=&release;
 motion->b.sound=md2_death_sound;motion->b.sound_context=&cue;
 gh_actor_motion_call prior={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&prior,motion,&motion->b,
   word(entry->resource.bytes+0xbd8),word(entry->resource.bytes+0xbdc),0,0,0,1)&&
  !gh_actor_motion_call_step_002a8578(&prior)&&prior.complete&&motion->original_call.complete);
 memcpy(bound,p,bytes);const gh_actor_motion prior_motion=*motion;const gh_actor_model prior_model=*model;
 for(unsigned i=0;i<model->part_count;++i)memcpy(bound_parts+(size_t)i*0x220,model->parts[i].bytes,0x220);
 for(unsigned phase=0;phase<2;++phase)for(unsigned choice=0;choice<2;++choice){
  memcpy(p,bound,bytes);*model=prior_model;*motion=prior_motion;
  for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,bound_parts+(size_t)i*0x220,0x220);
  gh_game_mt expected;uint32_t seed,draw=0;
  for(seed=1;seed<4096;++seed){gh_game_mt_seed_0030f2b0(&expected,seed);
   if(phase)break;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if((draw&1u)==choice)break;}
  CHECK(seed<4096);gh_game_mt_seed_0030f2b0(&entry->b.init->random,seed);
  memcpy(p+0x2f4,&(uint32_t){2u|(phase<<8)},4);memset(p+0x54a,0,2);
  memcpy(p+0x3ac,&(uint16_t){phase&&choice?0x200:0},2);p[0x17c3]=0;
  memset(p+0x16d0,0,8);entry->b.init->enemies[0x53e]=0;
  const uint32_t state=word(p+0x2f4),hp=word(p+0x548),flags=word(p+0x1644);cue.calls=0;
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x25e600,.pending_ai_pc=0x25e600};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  const unsigned row=phase?(choice?0xb44:0xb3c):(choice?0xacc:0xad4);
  fprintf(stderr,"MD2_DEATH_LEAF phase%u choice%u status%u pc%08X cursor%u row%zX expected%X\n",
   phase,choice,status,move.frontier,move.death_phase,(size_t)move.reaction_resource_offset,row);
  CHECK(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48&&move.death_phase==4&&
   move.pending_ai_pc==(phase?0x25ed00u:0x25e790u)&&move.reaction_resource_offset==row&&
   move.substate67_motion.complete&&move.substate67_motion.release_previous==1&&
   !move.substate67_motion.start_frame_bits&&move.substate67_motion.blend_frames==5&&!move.substate67_motion.flags&&
   motion->motion.offset==word(entry->resource.bytes+row)&&motion->sequence_offset==word(entry->resource.bytes+row+4)&&
   word(p+0x2f4)==state&&word(p+0x548)==hp&&word(p+0x1644)==flags&&cue.calls==1&&
   !memcmp(&expected,&entry->b.init->random,sizeof(expected)));
  const size_t offset=motion->motion.offset;const unsigned cleanups=release.effects;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)==status&&
   move.death_phase==4&&cue.calls==2&&release.effects==cleanups&&motion->motion.offset==offset&&
   word(p+0x2f4)==state&&word(p+0x548)==hp&&!memcmp(&expected,&entry->b.init->random,sizeof(expected)));
 }
 /* The next manager/transform service remains a real boundary after bind. */
 memcpy(p,bound,bytes);*model=prior_model;*motion=prior_motion;
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,bound_parts+(size_t)i*0x220,0x220);
 memcpy(p+0x2f4,&(uint32_t){2},4);memset(p+0x54a,0,2);memset(p+0x16d0,0,8);
 entry->b.init->enemies[0x53e]=1;entry->b.init->random=original_random;
 gh_game_mt manager_random=original_random;uint32_t manager_draw;
 CHECK(!gh_game_mt_next_0030f348(&manager_random,&manager_draw));cue.calls=0;
 gh_enemy202_move manager_move={.stage=8,.dispatch_pc=0x25e600};
 CHECK(gh_enemy202_move_00208be0(&manager_move,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
  manager_move.frontier==0x25fe30&&manager_move.death_phase==3&&manager_move.substate67_motion.complete&&
  !cue.calls&&entry->b.init->enemies[0x53e]==1&&!memcmp(&manager_random,&entry->b.init->random,sizeof(manager_random)));
 CHECK(gh_enemy202_move_00208be0(&manager_move,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
  manager_move.frontier==0x25fe30&&!cue.calls&&entry->b.init->enemies[0x53e]==1&&
  !memcmp(&manager_random,&entry->b.init->random,sizeof(manager_random)));
 for(unsigned bad=0;bad<10;++bad){
  memcpy(p,bound,bytes);*model=prior_model;*motion=prior_motion;entry->b.init->random=original_random;
  memcpy(p+0x2f4,&(uint32_t){2},4);memset(p+0x54a,0,2);
  if(bad==0)model->native_identity=NULL;if(bad==1)motion->b.resource_bytes--;
  if(bad==2)model->script.bytes++;if(bad==3)motion->original_call.complete=0;
  if(bad==4)memcpy(p+0x54a,&(uint16_t){1},2);if(bad==5)p[0x2f7]=1;
  if(bad==6)p[0x1650]=0;if(bad==7)motion->b.resource++;
  if(bad==8)motion->sequence_offset++;if(bad==9)motion->original_call.resource++;
  const uint32_t state=word(p+0x2f4),hp=word(p+0x548),flags=word(p+0x16d0);
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x25e600,.pending_ai_pc=0x25e600};cue.calls=0;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)!=GH_ACTOR_MOTION_OK&&
   !move.substate67_motion.active&&word(p+0x2f4)==state&&word(p+0x548)==hp&&word(p+0x16d0)==flags&&
   !cue.calls&&!memcmp(&original_random,&entry->b.init->random,sizeof(original_random)));
 }
 memcpy(p,original,bytes);*model=factory_model;*motion=factory_motion;
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+(size_t)i*0x220,0x220);
 entry->b.init->random=original_random;entry->b.init->enemies[0x53e]=manager;
 free(bound_parts);free(parts);free(bound);free(original);
 puts("PASS registered MD2 conditional death DTable0/1: one MT ACC/AD4, zero MT 3AC/0200 clear/set B3C/B44, actual resource C1/start0/blend5, unresolved sound retry,10 identity/status/SEQ provenance rejects and preserved manager25FE30 boundary; no claim Take reached death or key pickup");
 return 0;
}

/* Explicit component poses; never a replayed lethal carrier or key pickup. */
static int check_md2_death_fixture(const gh_enemy_actor_bindings *bindings,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_actor_bindings b=*bindings;gh_game_init_state *init=b.entry.init;
 const uint16_t room=b.entry.work->room;const gh_game_mt random=init->random;
 uint8_t saved_player[GH_TITLE_PLAYER_BYTES],saved_give[5][0x50],heat[sizeof(init->heat)];
 memcpy(saved_player,player->view.bytes,sizeof(saved_player));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<5;++i)memcpy(saved_give[i],give[i].bytes,0x50);
 b.entry.work->room=0x101;b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_size;
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);
 const gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x20a,.entry_number=7,
  .appearance=1,.flags=0x08000000,.position_xyz={0x447a0000,0,0x447a0000}};
 gh_game_title_player *actor=NULL;
 gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&actor);
 CHECK(!status&&actor==&enemy->entry.object&&gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b));
 uint8_t *e=actor->view.bytes,*p=player->view.bytes;gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t *saved=malloc(actor->view.size);CHECK(saved);memcpy(saved,e,actor->view.size);
 const gh_game_mt factory_random=init->random;
 for(unsigned back=0;back<2;++back){
  memcpy(e,saved,actor->view.size);memcpy(p,saved_player,sizeof(saved_player));init->random=factory_random;
  memcpy(e+0x2f4,&(uint32_t){0x00011500},4);memcpy(e+0x54a,&(uint16_t){1},2);
  memset(e+0x54c,0,4);memset(e+0x3ac,0,2);memset(e+0x17ca,0,2);
  memcpy(e+0x16d0,&(uint32_t){0x04a00002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  const uint8_t *node,*center;gh_collision_pair_shape shape;uint32_t pc=0;
  CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
  float xyz[3];memcpy(xyz,center,12);xyz[1]-=.75f;
  float matrix[16]={0};for(unsigned i=0;i<4;++i)matrix[i*5]=1;
  memcpy(p+0x80,matrix,64);memcpy(p+0xb0,xyz,12);memcpy(player->view.alias_f0,xyz,12);
  memset(p+0x100,0,12);p[0x3ac]=2;memcpy(p+0x1610,&(float){1},4);
  memset(p+0x5e8,0,4);memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memset(p+0x5fc,0,4);
  for(unsigned i=0;i<2;++i){memcpy(p+0x1660+4*i,&(uint32_t){1},4);
   memcpy(p+0x1668+4*i,&(uint32_t){3},4);memcpy(p+0x1670+4*i,&(uint32_t){7},4);
   memset(p+0x1678+4*i,0,4);memcpy(p+0x1680+2*i,&(uint16_t){100},2);}
  CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&
   !gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
   !gh_collision_pairs_step_002b9d58(b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,b.entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  const gh_title_player_view *source=NULL;
  fprintf(stderr,"MD2_CONTACT effect%u power%u bank%u program%u flags%u active%u\n",
   death_half(body->bytes+0x46),word(body->bytes+0x4c),word(body->bytes+0x40),death_half(body->bytes+0x44),word(body->bytes+0x60),body->bytes[0x2c]);
  CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==3&&
   !word(body->bytes+0x40)&&death_half(body->bytes+0x44)==100&&word(body->bytes+0x60)==3);
  memcpy(e+0x2f4,&(uint32_t){0x00011500},4);memcpy(e+0x54a,&(uint16_t){1},2);
  memset(e+0x54c,0,4);memset(e+0x3ac,0,2);memset(e+0x17ca,0,2);
  memcpy(e+0x16d0,&(uint32_t){0x04a00002},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
  memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memset(e+0x17b9,0,4);e[0x17bb]=e[0x17bd]=1;memset(e+0x17a4,0,8);
  memcpy(e+0x104,&(uint32_t){back?0x40490fdbu:0},4);
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;memset(init->heat+4,0,4);
  gh_enemy202_hit_call hit={0};status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc);
  /* Certify the actual published Take's damage prefix. Its subsequent
   * reaction may still stop; do not make an unsupported reaction a rule. */
  CHECK(!death_half(e+0x54a)&&word(e+0x17ac)==1&&word(e+0x17b4)==3&&
   word(body->bytes+0x4c)==3&&word(body->bytes+0x60)==3);
  CHECK(status==GH_ACTOR_MOTION_OK||pc);
  fprintf(stderr,"MD2_DEATH_TAKE back%u status%u pc%08X phase%u HP%u state%08X home%u flags%08X seq%08X\n",
   back,status,pc,hit.phase,death_half(e+0x54a),word(e+0x2f4),word(e+0x16c4),word(e+0x1644),word(e+0x434));
 }
 memcpy(e,saved,actor->view.size);
 CHECK(!check_md2_death_leaves(enemy,player,elf,elf_size));free(saved);
 CHECK(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
 b.entry.work->room=room;memcpy(player->view.bytes,saved_player,sizeof(saved_player));memcpy(init->heat,heat,sizeof(heat));
 for(unsigned i=0;i<5;++i)memcpy(give[i].bytes,saved_give[i],0x50);init->random=random;
 return 0;
}
