#include "game_effect_r406_attack_count.h"
static unsigned r406_attack_member(uint32_t tag){return (tag&0xffffu)==0xae&&gh_r406_attack_est_count(tag>>16)?tag>>16:0;}
static int r406_attack_row(const gh_game_effects*owner,unsigned member,gh_effect_view row)
{
 if(!r406_attack_member((member<<16)|0xae)||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;const unsigned count=gh_r406_attack_est_count(member);
 if(lookup_est(owner,0xae,member,&est)||!est.bytes||!gh_r406_attack_est_extent(member,w(est.bytes+4),est.size))return 0;
 const uintptr_t at=(uintptr_t)row.bytes,base=(uintptr_t)est.bytes+16;
 if(at<base||at-base>=count*0x2f0u||(at-base)%0x2f0u)return 0;
 const unsigned index=(unsigned)((at-base)/0x2f0u);
 static const uint64_t rows4[]={UINT64_C(0xa898ca872374f301),UINT64_C(0xb0c42682054064c3),UINT64_C(0xcc888f51fb94c120),UINT64_C(0x5997077a38472ca8),UINT64_C(0xb55cfdf22b6ec821),UINT64_C(0x88957b8ba95b26a1),UINT64_C(0xd74aa1628185c15b),UINT64_C(0x89d5a8b959e6af9f),UINT64_C(0x65027f6b749e8db3),UINT64_C(0x1971e4bac9503596),UINT64_C(0x3da3d87b39c93fec),UINT64_C(0xe711413b8e68e82c),UINT64_C(0x444b41a426177558),UINT64_C(0x3c8e29dd2dbad4f9),UINT64_C(0x5ec05b19888f05b4),UINT64_C(0x508604e777364bc5),UINT64_C(0xa1c63bf1d310b8ec)};
 static const uint64_t rows5[]={UINT64_C(0xa898ca872374f301),UINT64_C(0xb0c42682054064c3),UINT64_C(0xcc888f51fb94c120),UINT64_C(0x5997077a38472ca8),UINT64_C(0x2396e439e6af858f),UINT64_C(0xa26750bc5da868f3),UINT64_C(0x89d5a8b959e6af9f),UINT64_C(0x65027f6b749e8db3),UINT64_C(0x5cbf06e8d2a11dd9),UINT64_C(0xd34f8ef6f8439885),UINT64_C(0x4dadbf1eb419471f),UINT64_C(0xf514a82fa590d9af),UINT64_C(0xe013c4256ea9306c)};
 static const uint64_t rows15[]={UINT64_C(0x5fd3112b26a1336f),UINT64_C(0x47546fc68be1a2d7),UINT64_C(0xad49c1ed1b22a804),UINT64_C(0x8f7218c1573b85de),UINT64_C(0x9fbd3c4c1dbf0696),UINT64_C(0xb6db8076b3c7bf6a),UINT64_C(0xddc26be9f216dea2),UINT64_C(0xa96d82f95d3e3532),UINT64_C(0x1b8247bfc87667a9),UINT64_C(0x2c886dcbf5b7cff6),UINT64_C(0xb933578e46c34a85),UINT64_C(0x5404b55426cb5245),UINT64_C(0x39dfcf29fa3dd4be),UINT64_C(0xa033e15a48aeb90c),UINT64_C(0x06feb576309f8fd1),UINT64_C(0xd1395a4d2ea8c348),UINT64_C(0xdc03655792ccc310),UINT64_C(0xfcacf825b56b8383),UINT64_C(0xcb61b55fd0d697e3),UINT64_C(0xaea3ce9e2660957b),UINT64_C(0x6f5c646d52d8a22e)};
 uint64_t hash=UINT64_C(14695981039346656037);for(unsigned i=0;i<0x2f0;i++)hash=(hash^row.bytes[i])*UINT64_C(1099511628211);
 static const uint64_t rows10[]={UINT64_C(0x6df1aad4fb2e82ec),UINT64_C(0x983190a6f392a686),UINT64_C(0x03e5f6fcacad99e1),UINT64_C(0x89906e8ee046e832),UINT64_C(0xdc53454e70d12fb0),UINT64_C(0xe580c9447ad04f7b),UINT64_C(0xecb4be2b2b4f7cf2),UINT64_C(0x7b608fc595d9c8b4),UINT64_C(0x55780d6ec1ae26b5),UINT64_C(0xa03867c48ccd9db0),UINT64_C(0xce81c7402db442ef),UINT64_C(0xa4bef51f6c21d6fa),UINT64_C(0xb771e74b990e2d24),UINT64_C(0xdb78220eb8714725),UINT64_C(0xb19a35e93eb174bc),UINT64_C(0x3892a85a20a5c25e),UINT64_C(0xe27778787804b58d),UINT64_C(0xb926bca839e79695),UINT64_C(0x992a07efb9018206),UINT64_C(0xe4bb88273dbf6ab0),UINT64_C(0xdb4d9ca89e0d594e)};
 static const uint64_t rows9[]={UINT64_C(0x3153fcf64f6c8f0d),UINT64_C(0xe3730a31c8f53802),UINT64_C(0x34ba9b41c1870250),UINT64_C(0xec170b6c30faa9e6),UINT64_C(0x08efac51d3d12a1f),UINT64_C(0xf0800ade1777fb2a),UINT64_C(0x4b826d20bcce4e38),UINT64_C(0x3388112e1fb4dfdc),UINT64_C(0x881739fdcbde892b),UINT64_C(0x2d8a81168e12ce8e)};
 static const uint64_t rows2[] = {
     UINT64_C(0xf9ae7d33fea3c6bc), UINT64_C(0xb0c42682054064c3), UINT64_C(0xcc888f51fb94c120),
     UINT64_C(0x5997077a38472ca8), UINT64_C(0xb55cfdf22b6ec821), UINT64_C(0xa30b84de6f35fd2b),
     UINT64_C(0xd74aa1628185c15b), UINT64_C(0x89d5a8b959e6af9f), UINT64_C(0x65027f6b749e8db3),
     UINT64_C(0x7e5567405c35b76d), UINT64_C(0x164cf895b9205125), UINT64_C(0x2e190548b1216358),
     UINT64_C(0xd554983064d37212), UINT64_C(0xdd137fc2543c9ccb), UINT64_C(0x49b992cf8663d113),
     UINT64_C(0x4a7021c68742ba10), UINT64_C(0x47de8d596826f33b), UINT64_C(0x6a458e5a351a5b02)};
 return hash == (member == 2    ? rows2
                 : member == 4  ? rows4
                 : member == 5  ? rows5
                 : member == 9  ? rows9
                 : member == 10 ? rows10
                                : rows15)[index];
}
gh_effect_status gh_effect_create_r406_attack_0014fb48(gh_effect_create_call*c,const gh_effect_create_request*q,const gh_actor_model*m)
{
 if(!gh_enemy_r406_attack_source(m,c,q))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(c,q);
 if(!status){c->configuration_model=m;c->configuration_nested_scale=w(m->root.bytes+0x114);if(m->root.bytes[0x434]&2)c->configuration_nested_flags=0x80;}
 return status;
}
static int r406_attack_request(const gh_effect_create_call*c,const gh_effect_create_bindings*b)
{
 return c&&b&&b->model&&c->configuration_model==b->model&&b->work==b->model->work&&
  c->configuration_nested_scale==w(b->model->root.bytes+0x114)&&!c->attachment_selector&&!c->configuration_positioned&&
  !c->configuration_nested_group&&!c->configuration_2fa158&&!c->configuration_305e88&&
  gh_enemy_r406_attack_source(b->model,c,&c->request);
}
/* Registry first, then the captured resource. No current C1/HP is read by a survivor. */
static int r406_attack_owner_live(const burst_owner*o,const gh_object_source_witness*source,
 const gh_actor_model*m,const gh_title_player_view*actor,unsigned profile)
{
 if(!o||!o->pools||!o->entry||!o->handle||!source||!source->owner||!m||!actor)return 0;
 void*object=NULL;if(gh_room_object_lookup(o->pools,o->handle,GH_ROOM_OBJECT_ENEMY,o->entry,&object)||object!=&o->entry->object)return 0;
 const gh_enemy_entry*e=o->entry;const gh_late_boss*b=e->b.work?gh_late_boss_placement(&e->request,e->b.work->room):NULL;
 return b&&(b->room==0x406||b->room==0x806)&&b->dependency==0x256&&profile&&e->b.pools==o->pools&&m->pools==o->pools&&
  m==&e->initialize.model.model&&m->native_identity==m&&m->enemy_entry==e&&actor==&e->object.view&&
  m->root.bytes==actor->bytes&&e->handle==o->handle&&
  (gh_enemy_entry_model_has_registered_resource(m)||gh_enemy_entry_model_has_marked_resource(m))&&
  source->owner==e->resource.source.owner&&source->generation==e->resource.source.generation&&
  source->bytes==e->resource.bytes&&!gh_game_objects_validate_source(source->owner,source,e->resource.bytes,e->resource.file_extent);
}
static int r406_attack_emitter_bound(const gh_game_effects*e,const gh_effect_emitter_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x260||
    !v->initialized||v->creator!=e||v->creator_identity!=e->native->identity)return 0;
 const unsigned profile=r406_attack_member(w(v->payload+0x18c));if(!profile)return 0;
 const uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)e->native->emitters;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata*m=e->native->slots+slot;
 if(!r406_attack_owner_live(&m->r203_owner,&m->source,m->provider_model,v->actor,profile)||
    !m->associated||!m->initialized||m->quiesced||m->serial!=v->serial||m->record!=v->record.bytes||
    m->actor!=v->actor||m->selector!=v->selector||v->actor!=v->selector||m->model!=v->model||
    m->provider_model!=v->model||!v->part||m->part_handle!=v->part->handle||
    w(v->payload+0x110)||(w(v->payload+0x1e8)&~0x82u)||
    v->payload[0x1ec]!=255||!r406_attack_row(e,profile,v->record))return 0;
 const gh_actor_part*part=NULL;
 return m->part_index==v->record.bytes[0xbe]&&
  !gh_actor_model_part_at(v->model,m->part_index,&part)&&part==v->part&&
  (w(e->native->emitters+0x26000+(slot>>5)*4)&(0x80000000u>>(slot&31)));
}
static int r406_attack_esp_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||
    v->creator_identity!=e->native->identity)return 0;
 const uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)e->native->esp;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 const unsigned profile=r406_attack_member(m->object_profile);if(!profile)return 0;
 return m->associated && !m->quiesced && m->serial == v->serial && m->type == v->record.bytes[0x133] &&
        v->type == m->type && m->actor == v->actor && m->selector == v->selector &&
        v->actor == v->selector && m->record.bytes == v->record.bytes &&
        (r406_attack_owner_live(&m->r203_owner, &m->source, m->heat_model, v->actor, profile) ||
         (!m->actor && !m->selector && m->initialized && m->retired_actor.valid && v->retired_actor.valid &&
          (m->retired_actor.flags & 0xe0000002u) == 0xe0000002u && !m->heat_model && !m->light_part &&
          !m->r203_owner.pools && !m->r203_owner.entry && !m->r203_owner.handle && !m->source.owner &&
          m->emitter_serial && m->emitter_slot < 256 && m->parent_emitter == -1 && !m->parent_serial &&
          m->previous == -1 && m->next == -1 && m->target120_known_null &&
          (m->type == 0 || m->type == 0x1a) && !w(v->payload + 4) && !w(v->payload + 8) &&
          !w(v->payload + 12) && !w(v->payload + 16) && !w(v->payload + 0x114) &&
          !w(v->payload + 0x120))) &&
        r406_attack_row(e, profile, v->record) &&
        (!m->initialized || (w(v->payload + 0x23a) == m->object_profile && !w(v->payload + 0x10c))) &&
        (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31)));
}

int gh_effect_r406_attack_esp_is_bound(const gh_game_effects*e,const gh_effect_esp_view*v){return r406_attack_esp_bound(e,v);}
