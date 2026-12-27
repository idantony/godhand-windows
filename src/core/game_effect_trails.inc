/* EV25 EL15's room EST3 row2 is the authored root-space ESP09 trail.
 * Keep its original registered row and creator identity after parent unlink. */
/* EV37's original cut3 part4 trails and EL5E root trails at5/6/8/9.
 * The event cut table issues these without an EFFECT sequence track.
 * Pin the mounted EFF extent, exact EST ordinal/full row and live Event
 * part borrow; all history allocation, sampling and drawing remain native. */
static int ev37_original_trail09(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !e->event_registered_41c || !e->event_data.bytes ||
      e->event_data.size != 0xf0a0u || !v || v->type != 9 || !v->payload || v->payload_size != 0x400 ||
      !v->actor || v->selector || v->creator_identity != e->native->identity || !v->record.bytes ||
      v->record.size != 0x2f0 || !gh_effect_event_part_is_bound(v->record, v->actor, NULL))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  if (!m->associated || m->quiesced || m->serial != v->serial || m->emitter_serial != v->emitter_serial ||
      m->emitter_slot != v->emitter_slot || m->parent_emitter != v->parent_emitter ||
      m->parent_serial != v->parent_serial || m->initialized != v->initialized ||
      m->record.bytes != v->record.bytes || m->record.size != v->record.size || m->actor != v->actor ||
      m->selector || m->type != 9 ||
      !(w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))))
    return 0;
  const uint32_t tag = w(v->payload + 0x23a);
  if ((tag & 65535u) != 6)
    return 0;
  static const struct {
    uint8_t group, count, row;
    uint16_t actor;
    uint64_t hash;
  } rows[] = {
      {3, 3, 1, 0x275, UINT64_C(0xEDD34866768FA9F9)},  {3, 3, 2, 0x275, UINT64_C(0x6833BD8140F987FC)},
      {5, 9, 8, 0x65e, UINT64_C(0x31732414710EBF7F)},  {6, 18, 8, 0x65e, UINT64_C(0x31732414710EBF7F)},
      {8, 12, 6, 0x65e, UINT64_C(0x2AB828C4E2F1D0E2)}, {9, 10, 6, 0x65e, UINT64_C(0x31732414710EBF7F)}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++) {
    if (tag >> 16 != rows[i].group || (w(v->actor->bytes + 0x2fc) >> 16) != rows[i].actor)
      continue;
    gh_effect_view est;
    if (gh_effect_est_at_00306030(e, 6, rows[i].group, &est) || !est.bytes ||
        est.size < 16 + rows[i].count * 0x2f0u || w(est.bytes + 4) != rows[i].count ||
        v->record.bytes != est.bytes + 16 + rows[i].row * 0x2f0u)
      continue;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned j = 0; j < 0x2f0; j++)
      hash = (hash ^ v->record.bytes[j]) * UINT64_C(1099511628211);
    return hash == rows[i].hash;
  }
  return 0;
}
static int event_el15_trail(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!e||!e->native||e->native->owner!=e||!v||v->type!=9||!v->payload||v->payload_size!=0x400||
    v->creator_identity!=e->native->identity)return 0;
 const uint32_t tag=w(v->payload+0x23a);
 const int cut14=tag==0x000f0006u&&event_ev25_cut14_row(v->record,v->actor,v->selector)==2;
 if(!cut14&&(tag!=0x00030001u||event_el15_room_row(v->record,v->actor,v->selector)!=3))return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->emitter_serial!=v->emitter_serial||
    m->emitter_slot!=v->emitter_slot||m->parent_emitter!=v->parent_emitter||m->parent_serial!=v->parent_serial||
    m->initialized!=v->initialized||m->record.bytes!=v->record.bytes||m->record.size!=v->record.size||
    m->type!=v->type||m->actor!=v->actor||m->selector!=v->selector||
    !(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 gh_effect_view est;
 if(cut14)return event_owns_row(e,tag,v->record);
 return !gh_effect_est_at_00306030(e,1,3,&est)&&est.bytes&&est.size>=16+7*0x2f0&&
    w(est.bytes+4)==7&&v->record.bytes==est.bytes+16+2*0x2f0;
}
static int event_ev25_free_trail_esp(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||v->type!=0x20||!v->payload||v->payload_size!=0x400||
    (v->actor||v->selector||!gh_effect_event_ev25_trail_bound(e,v->record))||v->creator_identity!=e->native->identity)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->emitter_serial!=v->emitter_serial||
    m->emitter_slot!=v->emitter_slot||m->parent_emitter!=v->parent_emitter||m->parent_serial!=v->parent_serial||
    m->initialized!=v->initialized||m->record.bytes!=v->record.bytes||m->record.size!=v->record.size||
    m->type!=v->type||m->actor!=v->actor||m->selector!=v->selector||
    !(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 const uint32_t tag=w(v->payload+0x23a);
 return tag==0x00100006u&&w(v->payload+0x104)==6u&&w(v->payload+0x10c)==0x24ffu+(tag>>16)&&
  event_owns_row(e,tag,v->record)&&
  gh_effect_event_ev25_trail_bound(e,v->record);
}
/* EV33 and EV34 use the same 301C20 position wave for ESP20 and ESP01.
 * Bind the active EST before choosing actor, root, or free space. */
int gh_effect_final_radial_bound(const gh_game_effects *e,uint32_t tag,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!e||selector||!row.bytes||row.size!=0x2f0||(uint16_t)tag!=6||!event_owns_row(e,tag,row))return 0;
 const uint8_t*r=row.bytes;
 const unsigned group=tag>>16;
 /* Four EV30 sprites use the original radial operation on EL20 part 1. */
 if ((group == 7 || group == 8) && e->event_data.size == 0xd010 && !r[0x133] && r[0xbe] == 1 &&
     w(r + 4) == 0xe00000u && ev30_el20_part(row, actor, group))
   return 1;
 /* EV19 cut16/18 applies original301C20 to the six-sample EL10
  * spring trails and their positive-part sprites. The complete row
  * and mounted cut membership were authenticated above. */
 if (ev19_el10_part_row(row) == group && group && (w(r + 4) & 0x200000u) &&
     (r[0x133] == 0 || r[0x133] == 0x1f) && gh_effect_event_part_is_bound(row, actor, NULL))
   return 1;
 gh_effect_view est;
 if (lookup_est(e, 6, group, &est) || !est.bytes || est.size < 16)
   return 0;
 /* EV4C cut 10 uses the same 301C20 radial position calculation with an
  * attached animated part. Membership and row identity were checked first. */
 if (group == 10 && w(est.bytes + 4) == 57 && est.size >= 16 + 57 * 0x2f0 &&
     (w(r + 4) == 0xa80000u || w(r + 4) == 0xe80000u) && !r[0x128] && !r[0x133] &&
     (w(r + 0x2a0) == 0x064a0000u || w(r + 0x2a0) == 0x06460000u || w(r + 0x2a0) == 0x06410000u))
   return gh_effect_event_part_is_bound(row, actor, NULL);
 if (w(r + 4) != 0xa00000u || w(r + 0x134) || w(r + 0x18c))
   return 0;
 /* EV32 uses 301C20 for four free ESP1A and seven dual-edge ESP20 rows. */
 if((r[0x133]==0x1a||r[0x133]==0x20)&&!r[0x128]&&
    ev32_member(e,tag,row,r[0x133]))
  return actor?ev32_part(row,actor,NULL):!w(r+0x2a0)&&(int8_t)r[0xbe]==-1;

 unsigned count=w(est.bytes+4);
 const uint8_t *base=est.bytes+16;
 if(count>(est.size-16)/0x2f0)return 0;
 if(group==15&&count==23&&w(r)==0x1efe8010u&&w(r+0x130)==0x01000001u&&
    w(r+0xc0)==0x10000u&&w(r+0x2a0)==0x026a0000u&&gh_effect_event_part_is_bound(row,actor,NULL))
  return (r==base&&w(r+0xbc)==10&&w(r+0x128)==0xff000100u)||
         (r==base+9*0x2f0&&w(r+0xbc)==30&&w(r+0x128)==0xff000000u);
 /* Final E/F retain the same parentless dual-edge wave in alpha7.
  * Their zero trail control selects the original16 history samples. */
 if(!actor&&w(r)==0x1e3e0010u&&w(r+0x130)==0x20000001u&&w(r+0x128)==0xff000700u&&
    !w(r+0x2a0)&&count>=5&&r==base+4*0x2f0){
  if(group==14&&count==47&&est.size==16+47*0x2f0)return w(r+0xbc)==0xff0301u&&w(r+0xc0)==0x3cu;
  if(group==15&&count==5&&est.size==16+5*0x2f0)return w(r+0xbc)==0xff0300u&&w(r+0xc0)==0xa0000u;
 }
 if(w(r)!=0x1e3e0010u||w(r+0x130)!=0x20000001u||w(r+0x128)!=0xff000300u)return 0;
 if(group==7&&count==10)return r==base+8*0x2f0&&!actor&&w(r+0xbc)==0xff0201u&&!w(r+0xc0)&&!w(r+0x2a0);
 if(w(r+0x2a0)!=0x06250000u)return 0;
 if(group==5&&count==20)return r==base+9*0x2f0&&w(r+0xbc)==0x201u&&w(r+0xc0)==60&&
    gh_effect_event_part_is_bound(row,actor,NULL);
 return (((group==8||group==9)&&count==10&&r==base+7*0x2f0)||
    (group==10&&count==8&&r==base+5*0x2f0))&&w(r+0xbc)==0xfffe0201u&&!w(r+0xc0)&&
    gh_effect_event_actor_root_is_bound(row,actor,NULL);
}

