#include "game_om382.h"
#include "game_scene_exit_leaves.h"
static gh_effect_status om363_ground_emit(void *opaque,const gh_effect_trans_packet *packet)
{
 C(packet&&packet->kind<=GH_EFFECT_PASS_SCENE_CAPTURE&&packet->quad_count<=GH_EFFECT_TRANS_QUAD_CAPACITY);
 ++*(unsigned *)opaque;return GH_EFFECT_OK;
}
/* Generic306528, genuine runtime OM363/model/registry and original CORE EST.
 * The OM382 caller/voice state machine is tested separately by its owners. */
static void test_om363_ground_est(gh_disc *disc,context *ctx,const void *core,size_t core_size,const gh_title_player_view *player)
{
 size_t rn,wn;uint8_t *room_data=load(disc,"st1/r102.dat",&rn),*weapon_data=load(disc,"om/om63.dat",&wn);
 gh_bundle room;C(!gh_bundle_open(room_data,rn,&room));
 gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&room,ctx->heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 C(!gh_hitarea_objects_construct_001fde00(init,NULL)&&!gh_game_object_pool_reset_001fdea8(init));
 gh_boot_work work={.room=0x102,.canonical_rate574=1};gh_game_scene_tables actors={0};
 C(!gh_scene_actors_0012e670(&actors,&room));
 gh_game_math_globals math={0};gh_collision_pairs pairs={0};
 C(!gh_game_math_globals_from_elf(&math,ctx->elf,ctx->elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&
   !gh_collision_pairs_construct_002b8ae0(&pairs,ctx->heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 gh_stage_slots slots={0};gh_game_objects *objects;int added;
 C(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x363,weapon_data,wn,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x363,weapon_data,wn));
 gh_game_prepare prepare={0};gh_room_state room_state;uint8_t game_state=0;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x102,&game_state)&&
   !gh_room_state_select_002bebc8(&prepare,0x102,0,&room_state));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,ctx->heap));
 gh_om_initializer_bindings initializer={.work=&work,.packet_heap=ctx->heap,.fog_rgb=ctx->light->scalar+4,
   .init=init,.shapes=&shapes,.dynamic=&dynamic,.elf=ctx->elf,.elf_bytes=ctx->elf_size,.save=ctx->save};
 uint8_t serial=0;gh_object_resource_bindings resources={0};
 gh_om_factory_bindings fb={.pools=&pools,.work=&work,.room_state=&room_state,.objects=objects,
   .room_objects=objects,.factory_serial=&serial,.resources=&resources,.initializer=&initializer};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&fb,1));
 gh_om_runtime_create create={0};gh_om_object *object=NULL;
 C(!gh_om_factory_create_0030fa98(&factory,&create,0x363,UINT16_MAX,&object)&&object&&
   !gh_om_factory_initialize_runtime_weapon_001c9268(&factory,object));
 gh_om382_state *weapon=(gh_om382_state *)object->initialization;
 uint32_t pc=0;float rate=1;uint8_t phase=1;
 gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.scene_tables=&actors};
 /* Actual release inputs; original falling prefix publishes the landing state. */
 float ground[4];gh_scene_ray_request ray={.mask=2,.flags=0x534,.hit_position=ground,.segmented=1};
 memcpy(ray.from,object->view.alias_f0,12);memcpy(ray.to,object->view.alias_f0,12);
 ray.from[1]+=100;ray.to[1]-=100;int hit=0;
 C(!gh_scene_ray_query_00131e10(&actors,&ray,&hit,&pc)&&hit);
 const float height=ground[1]+.1f;memcpy(object->view.alias_f0+4,&height,4);
 put(object->view.bytes+0x2f4,0);put(object->view.bytes+0x630,0);
 C(gh_om382_move_prefix_001c9860(weapon,&runtime,NULL,&phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   pc==0x2cba48&&phase==3&&w(object->view.bytes+0x2f4)==0x00010000&&
   gh_om_landing_363_owner(&weapon->common.model,&object->view)==object);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
 gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0,0x2d,&est)&&est.bytes&&w(est.bytes)==0x545345);
 const unsigned rows=w(est.bytes+4);C(rows==2);
 gh_game_mt_seed_0030f2b0(&init->random,363);const gh_game_mt before=init->random;
 gh_effect_create_request request={.bank=0,.index=0x2d,.actor=&object->view,.mode=-1,.selector=-1};
 gh_effect_create_call call={0};gh_effect_create_bindings b={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
   .work=&work,.model=&weapon->common.model,.random=&init->random};
 C(!gh_effect_create_begin(&call,&request));
 gh_effect_status status=gh_game_effect_create_00306528(&call,&b);
 C(!status&&call.complete&&call.original_return==1&&call.row==rows);
 C(!gh_game_effect_create_00306528(&call,&b));
 gh_game_mt oracle=before;uint32_t seed;C(!gh_game_mt_next_0030f348(&oracle,&seed));
 C(!memcmp(&oracle,&init->random,sizeof(oracle))&&w(emit+0x220)==seed&&w(emit+0x260+0x220)==0x10);
 const gh_game_mt after_create=init->random;
 gh_effect_emitter_view root,part;
 C(!gh_effect_create_emitter_at(effects,0,&root)&&!gh_effect_create_emitter_at(effects,1,&part));
 C(gh_effect_registered_object_root_emitter_is_bound(effects,&root)&&
   gh_effect_registered_object_emitter_is_bound(effects,&part)&&!root.model&&!root.part&&part.part);
 gh_effect_emitter_view forged=root;forged.serial++;C(!gh_effect_registered_object_root_emitter_is_bound(effects,&forged));
 forged=root;forged.selector=NULL;C(!gh_effect_registered_object_root_emitter_is_bound(effects,&forged));
 forged=root;forged.record=part.record;C(!gh_effect_registered_object_root_emitter_is_bound(effects,&forged));
 forged=root;forged.model=&weapon->common.model;C(!gh_effect_registered_object_root_emitter_is_bound(effects,&forged));
 uint32_t f=0;float world_matrix[16];
 const uint32_t saved_flags=w(root.payload+0x1e8);put(root.payload+0x1e8,1);
 C(!gh_effect_registered_object_root_emitter_is_bound(effects,&root)&&
   gh_effect_node_world_matrix_native(effects,1,0,root.serial,world_matrix,GH_STATIC_BINARY32_REFERENCE,&f)==GH_EFFECT_UNSUPPORTED&&f==0x2b61b0);
 put(root.payload+0x1e8,saved_flags);
 C(!gh_effect_node_world_matrix_native(effects,1,0,root.serial,world_matrix,GH_STATIC_BINARY32_REFERENCE,&f));
 C(world_matrix[0]==1&&world_matrix[5]==1&&world_matrix[10]==1&&world_matrix[15]==1&&world_matrix[12]==0&&world_matrix[13]==0&&world_matrix[14]==0);
 C(!gh_game_effect_create_00306528(&call,&b)&&!memcmp(&after_create,&init->random,sizeof(after_create)));
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t clock=0;
 gh_game_scene_aux profile={0};gh_display_state display={0};gh_game_pl_camera camera={0};
 C(!gh_effects_frame_globals_from_elf(&globals,ctx->elf,ctx->elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,ctx->elf,ctx->elf_size,&pc)&&
   !gh_display_state_from_elf(&display,ctx->elf,ctx->elf_size)&&
   !gh_display_static_initialize_002a48a8(&display,1,0xffff)&&
   !gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 const float target[3]={0,0,0},eye[3]={2,2,5};memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
 const gh_camera_projection_display settings={&display.screen_width,&display.screen_height_bits,
   &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 C(!gh_game_camera_project_00138740(&camera,&settings,&pc));init->active_camera=camera.identity;
 gh_effects_frame_bindings update={.storage=b.storage,.work=&work,.init=init,.current_player=player,.globals=&globals,
   .profile=&profile,.clock=death_sprite_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,
   .policy=GH_STATIC_BINARY32_REFERENCE,.actors=&actors,.camera=&camera,.display=&display};
 gh_stage_textures *textures=NULL;C(!gh_stage_textures_create(&textures));unsigned packets=0;
 const gh_effects_trans_bindings draw={.storage=b.storage,.work=&work,.globals=&globals,.display=&display,
   .policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=om363_ground_emit,
   .context=&packets,.camera=&camera,.init=init,.textures=textures};
 gh_game_effects_frame frame={0};unsigned age=0,children=0;
 /* Landing qualification is transient; existing effects retain the real lifetime. */
 const uint32_t state=w(object->view.bytes+0x2f4);put(object->view.bytes+0x2f4,0x00020000);
 C(!gh_om_landing_363_owner(&weapon->common.model,&object->view)&&
   gh_effect_registered_object_root_emitter_is_bound(effects,&root));
 for(;age<160;age++){
  const gh_effect_status fx=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(fx)fprintf(stderr,"OM363 FX age%u status%u pc%08X em%u esp%u stage%u\n",age,fx,frame.frontier,frame.emitter_index,frame.esp_index,frame.emitter_stage);
  C(!fx);
  gh_game_effects_trans trans={0};const gh_effect_status drawn=gh_game_effects_trans_002fb310(&trans,&draw);
  if(drawn)fprintf(stderr,"OM363 Trans age%u status%u pc%08X\n",age,drawn,trans.frontier);
  C(!drawn);
  unsigned owned=0;
  for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view child;if(!gh_effect_create_esp_at(effects,slot,&child)&&
    (child.record.bytes==est.bytes+16||child.record.bytes==est.bytes+16+0x2f0)){
   C(gh_effect_registered_object_esp_is_bound(effects,&child));children++;owned++;
  }}
  if(!(w(emit+0x26000)&0xc0000000u)&&!owned)break;
 }
 C(age<160&&children&&packets);put(object->view.bytes+0x2f4,state);
 printf("PASS OM363 ground CORE2D real factory/EST root+part, identity rejects, natural expiry age%u\n",age);
 /* Reissue once at the same certified landing, then really destroy its factory.
  * No effect may borrow the stale actor/model after registry retirement. */
 gh_effect_create_call second={0};C(!gh_effect_create_begin(&second,&request)&&
   !gh_game_effect_create_00306528(&second,&b)&&second.complete);
 gh_effect_emitter_view live;C(!gh_effect_create_emitter_at(effects,second.slot,&live));
 C(!gh_om_factory_release(&factory)&&
   gh_effect_create_emitter_at(effects,second.slot,&live)==GH_EFFECT_UNSUPPORTED);
 gh_stage_textures_destroy(textures);
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emit);
 C(!gh_scene_dynamic_release(&dynamic));
 C(!gh_hitarea_shapes_abort(init,&pc)&&!gh_game_object_pool_release_001fdfa8(init,&pc));
 int freed;C(!gh_collision_pairs_free_002a7280(&pairs,&freed)&&freed&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);C(!gh_game_room_pools_release(&pools));free(init);free(room_data);free(weapon_data);
}
