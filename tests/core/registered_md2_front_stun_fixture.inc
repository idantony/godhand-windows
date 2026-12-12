/* Native component resume vectors for original24DA80 case1. Explicit actor,
 * timer and continuation inputs below are not edits to a gameplay replay. */
static int check_registered_md2_front_stun(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_object_opacity_environment *opacity,
 const gh_scene_nearcheck *navigation,const gh_bundle *room_bundle,gh_disc *disc)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=entry->b.init;
 gh_boot_work *work=entry->b.work;uint8_t *p=entry->object.view.bytes;
 CHECK(gh_actor_motion_registered_em0a_resource(&motion->b)&&model->motion_owner==motion);
 const gh_actor_motion old_motion=*motion;const gh_actor_model old_model=*model;
 const gh_object_view old_resource=entry->resource;const gh_boot_work old_work=*work;
 const gh_game_mt random=init->random;const size_t bytes=entry->object.view.size;
 uint8_t *saved=malloc(bytes),*parts=malloc((size_t)model->part_count*0x220),*paused=malloc(bytes);
 CHECK(saved&&parts&&paused);memcpy(saved,p,bytes);
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
 CHECK(core);
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+i*0x220,model->parts[i].bytes,0x220);
#define RESTORE_MD2_FRONT_STUN() do { \
 *model=old_model;*motion=old_motion;entry->resource=old_resource;*work=old_work; \
 memcpy(p,saved,bytes);init->random=random; \
 for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220); \
} while(0)
 unsigned complete=0,paused_root=0,stun_complete=0;
 for(unsigned row_index=0;row_index<2;++row_index)for(unsigned scenario=0;scenario<8;++scenario){
  RESTORE_MD2_FRONT_STUN();
  /* Force the real root services, not Work's original freeze early return. */
  memcpy((uint8_t*)work+0x5e4,&(uint32_t){word((const uint8_t*)work+0x5e4)&~0x20000000u},4);
  memcpy(p+0x2f4,&(uint32_t){0x00010101},4);p[0x17c3]=0;
  memcpy(p+0x17b4,&(uint32_t){12},4);memcpy(p+0x17cc,&(uint32_t){0x44160000},4);
  memset(p+0x568,0,2);memcpy(p+0x5f4,&(uint32_t){scenario==3?0:10},4);
  /* Start after a genuine original268508 stun creation. This exercises
   * the whole Move tail without inventing an active-effect bit. */
  uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
  gh_game_effects *effects=calloc(1,sizeof(*effects));CHECK(esp&&emit&&effects&&
    !gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,room_bundle));
  gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
    .work=work,.random=&init->random,.model=model,.atan_coeff=enemy->b.atan_coeff};
  gh_effect_create_call stun={0};
  CHECK(!gh_effect_create_registered_em0a_stun_part4_00306900(&stun,&entry->object.view,model)&&
    !gh_game_effect_create_00306528(&stun,&fx)&&stun.complete&&stun.count==2);
  for(unsigned i=0;i<2;++i){gh_effect_emitter_view v;
   CHECK(!gh_effect_create_emitter_at(effects,i,&v)&&v.initialized&&
     v.actor==&entry->object.view&&v.part==model->parts+4&&gh_effect_player_attachment_emitter_is_bound(&v));}
  memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)|0x80u},4);
  const gh_game_mt before_bind=init->random;
  const int stun_case=scenario>=4;
  const unsigned stun_phase=scenario==4?0:scenario==5?1:scenario==6?8:9;
  if(stun_case){
   memcpy(p+0x2f4,&(uint32_t){0x0f01u|(stun_phase<<16)},4);p[0x1866]=7;p[0x1867]=3;
   if(stun_phase>=8)memset(p+0x17cc,0,4);
  }
  const size_t row=stun_case&&(stun_phase&1)?(stun_phase==1?0xadc:0x828):0x9d0+8*row_index;
  const unsigned blend=stun_case&&(stun_phase&1)?(stun_phase==1?3:10):2;
  gh_actor_motion_call bind={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,
    word(entry->resource.bytes+row),word(entry->resource.bytes+row+4),0,blend,0,1)&&
    !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete&&motion->original_call.complete);
  const uint32_t hp=word(p+0x548);const gh_game_mt after_bind=init->random;
  CHECK(!memcmp(&before_bind,&after_bind,sizeof(before_bind)));
  memcpy(p+0x600,&(uint32_t){scenario==2||scenario==7?0x3f000000u:0x41200000u},4);
  const uint32_t expected_timer=scenario==2||scenario==7?0xbf000000u:
    scenario==6?0x41600000u:stun_case?0x41200000u:0x41100000u;
  gh_enemy202_move move={0};
  gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
  move.grab_buttons=&buttons;
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&
    !gh_enemy202_move_bind_navigation(&move,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,&fx));
  move.stage=8;move.dispatch_pc=0x24c0f0;move.pending_ai_pc=stun_case?0:0x24da80;
  move.state1_phase=stun_case?0:scenario==1||scenario==3?13:14;
  if((scenario==0||scenario==5)&&entry->request.entry_number==0){
   /* A known-stale resource or a false C1 receipt cannot authorize the
    * newly admitted positive-stun branch. Restore and resume that call. */
   entry->resource.file_extent--;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
     move.frontier==(stun_case?0x24c0f0u:0x24ccf0u)&&word(p+0x600)==0x41200000u&&word(p+0x548)==hp&&
     !memcmp(&after_bind,&init->random,sizeof(after_bind)));
   entry->resource=old_resource;motion->original_call.release_previous=0;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
     move.frontier==(stun_case?0x24c0f0u:0x24ccf0u)&&word(p+0x600)==0x41200000u&&
     !memcmp(&after_bind,&init->random,sizeof(after_bind)));
   motion->original_call.release_previous=1;
  }
  const uint32_t yaw=word(p+0x104);
  if(scenario==1||scenario==3)memcpy(p+0x104,&(uint32_t){0x7fc00000},4);
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(scenario==1||scenario==3){
   fprintf(stderr,"MD2_FRONT_STUN_ROOT row%zX status%u pc%08X phase%u timer%08X mode%08X\n",
     row,status,move.frontier,move.state1_phase,word(p+0x600),word(p+0x2f4));
   CHECK(status&&move.frontier==0x14f9f0&&move.state1_phase==25&&
     word(p+0x2f4)==0x0f01&&word(p+0x600)==expected_timer&&
     word(p+0x5f4)==(scenario==3?0u:9u));
   memcpy(paused,p,bytes);
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
     move.frontier==0x14f9f0&&!memcmp(paused,p,bytes)&&
     !memcmp(&after_bind,&init->random,sizeof(after_bind)));
   memcpy(p+0x104,&yaw,4);++paused_root;
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  }
  fprintf(stderr,"MD2_FRONT_STUN_COMPLETE row%zX case%u status%u pc%08X timer%08X state%08X\n",
    row,scenario,status,move.frontier,word(p+0x600),word(p+0x2f4));
  CHECK(!status&&move.original_returned&&word(p+0x600)==expected_timer&&word(p+0x548)==hp&&
    word(p+0x5f4)==(stun_case?10u:scenario==3?0u:9u)&&
    !memcmp(&after_bind,&init->random,sizeof(after_bind)));
  if(stun_case){
   CHECK(p[0x1866]==7&&p[0x1867]==(stun_phase?3:0));
   if(stun_phase!=9){
    CHECK(word(p+0x2f4)==(stun_phase>=8?0x00090f01u:0x00010f01u)&&
      motion->motion.offset==word(entry->resource.bytes+(stun_phase>=8?0x828:0xadc)));
   }else CHECK(!p[0x2f4]&&!p[0x2f6]&&!p[0x2f7]&&(p[0x2f5]==0||p[0x2f5]==8));
   ++stun_complete;
  }else{CHECK(word(p+0x2f4)==(scenario?0x0f01u:0x00010101u));++complete;}
  unsigned slot=0;uint32_t pc=0;
  CHECK(!gh_game_effect_release_00306200(&fx.storage,&entry->object.view,3,2,&pc,&slot));
  gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);
 }
 RESTORE_MD2_FRONT_STUN();
#undef RESTORE_MD2_FRONT_STUN
 CHECK(!memcmp(p,saved,bytes)&&!memcmp(model,&old_model,sizeof(old_model))&&
   !memcmp(motion,&old_motion,sizeof(old_motion))&&!memcmp(work,&old_work,sizeof(old_work))&&
   !memcmp(&random,&init->random,sizeof(random)));
 free(core);free(paused);free(parts);free(saved);
 printf("PASS registered MD2 front positive-stun: %u complete9D0/9D8 native tails, timer10->9 and .5->-.5, ended010F still decrements/rotates, %u real root failures/retries, no HP/MT changes\n",complete,paused_root);
 printf("PASS registered MD2 original2580B8: %u complete0/1/8/9 native phases, realADC/828 C1 and samples, normal selector and state1 opacity tail preserve1866/1867 and fullMT\n",stun_complete);
 return 0;
}
