/* 290770 has removed the live EV18 actor, while these original ESP00
 * nodes already own their world transform. Only2FB0E8/2FEC38's display
 * inputs survive; do not retain a pointer to the released cEm/model. */
static gh_effect_status detach_r406_event_sprites(gh_game_effects*e,const gh_title_player_view*actor)
{
 struct gh_effect_native*n=e->native;
 if(!n||n->owner!=e||actor->size<0x1978||(w(actor->bytes+0x250)&0xe0000002u)!=0xe0000002u||
    (int16_t)h(actor->bytes+0x54a)<=0)return GH_EFFECT_OK;
 for(unsigned i=0;i<1024;i++){
  esp_metadata*m=n->esps+i;const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->esp+0x100000+(i>>5)*4)&bit)||!m->associated||!m->initialized||m->quiesced||(m->type!=0&&m->type!=0x1a)||
     m->actor!=actor||m->selector!=actor||m->parent_emitter!=-1||m->parent_serial||m->previous!=-1||m->next!=-1||
     !m->emitter_serial||m->emitter_slot>=256||!m->target120_known_null)continue;
  gh_effect_esp_view v;if(gh_effect_create_esp_at(e,i,&v)||!r406_attack_esp_bound(e,&v))continue;
  const gh_actor_model*model=m->heat_model;
  if(!model||!model->enemy_entry||model->enemy_entry->published||!gh_enemy_entry_model_has_marked_resource(model))continue;
  /* 2FBED0 only pauses linked children on actor death. ESP1A here
   * has already unlinked, owns its world transform, and follows the same
   * retained 2FB0E8/2FEC38 display inputs as ESP00 until natural expiry. */
  const uint8_t*p=v.payload;
  if(w(p+4)||w(p+8)||w(p+12)||w(p+16)||w(p+0x114)||w(p+0x120)||(w(p+0x11c)&0x80u))continue;
  if(!retain_actor_display(m,actor->bytes))return GH_EFFECT_UNSUPPORTED;
  m->light_part=NULL;m->heat_model=NULL;m->r203_owner=(burst_owner){0};
  m->source=(gh_object_source_witness){0};
 }
 return GH_EFFECT_OK;
}

/* Original305778 ->3062A8 pauses the bank before its backing is released.
 * Such slots only visit the deferred destroy branches; they do not read
 * EST/texture again. Certify that terminal reader before dropping borrows. */
static int r406_bank_pointer(gh_effect_view bank,const void*p)
{return p&&(uintptr_t)p>=(uintptr_t)bank.bytes&&(uintptr_t)p-(uintptr_t)bank.bytes<bank.size;}
/* 305778 sweeps the matching EST bank before releasing the TBL data.
 * Only detached, world-space particles can survive their actor. The
 * last two mask passes must never look through the old bank pointer. */
