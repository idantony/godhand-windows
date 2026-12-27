static int authenticated_esp(const gh_game_effects *e,const gh_effect_esp_view *v,int player_attachment)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload ||
      (v->type != 0 && v->type != 9 && v->type != 0x1a &&
       !(player_attachment && (v->type == 3 || v->type == 4 || v->type == 7 || v->type == 0x12 ||
                               v->type == 0x14 || v->type == 0x15 || v->type == 0x18 || v->type == 0x1f))))
    return 0;
  /* At allocation the source emitter and immutable EST row were authenticated.
  * Retain this fact independently of emitter lifetime/slot reuse. */
  const uintptr_t base = (uintptr_t)e->native->esp, current = (uintptr_t)v->payload;
  if (current < base || current - base >= 0x100000 || (current - base) % 0x400)
    return 0;
  const esp_metadata *m = e->native->esps + (current - base) / 0x400;
  if (v->creator_identity && v->creator_identity != e->native->identity)
    return 0;
  if (v->type == 0x18 && (!player_attachment || v->payload_size != 0x400 || w(v->payload + 0x10c) ||
                          (w(v->payload + 0x23a) != 0x002900bdu && w(v->payload + 0x23a) != 0x002a00bdu) ||
                          !paired_hold_registered_row(e, v->record, w(v->payload + 0x23a) >> 16)))
    return 0;
  if (m->r202_hold &&
      (!player_attachment || v->payload_size != 0x400 || !r202_hold_resource_live(&m->r202_hold_resource) ||
       !r202_hold_row(e, v->record) || v->type != v->record.bytes[0x133] || v->actor != v->selector ||
       !m->heat_model || m->heat_model->native_identity != m->heat_model || !m->heat_model->bound ||
       !m->heat_model->parts_ready || !v->actor || m->heat_model->root.bytes != v->actor->bytes ||
       (m->initialized && (w(v->payload + 0x23a) != 0x001900a8u || w(v->payload + 0x10c) != UINT32_MAX))))
    return 0;
  return m->associated && (player_attachment ? m->player_attachment : m->knockdown) &&
         m->serial == v->serial && m->record.bytes == v->record.bytes && m->actor == v->actor &&
         m->selector == v->selector && m->type == v->type;
}

int gh_effect_knockdown_esp_is_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 return authenticated_esp(e,v,0);
}

int gh_effect_player_attachment_esp_is_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 return authenticated_esp(e,v,1);
}

static int registered_em0a_melee_esp_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->payload||
    v->payload_size!=0x400||v->actor!=v->selector||!v->record.bytes||v->record.size!=0x2f0)return 0;
 const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata *m=owner->native->esps+slot;
 return m->associated&&!m->quiesced&&m->registered_em0a_melee&&m->serial==v->serial&&
    m->actor==v->actor&&m->selector==v->selector&&m->record.bytes==v->record.bytes&&
    m->type==v->type&&v->type==v->record.bytes[0x133]&&
    (!m->initialized||w(v->payload+0x23a)==((uint32_t)m->registered_em0a_melee<<16|0x58u))&&
    (w(owner->native->esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31)))&&
    registered_em0a_melee_row(owner,v->record,m->registered_em0a_melee);
}

/* The last sprite outlives the part-25 emitter. Check its own allocation
 * and canonical row, even if the emitter slot has already been reused. */
static int em02_capture_sprite(const gh_game_effects *owner,const gh_effect_esp_view *v,unsigned slot)
{
 const esp_metadata *m=owner->native->esps+slot;
 if(!m->associated||m->quiesced||!m->em02_capture||m->serial!=v->serial||
    m->emitter_slot!=v->emitter_slot||m->emitter_serial!=v->emitter_serial||
    !m->actor||m->actor!=v->actor||m->selector!=v->selector||v->actor!=v->selector||
    m->type!=v->type||m->record.bytes!=v->record.bytes||v->record.size!=0x2f0||
    v->payload_size!=0x400||v->creator_identity!=owner->native->identity||
    (m->initialized&&w(v->payload+0x23a)!=0x00290058u)||
    !(w(owner->native->esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31))))return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0x58,0x29,&est)||!est.bytes||
    est.size<16+3*0x2f0||w(est.bytes+4)!=3)return 0;
 for(unsigned i=0;i<3;++i)
  if(v->record.bytes==est.bytes+16+i*0x2f0)
   return v->type==v->record.bytes[0x133]&&r100_em02_capture_row(v->record.bytes);
 return 0;
}

/* Original ESP1A owns its final world transform after unlink. CORE58's
 *row survives independently of the actor DAT and a reused source-emitter slot. */
static int short_strike_retired_esp(const gh_game_effects *owner, const gh_effect_esp_view *v)
{
  if(!retired_world_sprite_bound(owner,v,0x005c0058u))return 0;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(owner, 0x58, 0x5c, &est) || !est.bytes || est.size < 16 + 6 * 0x2f0 ||
      w(est.bytes + 4) != 6)
    return 0;
  for (unsigned i = 0; i < 6; i++)
    if (v->record.bytes == est.bytes + 16 + i * 0x2f0)
      return v->record.bytes[0x133] == 0x1a && em0f_short_strike_row(v->record.bytes, i);
  return 0;
}

/* The original short attack detaches sprites from part25/21. Retain the
 * same issued source and DAT epoch before its emitter slot can be reused. */
