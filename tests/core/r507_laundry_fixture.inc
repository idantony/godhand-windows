static void r507_wind_advance(gh_game_mt*expected,unsigned count){uint32_t v;while(count--)C(!gh_game_mt_next_0030f348(expected,&v));}
static void check_r507_wind_task(gh_om_factory*f,gh_boot_work*work,gh_game_init_state*init,const gh_motion_ik_globals*ik,
 const gh_om_frame_runtime*runtime,const gh_object_opacity_environment*environment)
{
 uint8_t raw[0x190];memset(raw,0xa5,sizeof(raw));for(unsigned i=0;i<8;i++){uint8_t*p=raw+0x10+0x30*i;memset(p,0,12);memset(p+0x10,0,12);const uint32_t one=0x3f800000;memcpy(p+12,&one,4);memcpy(p+0x1c,&one,4);}
 uint8_t pristine[sizeof(raw)];memcpy(pristine,raw,sizeof(raw));uint32_t pc=0;gh_r507_wind state={0};gh_game_mt expected=init->random;
 gh_om_object*o=f->objects;gh_om041c_state*cloth=(gh_om041c_state*)o->initialization;uint8_t points[8][14*0x50];for(unsigned i=0;i<8;i++)memcpy(points[i],f->objects[i].view.bytes+0x600,sizeof(points[i]));
 for(unsigned bad=0;bad<5;bad++){
  gh_r507_wind denied={0};if(!bad)o->source.type=0x42f;if(bad==1)o->view.bytes[0x214]^=1;if(bad==2)o->resource.source.generation++;if(bad==3)cloth->common.model.native_identity=NULL;if(bad==4)o->view.bytes[0x2fe]^=1;
  C(gh_r507_move_wind_00000cf0(&denied,work,raw,sizeof(raw),f,&init->random,ik,NULL,NULL,&pc)!=GH_R003_OK&&pc==0x2ae218&&!memcmp(raw,pristine,sizeof(raw))&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(!bad)o->source.type=0x430;if(bad==1)o->view.bytes[0x214]^=1;if(bad==2)o->resource.source.generation--;if(bad==3)cloth->common.model.native_identity=&cloth->common.model;if(bad==4)o->view.bytes[0x2fe]^=1;
 }
 /* First call performs all eight original reset poses, forty shared MT
  * draws, then its first interval's position/countdown BEFORE VecRotVec. */
 C(gh_r507_move_wind_00000cf0(&state,work,raw,sizeof(raw),f,&init->random,NULL,NULL,NULL,&pc)==GH_R003_UNSUPPORTED&&pc==0x150830&&state.stage==4&&!state.cursor&&state.pending==o);
 r507_wind_advance(&expected,40);C(!memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(raw,pristine,0x10));
 for(unsigned i=0;i<8;i++){float row[12];memcpy(row,raw+0x10+0x30*i,sizeof(row));C(row[2]==.5f&&row[6]==0&&row[9]==29&&w((uint8_t*)row+12)==0x3f800000&&w((uint8_t*)row+28)==0x3f800000&&w((uint8_t*)row+40)==0xa5a5a5a5&&w((uint8_t*)row+44)==0xa5a5a5a5);memcpy(points[i],f->objects[i].view.bytes+0x600,sizeof(points[i]));}
 uint8_t paused[sizeof(raw)];memcpy(paused,raw,sizeof(raw));
 for(unsigned retry=0;retry<2;retry++)C(gh_r507_move_wind_00000cf0(&state,work,raw,sizeof(raw),f,&init->random,NULL,NULL,NULL,&pc)==GH_R003_UNSUPPORTED&&pc==0x150830&&!memcmp(paused,raw,sizeof(raw))&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_r507_wind copied=state;C(gh_r507_move_wind_00000cf0(&copied,work,raw,sizeof(raw),f,&init->random,ik,NULL,NULL,&pc)==GH_R003_ARGUMENT&&!memcmp(paused,raw,sizeof(raw))&&!memcmp(&expected,&init->random,sizeof(expected)));
 o->resource.source.generation++;C(gh_r507_move_wind_00000cf0(&state,work,raw,sizeof(raw),f,&init->random,ik,NULL,NULL,&pc)!=GH_R003_OK&&pc==0x2ae218&&!memcmp(paused,raw,sizeof(raw))&&!memcmp(&expected,&init->random,sizeof(expected)));o->resource.source.generation--;
 /* Original per-target AddWind expressed directly through the already
  * verified vector and cloth leaves, including the opposite-facing bridge. */
 const int saved_round=fegetround();uint8_t oracle[8][14*0x50];unsigned affected=0,flipped=0;
 for(unsigned i=0;i<8;i++){
  gh_om_object*actor=f->objects+i;float row[12],angles[3],rotation[16],offset[4],direction[4],center[3];memcpy(row,raw+0x10+0x30*i,sizeof(row));memcpy(angles,actor->view.bytes+0x100,12);
  C(!gh_actor_matrix_rotation_00147728(angles,0,rotation,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_scene_at_apply_world_001508d8(rotation,row,offset)&&!gh_scene_at_apply_world_001508d8(rotation,ik->default_axis,direction));
  C(!fesetround(FE_TOWARDZERO));volatile float dot=direction[0]*ik->default_axis[0];volatile float dy=direction[1]*ik->default_axis[1],dz=direction[2]*ik->default_axis[2];dot=dot+dy;dot=dot+dz;
  if(dot<0){flipped++;for(unsigned n=0;n<3;n++)direction[n]=-direction[n];}
  C(!fesetround(FE_TONEAREST));for(unsigned n=0;n<3;n++){float p;memcpy(&p,actor->view.alias_f0+4*n,4);volatile float sum=p+offset[n];center[n]=sum;}
  C(!gh_om041c_add_wind_002ae218((gh_om041c_state*)actor->initialization,center,direction,.7f,row[8]));memcpy(oracle[i],actor->view.bytes+0x600,sizeof(oracle[i]));affected+=memcmp(points[i],oracle[i],sizeof(points[i]))!=0;memcpy(actor->view.bytes+0x600,points[i],sizeof(points[i]));
 }
 C(flipped>0);C(!fesetround(saved_round));
 f->objects[3].resource.source.generation++;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_r507_move_wind_00000cf0(&state,work,raw,sizeof(raw),f,&init->random,ik,NULL,NULL,&pc)!=GH_R003_OK&&pc==0x2ae218&&state.stage==4&&state.cursor==3&&!memcmp(paused,raw,sizeof(raw))&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<8;i++)C(!memcmp(i<3?oracle[i]:points[i],f->objects[i].view.bytes+0x600,sizeof(points[i])));
 }
 f->objects[3].resource.source.generation--;
 C(!gh_r507_move_wind_00000cf0(&state,work,raw,sizeof(raw),f,&init->random,ik,NULL,NULL,&pc)&&!pc&&state.stage==3&&!state.cursor&&!state.pending&&!memcmp(&expected,&init->random,sizeof(expected)));
 for(unsigned i=0;i<8;i++)C(!memcmp(oracle[i],f->objects[i].view.bytes+0x600,sizeof(oracle[i])));
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned tick=1;tick<=1200;tick++){
  if(tick>1){C(!fesetround(modes[tick%4])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));const int exceptions=fetestexcept(FE_ALL_EXCEPT);
   C(!gh_r507_move_wind_00000cf0(&state,work,raw,sizeof(raw),f,&init->random,ik,NULL,NULL,&pc)&&!pc&&fegetround()==modes[tick%4]&&fetestexcept(FE_ALL_EXCEPT)==exceptions);
   if(tick%30==0)r507_wind_advance(&expected,40);C(!memcmp(&expected,&init->random,sizeof(expected)));
  }
  for(unsigned i=0;i<8;i++){gh_om_object*actor=f->objects+i;gh_object_move_request q={.handle=actor->handle,.original_entry=0x182a18,.actor=actor->view};gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,runtime)&&!gh_om_frame_bind_environment(&frame,environment));gh_object_step_status e=gh_om_frame_move(&frame,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);if(e)fprintf(stderr,"R507 wind tick%u actor%u Move%d PC%X\n",tick,i,e,pc);C(!e&&frame.complete&&!memcmp(&expected,&init->random,sizeof(expected)));}
 }
 C(!fesetround(saved_round));for(unsigned i=0;i<8;i++){float timer;memcpy(&timer,raw+0x34+0x30*i,4);C(timer==30);}
 /* Unlike R203's missing single flag, R507 still advances ALL eight wind
  * records and draws forty words when every authored SearchOM is absent. */
 uint8_t names[8][8];for(unsigned i=0;i<8;i++){memcpy(names[i],f->objects[i].view.bytes+0x538,8);f->objects[i].view.bytes[0x538]^=0x80;memcpy(points[i],f->objects[i].view.bytes+0x600,sizeof(points[i]));}
 gh_r507_wind missing={0};memcpy(raw,pristine,sizeof(raw));C(!gh_r507_move_wind_00000cf0(&missing,work,raw,sizeof(raw),f,&init->random,NULL,NULL,NULL,&pc)&&!pc&&missing.stage==3);r507_wind_advance(&expected,40);C(!memcmp(&expected,&init->random,sizeof(expected)));
 for(unsigned i=0;i<8;i++){C(!memcmp(points[i],f->objects[i].view.bytes+0x600,sizeof(points[i])));memcpy(f->objects[i].view.bytes+0x538,names[i],8);}
 printf("PASS R507 CF0 real8laundry: once reset/40MT,1200 wind+fullMove ticks/1640MT,exact8AddWind oracle/opposite yaw%u/affectedfirst%u,4FEnv,pending owner/IK retry,no redraw/reapply,missingALL still40MT\n",flipped,affected);
}
static void check_r507_laundry(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 const unsigned room_id=0x507,kind=0x430,expected=8;
 char path[32];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 char object_path[32];snprintf(object_path,sizeof(object_path),"ol/ol%02x.dat",kind&255);
 size_t file_size;uint8_t *file=load(disc,object_path,&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,kind,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,kind,file,file_size));
 gh_boot_work work={0};work.room=(int16_t)room_id;work.canonical_rate574=1;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;uint8_t serial=0;
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.door_shared=&shared,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,expected));const gh_game_mt before=hitstate->random;

 unsigned count=0;
 for(unsigned i=0;i<placement.count;i++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,i,&row));if(row.type!=kind)continue;
  gh_scene_placement_status e=gh_om_factory_create_record(&factory,&row,&original);if(e)fprintf(stderr,"OL30 row%u Init%d PC%X detail%X\n",i,e,factory.frontier,factory.detail);C(!e&&original&&factory.count==++count);
  gh_om_object*o=factory.objects+count-1;gh_om041c_state*state=(gh_om041c_state*)o->initialization;gh_actor_model*m=&state->common.model;uint8_t*p=o->view.bytes;
  C(i==27+count&&o->view.size==GH_OL30_BYTES&&o->view.original_vtable214==0x422a80&&w(p+0x214)==0x422a80&&gh_om_registered_model_owner(m,NULL)==o&&state->initialized&&state->common.stage==3&&m->part_count==15&&!state->common.hitarea_created&&w(p+0xb10)==6&&w(p+0xb14)==1&&w(p+0xb18)==7);
  C(!memcmp(o->view.alias_f0,row.bytes,12)&&!memcmp(p+0x100,row.bytes+0x10,12));
  float mass=0;for(unsigned n=0;n<14;n++){uint8_t*point=p+0x600+0x50*n;float v;memcpy(&v,point+0x40,4);mass+=v;C(isfinite(v)&&v>0&&point[0x48]==(n<7)&&w(point+12)==0x3f800000);}
  C(fabsf(mass-5)<.00001f);for(unsigned n=0;n<7;n++){C(state->part_bases[n]==1+2*n);const gh_actor_part*part=m->parts+1+2*n;C((w(part->bytes+0x154)&0x18)==0x18);const gh_actor_part*tip=part+1;C(!tip->parent_is_model&&tip->parent==(int)(1+2*n));}
  if(count==1)fprintf(stderr,"OL30 first topology parent0=%d parent1=%d model1=%u\n",m->parts[0].parent,m->parts[1].parent,m->parts[1].parent_is_model);
 }
 C(count==8&&!memcmp(&before,&hitstate->random,sizeof(before)));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));const float rate=1;
 gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.ik_globals=&ik};
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const int initial_round=fegetround();
 for(unsigned i=0;i<count;i++){
  gh_om_object*o=factory.objects+i;gh_actor_model*m=&o->initialization->model;gh_object_move_request q={.handle=o->handle,.original_entry=0x182a18,.actor=o->view};
  for(unsigned n=0;n<6;n++){gh_om_frame_state frame={0};gh_object_move_request bad=q;if(!n)o->resource.source.generation++;if(n==1)o->view.bytes[0x214]^=1;if(n==2)m->native_identity=NULL;if(n==3)o->view.bytes[0x2fe]^=1;if(n==4)bad.original_entry+=8;if(n==5)bad.handle++;
   C(gh_om_frame_move(&frame,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!frame.bound);if(!n)o->resource.source.generation--;if(n==1)o->view.bytes[0x214]^=1;if(n==2)m->native_identity=m;if(n==3)o->view.bytes[0x2fe]^=1;
  }
  uint8_t paused_points[14*0x50];memcpy(paused_points,o->view.bytes+0x600,sizeof(paused_points));gh_om_frame_state frame={0};C(!gh_om_frame_bind_environment(&frame,&env));
  C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x15a190&&!memcmp(paused_points,o->view.bytes+0x600,sizeof(paused_points)));
  C(!gh_om_frame_bind_runtime(&frame,&runtime));
  for(unsigned n=0;n<4;n++){C(!fesetround(modes[n]));for(unsigned tick=0;tick<4;tick++){
   if(n||tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status e=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(e)fprintf(stderr,"OL30 row%u Move%d pc%X phase%u special%u\n",i,e,frontier,frame.phase,frame.special_phase);C(!e&&frame.complete&&frame.phase==8&&frame.special_phase==2&&frame.opacity_complete&&fegetround()==modes[n]&&!memcmp(&before,&hitstate->random,sizeof(before)));
  }}C(!fesetround(initial_round));
  C(memcmp(paused_points,o->view.bytes+0x600,sizeof(paused_points))); /* real gravity/spring evolution */
  gh_om_frame_state late={0};C(!gh_om_frame_bind_runtime(&late,&runtime));C(gh_om_frame_move(&late,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2db6b0&&late.special_phase==2);
  memcpy(paused_points,o->view.bytes+0x600,sizeof(paused_points));for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&late,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2db6b0&&!memcmp(paused_points,o->view.bytes+0x600,sizeof(paused_points))&&!memcmp(&before,&hitstate->random,sizeof(before)));
  C(!gh_om_frame_bind_environment(&late,&env)&&!gh_om_frame_move(&late,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&late.complete&&!memcmp(paused_points,o->view.bytes+0x600,sizeof(paused_points)));
  gh_om_frame_state denied={0};o->view.bytes[0x2f4]=2;C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x182a18&&!denied.complete);o->view.bytes[0x2f4]=0;
 }
 check_r507_wind_task(&factory,&work,hitstate,&ik,&runtime,&env);
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<count;i++){gh_om_object*o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};gh_room_pool_status e=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(e)fprintf(stderr,"OL30 retire%d pc%X prefix%u full%u\n",e,retired.frontier,retired.prefix.stage,retired.stage);C(!e&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);}
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);puts("PASS R507 original8 OL30 constructor/Init/14points7springs/15parts7chains/16full4FEnvMove/noMT/owner negatives/IK+lateopacity resume/fullmode3/heap0");
}
