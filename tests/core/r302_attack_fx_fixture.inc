static gh_effects_frame_globals r302_attack_fx_globals;
static uint32_t r302_attack_fx_clock(void *p){return ++*(uint32_t*)p;}
static void r302_attack_fx_resume(gh_enemy202_move *move,gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_enemy_actor_bindings *b,const gh_object_opacity_environment *opacity,gh_game_effects *effects,
 uint8_t *esp,uint8_t *emit,const uint8_t *elf,size_t elf_bytes)
{
 uint8_t *p=enemy->entry.object.view.bytes;const unsigned member=move->death_effect_create.request.index;
 C(member>=0xd&&member<=0x10&&word(p+0x574)==2&&!enemy->entry.reaction_move);
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 gh_effect_create_bindings impact={.storage={.effects=effects,.esp=esp,.emitters=emit,.esp_bytes=0x100180,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects},.work=b->entry.work,.random=&b->entry.init->random,.model=model,.atan_coeff=b->atan_coeff};
 const gh_game_mt paused=b->entry.init->random;const uint32_t state=word(p+0x2f4);
 /* Exact original caller is synchronous, copied state or call cannot issue. */
 enemy->entry.reaction_move=move;C(gh_enemy_r302_attack_effect_request(model,&move->death_effect_create));
 gh_effect_create_call copy=move->death_effect_create;C(!gh_enemy_r302_attack_effect_request(model,&copy));
 copy.identity=&copy;C(gh_game_effect_create_00306528(&copy,&impact)==GH_EFFECT_UNSUPPORTED&&copy.frontier==0x303a30&&!copy.stage&&!copy.owner);
 for(unsigned bad=0;bad<11;bad++){
  gh_effect_create_call *call=&move->death_effect_create;const gh_effect_create_call correct=*call;
  const uint64_t generation=enemy->entry.resource.source.generation;const uint16_t row=move->reaction_resource_offset;
  const uint8_t phase=move->substate67_phase;const uint32_t raw574=word(p+0x574),raw734=word(p+0x734);
  if(!bad)call->request.bank=0x58;if(bad==1)call->request.index^=1;if(bad==2)call->request.selector=2;
  if(bad==3)call->request.mode=-1;if(bad==4)call->configuration_nested_flags^=0x80;
  if(bad==5)call->configuration_nested_scale^=1;if(bad==6)enemy->entry.resource.source.generation++;
  if(bad==7)move->reaction_resource_offset=0x2570;if(bad==8)move->substate67_phase^=0x10;if(bad==9)put(p+0x574,0);if(bad==10)put(p+0x734,1);
  C(!gh_enemy_r302_attack_effect_request(model,call));
  *call=correct;enemy->entry.resource.source.generation=generation;move->reaction_resource_offset=row;move->substate67_phase=phase;put(p+0x574,raw574);put(p+0x734,raw734);
 }
 enemy->entry.reaction_move=NULL;C(!gh_enemy_r302_attack_effect_request(model,&move->death_effect_create));
 C(!gh_enemy202_move_bind_impact(move,&impact));gh_actor_motion_status moved=gh_enemy202_move_00208be0(move,enemy,player,elf,elf_bytes);
 fprintf(stderr,"R302 AA:%X resume %u pc%X state%X count%u sample%X\n",member,moved,move->frontier,word(p+0x2f4),move->death_effect_create.count,word(p+0x430));
 C(!moved&&move->original_returned&&move->death_effect_create.complete&&move->death_effect_create.count==7&&word(p+0x2f4)==(state|0x10000u)&&!enemy->entry.reaction_move);
 const gh_game_mt returned_mt=b->entry.init->random;const uint64_t returned_raw=hash(p,enemy->entry.object.view.size);
 C(!gh_enemy202_move_00208be0(move,enemy,player,elf,elf_bytes)&&returned_raw==hash(p,enemy->entry.object.view.size)&&!memcmp(&returned_mt,&b->entry.init->random,sizeof(returned_mt)));
 unsigned found=0;for(unsigned slot=0;slot<256;slot++){
  gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(effects,slot,&v)||word(v.payload+0x18c)!=(member<<16|0xaau))continue;
  C(gh_effect_em03_emitter_is_bound(effects,&v)&&v.model==model&&v.actor==v.selector&&v.part==model->parts+2);found++;
  gh_effect_emitter_view bad=v;bad.serial^=1;C(!gh_effect_em03_emitter_is_bound(effects,&bad));bad=v;bad.part=NULL;C(!gh_effect_em03_emitter_is_bound(effects,&bad));
  const uint64_t gen=enemy->entry.resource.source.generation;enemy->entry.resource.source.generation++;C(!gh_effect_em03_emitter_is_bound(effects,&v));enemy->entry.resource.source.generation=gen;
 }C(found==7);
 /* Only rows with zero original28E use global MT; all other rows
  * retain their authored literal seed. The first cloth solver adds one. */
 gh_game_mt expected=paused;uint32_t draw;unsigned mt_calls=1;for(unsigned i=0;i<7;i++)if(!move->death_effect_create.est.bytes[16+i*0x2f0+0x28e])mt_calls++;for(unsigned i=0;i<mt_calls;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));fprintf(stderr,"AA MT actual%u expected%u paused%u\n",b->entry.init->random.index,expected.index,paused.index);C(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 r302_attack_fx_globals=(gh_effects_frame_globals){0};gh_game_scene_aux profile={0};gh_display_state display={0};uint32_t clock=0,pc=0;
 C(!gh_effects_frame_globals_from_elf(&r302_attack_fx_globals,elf,elf_bytes)&&!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 C(!gh_game_camera_project_00138740((gh_game_pl_camera*)opacity->camera,&screen,&pc)&&!gh_effect_create_bind_trail_pools(effects,b->entry.pools));
 const gh_effects_frame_bindings update={.storage=impact.storage,.work=b->entry.work,.init=b->entry.init,.globals=&r302_attack_fx_globals,.profile=&profile,.clock=r302_attack_fx_clock,.clock_context=&clock,
  .atan_coeff=b->atan_coeff,.actors=b->actors,.current_player=player,.camera=(gh_game_pl_camera*)opacity->camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 unsigned observations=0,types=0;
 for(unsigned age=0;age<40;age++){
  gh_game_effects_frame frame={0};gh_effect_status fx=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(fx)fprintf(stderr,"R302 AA:%X age%u status%u pc%X emitter%u esp%u\n",member,age,fx,frame.frontier,frame.emitter_index,frame.esp_index);C(!fx);
  for(unsigned slot=0;slot<1024;slot++){
   gh_effect_esp_view v={0};if(gh_effect_create_esp_at(effects,slot,&v)||word(v.payload+0x23a)!=(member<<16|0xaau))continue;
   C(gh_effect_em03_esp_is_bound(effects,&v)&&(v.type==0||v.type==9));observations++;types|=1u<<v.type;
   gh_effect_esp_view bad=v;bad.creator_identity^=1;C(!gh_effect_em03_esp_is_bound(effects,&bad));
  }
 }C(observations&&types==(1u|1u<<9));
 unsigned cursor=0;gh_effect_status released=gh_game_effect_release_00306200(&impact.storage,&enemy->entry.object.view,0,2,&pc,&cursor);fprintf(stderr,"AA release %u pc%X cursor%u\n",released,pc,cursor);C(!released);
 unsigned drain=0;for(;drain<150;drain++){
  int refs=0;C(!gh_effect_create_actor_has_live_refs(effects,&enemy->entry.object.view,&refs));if(!refs)break;
  gh_game_effects_frame frame={0};gh_effect_status fx=gh_game_effects_frame_update_0030f228(&frame,&update);if(fx)fprintf(stderr,"R302 drain pc%X\n",frame.frontier);C(!fx);
 }C(drain<150);
 fprintf(stderr,"PASS R302 real AA:%X 7emitters ESP00+09,40FXframes,11issuer negatives,authoredMT,mode2 drain%u\n",member,drain);
}