static unsigned retired_boss_member(unsigned kind,uint32_t tag)
{
 if((tag&0xffffu)!=kind)return 0;
 if(kind==0xae)return r406_attack_member(tag);
 if(kind==0xcd)return tag==0x001200cdu?0x12:0;
 const unsigned profile=late_part_profile(tag);
 return profile>=3?profile:0;
}
int gh_effect_retired_boss_bank_is_bound(const gh_game_effects*e,gh_effect_view bank,unsigned kind)
{
 if(!e||!e->native||e->native->owner!=e||!bank.bytes||!bank.size)return 0;
 gh_bundle bundle;gh_bundle_entry a,b;
 if(gh_bundle_open(bank.bytes,bank.size,&bundle)||gh_bundle_find(&bundle,"TBL",0,&a)||gh_bundle_find(&bundle,"TBL",1,&b))return 0;
 if (kind != 0xae && kind != 0xb8 && kind != 0xbc && kind != 0xcd)
   return 0;
 /* Only the detached CD:12 emitters from the EM75 death sequence may
  * retire here. CD:1A still needs the projectile's own deferred rows. */
 gh_effect_view group = {0};
 if (kind == 0xcd &&
     (bank.size != 260480 || lookup_est(e, 0xcd, 0x12, &group) || !group.bytes ||
      group.size != 16 + 17 * 0x2f0 || w(group.bytes) != 0x545345u || w(group.bytes + 4) != 17))
   return 0;
 const gh_effect_resource*resource=NULL;for(unsigned i=0;i<64;i++)if(e->resources[i].kind==(int32_t)kind){resource=e->resources+i;break;}
 if(!resource||resource->tbl0.bytes!=a.bytes||resource->tbl0.size!=a.size||resource->tbl1.bytes!=b.bytes||resource->tbl1.size!=b.size||
    (!resource->releasing&&resource->references!=1)||(resource->releasing&&resource->references))return 0;
 const struct gh_effect_native*n=e->native;
 if(r406_bank_pointer(bank,e->event_data.bytes))return 0;
 for(unsigned i=0;i<256;i++){
  const unsigned off=(i>>5)*4;const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->emitters+0x26000+off)&bit))continue;
  const emitter_metadata*m=n->slots+i;const uint8_t*p=n->emitters+i*0x260u;
  const unsigned member=retired_boss_member(kind,w(p+0x18c));
  if(!member){if(r406_bank_pointer(bank,m->record))return 0;continue;}
  if (!m->associated || !m->initialized || m->quiesced || m->actor || m->selector || m->model ||
      m->first_esp_child != -1 ||
      (!(w(n->emitters + 0x26020 + off) & bit) && !(w(n->emitters + 0x26040 + off) & bit)) ||
      w(p + 0xf0) != 0x44fd58u || !(w(p + 0x114) & 0x40000000u) || w(p + 4) || w(p + 8) || w(p + 0x10) ||
      (kind != 0xae && kind != 0xcd))
    return 0;
  if (kind == 0xcd) {
    unsigned row = 0;
    while (row < 17 && m->record != group.bytes + 16 + row * 0x2f0)
      row++;
    if (row == 17)
      return 0;
  } else if (!r406_attack_row(e, member, (gh_effect_view){m->record, 0x2f0}))
    return 0;
 }
 for(unsigned i=0;i<1024;i++){
  const unsigned off=(i>>5)*4;const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->esp+0x100000+off)&bit))continue;
  const esp_metadata*m=n->esps+i;const uint8_t*p=n->esp+i*0x400u;
  const unsigned member=retired_boss_member(kind,w(p+0x23a));
  if(!member){if(r406_bank_pointer(bank,m->record.bytes)||r406_bank_pointer(bank,m->texture.bytes)||r406_bank_pointer(bank,m->secondary_texture.bytes))return 0;continue;}
  if(kind==0xcd||!m->associated||!m->initialized||m->quiesced||m->actor||m->selector||m->parent_emitter!=-1||m->parent_serial||m->previous!=-1||m->next!=-1||
     !m->target120_known_null||!m->retired_actor.valid||(m->retired_actor.flags&0xe0000002u)!=0xe0000002u||m->object_profile!=w(p+0x23a)||
     w(p+0xf0)!=esp_vtable(m->type)||w(p+4)||w(p+8)||w(p+12)||w(p+16)||w(p+0x114)||w(p+0x120)||
     (kind==0xae?((m->type!=0&&m->type!=0x1a)||m->type!=m->record.bytes[0x133]||
!r406_attack_row(e,member,m->record)):
       ((m->type!=0x1a&&m->type!=0x15)||!late_part_row(e,member,m->record)||m->record.bytes[0x133]!=m->type)))return 0;
 }
 return 1;
}
gh_effect_status gh_effect_release_retired_boss_bank(gh_game_effects*e,gh_effect_view bank,unsigned kind)
{
 if(!gh_effect_retired_boss_bank_is_bound(e,bank,kind))return GH_EFFECT_UNSUPPORTED;
 struct gh_effect_native*n=e->native;
 /* Validate all selected pause/destroy bits before committing any cleanup-only metadata. */
 for(unsigned i=0;i<1024;i++){
  const unsigned off=(i>>5)*4;const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->esp+0x100000+off)&bit)||!retired_boss_member(kind,w(n->esp+i*0x400u+0x23a)))continue;
  if(!((w(n->esp+0x100080+off)|w(n->esp+0x100100+off))&bit))return GH_EFFECT_UNSUPPORTED;
 }
 for(unsigned i=0;i<256;i++){
  const unsigned off=(i>>5)*4;const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->emitters+0x26000+off)&bit)||!retired_boss_member(kind,w(n->emitters+i*0x260u+0x18c)))continue;
  emitter_metadata*m=n->slots+i;*m=(emitter_metadata){.serial=m->serial,.associated=1,.initialized=1,.first_esp_child=-1,
   .cleanup_stage=(w(n->emitters+0x26040+off)&bit)?1:2};
 }
 for(unsigned i=0;i<1024;i++){
  const unsigned off=(i>>5)*4;const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->esp+0x100000+off)&bit)||!retired_boss_member(kind,w(n->esp+i*0x400u+0x23a)))continue;
  esp_metadata*m=n->esps+i;const uint32_t serial=m->serial;
  /* 2FBE28 still dispatches the original virtual destructor after the
   * TBL backing is gone. Its vtable must agree with the surviving type. */
  const uint8_t type=m->type;
  *m=(esp_metadata){.serial=serial,.associated=1,.initialized=1,.type=type,.parent_emitter=-1,.previous=-1,.next=-1};
 }
 return GH_EFFECT_OK;
}
