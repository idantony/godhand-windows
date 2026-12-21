/* Original registered EV09 rows. Binding tests use the real ten-actor
 * roster; construction below distinguishes full ESP12 Init from ESP14's
 * honest missing-model-provider boundary. No synthetic successful provider. */
static void check_ev09_children(const uint8_t*core,size_t core_bytes,gh_event_actor_factory*actors,
 gh_boot_work*work,const gh_bundle*room,const uint8_t*elf,size_t elf_bytes,const gh_event_data_prefix*data)
{
 static const struct{unsigned cut,row,actor,type,part,count;} cases[]={{13,5,3,0x14,21,8},{13,6,3,0x14,25,8},{15,0,5,0x12,24,2}};
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t pc=0;
 CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes)&&!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc));
 const uint32_t old_flags=word((uint8_t*)work+0x5e4);put_word((uint8_t*)work+0x5e4,0x20000000u);
 for(unsigned n=0;n<3;n++){
  gh_game_effects*fx=calloc(1,sizeof(*fx));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);CHECK(fx&&esp&&emit);
  CHECK(!gh_game_effects_initialize_00305a68(fx,esp,0x100180,emit,0x26060,core,core_bytes,room));size_t off=word(data->data+0x1c);CHECK(off&&off<data->bytes&&!gh_game_effects_register_event_002fa0b0(fx,data->data+off,data->bytes-off));
  gh_effect_view est;CHECK(!gh_effect_est_at_00306030(fx,6,cases[n].cut,&est)&&word(est.bytes+4)==cases[n].count);
  const gh_effect_view row={est.bytes+16+cases[n].row*0x2f0,0x2f0};CHECK(row.bytes[0xbe]==cases[n].part&&row.bytes[0x133]==cases[n].type);
  uint8_t payload[0x400]={0};const uint32_t tag=cases[n].cut<<16|6u,mode=0x24ffu+cases[n].cut;put_word(payload+0x23a,tag);put_word(payload+0x10c,mode);
  gh_effect_esp_view view={.record=row,.actor=&actors[cases[n].actor].object.view,.payload=payload,.payload_size=sizeof(payload),.type=(uint8_t)cases[n].type};
  CHECK(gh_effect_event_attached_child_is_bound(fx,&view));
  gh_effect_esp_view wrong=view;wrong.actor=&actors[0].object.view;CHECK(!gh_effect_event_attached_child_is_bound(fx,&wrong));wrong=view;wrong.selector=&actors[1].object.view;CHECK(!gh_effect_event_attached_child_is_bound(fx,&wrong));
  put_word(payload+0x23a,tag^0x10000u);CHECK(!gh_effect_event_attached_child_is_bound(fx,&view));put_word(payload+0x23a,tag);
  put_word(payload+0x10c,mode+1);CHECK(!gh_effect_event_attached_child_is_bound(fx,&view));put_word(payload+0x10c,mode);
  fx->event_registered_41c=0;CHECK(!gh_effect_event_attached_child_is_bound(fx,&view));fx->event_registered_41c=1;
  uint8_t copy[0x2f0];memcpy(copy,row.bytes,sizeof(copy));wrong=view;wrong.record.bytes=copy;CHECK(!gh_effect_event_attached_child_is_bound(fx,&wrong));CHECK(gh_effect_event_attached_child_is_bound(fx,&view));
  gh_game_mt mt;gh_game_mt_seed_0030f2b0(&mt,123);ev09_fx_actors lookup={actors,10,0};
  const gh_effect_release_bindings storage={.effects=fx,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060};
  const gh_effect_create_bindings producer={.storage=storage,.work=work,.random=&mt,.event_actor=ev09_fx_actor,.event_actor_context=&lookup,.atan_coeff=envelope.atan_coeff};
  gh_effect_create_call group={0};CHECK(!gh_effect_create_event_cut_begin_002fa158(&group,cases[n].cut-1)&&!gh_game_effect_create_00306528(&group,&producer)&&group.complete);
  gh_effect_emitter_view source={0};unsigned slot=256;for(unsigned i=0;i<256;i++)if(!gh_effect_create_emitter_at(fx,i,&source)&&source.record.bytes==row.bytes){slot=i;break;}CHECK(slot<256&&source.actor==view.actor&&source.model==&actors[cases[n].actor].model);
  const gh_esp_create_bindings creation={.storage=storage,.random=&mt,.work=work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff};gh_esp_create_call child={0};CHECK(!gh_esp_create_begin_00300e30(&child,slot,source.serial));
  gh_effect_status status=gh_game_esp_create_00300e30(&child,&creation);gh_effect_esp_view actual;
  CHECK(!gh_effect_create_esp_at(fx,child.slot,&actual)&&actual.record.bytes==row.bytes&&actual.type==cases[n].type&&actual.actor==view.actor&&gh_effect_event_attached_child_is_bound(fx,&actual));
  if(cases[n].type==0x12){if(status)fprintf(stderr,"EV09 ESP12 init%d PC%X stage%u\n",status,child.frontier,child.stage);CHECK(!status&&child.complete&&actual.initialized&&word(actual.payload+0xf0)==0x44eb70u);CHECK(!gh_effect_create_esp_pause_002fbe50(fx,child.slot,child.serial,&pc));}
  else{CHECK(status==GH_EFFECT_UNSUPPORTED&&child.frontier==0x2f1d58&&child.stage==10&&!child.complete&&!actual.initialized);const gh_game_mt before=mt;uint8_t saved[0x400];memcpy(saved,actual.payload,sizeof(saved));CHECK(gh_game_esp_create_00300e30(&child,&creation)==GH_EFFECT_UNSUPPORTED&&child.frontier==0x2f1d58&&!memcmp(saved,actual.payload,sizeof(saved))&&!memcmp(&before,&mt,sizeof(mt)));CHECK(!gh_effect_create_esp_abort_native(fx,child.slot,child.serial));}
  for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(!gh_effect_create_emitter_at(fx,i,&v))put_word(v.payload+0x114,word(v.payload+0x114)|0x40000000u);}
  gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);init->random=mt;gh_game_scene_aux profile={0};uint32_t clock=0;
  const gh_effects_frame_bindings update={.storage=storage,.work=work,.init=init,.globals=&globals,.profile=&profile,.clock=ev09_fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
  for(unsigned i=0;i<8;i++){gh_game_effects_frame frame={0};CHECK(!gh_game_effects_frame_update_0030f228(&frame,&update));}
  CHECK(ev09_fx_empty(emit+0x26000,8)&&ev09_fx_empty(esp+0x100000,32));CHECK(!gh_effect_create_begin_native_shutdown(fx));gh_effect_create_forget_on_owner_destroy(fx);free(init);free(fx);free(esp);free(emit);
 }
 put_word((uint8_t*)work+0x5e4,old_flags);
 puts("PASS EV09 real EST13rows5/6 ESP14 and EST15row0 ESP12 bindings, actor/selector/tag/mode/registration/copiedrow negatives; native ESP12Init+retire, ESP14 genuine provider boundary+retry/abort");
}
