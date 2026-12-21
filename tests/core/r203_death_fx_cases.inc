#pragma clang diagnostic push
#pragma clang diagnostic error "-Wshadow"

/* Original25E790 chooses ownACC/AD4, whose only records are frame28/42,
 * bank58:2, part0, mode-1, flags1. Run the native death Move, not a fabricated
 * emitter or replacement callback. This component starts with HP0; the Take
 * and later death-fade routes are owned by separate combat tests. */
 {
  gh_motion_sound_consumer saved_death_sound=m->b.sound;m->b.sound=r203_death_fx_sound;
  const uint16_t hp_before=(uint16_t)(p[0x54a]|p[0x54b]<<8);unsigned selected=0;
  for(unsigned side=0;side<2;side++){
   gh_game_mt candidate={0};uint32_t drawn=0;unsigned seed=0;
   do{gh_game_mt_seed_0030f2b0(&candidate,++seed);C(!gh_game_mt_next_0030f348(&candidate,&drawn));}while((drawn&1u)!=side);
   p[0x54a]=(uint8_t)hp_before;p[0x54b]=(uint8_t)(hp_before>>8);put(p+0x2f4,0x1500);put(p+0x5f4,0);p[0x17c3]=(uint8_t)side;
   gh_actor_motion_call preceding={0};C(!gh_actor_motion_call_open_parameters_002a8578(&preceding,m,&m->b,word(m->b.resource+0x1e08),word(m->b.resource+0x1e0c),0,10,(uint16_t)(side?2:0),1)&&!gh_actor_motion_call_step_002a8578(&preceding));
   gh_game_mt_seed_0030f2b0(&init->random,seed);p[0x54a]=p[0x54b]=0;put(p+0x17ac,3);put(p+0x17b4,3);put(p+0x2f4,2);
   const size_t expected_row=side?0xacc:0xad4;unsigned emitted=0,tick=0;
   for(;tick<80&&!emitted;tick++){
    gh_enemy202_move death={0};C(!gh_enemy202_move_bind_navigation(&death,&nav)&&!gh_enemy202_move_bind_scene_jump(&death,&areas,room)&&!gh_enemy202_move_bind_opacity(&death,&opacity)&&!gh_enemy202_move_bind_impact(&death,&impact));
    gh_actor_motion_status status=gh_enemy202_move_00208be0(&death,a,&player.view,elf,elf_size);
    if(status)fprintf(stderr,"R203 death row%zX tick%u e%d pc%X phase%u/%u row%X sample%X\n",expected_row,tick,status,death.frontier,death.death_phase,death.stage,death.reaction_resource_offset,word(p+0x440));
    C(!status&&death.original_returned);if(!tick)C(death.reaction_resource_offset==expected_row);
    if(death.death_effect_create.complete){
     C(death.death_effect_create.configuration_death_part_zero==1&&death.death_effect_create.request.bank==0x58&&death.death_effect_create.request.index==2&&death.death_effect_create.request.mode==-1&&death.death_effect_create.count==1);emitted=1;selected|=1u<<side;
    }
   }
   C(emitted&&m->motion.offset==word(m->b.resource+expected_row)&&m->sequence_offset==word(m->b.resource+expected_row+4));
   gh_effect_emitter_view emitter={0};unsigned count=0;
   for(unsigned i=0;i<256;i++){gh_effect_emitter_view found={0};if(!gh_effect_create_emitter_at(effects,i,&found)&&found.actor==&boss->view){C(gh_effect_stamp19_death_part_is_bound(&found)&&found.part==model->parts&&found.record.bytes[0x133]==0x1a&&word(found.payload+0x18c)==0x20058);emitter=found;count++;}}
   C(count==1);const gh_game_mt before=init->random;
   for(unsigned bad=0;bad<8;bad++){
    gh_effect_emitter_view changed=emitter;const uint32_t tag=word(emitter.payload+0x18c),mode=word(emitter.payload+0x110);const uint8_t part=emitter.payload[0x1ec];
    const uint32_t generation=a->entry.resource.source.generation;const uint16_t current_room=work->room;const uint8_t*resource=m->b.resource;
    if(!bad)changed.part++;if(bad==1)changed.selector=&player.view;if(bad==2)work->room=0x204;if(bad==3)a->entry.resource.source.generation++;
    if(bad==4)put(emitter.payload+0x18c,0x30058);if(bad==5)put(emitter.payload+0x110,0);if(bad==6)emitter.payload[0x1ec]=1;if(bad==7)m->b.resource++;
    C(!gh_effect_stamp19_death_part_is_bound(&changed)&&!memcmp(&before,&init->random,sizeof(before)));
    work->room=current_room;a->entry.resource.source.generation=generation;m->b.resource=resource;put(emitter.payload+0x18c,tag);put(emitter.payload+0x110,mode);emitter.payload[0x1ec]=part;
   }
   C(gh_effect_stamp19_death_part_is_bound(&emitter));gh_game_effects_frame frame={0};unsigned children=0,age=0;uint32_t serials[1024]={0};gh_game_mt expected=init->random;
   for(;age<100;age++){
    gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&update);if(status)fprintf(stderr,"R203 death58:2 FX age%u e%d pc%X\n",age,status,frame.frontier);C(!status);
    for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view child={0};if(!gh_effect_create_esp_at(effects,slot,&child)&&child.actor==&boss->view){C(child.type==0x1a&&child.initialized);children++;if(serials[slot]!=child.serial){serials[slot]=child.serial;if(!child.record.bytes[0x28e]){uint32_t raw=0;C(!gh_game_mt_next_0030f348(&expected,&raw));}}}}
    C(!memcmp(&expected,&init->random,sizeof(expected)));int refs=0;C(!gh_effect_create_actor_has_live_refs(effects,&boss->view,&refs));if(!refs)break;
   }
   C(children&&age<100);fprintf(stderr,"PASS R203 real death row%zX SEQemittedTick%u/nativePart0/ESP1A naturalLifetime%u/8ownernegatives\n",expected_row,tick,age);
  }
  C(selected==3);m->b.sound=saved_death_sound;p[0x54a]=(uint8_t)hp_before;p[0x54b]=(uint8_t)(hp_before>>8);
 }

#pragma clang diagnostic pop