static int r201_md0_short_issued_esp(const gh_game_effects *owner, const gh_effect_esp_view *v)
{
  if (!owner || !owner->native || owner->native->owner != owner || !v || !v->payload ||
      v->payload_size != 0x400 || !v->record.bytes || v->record.size != 0x2f0 || !v->actor ||
      v->actor != v->selector)
    return 0;
  const uintptr_t base = (uintptr_t)owner->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = owner->native->esps + slot;
  const unsigned member = m->r201_md0_short;
  const gh_actor_model *model = m->heat_model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m->associated || m->quiesced || m->serial != v->serial || (member != 0x2c && member != 0x5a) ||
      m->actor != v->actor || m->selector != v->selector || m->record.bytes != v->record.bytes ||
      m->type != v->type || v->type != v->record.bytes[0x133] || !m->emitter_serial ||
      m->emitter_slot >= 256 || !model || !model->work ||
      (model->work->room != 0x201 && model->work->room != 0x300) || !e ||
      !stage2_md0_retained_trail_owner(model, v->actor) || m->source.owner != e->resource.source.owner ||
      m->source.owner_identity != e->resource.source.owner_identity ||
      m->source.generation != e->resource.source.generation || !m->source.owner ||
      gh_game_objects_validate_source(m->source.owner, &m->source, e->resource.bytes,
                                      e->resource.file_extent) ||
      (m->initialized && w(v->payload + 0x23a) != ((member << 16) | 0x58u)) ||
      !(w(owner->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))))
    return 0;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(owner, 0x58, member, &est) || !est.bytes || est.size < 16 + 4 * 0x2f0 ||
      w(est.bytes + 4) != 4)
    return 0;
  for (unsigned i = 0; i < 4; i++)
    if (v->record.bytes == est.bytes + 16 + i * 0x2f0)
      return 1;
  return 0;
}
int gh_effect_em00_attack_esp_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
  if (owner && owner->native && owner->native->owner == owner && v && v->payload) {
    const uintptr_t base = (uintptr_t)owner->native->esp, at = (uintptr_t)v->payload;
    if (at >= base && at - base < 1024u * 0x400u && !((at - base) % 0x400u) &&
        owner->native->esps[(at - base) / 0x400u].r201_md0_short)
      return r201_md0_short_issued_esp(owner, v);
  }
  if (owner && owner->native && owner->native->owner == owner && v && v->payload) {
    const uintptr_t base = (uintptr_t)owner->native->esp, at = (uintptr_t)v->payload;
    if (at >= base && at - base < 1024u * 0x400u && !((at - base) % 0x400u) &&
        owner->native->esps[(at - base) / 0x400u].short_strike_retired)
      return short_strike_retired_esp(owner, v);
  }
 if(r703_attack_esp_bound(owner,v))return 1;
 if(owner&&owner->native&&v&&v->payload){const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
  if(at>=base&&at-base<1024u*0x400u&&!((at-base)%0x400u)&&owner->native->esps[(at-base)/0x400u].r203_evade_member)return r203_evade_esp_bound(owner,v);}

 if(r200_attack_esp_claimed(owner,v))return r200_attack_esp_bound(owner,v);
 /* A known slide allocation cannot fall through a looser legacy family
  * after serial/actor/record corruption, including before 3013B8 writes23A. */
 if(owner&&owner->native&&owner->native->owner==owner&&v&&v->payload){
  const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
  if(at>=base&&at-base<1024u*0x400u&&!((at-base)%0x400u)&&
     owner->native->esps[(at-base)/0x400u].em02_capture)
   return em02_capture_sprite(owner,v,(unsigned)((at-base)/0x400u));
  if(at>=base&&at-base<1024u*0x400u&&!((at-base)%0x400u)&&
     owner->native->esps[(at-base)/0x400u].registered_em0a_melee)
   return registered_em0a_melee_esp_bound(owner,v);
  if(at>=base&&at-base<1024u*0x400u&&!((at-base)%0x400u)&&
     owner->native->esps[(at-base)/0x400u].r100_slide_member)
   return r100_slide_esp_bound(owner,v);
 }
 if(!v||!v->payload||v->payload_size!=0x400||v->actor!=v->selector||
    !v->record.bytes||v->record.size!=0x2f0)return 0;
 const uint32_t profile=w(v->payload+0x23a);
 /* The model-aware114C birth captured its actual MD3 lender in
  * heat_model. Validate that allocation/epoch after the C1 changed;
  * raw physical EM0B alone cannot authenticate a surviving ESP. */
 int r300_melee = 0;
 if (profile == 0x00660058u && owner && owner->native && owner->native->owner == owner) {
   const uintptr_t base = (uintptr_t)owner->native->esp, at = (uintptr_t)v->payload;
   if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
     return 0;
   const esp_metadata *m = owner->native->esps + (at - base) / 0x400u;
   if (r300_md3_trail_owner(m->heat_model, v->actor)) {
     r300_melee = m->associated && !m->quiesced && m->serial == v->serial &&
                  m->record.bytes == v->record.bytes && m->actor == v->actor &&
                  m->selector == v->selector && r603_c8_source_live(m->heat_model, &m->source);
     if (!r300_melee)
       return 0;
   }
 }
 int r205_melee = 0;
 if (profile == 0x00660058u && owner && owner->native && owner->native->owner == owner &&
     r205_em1a_melee_actor(v->actor)) {
   const uintptr_t base = (uintptr_t)owner->native->esp, at = (uintptr_t)v->payload;
   if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
     return 0;
   const esp_metadata *m = owner->native->esps + (at - base) / 0x400u;
   r205_melee = m->associated && !m->quiesced && m->serial == v->serial &&
                m->record.bytes == v->record.bytes && m->actor == v->actor && m->selector == v->selector &&
                r205_em1a_melee_owner(m->heat_model, v->actor) &&
                r603_c8_source_live(m->heat_model, &m->source);
   if (!r205_melee)
     return 0;
 }
 if (profile == 0x00660058u && (r300_melee || r205_melee || r200_em1a_effect_actor(v->actor) ||
                                em10_trail_actor(v->actor) || em2c_trail_actor(v->actor))) {
   gh_effect_view est;
   if (gh_effect_est_at_00306030(owner, 0x58, 0x66, &est) || !est.bytes || est.size < 16 + 4 * 0x2f0 ||
       w(est.bytes + 4) != 4)
     return 0;
   for (unsigned i = 0; i < 4; ++i)
     if (v->record.bytes == est.bytes + 16 + i * 0x2f0)
       return v->type == v->record.bytes[0x133] && r200_em1a_melee_row(v->record.bytes, i);
 }
 int r603_short = 0, stage2_md0 = 0;
 if (owner && owner->native && v->payload) {
   const uintptr_t begin = (uintptr_t)owner->native->esp, at = (uintptr_t)v->payload;
   if (at >= begin && at - begin < 1024u * 0x400u && !((at - begin) % 0x400u)) {
     const esp_metadata *m = owner->native->esps + (at - begin) / 0x400u;
     stage2_md0 = (profile == 0x002c0058u || profile == 0x005a0058u || profile == 0x002b0058u ||
                   profile == 0x00460058u) &&
                  m->associated && !m->quiesced && m->serial == v->serial &&
                  m->record.bytes == v->record.bytes && m->actor == v->actor &&
                  m->selector == v->selector && stage2_md0_retained_trail_owner(m->heat_model, v->actor);
     r603_short = m->associated && !m->quiesced && m->serial == v->serial &&
                  m->record.bytes == v->record.bytes && m->actor == v->actor &&
                  m->selector == v->selector && r603_short_carrier(m->heat_model, v->actor) &&
                  r603_c8_source_live(m->heat_model, &m->source);
   }
 }
 if (profile == 0x005c0058u && (em0f_route_effect_room(v->actor) == 0x101 || r603_short)) {
   gh_effect_view est;
   if (gh_effect_est_at_00306030(owner, 0x58, 0x5c, &est) || !est.bytes || est.size < 16 + 6 * 0x2f0 ||
       w(est.bytes + 4) != 6)
     return 0;
   for (unsigned i = 0; i < 6; i++)
     if (v->record.bytes == est.bytes + 16 + i * 0x2f0)
       return v->type == v->record.bytes[0x133] && em0f_short_strike_row(v->record.bytes, i);
   return 0;
 }
 if((profile==0x00500058u||profile==0x00140058u)&&r103_paired_kick_actor(v->actor)){
  gh_effect_view est;
  const unsigned member=profile>>16,count=member==0x14?5:6;
  if(gh_effect_est_at_00306030(owner,0x58,member,&est)||!est.bytes||
     est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
  for(unsigned i=0;i<count;i++)
   if(v->record.bytes==est.bytes+16+i*0x2f0)
    return v->type==v->record.bytes[0x133]&&r103_paired_kick_row(v->record.bytes,member);
  return 0;
 }
 const unsigned pincer_group=profile>>16;
 const unsigned pincer_rows=(profile&0xffffu)==0x58?r103_pincer_effect_rows(pincer_group):0;
 if(pincer_rows&&r103_pincer_boss(v->actor)){
  gh_effect_view est;
  if(gh_effect_est_at_00306030(owner,0x58,pincer_group,&est)||
     !est.bytes||est.size<16+pincer_rows*0x2f0||w(est.bytes+4)!=pincer_rows)return 0;
  for(unsigned i=0;i<pincer_rows;i++)
   if(v->record.bytes==est.bytes+16+i*0x2f0)
    return v->type==v->record.bytes[0x133]&&r103_pincer_effect_row(v->record.bytes,pincer_group,i);
  return 0;
 }
 const unsigned slide_group=profile>>16;
 const unsigned slide_rows=(profile&0xffffu)==0x58?r103_em0a_slide_rows(slide_group):0;
 if(slide_rows&&slide_group!=0x1f&&slide_group!=0x17&&r103_em0a_effect_actor(v->actor)){
  gh_effect_view est;
  if(gh_effect_est_at_00306030(owner,0x58,slide_group,&est)||
     !est.bytes||est.size<16+slide_rows*0x2f0||w(est.bytes+4)!=slide_rows)return 0;
  for(unsigned i=0;i<slide_rows;i++)
   if(v->record.bytes==est.bytes+16+i*0x2f0)
    return v->type==v->record.bytes[0x133]&&r103_em0a_slide_row(v->record.bytes,slide_group,i);
  return 0;
 }
 if(profile==0x00290058u)return 0;
 const int wave4_short=profile==0x002c0058u&&r101_wave4_em27_actor(v->actor);
 const int r200_wave=profile==0x002c0058u&&r200_short_attack_trail_actor(v->actor);
 if(!wave4_short&&!r200_wave&&!stage2_md0&&!em00_family_attack_actor(v->actor)&&!em0a_attack_room(v->actor))return 0;
 const unsigned index=v->payload[0x23c]|((unsigned)v->payload[0x23d]<<8);
 if(v->type!=9&&v->type!=0x12&&v->type!=0x1a&&v->type!=0x20&&((index!=0x1d&&index!=0x26)||v->type))return 0;
 gh_effect_emitter_view emitter;
 if(!gh_effect_create_emitter_at(owner,v->emitter_slot,&emitter)&&emitter.serial==v->emitter_serial)
    return emitter.actor==v->actor&&emitter.selector==v->selector&&
       emitter.record.bytes==v->record.bytes&&gh_effect_em00_attack_emitter_is_bound(&emitter);
 if((profile&0xffffu)==0x58&&(wide_strike_effect_room(v->actor,index)||(stage2_md0&&(index==0x2b||index==0x46)))){
  gh_effect_view est;
  if(gh_effect_est_at_00306030(owner,0x58,index,&est)||!est.bytes||
     est.size<16+6*0x2f0||w(est.bytes+4)!=6)return 0;
  for(unsigned i=0;i<6;i++)
   if(v->record.bytes==est.bytes+16+i*0x2f0)
    return v->record.bytes[0x133]==v->type&&wide_strike_effect_row(v->record.bytes);
  return 0;
 }
 if(em0a_attack_index(index)){
  const unsigned count=em0a_attack_effect_count(em0a_attack_room(v->actor),index);
  gh_effect_view est;
  if(!count||gh_effect_est_at_00306030(owner,0x58,index,&est)||
     !est.bytes||est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
  for(unsigned i=0;i<count;++i)
   if(v->record.bytes==est.bytes+16+i*0x2f0)
    return v->record.bytes[0x133]==v->type&&em0a_attack_effect_row(v->record.bytes,index);
  return 0;
 }
 /* The original part 25/21 sprites detach from their positive-part emitters.
  * Validate the official EST and actor below even after that detachment. */
 if(!wave4_short&&!r200_wave&&((!stage2_md0&&!em00_family_attack_actor(v->actor))||(index!=0x2c&&index!=0x5a)))return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0x58,index,&est)||!est.bytes||est.size<16+4*0x2f0)return 0;
 for(unsigned i=0;i<4;i++){
    const uint8_t *row=est.bytes+16+i*0x2f0;
    if(row==v->record.bytes)return row[0x133]==v->type;
 }
 return 0;
}

static int stamp19_attack_esp_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(!v||!v->payload||v->payload_size!=0x400||!em02_em03_attack_actor(v->actor)||v->actor!=v->selector||
    v->actor->original_vtable214!=0x4479c8||
    !v->record.bytes||v->record.size!=0x2f0||(v->type!=9&&v->type!=0x12))
  return 0;
 gh_effect_emitter_view emitter;
 if(!gh_effect_create_emitter_at(owner,v->emitter_slot,&emitter)&&emitter.serial==v->emitter_serial)
  return emitter.actor==v->actor&&emitter.selector==v->selector&&
      emitter.record.bytes==v->record.bytes&&gh_effect_stamp19_attack_part_is_bound(&emitter);
 if(w(v->payload+0x23a)!=0x002d0058u)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0x58,0x2d,&est)||!est.bytes||est.size<16+4*0x2f0||
    w(est.bytes+4)!=4)return 0;
 for(unsigned i=0;i<4;i++){
  const uint8_t *row=est.bytes+16+i*0x2f0;
  if(row==v->record.bytes)return row[0x133]==v->type&&row[0xbe]==15;
 }
 return 0;
}

static int r601_shield_esp_bound(const gh_game_effects *owner, const gh_effect_esp_view *v)
{
  if (!owner || !owner->native || !owner->native->esp || !v || !v->payload || v->payload_size != 0x400 ||
      (w(v->payload + 0x23a) != 0x00930058 &&
       (w(v->payload + 0x23a) != (r203_shield_effect_row_index(owner, v->record) << 16 | 0x58u) ||
        !r203_shield_effect_row_index(owner, v->record))) ||
      (v->type != 9 && v->type != 0x1a) || !v->actor || v->selector != v->actor ||
      !r601_shield_effect_row(owner, v->record))
    return 0;
  const uintptr_t base = (uintptr_t)owner->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const esp_metadata *m = owner->native->esps + (at - base) / 0x400u;
  return m->associated && m->serial == v->serial && m->actor == v->actor && m->selector == v->selector &&
         m->record.bytes == v->record.bytes && m->type == v->type &&
         r601_shield_effect_live(&m->shield_wait) && v->actor == &m->shield_wait.factory->object.view;
}

int gh_effect_weapon_esp_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(r506_37a_fx_esp(owner,v))return 1;
 if(r601_shield_esp_bound(owner,v))return 1;
 if(!v||!v->payload||v->payload_size!=0x400||!v->record.bytes||v->record.size!=0x2f0||
    (v->type!=9&&v->type!=0x12&&v->type!=0x18&&v->type!=0x1a)||
    v->type!=v->record.bytes[0x133]||!weapon_swing_room(v->actor,v->selector))
  return 0;
 gh_effect_emitter_view emitter;
 if(!gh_effect_create_emitter_at(owner,v->emitter_slot,&emitter)&&emitter.serial==v->emitter_serial)
  return emitter.actor==v->actor&&emitter.selector==v->selector&&
         emitter.record.bytes==v->record.bytes&&gh_effect_r101_weapon_emitter_is_bound(&emitter);
 if(v->selector&&w(v->selector->bytes+0x564)==0x227){
  if(!owner||!owner->native||!owner->native->esp)return 0;
  const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
  if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
  const esp_metadata *issued=owner->native->esps+(at-base)/0x400u;
  void *registered=NULL;
  if(!issued->associated||issued->serial!=v->serial||issued->actor!=v->actor||issued->selector!=v->selector||
     !object_owner_live(&issued->object)||gh_room_object_lookup(issued->object.pools,issued->object.handle,
       GH_ROOM_OBJECT_OM,issued->object.factory,&registered)||!registered)return 0;
  const gh_om_object *weapon=registered;
  if(weapon->runtime_kind!=0x363||issued->source.owner!=weapon->resource_manager||
     gh_game_objects_validate_source(weapon->resource_manager,&issued->source,weapon->resource.bytes,weapon->resource.file_extent))return 0;
 }
 const uint32_t profile=w(v->payload+0x23a);
 const unsigned count=weapon_est_count(weapon_swing_room(v->actor,v->selector),profile>>16);
 if((profile&0xffffu)!=0x58||!count)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0x58,profile>>16,&est)||!est.bytes||
    est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;i++){
  const uint8_t *row=est.bytes+16+i*0x2f0;
  if(row==v->record.bytes)return r101_weapon_est_row(profile>>16,row,i);
 }
 return 0;
}

