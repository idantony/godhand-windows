/* Use the original placed OM sphere and published Take in the same
 * pool as the 25E790 child. No fabricated guest pointer or parent. */
static void transform_scenery_component(gh_disc *disc,gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b,const gh_bundle *bundle,uint8_t *data,size_t bytes)
{
 gh_game_init_state *init=e->b.init,*backup=malloc(sizeof(*backup));
 TM_CHECK(backup&&gh_enemy_entry_standing_transform(e));*backup=*init;
 const gh_boot_work work=*e->b.work;
 gh_hitarea_object *body=&finish->hitareas.units[0];
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES],old_body[0x70],save[GH_CORE_SAVE_BYTES]={0};
 TM_CHECK(body->size<=sizeof(old_body));
 memcpy(saved,a,sizeof(saved));memcpy(old_body,body->bytes,body->size);
 const gh_core_save_view original=e->b.save;e->b.save=(gh_core_save_view){save,sizeof(save)};
 gh_game_title_player player={0};_Alignas(16) uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 TM_CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);tf_put(raw+0x548,0x00640064);
 memcpy(player.view.alias_f0,e->object.view.alias_f0,16);
 gh_room_state room={.active=data,.size=bytes};
 gh_bundle_entry oms;gh_om_scene_placements placements={0};int original_result=0;
 TM_CHECK(!gh_bundle_find(bundle,"OMS",0,&oms));
 (void)gh_om_scene_bind_001c3cb8(&placements,&oms,&original_result);
 for(unsigned kind=0x303;kind<=0x304;kind++){
  size_t n;int added=0;uint8_t *file=load(disc,kind==0x303?"om/om03.dat":"om/om04.dat",&n);
  gh_stage_slots slots={0};gh_game_objects *objects;
  TM_CHECK(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
    !gh_game_objects_add_pinned_001fece0(objects,kind,file,n,&added)&&added&&
    !gh_game_objects_set_file_extent(objects,kind,file,n));
  gh_om_placement_record record={0};unsigned index=0;
  for(;index<placements.count;index++){
   TM_CHECK(!gh_om_scene_record_at(&placements,index,&record));
   if(record.type==kind)break;
  }
  TM_CHECK(index<placements.count);
  gh_om_initializer_bindings initializer={.work=e->b.work,.packet_heap=e->b.packet_heap,
    .fog_rgb=e->b.fog_rgb,.init=init,.shapes=&b->shapes,.player=&player.view};
  uint8_t serial=0;gh_object_resource_bindings resources={0};
  gh_om_factory_bindings fb={.pools=e->b.pools,.work=e->b.work,.room_state=&room,
    .objects=objects,.room_objects=e->b.room_objects,.factory_serial=&serial,
    .resources=&resources,.initializer=&initializer};
  gh_om_factory factory={0};uint32_t pc=0;
  TM_CHECK(!gh_om_factory_bind(&factory,&fb,1)&&
    !gh_om_factory_create_record(&factory,&record,&original_result)&&original_result&&factory.count==1);
  gh_om_object *object=&factory.objects[0];gh_om303_state *om=(gh_om303_state *)object->initialization;
  const uint8_t *rec,*center;gh_collision_pair_shape shape;
  TM_CHECK(!gh_hitarea_node_at(body,0,&rec,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
  tf_put(a+0x54c,0);tf_put(a+0x250,word(a+0x250)&~0x8000u);
  TM_CHECK(om->sphere_created&&!gh_om303_set_position_001c3778(om,center)&&
    !gh_hitarea_object_set_active_001fd668(&om->sphere_unit,1,&pc)&&
    !gh_hitarea_object_set_active_001fd668(body,1,&pc));
  uint32_t pause[2];TM_CHECK(!gh_hitarea_pause_words_from_elf(e->b.boot_elf,e->b.boot_elf_bytes,pause));
  gh_hitarea_frame ledger={0};const gh_hitarea_frame_bindings lb={b->actors,e->b.boot_elf,e->b.boot_elf_bytes,&player.view,pause};
  tf_put((uint8_t*)e->b.work+0xac,0);tf_put((uint8_t*)e->b.work+0xb0,0);
  tf_put(init->object_pool+0xacd0,0);
  TM_CHECK(!gh_frame_counter_advance(e->b.work)&&!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    !gh_hitarea_frame_resume_bound_001fdfd8(init,e->b.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
  const gh_title_player_view *source=NULL;
  TM_CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&object->view&&
    word(body->bytes+0x44)==0x002e0000&&!word(body->bytes+0x4c)&&word(body->bytes+0x60)==3);
  for(unsigned variant=0;variant<2;variant++){
   tf_put(a+0x548,(259u<<16)|330u);tf_put(a+0x2f4,0x02012300);tf_put(a+0x17b4,12);
   tf_put(a+0x16d0,0x04000102);tf_put(a+0x16d4,0x08100000);tf_put(a+0x3ac,variant?0x100:0);
   tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1734,0);tf_put(a+0x1740,0);
   tf_put(a+0x17cc,variant?0x3f800000:0);tf_put(a+0x5b4,0);
   memcpy(a+0x17ca,&(uint16_t){0},2);a[0x17bc]=0;a[0x17bd]=1;init->heat[0x10]=0;
   gh_enemy202_hit_call call={0};gh_game_mt expected=init->random;uint32_t draw;
   for(unsigned bad=0;bad<6;bad++){
    if(bad==0)e->resource.source.generation++;
    if(bad==1)object->handle++;
    if(bad==2)tf_put(body->bytes+0x4c,1);
    if(bad==3)tf_put(body->bytes+0x40,0);
    if(bad==4)tf_put(body->bytes+0x60,1);
    if(bad==5)tf_put(body->bytes+0x44,0x002e000a);
    TM_CHECK(gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,2,&pc)&&
     pc==0x20a178&&!call.phase&&word(a+0x17b4)==12&&!memcmp(&expected,&init->random,sizeof(expected)));
    if(bad==0)e->resource.source.generation--;
    if(bad==1)object->handle--;
    tf_put(body->bytes+0x4c,0);tf_put(body->bytes+0x40,UINT32_MAX);tf_put(body->bytes+0x60,3);
    tf_put(body->bytes+0x44,0x002e0000);
   }
   tf_put(a+0x54c,0x3f800000);
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,2,&pc)&&!call.phase);
   tf_put(a+0x54c,0);
   TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,b->actors,&player.view,2,&pc)&&
    call.phase==5&&call.reacted&&call.effect==0x2e&&word(a+0x2f4)==0x1101&&word(a+0x17ac)==259&&
    !word(a+0x17b4)&&death_half(a+0x54a)==259&&death_half(a+0x17ca)==10&&word(a+0x54c)==0x41700000&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   const gh_actor_motion_bindings *binding=&e->initialize.model.model.motion_owner->b;
   const uint8_t previous_side=a[0x17c3];a[0x17c3]=1;
   for(unsigned row=0x5f8;row<=0x600;row+=8){
    const size_t clip=word(e->resource.bytes+row),seq=word(e->resource.bytes+row+4);
    TM_CHECK(gh_actor_motion_parameters_supported(binding,clip,seq,0,3,2)&&
      !gh_actor_motion_parameters_supported(binding,clip,seq+4,0,3,2)&&
      !gh_actor_motion_parameters_supported(binding,clip,seq,0,2,2)&&
      !gh_actor_motion_parameters_supported(binding,clip,seq,0,3,3));
    tf_put(a+0x17ac,258);
    TM_CHECK(!gh_actor_motion_parameters_supported(binding,clip,seq,0,3,2));
    tf_put(a+0x17ac,259);
   }
   a[0x17c3]=previous_side;
   const uint8_t *thresholds=(const uint8_t*)e->b.boot_elf+(0x3bf160-0xff000);
   object->handle++;
   TM_CHECK(gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,&player.view,thresholds,&pc)&&
    call.phase==5&&!memcmp(&expected,&init->random,sizeof(expected)));
   object->handle--;
   TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=variant?0:8u<<(draw&1);
   for(unsigned r=0;r<3;r++)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   for(unsigned repeat=0;repeat<2;repeat++)TM_CHECK(!gh_enemy_devil_take_post_00208be0(
     &call,e,&finish->hitareas,&player.view,thresholds,&pc)&&call.phase==10&&word(a+0x5b4)==stun&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  }
  TM_CHECK(!gh_hitarea_forget_actor_native(init,&object->view)&&!gh_om_factory_release(&factory));
  gh_game_objects_destroy(objects);free(file);
  *init=*backup;*e->b.work=work;memcpy(a,saved,sizeof(saved));memcpy(body->bytes,old_body,body->size);
 }
 e->b.save=original;free(backup);
 puts("PASS registered EM20 OM303/304 zero-power Take, stale source rejection and stun MT retry");
}