/* The last EV34 cut binds an EL59 dual-edge trail with a 1 by 2 atlas. */
static int final_event_last_trail(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!e||!v||v->type!=0x20||!v->payload||v->payload_size!=0x400||
    w(v->payload+0x23a)!=0x220006u||!final_event_part_row(v->record)||
    !gh_effect_event_part_is_bound(v->record,v->actor,v->selector)||
    !event_owns_row(e,0x220006u,v->record))return 0;
 gh_effect_view est;
 if(lookup_est(e,6,34,&est)||!est.bytes||est.size!=16+2*0x2f0||w(est.bytes+4)!=2||
    v->record.bytes!=est.bytes+16+0x2f0)return 0;
 const uint8_t *r=v->record.bytes;
 return w(r)==0x1e0e0010u&&w(r+4)==0x00800000u&&w(r+0xbc)==0xff000001u&&
    w(r+0xc0)==0x10000u&&w(r+0x128)==0xff000100u&&w(r+0x130)==0x20000001u&&
    !w(r+0x134)&&w(r+0x18c)==2&&w(r+0x2a0)==0x06590000u;
}

static int ev6f_original_free_trail(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !v || v->type != 0x20 || v->actor || v->selector || !v->payload || v->payload_size != 0x400 ||
      !v->record.bytes || v->record.size != 0x2f0 || (w(v->payload + 0x23a) & 0xffffu) != 6u ||
      !event_owns_row(e, w(v->payload + 0x23a), v->record))
    return 0;
  static const uint32_t hashes[] = {0x440f12f1u, 0xf98e99deu, 0x99fb2468u, 0x4227b369u,
                                    0x4fd0bc5du, 0xe09d6f4fu, 0x0c442084u, 0x7a193331u};
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < v->record.size; i++)
    hash = (hash ^ v->record.bytes[i]) * 16777619u;
  for (unsigned i = 0; i < sizeof(hashes) / sizeof(*hashes); i++)
    if (hash == hashes[i])
      return 1;
  return 0;
}
/* Original BC12..15: captured part12/15 mode3 strips, 55/35 samples. */
static int r602_reverse_strip(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!v || v->type != 0x20 || !v->payload || v->payload_size != 0x400 || !v->record.bytes ||
      v->record.size != 0x2f0)
    return 0;
  const uint32_t tag = w(v->payload + 0x23a), index = tag >> 16;
  return (tag & 65535u) == 0xbcu && ((index >= 0x12 && index <= 0x15)||index==0x1b) && !w(v->payload + 0x10c) &&
         (v->record.bytes[0xbe] == 12 || v->record.bytes[0xbe] == 15) &&
         w(v->record.bytes + 0x18c) == (index==0x1b?0x1903u:index <= 0x13 ? 0x3703u : 0x2303u) && !w(v->record.bytes + 0x16c) &&
         w(v->record.bytes + 0x170) == 4u && em60_attack_esp_bound(e, v);
}
int gh_effect_esp_trail_is_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(r602_reverse_strip(e,v))return 1;
  /* EV19's eight original EL10 spring rows: 15 samples on part29
  * in cuts2/3, and six samples on parts4/8/14 in cuts16/18. */
  if (e && v && v->type == 0x1f && v->payload && v->payload_size == 0x400 && v->actor && !v->selector &&
      (w(v->payload + 0x23a) & 65535u) == 6u && ev19_el10_part_row(v->record) &&
      ev19_el10_part_row(v->record) == (w(v->payload + 0x23a) >> 16) &&
      w(v->payload + 0x10c) == 0x24ffu + (w(v->payload + 0x23a) >> 16) &&
      event_owns_row(e, w(v->payload + 0x23a), v->record) &&
      gh_effect_event_part_is_bound(v->record, v->actor, NULL))
    return 1;
  if (e && v && v->type == 9 && v->payload && v->payload_size == 0x400 &&
      w(v->payload + 0x23a) == 0x1500a8u && gh_effect_registered_object_esp_is_bound(e, v))
    return 1;
  /* EV4C EL25 uses the original15/20-sample spring history. The
  * existing2F5788 initializer and native trail update own all motion. */
  if (e && v && v->type == 0x1f && v->payload && v->payload_size == 0x400 && v->record.bytes &&
      v->record.size == 0x2f0 && v->actor && !v->selector && (w(v->payload + 0x23a) & 65535u) == 6u &&
      event_owns_row(e, w(v->payload + 0x23a), v->record) &&
      gh_effect_event_part_is_bound(v->record, v->actor, NULL)) {
    if (w(v->payload+0x23a)==0xd0006u && w(v->payload+0x10c)==0x250cu &&
        w(v->record.bytes+0x2a0)==0x06200000u && w(v->record.bytes+4)==0xa00000u)
      return 1;
    static const uint32_t hashes[] = {0x48472c82u, 0x7f0abfefu, 0xbd6bcecbu,
                                      0xf2fe17c6u, 0x6a161c60u, 0x8455c1edu};
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < v->record.size; i++)
      hash = (hash ^ v->record.bytes[i]) * 16777619u;
    for (unsigned i = 0; i < sizeof(hashes) / sizeof(*hashes); i++)
      if (hash == hashes[i])
        return 1;
  }

  if (e && e->event_data.size == 0xb8e0 && v && v->type == 9 && v->payload && v->payload_size == 0x400 &&
      !v->actor && !v->selector && w(v->payload + 0x104) == 6 && w(v->payload + 0x10c) == UINT32_MAX) {
    const uint32_t tag = w(v->payload + 0x23a);
    gh_effect_view est;
    if ((tag & 65535u) == 6u && !gh_effect_est_at_00306030(e, 6, tag >> 16, &est) &&
        ev28_world_est(tag >> 16, est) && v->record.bytes == est.bytes + est.size - 0x2f0 &&
        event_owns_row(e, tag, v->record))
      return 1;
  }
  /* Real2EFFF0 world child of EV6C's EM74 ESP10. No actor is
  * forged or retained on this detached native trail. */
  if (e && v && v->type == 9 && v->payload && v->payload_size == 0x400 && !v->actor && !v->selector &&
      w(v->payload + 0x23a) == 0xc0006u && w(v->payload + 0x10c) == UINT32_MAX &&
      w(v->payload + 0x104) == 6u && event_owns_row(e, 0xc0006u, v->record)) {
    gh_effect_view est;
    if (!gh_effect_est_at_00306030(e, 6, 12, &est) && ev6c_last_est(est) &&
        v->record.bytes == est.bytes + 16 + 3 * 0x2f0)
      return 1;
  }
 if(ev37_original_trail09(e,v))return 1;
 if(ev6f_original_free_trail(e,v))return 1;
 if(final_event_last_trail(e,v)||ev32_special_esp(e,v,0x20))return 1;
 if(v&&v->type==0x20&&v->payload&&
    (w(v->payload+0x23a)==0x001800bdu||w(v->payload+0x23a)==0x000a00bdu||w(v->payload+0x23a)==0x000b00bdu)&&r704_fx_esp(e,v))return 1;
 if(v&&v->type==0x20&&v->payload&&v->payload_size==0x400&&w(v->payload+0x104)==6&&
    w(v->payload+0x10c)==0x24ffu+(w(v->payload+0x23a)>>16)&&
    gh_effect_final_radial_bound(e,w(v->payload+0x23a),v->record,v->actor,v->selector))return 1;
 if(e&&v&&v->type==9&&v->payload&&v->payload_size==0x400&&ev34_nested_part_row(v->record)&&gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&event_owns_row(e,w(v->payload+0x23a),v->record))return 1;
 if(e&&v&&v->type==9&&v->payload&&v->payload_size==0x400&&(w(v->payload+0x23a)&0xffffu)==6u&&final_event_part_row(v->record)&&gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&event_owns_row(e,w(v->payload+0x23a),v->record))return 1;
 if(e&&v&&v->type==9&&v->payload&&v->payload_size==0x400&&
    w(v->payload+0x23a)==0xa0006u&&w(v->payload+0x10c)==0x2509u&&
    ev21_el10_part_row(v->record)&&gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&
    event_owns_row(e,0xa0006u,v->record))return 1;
 if(e&&v&&v->type==0x20&&v->payload&&v->payload_size==0x400&&w(v->payload+0x23a)==0x10001u&&
  r602_room1_shape(v->record,v->actor,v->selector)==1){
  gh_effect_view group;
  if(!lookup_est(e,1,1,&group)&&group.bytes&&group.size>=16+7*0x2f0&&w(group.bytes+4)==7&&
   v->record.bytes==group.bytes+16)return 1;
 }
 if(e&&v&&v->type==0x20&&v->payload&&v->payload_size==0x400&&w(v->payload+0x23a)==0x10001u&&
  !v->actor&&!v->selector&&gh_effect_r806_row_is_bound(e,v->record,4))return 1;
 /* BD1A uses the same original ESP09 history with30 samples. */
 if (v && v->type == 9 && r704_fx_esp(e, v))
   return 1;
 if (v && v->type == 0x20 && v->payload &&
     (w(v->payload + 0x23a) == 0x002600bdu || w(v->payload + 0x23a) == 0x002700bdu) && r704_fx_esp(e, v))
   return 1;
 if(v&&v->type==9&&r406_attack_esp_bound(e,v))return 1;
 if(event_ev25_free_trail_esp(e,v))return 1;
 if(v&&v->type==9&&v->payload&&v->payload_size==0x400&&!v->actor&&!v->selector&&
    ev6c_trail(e,w(v->payload+0x23a),v->record,9))return 1;
 if(event_el15_trail(e,v))return 1;
 if(v&&v->type==0x24)return gh_effect_attack_esp_is_bound(e,v)||
    (v->payload&&v->payload_size==0x400&&street_melee_rows(w(v->payload+0x23a)>>16)&&
     gh_effect_devil_esp_is_bound(e,v));
 if(!v)return 0;
 if(v->type==0x1f&&v->payload&&v->payload_size==0x400){
  const uint32_t tag=w(v->payload+0x23a);
  if(event_ev03_el46_trail_row(e,tag,v->record)&&
     gh_effect_event_part_is_bound(v->record,v->actor,v->selector))return 1;
  if(event_short_chain(e,v))return 1;
  if((uint16_t)tag==6&&e&&e->event_registered_41c&&(el10_short_trail(v->record)||ev21_el10_part_row(v->record)||final_event_part_row(v->record))&&
     gh_effect_event_part_is_bound(v->record,v->actor,v->selector)){
   return event_owns_row(e,tag,v->record);
  }
  if((tag==0x00050006u||tag==0x00060006u||tag==0x00070006u||tag==0x00090006u||tag==0x000d0006u)&&
     e&&e->event_registered_41c&&
     gh_effect_event_part_is_bound(v->record,v->actor,v->selector)){
   gh_effect_view est;
   /* EV07 authentic trail row offsets in the registered event EST. */
   const unsigned index=tag>>16;
   const unsigned count=index==6?2:index==7?3:index==9?4:index==13?7:0;
   if(count&&!gh_effect_est_at_00306030(e,6,index,&est)&&est.bytes&&
      est.size>=16+count*0x2f0&&w(est.bytes+4)==count){
    if(index==6)return v->record.bytes==est.bytes+16;
    if(index==13)return v->record.bytes==est.bytes+16+2*0x2f0;
    return v->record.bytes==est.bytes+16+0x2f0||
        (index==7&&v->record.bytes==est.bytes+16+2*0x2f0);
   }
   /* EV06 cut4's EL10 attached ESP31 is EST05 row 2 of 18. */
   if(tag==0x00050006u&&!gh_effect_est_at_00306030(e,6,5,&est)&&
      est.size>=16+18*0x2f0&&w(est.bytes+4)==18u)
    return v->record.bytes==est.bytes+16+2*0x2f0;
   if(!gh_effect_est_at_00306030(e,6,tag>>16,&est)&&est.size>=16+8*0x2f0&&w(est.bytes+4)==8){
    if(tag==0x00050006u)
     return v->record.bytes==est.bytes+16+4*0x2f0||v->record.bytes==est.bytes+16+7*0x2f0;
    return v->record.bytes==est.bytes+16+2*0x2f0;
   }
  }
 }
 if(v->type==0x1f&&v->payload&&v->payload_size==0x400&&w(v->payload+0x23a)==0x40006u&&
    ev8a_part(v->record,v->actor,v->selector)&&ev8a_member(e,0x40006u,v->record,0x1f))return 1;
 if(v->type==0x1f)return gh_effect_enemy_light_esp_is_bound(e,v)||gh_effect_devil_esp_is_bound(e,v)||
    (gh_effect_player_attachment_esp_is_bound(e,v)&&w(v->payload+0x23a)==0x00210000u&&
     (player_heat_active_row(v->record.bytes,8)||player_heat_active_row(v->record.bytes,9)));
 /* R801 SSD0 row 5 uses a free two-edge trail with no atlas. */
 if(v->type==0x20&&v->payload&&v->payload_size==0x400&&w(v->payload+0x23a)==3&&
    !v->actor&&!v->selector&&v->record.bytes&&v->record.size==0x2f0&&
    v->record.bytes[0x133]==0x20&&e&&e->native&&e->native->owner==e)
  return gh_effect_ambient_position_bound(e->native->owner,3,v->record);
 if(v->type==0x20&&gh_effect_em00_attack_esp_is_bound(e,v))return 1;
 gh_effect_view est;
 if(v->type==9){
   /* EV03 EST18 rows1/2: EL41 part9, history7/stride2. The same
   * 2EBF98/2EC218/2EDF70 path owns allocation, sampling and packets. */
   if (v->payload && v->payload_size == 0x400 &&
       event_ev03_actor_part_member(e, w(v->payload + 0x23a), v->record, 9) &&
       gh_effect_event_part_is_bound(v->record, v->actor, v->selector))
     return 1;
   /* EV26 cut 9 ends on a free trail after six EL15 emitters. */
   if (e && e->event_registered_41c && !v->actor && !v->selector && v->payload &&
       v->payload_size == 0x400 && w(v->payload + 0x23a) == 0x90006 && v->record.bytes &&
       v->record.size == 0x2f0 && !gh_effect_est_at_00306030(e, 6, 9, &est) && est.bytes &&
       est.size == 16 + 7 * 0x2f0 && w(est.bytes + 4) == 7 &&
       v->record.bytes == est.bytes + 16 + 6 * 0x2f0) {
     const uint8_t *r = v->record.bytes;
     return w(r) == 0x1e3e0010u && w(r + 4) == 0x800000 && w(r + 0xbc) == 0xff0101 &&
            w(r + 0xc0) == 0xffff0000u && w(r + 0x128) == 0xff000100u && w(r + 0x130) == 0x09000001u &&
            !w(r + 0x134) && !w(r + 0x2a0);
   }
  /* The last two rows of the R401 room EST have no actor. Their
   * history lives with the current ambient effect bank. */
  if(e&&e->native&&e->native->owner==e&&v->payload&&v->payload_size==0x400&&
     w(v->payload+0x23a)==3&&!v->actor&&!v->selector&&
     v->record.bytes&&v->record.size==0x2f0){
   gh_effect_create_call lookup={.owner=e->native->owner,.request={.index=0}};
   if(!ambient_est(&lookup)&&lookup.count==24&&lookup.est.bytes){
    const uint8_t *r=v->record.bytes;
    for(unsigned i=22;i<=23;i++)if(r==lookup.est.bytes+16+i*0x2f0)
     return w(r)==0x1e3e8010u&&w(r+4)==0x801000u&&w(r+0xbc)==(i==22?0xffff1901u:0xffff0803u)&&
         w(r+0xc0)==0xffff0000u&&w(r+0x128)==0xff000100u&&w(r+0x130)==0x09000001u&&
         w(r+0x18c)==(i==22?0x701u:0x401u);
   }
  }
  if(v->payload&&v->payload_size==0x400&&e&&e->event_registered_41c&&
     gh_effect_event_part_is_bound(v->record,v->actor,v->selector)){
   const uint32_t tag=w(v->payload+0x23a);
   const unsigned index=tag>>16;
   /* EV06's EST02 and EST03 have identical EL10 ESP09 row positions. */
   if((tag&0xffffu)==6&&(index==2||index==3)&&
      !gh_effect_est_at_00306030(e,6,index,&est)&&est.bytes&&
      est.size>=16+15*0x2f0&&w(est.bytes+4)==15u)
    return v->record.bytes==est.bytes+16+8*0x2f0||v->record.bytes==est.bytes+16+14*0x2f0;
   if(tag==0x00050006u&&!gh_effect_est_at_00306030(e,6,5,&est)&&est.bytes&&
      est.size>=16+18*0x2f0&&w(est.bytes+4)==18u)
    return v->record.bytes==est.bytes+16+11*0x2f0||v->record.bytes==est.bytes+16+17*0x2f0;
   if(tag==0x00080006u&&!gh_effect_est_at_00306030(e,6,8,&est)&&est.bytes&&
      est.size>=16+10*0x2f0&&w(est.bytes+4)==10u){
    for(unsigned i=4;i<=7;++i)
     if(v->record.bytes==est.bytes+16+i*0x2f0)return 1;
   }
   if((tag&0xffffu)==6&&index>=14&&index<=16&&
      !gh_effect_est_at_00306030(e,6,index,&est)&&est.bytes&&
      est.size>=16+(index==15?7:5)*0x2f0&&w(est.bytes+4)==(index==15?7u:5u)){
    if(index==15)return v->record.bytes==est.bytes+16+4*0x2f0;
    return v->record.bytes==est.bytes+16+2*0x2f0||v->record.bytes==est.bytes+16+3*0x2f0;
   }
  }
  if(om3bb_particle_bound(e,v)||gh_effect_attack_esp_is_bound(e,v)||gh_effect_knockdown_esp_is_bound(e,v)||
     gh_effect_player_attachment_esp_is_bound(e,v)||gh_effect_devil_esp_is_bound(e,v))return 1;
  if(v->payload&&v->payload_size==0x400&&w(v->payload+0x23a)==0x00400000u&&
     !v->actor&&!v->selector&&!gh_effect_est_at_00306030(e,0,0x40,&est)&&
     est.size>=16+6*0x2f0&&w(est.bytes+4)==6&&v->record.bytes==est.bytes+16+5*0x2f0&&
     v->record.size==0x2f0&&w(v->record.bytes)==0x1e3ea010u&&
     w(v->record.bytes+4)==0x00800000u&&w(v->record.bytes+0x18c)==0x00000801u) return 1;
  return v->payload&&v->payload_size==0x400&&w(v->payload+0x23a)==0x00050006u&&
     gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&
     !gh_effect_est_at_00306030(e,6,5,&est)&&est.bytes&&est.size>=16+7*0x2f0&&
     (v->record.bytes==est.bytes+16+5*0x2f0||v->record.bytes==est.bytes+16+6*0x2f0);
 }
 return v->type==0x20&&v->payload&&v->payload_size==0x400&&w(v->payload+0x23a)==0x000d0006u&&
    gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&
    !gh_effect_est_at_00306030(e,6,13,&est)&&est.bytes&&est.size>=16+2*0x2f0&&
    v->record.bytes==est.bytes+16+0x2f0;
}
gh_effect_status gh_effect_create_bind_trail_pools(gh_game_effects *e,gh_room_pools *pools)
{
 if(!e||!e->ready||!pools)return GH_EFFECT_ARGUMENT;
 /* Before the first live emitter there is no companion to bind. */
 if(!e->native)return GH_EFFECT_OK;
 if(e->native->owner!=e)return GH_EFFECT_ARGUMENT;
 if(e->native->trail_pools&&e->native->trail_pools!=pools)return GH_EFFECT_ARGUMENT;
 e->native->trail_pools=pools;
 return GH_EFFECT_OK;
}
static gh_effect_status initialize_trail(gh_game_effects *e,unsigned slot,
 const gh_effect_esp_view *view,uint32_t work594,const float position[4],
 const float *other_edge,unsigned count,uint32_t *frontier)
{
 *frontier=0x2ebd10;
 gh_room_pools *pools=e->native->trail_pools;
 if(!pools)return GH_EFFECT_UNSUPPORTED;
 esp_metadata *m=e->native->esps+slot;
 if(m->trail_pools)return GH_EFFECT_ARGUMENT;
 for(unsigned j=0;j<3;j++)
  if(!isfinite(position[j])||(other_edge&&!isfinite(other_edge[j])))return GH_EFFECT_ARGUMENT;
 m->trail_pools=pools;
 const unsigned allocations=other_edge?4:3;
 for(unsigned i=0;i<allocations;i++){
  const size_t bytes=i<2?count*(view->type==0x24?0x60u:0x40u)+0xf0u:count*0x10u;
  if(gh_room_arena_allocate_002a9538(pools,0x754240,work594,(uint32_t)bytes,16,m->trail+i)||
     !m->trail[i].pointer){
   (void)release_trail(m);
   return GH_EFFECT_UNSUPPORTED;
  }
 }
 uint8_t *p=view->payload;
 const float u=(w(p+0x11c)&0x10000000u)?-1.0f:1.0f;
 const float uv_direction=(w(p+0x11c)&0x08000000u)?1.0f:-1.0f;
 const float direction=view->type==0x1f?-uv_direction:uv_direction;
 for(unsigned i=0;i<count;i++){
  uint8_t *history=m->trail[2].pointer;
  memcpy(history+16*i,position,12);
  ww(history+16*i+12,0x3f800000);
  if(other_edge){
   uint8_t *history2=m->trail[3].pointer;
   memcpy(history2+16*i,other_edge,12);
   ww(history2+16*i+12,0x3f800000);
  }
  const volatile float v=(direction*(float)i)/(float)(count-1);
  for(unsigned parity=0;parity<2;parity++){
   uint8_t *packet=m->trail[parity].pointer;
   ww(packet+0x60,0x80808080);ww(packet+0x64,0x3f800000);
   ww(packet+0x68,1);ww(packet+0x6c,0);
   uint8_t *entry=packet+0xa0+i*(view->type==0x24?0x60u:0x40u);
   ww(entry,0);memcpy(entry+4,(const void *)&v,4);ww(entry+8,2);ww(entry+12,0);
   const unsigned second=view->type==0x24?0x30:0x20;
   memcpy(entry+second,&u,4);memcpy(entry+second+4,(const void *)&v,4);
   ww(entry+second+8,2);ww(entry+second+12,0);
  }
 }
 p[0x249]=(uint8_t)count;
 ww(p+0x2e4,(uint32_t)view->record.bytes[0x18c]+1);
 m->initialized=1;
 *frontier=0;
 return GH_EFFECT_OK;
}

