gh_effect_status gh_effect_create_late_boss_part_00306900(gh_effect_create_call*c,
 const gh_effect_create_request*q,const gh_actor_model*m,unsigned part)
{
 if(part>=127||!gh_enemy_late_boss_part_source(m,c,q,part))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(c,q);
 if(!status){c->configuration_model=m;c->configuration_sequence_part_plus_one=(uint8_t)(part+1);}
 return status;
}
static int late_part_request(const gh_effect_create_call*c,const gh_effect_create_bindings*b)
{
 return c&&b&&c->configuration_sequence_part_plus_one&&c->configuration_model==b->model&&
  b->model&&b->model->work==b->work&&!c->configuration_nested_scale&&!c->configuration_nested_flags&&
  !c->configuration_nested_group&&!c->configuration_part4_stun&&!c->configuration_death_part_zero&&
  !c->configuration_positioned&&!c->configuration_held_impact_part_zero&&!c->configuration_esp10&&
  !c->configuration_scale_explicit&&!c->configuration_305e88&&!c->configuration_2fa158&&!c->configuration_05288&&
  !c->attachment_selector&&
  gh_enemy_late_boss_part_source(b->model,c,&c->request,c->configuration_sequence_part_plus_one-1u);
}
static unsigned late_part_profile(uint32_t program)
{return program==0x000100bcu?1u:program==0x001d00b8u?2u:0;}
static int late_part_row(const gh_game_effects*owner,unsigned profile,gh_effect_view row)
{
 if(!profile||profile>2||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;
 if(lookup_est(owner,profile==1?0xbc:0xb8,profile==1?1:0x1d,&est)||
    est.size!=16+0x2f0||w(est.bytes+4)!=1||row.bytes!=est.bytes+16)return 0;
 uint64_t hash=UINT64_C(14695981039346656037);
 for(unsigned i=0;i<0x2f0;i++){hash^=row.bytes[i];hash*=UINT64_C(1099511628211);}
 return hash==(profile==1?UINT64_C(0xa4e582aca09771e5):UINT64_C(0x316fd33c27d29225));
}
/* Registry first, then the captured resource. No current C1/HP is read by a survivor. */
static int late_part_owner_live(const burst_owner*o,const gh_object_source_witness*source,
 const gh_actor_model*m,const gh_title_player_view*actor,unsigned profile)
{
 if(!o||!o->pools||!o->entry||!o->handle||!source||!source->owner||!m||!actor)return 0;
 void*object=NULL;if(gh_room_object_lookup(o->pools,o->handle,GH_ROOM_OBJECT_ENEMY,o->entry,&object)||object!=&o->entry->object)return 0;
 const gh_enemy_entry*e=o->entry;const gh_late_boss*b=e->b.work?gh_late_boss_placement(&e->request,e->b.work->room):NULL;
 return b&&b->dependency==(profile==1?0x264u:0x260u)&&e->b.pools==o->pools&&m->pools==o->pools&&
  m==&e->initialize.model.model&&m->native_identity==m&&m->enemy_entry==e&&actor==&e->object.view&&
  m->root.bytes==actor->bytes&&e->handle==o->handle&&gh_enemy_entry_model_has_registered_resource(m)&&
  source->owner==e->resource.source.owner&&source->generation==e->resource.source.generation&&
  source->bytes==e->resource.bytes&&!gh_game_objects_validate_source(source->owner,source,e->resource.bytes,e->resource.file_extent);
}
static int late_part_emitter_bound(const gh_game_effects*e,const gh_effect_emitter_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x260||
    !v->initialized||v->creator!=e||v->creator_identity!=e->native->identity)return 0;
 const unsigned profile=late_part_profile(w(v->payload+0x18c));if(!profile)return 0;
 const uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)e->native->emitters;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata*m=e->native->slots+slot;
 if(!late_part_owner_live(&m->r203_owner,&m->source,m->provider_model,v->actor,profile)||
    !m->associated||!m->initialized||m->quiesced||m->serial!=v->serial||m->record!=v->record.bytes||
    m->actor!=v->actor||m->selector!=v->selector||v->actor!=v->selector||m->model!=v->model||
    m->provider_model!=v->model||!v->part||m->part_handle!=v->part->handle||
    w(v->payload+0x110)!=UINT32_MAX||w(v->payload+0x1e8)||w(v->payload+0x1e0)!=0x3f800000u||
    v->payload[0x1ec]!=m->part_index||!late_part_row(e,profile,v->record))return 0;
 const gh_actor_part*part=NULL;
 return (profile==1?(m->part_index==35||m->part_index==25):(m->part_index==25||m->part_index==21))&&
  !gh_actor_model_part_at(v->model,m->part_index,&part)&&part==v->part&&
  (w(e->native->emitters+0x26000+(slot>>5)*4)&(0x80000000u>>(slot&31)));
}
static int late_part_esp_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||
    v->creator_identity!=e->native->identity)return 0;
 const uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)e->native->esp;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 const unsigned profile=late_part_profile(m->object_profile);if(!profile)return 0;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->type==0x1a&&v->type==0x1a&&
  m->actor==v->actor&&m->selector==v->selector&&v->actor==v->selector&&m->record.bytes==v->record.bytes&&
  late_part_owner_live(&m->r203_owner,&m->source,m->heat_model,v->actor,profile)&&late_part_row(e,profile,v->record)&&
  (!m->initialized||(w(v->payload+0x23a)==m->object_profile&&w(v->payload+0x10c)==UINT32_MAX))&&
  (w(e->native->esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31)));
}
