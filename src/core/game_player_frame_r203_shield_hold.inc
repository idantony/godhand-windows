/* 41CE10[15] -> class1/14 ->3BD3CC/11ECB0. The caught PL00
 * borrows its live shield owner's1558 pair; this is not11D4B0. */
static int r203_shield_lender(const gh_player_frame_bindings*b)
{
 gh_enemy_ems_live live={0};
 if(!b->enemies||!b->grab_attacker_handle||b->grab_attacker_retired||!b->grab_attacker||
    gh_enemy_ems_live_at(b->enemies,b->grab_attacker_handle,&live)||!live.enemy202||live.devil||
    live.actor!=&live.enemy202->entry.object||&live.actor->view!=b->grab_attacker||
    live.enemy202->entry.b.init!=b->init||live.enemy202->entry.b.work!=b->work||
    !gh_r203_shield_hold_owner(live.enemy202))return 0;
 const gh_object_view*r=&live.enemy202->entry.resource,*c=&b->grab_resource;
 return r->bytes==c->bytes&&r->size==c->size&&c->file_extent_known&&r->file_extent==c->file_extent&&
    r->source.owner==c->source.owner&&r->source.owner_identity==c->source.owner_identity&&
    r->source.generation==c->source.generation&&r->source.kind==c->source.kind&&
    r->source.bytes==c->source.bytes&&r->source.size==c->source.size;
}
static gh_player_frame_status place_r203_shield_0011edac(gh_game_player_frame*s)
{
 const gh_player_frame_bindings*b=&s->b;gh_title_player_view*p=&b->player->view;
 const gh_title_player_view*a=b->grab_attacker;
 if(!p->alias_f0||!a->alias_f0)return fail(s,0x11edac,GH_PLAYER_FRAME_UNSUPPORTED);
 const float yaw=number(w(p->bytes+0x104));float sn,cs,xyz[4],opposite;uint32_t pc=0;
 if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sn,&cs,GH_STATIC_BINARY32_REFERENCE,&pc))
  return fail(s,pc?pc:0x147988,GH_PLAYER_FRAME_UNSUPPORTED);
 volatile float reversed=yaw+number(0x40490fdb);
 if(gh_id_angle_reference_001f7d48(reversed,&opposite))return fail(s,0x1f7d48,GH_PLAYER_FRAME_NUMERIC);
 /* 11EDD4 writes the attacker to (0,PL00.y,0). VADD at11EE5C
  * adds that point to the yaw-transformed (+.0706,0,-3.9432). */
 const float anchor[3]={0,number(w(p->alias_f0+4)),0};
 const float basis[16]={cs,0,-sn,0,0,1,0,0,sn,0,cs,0,anchor[0],anchor[1],anchor[2],1};
 const float offset[3]={number(0x3d9096bc),0,number(0xc07c5d64)};
 if(gh_scene_at_apply_world_001508d8(basis,offset,xyz))return fail(s,0x30a2b0,GH_PLAYER_FRAME_NUMERIC);
 memcpy(a->alias_f0,anchor,12);memcpy(p->alias_f0,xyz,12);sf(a->bytes+0x104,opposite);
 return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status hurt_r203_shield_0011ecb0(gh_game_player_frame*s)
{
 enum{PREPARE=1,PLACE,BIND,SCORE,CAMERA,SAMPLE,EXIT_CAMERA,ROTATE,TRANSLATE,
      FIRST_DAMAGE,FIRST_VIBRATE,SECOND_TEST,SECOND_DAMAGE,DEATH,DEATH_SCORE,SECOND_VIBRATE,DONE};
 const gh_player_frame_bindings*b=&s->b;gh_title_player_view*actor=&b->player->view;
 const gh_title_player_view*a=b->grab_attacker;uint8_t*p=actor->bytes;uint32_t pc=0;
 if((half(p+0x2f4)!=0x1401&&!(half(p+0x2f4)==0x0401&&s->hurt_phase>=ROTATE))||
    p[0x2f6]>1||p[0x2f7]||!r203_shield_lender(b)||
    (!p[0x2f6]&&s->hurt_phase<ROTATE&&w(a->bytes+0x2f4)!=0x5700))return fail(s,0x11ecb0,GH_PLAYER_FRAME_UNSUPPORTED);
 if(!s->hurt_phase)s->hurt_phase=PREPARE;
 if(s->hurt_phase==PREPARE){
  put(p+0x54c,0x40a00000);put(p+0x250,w(p+0x250)|0x10000u);put(p+0x15f4,w(p+0x15f4)|0x2000u);
  if(!b->solids||gh_collision_solid_set_enabled_001351d8(b->solids,actor,0,&pc))
   return fail(s,pc?pc:0x1351d8,GH_PLAYER_FRAME_UNSUPPORTED);
  b->init->enemies[0x53c]=2;s->hurt_phase=p[0x2f6]?CAMERA:PLACE;
 }
 if(s->hurt_phase==PLACE){
  if(!b->auxiliary_bindings_known||b->aux_698||w(p+0x698))return fail(s,0x12ac28,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status drop=drop_carried_prop_0012b928(s);if(drop)return drop;
  const gh_player_frame_status z=place_r203_shield_0011edac(s);if(z)return z;s->hurt_phase=BIND;
 }
 if(s->hurt_phase==BIND){
  uint32_t target;if(!elf_word(b,0x43a50c,&target)||target!=0x23a51c)return fail(s,0x23a300,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_object_view*r=&b->grab_resource;
  if(!b->initialize_motion)return fail(s,0x23a300,GH_PLAYER_FRAME_UNSUPPORTED);
  /* 23A924/28 pass raw t0=t1=0: no mirror; original2A8578
   * executes2A84A8, represented by release_previous_sequence=1. */
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,
   .resource=r->bytes,.resource_bytes=r->size,.motion_offset=w(r->bytes+0x1558),
   .sequence_candidate_offset=w(r->bytes+0x155c),.release_previous_sequence=1,.rate=b->rate};
  const gh_player_init_status z=b->initialize_motion(b->motion_context,&request,&pc);
  if(z)return fail(s,pc?pc:0x2a8578,z==GH_PLAYER_INIT_UNSUPPORTED?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  put(p+0x15b0,1);put(p+0x15b4,0);sh(p+0x56e,60);s->hurt_phase=SCORE;
 }
 if(s->hurt_phase==SCORE){const gh_player_frame_status z=damage_score_001fa280(s,320);if(z)return z;p[0x2f6]=1;s->hurt_phase=CAMERA;}
 if(s->hurt_phase==CAMERA){
  if(!b->grab_camera)return fail(s,0x124ec0,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status z=b->grab_camera(b->motion_context,b->model,&pc);if(z)return fail(s,pc?pc:0x124ec0,z);
  put(p+0x15f4,w(p+0x15f4)|2u);s->hurt_phase=SAMPLE;
 }
 if(s->hurt_phase==SAMPLE){
  if(!b->advance_motion)return fail(s,0x157c18,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_motion_request request={.player=b->player,.work=b->work,.model=b->model,.resource=b->resource,.resource_bytes=b->resource_bytes,.rate=b->rate};
  const gh_player_frame_status z=b->advance_motion(b->motion_context,&request,&s->motion_ended,&pc);
  if(z)return fail(s,pc?pc:0x157c18,z);s->hurt_phase=ROTATE;
  if(s->motion_ended){if((int16_t)half(p+0x54a)<=0)b->work->flags|=8;else s->hurt_phase=EXIT_CAMERA;}
 }
 if(s->hurt_phase==EXIT_CAMERA){const gh_player_frame_status z=em0a_grab_camera_exit(s,0);if(z)return z;s->hurt_phase=ROTATE;}
 if(s->hurt_phase==ROTATE){if(gh_player_root_rotation_0014f9f0(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))return fail(s,pc?pc:0x14f9f0,GH_PLAYER_FRAME_UNSUPPORTED);s->hurt_phase=TRANSLATE;}
 if(s->hurt_phase==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,b->work,GH_STATIC_BINARY32_REFERENCE,&pc))return fail(s,pc?pc:0x14f928,GH_PLAYER_FRAME_UNSUPPORTED);
  int32_t timer=(int32_t)w(p+0x15b4);if(timer>0)put(p+0x15b4,(uint32_t)--timer);
  if((half(p+0x3ac)&1u)&&timer<=0){put(p+0x15b4,5);s->hurt_phase=FIRST_DAMAGE;}else s->hurt_phase=SECOND_TEST;
 }
 if(s->hurt_phase==FIRST_DAMAGE||s->hurt_phase==SECOND_DAMAGE){
  const int first=s->hurt_phase==FIRST_DAMAGE;volatile float power=number(w(a->bytes+0x76c))*12.0f;
  if(!isfinite(power)||power<0||power>=2147483648.0f)return fail(s,0x12c0f8,GH_PLAYER_FRAME_NUMERIC);
  const gh_player_frame_status z=damage_hp_0012c0f8(s,(int32_t)power);if(z)return z;
  s->hurt_phase=first?FIRST_VIBRATE:(int16_t)half(p+0x54a)<=0?DEATH:SECOND_VIBRATE;
 }
 if(s->hurt_phase==FIRST_VIBRATE){const gh_player_frame_status z=hurt_vibration_0012c348(s,2);if(z)return z;s->hurt_phase=SECOND_TEST;}
 if(s->hurt_phase==SECOND_TEST){if((half(p+0x3ac)&2u)&&w(p+0x15b0)){put(p+0x15b0,0);s->hurt_phase=SECOND_DAMAGE;
   /* The second test follows the first vibration within this same call. */
   volatile float power=number(w(a->bytes+0x76c))*12.0f;
   if(!isfinite(power)||power<0||power>=2147483648.0f)return fail(s,0x12c0f8,GH_PLAYER_FRAME_NUMERIC);
   const gh_player_frame_status z=damage_hp_0012c0f8(s,(int32_t)power);if(z)return z;
   s->hurt_phase=(int16_t)half(p+0x54a)<=0?DEATH:SECOND_VIBRATE;
  }else s->hurt_phase=DONE;}
 if(s->hurt_phase==DEATH){sh(p+0x54a,0);if(!b->death_fade)return fail(s,0x2ca718,GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_player_frame_status z=b->death_fade(b->damage_context,&pc);if(z)return fail(s,pc?pc:0x2ca718,z);s->hurt_phase=DEATH_SCORE;}
 if(s->hurt_phase==DEATH_SCORE){const gh_player_frame_status z=damage_score_001fa280(s,1000);if(z)return z;sh(p+0x434,half(p+0x434)|8u);s->hurt_phase=SECOND_VIBRATE;}
 if(s->hurt_phase==SECOND_VIBRATE){const gh_player_frame_status z=hurt_vibration_0012c348(s,2);if(z)return z;s->hurt_phase=DONE;}
 return s->hurt_phase==DONE?GH_PLAYER_FRAME_OK:fail(s,0x11ecb0,GH_PLAYER_FRAME_UNSUPPORTED);
}
