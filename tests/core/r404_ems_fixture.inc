static void verify_r404_ems_entry(gh_disc *disc,const gh_enemy_actor_bindings *parent)
{
 const uint16_t target=0x404;const int common3=0;
 const int arms=target==0x201,street=target==0x205,bosses=target==0x203,heavy3=(target==0x300||target==0x304||target==0x305)&&!common3;
 char stage3_path[24];snprintf(stage3_path,sizeof(stage3_path),"st3/r%03x.dat",target);
 size_t rn,en,cn,hn,an,xn,bn,sn;uint8_t *rd=load(disc,(heavy3||common3)?stage3_path:arms?"st2/r201.dat":street?"st2/r205.dat":bosses?"st2/r203.dat":"st4/r404.dat",&rn),*em=load(disc,(heavy3||common3)?"em/em0b.dat":arms?"em/em08.dat":street?"em/em01.dat":bosses?"em/em06.dat":"em/em0a.dat",&en),
  *core=load(disc,"etc/core.dat",&cn),*heavy=load(disc,"em/ema2.dat",&hn),*scenery=load(disc,"em/emad.dat",&an),*aux=load(disc,"em/em20.dat",&xn);
 uint8_t *weapon_b7=load(disc,"om/omb7.dat",&bn),*shield=load(disc,"om/om66.dat",&sn);
 const uint64_t room_hash=hash(rd,rn),em_hash=hash(em,en),shield_hash=hash(shield,sn);
 gh_bundle bundle;gh_bundle_entry ems;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems)&&
  ems.size==((heavy3||common3)?(target==0x300?1536:target==0x304?1600:128):arms?1216:street?832:bosses?256:832)&&ems.bytes[4]==((heavy3||common3)?(target==0x300?23:target==0x304?24:1):arms?18:street?12:bosses?3:12)&&
  en==((heavy3||common3)?5366464:arms?4093120:street?5101120:bosses?3746112:4351616));
 gh_heap *heap=NULL;gh_room_pools pools={0};gh_game_init_state *init=calloc(1,sizeof(*init));
 C(init&&!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state_initialize(init);uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_enemy_reset_00290230(init));
 gh_boot_work work={.room=target,.phase569=2,.canonical_rate574=1};put((uint8_t *)&work+0x5e4,0x20000000);
 uint8_t saved[GH_CORE_SAVE_BYTES],scenario=0,serial=0,stop=0;gh_core_save_view save={saved,sizeof(saved)};
 C(!gh_core_save_system_init(save));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 float init_rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&init_rate,save));work.canonical_rate574=1;
 C(!gh_game_prepare_002a5d40(&prepare,save,target,&state)&&!gh_room_state_select_002bebc8(&prepare,target,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&room.active[8]==ems.bytes[4]);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global=NULL,*objects=NULL;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
  !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 const unsigned kinds[]={(heavy3||common3)?0x20b:arms?0x208:street?0x201:bosses?0x206:0x20a,0x2a2,0x2ad,0x220};const uint8_t *data[]={em,heavy,scenery,aux};const size_t sizes[]={en,hn,an,xn};
 for(unsigned i=0;i<4;i++)C(!gh_game_objects_add_pinned_001fece0(objects,kinds[i],data[i],sizes[i],&added)&&added&&
  !gh_game_objects_set_file_extent(objects,kinds[i],data[i],sizes[i]));
 C(!gh_game_objects_add_pinned_001fece0(global,0x3b7,weapon_b7,bn,&added)&&added&&
  !gh_game_objects_set_file_extent(global,0x3b7,weapon_b7,bn)&&
  !gh_game_objects_add_pinned_001fece0(global,0x366,shield,sn,&added)&&added&&
  !gh_game_objects_set_file_extent(global,0x366,shield,sn));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&bundle));
 gh_game_math_globals math=*parent->shapes.math;C(!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_enemy_actor_bindings b=*parent;uint32_t fog=0;
 b.entry=(gh_enemy_entry_bindings){.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE};
 b.actors=&actors;b.canonical_rate=&work.canonical_rate574;b.solids=&solids;b.default_heap=heap;
 b.shapes=(gh_hitarea_shape_bindings){&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
 gh_enemy2a2_node_names names={0};C(!gh_enemy2a2_node_names_from_elf(&names,elf,elf_bytes));
 C(word(elf+0x28fe48-0xff000)==0x03e00008u&&!word(elf+0x28fe4c-0xff000));
 gh_collision_scroll_mutation scroll={0};b.weapon_scroll=&scroll;
 gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_bytes;
 gh_em_resource_prefix prefix={0};gh_enemy_ems_bindings eb={.actor=b,.names_2a2=&names};gh_enemy_ems *owner=NULL;int detail=0;
 eb.effects_2ad=(gh_effect_create_bindings){.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},.work=&work,.random=&init->random,.atan_coeff=b.atan_coeff};
 C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
 gh_scene_placement_status status=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);if(status)fprintf(stderr,"R404 initial status%d pc%X detail%d cursor%u serial%u\n",status,pc,detail,prefix.spawn_cursor,serial);C(!status&&owner&&serial==6&&prefix.spawn_cursor==12&&prefix.stage==9);
 const gh_game_mt stable=init->random;C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&serial==6&&!memcmp(&stable,&init->random,sizeof(stable)));
 gh_enemy_ems_live live[12]={0};uint32_t handles[12]={0};unsigned initial=0;
 for(unsigned row=0;row<12;++row){const uint8_t*r=room.active+12+24*row;gh_game_title_player*actor=NULL;C(!gh_enemy_manager_get_00290868(init,r[19],&actor));if(word(r+8)&0x80000000u){C(!actor);continue;}C(actor&&!gh_enemy_ems_handle_for_actor(owner,actor,handles+row)&&!gh_enemy_ems_live_at(owner,handles[row],live+row)&&live[row].actor==actor);initial++;}
 C(initial==6&&live[11].enemy2ad);
 for(unsigned row=5;row<11;++row){const uint8_t*r=room.active+12+24*row;gh_enemy_ems_set_call set={0};gh_game_title_player*actor=NULL;status=gh_enemy_ems_set_002952d0(owner,&set,r[19],&actor,&pc);if(status)fprintf(stderr,"R404 SetEm row%u status%d pc%X stage%u\n",row,status,pc,set.stage);C(!status&&actor&&set.stage==2&&!gh_enemy_ems_handle_for_actor(owner,actor,handles+row)&&!gh_enemy_ems_live_at(owner,handles[row],live+row));const gh_game_mt mt=init->random;gh_game_title_player*again=NULL;C(!gh_enemy_ems_set_002952d0(owner,&set,r[19],&again,&pc)&&again==actor&&!memcmp(&mt,&init->random,sizeof(mt)));}
 C(serial==12);
 static const uint32_t spawn_scales[]={0x3f851eb8,0x3f88f5c3,0x3f87ae14,0x3f8ccccd,0x3f8a3d71,0x3f8ccccd,0x3f866666,0x3f8b851f};
 for(unsigned row=0;row<11;++row){gh_enemy_actor*a=live[row].enemy202;C(a&&a->final.complete&&live[row].actor==&a->entry.object&&gh_enemy_is_cem00_placement(&a->entry.request,target)&&gh_enemy_stage4_is_cem00_entry(&a->entry.request,target));const gh_enemy_request r=a->entry.request;const uint8_t*bytes=a->entry.object.view.bytes;
  const uint32_t runtime=row==2?0x24a:row==3?0x249:row==4?0x24e:0x240;const unsigned occurrence=row==3||row==4?4:0;const uint32_t scale=row==2?0x3f99999a:row==3||row==4?0x3f933333:spawn_scales[a->tail.original_counter&7];
  C(word(bytes+0x564)==runtime&&a->entry.initialize.model.occurrence==occurrence&&word(bytes+0x110)==scale&&word(bytes+0x548)==(row==2?544u:148u)*0x10001u&&!bytes[0x622]&&bytes[0x17c1]==(row==2));
  C(word(bytes+0x2f4)==0x100u&&a->motion.motion_offset==word(em+(row==3||row==4?0x10a8:0x98)));
  C(bytes[0x17b8]==(row==2?2:1)&&bytes[0x17b9]==(row==2?2:1)&&bytes[0x17ba]==(row==2?2:row==3||row==4?0:1)&&bytes[0x17bb]==1&&bytes[0x17bc]==(row==2?2:row==3||row==4?0:1)&&bytes[0x17bd]==(row==2?2:1));
  C(word(bytes+0x76c)==(row==2?0x40199999u:0x3fcccccdu));
  if(row==2)C(a->entry.exchange_item==0x3c3||a->entry.exchange_item==0x9c1);else C(word(bytes+0x560)==0xffffu);
  C(!!(word(bytes+0x254)&0x10000000u)==!!r.dependency_flags);
  C(!!a->entry.initialize.effect_bank.bytes==(row==3||row==4));
  if(row==3||row==4){gh_bundle_entry eff;C(!gh_enemy_resource_directory_entry(&a->entry.resource,0x10a4,"EFF",&eff)&&eff.bytes==a->entry.initialize.effect_bank.bytes&&eff.size==a->entry.initialize.effect_bank.size);}
  const gh_game_mt mt=init->random;const size_t used=gh_heap_used(heap);const uint8_t old_serial=serial;
  for(unsigned bad=0;bad<6;++bad){gh_enemy_request wrong=r;const uint16_t wrong_room=bad==5?0x405:target;if(!bad)wrong.appearance=1;if(bad==1)wrong.flags|=0x80000000u;if(bad==2)wrong.dependency_flags=2;if(bad==3)wrong.object_kind=0x202;if(bad==4)wrong.entry_number=62;C(!gh_enemy_is_cem00_placement(&wrong,wrong_room));work.room=wrong_room;gh_enemy_entry refused={0};int returned=1;C(gh_enemy_entry_002905d0(&refused,&b.entry,&wrong,0,0,&returned)==GH_ACTOR_MODEL_UNSUPPORTED&&refused.frontier==0x2905d0&&!returned&&!refused.published&&!refused.object.allocation.pointer&&serial==old_serial&&gh_heap_used(heap)==used&&!memcmp(&mt,&init->random,sizeof(mt)));work.room=target;}
  if(row<5){gh_game_title_player player={0};int present=0;C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);put(player.view.bytes+0x548,0x00640064);put(player.view.bytes+0x574,2);float xyz[3];memcpy(xyz,live[row].actor->view.alias_f0,12);xyz[2]+=16;memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,xyz,12);
   gh_bundle_entry pfd;gh_scene_nearcheck nav={0};gh_scene_at_manager at={0};C(!gh_bundle_find(&bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&!gh_scene_at_initialize_units_002c0f90(&at,&bundle,heap,target,1));gh_game_pl_camera camera={0};gh_game_camera*prior=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;memcpy(camera.fields+0x200,live[row].actor->view.alias_f0,12);memcpy(camera.fields+0x210,xyz,12);gh_object_opacity_environment opacity={init,&camera,&player.view,1};gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
   if(!row){put(live[row].actor->view.bytes+0x1860,1);gh_actor_motion_status denied=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_bytes);if(denied!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x2714e8)fprintf(stderr,"R404 spring negative status%d pc%X stage%u\n",denied,move.frontier,move.stage);C(denied==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&!move.original_returned);put(live[row].actor->view.bytes+0x1860,0);}
   gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_bytes);if(moved)fprintf(stderr,"R404 firstMove row%u runtime%X pc%X status%d stage%u\n",row,runtime,move.frontier,moved,move.stage);C(!moved&&move.original_returned&&bytes[0x2f6]==1);init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
  }
 }
 /* Reuse the tested generic CEM mode3 adapter from r206_ems_fixture.inc.
  * The unrelated real2AD stays registered through this whole scoped teardown. */
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));gh_audio_registry*registry;gh_se_mix mix;gh_se_voice_engine*voices;max_align_t unused_output;C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&unused_output,&mix,&voices));const gh_game_mt retire_rng=init->random;
 /* The real EMS placements retain their original page, stamp and resource
  * through scoped removal. Mutations must not authenticate another actor. */
 for (unsigned row = 0; row < 11; row++)
   C(gh_enemy_ems_registered_placement(owner, handles[row]));
 {
   gh_actor_model *model = live[0].model;
   gh_enemy_entry *entry = &live[0].enemy202->entry;
   uint8_t *p = entry->object.view.bytes;
   const gh_enemy_request request = entry->request;
   const uint32_t vtable = model->root.original_vtable214, raw_vtable = word(p + 0x214);
   const uint64_t generation = entry->resource.source.generation;
   const uint8_t stamp = p[0x640], published = p[0x1651];
   C(vtable == 0x4479c8 && raw_vtable == vtable);
   uint8_t *source = room.active + 12 + 24 * live[0].physical_row;
   const uint8_t origin = source[0x13];
   const uint32_t flags = word(p + 0x250);
   for (unsigned bad = 0; bad < 7; bad++) {
     if (bad == 0)
       entry->request.entry_number ^= 1;
     if (bad == 1)
       p[0x640] ^= 1;
     if (bad == 2)
       p[0x1651] ^= 1;
     if (bad == 3)
       model->root.original_vtable214 ^= 4;
     if (bad == 4)
       put(p + 0x214, raw_vtable ^ 4u);
     if (bad == 5)
       entry->resource.source.generation++;
     if (bad == 6)
       source[0x13] ^= 1;
     C(!gh_enemy_ems_registered_placement(owner, handles[0]));
     gh_enemy_manager_remove remove = {.release_placements = 1};
     gh_enemy_death_mark mark = {.release_placements = 1};
     int removed = 1;
     const uint8_t lo = source[22], hi = source[23];
     for (unsigned retry = 0; retry < 2; retry++) {
       C(gh_enemy_ems_remove_00290770(owner, &remove, handles[0], voices, &removed, &pc) ==
             GH_ACTOR_MOTION_UNSUPPORTED &&
         !removed && !remove.stage && entry->published && source[22] == lo && source[23] == hi);
       C(gh_enemy_death_mark_00312708(&mark, owner, handles[0], voices, &pc) ==
             GH_ACTOR_MOTION_UNSUPPORTED &&
         !mark.stage && word(p + 0x250) == flags);
     }
     source[0x13] = origin;
     entry->request = request;
     p[0x640] = stamp;
     p[0x1651] = published;
     model->root.original_vtable214 = vtable;
     put(p + 0x214, raw_vtable);
     entry->resource.source.generation = generation;
     C(gh_enemy_ems_registered_placement(owner, handles[0]) &&
       gh_enemy_ems_registered_placement(owner, handles[1]));
   }
 }
 for (unsigned row = 0; row < 11; ++row) {
   const uint32_t handle = handles[row];
   gh_actor_model *model = live[row].model;
   gh_enemy_manager_remove remove = {.release_placements = 1};
   int removed = 0;
   C(!gh_enemy_ems_remove_00290770(owner, &remove, handle, voices, &removed, &pc) && removed);
   r206_ems_retire_context context = {.owner = owner,
                                      .bindings = {.effects = effects, .dynamic = &dynamic}};
   gh_game_object_step trans = {0};
   C(!gh_game_object_step_construct_002c53a8(&trans, init));
   const gh_object_move_bindings resolver = {r206_ems_resolve, r206_ems_unused_move, &context, elf,
                                             elf_bytes};
   const gh_object_trans_bindings destroy = {
       .invoke = r206_ems_destroy, .context = &context, .erase = r206_ems_erase};
   C(!gh_game_object_step_bind_live(&trans, &resolver) &&
     !gh_game_object_step_bind_trans(&trans, &destroy));
   int erased = 0;
   C(!gh_object_live_trans_one_0030f650(&trans, &pools, &work, handle, &erased, &pc) && !erased &&
     !context.invokes);
   C(!gh_object_live_trans_one_0030f650(&trans, &pools, &work, handle, &erased, &pc) && !erased &&
     !context.invokes);
   if (row == 3) {
     C(!gh_actor_model_sound_borrow(model));
     C(gh_object_live_trans_one_0030f650(&trans, &pools, &work, handle, &erased, &pc) ==
           GH_OBJSTEP_UNSUPPORTED &&
       pc == 0x1496c0 && !erased && model->ready);
     C(!gh_actor_model_sound_return(model));
   }
   gh_object_step_status result =
       gh_object_live_trans_one_0030f650(&trans, &pools, &work, handle, &erased, &pc);
   if (result)
     fprintf(stderr, "R404 native mode3 row%u pc%X status%d stage%u\n", row, pc, result,
             context.call.stage);
   C(!result && erased && context.call.stage == 7 && context.erases == 1);
   C(gh_enemy_ems_lookup(owner, handles[11]) == live[11].actor);
 }
 C(!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_collision_pair_shapes_have_live(&pairs)&&!memcmp(&retire_rng,&init->random,sizeof(retire_rng)));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 /* The remaining2AD keeps its genuine initialization FX borrows. Quiesce
  * native effects before host-only owner teardown; this is not a gameplay
  * 2AD destructor/FX completion claim. The eleven CEM mode3 paths above are real. */
 C(!gh_effect_create_begin_native_shutdown(effects));
 gh_actor_motion_status released=gh_enemy_ems_release_native(&owner,&pc);if(released)fprintf(stderr,"R404 owner release pc%X status%d\n",pc,released);
 C(!released&&!owner&&!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));C(!gh_scene_dynamic_release(&dynamic));

 free(elf);
 C(!gh_collision_scroll_mutation_release(&scroll));gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(room_hash==hash(rd,rn)&&em_hash==hash(em,en)&&shield_hash==hash(shield,sn));
 free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(core);free(heavy);free(scenery);free(aux);free(weapon_b7);free(shield);
 puts("PASS R404 real12-row EMS initial6 +6 SetEm, ordinary/shared texture aliases/2AD/native ownership and cleanup");
}