int gh_effect_attack_esp_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(gh_effect_r501_ship_esp_is_bound(owner,v))return 1;
 const int r603=r603_c8_esp(owner,v);if(r603>=0)return r603;
 if(gh_effect_r702_wave_esp_is_bound(owner,v))return 1;
 if(r200_attack_esp_claimed(owner,v))return r200_attack_esp_bound(owner,v);
 if(gh_effect_em00_attack_esp_is_bound(owner,v)||stamp19_attack_esp_bound(owner,v)||
    gh_effect_weapon_esp_is_bound(owner,v)||
    (v&&(v->type==9||v->type==0x12)&&((gh_effect_em03_esp_is_bound(owner,v)||(gh_effect_r500_drinking_esp_is_bound(owner,v)||gh_effect_em6a_entry_esp_is_bound(owner,v)))||gh_effect_registered_object_esp_is_bound(owner,v))))return 1;
 if(!v||v->type!=0x12||!v->payload||v->payload_size!=0x400)return 0;
 const uint32_t profile=w(v->payload+0x23a);
 return (profile&0xffffu)==0xa8&&em03_melee_row(owner,v->record,v->actor,v->selector,profile>>16);
}

int gh_effect_r003_esp08_row(gh_effect_view row)
{
 const uint8_t *r=row.bytes;
 return r&&row.size==0x2f0&&w(r)==0x1e3e8010u&&w(r+4)==0x00a00000u&&
    r[0xbe]==0xfcu&&r[0x133]==8&&r[0x18c]==0&&r[0x18f]==0;
}

int gh_effect_esp08_grid_row(gh_effect_view row)
{
 const uint8_t *r=row.bytes;
 return r&&row.size==0x2f0&&w(r)==0x1e3e8010u&&w(r+4)==0x00800000u&&
    r[0xbe]==0xfcu&&r[0x133]==8&&w(r+0x18c)==0x00640002u&&
    r[0x12e]==50&&!r[0x28c]&&!r[0x28d]&&r[0x290]==2;
}

/* 291D48 issues two distinct parentless screen grids. A visually identical
 * row from another source is not the grid stopped by 306200(NULL,1,2). */
int gh_effect_special_grid_bound(const gh_game_effects *e,gh_effect_view row,uint32_t profile,uint32_t kind)
{
 const unsigned member=profile>>16;
 const int enter=member==9;
 if(!e||(profile&0xffffu)||(!enter&&member!=10)||kind!=(enter?1u:UINT32_MAX)||
    !gh_effect_esp08_grid_row(row))return 0;
 gh_effect_view est;
 const unsigned count=enter?4:1;
 return !gh_effect_est_at_00306030(e,0,member,&est)&&est.bytes&&
    est.size>=16+count*0x2f0&&w(est.bytes+4)==count&&
    row.bytes==est.bytes+16+(count-1)*0x2f0;
}

int gh_effect_esp08_screen_row(gh_effect_view row)
{
 return gh_effect_r003_esp08_row(row)||gh_effect_esp08_grid_row(row);
}

/* An exchanged MD0 keeps the factory's EM00 resource. The selector
 * compared at actor teardown is the live EM27 dependency instead. */
static int event_owns_row(const gh_game_effects *,uint32_t,gh_effect_view);

/* Native R103 EM04 owns its MD0 death dust. Capture the same model,
 * resource and registry identity used by the other unlinked ground rows. */
/* The short unarmed waves share EM04, but their MD occurrences are
 * distinct. This part of the identity survives manager unlink. */
static int r103_wave_ground_owner(const gh_actor_model *model)
{
  if (!model || !model->work || model->work->room != 0x103 || !model->enemy_entry)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  /* The third EM04 body has one extra part. The resource occurrence
   * is checked against the request and placement below. */
  const unsigned expected_parts = e->request.dependency_kind == 0x20a ? 31u : 30u;
  if (!gh_enemy204_is_r103_entry(&e->request, 0x103) || model->part_count != expected_parts ||
      e->resource.kind != 0x204 || e->resource.file_extent != 5274560u)
    return 0;
  const unsigned stamp = e->request.entry_number;
  return ((stamp == 2 || stamp == 3) && e->request.dependency_kind == 0x200 &&
          !e->initialize.model.occurrence) ||
         ((stamp == 6 || stamp == 7) && e->request.dependency_kind == 0x203 &&
          e->initialize.model.occurrence == 1) ||
         /* EM04's third registered wave uses its own MD2. Capture its
          * world-dust source before the same standing death unpublishes it. */
         ((stamp == 4 || stamp == 5) && e->request.dependency_kind == 0x20a &&
          e->initialize.model.occurrence == 2);
}

static int r103_wave_ground_source(const gh_actor_model *model, const gh_title_player_view *actor)
{
  return r103_wave_ground_owner(model) && registered_enemy_resource_owner(model, actor);
}

static uint16_t ground_sprite_dependency(const gh_effect_emitter_view *source)
{
 const gh_actor_model *model=source->model;
 const gh_title_player_view *actor=source->actor;
 if(!actor||actor!=source->selector)return 0;
 const emitter_metadata *issued=emitter_creator_record(source);
 if (r103_wave_ground_source(model,actor) && gh_effect_stamp19_death_part_is_bound(source))
   return model->enemy_entry->request.dependency_kind;
 if(standing_dust_source(model,actor)&&gh_effect_stamp19_death_part_is_bound(source))return (uint16_t)w(actor->bytes+0x564);
 /* Capture at live birth. The original emitter slot may be reused before
  * these unlinked58:02 particles finish; never reconstruct this at free. */
 if(issued&&issued->r206_jump_landing&&(native_jump_counter_landing_source(model,actor,0)||
    r400_death_effect_owner(model,actor,0)||r607_jump_landing_source(model,actor,0))&&
    gh_effect_stamp19_death_part_is_bound(source))return (uint16_t)w(actor->bytes+0x564);
 if(issued && issued->arena_md2_recoil==3 && model && model->work &&
    (model->work->room==0x702 || model->work->room==0x802 ||
     (model->work->room==0x701&&model->motion_owner&&gh_r701_take19_owner(&model->motion_owner->b))) &&
    model->enemy_entry && actor==&model->enemy_entry->object.view &&
    gh_effect_stamp19_death_part_is_bound(source))return (uint16_t)w(actor->bytes+0x564);
 if(issued&&issued->late_death&&gh_effect_stamp19_death_part_is_bound(source))return (uint16_t)w(actor->bytes+0x564);
 if(issued&&issued->r302_death&&counter_emitter_actor_live(issued)&&model&&model->motion_owner&&
    gh_r302_death_binding(model->motion_owner)&&actor==&model->enemy_entry->object.view&&issued->provider_model==model&&
    issued->partner_resource.source.owner&&issued->partner_resource.file_extent_known&&
    issued->partner_resource.file_extent<=issued->partner_resource.size&&
    !gh_game_objects_validate_source(issued->partner_resource.source.owner,&issued->partner_resource.source,
      issued->partner_resource.bytes,issued->partner_resource.file_extent))return 0x252;
 if(issued&&issued->r202_escort_death&&counter_emitter_actor_live(issued)&&
    (gh_r202_escort_model(model,actor)||
     (gh_r201_pair205_death_model(model)&&actor==&model->enemy_entry->object.view))&&
    issued->provider_model==model&&issued->partner_resource.source.owner&&
    issued->partner_resource.file_extent_known&&issued->partner_resource.file_extent<=issued->partner_resource.size&&
    !gh_game_objects_validate_source(issued->partner_resource.source.owner,&issued->partner_resource.source,
      issued->partner_resource.bytes,issued->partner_resource.file_extent))return (uint16_t)w(actor->bytes+0x564);
 /* R202 can send the leader away before the last spawn and landing
  * particles expire. Record ownership before the EMS row is unpublished. */
 if(model&&model->work&&model->work->room==0x202&&model->enemy_entry&&
    gh_enemy203_is_r202_entry(&model->enemy_entry->request,0x202)&&
    !model->enemy_entry->request.entry_number&&actor==&model->enemy_entry->object.view&&
    w(actor->bytes+0x564)==0x251&&gh_enemy_entry_model_has_registered_resource(model))return 0x251;
 /* The R203 outro can unlink EM1C before the last 58:02 dust has
  * expired. Authenticate the live body now, before its EMS slot retires. */
 if(model&&model->motion_owner&&model->motion_owner->b.model==model&&
    gh_actor_motion_r203_em1c_binding(&model->motion_owner->b)&&
    actor==&model->enemy_entry->object.view)return 0x21c;
 /* Capture the R102 exchange dependency on the original
  * MD0 before EMS unpublishes it or the emitter slot is reused. */
 if((gh_enemy_entry_model_is_r105_em27(model)||(model&&model->work&&model->work->room==0x102&&
     gh_enemy_entry_model_is_placed_em27(model)))&&actor==&model->enemy_entry->object.view&&
    gh_enemy_entry_has_exchange_item(model->enemy_entry)&&w(actor->bytes+0x564)==0x227)return 0x227;
 if(registered_enemy_effect_owner(model,actor,0x20a,2,0xac4)||
    (gh_enemy_entry_model_is_default_counter(model)&&registered_enemy_resource_owner(model,actor)))
  return (uint16_t)model->enemy_entry->request.dependency_kind;
 return 0;
}

/* Original2EA908/2EA9F0 are shared by the attached EV13 atlas rows.
 * These complete original descriptors exclude the screen and distorted arms.
 * Registry membership and the real event part remain separate requirements. */
static int event_world08_row(gh_effect_view row)
{
 if(!row.bytes||row.size!=0x2f0)return 0;
 uint64_t h=UINT64_C(0xcbf29ce484222325);
 for(unsigned i=0;i<0x2f0;i++)h=(h^row.bytes[i])*UINT64_C(0x100000001b3);
 switch(h){
 /* EV33 EL25 world sprites, bound to the active EST and actor root. */
 case UINT64_C(0x05e4b35a634b5415):
 case UINT64_C(0x1020c18033865439):
 case UINT64_C(0x19c824a2d18811fc):
 case UINT64_C(0x1bdc5be4b1cb1e8e):
 case UINT64_C(0x1d3c06d19f16e800):
 case UINT64_C(0x200dc82aeb3ed948):
 case UINT64_C(0x2a4e41e86fb2acab):
 case UINT64_C(0x33d1d528202c6642):
 case UINT64_C(0x5be2d3285f8e8184):
 case UINT64_C(0x65aaf0553db0831f):
 case UINT64_C(0xb25a1b228e9b2cf9):
 case UINT64_C(0xb5a41303540185aa):
 case UINT64_C(0xce711cbd4ff5072f):
 case UINT64_C(0x693caf693a9f4d91): /* EV33 EL6F. */
 case UINT64_C(0x15cb5ae3770a8055):
 case UINT64_C(0xfd5297263c121db5):
 case UINT64_C(0x3569300da6920794):
 case UINT64_C(0x3b34dee870f8e0b0):
 case UINT64_C(0x6467cc493a46e436):
 case UINT64_C(0x5d1ed0ab7cdf93ac):
 case UINT64_C(0xc923e9043ad5a3af): /* EV25 cut15 EL16 root. */
 case UINT64_C(0x58c7ceadc7a93af9): /* EV25 cut14 EL16 part0. */
 case UINT64_C(0xd21bcddd08afb5a1): /* Same actor, original part -2. */
 case UINT64_C(0xe1bd2e69c70e2acd):
  return 1;
 default:return 0;
 }
}
/* EV25 cut zero uses three free world sprites. They carry no
 * actor or selector. Bind each to its own timing row in the event EST. */