static float devil_trail_add(float a,float b){volatile float v=a+b;return v;}
static float devil_trail_mul(float a,float b){volatile float v=a*b;return v;}

static float devil_trail_roll(uint32_t *seed)
{
 *seed=*seed*0x19660du+0x3c6ef35fu;
 uint32_t bits=(*seed&0x7fffffu)|0x3f800000u;
 float value;
 memcpy(&value,&bits,4);
 return devil_trail_add(devil_trail_add(devil_trail_add(value,value),-2),-1);
}

/* EV34 cut 23 uses EL25 spring trails in rows 1 to 4 of EST 10. */
static int final_event_spring_trail(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!e||!v||v->type!=0x1f||!v->payload||v->payload_size!=0x400||
    w(v->payload+0x23a)!=0x170006u||!final_event_part_row(v->record)||
    !gh_effect_event_part_is_bound(v->record,v->actor,v->selector)||
    !event_owns_row(e,0x170006u,v->record))return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(e,6,23,&est)||!est.bytes||
    est.size<16+21*0x2f0||w(est.bytes+4)!=21)return 0;
 const uint8_t *r=v->record.bytes;
 static const uint32_t histories[]={0x01050f00u,0x01051400u,0x01050f00u,0x01011400u};
 static const uint32_t frequencies[]={10,14,8,12};
 for(unsigned i=0;i<4;i++)if(r==est.bytes+16+(i+1)*0x2f0)
  return w(r+4)==0x00c82000u&&w(r+0x2a0)==0x06250000u&&
      w(r+0x18c)==histories[i]&&w(r+0x190)==frequencies[i]&&w(r+0x194)==0x01000000u;
 return 0;
}

