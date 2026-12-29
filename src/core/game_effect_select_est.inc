static gh_effect_status select_est(gh_effect_create_call*c,const gh_effect_create_bindings*b){
 uint32_t work_flags=w((const uint8_t*)b->work+0x5d8);if((work_flags&0x10000000u)||(!c->request.index&&c->request.bank!=3)){c->original_return=1;c->complete=1;return GH_EFFECT_OK;}
 if(c->request.bank==3){if(!c->configuration_305e88||c->request.actor||c->request.selector!=-1)return fail(c,0x305fb0,GH_EFFECT_UNSUPPORTED);return ambient_est(c);}
 if(c->request.bank==0x58&&c->request.index==0x2c&&c->configuration_nested_scale&&
    r101_wave4_em27_actor(c->request.actor)&&
    (b->work->room!=0x101||!b->model||b->model->work!=b->work||
     !b->model->parts_ready||b->model->root.bytes!=c->request.actor->bytes))
  return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 if(c->request.bank==0x58&&(c->request.index==0x2c||c->request.index==0x5a)&&
    c->configuration_nested_scale&&em27_attack_actor(c->request.actor)&&
    (b->work->room!=0x105||!b->model||b->model->work!=b->work||
     !b->model->parts_ready||b->model->root.bytes!=c->request.actor->bytes))
  return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 if(c->request.bank==0x58&&c->request.index==0x2c&&c->configuration_nested_scale&&
    r200_short_attack_trail_actor(c->request.actor)&&
    (b->work->room!=0x200||!b->model||b->model->work!=b->work||
     !b->model->parts_ready||b->model->root.bytes!=c->request.actor->bytes||
     (h(c->request.actor->bytes+0x640)==14&&!r200_em00_retained_trail_owner(b->model,c->request.actor))))
  return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 gh_effect_view entry;gh_effect_status status=lookup_est(c->owner,c->request.bank,c->request.index,&entry);
 if(status)return fail(c,0x306030,status);
 if(entry.size<16||w(entry.bytes)!=0x545345){c->original_return=0;c->complete=1;return GH_EFFECT_OK;}
 if (b->work->room == 0x700 && c->request.bank == 1 && c->request.index >= 3 && c->request.index <= 5) {
   if (!r700_pillar_request(c, b) || entry.size != 16 + 4 * 0x2f0 || w(entry.bytes + 4) != 4)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 4; i++)
     if (!r700_pillar_row(c->owner, c->request.index,
                          (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if (b->work->room == 0x700 && c->request.bank == 1 && c->request.index >= 13 && c->request.index <= 15) {
   const unsigned index = c->request.index, count = index == 14 ? 4u : 2u;
   static const uint64_t hashes[3][4] = {
       {UINT64_C(0x182363bc2c4e0f7f), UINT64_C(0xa511175c442b4287), 0, 0},
       {UINT64_C(0x171fbb80b8b299ab), UINT64_C(0x7f7c6e6b17862b10), UINT64_C(0xa721741e58accd60),
        UINT64_C(0xd2db17243bf60041)},
       {UINT64_C(0x5658bd3e1fbc204b), UINT64_C(0xc6baad4d6be362b5), 0, 0}};
   if (!r700_sink_request(c, b) || entry.size != 16 + count * 0x2f0 || w(entry.bytes + 4) != count)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < count; i++) {
     uint64_t hash = UINT64_C(14695981039346656037);
     const uint8_t *r = entry.bytes + 16 + i * 0x2f0;
     for (unsigned j = 0; j < 0x2f0; j++)
       hash = (hash ^ r[j]) * UINT64_C(1099511628211);
     if (hash != hashes[index - 13][i])
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
 }
 if (r506_37a_fx_request(c, b)) {
   const gh_om_object *o = gh_om_r506_37a_model_owner(b->model);
   const gh_enemy_entry *parent = o ? o->r506_parent : NULL;
   if (!parent || entry.size != 16 + 0x2f0 ||
       !r506_37a_row_source(&parent->resource.source, c->request.index,
                            (gh_effect_view){entry.bytes + 16, 0x2f0}))
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0xc2&&c->request.index==0xc){
  if(entry.size!=16+0x2f0||w(entry.bytes+4)!=1)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  uint64_t hash=UINT64_C(14695981039346656037);
  for(unsigned i=0;i<0x2f0;i++)hash=(hash^entry.bytes[16+i])*UINT64_C(1099511628211);
  if(hash!=UINT64_C(0x7CED1512B040506F))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 /* R505 RELC24's three world electric groups. Certify immutable original
  * room data before allocation; retain this identity through child lifetime. */
 if (b->work->room == 0x505 && c->request.bank == 1 && c->request.index >= 1 && c->request.index <= 3) {
   static const uint64_t hashes[3] = {UINT64_C(0x04c92c6fd8672801), UINT64_C(0x0df566ee0620c077),
                                      UINT64_C(0x24a0cfe4f50b1d78)};
   if (c->request.actor || b->model || c->request.mode != -1 || c->request.selector != -1 ||
       c->configuration_positioned || c->configuration_nested_scale || !entry.bytes ||
       entry.size < 16 + 5 * 0x2f0 || w(entry.bytes + 4) != 5)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   uint64_t hash = UINT64_C(14695981039346656037);
   for (unsigned i = 0; i < 16 + 5 * 0x2f0; i++)
     hash = (hash ^ entry.bytes[i]) * UINT64_C(1099511628211);
   if (hash != hashes[c->request.index - 1])
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(b->work->room==0x806&&c->request.bank==1&&c->request.index==1){
  if(c->request.actor||c->request.mode!=-1||c->request.selector!=-1||!entry.bytes||entry.size<16+40*0x2f0)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  uint64_t hash=UINT64_C(14695981039346656037);
  for(unsigned k=0;k<16+40*0x2f0;k++)hash=(hash^entry.bytes[k])*UINT64_C(1099511628211);
  if(hash!=UINT64_C(0x7573b4b443638d20))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if (c->configuration_r501_ship) {
   gh_effect_view exact;
   if (!r501_ship_request(c, b) || !r501_ship_est(c->owner, &exact) || entry.bytes != exact.bytes ||
       entry.size != exact.size)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 c->est=entry;c->count=w(c->est.bytes+4);if(c->count>(c->est.size-16)/0x2f0)return fail(c,0x3066d0,GH_EFFECT_BOUNDS);c->config_flags=(w((const uint8_t*)b->work+0x5e4)&0x40)?2:0;
 /*10BD28's real part4 world impact uses CORE03, not an enemy attack
  * group. Authenticate the live collision source and all four original
  * rows before allocation; the detached children keep no PL/ball borrow. */
 if (c->configuration_model && !c->request.bank && c->request.index == 3 && b->work->room == 0x301) {
   static const uint64_t hashes[] = {UINT64_C(0xcb372f24175600f4), UINT64_C(0xd7697c37ffad7e5e),
                                     UINT64_C(0xbc3385bb8044af9b), UINT64_C(0x802dfb14791e4a9d)};
   if (c->configuration_model != b->model || b->model->work != b->work ||
       !gh_r301_cannon_damage_effect(b->model, c) || c->count != 4 || entry.size != 16 + 4 * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 4; i++) {
     uint64_t hash = UINT64_C(14695981039346656037);
     const uint8_t *row = entry.bytes + 16 + i * 0x2f0;
     for (unsigned j = 0; j < 0x2f0; j++)
       hash = (hash ^ row[j]) * UINT64_C(1099511628211);
     if (hash != hashes[i])
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
 }

 if (c->configuration_positioned && !c->request.bank &&
     (c->request.index == 0x12 || c->request.index == 0x55) && b->work->room == 0x501) {
   const uint32_t scale = c->configuration_nested_scale;
   if (c->request.actor || c->request.mode != -1 || c->request.selector != -1 ||
       !c->configuration_scale_explicit ||
       (c->request.index == 0x12 ? scale != 0x40000000u : (scale != 0x3f800000u && scale != 0x40000000u)) ||
       c->configuration_positioned_yaw || c->count != 8 || entry.size < 16 + 8 * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   uint64_t hash = UINT64_C(14695981039346656037);
   for (unsigned i = 0; i < 16 + 8 * 0x2f0; i++)
     hash = (hash ^ entry.bytes[i]) * UINT64_C(1099511628211);
   if (hash != (c->request.index == 0x12 ? UINT64_C(0x50f16f6abd78b864) : UINT64_C(0x07ab57e531b91e53)))
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if (c->request.bank == 0x58 && r607_attack_rows(c->request.index)) {
   const uint8_t *record = b->model ? gh_effect_r607_attack_record(b->model, c->request.actor) : NULL;
   if (!record || record[8] != c->request.index || c->configuration_model != b->model ||
       b->model->work != b->work || c->request.mode || c->request.selector != -1 ||
       c->configuration_nested_scale != w(c->request.actor->bytes + 0x114) ||
       c->count != r607_attack_rows(c->request.index))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < c->count; i++)
     if (!r607_attack_row(c->owner, c->request.index,
                          (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(b->model&&b->model->root.original_vtable214==0x4272f8){
  if(!gh_om350_effect_request(b->model,c)||b->model->work!=b->work||c->count!=7)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<7;i++)if(!om350_effect_record(c->owner,0x00020001,(gh_effect_view){entry.bytes+16+i*0x2f0,0x2f0}))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }

 if (b->work->room == 0x700 && c->request.bank == 1 && c->request.index == 0xb) {
   if (!gh_ol0e_break_effect_request(b->model, c) || b->model->work != b->work || c->count != 7)
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 7; i++)
     if (!om350_effect_record(c->owner, 0x000b0001u, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x206){
  const gh_om_object *o=gh_om3ae_registered_owner(b->model,NULL);
  if(!o||!gh_om3ae_init_effect_request(b->model,c)||b->model->work!=b->work||c->count!=2||
     ((const gh_om382_state*)o->initialization)->pod_effects!=c->owner)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<2;i++)if(!om3ae_effect_record(c->owner,0x00010206u,
      (gh_effect_view){entry.bytes+16+i*0x2f0,0x2f0}))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x27d){
  const gh_om_object *o=gh_ol25_registered_owner(b->model,NULL);
  if(!o||!gh_ol25_init_effect_request(b->model,c)||b->model->work!=b->work||c->count!=15||
   ((const gh_ol25_state*)o->initialization)->effects!=c->owner)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<15;i++)if(!om425_effect_record((const gh_ol25_state*)o->initialization,
    (gh_effect_view){entry.bytes+16+i*0x2f0,0x2f0}))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if (c->request.bank == 1 && (om359_sequence_index(c->request.index) || c->request.index == 0xa) &&
     c->request.actor && c->request.actor->size == 0xa00 && h(c->request.actor->bytes + 0x2fe) == 0x359) {
   const int debris = c->request.index == 0xa;
   if (!(debris ? gh_om359_control_effect_request(b->model, c)
                : gh_om359_sequence_effect_request(b->model, c)) ||
       b->model->work != b->work || c->count != om359_est_count(c->request.index))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < c->count; i++)
     if (!om359_effect_record(c->owner, c->request.index << 16 | 1u,
                              (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==1&&(c->request.index==3||c->request.index==0xb)&&c->request.actor&&
    c->request.actor->size>=0x300&&(w(c->request.actor->bytes+0x2fc)>>16)==0x359){
  if(!gh_om359_init_effect_request(b->model,c)||b->model->work!=b->work||
     c->count!=(c->request.index==3?1u:3u))return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)if(!om359_effect_record(c->owner,c->request.index<<16|1u,
      (gh_effect_view){entry.bytes+16+i*0x2f0,0x2f0}))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }

 if (c->request.bank == 0xcd &&
     (c->request.index == 0x19 || c->request.index == 0x1a || c->request.index == 0x13)) {
   const unsigned count = c->request.index == 0x19 ? 3u : c->request.index == 0x1a ? 4u : 7u;
   const int issued = b->model && (c->request.index == 0x1a ? gh_om_r700_373_effect_request(b->model, c)
                                                            : gh_om_r700_36a_effect_request(b->model, c));
   if (!issued || b->model->work != b->work ||
       (b->work->room != 0x700 && (b->work->room != 0x401 || c->request.index == 0x1a)) ||
       c->count != count || entry.size != 16 + count * 0x2f0)
     return fail(c, 0x306528, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < count; i++) {
     const gh_effect_view row={entry.bytes+16+i*0x2f0,0x2f0};
     if (!(c->request.index==0x1a?om373_effect_row(c->owner,c->request.index,row):om36a_effect_row(c->owner,c->request.index,row)))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
 }
 if (c->request.bank == 0xbd && c->request.index == 0x1f && b->model && b->model->work &&
     b->model->work->room == 0x704) {
   if (!gh_om_r202_dagger_effect_request(b->model, c) || b->work != b->model->work || c->count != 3)
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 3; i++)
     if (!om365_effect_record(c->owner, 0x001f00bdu, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&(c->request.index==0x51||c->request.index==0x53)&&c->request.actor&&b->model&&b->model->work&&b->model->work->room==0x202){
  if(!gh_om_r202_dagger_effect_request(b->model,c)||b->work!=b->model->work||c->count!=(c->request.index==0x51?3u:1u))return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)if(!om365_effect_record(c->owner,c->request.index<<16|0x58u,(gh_effect_view){entry.bytes+16+i*0x2f0,0x2f0}))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x177&&c->request.actor&&c->request.actor->bytes&&
    c->request.actor->size>=0x300&&(w(c->request.actor->bytes+0x2fc)>>16)==0x31f){
  if(!gh_om31f_cycle_effect_request(b->model,c)||c->count!=2||b->model->work!=b->work)
   return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<2;i++)if(!om31f_impact_record(c->owner,0x00010177u,
      (gh_effect_view){entry.bytes+16+i*0x2f0,0x2f0}))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(b->work->room==0x404&&c->request.bank==1&&c->request.index==1){
  if(!gh_om31f_init_effect_request(b->model,c)||c->count!=1||!om31f_effect_record(c->owner,0x10001,(gh_effect_view){entry.bytes+16,0x2f0}))return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 }
 if(b->work->room==0x204&&c->request.bank==1&&(c->request.index==1||c->request.index==2)){
  const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om3bb_registered_owner(b->model,&factory);
  if(!object||c->request.actor!=&object->view||b->model->work!=b->work||
     c->request.mode||c->request.selector!=-1||c->count!=(c->request.index==1?6u:2u))
   return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)if(!om3bb_effect_record(c->owner,c->request.index<<16|1u,
      (gh_effect_view){entry.bytes+16+i*0x2f0,0x2f0}))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }

 if(actor_ambient_request(&c->request)){
  if(!actor_ambient_request_bound(c,b))return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  if(c->count!=2)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i)
   if(!enemy_ambient_row(c->owner,c->request.index,(gh_effect_view){entry.bytes+16+i*0x2f0,0x2f0}))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(enemy_pressure_request(&c->request)){
  if(!enemy_pressure_request_bound(c,b))return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  if(c->count!=(c->request.index==7?2u:3u))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)
   if(!enemy_ambient_row(c->owner,c->request.index,(gh_effect_view){entry.bytes+16+i*0x2f0,0x2f0}))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&(c->request.index==0x1a||c->request.index==0x1b||
    c->request.index==0x1c||c->request.index==0x23)&&
    (r102_charge_actor(c->request.actor)||
     shared_charge_owner(c->configuration_model,c->request.actor,c->request.index))){
  const int registered=shared_charge_owner(c->configuration_model,c->request.actor,c->request.index);
  if(gh_r202_charge_model(c->configuration_model,c->request.actor)&&!r202_charge_effect_request(c->configuration_model,&c->request))return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
  if((!registered&&b->work->room!=0x102)||!b->model||b->model->work!=b->work||
     !b->model->parts_ready||b->model->root.bytes!=c->request.actor->bytes||
     !c->configuration_nested_scale||c->request.selector!=-1||c->count!=1||
     (c->request.index==0x1a?(c->request.mode!=-1&&c->request.mode!=0):
      c->request.index==0x1c?c->request.mode!=-1:c->request.mode!=0))
   return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
  const uint8_t *row=entry.bytes+16;
  if(c->request.index==0x23?!gh_effect_r102_charge_shake_row(c->owner,row):
     (w(row)!=0x1e3e8010u||w(row+4)!=0x00c00000u||row[0xbe]||
      row[0x128]||row[0x133]!=0x1a||row[0x136]))
    return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if (c->request.bank == 0xbd && c->request.index == 4) {
   if (!r704_take4d_request(c, b->model) || b->model->work != b->work || c->count != 1 ||
       entry.size != 16 + 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   uint64_t hash = UINT64_C(14695981039346656037);
   for (unsigned j = 0; j < 0x2f0; j++)
     hash = (hash ^ entry.bytes[16 + j]) * UINT64_C(1099511628211);
   if (hash != UINT64_C(0x2af7766934d3502a))
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 /* 1B9E18/1B9624 copy the projectile's actual world point into
  * SetEffectPos(AE,7/8,NULL,p,1,-1). No actor/model borrow survives
  * this positioned emission; the original bank's EST owns its rows. */
 if (c->request.bank == 0xae && (c->request.index == 7 || c->request.index == 8)) {
   static const uint64_t tail[] = {UINT64_C(0x3aa7a632e0150cfe), UINT64_C(0xb66001eeffb062a1)};
   static const uint64_t impact[] = {UINT64_C(0x05828c4d3a9920ad), UINT64_C(0x3da13c8ed1f0a311),
                                     UINT64_C(0x5796da33739d10c3), UINT64_C(0x25580d7c7a487bf3),
                                     UINT64_C(0xdcd33cce80837736), UINT64_C(0x1f7330e7016bb328),
                                     UINT64_C(0x1b9856c79137357c)};
   const unsigned count = c->request.index == 7 ? 2u : 7u;
   if (!b->model || b->model->work != b->work || !gh_om3be_em56_effect_request(b->model, c) ||
       c->request.actor || c->request.mode != -1 || c->request.selector != -1 ||
       !c->configuration_positioned || c->configuration_positioned_yaw || c->configuration_model ||
       c->configuration_scale_explicit || c->configuration_nested_scale || c->count != count ||
       entry.size != 16 + (size_t)count * 0x2f0)
     return fail(c, 0x306838, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < count; i++) {
     const uint8_t *r = entry.bytes + 16 + (size_t)i * 0x2f0;
     uint64_t hash = UINT64_C(0xcbf29ce484222325);
     for (unsigned j = 0; j < 0x2f0; j++)
       hash = (hash ^ r[j]) * UINT64_C(0x100000001b3);
     if (hash != (c->request.index == 7 ? tail[i] : impact[i]))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
 }
 if (c->request.bank == 0xbd && c->request.index == 3) {
   static const uint64_t hashes[] = {UINT64_C(0x6d116b3bcdc904d6), UINT64_C(0x5d8d2b89921e3e19),
                                     UINT64_C(0x69ee51db4248b06e)};
   if (!gh_om3be_r704_impact_request(b->model, c) || b->model->work != b->work || c->count != 3 ||
       entry.size != 16 + 3 * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 3; i++) {
     const uint8_t *row = entry.bytes + 16 + i * 0x2f0;
     uint64_t hash = UINT64_C(14695981039346656037);
     for (unsigned j = 0; j < 0x2f0; j++)
       hash = (hash ^ row[j]) * UINT64_C(1099511628211);
     if (hash != hashes[i])
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
 }
 if (!c->request.bank && c->request.index == 0x3c && b->model &&
     gh_om3be_em56_init_effect_request(b->model, c)) {
   if (b->model->work != b->work || !c->request.actor || w(c->request.actor->bytes + 0x610) != 26 ||
       c->count != 4 || entry.size != 16 + 4 * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 4; i++)
     if (!em56_core3c_row(c->owner, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if (c->request.bank == 0xbd && c->request.index == 2) {
   int issued = gh_om3be_r704_launch_request(b->model, c);
   if (c->configuration_r704_projectile) {
     gh_effect_esp_view parent;
     const gh_actor_model *m = b->model;
     const gh_title_player_view *a = c->request.actor;
     issued = m && a && m->native_identity == m && m->bound && m->parts_ready &&
              m->root.bytes == a->bytes && a->original_vtable214 == 0x44b840 && a->size >= 0x4e0 &&
              h(a->bytes + 0x2fe) == 0x500 && c->request.mode == -1 && c->request.selector == -1 &&
              c->configuration_nested_group == 1 && c->configuration_nested_scale == 0x3f800000u &&
              !(c->configuration_nested_flags & ~2u) &&
              !gh_effect_create_esp_at(c->owner, c->configuration_r704_projectile_parent_slot_plus_one - 1,
                                       &parent) &&
              parent.serial == c->configuration_r704_projectile_parent_serial && parent.type == 0x14 &&
              parent.payload && w(parent.payload + 0x23a) == 0x200bdu &&
              gh_effect_registered_object_esp_is_bound(c->owner, &parent);
   }
   if (!issued || !b->model || b->model->work != b->work || c->count != 4 || entry.size < 16 + 4 * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 4; i++)
     if (!r704_projectile_row(entry.bytes + 16 + i * 0x2f0, i))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0xc2&&c->request.index==0xd){
  if(!gh_om3be_r801_spread_request(b->model,c,NULL)||b->model->work!=b->work||
     c->count!=3||entry.size<16+3*0x2f0)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<3;i++)if(!r801_spread_row(entry.bytes+16+i*0x2f0,i))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if (c->request.bank == 0xc8 && r301_em70_c807_est(c->request.index)) {
   const gh_om_object *o = b->model ? gh_om3be_r301_em70_registered_owner(b->model, NULL) : NULL;
   const gh_om3be_state *state = o ? (const gh_om3be_state *)o->initialization : NULL;
   if (!o || b->model->work != b->work || !gh_om3be_r301_em70_launch_request(b->model, c) ||
       c->request.actor != &o->view || c->request.mode || c->request.selector != -1 ||
       c->configuration_model || c->configuration_nested_scale || c->count != 1 ||
       c->request.index != r301_em70_projectile_member(w(o->view.bytes + 0x610)) ||
       entry.bytes != state->em70_resource.bytes + r301_em70_c807_est(c->request.index) ||
       entry.size != 0x300 || !r301_em70_c807_record((gh_effect_view){entry.bytes + 16, 0x2f0}))
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if (c->request.bank == 0xb8 && c->request.index == 4) {
   if (!b->model || b->model->work != b->work || !gh_om3be_em60_launch_request(b->model, c) ||
       c->request.mode || c->request.selector != -1 || c->count != 4 || entry.size != 16 + 4 * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 4; i++)
     if (!em60_ranged_projectile_row(c->owner, 4, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if (c->request.bank == 0xc8 && c->request.index == 3 && b->work && b->work->room == 0x301) {
   const gh_om3be_state *state = r301_em70_c803_request(c, b);
   if (!state || c->count != 8 || entry.size != 16 + 8 * 0x2f0 ||
       entry.bytes != state->em70_resource.bytes + 0x4991d0u)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 8; ++i)
     if (!r301_em70_c803_source(&state->em70_resource.source,
                                (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if (gh_om3be_em60_impact_request(b->model, c)) {
   const unsigned bank = c->request.bank, count = bank == 0xb8 ? 8u : 5u;
   if (b->model->work != b->work || c->request.actor || !c->configuration_positioned ||
       c->request.mode != -1 || c->request.selector != -1 || c->count != count ||
       entry.size != 16 + count * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < count; i++)
     if (!em60_projectile_impact_row(c->owner, bank, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else if (em60_native_sequence_request(c, b)) {
   const unsigned tag=c->request.bank|(c->request.index<<16);
   unsigned count = boss_part_count(tag);
   if (!count || c->count != count || entry.size != 16 + count * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < count; i++)
     if (!boss_part_row(c->owner, tag,
                          (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0},b->model))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else if (r801_a9_request(c, b)) {
   /* C2:09 is one-based TBL1 entry9, six original ESP15 rows.
    * It is not entry10's ten-row A9 group. */
   if (c->request.index == 5 || c->request.index == 6) {
     const unsigned count = c->request.index == 5 ? 2u : 10u;
     if (c->count != count || entry.size != 16 + (size_t)count * 0x2f0)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     for (unsigned i = 0; i < count; i++)
       if (!r801_a4_effect_row((gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}, c->request.index, i))
         return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   } else if (c->request.index == 9) {
     if (c->count != 6 || entry.size != 16 + 6 * 0x2f0)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     for (unsigned i = 0; i < 6; i++)
       if (!r801_a8_effect_row((gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}, i))
         return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   } else if (c->request.index == 0xf || c->request.index == 0x20) {
     const unsigned count = c->request.index == 0xf ? 60u : 54u;
     if (c->count != count)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     for (unsigned i = 0; i < count; i++)
       if (!r801_ab_row((gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}, c->request.index, i))
         return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   } else {
     const int a3 = c->request.index == 0x1d || c->request.index == 0x1e;
     const unsigned count = a3                        ? 5u
                            : c->request.index == 7   ? 16u
                            : c->request.index == 0xa ? 10u
                                                      : 12u,
                    base = c->request.index == 7     ? 22u
                           : c->request.index == 0xa ? 0u
                                                     : 10u;
     static const unsigned a3_rows[2][5] = {{38, 39, 40, 41, 42}, {38, 39, 43, 44, 45}};
     if (c->count != count)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     for (unsigned i = 0; i < count; i++)
       if (!r801_a9_row((gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0},
                        a3 ? a3_rows[c->request.index == 0x1e][i] : base + i))
         return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
 } else if (r704_fx_request(c, b) || r704_nested_request(c, b)) {
   const unsigned n = r704_fx_count(c->request.index);
   if (c->count != n || entry.size != 16 + n * 0x2f0u)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < n; i++)
     if (!r704_fx_row(c->owner, c->request.index, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else if (r406_attack_request(c, b)) {
   const unsigned n = gh_r406_attack_est_count(c->request.index);
   if (!gh_r406_attack_est_extent(c->request.index, c->count, entry.size))
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < n; i++)
     if (!r406_attack_row(c->owner, c->request.index,
                          (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else if (late_part_request(c, b)) {
   if (r700_wave_body_foot_request(c, b)) {
     if (c->count != 1 || !late_part_row(c->owner, 8, (gh_effect_view){entry.bytes + 16, 0x2f0}))
       return fail(c, 0x306900, GH_EFFECT_UNSUPPORTED);
     c->config_flags = 0;
   } else {
     if (c->count != (c->request.bank == 0xbd && c->request.index == 0x28 ? 3u
                      : c->request.index == 0x26                          ? 5u
                      : c->request.index == 0x1b                          ? 4u
                                                                          : 1u))
       return fail(c, 0x306900, GH_EFFECT_UNSUPPORTED);
     for (unsigned i = 0; i < c->count; i++)
       if (!late_part_row(c->owner, late_part_profile((uint32_t)c->request.index << 16 | c->request.bank),
                          (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
         return fail(c, 0x306900, GH_EFFECT_UNSUPPORTED);
     c->config_flags = 0;
   }
 } else if (r703_attack_request(c, b)) {
   const uint64_t *hashes = r703_attack_hashes(c->request.index);
   if (!hashes || c->count != 2)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 2; i++) {
     uint64_t hash = UINT64_C(14695981039346656037);
     const uint8_t *row = entry.bytes + 16 + i * 0x2f0;
     for (unsigned j = 0; j < 0x2f0; j++)
       hash = (hash ^ row[j]) * UINT64_C(1099511628211);
     if (hash != hashes[i])
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
 } else if (r302_attack_request(c, b)) {
   const unsigned rows = c->request.index == 4 ? 16u : 7u;
   if (c->count != rows)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < rows; i++)
     if (!r302_attack_row(c->owner, c->request.index,
                          (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else if (gh_om371_sequence_effect_request(b->model, c)) {
   const unsigned count = c->request.bank == 0 ? 1u : 7u;
   if (b->work != b->model->work || c->count != count || entry.size < 16 + (size_t)count * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < count; i++)
     if (!om371_effect_record(c->owner, c->request.index << 16 | c->request.bank,
                              (gh_effect_view){entry.bytes + 16 + (size_t)i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   c->config_flags = 0;
 } else if (gh_om3b8_init_effect_request(b->model, c)) {
   static const uint64_t hashes[] = {UINT64_C(0x51C4C49B551D9F6D), UINT64_C(0x13346FCBC092267F),
                                     UINT64_C(0x7BB9943FA70A9540), UINT64_C(0x2FA7A3C5D969D5D1),
                                     UINT64_C(0xF5454E2F381E61B7), UINT64_C(0xDF446E87142ED561),
                                     UINT64_C(0xE8F17ACA3564DC95)};
   const unsigned second = c->request.index == 9, count = second ? 5u : 2u, start = second ? 2u : 0u;
   if (c->count != count)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < count; i++) {
     uint64_t hash = UINT64_C(14695981039346656037);
     const uint8_t *row = entry.bytes + 16 + (size_t)i * 0x2f0;
     for (unsigned j = 0; j < 0x2f0; j++)
       hash = (hash ^ row[j]) * UINT64_C(1099511628211);
     if (hash != hashes[start + i])
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
 } else if (r202_melee_request(c, b)) {
   const unsigned member = c->request.index, count = member == 0x14   ? 13
                                                     : member == 0x16 ? 9
                                                     : member == 0x13 ? 4
                                                     : member == 2 || member == 8
                                                         ? 10
                                                         : em03_melee_est_lines(member);
   if (!count || c->count != count)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < count; ++i)
     if (!(member == 0x16   ? em03_selector22_est_row(entry.bytes + 16 + i * 0x2f0, i)
           : member == 0x13 ? em03_selector21_est_row(entry.bytes + 16 + i * 0x2f0, i)
           : member == 2 || member == 8 || member == 0x14
               ? em03_sequence_effect_row(member, entry.bytes + 16 + i * 0x2f0, i)
               : em03_melee_est_row(member, entry.bytes + 16 + i * 0x2f0, i)))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else if (r202_run_request(c, b)) {
   if (c->count != 3)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 3; ++i)
     if (!em03_sequence_effect_row(0xb, entry.bytes + 16 + i * 0x2f0, i))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else if (r203_shield_request(c, b)) {
   if (c->count != 17)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 17; i++)
     if (!r203_shield_row(c->owner, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else if (r203_hold_request(c, b)) {
   const unsigned count=!c->request.bank&&c->request.index==0x3a?3u:10u;
   if(c->count!=count)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
   for(unsigned i=0;i<count;i++)
     if (!r203_hold_row(c->owner, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else if (r203_evade_request(c, b)) {
   /*Cold EST admission only; no hashes on emitter/ESP hot paths. */
   if (c->request.bank == 0x58 && (c->request.index == 0xba || c->request.index == 0xbb)) {
     if (entry.size < 16 + 2 * 0x2f0)
       return fail(c, 0x3066d0, GH_EFFECT_BOUNDS);
     uint64_t hash = UINT64_C(14695981039346656037);
     for (size_t i = 0; i < 16 + 2 * 0x2f0; i++)
       hash = (hash ^ entry.bytes[i]) * UINT64_C(1099511628211);
     if (hash != (c->request.index == 0xba ? UINT64_C(0x67548a36f68fdd3c) : UINT64_C(0xfb7cc912ed62d10c)))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
   if (c->request.bank == 0x64) {
     const unsigned index = c->request.index, count = index == 1                   ? 8u
                                                      : index == 2                 ? 2u
                                                      : (index == 4 || index == 5) ? 6u
                                                                                   : 0u;
     if (!count || c->count != count || entry.size < 16 + count * 0x2f0)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     /*Authenticate the actual registered64 table against this actor's own
     *EFF at DAT+1EA8, not a similarly numbered unrelated bank. */
     const gh_enemy_entry *actor = b->model->enemy_entry;
     gh_bundle_entry eff, tbl;
     gh_bundle bundle;
     if (!actor || !r805_effect_owner(b->model, c->request.actor) ||
         gh_enemy_resource_directory_entry(&actor->resource, 0x1ea8, "EFF", &eff) ||
         gh_bundle_open(eff.bytes, eff.size, &bundle) || gh_bundle_find(&bundle, "TBL", 1, &tbl))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     const gh_effect_resource *registered = NULL;
     for (unsigned i = 0; i < 64; i++)
       if (c->owner->resources[i].kind == 0x64) {
         registered = c->owner->resources + i;
         break;
       }
     if (!registered || registered->tbl1.bytes != tbl.bytes || registered->tbl1.size != tbl.size)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     /*Full immutable EST proof is cold-only. Runtime row checks use the
     *literal native record fields and retained source generation above. */
     uint64_t hash = UINT64_C(14695981039346656037);
     for (size_t i = 0; i < 16 + count * 0x2f0; i++)
       hash = (hash ^ entry.bytes[i]) * UINT64_C(1099511628211);
     if (hash != (index == 4   ? UINT64_C(0xa63d5b259e8b4399)
                  : index == 5 ? UINT64_C(0xc8948be5ce4ac239)
                  : index == 1 ? UINT64_C(0x94f6b9608fa7d6ef)
                               : UINT64_C(0x697774eacdf50393)))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
   if (c->request.bank == 0x58 && c->request.index >= 0x68 && c->request.index <= 0x6b) {
     static const uint64_t hashes[4] = {UINT64_C(0xb410eb1b9eff471e), UINT64_C(0x540118cd73e63d10),
                                        UINT64_C(0xa2f551ce72609b73), UINT64_C(0x0ce5dc02266f21bb)};
     if ((!r805_effect_owner(b->model,c->request.actor)&&
          !r301_em0c_effect_owner(b->model,c->request.actor))||
         c->count != 3 || entry.size < 16 + 3 * 0x2f0)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     uint64_t hash = UINT64_C(14695981039346656037);
     for (size_t i = 0; i < 16 + 3 * 0x2f0; i++)
       hash = (hash ^ entry.bytes[i]) * UINT64_C(1099511628211);
     if (hash != hashes[c->request.index - 0x68])
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
   const struct r701_fx_table *r701 = r701_fx_table(r203_capture_member(c));
   if (c->request.bank == 0x58 && r701) {
     if (entry.size < 16 + r701->count * 0x2f0)
       return fail(c, 0x3066d0, GH_EFFECT_BOUNDS);
     uint64_t hash = UINT64_C(14695981039346656037);
     for (size_t i = 0; i < 16 + r701->count * 0x2f0; i++)
       hash = (hash ^ entry.bytes[i]) * UINT64_C(1099511628211);
     if (hash != r701->hash)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
   if (c->count != r203_sequence_rows(r203_capture_member(c)))
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < c->count; i++)
     if (!r203_evade_row(c->owner, r203_capture_member(c), (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 } else
   /* The timed strike uses the shared EM0A row checks below. */
   if (entrance_effect_request(b->model, &c->request)) {
     static const uint64_t em79[] = {UINT64_C(0xc881cd085728ad9f), UINT64_C(0xa4836d4a24016ef6),
                                     UINT64_C(0xa4a5be983c86547d), UINT64_C(0xef789cea7df80490),
                                     UINT64_C(0xee01f6891412b524)};
     const int r506 = c->request.bank==0x6f&&c->request.index==0x12;
     const int r804 = c->request.bank == 0xd0;
     const int r701 = c->request.bank==0x58 && c->request.index==0x9a;
     static const uint64_t em26[]={UINT64_C(0xe2cc1bab8756ce89),UINT64_C(0xbc041cc19b0aadca),
       UINT64_C(0x7474a8f0068f5a7a),UINT64_C(0x8e679219d50aad47),UINT64_C(0x9ee6fd38d7a0444f)};
     static const uint64_t pairs[4][3] = {
         {UINT64_C(0xa6e7a0e0ba4c403d), UINT64_C(0xdd3fe8470457fedf), UINT64_C(0x6ebcf2de318c3bf4)},
         {UINT64_C(0x00399e0110b4fda1), UINT64_C(0x8d83ba0e28308d89), UINT64_C(0xe6e85d2bcb57b75f)},
         {UINT64_C(0xaefbf8213e3229cf), UINT64_C(0x4bb7a2db18e7bb3b), UINT64_C(0xcf79ef258371fd23)},
         {UINT64_C(0x5ca52e6a039159b4), UINT64_C(0x730c8eecf06e0795), UINT64_C(0x14a8d355b21a30cb)}};
     const int strike = r804 && c->request.index < 5;
     static const uint64_t hashes[] = {UINT64_C(0xAEDE3CCF01E21EBE), UINT64_C(0xB9DFFB82CBB34CF9),
                                       UINT64_C(0x7EF2013D2F6076B9), UINT64_C(0x8F43A233272BFA56)};
     if (c->count != (r506?14u:r701?5u:strike?3u:r804?5u:4u) || c->configuration_model != b->model || !c->configuration_nested_scale)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     for (unsigned i = 0; i < c->count; i++) {
       const uint8_t *row = entry.bytes + 16 + (size_t)i * 0x2f0;
       uint64_t hash = UINT64_C(14695981039346656037);
       for (unsigned k = 0; k < 0x2f0; k++)
         hash = (hash ^ row[k]) * UINT64_C(1099511628211);
       if (r506?!gh_r506_entry_est_row(entry.bytes,entry.size,row,0x2f0):
           hash != (r701?em26:strike?pairs[c->request.index-1]:r804?em79:hashes)[i])
         return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     }
   } else if (c->configuration_model && c->request.bank == 0x58 && street_attack_index(c->request.index)) {
     if (c->configuration_model != b->model || !street_attack_request(b->model, &c->request))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   } else if (r603_c8_request(c, b)) {
     /* Shared attack indices also exist in street packs. C8 belongs to
      * the registered EM70 model. Check the whole group before allocation. */
     if (!c->count || entry.size != 16 + (size_t)c->count * 0x2f0)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     for (unsigned i = 0; i < c->count; i++)
       if (!r603_c8_row(c->owner, b->model, c->request.actor, c->request.index,
                        (gh_effect_view){entry.bytes + 16 + (size_t)i * 0x2f0, 0x2f0}))
         return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   } else if (c->configuration_model && !gh_om3be_em60_impact_request(b->model,c) &&
              !gh_r301_cannon_damage_effect(b->model,c) &&
              !em56_counter70_request(c, b) &&
              !(c->request.bank == 0x58 && c->request.index == 0x66 && c->configuration_nested_scale &&
                c->configuration_model == b->model && r205_em1a_melee_owner(b->model, c->request.actor) &&
                gh_r205_em1a_melee_effect_record(b->model->motion_owner)) &&
              !(c->request.bank == 0x58 && c->request.index == 0x66 && !c->request.mode &&
                c->request.selector == -1 && c->configuration_model == b->model &&
                r300_md3_trail_owner(b->model, c->request.actor) &&
                gh_r300_md3_attack_effect_record(b->model->motion_owner) &&
                c->configuration_nested_scale == w(c->request.actor->bytes + 0x114) &&
                c->configuration_nested_scale) &&
              !r506_37a_fx_request(c, b) && !r704_take4d_request(c, b->model) &&
              !(c->request.bank == 0x58 && c->request.index == 0x5c &&
                gh_r603_short_strike_record(b->model, c->request.actor)) &&
              /* CORE 5F uses the two EM0F route rows checked below. */
              !(c->request.bank == 0x58 && c->request.index == 0x5f && c->configuration_nested_scale &&
                c->configuration_model == b->model &&
                gh_effect_r700_em0f_combo5f_record(b->model, c->request.actor)) &&
              !paired_hold_request(c, b) && !r601_shield_effect_request(c) && !r202_hold_request(c, b) &&
              !gh_om359_init_effect_request(b->model, c) &&
              !gh_om359_sequence_effect_request(b->model, c) &&
              !gh_om359_control_effect_request(b->model, c) && !c->configuration_part4_stun &&
              !(c->request.bank == 0x58 && em0a_timed_index(c->request.index)) &&
              !registered_short_counter_effect(c->configuration_model, c->request.actor,
                                               c->request.index)) {
     const int charge = shared_charge_owner(c->configuration_model, c->request.actor, c->request.index) &&
                        (c->request.index == 0x1a || c->request.index == 0x1b || c->request.index == 0x1c ||
                         c->request.index == 0x23);
     const int slide = r100_slide_owner(c->configuration_model, c->request.actor, c->request.index);
     const int melee =
         registered_em0a_trail_owner(c->configuration_model, c->request.actor, c->request.index);
     if (c->count != (charge  ? 1
                      : melee ? em0a_melee_rows(c->request.index)
                      : slide ? r103_em0a_slide_rows(c->request.index)
                              : r200_attack_rows(c->request.index)))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     for (unsigned i = 0; i < c->count; i++)
       if (!(charge  ? registered_em0a_charge_row(
                           c->owner, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}, c->request.index)
             : melee ? registered_em0a_melee_row(c->owner,
                                                 (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0},
                                                 c->request.index)
             : slide ? r100_slide_row(c->owner, c->request.index,
                                      (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0})
                     : r200_attack_row(c->owner, c->request.index,
                                       (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0})))
         return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   }
 if(c->configuration_held_impact_part_zero){
  if((b->work->room!=0x104&&!r202_hold_request(c,b))||c->count!=6||!b->model||b->model->work!=b->work||
     !b->model->parts_ready||b->model->root.bytes!=c->request.actor->bytes)
   return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i){
   if(!r104_held_impact_row(entry.bytes+16+i*0x2f0,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0xa8&&em03_sequence_effect_count(c->request.index)){
  const gh_title_player_view *actor=c->request.actor;
  const unsigned member=c->request.index;
  if((!r104_charge_actor(actor)&&!((member==0xb&&r202_run_request(c,b))||r202_melee_request(c,b)))||!c->configuration_nested_scale||c->request.mode||
     c->request.selector!=-1||c->count!=em03_sequence_effect_count(member)||(b->work->room!=0x104&&!((member==0xb&&r202_run_request(c,b))||r202_melee_request(c,b)))||!b->model||
     b->model->work!=b->work||!b->model->parts_ready||b->model->root.bytes!=actor->bytes)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i){
   if(!em03_sequence_effect_row(member,entry.bytes+16+i*0x2f0,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0&&c->request.index==0x1a&&gh_om_door_break_room(c->request.actor)){
  const gh_title_player_view *actor=c->request.actor;
  if(b->work->room!=gh_om_door_break_model_room(b->model,actor)||!b->model||b->model->work!=b->work||
     !b->model->parts_ready||b->model->root.bytes!=actor->bytes||c->request.mode!=-1||
     c->request.selector!=-1||c->count!=2||actor->bytes[0x2f4]!=2||actor->bytes[0x2f5])
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<2;i++){
   const uint8_t *r=entry.bytes+16+i*0x2f0;
   if(!gh_effect_r101_door_break_part_is_bound((gh_effect_view){r,0x2f0},actor,actor)||
      r[0x12e]!=(i?2:132))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
  c->config_flags=(w(actor->bytes+0x5b8)&0x20u)?2u:0;
 }
 if(c->request.bank==0&&c->request.index>=0x15&&c->request.index<=0x18){
  static const unsigned variants[]={3,2,0,1},counts[]={5,5,2,1};
  static const uint8_t parts[][5]={{2,2,23,0,21},{2,2,19,25,24},{0,21},{21}};
  static const uint8_t children[][5]={{0x12,0,0,0x1a,0x1a},{0x12,0,0,0x1a,0x1a},{7,0},{0}};
  const unsigned index=c->request.index-0x15;
  const gh_title_player_view *actor=c->request.actor;
  if(!actor||!actor->bytes||actor->size<0x300||actor->original_vtable214!=0x41d220||
     (w(actor->bytes+0x2fc)>>16)!=0x100||actor->bytes[0x2f4]||actor->bytes[0x2f5]!=6||
     actor->bytes[0x2f6]||actor->bytes[0x2f7]!=variants[index]||
     c->request.mode!=-1||c->request.selector!=-1||c->count!=counts[index])
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(!player_dodge_effect_row(c->request.index,row)||row[0xbe]!=parts[index][i]||row[0x133]!=children[index][i])
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0&&c->request.index>=0x29&&c->request.index<=0x2b&&
    c->configuration_nested_scale){
  const gh_title_player_view *actor=c->request.actor;
  const int native=em56_counter70_request(c,b);
  if((!forward_evade_effect_actor(actor)&&!native)||
     c->request.mode||c->request.selector!=-1||c->count!=2)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  if (native) {
    static const uint64_t hashes[] = {UINT64_C(0x3109da4584589f42), UINT64_C(0x049005599a133a59),
                                      UINT64_C(0x43a13d54c8b909e9)};
    if (entry.size < 0x5f0)
      return fail(c, 0x3066d0, GH_EFFECT_BOUNDS);
    uint64_t hash = UINT64_C(0xcbf29ce484222325);
    for (unsigned i = 0; i < 0x5f0; i++)
      hash = (hash ^ entry.bytes[i]) * UINT64_C(0x100000001b3);
    if (hash != hashes[c->request.index - 0x29])
      return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
  }
  for(unsigned i=0;i<2;++i){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(!forward_evade_effect_row(c->request.index,row)||row[0x133]!=(i?0x12:9))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0&&c->request.index==0x22&&c->configuration_nested_scale){
  if(!gh_player_heat_room(b->work->room)||c->count!=21)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i)
   if(!player_heat_activation_row(entry.bytes+16+i*0x2f0,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0&&c->request.index==0x28&&c->configuration_nested_scale){
  if(!gh_player_heat_room(b->work->room)||c->count!=12)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i)
   if(!player_heat_finish_row(entry.bytes+16+i*0x2f0,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0&&c->request.index==0x21){
  const gh_title_player_view *actor=c->request.actor;
  if(!actor||!actor->bytes||actor->size<0x15f8||actor->original_vtable214!=0x41d220||
     (w(actor->bytes+0x2fc)>>16)!=0x100||c->request.mode!=3||c->request.selector!=-1||
     actor->bytes[0x5f2]!=3||(w(actor->bytes+0x15f4)&0x20u)||c->count!=10||
     (!gh_player_heat_room(b->work->room)&&
      !((b->work->room==0x104||b->work->room==0x200)&&!actor->bytes[0x2f4]&&actor->bytes[0x2f5]==0x23&&
        actor->bytes[0x2f6]==1&&!actor->bytes[0x2f7])))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i)
   if(!player_heat_active_row(entry.bytes+16+i*0x2f0,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0&&c->request.index==0x4e){
  const gh_title_player_view *actor=c->request.actor;
  if((b->work->room!=0x100&&b->work->room!=0x101&&b->work->room!=0x102)||!actor||!actor->bytes||actor->size<0x600||
     actor->original_vtable214!=0x41d220||(w(actor->bytes+0x2fc)>>16)!=0x100||
     w(actor->bytes+0x5fc)!=600||c->request.mode!=5||c->request.selector!=-1||c->count!=15)
   return fail(c,0x12c708,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i)
   if(!player_attack_boost_row(entry.bytes+16+i*0x2f0,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->configuration_2fa158)c->config_flags|=0xe;
 if(c->configuration_05288)c->config_flags|=2;
 c->config_flags|=c->configuration_nested_flags;
 if(c->request.bank==0x58&&(c->request.index==0x2c||c->request.index==0x5a)&&
    c->configuration_nested_scale){
  static const uint8_t parts[]={10,0,25,21};
  static const uint8_t children[]={0x12,9,0x1a,0x1a};
  static const uint32_t row_flags[]={0x00c00000,0x00e01000,0x00c00000,0x00c00000};
  if(c->count!=4)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<4;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(row[0xbe]!=parts[i]||row[0x133]!=children[i]||row[0x128]||row[0x136]||
      w(row+4)!=row_flags[i])return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0x58&&(c->request.index==0x50||c->request.index==0x14)&&c->configuration_nested_scale){
  /* 22FAE0 selects 1B30 at rank five and 1B38 below it. */
  static const uint8_t original_types[][6]={{0x1a,0,4,4,0x1a,0},{0x1a,0,0x14,0x14,0x1a}};
  const unsigned high=c->request.index==0x14;
  if(b->work->room!=0x103||c->count!=6-high||!b->model||
     b->model->work!=b->work||b->model->root.bytes!=c->request.actor->bytes)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(row[0x133]!=original_types[high][i]||!r103_paired_kick_row(row,c->request.index)||
      (high&&row[0x133]==0x14&&w(row+4)!=(i==2?0x00a02000u:0x00802000u)))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0x58&&(c->request.index==0x2b||c->request.index==0x46)&&c->configuration_nested_scale&&!c->configuration_model){
  static const uint8_t parts[]={25,24,21,20,24,21};
  static const uint8_t children[]={0x12,0x20,0x12,0x20,0x1a,0x1a};
  const int16_t room=wide_strike_effect_room(c->request.actor,c->request.index);
  if(c->count!=6||!room||!b->work||b->work->room!=room)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  if(room==0x105&&(!b->model||b->model->work!=b->work||b->model->root.bytes!=c->request.actor->bytes))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<6;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(!wide_strike_effect_row(row)||row[0xbe]!=parts[i]||row[0x133]!=children[i])
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 const unsigned pincer_rows=c->request.bank==0x58?r103_pincer_effect_rows(c->request.index):0;
 if(pincer_rows&&c->configuration_nested_scale){
  if(c->count!=pincer_rows||b->work->room!=0x103||!b->model||b->model->work!=b->work||
     !r103_pincer_effect_actor(c->request.actor,c->request.index)||
     (c->request.actor->bytes[0x2f6]==16&&
      (!registered_twin_effect_actor(b->model,c->request.actor)||
       !gh_twin_blocked_lunge(b->model->motion_owner,c->request.actor->bytes)))||
     b->model->root.bytes!=c->request.actor->bytes)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)
   if(!r103_pincer_effect_row(entry.bytes+16+i*0x2f0,c->request.index,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 const unsigned slide_rows=c->request.bank==0x58?r103_em0a_slide_rows(c->request.index):0;
 if(slide_rows&&c->configuration_nested_scale){
  if(c->count!=slide_rows||!((b->work->room==0x103&&r103_em0a_effect_actor(c->request.actor)&&
       c->request.index!=0x1f&&c->request.index!=0x17)||
      (b->model==c->configuration_model&&r100_slide_owner(b->model,c->request.actor,c->request.index))))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)
   if(!r103_em0a_slide_row(entry.bytes+16+i*0x2f0,c->request.index,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&em0a_attack_index(c->request.index)&&c->configuration_nested_scale){
  const unsigned index=c->request.index;
  static const uint8_t parts[]={16,16,10,10,0,0};
  static const uint8_t types[]={9,0x12,9,0x12,0,0};
  const int16_t room=em0a_attack_room(c->request.actor);
  if((index==0x20||index==0x22)&&!c->configuration_model)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  if(!b->work||!((b->model==c->configuration_model&&
      registered_em0a_trail_owner(b->model,c->request.actor,index)&&c->count==em0a_melee_rows(index))||
      (room==b->work->room&&c->count==em0a_attack_effect_count(room,index))))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(row[0xbe]!=parts[i]||row[0x133]!=types[i]||!em0a_attack_effect_row(row,index))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0x58&&c->request.index==5){
  if(c->count!=4||c->request.mode!=7||c->request.selector!=-1||(b->work->room!=0x101&&!gh_r700_om364_model(b->model))||
     !om364_fuse_source(c->request.actor)||!b->model||b->model->work!=b->work||
     b->model->root.bytes!=c->request.actor->bytes)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<4;++i)
   if(!om364_fuse_est(entry.bytes+16+i*0x2f0,i))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&c->request.index==0x48&&c->configuration_nested_scale){
  if(!((b->work->room==0x101&&em0f_route_effect_room(c->request.actor)==0x101)||
       (b->work->room==0x700&&r700_em0f_blast_effect_source(b->model,c->request.actor,1,0x48)))||
     c->request.mode||c->count!=1||!em0f_grenade_trail_row(entry.bytes+16))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&c->request.index==0x5c&&c->configuration_nested_scale){
  if(c->count!=6||!b->work||!b->model||b->model->work!=b->work||
     !((b->work->room==0x101&&em0f_route_effect_room(c->request.actor)==0x101)||
       (r603_short_carrier(b->model,c->request.actor)&&(gh_r603_short_strike_record(b->model,c->request.actor)||
        r301_em70_short_record(b->model,c->request.actor))))||
     b->model->root.bytes!=c->request.actor->bytes)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<6;i++)
   if(!em0f_short_strike_row(entry.bytes+16+i*0x2f0,i))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&c->request.index==0x5f&&c->configuration_nested_scale){
  if(c->count!=2||!b->work||!b->model||b->model->work!=b->work||
     !((b->work->room==0x101&&em0f_route_effect_room(c->request.actor)==0x101)||
       (b->work->room==0x700&&gh_effect_r700_em0f_combo5f_record(b->model,c->request.actor)))||
     b->model->root.bytes!=c->request.actor->bytes||
     !em0f_route_effect_row(entry.bytes+16)||!em0f_route_effect_row(entry.bytes+16+0x2f0))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&c->request.index==0x66&&!r203_evade_request(c,b)){
  if(c->count!=4||!c->configuration_nested_scale||
     !strike_trail_owner(b->model,c->request.actor)||b->model->work!=b->work||
     b->model->root.bytes!=c->request.actor->bytes)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<4;++i){
   if(!r200_em1a_melee_row(entry.bytes+16+i*0x2f0,i))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0x58&&c->request.index==0x5d&&c->configuration_nested_scale){
  const int16_t room=em0f_route_effect_room(c->request.actor);
  if(room==0x700&&(!b->model||!b->model->motion_owner||
     b->model->motion_owner->b.model!=b->model||!gh_r700_wave_resource(&b->model->motion_owner->b)))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  if(c->count!=1||!room||b->work->room!=room||!b->model||b->model->work!=b->work||
     !c->request.actor||b->model->root.bytes!=c->request.actor->bytes||
     !em0f_route_effect_row(entry.bytes+16))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&c->request.index==0x59&&c->configuration_nested_scale){
  if(em00_escape_effect_room(c->request.actor)==0x100&&(w(c->request.actor->bytes+0x640)&0xffffu)==31&&
     (b->work->room!=0x100||!b->model||b->model->work!=b->work||
      b->model->root.bytes!=c->request.actor->bytes))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  if(c->count!=10)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)
   if(!escape_effect_row_59(entry.bytes+16+i*0x2f0,i))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&c->request.index==0x27&&c->configuration_nested_scale){
  if(em00_escape_effect_room(c->request.actor)==0x100&&(w(c->request.actor->bytes+0x640)&0xffffu)==31&&
     (b->work->room!=0x100||!b->model||b->model->work!=b->work||
      b->model->root.bytes!=c->request.actor->bytes))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  if(c->count!=4)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<4;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(row[0xbe]!=(i<2?2:0)||row[0x128]||row[0x133]!=(i<2?7:0x1a)||
      row[0x136]||w(row+4)!=(i<2?0x00800000u:0x00c00000u))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0x58&&c->request.index==0x3f&&c->configuration_nested_scale){
  static const uint8_t parts[]={0,0,0,10,10,10,10,8,16,16,16,16,14,4,4,26,26,26,26,26,0,26,26};
  if(c->count!=sizeof(parts))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<sizeof(parts);i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   const int ground=i<3||i==20;
   const unsigned child=ground?7:(i==3||i==8)?0x1f:0;
   const uint32_t flags=ground?0x00802000u:
    (i<=12||i==14||i==19)?0x00c00000u:0x00800000u;
   if(row[0xbe]!=parts[i]||row[0x128]||row[0x133]!=child||row[0x136]||w(row+4)!=flags)
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if (c->request.bank == 0x58 && (c->request.index == 0x40 || c->request.index == 0x41) &&
     gh_om3be_em0d25_registered_owner(b->model, NULL)) {
   if (b->model->work != b->work || !gh_om3be_em0d25_effect_request(b->model, c) ||
       c->count != (c->request.index == 0x40 ? 4u : 5u))
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < c->count; i++)
     if (!em0d25_projectile_row(c->owner, c->request.index,
                                (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x58&&c->request.index==0x40&&devil_projectile_effect_actor(c->request.actor)){
  if(c->count!=4||c->request.mode||c->request.selector!=-1)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(w(row+4)!=0x00800000u||row[0xbe]||row[0x128]||row[0x133]||row[0x136])
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0xa8&&(c->request.index==0xf||c->request.index==0x10)){
  const unsigned member=c->request.index;
  const gh_title_player_view *actor=c->request.actor;
  const int em50=member==0xf?gh_om3be_r202_em50_launch_request(b->model,c):gh_om3be_r202_em50_impact_request(b->model,c);
  if((b->work->room!=0x104&&!em50)||c->request.selector!=-1||
     (member==0xf?(!em03_projectile_effect_actor(actor)||c->request.mode||
        c->configuration_positioned||c->count!=3||!b->model||
        b->model->work!=b->work||!b->model->parts_ready||b->model->root.bytes!=actor->bytes):
       (actor||c->request.mode!=-1||!c->configuration_positioned||c->count!=5)))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i){
   if(!em03_projectile_est_row(member,entry.bytes+16+i*0x2f0,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0x58&&c->request.index==0x29){
  const gh_title_player_view *actor=c->request.actor;
  if((!(b->work->room==0x100&&r100_em02_capture_actor(actor))&&
      (!em02_capture_motion(b->model,actor)||b->model->work!=b->work))||
     actor->bytes[0x2f4]||actor->bytes[0x2f5]!=0x18||actor->bytes[0x2f6]!=1||
     c->request.mode||c->request.selector!=-1||c->count!=3)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(!r100_em02_capture_row(row)||row[0x133]!=(i==1?0x1a:0))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0x58&&devil_melee_effect_index(c->request.index)&&c->configuration_nested_scale){
  const int registered=registered_devil_attack_owner(b->model,c->request.actor,0);
  if(c->count!=2||(b->work->room!=0x100&&!registered)||
     (gh_enemy_entry_model_is_registered(b->model)&&!registered))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<2;++i)
   if(!devil_melee_member_row(c->request.index,entry.bytes+16+i*0x2f0,i))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 const unsigned devil_combo=c->request.bank==0x58&&c->configuration_nested_scale?
    devil_combo_effect_rows(c->request.index):0;
 if(devil_combo){
  if(c->count!=devil_combo||(b->work->room!=0x100&&
     !registered_devil_attack_owner(b->model,c->request.actor,c->request.index)))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<devil_combo;++i)
   if(!devil_combo_effect_row(c->request.index,entry.bytes+16+i*0x2f0,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 const unsigned street_melee=c->request.bank==0x58&&c->configuration_nested_scale?
    street_melee_rows(c->request.index):0;
 if(street_melee){
  if(!c->configuration_model||c->count!=street_melee)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)
   if(!street_melee_row(c->request.index,entry.bytes+16+i*0x2f0,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 const unsigned devil_ranged=c->request.bank==0x58&&c->configuration_nested_scale?
    devil_ranged_effect_rows(c->request.index):0;
 if(devil_ranged){
  if(c->count!=devil_ranged)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   const unsigned part=row[0xbe],child=row[0x133];
   const uint32_t flags=w(row+4);
   if(row[0x128]||row[0x136]||
      (child==7?((part!=10&&part!=16)||flags!=0x00800000u):
       child==0?((part!=0&&part!=10&&part!=16)||flags!=0x00c00000u):
       child!=0x1a||part||flags!=0x00800000u))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->request.bank==0&&c->request.index==0x4d&&c->configuration_nested_scale){
  if(c->count!=14||!b->model||b->model->work!=b->work||!b->model->parts_ready||
     !c->request.actor||b->model->root.bytes!=c->request.actor->bytes)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i)
   if(!wake_strike_effect_row(entry.bytes+16+i*0x2f0))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(!c->request.bank&&c->request.index==0x3f&&c->configuration_nested_scale){
  if(c->count!=2||!player_step_up_row(entry.bytes+16,0)||
     !player_step_up_row(entry.bytes+16+0x2f0,1))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0&&c->request.index==0x3e&&c->configuration_nested_scale){
  const uint8_t *row=entry.bytes+16;
  if(c->count!=1||row[0xbe]!=27||row[0x128]||row[0x133]||row[0x136]||
     w(row+4)!=0x00c00000u)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0x6c&&r103_boss_throw_count(c->request.index)&&c->configuration_nested_scale){
  if(b->work->room!=0x103||c->count!=r103_boss_throw_count(c->request.index))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)
   if(!r103_boss_throw_effect_row(entry.bytes+16+i*0x2f0,c->request.index,i))
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if (player_hold_count(c->request.bank,c->request.index)) {
   const uint8_t *record = paired_hold_record(b->model, c->request.actor);
   if (!record || record[7]!=c->request.bank || record[8] != c->request.index || c->request.mode || c->request.selector != -1 ||
       c->configuration_model != b->model || !c->configuration_nested_scale ||
       c->configuration_nested_scale != w(c->request.actor->bytes + 0x114) ||
       c->count != player_hold_count(c->request.bank,c->request.index))
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < c->count; i++)
     if (!paired_hold_row(entry.bytes + 16 + i * 0x2f0, c->request.index, i))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0&&c->request.index==0x24){
  const gh_title_player_view *p=c->request.actor;
  if(b->work->room!=0x103||!c->configuration_nested_scale||c->request.mode||c->request.selector!=-1||
     !p||!p->bytes||p->size<=0x1684||p->original_vtable214!=0x41d220||
     w(p->bytes+0x2f4)!=0x00011900u||c->configuration_nested_scale!=w(p->bytes+0x114)||
     c->count!=13||!b->model||b->model->work!=b->work||!b->model->parts_ready||
     b->model->root.bytes!=p->bytes||b->model->part_count<=10)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<13;++i)if(!player_radial_row(entry.bytes+16+i*0x2f0,i))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0&&c->request.index==0x38){
  const gh_title_player_view *actor=c->request.actor;
  /*R200's real transformed221 lends the same original1DA0/1DA4
   *to PL13. Require its actual registry/C1/source witness at birth;
   *the existing captured seven CORE38 parts then retain their epoch. */
  if (b->work && b->work->room == 0x200) {
    const gh_actor_motion *m = b->model ? b->model->motion_owner : NULL;
    const gh_enemy_entry *e = m ? m->b.borrowed_resource_entry : NULL;
    if (!m || !e || !actor || !actor->bytes || b->model->root.bytes != actor->bytes ||
        !gh_actor_motion_bound_devil_hold(m) || e->b.work != b->work ||
        !gh_enemy_entry_devil_hold_source(e) || !gh_enemy_entry_has_registered_transform_resource(e))
      return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
  }
  if(!c->configuration_nested_scale||!devil_player_hold_room(b->work)||c->request.mode||c->request.selector!=-1||
     !actor||!actor->bytes||actor->size<0x300||actor->original_vtable214!=0x41d220||
     (w(actor->bytes+0x2fc)>>16)!=0x100||w(actor->bytes+0x2f4)!=0x00010d01u||
     c->configuration_nested_scale!=w(actor->bytes+0x114)||c->count!=7||!b->model||
     b->model->work!=b->work||!b->model->parts_ready||b->model->root.bytes!=actor->bytes)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<7;++i)if(!devil_player_hold_row(entry.bytes+16+i*0x2f0,i))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0&&c->request.index==0x35&&c->configuration_nested_scale){
   if ((b->work->room != 0x100 && b->work->room != 0x102 && b->work->room != 0x103 &&
        !((b->work->room == 0x101 || b->work->room == 0x702 || b->work->room == 0x805) && b->model && b->model->work == b->work &&
          (north_md2_grab_impact(b->model, c->request.actor) ||
           r805_em4f_grab_impact(b->model, c->request.actor)))) ||
       c->count != 4)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < c->count; i++)
     if (!em0a_grab_impact_row(entry.bytes + 16 + i * 0x2f0, i))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(c->request.bank==0&&c->request.index==0x42&&c->configuration_nested_scale){
  static const uint32_t flags[]={0x00802000,0x00800000,0x00c00000,0x00c00000,0x00c00000};
  if(c->count!=5)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(row[0xbe]!=(i<2?2:0)||row[0x128]||row[0x133]!=(i<2?7:0x1a)||
      row[0x136]||w(row+4)!=flags[i])return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->configuration_esp10&&!r704_nested_request(c,b)){
  const int cut=c->request.bank==6;
  const int final_world10=cut&&b->work->room==0x801&&c->request.index==14&&(c->count==47||c->count==29);
  const int ev6c=cut&&b->work->room==0x603&&c->request.index==12&&ev6c_last_est(entry);
  const int ev6b=cut&&b->work->room==0x605&&ev6b_world10_burst_est(c->request.index,entry);
  const int ev5d=cut&&b->work->room==0x500&&ev5d_world10_burst_est(c->request.index,entry);
  const int r004=cut&&r004_nested_request(c,b)&&(ev24_nested_est(c->request.index,entry)||ev28_world_est(c->request.index,entry));
  const int ev21b=cut&&b->work->room==0x504&&c->request.index==11&&c->count==24;
  const int group=(((b->work->room==2||b->work->room==0x202)&&c->request.index==2)||(b->work->room==0x504&&c->request.index==1))&&c->request.bank==1&&c->count==4;
  const int ev07=cut&&b->work->room==2&&c->request.index==13&&c->count==7;
  const int ev09=cut&&b->work->room==0x202&&c->request.index==7&&c->count==8;
  const int ev22=cut&&b->work->room==0x504&&c->request.index==7&&c->count==5;
  if(!(group||ev07||ev09||ev22||ev21b||final_world10||ev6c||ev6b||ev5d||r004)||!c->owner->event_registered_41c||!c->configuration_positioned||
     c->request.actor||c->request.mode!=-1||c->request.selector!=-1||
     c->configuration_nested_group!=1||c->configuration_nested_flags!=(cut?6u:2u))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  if (ev6b||ev5d||r004) {
    /* Full mounted EST identity above certifies the original group1
    * children. Native traversal preserves their EST order and timers. */
  } else if (ev6c) {
    /*2EFFF0 EFF_PARAM group1 selects only the actual world trail row3. */
    if (entry.bytes[16 + 3 * 0x2f0 + 0x136] != 1)
      return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
  } else if (final_world10) {
    if (w(entry.bytes + 16 + (c->count == 29 ? 3u : 8u) * 0x2f0 + 0x130) != 0x10000001u)
      return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
  } else if (ev21b) {
    for (unsigned j = 19; j <= 20; j++) {
      const uint8_t *r = entry.bytes + 16 + j * 0x2f0;
      if (w(r) != (j == 19 ? 0x1e8e9010u : 0x1ef60010u) || w(r + 4) != 0xc00000u ||
          w(r + 0xbc) != (j == 19 ? 0xff0801u : 0xff0201u) || w(r + 0xc0) != 0x10000u ||
          w(r + 0x128) != 0xff000100u || w(r + 0x130) != 1 || w(r + 0x134) != 0x10000u ||
          w(r + 0x2a0) != (j == 19 ? 0u : 0x2600000u))
        return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
    }
  } else {
    const uint8_t *r = entry.bytes + 16 + (ev22 ? 2u : 1u) * 0x2f0;
    if (w(r) != 0x1ece0010u || w(r + 4) != 0x00800000u || w(r + 0xbc) != 0x00ff0301u ||
        w(r + 0xc0) != 0x00010000u || w(r + 0x130) != 1u || w(r + 0x134) != 0x00010000u || w(r + 0x2a0) ||
        r[0x128] || r[0x133])
      return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
  }
 } else if (c->configuration_positioned && c->request.bank == 1) {
   if (b->work->room == 0x301) {
     /* REL 3510. A reflected ball reaches the mast before the hit counter advances. */
     if (c->request.index != 5 || c->count != 7 || entry.size != 16 + 7 * 0x2f0 || c->request.actor ||
         b->model || c->configuration_model || c->request.mode != -1 || c->request.selector != -1 ||
         c->configuration_positioned_yaw || !c->configuration_scale_explicit ||
         c->configuration_nested_scale != 0x3f800000u)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     uint64_t hash = UINT64_C(14695981039346656037);
     for (size_t i = 0; i < entry.size; ++i)
       hash = (hash ^ entry.bytes[i]) * UINT64_C(1099511628211);
     if (hash != UINT64_C(0xe7006299465177de))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   } else if (b->work->room == 0x701) {
     /* REL908 SetEffectPos(ROOM,1,NULL,p,1,-1): certify all five
    * original rows once before allocation, not on every Move/Trans. */
     if (c->request.index != 1 || c->count != 5 || entry.size < 16 + 5 * 0x2f0 || c->request.actor ||
         c->request.mode != -1 || c->request.selector != -1 || c->configuration_positioned_yaw ||
         c->configuration_scale_explicit)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     uint64_t hash = UINT64_C(14695981039346656037);
     for (unsigned i = 0; i < 16 + 5 * 0x2f0; i++)
       hash = (hash ^ entry.bytes[i]) * UINT64_C(1099511628211);
     if (hash != UINT64_C(0x500cb06d9acba997))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   } else {
     static const uint8_t counts[] = {0, 9, 7, 7, 9, 5};
     const unsigned index = c->request.index;
     if (b->work->room != 0x100 || index < 1 || index > 5 || c->count != counts[index] ||
         c->request.actor || c->request.mode != -1 || c->request.selector != -1 ||
         c->configuration_positioned_yaw)
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     for (unsigned i = 0; i < c->count; ++i) {
       const uint8_t *r = entry.bytes + 16 + i * 0x2f0;
       const int model = i + 2 >= c->count;
       if (w(r + 4) != 0x00800000u || r[0xbe] != 0xff || r[0x128] || r[0x136] ||
           r[0x133] != (model ? 4 : 0) ||
           (model ? (w(r) != 0x1e3e0010u || r[0x12e] != 2 || w(r + 0x16c) != 2 || w(r + 0x170))
                  : (w(r) != 0x1e3e8010u && w(r) != 0x1efe8010u)))
         return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
     }
   }
 }
 if(c->configuration_positioned&&c->request.bank==0xa8&&c->request.index==3){
  if(b->work->room!=0x104||!b->model||!r104_charge_actor(&b->model->root)||
     b->model->root.bytes[0x2f5]!=0x45||c->count!=7)
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;++i)
   if(!r104_em03_ground_row(entry.bytes+16+i*0x2f0,i))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
 }
 if(c->configuration_positioned&&c->request.bank==0x58&&c->request.index==0x41){
  if(c->count!=5)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(row[0xbe]!=0xff||row[0x128]||row[0x133]||row[0x136]||w(row+4)!=0x00800000u)
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 /* Original1CA524's three parentless ESP00 rows. After birth there is
  * no dependency on the knife: original306838 copied its world point. */
 if(c->request.bank==0x58&&c->request.index==0x52){
  if(!b->model||b->model->work!=b->work||!gh_om_r202_dagger_impact_request(b->model,c)||c->count!=3||entry.size!=16+3*0x2f0)
   return fail(c,0x306838,GH_EFFECT_UNSUPPORTED);
  static const uint64_t hashes[3]={UINT64_C(0xC3F26AF33216BB17),UINT64_C(0xD0526A0B7FF54055),UINT64_C(0xEAFA165D904B3275)};
  for(unsigned row=0;row<3;row++){uint64_t hash=UINT64_C(14695981039346656037);const uint8_t *record=entry.bytes+16+row*0x2f0;
   for(unsigned k=0;k<0x2f0;k++)hash=(hash^record[k])*UINT64_C(1099511628211);
   if(hash!=hashes[row])return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->configuration_positioned&&c->request.bank==0x58&&c->request.index==6){
  static const uint8_t particles[]={7,0x18,0,1,1,1,0,0,0,1};
  static const uint8_t seeds[]={0,0,2,25,25,25,17,17,0,25};
  if((b->work->room!=0x101&&!gh_r700_om364_model(b->model))||!b->model||!om364_fuse_source(&b->model->root)||
     c->count!=sizeof(particles))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<sizeof(particles);++i){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   const uint32_t flags=i<2?0x1e3e0010u:i==8?0x1ef46010u:0x1efee010u;
   const uint32_t flags4=i<2?0x00800000u:i==2?0x00c01000u:0x00c00000u;
   if(w(row)!=flags||w(row+4)!=flags4||row[0xbe]!=0xff||row[0x128]||
      row[0x133]!=particles[i]||row[0x136]||row[0x28e]!=seeds[i])
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->configuration_positioned&&c->request.bank==0x58&&c->request.index==0x12){
  static const uint8_t particles[]={7,0x18,0,0},textures[]={0,0,1,7};
  if(c->count!=sizeof(particles))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<sizeof(particles);++i){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(row[0xbe]!=0xff||row[0x128]||row[0x133]!=particles[i]||row[0x136]||
      row[0x12e]!=textures[i]||w(row+4)!=0x00800000u)
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 /* Original1B9CA8's floor trail is a detached two-sprite CORE36. The
  * caller certificate owns the pending floor result; these rows then keep
  * no reference to the projectile or shooter, exactly like original306838. */
 if(c->request.bank==0xc2&&c->request.index==0xe){
  static const uint64_t rows[]={
   UINT64_C(0x61B5185DEC48CB1F),UINT64_C(0x3DA13C8ED1F0A311),UINT64_C(0x5796DA33739D10C3),
   UINT64_C(0x25580D7C7A487BF3),UINT64_C(0xDCD33CCE80837736),UINT64_C(0x4779020A0F3CE7DC)};
  if(!gh_om3be_r801_hit_effect_request(b->model,c)||b->model->work!=b->work||
     c->count!=6||entry.size<16+6*0x2f0)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<6;i++){
   uint64_t digest=UINT64_C(14695981039346656037);
   const uint8_t *p=entry.bytes+16+i*0x2f0;
   for(unsigned j=0;j<0x2f0;j++)digest=(digest^p[j])*UINT64_C(1099511628211);
   if(digest!=rows[i])return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if (c->request.bank == 0xae && c->request.index == 6) {
   if (!b->model || b->model->work != b->work || !gh_om3be_em56_init_effect_request(b->model, c) ||
       !em56_ae6_owner(b->model, NULL) || c->count != 2 || entry.size != 16 + 2 * 0x2f0)
     return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < 2; i++)
     if (!em56_ae6_row(c->owner, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
 }
 if(!c->request.bank&&c->request.index==0x36){
  if(!gh_om3be_em0b_trail_request(b->model,c)||b->model->work!=b->work||c->count!=2||entry.size!=16+2*0x2f0)
   return fail(c,0x306838,GH_EFFECT_UNSUPPORTED);
  static const uint64_t authored[2]={UINT64_C(0x5F3002FDFD4C7126),UINT64_C(0xCE9F51BC99FE7217)};
  for(unsigned row=0;row<2;row++){
   const uint8_t*record=entry.bytes+16+row*0x2f0;uint64_t hash=UINT64_C(14695981039346656037);
   for(unsigned byte=0;byte<0x2f0;byte++){hash^=record[byte];hash*=UINT64_C(1099511628211);}
   if(hash!=authored[row])return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->configuration_positioned&&c->request.bank==0&&c->request.index==0x11){
  static const uint64_t hashes[]={UINT64_C(0x81530336d2bb8b33),UINT64_C(0x78ba1a110515a721),UINT64_C(0x40ca6769575c9790),UINT64_C(0x31e4bd09772bfc1c),UINT64_C(0xc306bcefaee80348)};
  if(c->count!=5||c->request.actor||c->request.mode!=-1||c->request.selector!=-1||c->configuration_positioned_yaw)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<5;++i){const uint8_t *row=entry.bytes+16+i*0x2f0;uint64_t hash=UINT64_C(14695981039346656037);
   for(unsigned j=0;j<0x2f0;++j)hash=(hash^row[j])*UINT64_C(1099511628211);if(hash!=hashes[i])return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);}
 }
 if(c->configuration_positioned&&c->request.bank==0&&c->request.index==7){
  static const uint8_t textures[]={0,0,2,5};
  if(c->count!=sizeof(textures))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(w(row+4)!=0xc00000u||row[0xbe]!=0xff||row[0x128]||row[0x133]||
      row[0x136]||row[0x12e]!=textures[i])
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->configuration_positioned&&c->request.bank==0&&(c->request.index==0xcb||c->request.index==0xcc)){
  static const uint8_t textures[]={0,0,2,203};
  if(!b->model||!b->model->root.bytes||b->model->root.size<0x300||c->count!=sizeof(textures))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  const unsigned kind=w(b->model->root.bytes+0x2fc)>>16;
  uint32_t expected;
  const int gong=c->request.index==0xcc&&b->model->root.original_vtable214==0x425c78u&&
      (b->work->room==0x104&&kind==0x332);
  if (!gong &&
      !(c->request.index == 0xcb &&
        (gh_om410_r801_break_factory(b->model) || gh_om42e_r703_break_factory(b->model))) &&
      !(c->request.index==0xcc&&gh_om301_r702_break_factory(b->model)) &&
      (!gh_om_r101_cylinder_break_factory(b->model, &expected) || expected != c->request.index))
    return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<sizeof(textures);++i){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(w(row)!=(i==3?0x1ef46010u:0x1efee010u)||w(row+4)!=0x00c00000u||
      row[0xbe]!=0xff||row[0x128]||row[0x133]||row[0x136]||row[0x12e]!=textures[i])
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->configuration_positioned&&c->request.bank==0&&c->request.index==0x1b){
  static const uint8_t textures[]={11,51,36};
  if(c->count!=sizeof(textures))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<sizeof(textures);++i){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(w(row)!=0x1efe8012u||w(row+4)!=0x00800000u||row[0xbe]!=0xff||row[0x128]||
      row[0x133]||row[0x136]||row[0x12e]!=textures[i])
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->configuration_positioned&&c->request.bank==0&&c->request.index==0x40){
  static const uint8_t texture[]={11,57,51,1,76,15};
  static const uint32_t flags[]={0x1efe8010,0x1efe8010,0x1efee010,0x1efee010,0x1efee010,0x1e3ea010};
  /* 271D94 and 271DE0 both select CORE 0:40 by bank and index.
   * Authenticate its shared EST rows across room transitions. */
  if(c->count!=sizeof(texture))
   return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<sizeof(texture);++i){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(w(row)!=flags[i]||w(row+4)!=(i==3?0x00a00000u:0x00800000u)||row[0xbe]!=0xff||
      row[0x128]||row[0x136]||row[0x133]!=(i==5?9:0)||row[0x12e]!=texture[i])
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->configuration_positioned&&c->request.bank==0&&c->request.index==0xc){
  static const uint8_t texture_items[]={11,57,0,76};
  if(c->count!=4)return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<4;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(row[0xbe]!=0xff||row[0x128]||row[0x133]||row[0x136]||row[0x12e]!=texture_items[i]||
      w(row+4)!=(i==2?0x00a02000u:0x00802000u))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->configuration_part4_stun){
  if(c->count!=2)return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<2;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(!gh_effect_player_stun_row((gh_effect_view){row,0x2f0})||row[0x133]!=(i?9:0))
    return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
  }
 }
 if(c->attachment_selector&&!gh_om359_init_effect_request(b->model,c)&&
    !(c->request.bank==1&&c->request.index==0xa&&gh_om359_control_effect_request(b->model,c))){
  const int16_t room=weapon_swing_room(c->request.actor,c->attachment_selector);
  if(!room||!weapon_effect_model(b->model,c->request.actor,c->attachment_selector)||
     (room==REGISTERED_R702_OM361_SWING?b->work->room!=0x702:
       (room!=REGISTERED_EM02_SWING&&room!=REGISTERED_EM03_SWING&&b->work->room!=room))||!b->model||b->model->work!=b->work||
     !b->model->parts_ready||b->model->root.bytes!=c->request.actor->bytes||
     c->count!=weapon_est_count(room,c->request.index))
   return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  if (room == 0x301) {
    const gh_actor_model *parent = b->model->external_parent;
    const uint8_t *p = parent ? parent->root.bytes : NULL;
    if (!parent || !p || !r301_368_swing_birth(parent, c->request.index) || c->request.bank != 0x58 ||
        c->request.mode || c->request.selector != -1 || c->configuration_nested_scale != w(p + 0x114))
      return fail(c, 0x2a8608, GH_EFFECT_UNSUPPORTED);
    for (unsigned i = 0; i < c->count; i++)
      if (!r301_368_est_row(c->request.index, entry.bytes + 16 + i * 0x2f0, i))
        return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
  }
  if (room == 0x204) {
    const gh_actor_model *parent = b->model->external_parent;
    const uint8_t *p = parent ? parent->root.bytes : NULL;
    if (!parent || !gh_r204_3b7_armed_bound(parent->motion_owner) || !p || c->request.bank != 0x58 ||
        c->request.mode || c->request.selector != -1 || c->configuration_nested_scale != w(p + 0x114))
      return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
    const unsigned state = w(p + 0x2f4) & 65535u, phase = p[0x2f6], index = c->request.index;
    const size_t mot = parent->motion_owner->motion.offset;
    const uint8_t *resource = parent->motion_owner->b.resource;
    if (!((state == 0x1600 && ((phase == 4 && (index == 0x7c || index == 0x81)) ||
                               (phase == 6 && (index == 0x7d || index == 0x82)))) ||
          (state == 0x4700 && !phase &&
           ((mot == w(resource + 0x474) && (index == 0x7b || index == 0x80)) ||
            (mot == w(resource + 0x4a4) && (index == 0x7a || index == 0x7f))))))
      return fail(c, 0x3066d0, GH_EFFECT_UNSUPPORTED);
  }
  if(room==0x102&&(!b->model->external_parent||
     b->model->external_parent->root.bytes!=c->attachment_selector->bytes))
   return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++){
   const uint8_t *row=entry.bytes+16+i*0x2f0;
   if(!r101_weapon_est_row(c->request.index,row,i))
    return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  }
  c->config_flags=0;
 }
 if(c->configuration_death_part_zero==2){
  c->config_flags=c->configuration_nested_flags;
  if(gh_enemy_r704_model(b->model)&&
     (c->request.index!=0x2f||c->request.mode||c->request.selector!=-1||
      !r704_knockdown_birth(b->model,c->request.actor)))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
  if(c->request.index==4||c->request.index==8){
   const int dust=c->request.index==4;
   const int r200=b->work->room==0x200&&r200_shockwave_actor(c->request.actor);
   const int west=b->work->room==0x100&&r100_stamp10_recoil_owner(c->request.actor);
    if((!registered_em0a_owner(b->model,c->request.actor)&&!registered_em00_owner(b->model,c->request.actor)&&
       !registered_md1_recoil_owner(b->model,c->request.actor)&&!north_recoil_owner(b->model,c->request.actor,1)&&
       !transform_recoil_effect_owner(b->model,c->request.actor,1)&&
       !r804_recoil_effect_birth(b->model,c->request.actor)&&
       b->work->room!=0x103&&!(b->work->room==0x104&&r104_charge_actor(c->request.actor))&&!r200&&!west)||
      c->count!=(dust?1u:2u))return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
   for(unsigned i=0;i<c->count;++i){
    const uint8_t *row=entry.bytes+16+i*0x2f0;
    if(row[0xbe]||row[0x128]||row[0x136]||row[0x133]!=(dust?0x1a:9)||
       w(row)!=(dust?0x1efe6010u:0x1e3e8010u)||w(row+4)!=(dust?0x00c00000u:0x00e00000u))
     return fail(c,0x3066d0,GH_EFFECT_UNSUPPORTED);
   }
  }
 }
 if(c->configuration_death_part_zero==3){
  if(!transform_root_source(b->model,&c->request)||c->count!=(c->request.index==1?4u:1u))
   return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
  for(unsigned i=0;i<c->count;i++)
   if(!transform_root_row(entry.bytes+16+i*0x2f0,c->request.index,i))
    return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
 }
 if(c->configuration_death_part_zero==1&&b->model&&b->model->enemy_entry&&b->model->work&&
    gh_enemy252_is_r302_entry(&b->model->enemy_entry->request,b->model->work->room)&&
    !gh_r302_death_root(b->model,c->request.actor))return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
 if(c->configuration_death_part_zero==1&&b->model&&b->model->work&&b->model->work->room==0x202&&
    b->model->enemy_entry&&b->model->enemy_entry->request.entry_number&&
    gh_enemy203_is_r202_entry(&b->model->enemy_entry->request,0x202)&&
    !(gh_r202_escort_evade_root(b->model,c->request.actor)||gh_r202_escort_death_root(b->model,c->request.actor)))return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
 if(c->configuration_death_part_zero==1&&b->model&&b->model->work&&b->model->work->room==0x607&&
    b->model->enemy_entry&&b->model->enemy_entry->request.object_kind==0x242&&
    !r607_jump_landing_source(b->model,c->request.actor,1))return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
 if(c->configuration_death_part_zero==1&&b->model&&b->model->enemy_entry&&b->work&&
    gh_enemy278_is_r303_partner(&b->model->enemy_entry->request,b->work->room)&&
    !r303_partner_landing_source(b->model,c->request.actor,1))return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
 if (r601_shield_effect_request(c)) {
   r601_shield_effect_owner owner;
   if (c->configuration_model != b->model || c->request.bank != 0x58 ||
       c->request.mode || c->request.selector != -1 || c->count != r203_shield_effect_count(c->request.index) ||
       !r601_shield_effect_birth(b->model, &owner) || c->request.actor != &owner.factory->object.view ||
       b->work != owner.parent->b.work || b->random != &owner.parent->b.init->random ||
       b->storage.effects != owner.factory->bindings.effects ||
       (owner.parent->b.work->room!=0x601?c->request.index != r203_shield_effect_index(owner.model):c->request.index!=0x93))
     return fail(c, 0x2a8608, GH_EFFECT_UNSUPPORTED);
   for (unsigned i = 0; i < c->count; i++)
     if (!r601_shield_effect_row(c->owner, (gh_effect_view){entry.bytes + 16 + i * 0x2f0, 0x2f0}))
       return fail(c, 0x2a8608, GH_EFFECT_UNSUPPORTED);
 }
 if(c->configuration_death_part_zero==1&&
    (c->count!=1||entry.bytes[16+0xbe]||entry.bytes[16+0x128]||entry.bytes[16+0x136]))
  return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
 c->stage=1;return GH_EFFECT_OK;
}