static int free_world08(const gh_game_effects *e,uint32_t tag,gh_effect_view row,
                        const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!actor&&!selector&&tag==0x70006u&&row.bytes&&row.size==0x2f0){
  gh_effect_view est;const uint8_t*r=row.bytes;
  return !lookup_est(e,6,7,&est)&&est.bytes&&est.size>=16+10*0x2f0&&w(est.bytes+4)==10&&
    (r==est.bytes+16+4*0x2f0||r==est.bytes+16+5*0x2f0)&&w(r)==0x1e000010u&&
    w(r+4)==0x800000u&&w(r+0xbc)==0xff0001u&&w(r+0xc0)==0x10000u&&w(r+0x128)==0xff000100u&&
    r[0x12e]==34&&w(r+0x130)==0x08000001u&&!w(r+0x134)&&w(r+0x18c)==10&&!w(r+0x2a0);
 }
 if(actor||selector||tag!=0x00010006u||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view group;
 if(gh_effect_est_at_00306030(e,6,1,&group)||!group.bytes||
    group.size<16+5*0x2f0||w(group.bytes+4)!=5)return 0;
 static const uint64_t ids[]={UINT64_C(0x7d66791a9048b113),
    UINT64_C(0xbc351a78a278c07b),UINT64_C(0x5143c5357ef58a1e)};
 for(unsigned i=0;i<3;i++)if(row.bytes==group.bytes+16+(i+1)*0x2f0){
  uint64_t h=UINT64_C(0xcbf29ce484222325);
  for(unsigned j=0;j<0x2f0;j++)h=(h^row.bytes[j])*UINT64_C(0x100000001b3);
  return h==ids[i];
 }
 return 0;
}

static int event_world08_emitter_bound(const gh_game_effects*e,const gh_effect_emitter_view*s)
{
 if(!e||!e->native||e->native->owner!=e||!s||!s->payload||s->payload_size!=0x260)return 0;
 const uintptr_t base=(uintptr_t)e->native->emitters,at=(uintptr_t)s->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata*m=e->native->slots+slot;
 if(!m->associated||m->quiesced||!m->initialized||m->serial!=s->serial||m->record!=s->record.bytes||
    m->actor!=s->actor||m->selector!=s->selector||m->model!=s->model||
    !(w(e->native->emitters+0x26000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 const uint32_t tag=w(s->payload+0x18c);
 if(!s->actor&&!s->selector&&s->record.bytes[0xbe]==0xfc&&
  w(s->payload+0x110)==0x24ffu+(tag>>16)&&ev8a_member(e,tag,s->record,8))return 1;
 if(!s->actor&&!s->selector&&s->record.bytes[0xbe]==0xfc&&w(s->payload+0x110)==0x24ffu+(tag>>16)&&ev32_member(e,tag,s->record,8))return 1;
 if(tag==0x10001u&&w(s->payload+0x110)==UINT32_MAX&&!s->actor&&!s->selector){
  for(unsigned i=5;i<=7;i++)if(gh_effect_r806_row_is_bound(e,s->record,i))return 1;
 }
 if(tag==0x10001u&&w(s->payload+0x110)==1u&&r602_room1_shape(s->record,s->actor,s->selector)==7){
  gh_effect_view group;
  return !lookup_est(e,1,1,&group)&&group.bytes&&group.size>=16+7*0x2f0&&w(group.bytes+4)==7&&
   s->record.bytes==group.bytes+16+6*0x2f0;
 }
 return event_owns_row(e,tag,s->record)&&w(s->payload+0x110)==0x24ffu+(tag>>16)&&
  ((event_world08_row(s->record)&&(gh_effect_event_part_is_bound(s->record,s->actor,s->selector)||
    gh_effect_event_actor_root_is_bound(s->record,s->actor,s->selector)))||
   free_world08(e,tag,s->record,s->actor,s->selector));
}

/* The parentless flash in EV25/26 comes from the room EST. The
 * accompanying 30 particles must keep their original independent clocks. */
static int room_sequence_flash(const gh_game_effects *e,const gh_effect_emitter_view *source)
{
 const uint8_t *r=source->record.bytes;
 gh_effect_view est;
 return w(source->payload+0x18c)==0x00020001u&&!w(source->payload+0x110)&&
    e->event_registered_41c&&gh_effect_r003_esp08_row(source->record)&&
    r[0x12e]==2&&!r[0xbf]&&w(r+0x18c)==0x00505000u&&
    !gh_effect_est_at_00306030(e,1,2,&est)&&est.bytes&&
    est.size>=16+32*0x2f0&&w(est.bytes+4)==32&&r==est.bytes+16+0x2f0;
}

static int ev1a_esp08_emitter_bound(const gh_game_effects *e,const gh_effect_emitter_view *source)
{
 const uint32_t tag=w(source->payload+0x18c);
 const unsigned index=tag>>16;
 /* EV1A uses one original parentless screen row across these eight cuts. */
 const unsigned cut_rows=(1u<<2)|(1u<<3)|(1u<<5)|(1u<<6)|(1u<<7)|(1u<<8)|(1u<<10)|(1u<<11);
 if((tag&0xffffu)!=6||index>11||!(cut_rows&(1u<<index))||
    w(source->payload+0x110)!=index+0x24ffu||!e->event_registered_41c||
    !gh_effect_r003_esp08_row(source->record)||source->record.bytes[0x12e]!=2||
    source->record.bytes[0xbf])return 0;
 gh_effect_view est;
 return !gh_effect_est_at_00306030(e,6,index,&est)&&est.bytes&&
    est.size>=16+2*0x2f0&&w(est.bytes+4)>=2&&source->record.bytes==est.bytes+16+0x2f0;
}

static int om364_blast_shaded_row(const gh_game_effects *effects,const uint8_t *row)
{
 gh_effect_view authored;
 if(!row||gh_effect_est_at_00306030(effects,0x58,6,&authored)||
    !authored.bytes||authored.size<16+10*0x2f0||w(authored.bytes+4)!=10||
    row[0xbe]!=0xff||row[0x133]!=1||w(row+4)!=0x00c00000u)
  return 0;
 for(unsigned i=3;i<10;i++)
  if(row==authored.bytes+16+i*0x2f0)return 1;
 return 0;
}

/* Mint only at the real canonical emitter -> ESP14 birth. No later
 * selected cut/actor-action test may replace this issued source identity. */
static uint32_t ev40_ev5c_world07_birth(const gh_game_effects *e, const gh_effect_emitter_view *s)
{
  if (!e || !s || !s->initialized || !s->payload || s->payload_size != 0x260 || s->actor || s->selector ||
      s->model || s->part || !s->record.bytes || s->record.size != 0x2f0 || s->record.bytes[0x133] != 7)
    return 0;
  const uint32_t tag = w(s->payload + 0x18c);
  const unsigned index = tag >> 16;
  if ((tag & 65535u) != 6u || w(s->payload + 0x110) != 0x24ffu + index ||
      !event_owns_row(e, tag, s->record))
    return 0;
  static const struct {
    unsigned index, count, row;
    uint32_t hash;
  } profiles[] = {{5, 5, 2, 0xda5db91eu}, {7, 3, 1, 0x586851efu}, {10, 6, 0, 0x7814a685u},
                  {5, 6, 2, 0x47c3f8d1u}};
  for (unsigned i = 0; i < sizeof(profiles)/sizeof(*profiles); i++)
    if (index == profiles[i].index) {
      gh_effect_view est;
      if (lookup_est(e, 6, index, &est) || !est.bytes || est.size != 16 + profiles[i].count * 0x2f0 ||
          w(est.bytes + 4) != profiles[i].count ||
          s->record.bytes != est.bytes + 16 + profiles[i].row * 0x2f0)
        continue;
      uint32_t hash = 2166136261u;
      for (unsigned j = 0; j < 0x2f0; j++)
        hash = (hash ^ s->record.bytes[j]) * 16777619u;
      return hash == profiles[i].hash ? tag : 0;
    }
  return 0;
}
/* EV40's actual cut1/2/5 fullscreen ESP12 rows share the native
 * issued-child lifetime with its model and flash children. Certify once
 * at the real emitter birth, while the original EST is mounted. */
static uint32_t ev40_world12_birth(const gh_game_effects *e, const gh_effect_emitter_view *s)
{
  if (!e || !s || !s->initialized || !s->payload || s->payload_size != 0x260 || s->actor || s->selector ||
      s->model || s->part || !s->record.bytes || s->record.size != 0x2f0 ||
      s->record.bytes[0x133] != 0x12 || s->record.bytes[0xbe] != 0xfc)
    return 0;
  const uint32_t tag = w(s->payload + 0x18c);
  const unsigned cut = tag >> 16;
  if ((tag & 65535u) != 6u || w(s->payload + 0x110) != 0x24ffu + cut || w(s->payload + 0x118) != 6u ||
      !event_owns_row(e, tag, s->record))
    return 0;
  const unsigned count = (cut == 1 || cut == 2) ? 3u : cut == 5 ? 5u : 0u, row = cut == 5 ? 1u : 2u;
  gh_effect_view est;
  if (!count || lookup_est(e, 6, cut, &est) || !est.bytes || est.size != 16 + count * 0x2f0 ||
      w(est.bytes + 4) != count || s->record.bytes != est.bytes + 16 + row * 0x2f0)
    return 0;
  uint32_t hash = 2166136261u;
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ s->record.bytes[i]) * 16777619u;
  return hash == (cut == 5 ? 0x55b810b0u : 0x65a0ab59u) ? tag : 0;
}
static uint32_t ev40_ev5c_child_birth(const gh_game_effects *e, const gh_effect_emitter_view *s)
{
  if(s&&s->record.bytes&&s->record.size==0x2f0&&s->record.bytes[0x133]==0x12)
    return ev40_world12_birth(e,s);
  if (s && s->record.bytes && s->record.size == 0x2f0 && s->record.bytes[0x133] == 7) {
    /* EV36/37 use both actor-only and bone-attached distortion nodes.
     * Capture the original live EST identity before emitter retirement. */
    const int part = s->record.bytes[0xbe] != 255;
    if (e && s->initialized && s->payload && s->payload_size == 0x260 &&
        factory_event_attachment(s->record, s->actor, s->selector, part)) {
      const uint32_t tag = w(s->payload + 0x18c);
      if ((tag & 65535u) != 6u || w(s->payload + 0x110) != 0x24ffu + (tag >> 16) ||
          !event_owns_row(e, tag, s->record))
        return 0;
      if (!part)
        return (!s->model && !s->part) ? tag : 0;
      const gh_actor_part *node = NULL;
      if (!s->model || s->model->native_identity != s->model || !s->model->ready ||
          !s->model->parts_ready || s->model->root.bytes != s->actor->bytes ||
          gh_actor_model_part_at(s->model, s->record.bytes[0xbe], &node) || !node || node != s->part)
        return 0;
      return tag;
    }
    return ev40_ev5c_world07_birth(e, s);
  }

  if (!e || !s || !s->initialized || !s->payload || s->payload_size != 0x260 || !s->record.bytes ||
      s->record.size != 0x2f0 || s->record.bytes[0x133] != 0x14 ||
      !ev40_ev5c_original_part(s->record, s->actor, s->selector) || !s->model || !s->part ||
      s->model->native_identity != s->model || !s->model->ready || !s->model->parts_ready ||
      s->model->root.bytes != s->actor->bytes)
    return 0;
  const gh_actor_part *part = NULL;
  if (gh_actor_model_part_at(s->model, s->record.bytes[0xbe], &part) || part != s->part)
    return 0;
  const uint32_t tag = w(s->payload + 0x18c), mode = w(s->payload + 0x110);
  if (tag == 0x10001u) {
    gh_effect_view est;
    if (mode || lookup_est(e, 1, 1, &est) || !est.bytes || est.size != 16 + 17 * 0x2f0 ||
        w(est.bytes + 4) != 17)
      return 0;
    if (s->record.bytes != est.bytes + 16 + 7 * 0x2f0 && s->record.bytes != est.bytes + 16 + 8 * 0x2f0 &&
        s->record.bytes != est.bytes + 16 + 11 * 0x2f0)
      return 0;
  } else if ((tag & 65535u) != 6u || mode != 0x24ffu + (tag >> 16) || !event_owns_row(e, tag, s->record))
    return 0;
  return tag;
}
/* Retain this original issuance through Init/Move/Trans/hidden release,
 * including emitter retirement or reuse. Never reacquire a different row,
 * model, actor or current event bank to authorize an existing child. */
static int ev40_ev5c_issued_child_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || (v->type != 0x14 && v->type != 7 && v->type != 0x12) ||
      v->creator_identity != e->native->identity || !v->payload || v->payload_size != 0x400 ||
      !v->record.bytes || v->record.size != 0x2f0 || w(v->payload + 0xf0) != esp_vtable(v->type))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 0x100000u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  const uint32_t tag = m->authored_event_child_tag;
  return tag && m->associated && !m->quiesced && m->type == v->type && m->serial == v->serial &&
         m->initialized == v->initialized && m->record.bytes == v->record.bytes &&
         m->record.size == v->record.size && m->actor == v->actor && m->selector == v->selector &&
         m->texture.bytes == v->texture.bytes && m->texture.size == v->texture.size &&
         m->secondary_texture.bytes == v->secondary_texture.bytes &&
         m->secondary_texture.size == v->secondary_texture.size && m->emitter_slot == v->emitter_slot &&
         m->emitter_serial == v->emitter_serial && m->parent_emitter == v->parent_emitter &&
         m->parent_serial == v->parent_serial && m->previous == v->previous && m->next == v->next &&
         w(v->payload + 0x23a) == tag &&
         w(v->payload + 0x10c) == (tag == 0x10001u ? 0u : 0x24ffu + (tag >> 16)) &&
         w(v->payload + 0x104) == (tag == 0x10001u ? 2u : 6u) &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}

