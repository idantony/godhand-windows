static void verify_r203_em08_first_batch(gh_enemy_actor*,const gh_enemy_actor_bindings*,gh_title_player_view*,const void*,size_t,gh_game_mt*,const gh_enemy202_move*);
/* Original224A28 on the actual EM08 app12 EMS owner after arrival. */
static void verify_r203_partner_windup(gh_enemy_ems_live live[2],const gh_enemy_actor_bindings*b,
 const gh_bundle*room,gh_scene_nearcheck*nav,gh_scene_at_manager*areas,
 const gh_object_opacity_environment*opacity,gh_title_player_view*player,const void*elf,size_t elf_size)
{
 gh_game_init_state*init=b->entry.init;const gh_game_mt saved_mt=init->random;
 const uint16_t saved_heat=(uint16_t)(word(b->entry.save.bytes+0x1c)&65535u);
 for(unsigned who=0;who<1;who++){
  gh_enemy_actor*e=live[who].enemy202;gh_actor_motion*m=&e->motion.motion;uint8_t*p=e->entry.object.view.bytes;
  const gh_motion_effect_consumer old_effect=m->b.effect;void*old_context=m->b.context;
  gh_game_effects*effects=b->entry.effects;gh_effect_release_bindings release={.effects=effects,.esp=effects->esp_storage,.esp_bytes=effects->esp_storage_bytes,.emitters=effects->emitter_storage,.emitter_bytes=effects->emitter_storage_bytes};
  m->b.effect=stage2_release_weapon_effect;m->b.context=&release;
  uint8_t*saved=malloc(e->entry.object.view.size);C(saved);memcpy(saved,p,e->entry.object.view.size);
  C(gh_actor_motion_r203_em08_owner(&m->b));
  for(unsigned hot=0;hot<2;hot++)for(unsigned mirror=0;mirror<2;mirror++){
   memcpy(p,saved,e->entry.object.view.size);put(p+0x2f4,0x1b00);p[0x17c3]=(uint8_t)mirror;
   const unsigned heat=hot?4000:0;b->entry.save.bytes[0x1c]=(uint8_t)heat;b->entry.save.bytes[0x1d]=(uint8_t)(heat>>8);
   for(unsigned phase=0;phase<4;phase+=2){
    p[0x2f6]=(uint8_t)phase;const size_t row=phase?0x1e20:0x1e14;
    C(gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+row),word(m->b.resource+row+4),0,3,2*mirror));
    C(gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+row),word(m->b.resource+row+8),0,3,2*mirror));
    C(!gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+row),word(m->b.resource+row+4),0,3,2*(1-mirror)));
    C(!gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+row),word(m->b.resource+row+4),0,4,2*mirror));
    C(!gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+row),word(m->b.resource+row+4),0x3f800000,3,2*mirror));
   }
   p[0x2f6]=0;const uint32_t flags=e->entry.request.flags;e->entry.request.flags^=8;C(!gh_actor_motion_r203_em08_owner(&m->b));e->entry.request.flags=flags;
   gh_game_mt before=init->random;unsigned seen=0;int boundary=0;
   for(unsigned frame=0;frame<160;frame++){
    gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,nav)&&!gh_enemy202_move_bind_scene_jump(&move,areas,room)&&!gh_enemy202_move_bind_opacity(&move,opacity));
    const gh_effect_create_bindings fx={.storage=release,.work=b->entry.work,.random=&init->random,.model=m->b.model,.atan_coeff=b->atan_coeff};const int batch_entry=p[0x2f6]>=2;if(!batch_entry)C(!gh_enemy202_move_bind_impact(&move,&fx));
    gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,e,player,elf,elf_size);
    if(batch_entry&&status){
     C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306528&&p[0x2f6]==3);
     const uint8_t*record=gh_effect_registered_r203_evade_record(m->b.model,&e->entry.object.view);C(record&&record[8]==12);
     const gh_game_mt paused_mt=init->random;const size_t candidate=m->original_call.candidate_offset;
     m->original_call.candidate_offset^=4;C(!gh_effect_registered_r203_evade_record(m->b.model,&e->entry.object.view));m->original_call.candidate_offset=candidate;
     p[0x3bd]^=1;C(!gh_effect_registered_r203_evade_record(m->b.model,&e->entry.object.view));p[0x3bd]^=1;
     const uint32_t placement=e->entry.request.flags;e->entry.request.flags^=8;C(!gh_effect_registered_r203_evade_record(m->b.model,&e->entry.object.view));e->entry.request.flags=placement;
     C(gh_effect_registered_r203_evade_record(m->b.model,&e->entry.object.view)&&!memcmp(&paused_mt,&init->random,sizeof(paused_mt)));
     uint8_t*raw=malloc(e->entry.object.view.size);C(raw);memcpy(raw,p,e->entry.object.view.size);
     C(gh_enemy202_move_00208be0(&move,e,player,elf,elf_size)==status&&move.frontier==0x306528&&
       !memcmp(raw,p,e->entry.object.view.size)&&!memcmp(&paused_mt,&init->random,sizeof(paused_mt)));free(raw);
     C(!gh_enemy202_move_bind_impact(&move,&fx));status=gh_enemy202_move_00208be0(&move,e,player,elf,elf_size);
    }
    seen|=1u<<p[0x2f6];
    if(status){
     fprintf(stderr,"R203 partner%u heat%u mirror%u frame%u pc%X phase%u sub%u\n",who+1,hot,mirror,frame,move.frontier,p[0x2f6],move.substate67_stage);
     C(move.frontier==0x14fb48||move.frontier==0x306528||move.frontier==0x224f38||move.frontier==0x2cba48);
     uint8_t*paused=malloc(e->entry.object.view.size);C(paused);memcpy(paused,p,e->entry.object.view.size);const gh_game_mt paused_mt=init->random;
     C(gh_enemy202_move_00208be0(&move,e,player,elf,elf_size)==status&&
       !memcmp(paused,p,e->entry.object.view.size)&&!memcmp(&paused_mt,&init->random,sizeof(paused_mt)));free(paused);boundary=1;break;
    }
    if(!status&&move.death_effect_cursor==2&&move.death_effect_create.complete&&move.death_effect_create.request.bank==0x58&&move.death_effect_create.request.index==0x23){
     verify_r203_em08_first_batch(e,b,player,elf,elf_size,&before,&move);boundary=1;break;
    }
    if(!frame)before=init->random;C(move.original_returned&&!memcmp(&before,&init->random,sizeof(before)));
    if(!frame)C(word(p+0x600)==(hot?0x41e80000u:0x41600000u)&&p[0x2f6]==1&&
      m->original_call.motion_offset==word(m->b.resource+0x1e14)&&m->original_call.candidate_offset==word(m->b.resource+(hot?0x1e1c:0x1e18))&&
      m->original_call.blend_frames==3&&m->original_call.release_previous&&m->original_call.flags==2*mirror);
   }
   C(boundary&&(seen&2));
  }
  memcpy(p,saved,e->entry.object.view.size);free(saved);m->b.effect=old_effect;m->b.context=old_context;
 }
 b->entry.save.bytes[0x1c]=(uint8_t)saved_heat;b->entry.save.bytes[0x1d]=(uint8_t)(saved_heat>>8);init->random=saved_mt;
 puts("PASS originalR203 EM08 app12 MD1 1B windup/issued C1 normal+heat5/mirror strict parameters/fullMove to first genuine FX batch/native pause-resume");
}
