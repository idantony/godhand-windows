/* Called only after the real OM307 collision ledger and Take selected A01. */
typedef struct {gh_enemy_actor *enemy;unsigned attempts,accepted,pause,sequence;} om307_fall_sound_fixture;
static gh_actor_motion_status om307_fall_sound(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 om307_fall_sound_fixture *f=opaque;const uint8_t *p=f->enemy->entry.object.view.bytes;
 const gh_actor_motion *motion=&f->enemy->motion.motion;const uint8_t *resource=f->enemy->entry.resource.bytes;
 if(r->model==&f->enemy->entry.initialize.model.model&&r->actor==&f->enemy->entry.initialize.model.model.root&&r->sequence_owner==motion&&
    !r->bank&&r->program==0xb4&&!r->part&&!r->other_actor&&!r->argument7&&!r->argument8&&
    motion->motion.bytes==resource&&
    ((word(p+0x2f4)==0x00030a01u&&!word(p+0x430)&&motion->motion.offset==word(resource+0xb54)&&motion->sequence_offset==word(resource+0xb58))||
     (word(p+0x2f4)==0x00030801u&&word(p+0x430)==0x3f800000u&&motion->motion.offset==word(resource+0xa70)&&motion->sequence_offset==word(resource+0xa74)))){
  ++f->sequence;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
 }
 if(r->model!=&f->enemy->entry.initialize.model.model||r->actor!=&f->enemy->entry.object.view||r->bank!=1||
    (r->program!=(int16_t)death_half(p+0x424)&&r->program!=(int16_t)(death_half(p+0x424)+8))){fprintf(stderr,"OM307_SEQ_SOUND bank%d program%d part%u args%u/%u state%08X frame%08X\n",r->bank,r->program,r->part!=NULL,r->argument7,r->argument8,word(p+0x2f4),word(p+0x430));*pc=0x2cba48;return GH_ACTOR_MOTION_ARGUMENT;}
 ++f->attempts;if(f->pause){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 ++f->accepted;*pc=0;*handle=1;return GH_ACTOR_MOTION_OK;
}
static int check_registered_md2_om307_fall(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_bundle *room_bundle,gh_disc *disc,unsigned seed)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=entry->b.init;uint8_t *p=entry->object.view.bytes;
 const size_t bytes=entry->object.view.size;uint8_t *saved=malloc(bytes),*before=malloc(bytes),*parts=malloc(0x220u*model->parts_allocated);CHECK(saved&&before&&parts);
 memcpy(saved,p,bytes);for(unsigned i=0;i<model->parts_allocated;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_actor_motion original=*motion;const gh_actor_model old_model=*model;const gh_object_view resource=entry->resource;
 const gh_game_mt random=init->random;const gh_boot_work work=*entry->b.work;uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 const uint8_t wait=init->enemies[0x53e];gh_game_camera *active=init->active_camera;const gh_game_camera identity=init->camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 float eye[4]={3,4,23,1},target[4]={3,4,26,1};memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};gh_bundle_entry pfd;gh_scene_nearcheck navigation={0};
 CHECK(!gh_bundle_find(room_bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&navigation,&pfd));
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,room_bundle));
 gh_effect_create_bindings effect={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
  .work=entry->b.work,.random=&init->random,.atan_coeff=enemy->b.atan_coeff};
 effect.storage.actor_match=gh_effect_create_actor_match;effect.storage.context=effects;
 gh_game_effects *old_entry_effects=entry->b.effects,*old_actor_effects=enemy->b.entry.effects;
 entry->b.effects=effects;enemy->b.entry.effects=effects;
 original_motion_release_fixture release={&effect,&entry->object.view,0,0,0};motion->b.effect=original_motion_release;motion->b.context=&release;
 om307_fall_sound_fixture cue={.enemy=enemy,.pause=1};motion->b.sound=om307_fall_sound;motion->b.sound_context=&cue;
 memset(init->heat,0,sizeof(init->heat));gh_game_mt_seed_0030f2b0(&init->random,seed);
 if(seed==13)entry->b.work->room=0x200;
 memcpy(entry->object.view.alias_f0,(float[3]){3,0,23},12);memcpy(p+0x490,entry->object.view.alias_f0,12);memcpy(p+0xb0,entry->object.view.alias_f0,12);
 const unsigned hp=death_half(p+0x54a);CHECK(hp<=1&&word(p+0x2f4)==0x0a01&&gh_enemy_registered_om307_take(enemy));
 for(unsigned bad=0;bad<10;bad++){
  memcpy(before,p,bytes);const gh_actor_motion bound=*motion;const gh_game_mt mt=init->random;
  if(bad==0)entry->published=0;if(bad==1)entry->resource.source.generation++;
  if(bad==2)motion->b.resource_bytes--;if(bad==3)memcpy(p+0x54a,&(uint16_t){0xffff},2);
  if(bad==4)memcpy(p+0x17b4,&(uint32_t){9},4);if(bad==5)p[0x2f7]=1;
  if(bad==6)memcpy(p+0x6ec,&(uint32_t){1},4);if(bad==7)init->heat[0x10]=1;
  if(bad==8)model->motion_owner=NULL;if(bad==9)motion->b.borrowed_resource_handle=1;
  gh_enemy202_move denied={.stage=8};gh_actor_motion_status status=gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size);
  if(!status||denied.frontier!=(bad?0x24c0f0u:0u)||cue.attempts)fprintf(stderr,"OM307_DEAD_DENY bad%u status%u pc%08X cue%u MT%u/%u\n",bad,status,denied.frontier,cue.attempts,init->random.index,mt.index);
  CHECK(status&&denied.frontier==(bad?0x24c0f0u:0u)&&!cue.attempts&&!memcmp(&mt,&init->random,sizeof(mt)));
  memcpy(p,before,bytes);*motion=bound;model->motion_owner=motion;entry->resource=resource;entry->published=1;init->heat[0x10]=0;
 }
 unsigned frames=0,landed=0,finished=0;gh_game_mt expected=init->random;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 do{
  gh_enemy202_move move={.stage=8,.impact_bindings=effect};CHECK(!gh_enemy202_move_bind_navigation(&move,&navigation)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(!frames){
   fprintf(stderr,"OM307_DEAD_BIND status%u pc%08X phase%u state%08X MT%u/%u\n",status,move.frontier,move.state1_phase,word(p+0x2f4),init->random.index,expected.index);
   CHECK(status&&move.frontier==0x2cba48&&move.substate67_motion.complete&&move.substate67_motion.release_previous&&
    move.substate67_motion.motion_offset==word(resource.bytes+0xb4c)&&move.substate67_motion.candidate_offset==word(resource.bytes+0xb50)&&
    !move.substate67_motion.start_frame_bits&&move.substate67_motion.blend_frames==3&&move.substate67_motion.flags==((draw&1)?2u:0u)&&
    cue.attempts==1&&!cue.accepted&&!memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(before,p,bytes);CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x2cba48&&
    !memcmp(before,p,bytes)&&!memcmp(&expected,&init->random,sizeof(expected))&&cue.attempts==2);
   entry->resource.source.generation++;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x255eb0&&
    !memcmp(before,p,bytes)&&!memcmp(&expected,&init->random,sizeof(expected))&&cue.attempts==2);
   entry->resource=resource;
   cue.pause=0;status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  }
  if(status)fprintf(stderr,"OM307_DEAD_MOVE frame%u status%u pc%08X cursor%u state%08X row%X flags%X\n",frames,status,move.frontier,move.state1_phase,word(p+0x2f4),move.reaction_resource_offset,death_half(p+0x434));
  CHECK(!status&&move.original_returned);
  if(death_half(p+0x2f4)==0x0801&&!landed){
   landed=1;CHECK(p[0x2f6]==2&&motion->motion.offset==word(resource.bytes+0xb54));
   const gh_actor_motion landed_motion=*motion;memcpy(before,p,bytes);
   motion->motion.offset=word(resource.bytes+0xb4c);gh_enemy202_move denied={.stage=8};
   CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size)&&denied.frontier==0x24c0f0&&
    !memcmp(before,p,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
   *motion=landed_motion;
  }
  if(move.reaction_resource_offset==0xa70){CHECK(!gh_game_mt_next_0030f348(&expected,&draw));CHECK(motion->motion.offset==word(resource.bytes+0xa70));}
  CHECK(death_half(p+0x54a)==hp&&!memcmp(&expected,&init->random,sizeof(expected)));
  finished=p[0x2f4]==2||death_half(p+0x2f4)==0x0d01;CHECK(++frames<240);CHECK(!gh_frame_counter_advance(entry->b.work));
 }while(!finished);
 CHECK(landed&&cue.accepted==1&&cue.sequence==2&&word(p+0x2f4)==(hp?0x0d01u:0x0102u));
 fprintf(stderr,"OM307_DEAD_COMPLETE seed%u room%X HP%u frames%u MT%u state%08X\n",seed,entry->b.work->room,hp,frames,init->random.index,word(p+0x2f4));
 memcpy(p,saved,bytes);for(unsigned i=0;i<model->parts_allocated;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 *motion=original;*model=old_model;entry->resource=resource;init->random=random;*entry->b.work=work;memcpy(init->heat,heat,sizeof(heat));init->enemies[0x53e]=wait;init->active_camera=active;init->camera=identity;
 entry->b.effects=old_entry_effects;enemy->b.entry.effects=old_actor_effects;free(emit);free(esp);free(effects);free(core);
 free(parts);free(before);free(saved);puts("PASS real OM307 lethal Take -> registered MD2 A01 B4C/B54/A70 full native Move, exact mirror MT, sound pause/retry, floor/turn/root and ten ownership/domain rejects");return 0;
}
