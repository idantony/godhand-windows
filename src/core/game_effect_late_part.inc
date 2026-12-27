#include "game_actor_motion_r602_em64_attack.h"
#include "game_actor_motion_r602_em64_grab.h"
/* 2146C0 publishes the two original BC:01 part contacts.  The row
 * helper authenticates the current sampled queue even when the same
 * tick has already selected the next packed state. */
static int r602_em64_turn_foot_source(const gh_actor_model *m, const gh_effect_create_request *q,
                                      unsigned part)
{
  if (!m || !q || !m->motion_owner || !m->enemy_entry || m->native_identity != m ||
      q->actor != &m->enemy_entry->object.view || q->actor->bytes != m->root.bytes ||
      m->motion_owner->b.model != m || q->bank != 0xbc || q->index != 1 || q->mode != -1 ||
      q->selector != -1 || (part != 25 && part != 35))
    return 0;
  const uint8_t *r = gh_r602_em64_turn_effect_record(m->motion_owner);
  if(!r)r=gh_r602_em64_grab_effect_record(m->motion_owner);
  if(!r)r=gh_r602_em64_hold_effect_record(m->motion_owner);
  return r && r[7] == q->bank && r[8] == q->index && r[9] == part && r[10] == 1 && (int32_t)w(r) == q->mode;
}
gh_effect_status gh_effect_create_late_boss_part_00306900(gh_effect_create_call*c,
 const gh_effect_create_request*q,const gh_actor_model*m,unsigned part)
{
  if (part >= 127 || (!r602_em64_turn_foot_source(m, q, part) && !r700_wave_body_foot_source(m, q, part) &&
                      !gh_enemy_late_boss_part_source(m, c, q, part)))
    return GH_EFFECT_UNSUPPORTED;
  gh_effect_status status = gh_effect_create_begin(c, q);
  if (!status) {
    c->configuration_model = m;
    c->configuration_sequence_part_plus_one = (uint8_t)(part + 1);
  }
 return status;
}
static int late_death_root_request(const gh_effect_create_call*c,const gh_effect_create_bindings*b)
{
 if(!c||!b||!b->model||!b->model->enemy_entry||c->configuration_model!=b->model||b->work!=b->model->work)return 0;
 return gh_enemy_late_boss_part_source(b->model,c,&c->request,255)&&
  c->configuration_nested_scale==w(c->request.actor->bytes+0x114)&&!c->configuration_sequence_part_plus_one&&
  !c->configuration_nested_flags&&!c->configuration_nested_group&&!c->configuration_part4_stun&&!c->configuration_death_part_zero&&
  !c->configuration_held_impact_part_zero&&!c->configuration_positioned&&!c->configuration_esp10&&
  !c->configuration_scale_explicit&&!c->configuration_305e88&&!c->configuration_2fa158&&!c->configuration_05288&&!c->attachment_selector;
}
static int r700_wave_body_foot_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  return c && b && b->model && c->configuration_model == b->model && b->model->work == b->work &&
         c->configuration_sequence_part_plus_one && !c->configuration_nested_scale &&
         !c->configuration_nested_flags && !c->configuration_nested_group && !c->configuration_part4_stun &&
         !c->configuration_death_part_zero && !c->configuration_positioned &&
         !c->configuration_held_impact_part_zero && !c->configuration_esp10 &&
         !c->configuration_scale_explicit && !c->configuration_305e88 && !c->configuration_2fa158 &&
         !c->configuration_05288 && !c->attachment_selector &&
         r700_wave_body_foot_source(b->model, &c->request, c->configuration_sequence_part_plus_one - 1u);
}
static int late_part_request(const gh_effect_create_call*c,const gh_effect_create_bindings*b)
{
  if (c && b && b->model && c->configuration_model == b->model && b->work == b->model->work &&
      c->configuration_sequence_part_plus_one && !c->configuration_nested_scale &&
      !c->configuration_nested_flags && !c->configuration_nested_group && !c->configuration_part4_stun &&
      !c->configuration_death_part_zero && !c->configuration_positioned &&
      !c->configuration_held_impact_part_zero && !c->configuration_esp10 &&
      !c->configuration_scale_explicit && !c->configuration_305e88 && !c->configuration_2fa158 &&
      !c->configuration_05288 && !c->attachment_selector &&
      r602_em64_turn_foot_source(b->model, &c->request, c->configuration_sequence_part_plus_one - 1u))
    return 1;
  if (r700_wave_body_foot_request(c, b))
    return 1;
  if (late_death_root_request(c, b))
    return 1;
  return c && b && c->configuration_sequence_part_plus_one && c->configuration_model == b->model &&
         b->model && b->model->work == b->work && !c->configuration_nested_scale &&
         !c->configuration_nested_flags && !c->configuration_nested_group && !c->configuration_part4_stun &&
         !c->configuration_death_part_zero && !c->configuration_positioned &&
         !c->configuration_held_impact_part_zero && !c->configuration_esp10 &&
         !c->configuration_scale_explicit && !c->configuration_305e88 && !c->configuration_2fa158 &&
         !c->configuration_05288 && !c->attachment_selector &&
         gh_enemy_late_boss_part_source(b->model, c, &c->request,
                                        c->configuration_sequence_part_plus_one - 1u);
}
static unsigned late_part_profile(uint32_t program)
{
  return program == 0x00010000u   ? 8u
         : program == 0x002800bdu ? 6u
         : program == 0x000100bcu ? 1u
         : program == 0x001d00b8u ? 2u
         : program == 0x002600bcu ? 3u
         : program == 0x001b00b8u ? 4u
         : program == 0x001400b8u ? 5u
                                  : 0;
}
static int late_part_row(const gh_game_effects*owner,unsigned profile,gh_effect_view row)
{
  if (profile == 8) {
    gh_effect_view est;
    if (!row.bytes || row.size != 0x2f0 || lookup_est(owner, 0, 1, &est) || est.size != 16 + 0x2f0 ||
        w(est.bytes + 4) != 1 || row.bytes != est.bytes + 16)
      return 0;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned i = 0; i < 0x2f0; i++)
      hash = (hash ^ row.bytes[i]) * UINT64_C(1099511628211);
    return hash == UINT64_C(0xc66eb732f1f810b6);
  }
  if (!profile || profile > 6 || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est;
  const unsigned count = profile == 6 ? 3 : (profile < 3 || profile == 5) ? 1 : profile == 3 ? 5 : 4;
  if (lookup_est(owner,
                 profile == 6                     ? 0xbd
                 : (profile == 1 || profile == 3) ? 0xbc
                                                  : 0xb8,
                 profile == 6   ? 0x28
                 : profile == 1 ? 1
                 : profile == 2 ? 0x1d
                 : profile == 3 ? 0x26
                 : profile == 5 ? 0x14
                                : 0x1b,
                 &est) ||
      est.size != 16 + count * 0x2f0 || w(est.bytes + 4) != count)
    return 0;
  unsigned index = 0;
  for (; index < count; index++)
    if (row.bytes == est.bytes + 16 + index * 0x2f0)
      break;
  if (index == count)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++) {
    hash ^= row.bytes[i];
    hash *= UINT64_C(1099511628211);
  }
 static const uint64_t death64[]={UINT64_C(0x9fc599e49da988c6),UINT64_C(0x6550616acd7e7e68),UINT64_C(0x8036308d9fbaa0e2),UINT64_C(0x9d110b2f02ddf99d),UINT64_C(0x446a68210efbd21c)};
 static const uint64_t death60[]={UINT64_C(0xfa41412785b45930),UINT64_C(0xb3dd3694fb72f20f),UINT64_C(0x78b4a656bf5722d8),UINT64_C(0x77d479a9b60ca6d5)};
 static const uint64_t walk65[]={UINT64_C(0xc958a0fce1e5712c),UINT64_C(0x0c7324fbb49a152a),UINT64_C(0xe876963993f016db)};
 return hash == (profile == 6 ? walk65[index] : profile == 1   ? UINT64_C(0xa4e582aca09771e5)
                 : profile == 2 ? UINT64_C(0x316fd33c27d29225)
                 : profile == 5 ? UINT64_C(0x3c78857285d93183)
                 : profile == 3 ? death64[index]
                                : death60[index]);
}
/* Registry first, then the captured resource. No current C1/HP is read by a survivor. */
static int late_part_owner_live(const burst_owner*o,const gh_object_source_witness*source,
 const gh_actor_model*m,const gh_title_player_view*actor,unsigned profile)
{
 if(!o||!o->pools||!o->entry||!o->handle||!source||!source->owner||!m||!actor)return 0;
 void*object=NULL;if(gh_room_object_lookup(o->pools,o->handle,GH_ROOM_OBJECT_ENEMY,o->entry,&object)||object!=&o->entry->object)return 0;
 const gh_enemy_entry*e=o->entry;const gh_late_boss*b=e->b.work?gh_late_boss_placement(&e->request,e->b.work->room):NULL;
 if (profile == 8) {
   const gh_object_source_witness *r = &e->resource.source;
   const int r101 = e->b.work && e->b.work->room == 0x101 && r101_wave4_em27_actor(actor) &&
                    e->request.appearance == 6 && !e->initialize.model.occurrence &&
                    (gh_enemy_entry_model_is_r101_wave4(m) || gh_enemy_entry_model_has_marked_resource(m));
   return m->motion_owner && m->motion_owner->b.model == m &&
          (gh_r700_wave_owner(&m->motion_owner->b, 1) || r101) && e->b.pools == o->pools &&
          m->pools == o->pools && m == &e->initialize.model.model && m->native_identity == m &&
          m->enemy_entry == e && actor == &e->object.view && m->root.bytes == actor->bytes &&
          e->handle == o->handle && source->owner == r->owner &&
          source->owner_identity == r->owner_identity && source->generation == r->generation &&
          source->bytes == r->bytes && source->size == r->size && source->kind == r->kind &&
          !gh_game_objects_validate_source(source->owner, source, e->resource.bytes,
                                           e->resource.file_extent);
 }
 return (profile == 6 ? gh_enemy_r704_model(m)
                      : (b && b->dependency == (profile == 7 && b->room == 0x401 && !b->stamp ? 0x275u
                                                : profile == 7                                ? 0x276u
                                                : (profile == 1 || profile == 3)              ? 0x264u
                                                                                              : 0x260u))) &&
        e->b.pools == o->pools && m->pools == o->pools && m == &e->initialize.model.model &&
        m->native_identity == m && m->enemy_entry == e && actor == &e->object.view &&
        m->root.bytes == actor->bytes && e->handle == o->handle &&
        (gh_enemy_entry_model_has_registered_resource(m) ||
         (profile >= 3 && !h(actor->bytes + 0x54a) &&
          (w(actor->bytes + 0x2f4) == 0x60202 ||
           /* Marked during EV37 after 25F900. 25B31C retains variant 1. */
           (profile == 7 && b && b->room == 0x401 && b->dependency == 0x275 && !b->stamp &&
            w(actor->bytes + 0x2f4) == 0x01060202u && (w(actor->bytes + 0x16d4) & 0x1002u) == 0x1002u)) &&
          gh_enemy_entry_model_has_marked_resource(m))) &&
        source->owner == e->resource.source.owner && source->generation == e->resource.source.generation &&
        source->bytes == e->resource.bytes &&
        !gh_game_objects_validate_source(source->owner, source, e->resource.bytes, e->resource.file_extent);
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
    w(v->payload+0x110)!=((profile<3||profile==6||profile==8)?UINT32_MAX:0)||w(v->payload+0x1e8)||w(v->payload+0x1e0)!=(profile==3?0x3fc00000u:0x3f800000u)||
    v->payload[0x1ec]!=((profile<3||profile==6||profile==8)?m->part_index:255u)||!late_part_row(e,profile,v->record))return 0;
 const gh_actor_part*part=NULL;
 return (profile == 6
             ? (m->part_index == 24 || m->part_index == 18 || m->part_index == 28 || m->part_index == 14)
         : profile == 1 ? (m->part_index == 35 || m->part_index == 25)
         : profile == 2 ? (m->part_index == 25 || m->part_index == 21)
         : profile == 8 ? (m->part_index == 25 || m->part_index == 21)
                        : m->part_index == v->record.bytes[0xbe]) &&
        !gh_actor_model_part_at(v->model, m->part_index, &part) && part == v->part &&
        (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31)));
}
static int late_part_esp_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||
    v->creator_identity!=e->native->identity)return 0;
 const uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)e->native->esp;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 const unsigned profile=late_part_profile(m->object_profile);if(!profile)return 0;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->type==(profile<3?0x1au:v->record.bytes[0x133])&&v->type==m->type&&
  m->actor==v->actor&&m->selector==v->selector&&v->actor==v->selector&&m->record.bytes==v->record.bytes&&
  late_part_owner_live(&m->r203_owner,&m->source,m->heat_model,v->actor,profile)&&late_part_row(e,profile,v->record)&&
  (!m->initialized||(w(v->payload+0x23a)==m->object_profile&&w(v->payload+0x10c)==((profile<3||profile==6||profile==8)?UINT32_MAX:0)))&&
  (w(e->native->esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31)));
}