/* The two six-sample trails differ in frequency and point count at
 * +32C. Both use the authored spring and damping at 2F588C..2F58A4. */
static int event_six_sample_trail(const gh_effect_esp_view *v)
{
  const uint8_t *r = v->record.bytes;
  const uint32_t tag = w(v->payload + 0x23a);
  if (tag == 0xa0006u)
    return ev21_el10_part_row(v->record) && w(r + 0x18c) == 0x01020600u && w(r + 0x190) == 0x7f02u &&
           !w(r + 0x194);
  if ((tag==0x100006u||tag==0x120006u) &&
      ev19_el10_part_row(v->record)==(tag>>16))
    return w(r+0x18c)==0x01020600u&&w(r+0x190)==0x7f02u&&!w(r+0x194);
  return tag == 0xd0006u && w(r + 0x2a0) == 0x6200000u && w(r + 4) == 0xa00000u && w(r + 0x18c) == 0x600u &&
         !w(r + 0x190) && !w(r + 0x194);
}

gh_effect_status gh_effect_create_esp_devil_trail_init_002f5788(gh_game_effects *e,
 unsigned slot,uint32_t serial,uint32_t work594,gh_static_transform_policy policy,uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2f5788;
 gh_effect_esp_view v;
 if(gh_effect_create_esp_at(e,slot,&v)||v.serial!=serial||v.initialized||v.type!=0x1f||
    !gh_effect_esp_trail_is_bound(e,&v)||v.parent_emitter<0)return GH_EFFECT_ARGUMENT;
 const uint8_t *r=v.record.bytes;
 uint8_t *p=v.payload;
 /* The EM20, PL00 and EV06 EL10 rows share the original spring and Y acceleration. */
 const int ev07=w(p+0x23a)==0x000d0006u&&w(r)==0x1ebfa010u;
 /* 2F57B0 uses 16 when the original authored history byte is zero. */
 const unsigned count=r[0x18d]?r[0x18d]:16u;
 const int short_chain=event_short_chain(e,&v);
 const int final_spring=final_event_spring_trail(e,&v);
 const int six_sample=event_six_sample_trail(&v);
 const int ev03=event_ev03_el46_trail_row(e,w(p+0x23a),v.record);

 const int ev22=w(p+0x23a)==0x70006u&&el10_short_trail(v.record)&&w(v.record.bytes+0x18c)==0x01020000u&&w(v.record.bytes+0x194)==0x01000000u;
 if((!short_chain&&!six_sample&&!ev03&&((ev07?(r[0x18d]||r[0x18e]||r[0x197]!=1):
     (ev22?(count!=16||r[0x18e]!=2||r[0x197]!=1):((count!=15&&count!=20&&count!=25)||(!final_spring&&r[0x18e]!=5)||(!final_spring&&r[0x197]))))||
    w(r+0x13c)||w(r+0x140)!=0x3f800000||w(r+0x144)!=0x3e4ccccd||
    w(r+0x148)||w(r+0x14c)!=0x3c23d70a||w(r+0x150)))||
    (!six_sample&&r[0x191])||r[0x192]||r[0x193]||r[0x194]||w(p+0x2e0)||w(p+0x2dc))
  return GH_EFFECT_UNSUPPORTED;
 if(six_sample&&(w(r+0x13c)||w(r+0x140)!=0x3dcccccdu||w(r+0x144)!=0x3e99999au||w(r+0x148)||w(r+0x14c)!=0x3c23d70au||w(r+0x150)))return GH_EFFECT_UNSUPPORTED;
 float position[4],zero[4]={0,0,0,1};
 gh_effect_status status=gh_effect_node_world_position_native(e,0,slot,serial,position,policy,frontier);
 if(status)return status;
 status=initialize_trail(e,slot,&v,work594,position,zero,count,frontier);
 if(status)return status;
 uint32_t seed=w(p+0x220);
 const float phase=devil_trail_mul(devil_trail_roll(&seed),3.1415927f);
 (void)devil_trail_roll(&seed);
 (void)devil_trail_roll(&seed);
 memcpy(p+0x330,&phase,4);
 ww(p+0x220,seed);
 ww(p+0x2e0,p[0x245]==1&&p[0x246]==1?0:1);
 ww(p+0x2e4,1);
 memcpy(p+0x300,r+0x148,12);
 memcpy(p+0x310,r+0x13c,8);
 float damping_loss;memcpy(&damping_loss,r+0x144,4);
 const float damping=devil_trail_add(1,-damping_loss);
 memcpy(p+0x318,&damping,4);
 const float frequencies[]={devil_trail_mul((float)(int8_t)r[0x18f],0.03f),
     devil_trail_mul((float)(int8_t)r[0x190],0.01f)};
 memcpy(p+0x31c,frequencies,sizeof(frequencies));
 p[0x32c]=(uint8_t)(r[0x18e]+2);
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_devil_trail_move_002f5bf8(gh_game_effects *e,
 unsigned slot,uint32_t serial,const gh_boot_work *work,gh_static_transform_policy policy,uint32_t *frontier)
{
 if(!frontier||!work)return GH_EFFECT_ARGUMENT;
 *frontier=0x2f5bf8;
 gh_effect_esp_view v;
 if(gh_effect_create_esp_at(e,slot,&v)||v.serial!=serial||!v.initialized||v.type!=0x1f||
    !gh_effect_esp_trail_is_bound(e,&v))return GH_EFFECT_ARGUMENT;
 esp_metadata *m=e->native->esps+slot;
 uint8_t *p=v.payload;
 const unsigned count=p[0x249];
 const size_t bytes=count*sizeof(float[4]);
 const int ev07=w(p+0x23a)==0x000d0006u&&w(v.record.bytes)==0x1ebfa010u;
 const int short_chain=event_short_chain(e,&v);
 const int six_sample=event_six_sample_trail(&v);
 const int ev03=event_ev03_el46_trail_row(e,w(p+0x23a),v.record);

 const int ev22=w(p+0x23a)==0x70006u&&el10_short_trail(v.record)&&w(v.record.bytes+0x18c)==0x01020000u&&w(v.record.bytes+0x194)==0x01000000u;
 if(!m->trail_pools||!m->trail[2].pointer||!m->trail[3].pointer||
    (ev03?count!=2:six_sample?count!=6:short_chain?count!=4:ev07?(count!=16||v.record.bytes[0x18d]):
     ((ev22?count!=16:(count!=15&&count!=20&&count!=25))||count!=(ev22?16u:v.record.bytes[0x18d])))||
    m->trail[2].bytes!=bytes||m->trail[3].bytes!=bytes||
    w(p+0x2dc)||((short_chain||ev03)?(w(p+0x310)!=w(v.record.bytes+0x13c)||
      w(p+0x314)!=w(v.record.bytes+0x140)||w(p+0x304)!=w(v.record.bytes+0x14c)):w(p+0x310))||
    w(p+0x324)||w(p+0x328))
  return GH_EFFECT_UNSUPPORTED;
 float position[4],phase,increment;
 gh_effect_status status=gh_effect_node_world_position_native(e,0,slot,serial,position,policy,frontier);
 if(status)return status;
 memcpy(&phase,p+0x330,4);memcpy(&increment,p+0x320,4);
 if(gh_id_angle_reference_001f7d48(devil_trail_add(phase,increment),&phase)){
  *frontier=0x1f7d48;
  return GH_EFFECT_UNSUPPORTED;
 }
 float point[25][4],velocity[25][4];
 memcpy(point,m->trail[2].pointer,bytes);
 memcpy(velocity,m->trail[3].pointer,bytes);
 float spring,limit;
 memcpy(&spring,p+0x314,4);memcpy(&limit,p+0x310,4);
 if(!short_chain&&!six_sample&&!ev03&&spring!=1.0f)return GH_EFFECT_UNSUPPORTED;
 for(unsigned i=count-1;i>0;--i)for(unsigned axis=0;axis<3;axis++)
  velocity[i][axis]=devil_trail_add(velocity[i][axis],
      devil_trail_mul(spring,devil_trail_add(point[i-1][axis],-point[i][axis])));
 for(unsigned i=0;i<count-1;++i){
  float delta[3];for(unsigned j=0;j<3;j++)delta[j]=devil_trail_add(point[i+1][j],-point[i][j]);
  if(limit>0){
   float squared=0;
   for(unsigned j=0;j<3;j++)squared=devil_trail_add(squared,devil_trail_mul(delta[j],delta[j]));
   const float length=sqrtf(squared);
   if(!isfinite(length))return GH_EFFECT_UNSUPPORTED;
   if(length>limit){
    /* 2F5ED4 clamps the child before computing the forward spring.
     * The corrective impulse uses the recomputed, rounded displacement. */
    const float scale=limit/length;
    for(unsigned j=0;j<3;j++){
     point[i+1][j]=devil_trail_add(point[i][j],devil_trail_mul(delta[j],scale));
     delta[j]=devil_trail_add(point[i+1][j],-point[i][j]);
     velocity[i][j]=devil_trail_add(velocity[i][j],-devil_trail_mul(devil_trail_mul(delta[j],spring),.1f));
    }
   }
  }
  for(unsigned j=0;j<3;j++)velocity[i][j]=devil_trail_add(velocity[i][j],devil_trail_mul(delta[j],spring));
 }
 float rate=1;
 if((w(p+0x11c)&0x100u)||(w((const uint8_t *)work+0x5e4)&0x20000u)){
  const gh_effects_frame_globals *globals=v.globals;
  if(!globals||!globals->initialized)return GH_EFFECT_ARGUMENT;
  memcpy(&rate,&globals->factor_741dc0,4);
  rate=devil_trail_mul(rate,work->canonical_rate574);
 }
 float damping;memcpy(&damping,p+0x318,4);
 if(!isfinite(damping))return GH_EFFECT_UNSUPPORTED;
 /* Original2F5D48 loads the authored acceleration vector at300.
  * EV03's two rows use distinct negative Y accelerations copied by Init. */
 float ev03_acceleration = 0;
 if (ev03)
   memcpy(&ev03_acceleration, p + 0x304, 4);
 const float gravity = devil_trail_mul(ev03 ? ev03_acceleration : short_chain ? -.01f : .01f, rate);
 for(unsigned i=1;i<count;++i)for(unsigned axis=0;axis<3;axis++){
  if(axis==1)velocity[i][axis]=devil_trail_add(velocity[i][axis],gravity);
  velocity[i][axis]=devil_trail_mul(velocity[i][axis],damping);
  point[i][axis]=devil_trail_add(point[i][axis],velocity[i][axis]);
  if(!isfinite(point[i][axis]))return GH_EFFECT_UNSUPPORTED;
 }
 memcpy(point[0],position,12);
 memcpy(m->trail[2].pointer,point,bytes);
 memcpy(m->trail[3].pointer,velocity,bytes);
 memcpy(p+0x330,&phase,4);
 *frontier=0;
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_trail_init_002ebf98(gh_game_effects *e,unsigned slot,
 uint32_t serial,uint32_t work594,const float position[4],uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2ebf98;
 gh_effect_esp_view view;
 if(gh_effect_create_esp_at(e,slot,&view)||view.serial!=serial||view.initialized||
    view.type!=9||!position)return GH_EFFECT_ARGUMENT;
 const int registered=gh_effect_esp_trail_is_bound(e,&view);
 if(!registered){
#ifdef GH_NATIVE_STARTUP_QA
  fprintf(stderr,"QA_TRAIL_INIT_STOP slot=%u serial=%u reason=source\n",slot,serial);
#endif
  return GH_EFFECT_ARGUMENT;
 }
 const uint8_t *r=view.record.bytes,*p=view.payload;
 /* 2EBF98 uses sixteen points for zero in the authored history byte. */
 const unsigned count=r[0x18d]?r[0x18d]:16u;
 const int split_atlas=p[0x245]==1&&p[0x246]==2&&r[0x12c]==1&&r[0x12d]==2;
 const int r202_atlas = w(p + 0x23a) == 0x1500a8u && p[0x245] == 16 && p[0x246] == 2 && r[0x12c] == 16 &&
                        r[0x12d] == 2 && count == 50 && r[0x18c] == 1 &&
                        gh_effect_registered_object_esp_is_bound(e, &view);
 if (count < 2 || count > 120 || r[0x18e] ||
     (!split_atlas && !r202_atlas && (p[0x245] != 1 || p[0x246] != 1)) || w(p + 0x2e0) || w(p + 0x2dc) ||
     w(p + 0x2d4) != 0x3f800000u || view.parent_emitter < 0) {
#ifdef GH_NATIVE_STARTUP_QA
  fprintf(stderr,"QA_TRAIL_INIT_STOP slot=%u serial=%u reason=parameters count=%u "
    "control=%u atlas=%ux%u flags=%08X phase=%08X scale=%08X parent=%d\n",
    slot,serial,count,r[0x18e],p[0x245],p[0x246],w(p+0x2e0),w(p+0x2dc),w(p+0x2d4),view.parent_emitter);
#endif
  return GH_EFFECT_UNSUPPORTED;
 }
 const gh_effect_status status=initialize_trail(e,slot,&view,work594,position,NULL,count,frontier);
 /* 2EBE90 sets bit zero when the texture spans more than one cell. */
 if(!status&&(split_atlas||r202_atlas))ww(view.payload+0x2e0,1);
 return status;
}

/* 2F6258 evaluates the same node after translating it in parent space,
 * then restores the original local position and invalidates both caches. */
static gh_effect_status trail_other_edge(gh_game_effects *e,unsigned slot,
 const gh_effect_esp_view *view,gh_static_transform_policy policy,const float offset[3],
 float position[4],uint32_t *frontier)
{
 float saved[3],translated[3];
 memcpy(saved,view->payload+0x40,12);
 for(unsigned j=0;j<3;j++){
  const volatile float value=saved[j]+offset[j];
  translated[j]=value;
 }
 gh_effect_status status=gh_effect_node_set_position_native(e,0,slot,view->serial,translated,frontier);
 if(status)return status;
 status=gh_effect_node_world_position_native(e,0,slot,view->serial,position,policy,frontier);
 uint32_t restore_frontier=0;
 gh_effect_status restored=gh_effect_node_set_position_native(e,0,slot,view->serial,saved,&restore_frontier);
 if(restored){*frontier=restore_frontier;return restored;}
 return status;
}

/* 300060 -> 2F7110 -> 2FBCC8 constructs this distinct dual-edge class.
 * 2F7240 sets mask0C: 2EBD10 therefore allocates two count*60+F0
 * packets and two count*10 histories. Original guest pointers stay removed. */
gh_effect_status gh_effect_create_esp24_initialize_002f7240(gh_game_effects *e,unsigned slot,
 uint32_t serial,uint32_t work594,gh_static_transform_policy policy,uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2f7240;
 gh_effect_esp_view v;
 if(gh_effect_create_esp_at(e,slot,&v)||v.serial!=serial||v.initialized||v.type!=0x24||
    !gh_effect_esp_trail_is_bound(e,&v)||policy!=GH_STATIC_BINARY32_REFERENCE)return GH_EFFECT_ARGUMENT;
 const uint8_t *r=v.record.bytes;uint8_t *p=v.payload;
 const unsigned count=r[0x18d];
 const int em1f=r703_attack_esp_bound(e,&v);
 /* EM4F EFF1. Entry 1 has two additional leading radial/dust rows.
  * The two attack entries 4 and 5 start directly at the paired trails. */
 unsigned r805_samples = 0;
 const unsigned member = e->native->esps[slot].r203_evade_member;
 if ((member == 0xfc || member == 0xfe || member == 0xff) && r203_evade_esp_bound(e, &v)) {
   gh_effect_view est;
   const unsigned first = member == 0xfc ? 2u : 0u;
   if (gh_effect_est_at_00306030(e, 0x64, r203_sequence_index(member), &est) || !est.bytes ||
       est.size < 16 + (first + 6) * 0x2f0 || w(est.bytes + 4) != first + 6)
     return GH_EFFECT_UNSUPPORTED;
   const uint8_t *rows = est.bytes + 16 + first * 0x2f0;
   if (r == rows || r == rows + 3 * 0x2f0)
     r805_samples = 25;
   else if (r == rows + 0x2f0 || r == rows + 4 * 0x2f0)
     r805_samples = 15;
   else
     return GH_EFFECT_UNSUPPORTED;
 }
 /* EM4F's CORE58:68..6B use20/15 samples, not EFF64's25/15.
  * Require the retained native owner/part/resource receipt before selecting
  * these counts; a matching tag by itself grants no trail admission. */
 if (member >= 0x68 && member <= 0x6b && r203_evade_esp_bound(e, &v)) {
   gh_effect_view est;
   if (gh_effect_est_at_00306030(e, 0x58, member, &est) || !est.bytes || est.size < 16 + 3 * 0x2f0 ||
       w(est.bytes + 4) != 3)
     return GH_EFFECT_UNSUPPORTED;
   if (r == est.bytes + 16)
     r805_samples = 20;
   else if (r == est.bytes + 16 + 0x2f0)
     r805_samples = 15;
   else
     return GH_EFFECT_UNSUPPORTED;
 }
 /* CORE58:39/3A/AE/AF sample 25 positions on part 29. The shorter
  * 68..6B trails use the same two edges with no other model provider. */
 const int street = street_melee_rows(w(p + 0x23a) >> 16) != 0 || em1f;
 /* 77:8 and 77:9 use 50/45 samples. 77:A uses 25/20. */
 unsigned samples = 25;
 if (em1f && (e->native->esps[slot].r703_attack == 8 || e->native->esps[slot].r703_attack == 9 || e->native->esps[slot].r703_attack == 10)) {
   gh_effect_view est;
   if (gh_effect_est_at_00306030(e, 0x77, e->native->esps[slot].r703_attack, &est) || !est.bytes || est.size < 16 + 2 * 0x2f0)
     return GH_EFFECT_UNSUPPORTED;
   if (r!=est.bytes+16 && r!=est.bytes+16+0x2f0)return GH_EFFECT_UNSUPPORTED;
   samples = e->native->esps[slot].r703_attack == 10 ? (r==est.bytes+16 ? 25u : 20u)
                                                    : (r==est.bytes+16 ? 50u : 45u);
 }
 if ((r805_samples ? count!=r805_samples : street ? count != samples : (count != 15 && count != 20)) || r[0x18c] != 3 || w(r + 0x16c) ||
     (em1f ? w(r + 0x170) != 4u : w(r + 0x170) != 0u) || w(r + 0x148) || w(p + 0x2dc) || w(p + 0x2e0) ||
     w(p + 0x2d4) != 0x3f800000u || v.parent_emitter < 0)
   return GH_EFFECT_UNSUPPORTED;
 float offset[3],first[4],second[4];uint32_t rgba=0;
 for(unsigned j=0;j<3;j++){
  float authored;memcpy(&authored,r+0x13c+j*4,4);
  const volatile float value=authored*0.01f;
  if(!isfinite(value))return GH_EFFECT_UNSUPPORTED;offset[j]=value;
 }
 for(unsigned j=0;j<4;j++){
  float colour;memcpy(&colour,p+0x188+j*4,4);
  const volatile float scaled=colour*128.0f;
  if(!isfinite(scaled))return GH_EFFECT_UNSUPPORTED;
  float clamped=scaled<0?0:scaled>255?255:scaled;
  rgba|=(uint32_t)clamped<<(8*j);
 }
 gh_effect_status status=gh_effect_node_world_position_native(e,0,slot,serial,first,policy,frontier);
 if(status)return status;
 status=trail_other_edge(e,slot,&v,policy,offset,second,frontier);if(status)return status;
 status=initialize_trail(e,slot,&v,work594,first,second,count,frontier);if(status)return status;
 /* 2EBD10 adds atlas mask1; 2F7240 preserves it with masks4+8. */
 ww(p+0x2e0,0xcu|((p[0x245]!=1||p[0x246]!=1)?1u:0u));
 memcpy(p+0x2f0,offset,12);ww(p+0x300,0x3f800000u);ww(p+0x304,0);ww(p+0x308,em1f?w(r+0x170):0);
 const volatile float reciprocal=1.0f/(float)count;
 for(unsigned i=0;i<count;i++){
  const volatile float weight=reciprocal*(float)(count-1-i);
  const volatile float alpha=(float)(rgba>>24)*weight;
  const uint64_t colour=(rgba&0xffffffu)|((uint64_t)(uint32_t)alpha<<24)|UINT64_C(0x3f80000000000000);
  for(unsigned parity=0;parity<2;parity++){
   uint8_t *packet=e->native->esps[slot].trail[parity].pointer;
   uint8_t *entry=packet+0xa0+i*0x60;
   memcpy(entry+0x10,&colour,8);memcpy(entry+0x40,&colour,8);
   const uint64_t register_id=1;memcpy(entry+0x18,&register_id,8);memcpy(entry+0x48,&register_id,8);
  }
 }
 *frontier=0;return GH_EFFECT_OK;
}
/* Shared 2EC310 base already ran in the ESP Move continuation. 2F7918
 * shifts both histories, then samples the same node and translated edge. */
gh_effect_status gh_effect_create_esp24_move_002f7918(gh_game_effects *e,unsigned slot,
 uint32_t serial,gh_static_transform_policy policy,uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2f7918;
 gh_effect_esp_view v;const float *a,*b;unsigned count;
 if(gh_effect_create_esp_at(e,slot,&v)||v.serial!=serial||v.type!=0x24||
    gh_effect_create_esp_trail_view_edges(e,slot,serial,&a,&b,&count)||!b||
    policy!=GH_STATIC_BINARY32_REFERENCE)return GH_EFFECT_ARGUMENT;
 uint8_t *p=v.payload;
 if(w(p+0x304)||(r703_attack_esp_bound(e,&v)?
    (w(v.record.bytes+0x16c)||w(p+0x308)!=w(v.record.bytes+0x170)):w(p+0x308)!=0u)||w(p+0x2dc))return GH_EFFECT_UNSUPPORTED;
 float first[4],second[4],offset[3],factor;memcpy(offset,p+0x2f0,12);memcpy(&factor,p+0x300,4);
 if(!isfinite(factor))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_node_world_position_native(e,0,slot,serial,first,policy,frontier);
 if(status)return status;
 status=trail_other_edge(e,slot,&v,policy,offset,second,frontier);if(status)return status;
 /* Preflight both node samples before committing history: a native failure
  * cannot shift twice when the outer original Move invocation resumes. */
 for(unsigned edge=0;edge<2;edge++){
  float *history=e->native->esps[slot].trail[edge+2].pointer;
  for(unsigned i=count-1;i>0;i--)for(unsigned axis=0;axis<3;axis++){
   if(factor==1.0f)history[4*i+axis]=history[4*(i-1)+axis];
   else{
    const volatile float delta=history[4*(i-1)+axis]-history[4*i+axis];
    const volatile float scaled=delta*factor;
    const volatile float next=history[4*i+axis]+scaled;history[4*i+axis]=next;
   }
  }
  memcpy(history,edge?second:first,12);
  if(!(w(p+0x11c)&0x01000000u))for(unsigned i=0;i<count-1;i++)ww((uint8_t*)history+i*16+8,0x477ff000u);
 }
 *frontier=0;return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_trail_packet_view(const gh_game_effects *e,unsigned slot,
 uint32_t serial,unsigned parity,const uint8_t **packet,size_t *bytes,unsigned *stride)
{
 if(!packet||!bytes||!stride||parity>1)return GH_EFFECT_ARGUMENT;
 gh_effect_esp_view v;
 if(gh_effect_create_esp_at(e,slot,&v)||v.serial!=serial||!v.initialized||
    !gh_effect_esp_trail_is_bound(e,&v))return GH_EFFECT_ARGUMENT;
 const esp_metadata *m=e->native->esps+slot;const unsigned step=v.type==0x24?0x60:0x40;
 const size_t extent=0xf0+(size_t)v.payload[0x249]*step;
 if(!m->trail_pools||!m->trail[parity].pointer||m->trail[parity].bytes!=extent)return GH_EFFECT_ARGUMENT;
 *packet=m->trail[parity].pointer;*bytes=extent;*stride=step;return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_trail_edges_002f62f8(gh_game_effects *e,unsigned slot,
 uint32_t serial,uint32_t work594,gh_static_transform_policy policy,uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2f62f8;
 gh_effect_esp_view view;
 if(gh_effect_create_esp_at(e,slot,&view)||view.serial!=serial||view.initialized||
    view.type!=0x20||!gh_effect_esp_trail_is_bound(e,&view))return GH_EFFECT_ARGUMENT;
 const uint8_t *r=view.record.bytes;
 uint8_t *p=view.payload;
 const uint32_t profile=w(p+0x23a);
 const int wide_strike=(profile==0x002b0058u||profile==0x00460058u)&&
    (wide_strike_effect_room(view.actor,profile>>16)||r200_attack_esp_bound(e,&view))&&
    gh_effect_em00_attack_esp_is_bound(e,&view);
 /* EST58:A6/A7 use the original two-edge strip mode, with authored
  * history lengths 9 and 15; the captured row/owner certificate is required. */
 const int r607_strike =
     (profile == 0x00a60058u || profile == 0x00a70058u) && r200_attack_esp_bound(e, &view);
 const int ev6f_trail=ev6f_original_free_trail(e,&view);
 const int final_last=final_event_last_trail(e,&view);
 const int em64_reverse=r602_reverse_strip(e,&view);
 const int em1f=em64_reverse||r703_attack_esp_bound(e,&view); /* Native mode3 histories. */
 const int em1a=profile==0x00660058u&&gh_effect_em00_attack_esp_is_bound(e,&view);
 const int r704_strip=profile==0x001800bdu&&!w(p+0x10c)&&r704_fx_esp(e,&view);
 /* BD26/27 use original mode2, atlas1x2 and the default16 histories,
  * exactly the existing2F62F8 two-edge primitive used by final_last. */
 const int r704_pair_strip =
     (profile == 0x002600bdu || profile == 0x002700bdu || profile==0x000a00bdu || profile==0x000b00bdu) && !w(p + 0x10c) && r704_fx_esp(e, &view);
 const int ambient=r704_strip||ev32_special_esp(e,&view,0x20)||gh_effect_final_radial_bound(e,profile,view.record,view.actor,view.selector)||
  (profile==0x10001u&&!view.actor&&!view.selector&&gh_effect_r806_row_is_bound(e,view.record,4))||
  (profile==3&&!view.actor&&!view.selector)||event_ev25_free_trail_esp(e,&view)||
  (profile==0x10001u&&r602_room1_shape(view.record,view.actor,view.selector)==1);
 const unsigned count=ev6f_trail?(r[0x18d]?r[0x18d]:16):(wide_strike||em1a||em1f||r607_strike)?r[0x18d]:16;
 const uint32_t trail_fields=w(r+0x18c);
 if(w(r+0x16c)||(em1f?w(r+0x170)!=4u:w(r+0x170)!=0u)||w(r+0x148)||p[0x245]!=1||
    ((final_last||r704_pair_strip)?(p[0x246]!=2||trail_fields!=2):
     em1f?(p[0x246]!=2||
       (em64_reverse?trail_fields!=((profile>>16)==0x1b?0x1903u:(profile>>16)<=0x13?0x3703u:0x2303u):
        e->native->esps[slot].r703_attack==10?(trail_fields!=0x1903 && trail_fields!=0x1403):
        (trail_fields!=0xf03&&trail_fields!=0x1403))):
     ev6f_trail?(p[0x246]!=1||(trail_fields!=0&&trail_fields!=0x1e00u)):
     ambient?(p[0x246]!=1||trail_fields):
     r607_strike?(p[0x246]!=1||(trail_fields!=0x901&&trail_fields!=0xf01)):
     em1a?(p[0x246]!=1||trail_fields!=0x801):
     wide_strike?(p[0x246]!=1||(trail_fields!=0x701&&trail_fields!=0x601)):
             (p[0x246]!=2||trail_fields!=3))||
    w(p+0x2e0)||w(p+0x2dc)||w(p+0x2d4)!=0x3f800000u||
    view.parent_emitter<0)
  return GH_EFFECT_UNSUPPORTED;
 float first[4],second[4],offset[3];
 for(unsigned j=0;j<3;j++){
  float authored;
  memcpy(&authored,r+0x13c+j*4,4);
  const volatile float value=authored*0.01f;
  if(!isfinite(value))return GH_EFFECT_UNSUPPORTED;
  offset[j]=value;
 }
 gh_effect_status status=gh_effect_node_world_position_native(e,0,slot,serial,first,policy,frontier);
 if(status)return status;
 status=trail_other_edge(e,slot,&view,policy,offset,second,frontier);
 if(status)return status;
 status=initialize_trail(e,slot,&view,work594,first,second,count,frontier);
 if(status)return status;
 /* 2EBD10 sets mask 1 for an atlas, 2F62F8 sets mask 4 for two edges. */
 ww(p+0x2e0,ev6f_trail?4u:em1f?(4u|((p[0x245]!=1||p[0x246]!=1)?1u:0u)):(wide_strike||em1a||ambient||r607_strike)?4:5);
 memcpy(p+0x2f0,offset,12);
 ww(p+0x300,0x3f800000u);
 if(em1f){ww(p+0x304,0);ww(p+0x308,w(r+0x170));}
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_trail_view_edges(const gh_game_effects *e,unsigned slot,
 uint32_t serial,const float **positions,const float **other_edge,unsigned *count)
{
 if(!positions||!other_edge||!count)return GH_EFFECT_ARGUMENT;
 gh_effect_esp_view view;
 if(gh_effect_create_esp_at(e,slot,&view)||view.serial!=serial||!view.initialized||
    !gh_effect_esp_trail_is_bound(e,&view))return GH_EFFECT_ARGUMENT;
 const esp_metadata *m=e->native->esps+slot;
 const size_t bytes=16u*view.payload[0x249];
 if(!m->trail_pools||!m->trail[2].pointer||view.payload[0x249]<2||m->trail[2].bytes!=bytes||
    ((view.type==0x20||view.type==0x24)&&(!m->trail[3].pointer||m->trail[3].bytes!=bytes)))return GH_EFFECT_ARGUMENT;
 *positions=m->trail[2].pointer;
 *other_edge=view.type==0x1f?NULL:m->trail[3].pointer;
 *count=view.payload[0x249];
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_trail_view(const gh_game_effects *e,unsigned slot,
 uint32_t serial,const float **positions,unsigned *count)
{
 const float *other_edge;
 return gh_effect_create_esp_trail_view_edges(e,slot,serial,positions,&other_edge,count);
}

static void sample_trail(float *history,unsigned count,const float position[4])
{
 for(unsigned i=count-1;i>0;i--)memcpy(history+4*i,history+4*(i-1),12);
 memcpy(history,position,12);
}

gh_effect_status gh_effect_create_esp_trail_sample_002ec218(gh_game_effects *e,unsigned slot,
 uint32_t serial,const float position[4],uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2ec218;
 const float *history,*other_edge;
 unsigned count;
 if(!position||gh_effect_create_esp_trail_view_edges(e,slot,serial,&history,&other_edge,&count)||other_edge)
  return GH_EFFECT_ARGUMENT;
 for(unsigned j=0;j<3;j++)if(!isfinite(position[j]))return GH_EFFECT_ARGUMENT;
 sample_trail(e->native->esps[slot].trail[2].pointer,count,position);
 *frontier=0;
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_trail_edges_002f6740(gh_game_effects *e,unsigned slot,
 uint32_t serial,gh_static_transform_policy policy,uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2f6740;
 gh_effect_esp_view view;
 const float *history,*other_edge;
 unsigned count;
 if(gh_effect_create_esp_at(e,slot,&view)||view.serial!=serial||view.type!=0x20||
    gh_effect_create_esp_trail_view_edges(e,slot,serial,&history,&other_edge,&count))
  return GH_EFFECT_ARGUMENT;
 const uint8_t *p=view.payload;
 if(w(p+0x2dc)||w(p+0x304)||w(p+0x300)!=0x3f800000u||!(w(p+0x11c)&0x01000000u))
  return GH_EFFECT_UNSUPPORTED;
 float first[4],second[4],offset[3];
 memcpy(offset,p+0x2f0,12);
 gh_effect_status status=gh_effect_node_world_position_native(e,0,slot,serial,first,policy,frontier);
 if(status)return status;
 status=trail_other_edge(e,slot,&view,policy,offset,second,frontier);
 if(status)return status;
 esp_metadata *m=e->native->esps+slot;
 sample_trail(m->trail[2].pointer,count,first);
 sample_trail(m->trail[3].pointer,count,second);
 return GH_EFFECT_OK;
}