static int ev33_gradient(const gh_game_effects*e,const gh_effect_emitter_view*s)
{
 const uint32_t tag=w(s->payload+0x18c),index=tag>>16;
 if((tag!=0x000f0006u&&tag!=0x00100006u)||w(s->payload+0x110)!=0x24ffu+index||
    s->selector||!event_owns_row(e,tag,s->record))return 0;
 gh_effect_view est;
 if(lookup_est(e,6,index,&est)||!est.bytes||est.size<16)return 0;
 const uint8_t*r=s->record.bytes,*base=est.bytes+16;
 if(w(r+0xc0)!=0x10000u||r[0x12e]!=5||w(r+0x130)!=0x01000001u||w(r+0x134)||w(r+0x18c))return 0;
 if(index==16)return !s->actor&&est.size>=16+33*0x2f0&&w(est.bytes+4)==33&&
    (r==base||r==base+0x2f0)&&w(r)==0x1efe0010u&&w(r+4)==0xc00000u&&
    w(r+0xbc)==0xff0014u&&w(r+0x128)==0xff000000u&&!w(r+0x2a0);
 if(w(r+4)==0xa00000u)return gh_effect_final_radial_bound(e,tag,s->record,s->actor,NULL);
 return est.size>=16+23*0x2f0&&w(est.bytes+4)==23&&w(r)==0x1efe8010u&&w(r+4)==0x800000u&&
    w(r+0x128)==0xff000000u&&w(r+0x2a0)==0x026a0000u&&gh_effect_event_part_is_bound(s->record,s->actor,NULL)&&
    ((r==base+10*0x2f0&&w(r+0xbc)==0xff01000fu)||(r==base+11*0x2f0&&w(r+0xbc)==0xff01000cu));
}

/* EV6B2EFFF0 group1 creates three real ESP01 gradients per explosion.
 * The nine records retain their complete ISO group and native emitter
 * identities; this grants the original creator, not a substitute sprite. */
static int ev6b_world10_gradient(const gh_game_effects *e, const gh_effect_emitter_view *s)
{
  if (!e || !s || !s->initialized || !s->payload || s->payload_size != 0x260 || s->actor || s->selector ||
      s->model || s->part || !s->record.bytes || s->record.size != 0x2f0 || s->record.bytes[0x133] != 1 ||
      s->record.bytes[0x136] != 1 || w(s->payload + 0x110) != UINT32_MAX || w(s->payload + 0x1e8) != 6u)
    return 0;
  const uint32_t tag = w(s->payload + 0x18c);
  const unsigned index = tag >> 16;
  gh_effect_view est;
  if ((tag & 65535u) != 6u || lookup_est(e, 6, index, &est) || !ev6b_world10_burst_est(index, est) ||
      !event_owns_row(e, tag, s->record))
    return 0;
  const unsigned offset = index == 9 ? 3u : 4u;
  return s->record.bytes == est.bytes + 16 + offset * 0x2f0 ||
         s->record.bytes == est.bytes + 16 + (offset + 1) * 0x2f0 ||
         s->record.bytes == est.bytes + 16 + (offset + 3) * 0x2f0;
}

/* C2:E row2/3 are the original detached gradient sprites. The issuing
 *1B967C call and six immutable row hashes are certified at3066D0. */
/*1CDFD4's CD:13 row5 is the original world ESP01 gradient.
 *The issued node has copied306838's position: retain its slot/serial/row,
 *never a borrow from the retired36A or its original boss. */
static int om36a_impact_gradient(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->initialized || !v->payload ||
      v->payload_size != 0x260 || v->actor || v->selector || v->model || v->part ||
      w(v->payload + 0x18c) != 0x001300cdu || w(v->payload + 0x110) != UINT32_MAX || !v->record.bytes ||
      v->record.size != 0x2f0 || v->record.bytes[0xbe] != 0xff || v->record.bytes[0x133] != 1 ||
      !om36a_effect_row(e, 0x13, v->record))
    return 0;
  const uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->emitters;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  gh_effect_view est;
  if (lookup_est(e, 0xcd, 0x13, &est) || est.size != 16 + 7 * 0x2f0 ||
      v->record.bytes != est.bytes + 16 + 5 * 0x2f0)
    return 0;
  return m->associated && m->initialized && !m->quiesced && m->serial == v->serial &&
         m->record == v->record.bytes && !m->actor && !m->selector && !m->model && !m->object.handle &&
         (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}
static int projectile_hit_gradient_row(const gh_game_effects*e,gh_effect_view row,uint32_t profile)
{
 if(!row.bytes||row.size!=0x2f0||row.bytes[0xbe]!=0xff||row.bytes[0x133]!=1||
  w(row.bytes+0x130)!=0x01000001u)return 0;
 gh_effect_view est;
 if (profile != 0xe00c2u && profile != 0x800aeu)
   return 0;
 const unsigned count = profile == 0x800aeu ? 7u : 6u;
 if (gh_effect_est_at_00306030(e, profile & 65535u, profile >> 16, &est) || !est.bytes ||
     est.size < 16 + count * 0x2f0 || w(est.bytes + 4) != count)
   return 0;
 if (count == 7 && row.bytes == est.bytes + 16 + 6 * 0x2f0)
   return w(row.bytes) == 0x1efee010u && w(row.bytes + 4) == 0x00c00000u &&
          w(row.bytes + 0x128) == 0xff000000u;
 return (row.bytes==est.bytes+16+2*0x2f0&&w(row.bytes)==0x1efe8010u&&w(row.bytes+4)==0x00c01000u)||
  (row.bytes==est.bytes+16+3*0x2f0&&w(row.bytes)==0x1efee010u&&w(row.bytes+4)==0x00c00000u);
}
/* EM79 D0:1 row1: part-zero ESP15 sparks, retaining the registered
 * EM79 attachment and captured resource through mixed803. */
static int r804_world_sparks_row(const gh_game_effects *e, gh_effect_view row, int hash_row)
{
  if (!e || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est;
  if (lookup_est(e, 0xd0, 1, &est) || !est.bytes || est.size < 16 + 3 * 0x2f0 || w(est.bytes + 4) != 3 ||
      row.bytes != est.bytes + 16 + 0x2f0)
    return 0;
  const uint8_t *r = row.bytes;
  if (w(r) != 0x1efee010u || w(r + 4) != 0x00c00000u || w(r + 0xbc) != 1 || w(r + 0x128) != 0xff000000u ||
      w(r + 0x130) != 0x15000001u || w(r + 0x134) != 0xa1eu || w(r + 0x13c) != 0x3e4ccccdu ||
      w(r + 0x16c) || w(r + 0x170) || w(r + 0x18c) != 12 || w(r + 0x2a0))
    return 0;
  if (!hash_row)
    return 1;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ r[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0xdd3fe8470457fedf);
}

gh_effect_status gh_effect_create_esp_allocate_002faa88(const gh_effect_release_bindings*b,unsigned source_slot,uint32_t source_serial,unsigned*slot,uint32_t*serial,int*allocated,uint32_t*f){
 if(!b||!slot||!serial||!allocated||!f)return GH_EFFECT_ARGUMENT;*f=0;*allocated=0;*slot=0;*serial=0;
 gh_game_effects*e=b->effects;if(!e||!e->native||e->native->owner!=e||e->native->esp!=b->esp||e->native->emitters!=b->emitters||b->esp_bytes<0x100180||b->emitter_bytes<0x26060)return GH_EFFECT_ARGUMENT;
 gh_effect_emitter_view source;gh_effect_status status=gh_effect_create_emitter_at(e,source_slot,&source);if(status||source.serial!=source_serial||!source.initialized)return GH_EFFECT_ARGUMENT;
 const uint8_t *r=source.record.bytes;
 const unsigned child=r[0x133];
 const uint32_t attack_profile=w(source.payload+0x18c);
 const int em30=gh_enemy3031_em30_emitter_bound(e,&source);
 const int r100_slide=r100_slide_source_bound(e,&source);
 if((attack_profile&0xffffu)==0x58&&r103_em0a_slide_rows(attack_profile>>16)&&
    (r100_slide_actor(source.actor)||r102_slide_actor(source.actor)||r101_slide_actor(source.actor))&&!r100_slide){*f=0x2faa88;return GH_EFFECT_UNSUPPORTED;}
 const int r203_evade=r203_evade_emitter_bound(&source);
 const int legacy_attack=(((attack_profile&0xffffu)==0x58&&
    (r103_em0a_slide_rows(attack_profile>>16)||r103_pincer_effect_rows(attack_profile>>16)))||
    child==9||child==0x12||child==0x1a||child==0x20||
    attack_profile==0x00500058u||attack_profile==0x00140058u||(!child&&(attack_profile==0x001d0058u||
    attack_profile==0x00260058u||attack_profile==0x00290058u)))&&gh_effect_em00_attack_emitter_is_bound(&source);
 const int attack=r203_evade||legacy_attack||r703_attack_emitter_bound(&source);
 const int knock=(r[0x133]==0||r[0x133]==9||
    (r[0x133]==0x1a&&(((r[0xbe]==25||r[0xbe]==21)&&attack_profile==0x002f0058u)||
     (r[0xbe]==25&&attack_profile==0x00300058u)||
     (!r[0xbe]&&attack_profile==0x00040058u))))&&
    gh_effect_knockdown_emitter_is_bound(&source);
 const int death_ground=r[0x133]==0x1a&&gh_effect_stamp19_death_part_is_bound(&source);
 const int retain_ground_owner =
     source.model && source.model->work &&
     (source.model->work->room == 0x802 ||
      (death_ground && r103_wave_ground_source(source.model, source.actor)) ||
      (death_ground && source.model->work->room == 0x701 && source.model->motion_owner &&
       gh_r701_take19_owner(&source.model->motion_owner->b)));
 const int player_attachment=gh_effect_player_attachment_emitter_is_bound(&source);
 const int em65_player_effect = player_attachment && !w(source.payload+0x110) &&
     (attack_profile==0x002900bdu || attack_profile==0x002a00bdu) &&
     paired_hold_registered_row(e,source.record,attack_profile>>16);
 const int player_heat_root=gh_effect_player_heat_root_emitter_is_bound(&source)||(r[0x133]==3&&final_event_nopart_row(source.record)&&gh_effect_event_without_part_is_bound(source.record,source.actor,source.selector)&&event_owns_row(e,w(source.payload+0x18c),source.record));
 const int r200_attack=gh_effect_r200_attack_emitter_is_bound(e,&source);
 const int stamp19=gh_effect_stamp19_attack_part_is_bound(&source)||r200_attack;
 const int weapon=gh_effect_r101_weapon_emitter_is_bound(&source);
 const int emad=gh_effect_emad_emitter_is_bound(e,&source)||
     ((gh_effect_em03_emitter_is_bound(e,&source)||(gh_effect_r500_drinking_emitter_is_bound(e,&source)||gh_effect_em6a_entry_emitter_is_bound(&source)))||gh_effect_registered_object_emitter_is_bound(e,&source));
 const int enemy_light=gh_effect_enemy_light_emitter_is_bound(e,&source);
 const int object_root=gh_effect_registered_object_root_emitter_is_bound(e,&source);
 const int r201_short = source.model && source.model->work &&
                        (source.model->work->room == 0x201 || source.model->work->room == 0x300) &&
                        stage2_md0_retained_trail_owner(source.model, source.actor) &&
                        (attack_profile == 0x002c0058u || attack_profile == 0x005a0058u) &&
                        gh_effect_em00_attack_emitter_is_bound(&source);
 const int registered_object=gh_effect_registered_object_emitter_is_bound(e,&source);
 const int r501_cannon=gh_effect_r501_cannon_emitter_is_bound(e,&source);
 const int r501_ship=gh_effect_r501_ship_root_emitter_is_bound(e,&source);
 const unsigned late_profile=late_part_profile(w(source.payload+0x18c));
 const int late_death=late_profile>=3&&late_profile<=5&&late_part_emitter_bound(e,&source);
 const int nested_om500=gh_esp14_nested_sprite_is_bound(source.record,source.actor,source.selector);
 const int nested_part=nested_om500&&(int8_t)r[0xbe]>=0;
 const int event_part=registered_object||enemy_light||emad||stamp19||weapon||
    (player_attachment&&!(em65_player_effect&&(int8_t)r[0xbe]<0))||nested_part||
    attack||knock||death_ground||gh_effect_event_part_is_bound(source.record,source.actor,source.selector)||
    gh_effect_r101_door_break_part_is_bound(source.record,source.actor,source.selector)||
    gh_effect_r200_catapult_part_is_bound(source.record,source.actor,source.selector);
 const int devil=gh_effect_devil_emitter_is_bound(e,&source);
 const int burst_root=gh_effect_transform_root_emitter_is_bound(e,&source);
 const int bound = r501_ship || gh_effect_r702_wave_emitter_is_bound(e, &source) || burst_root || object_root ||
                   registered_object || devil || enemy_light || emad || stamp19 || weapon ||
                   player_attachment || attack || knock || death_ground || player_heat_root || r100_slide ||
                   gh_effect_r103_slide_camera_emitter_is_bound(&source) ||
                   sprite_binding(source.record, source.actor, source.selector);
 if((!bound&&(source.actor||source.selector))||((event_part||devil)?(!source.model||!source.part):(source.model||source.part))){*f=0x2faa88;return GH_EFFECT_UNSUPPORTED;}
 unsigned i;for(i=0;i<1024;i++)if(!(w(b->esp+0x100000+(i>>5)*4)&(UINT32_C(0x80000000)>>(i&31))))break;if(i==1024)return GH_EFFECT_OK;
 unsigned type=source.record.bytes[0x133];uint32_t vtable=esp_vtable(type);
 const int event_trail =
     type == 0x1f &&
     (((uint16_t)attack_profile == 6 &&
       (ev6c_trail(e, attack_profile, source.record, 0x1f) || el10_short_trail(source.record) ||
        ev21_el10_part_row(source.record) || final_event_part_row(source.record) ||
        (ev19_el10_part_row(source.record) && ev19_el10_part_row(source.record)==(attack_profile>>16) &&
         event_owns_row(e,attack_profile,source.record)))) ||
      event_ev03_el46_trail_row(e,attack_profile,source.record) ||
      attack_profile == 0x00050006u || attack_profile == 0x00060006u || attack_profile == 0x00070006u ||
      attack_profile == 0x00090006u || attack_profile == 0x000d0006u ||
      (attack_profile == 0x00040006u && ev8a_member(e, attack_profile, source.record, 0x1f))) &&
     gh_effect_event_part_is_bound(source.record, source.actor, source.selector);
 const int catapult=attack_profile==0x00130000u&&!w(source.payload+0x110)&&
     gh_effect_r200_catapult_part_is_bound(source.record,source.actor,source.selector);
 int catapult_impact_gradient=0;
 if(type==1&&attack_profile==0x00140000u&&w(source.payload+0x110)==UINT32_MAX&&
    !source.actor&&!source.selector&&r[0xbe]==0xff){
  gh_effect_view est;
  if(!gh_effect_est_at_00306030(e,0,0x14,&est)&&est.size>=16+9*0x2f0&&w(est.bytes+4)==9){
   const uint8_t *rows=est.bytes+16;
   catapult_impact_gradient=r==rows+2*0x2f0||r==rows+3*0x2f0||
       r==rows+4*0x2f0||r==rows+8*0x2f0;
  }
 }
 const int grenade_gradient=type==1&&attack_profile==0x00060058u&&
    !source.actor&&!source.selector&&w(source.payload+0x110)==UINT32_MAX&&om364_blast_shaded_row(e,r);
 const uint32_t ambient_index=attack_profile>>16;
 const int ambient_gradient=(ambient_index==1||ambient_index==2)&&(attack_profile&0xffffu)==3&&
    w(source.payload+0x110)==0x2200u+ambient_index&&!source.actor&&!source.selector&&
    r[0xbe]==0xff&&r[0x12e]==132&&(w(r)&~0x8000u)==0x1efe0010u&&w(r+4)==0x00800000u&&
    gh_effect_ambient_row_is_bound(e,ambient_index,source.record);
 const int projectile_hit_gradient=type==1&&(attack_profile==0x000e00c2u||attack_profile==0x800aeu)&&
    w(source.payload+0x110)==UINT32_MAX&&!source.actor&&!source.selector&&!source.model&&!source.part&&
    projectile_hit_gradient_row(e,source.record,attack_profile);
 if (type == 1 && !(attack_profile == 0x000a0001u && om359_emitter_bound(e, &source, 0)) &&
     !om36a_impact_gradient(e, &source) && !ev6b_world10_gradient(e, &source) && !r501_cannon &&
     !ev33_gradient(e, &source) && !projectile_hit_gradient && !grenade_gradient && !catapult &&
     !catapult_impact_gradient && !ambient_gradient && !gh_effect_em6a_entry_emitter_is_bound(&source)) {
   *f = 0x2faca8;
   return GH_EFFECT_UNSUPPORTED;
 }
 if (type == 0x25 &&
     (!r700_cylinder_record(e, source.record, attack_profile) || w(source.payload + 0x110) != UINT32_MAX ||
      source.actor || source.selector || source.model || source.part)) {
   *f = 0x2faca8;
   return GH_EFFECT_UNSUPPORTED;
 }
 if(type==0x16&&(!gh_effect_type16_row_is_bound(e,attack_profile,w(source.payload+0x110),source.record)||
    source.actor||source.selector||source.part||source.model||r[0xbe]!=0xff)){
  *f=0x2faca8;return GH_EFFECT_UNSUPPORTED;
 }
 const int street_trail=devil&&(attack_profile&0xffffu)==0x58&&street_melee_rows(attack_profile>>16);
 if (!vtable ||
     (type == 0x26 &&
      !(((attack_profile == 0x00030001u || attack_profile == 0x00010001u) && object_root) ||
        (attack_profile == 0x00040069u && object_root && om3b8_emitter_bound(e, &source, 1)))) ||
     (type == 0x24 && !r200_attack && !street_trail && !r703_attack_emitter_bound(&source) &&
      !(r203_evade &&
        (((attack_profile & 0xffffu) == 0x64 && e->native->slots[source_slot].r203_evade_member >= 0xfc) ||
         ((attack_profile & 0xffffu) == 0x58 && e->native->slots[source_slot].r203_evade_member >= 0x68 &&
          e->native->slots[source_slot].r203_evade_member <= 0x6b)))) ||
     (type == 3 && !player_heat_root &&
      !(!source.actor && !source.selector && ev8a_member(e, attack_profile, source.record, 3))) ||
     (type == 0x1f && !devil && !event_trail && !(enemy_light && attack_profile == 0x00070058u) &&
      !(player_attachment && attack_profile == 0x00210000u &&
        (player_heat_active_row(r, 8) || player_heat_active_row(r, 9))))) {
   *f = 0x2faca8;
   return GH_EFFECT_UNSUPPORTED;
 }
 const int paired_kick=attack&&attack_profile==0x00500058u&&r103_paired_kick_row(r,0x50);
 const int roulette_charge=player_attachment&&w(source.payload+0x18c)==0x00190000u&&
    w(source.payload+0x110)==UINT32_MAX&&(r[0xbe]==8||r[0xbe]==9);
 const int om307_child=type==4&&!source.actor&&!source.selector&&
     w(source.payload+0x110)==UINT32_MAX&&om307_esp04_row(e,attack_profile,source.record);
 const int held_impact=player_attachment&&attack_profile==0x001900a8u&&r104_held_impact_row(r,5);
 const int devil_player_hold=player_attachment&&attack_profile==0x00380000u&&
    !w(source.payload+0x110)&&(devil_player_hold_row(r,5)||devil_player_hold_row(r,6));
 const int radial=player_attachment&&attack_profile==0x00240000u&&!w(source.payload+0x110);
 const int shield_player_hold=player_attachment&&attack_profile==0x00450000u&&!w(source.payload+0x110)&&r203_shield_row(e,source.record);
 const int r704_step_model =
     type == 4 && attack_profile == 0x002800bdu && late_part_emitter_bound(e, &source);
 /*BC21 is a native attack: late_part_profile3 is BC26 death only.
  *Its two ESP04 shards and two ESP15 copies retain the captured264
  *handle/epoch and the complete original132670/23681296 EST.*/
 const int r602_attack_model =
     (type == 4 || type == 0x15) &&
     ((attack_profile == 0x002100bcu && r[0xbe] == 32) ||
      ((attack_profile == 0x002200bcu || attack_profile == 0x002300bcu) && r[0xbe] == 10)) &&
     !r[0xbf] && em60_attack_emitter_bound(e, &source);
 /*BC65 rows13/14: original part0 model5 mode2 shards, with no
  *impact subroutine. The whole17-row EST and captured paired owner
  *remain authoritative through their independent child lifetimes. */
 const int em64_player_shard = type == 4 && player_attachment && attack_profile == 0x006500bcu &&
                               !w(source.payload + 0x110) && !r[0xbe] && !r[0xbf] && r[0x12e] == 5 &&
                               w(r + 0x16c) == 2 && !w(r + 0x170) && w(r + 0x13c) == 0x40a00000u &&
                               !w(r + 0x18c) && paired_hold_registered_row(e, source.record, 0x65);
 const int event_model=type==4&&!source.actor&&!source.selector&&!source.model&&!source.part&&
     ev7a_world_model(e,attack_profile,w(source.payload+0x110),source.record);
 if (type == 4 && !r602_attack_model && !em65_player_effect && !em64_player_shard && !event_model && !r704_step_model && !r704_fx_emitter(e, &source) &&
     !gh_effect_em6a_entry_emitter_is_bound(&source) && !radial && !paired_kick && !roulette_charge &&
     !om307_child && !held_impact && !devil_player_hold && !shield_player_hold &&
     !((attack_profile >> 16) >= 4 && (attack_profile >> 16) <= 9 &&
       (r[0xbe] == 5 || ((attack_profile >> 16) >= 7 && !r[0xbe])) && om359_emitter_bound(e, &source, 0))) {
   const uint32_t tag = w(source.payload + 0x18c);
   const int paired_throw = tag == 0x003b006cu && (r103_boss_throw_effect_row(r, 0x3b, 10) ||
                                                   r103_boss_throw_effect_row(r, 0x3b, 11));
   int heat_activation = 0;
   if (tag == 0x00220000u)
     for (unsigned row = 14; row < 18; ++row)
       heat_activation |= player_heat_activation_row(r, row);
   if (!player_attachment || w(source.payload + 0x110) != UINT32_MAX ||
       (!paired_throw && !heat_activation && !(tag == 0x003c0063u && r203_hold_row(e, source.record)))) {
     *f = 0x2faca8;
     return GH_EFFECT_UNSUPPORTED;
   }
 }
 if(type==0x15){
  const uint32_t tag=w(source.payload+0x18c),mode=w(source.payload+0x110);
  const int boost=tag==0x004e0000u&&mode==5&&player_attack_boost_row(r,9);
  const int r203_hold=player_attachment&&tag==0x003c0063u&&mode==UINT32_MAX&&r203_hold_row(e,source.record);
  const int boss_throw=mode==UINT32_MAX&&r103_boss_throw_sparks(tag,r);
  const int em79_hold17=player_attachment&&tag==0x004600d0u&&!mode&&paired_hold_registered_row(e,source.record,0x46);
  /*BC65 row15 is the authored mode0 12-segment ring. Its complete
   *17-row EST is already pinned by the real PL1D paired-hold source. */
  const int em64_hold_ring = player_attachment && tag == 0x006500bcu && !mode && !r[0xbe] &&
                             !w(r + 0x16c) && !w(r + 0x170) && w(r + 0x13c) == 0x3e4ccccdu &&
                             w(r + 0x18c) == 12 && paired_hold_registered_row(e, source.record, 0x65);
  const int heat_activation=tag==0x00220000u&&mode==UINT32_MAX&&
    player_heat_activation_row(r,20)&&w(r+0x18c)==15;
  const int em03_ground=tag==0x000300a8u&&mode==UINT32_MAX&&!source.actor&&!source.selector&&
    r104_em03_ground_record(e,source.record,4);
  const int r804_world=tag==0x000100d0u&&!mode&&mixed803_emitter_bound(e,&source)&&
      r804_world_sparks_row(e,source.record,1);
  const int nested_copies=tag==0x00050006u&&mode==UINT32_MAX&&nested_om500&&
      (int8_t)r[0xbe]==-2&&r[0x133]==0x15&&!source.model&&!source.part;
  const int event_copies = tag == 0xe0006u && mode == 0x250du && !source.model && !source.part &&
                           ev29_el20_root_copies(source.record, source.actor, source.selector) &&
                           event_owns_row(e, tag, source.record);
  /*1CA2D4: BD1F row1 is a real37E-owned mode1 line, with the
   * same complete EST hash and retained factory/resource epoch as its
   * other two rows. Preserve mode8 and its originalpart0/FF detach. */
  const int r704_dart_copies = registered_object && attack_profile == 0x001f00bdu && mode == 8 &&
                               !r[0xbe] && r[0xbf] == 255 && w(r + 0x16c) == 1 && !w(r + 0x170) &&
                               !w(r + 0x13c) && w(r + 0x18c) == 30;
  /* AA04 row11 is the real part0 mode0 ring. The captured producer
   * validates the complete16-row EST, actual part and resource epoch. */
  const int r302_signal_copies =
      attack_profile == 0x000400aau && !mode && !r[0xbe] && r302_attack_emitter_bound(&source);
  const int r301_em70_copies =
      registered_object && tag == (r301_em70_c807_member(source.record) << 16 | 0xc8u) && !mode &&
      e->native->slots[source_slot].sprite_projectile == 7 && r301_em70_c807_record(source.record);
  if (!r301_em70_copies && !r602_attack_model && !r302_signal_copies && !r704_dart_copies &&
      !event_copies && !nested_copies && !r501_cannon && !r804_world && !late_death &&
      !r704_fx_emitter(e, &source) && !gh_effect_em6a_entry_emitter_is_bound(&source) &&
      !r406_attack_emitter_bound(e, &source) && !r203_hold && !shield_player_hold && !r203_evade &&
      !em03_ground && !radial && !em79_hold17 && !em64_hold_ring && !em65_player_effect &&
      (!player_attachment || (!boost && !boss_throw && !heat_activation))) {
    *f = 0x2faca8;
    return GH_EFFECT_UNSUPPORTED;
  }
 }
 if(type==8){
  const uint32_t tag=w(source.payload+0x18c);
  const int grid=gh_effect_esp08_grid_row(source.record);
  const int screen_bound=grid ? gh_effect_special_grid_bound(e,source.record,tag,w(source.payload+0x110)) :
     tag==3||ev1a_esp08_emitter_bound(e,&source)||room_sequence_flash(e,&source);
  if((!gh_effect_esp08_screen_row(source.record)||!screen_bound||source.actor||source.selector)&&
     !event_world08_emitter_bound(e,&source)){
   *f=0x2faca8;
   return GH_EFFECT_UNSUPPORTED;
  }
 }
 if(e->native->serial==UINT32_MAX){*f=0x2faa88;return GH_EFFECT_UNSUPPORTED;}
 uint8_t *p = b->esp + (size_t)i * 0x400;
 memset(p, 0, 0x400);
 construct_esp_base(p, type, vtable);
 if (type == 3 || type == 9 || type == 0x20 || type == 0x1f || type == 0x24 || type == 0x25)
   ww(p + 0x2d4, 0x3f800000);
 if (type == 0x1f)
   ww(p + 0x30c, 0x3f800000);
 if (type == 4)
   vf0(p + 0x2c0);
 if (type == 5) {
   vf0(p + 0x2f0);
   vf0(p + 0x300);
   vf0(p + 0x370);
   vf0(p + 0x380);
   vf0(p + 0x390);
 }
 if (type == 0x14)
   gh_esp14_construct_tail_002ffd88(p);
 if (type == 0x15) {
   vf0(p + 0x2c0);
   vf0(p + 0x2e0);
 }
 uint32_t id = ++e->native->serial;
 esp_metadata *m = &e->native->esps[i];
 *m = (esp_metadata){
     .r203_owner = em30 ? (burst_owner){source.model->pools, source.model->enemy_entry,
                                        source.model->enemy_entry->handle}
                   : e->native->slots[source_slot].r202_charge
                       ? (burst_owner){e->native->slots[source_slot].counter_pools,
                                       e->native->slots[source_slot].counter_entry,
                                       e->native->slots[source_slot].counter_handle}
                       : e->native->slots[source_slot].r203_owner,
     .shield_wait = e->native->slots[source_slot].shield_wait,
     .r202_charge = e->native->slots[source_slot].r202_charge,
     .r202_charge_resource = e->native->slots[source_slot].partner_resource,
     .r703_attack = e->native->slots[source_slot].r703_attack,
     .r302_attack = e->native->slots[source_slot].r302_attack,
     .r202_run = e->native->slots[source_slot].r202_run,
     .sprite_projectile = e->native->slots[source_slot].sprite_projectile,
     .r301_em70_impact = e->native->slots[source_slot].r301_em70_impact,
     /* Retain the originating bank and row family. 58:2 and 64:2 share the index. */
     .r203_evade_member = r203_evade ? e->native->slots[source_slot].r203_evade_member : 0,
     .r201_md0_short=(uint8_t)(r201_short?attack_profile>>16:0),
     .source = (em30||r201_short) ? source.model->enemy_entry->resource.source : e->native->slots[source_slot].source,
     .r801_ab_member = e->native->slots[source_slot].r801_ab_member,
     .drinking = e->native->slots[source_slot].drinking,
     .burst = e->native->slots[source_slot].burst,
     .object = (registered_object || object_root || weapon) ? e->native->slots[source_slot].object
                                                            : (object_effect_owner){0},
     .mixed803 = e->native->slots[source_slot].mixed803,
     .object_profile = (registered_object || object_root || em30 || em60_attack_emitter_bound(e, &source))
                           ? attack_profile
                           : 0,
     .enemy_ambient_member =
         (uint8_t)((!type || type == 0x1f) && enemy_light && !registered_object ? attack_profile >> 16 : 0),
     .r701_wave = e->native->slots[source_slot].r701_wave,
     .r505_electric = e->native->slots[source_slot].r505_electric,
     .r501_cannon = e->native->slots[source_slot].r501_cannon,
     .r201_om359_explosion = e->native->slots[source_slot].r201_om359_explosion,
     .r501_ship = r501_ship ? e->native->slots[source_slot].r501_ship : (r501_ship_effect_owner){0},
     .authored_event_child_tag =
         (type == 0x14 || type == 7 || type == 0x12) ? ev40_ev5c_child_birth(e, &source) : 0,
     .record = source.record,
     .actor = source.actor,
     .selector = source.selector,
     .light_part =
         (em30 || type == 5 || gh_effect_em6a_entry_emitter_is_bound(&source)) ? source.part : NULL,
     .serial = id,
     .emitter_serial = source_serial,
     .emitter_slot = source_slot,
     .associated = 1,
     .type = (uint8_t)type,
     .parent_emitter = -1,
     .previous = -1,
     .next = -1,
     /* EV2B's final cut uses OM21 at frame 103. EventEffect::Quit
   * unregisters bank 6 before the actor destructor sees these sprites. */
     .particle_event = e->native->slots[source_slot].particle_event,
     .ev2b_prop =
         (uint8_t)(!type && event_part && source.actor && !source.selector && source.actor->size >= 0x300 &&
                   source.actor->original_vtable214 == 0x44b528 &&
                   h(source.actor->bytes + 0x2fe) == 0x321 && w(source.payload + 0x18c) == 0x60006 &&
                   w(source.payload + 0x110) == 0x2505 && event_owns_row(e, 0x60006, source.record)),
     .r603_c8_member =
         (uint8_t)(r200_attack && (attack_profile & 65535u) == 0xc8 ? attack_profile >> 16 : 0),
     .r200_attack_member =
         (uint8_t)(r200_attack && (attack_profile & 65535u) != 0xc8 ? (attack_profile >> 16) : 0),
     .r100_slide_member = (uint8_t)(r100_slide ? (attack_profile >> 16) : 0),
     .em02_capture = (uint8_t)(attack && attack_profile == 0x00290058u),
     .registered_em0a_melee =
         (uint8_t)(registered_em0a_trail_owner(e->native->slots[source_slot].provider_model, source.actor,
                                               attack_profile >> 16) &&
                           registered_em0a_melee_row(e, source.record, attack_profile >> 16)
                       ? attack_profile >> 16
                       : 0),
     /* Only the live factory can authenticate the recipient. Its registry
   * entry and the emitter slot may both be gone by the final Move. */
     .arena_stun_stamp =
         (uint8_t)(type == 9 && player_attachment && source.actor == source.selector &&
                           w(source.payload + 0x18c) == 0x00040000u && w(source.payload + 0x110) == 3 &&
                           registered_arena_em0a(source.model, source.actor) &&
                           gh_effect_player_stun_row(source.record)
                       ? source.model->enemy_entry->request.entry_number
                       : 0),
     .registered_roulette_light =
         (uint8_t)(type == 5 && attack_profile == 0x00610000u &&
                   registered_enemy_resource_owner(source.model, source.actor) &&
                   light_emitter_owner(e, &source, 0) && roulette_light_est_row(e, source.record)),
     .r100_stamp20_death =
         (uint8_t)(death_ground && source.model && source.model->work &&
                   source.model->work->room == 0x100 && r100_stamp20_dead_actor(source.actor)),
     /* 58:02 can survive manager unlink and reuse of its emitter slot.
   * Capture the registered dependency while the source is still live. */
     .r802_ground_model = retain_ground_owner ? source.model : NULL,
     .r802_ground_owner =
         retain_ground_owner && source.model->enemy_entry
             ? (burst_owner){source.model->pools, source.model->enemy_entry,
                             source.model->enemy_entry->handle}
             : (burst_owner){0},
     .r802_ground_resource =
         retain_ground_owner && source.model->enemy_entry ? source.model->enemy_entry->resource
                                                         : (gh_object_view){0},
     .r802_ground =
         (uint8_t)(death_ground && source.model && source.model->motion_owner &&
                   gh_r802_take19_binding(&source.model->motion_owner->b) &&
                   e->native->slots[source_slot].arena_md2_recoil == 3 && source.actor == source.selector &&
                   source.actor == &source.model->enemy_entry->object.view &&
                   w(source.actor->bytes + 0x564) == 0x23a),
     .standing_dust = (uint8_t)(death_ground && standing_dust_source(source.model, source.actor)),
     .standing_dust_model =
         death_ground && standing_dust_source(source.model, source.actor) ? source.model : NULL,
     .standing_dust_resource = death_ground && standing_dust_source(source.model, source.actor)
                                   ? source.model->enemy_entry->resource
                                   : (gh_object_view){0},
     .r702_ground =
         (uint8_t)(death_ground && source.model && source.model->work &&
                   (source.model->work->room == 0x702 ||
                    (source.model->work->room == 0x701 && source.model->motion_owner &&
                     gh_r701_take19_owner(&source.model->motion_owner->b))) &&
                   e->native->slots[source_slot].arena_md2_recoil == 3 && source.actor == source.selector &&
                   source.model->enemy_entry && source.actor == &source.model->enemy_entry->object.view &&
                   gh_enemy_stage7_is_cem00_entry(&source.model->enemy_entry->request,
                                                  source.model->work->room)),
     .ground_dependency =
         (death_ground ||
          (!type && source.model && source.model->work && source.model->work->room == 0x202 &&
           em03_spawn_row(e, source.record, source.actor, source.selector)))
             ? ground_sprite_dependency(&source)
             : 0,
     .r700_ground_resource = death_ground && e->native->slots[source_slot].r206_jump_landing &&
                             r700_wave_ground_source(source.model,source.actor,0)
                            ? e->native->slots[source_slot].partner_resource : (gh_object_view){0},
     .r607_ground_resource = death_ground && e->native->slots[source_slot].r206_jump_landing &&
                                     r607_jump_landing_source(source.model, source.actor, 0)
                                 ? e->native->slots[source_slot].partner_resource
                                 : (gh_object_view){0},
     .knockdown = (uint8_t)(knock || death_ground),
     .player_attachment = (uint8_t)(player_attachment || player_heat_root),
     .em26_stun = (uint8_t)(player_attachment && w(source.payload+0x18c)==0x00040000u &&
                           w(source.payload+0x110)==3 &&
                           registered_typed_stun_owner(source.model,source.actor)),
     .r202_hold = e->native->slots[source_slot].r202_hold,
     .r202_hold_resource = e->native->slots[source_slot].r203_hold_resource,
     .r202_escort_death = e->native->slots[source_slot].r202_escort_death,
     .r202_death_resource = e->native->slots[source_slot].r202_escort_death
                                ? e->native->slots[source_slot].partner_resource
                                : (gh_object_view){0},
     .heat_model = (em30||r201_short) ? source.model : e->native->slots[source_slot].provider_model,
     .target120_known_null =
         (uint8_t)((bound || (!source.actor && !source.selector)) && !w(source.payload + 0x218))};
 unsigned off = (i >> 5) * 4;
 uint32_t mask = UINT32_C(0x80000000) >> (i & 31);
 ww(b->esp + 0x100000 + off, w(b->esp + 0x100000 + off) | mask);
 ww(b->esp + 0x100080 + off, w(b->esp + 0x100080 + off) & ~mask);
 ww(b->esp + 0x100100 + off, w(b->esp + 0x100100 + off) & ~mask);
 *slot = i;
 *serial = id;
 *allocated = 1;
 return GH_EFFECT_OK;
}
gh_effect_status gh_effect_create_esp_at(const gh_game_effects*e,unsigned slot,gh_effect_esp_view*out){
 if(!e||!out||slot>=1024||!e->native||e->native->owner!=e)return GH_EFFECT_ARGUMENT;const esp_metadata*m=&e->native->esps[slot];if(!m->associated||m->quiesced||!(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return GH_EFFECT_UNSUPPORTED;
 if(m->object.handle&&!object_owner_live(&m->object))return GH_EFFECT_UNSUPPORTED;
 if(m->burst.handle&&!burst_actor_live(&m->burst,&m->source,m->actor)&&
    !burst_particle_after_unlink(e,slot)&&
    !(m->initialized&&m->actor==m->selector&&(m->type==0||m->type==0x1f)&&
      street_aura_marked(&m->burst,&m->source,m->actor,w(e->native->esp+(size_t)slot*0x400+0x23a))))
  return GH_EFFECT_UNSUPPORTED;
 *out=(gh_effect_esp_view){.record=m->record,.texture=m->texture,.secondary_texture=m->secondary_texture,.actor=m->actor,.selector=m->selector,.light_part=m->light_part,.payload=e->native->esp+(size_t)slot*0x400,.payload_size=0x400,.serial=m->serial,.emitter_serial=m->emitter_serial,.emitter_slot=m->emitter_slot,.initialized=m->initialized,.type=m->type,.globals=e->native->frame_globals,.scene_actors=e->native->frame_actors,.parent_emitter=m->parent_emitter,.previous=m->previous,.next=m->next,.parent_serial=m->parent_serial,.target120_known_null=m->target120_known_null,.retired_actor=m->retired_actor,.creator_identity=e->native->identity};return GH_EFFECT_OK;
}
/* EV8A cut4 row46 is authored subtype1 with NULL +114. Original
 * 2E42B4 and 2E4ED0 return before joint reads and packet construction. */
static int ev8a_free_heat(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 return e&&e->native&&e->native->owner==e&&v&&v->type==3&&v->payload&&v->payload_size==0x400&&
  v->creator_identity==e->native->identity&&!v->actor&&!v->selector&&
  w(v->payload+0x23a)==0x40006u&&w(v->payload+0x10c)==0x2503u&&
  ev8a_member(e,0x40006u,v->record,3)&&v->record.bytes[0xbe]==0xff&&
  !w(v->record.bytes+0x2a0)&&w(v->record.bytes+0x18c)==0x10000u;
}
static int final_event_heat_esp(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 return v&&v->type==3&&v->payload&&v->payload_size==0x400&&final_event_nopart_row(v->record)&&
  gh_effect_event_without_part_is_bound(v->record,v->actor,v->selector)&&
  w(v->payload+0x10c)==0x24ffu+(w(v->payload+0x23a)>>16)&&event_owns_row(e,w(v->payload+0x23a),v->record);
}
