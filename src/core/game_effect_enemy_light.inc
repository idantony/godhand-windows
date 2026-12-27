/* Original2685D0 is independent of the current AI state. All seven
 * authored R400 EM10/TXE entries select6D via445000, including shield MD0/2. */
static int r400_ambient_effect_owner(const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!model || !actor || !actor->bytes || actor->size < 0x1898 || !model->work ||
      model->work->room != 0x400 || !gh_enemy_entry_model_is_registered(model) ||
      !gh_enemy_entry_model_has_registered_resource(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = actor->bytes;
  if (!e || actor != &e->object.view || model != &e->initialize.model.model || model->root.bytes != p ||
      e->request.object_kind != 0x210 ||
      e->resource.file_extent != 3634176u)
    return 0;
  const unsigned stamp = e->request.entry_number;
  unsigned md;
  return gh_enemy_r400_em10_model(&e->request, w(p + 0x564), &md) &&
         e->initialize.model.occurrence == md &&
         h(p + 0x640) == stamp && !p[0x1650] && p[0x1651] == stamp && w(p + 0x1644) == e->request.flags &&
         w(p + 0x1648) == e->request.dependency_kind && w(p + 0x164c) == e->request.dependency_flags;
}

static int r200_ground_runtime(const gh_enemy_request *,uint32_t);
#include "game_actor_motion_r301_em0c_jump.h"
unsigned gh_effect_enemy_ambient_member(const gh_actor_model *model,const gh_title_player_view *actor)
{
  /*290770 unlinks the manager before208BE0's final2685D0. The
  * original ambient table still consumes that marked body. Its room
  * object, MD and source generation survive until physical mode3;
  * keep them via the existing mark-consumed death-tail capability. */
  const int retained_r702_tail =
      model && actor && model->enemy_entry && actor == &model->enemy_entry->object.view &&
      actor->bytes == model->root.bytes && actor->size == model->root.size &&
      actor->original_vtable214 == 0x4479c8 && gh_enemy_entry_model_has_r702_death_tail_resource(model);
  if (!registered_enemy_resource_owner(model, actor) && !retained_r702_tail)
    return 0;
  const gh_enemy_entry *entry = model->enemy_entry;
  /*445000[20C-200] ->26870C: a successful native transform changes
   *manager518 while the original AT6 parent still owns its real MD2.
   *The issued light retains the existing provider/handle/resource epoch. */
  if (model->motion_owner && gh_r301_em0c_jump_resource(&model->motion_owner->b))
    return 0xc;
  /* 26869C looks up the post-exchange dependency in 445000 when
   * the new devil changes the original manager's ambient flag. */
  if (gh_enemy_entry_model_is_r200(model) && actor->bytes && actor->size > 0x1651 &&
      actor->bytes == model->root.bytes && entry->resource.file_extent == 5101120u &&
      entry->resource.kind == 0x201 && h(actor->bytes + 0x640) == entry->request.entry_number &&
      !actor->bytes[0x1650] && actor->bytes[0x1651] == entry->request.entry_number &&
      r200_ground_runtime(&entry->request, w(actor->bytes + 0x564))) {
    switch (w(actor->bytes + 0x564)) {
    case 0x200:
    case 0x201:
    case 0x202:
    case 0x227:
    case 0x228:
    case 0x229:
      return 0xb;
    case 0x20c:
      return 0xc;
    case 0x21a:
      return 0x6d;
    default:
      return 0;
    }
  }
  /* 445000[248-200] ->268720 chooses CORE58:6D, retaining EM10/MD1. */
  if (r400_ambient_effect_owner(model, actor))
    return 0x6d;
  /* 26869C uses the exchanged dependency, including live room actors
   * when a successful transform changes manager byte 518. */
  const int em1d = model->work && model->work->room == 0x701 && entry->request.object_kind == 0x21d &&
                   gh_enemy_stage7_is_cem00_entry(&entry->request, 0x701);
  if (em1d || (model->work && model->work->room == 0x702 && entry->request.object_kind == 0x21e &&
               gh_enemy_stage7_is_cem00_entry(&entry->request, 0x702))) {
    if (em1d) {
      uint32_t runtime = entry->request.dependency_kind;
      unsigned txe = 0;
      gh_enemy_texture_exchange_selection_002082c0(runtime, entry->request.dependency_flags, &txe,
                                                   &runtime);
      if (runtime != w(actor->bytes + 0x564) || model->part_count != 30 ||
          entry->resource.file_extent != 5155392u)
        return 0;
      if (runtime == 0x22a || runtime == 0x216)
        return 0xb;
      if (runtime != 0x224 && runtime != 0x225 && runtime != 0x24d)
        return 0;
    }
    /* 445000 uses the exchanged dependency, not the original EMS model. */
    switch (w(actor->bytes + 0x564)) {
    case 0x201:
    case 0x228:
      return 0xb;
    case 0x20d:
      return 0xc;
    /*445000[224-200] ->2686E4 passes CORE58:D. */
    case 0x224:
      return 0xd;
    case 0x225:
    case 0x24d:
      return 0x6d;
    default:
      return 0;
    }
  }
 if(entry->request.object_kind!=0x202)return 0;
 /* The factory keeps the authored MD occurrence when +564 becomes 0227.
  * The environment table reads the live dependency on that same object. */
 switch(w(actor->bytes+0x564)){
 case 0x200:case 0x202:case 0x203:case 0x227:return 0xb;
 case 0x20a:return 0xc;
 case 0x20f:return 0xe;
 default:return 0;
 }
}

static int enemy_ambient_row(const gh_game_effects *owner,unsigned index,gh_effect_view record)
{
 if((index==7||index==0xf)&&record.bytes&&record.size==0x2f0){
  gh_effect_view est;const uint8_t *r=record.bytes;const unsigned count=index==7?2:3;
  if(gh_effect_est_at_00306030(owner,0x58,index,&est)||!est.bytes||
     est.size<16+count*0x2f0||w(est.bytes+4)!=count||r[0xbe]!=4||r[0x128]||r[0x136])return 0;
  for(unsigned row=0;row<count;row++)if(r==est.bytes+16+row*0x2f0){
   if(index==7)return w(r)==(row?0x1ebe8010u:0x1eeee010u)&&
      w(r+4)==(row?0x00c00000u:0x00800000u)&&r[0x133]==(row?0x1f:0)&&!r[0x28e]&&!h(r+0xc2);
   return w(r)==0x1efe8010u&&w(r+4)==0x00c00000u&&!r[0x133]&&
      r[0x28e]==(row==0?1:row==1?2:8)&&h(r+0xc2)==15;
  }
  return 0;
 }
 if((index!=0xb&&index!=0xc&&index!=0xd&&index!=0xe&&index!=0x6d)||!record.bytes||record.size!=0x2f0)return 0;
 const uint8_t *row=record.bytes;
 const uint32_t header=index==0xe?0x1e308010u:0x1e300010u;
 if(w(row)!=header||w(row+4)!=0x00800000u||
    row[0xbe]!=4||row[0x128]||row[0x133]||row[0x136])
  return 0;
 gh_effect_view est;
 return !gh_effect_est_at_00306030(owner,0x58,index,&est)&&est.bytes&&
    est.size>=16+2*0x2f0&&w(est.bytes+4)==2&&
    (row==est.bytes+16||row==est.bytes+16+0x2f0);
}

static int r100_stamp10_roulette_light_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x16c8||actor->original_vtable214!=0x4479c8)
  return 0;
 const uint8_t *p=actor->bytes;
 const uint32_t dependency=w(p+0x564),stamp=w(p+0x640)&0xffffu;
 const unsigned kind=w(p+0x2fc)>>16;
 const int west=kind==0x202&&w(p+0x16c4)==6&&
    dependency==0x200&&stamp==10&&p[0x1650]==5;
 return west;
}

static int r200_roulette_light_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<=0x1650||actor->original_vtable214!=0x4479c8||
    (w(actor->bytes+0x2fc)>>16)!=0x201||actor->bytes[0x1650])return 0;
 const uint8_t *p=actor->bytes;
 const unsigned stamp=w(p+0x640)&0xffffu;
 return (stamp==0&&w(p+0x564)==0x21a)||(stamp==1&&w(p+0x564)==0x202);
}

static int r100_devil_roulette_light_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x16c8||actor->original_vtable214!=0x4479c8)return 0;
 const uint8_t *p=actor->bytes;
 /* The original Wheel freeze keeps this owner through later recoil states. */
 return w(p+0x214)==0x4479c8&&(w(p+0x2fc)>>16)==0x220&&w(p+0x564)==0x220&&
   (w(p+0x640)&0xffffu)==0xff&&!p[0x1650]&&!w(p+0x16c4);
}

static int light_emitter_owner(const gh_game_effects *owner,const gh_effect_emitter_view *v,unsigned part)
{
 if(!owner||!owner->native||owner->native->owner!=owner||!v->payload||!v->part)return 0;
 const uintptr_t base=(uintptr_t)owner->native->emitters,at=(uintptr_t)v->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata *m=owner->native->slots+slot;
 return m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&m->actor==v->actor&&
   m->selector==v->selector&&m->model==v->model&&m->record==v->record.bytes&&
   m->part_index==part&&m->part_handle==v->part->handle;
}

/* An issued node reads the retained part, not the actor's later vtable,
 * publication flag, HP or motion. The original native registry generation and
 * captured resource/MD still protect the allocation until its last reader. */
static int ambient_emitter_actor_live(const emitter_metadata *m)
{
 if(!m->ambient_member||!m->ambient_entry||!m->ambient_pools||!m->ambient_handle)return 0;
 void *object=NULL;
 if(gh_room_object_lookup(m->ambient_pools,m->ambient_handle,GH_ROOM_OBJECT_ENEMY,m->ambient_entry,&object)||
    object!=&m->ambient_entry->object)return 0;
 const gh_actor_model *model=m->provider_model;
 const gh_object_view *captured=&m->ambient_resource;
 const gh_object_source_witness *source=&captured->source;
 return model&&m->model==model&&model==&m->ambient_entry->initialize.model.model&&
    model->native_identity==model&&model->ready&&model->parts_ready&&model->pools==m->ambient_pools&&
    model->enemy_entry==m->ambient_entry&&m->actor==&m->ambient_entry->object.view&&
    model->root.bytes==m->actor->bytes&&model->root.size==m->actor->size&&
    model->script.bytes==m->ambient_md.bytes&&model->script.size==m->ambient_md.size&&
    captured->bytes&&captured->file_extent_known&&captured->file_extent&&
    captured->file_extent<=captured->size&&source->owner&&
    !gh_game_objects_validate_source(source->owner,source,captured->bytes,captured->file_extent);
}
static int issued_ambient_emitter(const gh_game_effects *owner,const gh_effect_emitter_view *v)
{
 if(!light_emitter_owner(owner,v,4))return 0;
 const size_t slot=((uintptr_t)v->payload-(uintptr_t)owner->native->emitters)/0x260u;
 const emitter_metadata *m=owner->native->slots+slot;
 return m->ambient_member==h(v->payload+0x18e)&&ambient_emitter_actor_live(m);
}

/* The attachment model must still belong to the actor and its live resource holder. */
static int registered_enemy_resource_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!model||!actor||actor->original_vtable214!=0x4479c8||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 return actor==&entry->object.view&&entry->request.dependency_kind!=0x26a;
}
static int roulette_light_est_row(const gh_game_effects *effects,gh_effect_view row)
{
 if(!row.bytes||row.size!=0x2f0)return 0;
 const uint8_t *r=row.bytes;gh_effect_view est;
 return !gh_effect_est_at_00306030(effects,0,0x61,&est)&&est.bytes&&est.size>=16+0x2f0&&
    w(est.bytes+4)==1&&r==est.bytes+16&&w(r)==0x1e3e0010u&&w(r+4)==0x00800000u&&
    !r[0xbe]&&!r[0x128]&&r[0x133]==5&&!r[0x136]&&w(r+0x16c)==1&&w(r+0x170)==100&&
    w(r+0x13c)==0x3dcccccdu&&w(r+0x190)==0x00010001u&&w(r+0x194)==0x001e0000u;
}
static int roulette_light_row(const gh_game_effects *effects,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 return actor==selector&&
   (r103_pincer_boss(actor)||r104_charge_actor(actor)||r200_roulette_light_actor(actor)||
    r100_stamp10_roulette_light_actor(actor)||r100_devil_roulette_light_actor(actor))&&
   roulette_light_est_row(effects,row);
}

int gh_effect_enemy_light_emitter_is_bound(const gh_game_effects *owner,
 const gh_effect_emitter_view *v)
{
 if(v&&v->record.bytes&&v->record.bytes[0x133]==5&&v->payload&&w(v->payload+0x18c)==0x00010206u)
  return gh_effect_registered_object_emitter_is_bound(owner,v);
 if(v&&v->initialized&&v->payload&&v->payload_size==0x260&&
    w(v->payload+0x18c)==0x00610000u&&w(v->payload+0x110)==6){
  if(registered_enemy_resource_owner(v->model,v->actor))
   return v->actor==v->selector&&roulette_light_est_row(owner,v->record)&&
      v->model->part_count&&v->part==v->model->parts&&
      light_emitter_owner(owner,v,0);
  return roulette_light_row(owner,v->record,v->actor,v->selector)&&
      v->model&&v->model->work&&
      ((v->model->work->room==0x100&&(r100_stamp10_roulette_light_actor(v->actor)||r100_devil_roulette_light_actor(v->actor)))||
       (v->model->work->room==0x103&&r103_pincer_boss(v->actor))||
       (v->model->work->room==0x104&&r104_charge_actor(v->actor))||
       (v->model->work->room==0x200&&r200_roulette_light_actor(v->actor)))&&v->model->root.bytes==v->actor->bytes&&v->model->part_count&&v->part==v->model->parts&&
      (!r100_devil_roulette_light_actor(v->actor)||light_emitter_owner(owner,v,0));
 }
 return v&&v->initialized&&v->payload&&v->payload_size==0x260&&
     h(v->payload+0x18c)==0x58&&
     w(v->payload+0x110)==(h(v->payload+0x18e)==7?5u:h(v->payload+0x18e)==0xf?UINT32_MAX:4u)&&
     v->actor==v->selector&&v->model&&v->model->part_count>4&&v->part==v->model->parts+4&&
     issued_ambient_emitter(owner,v)&&
     enemy_ambient_row(owner,h(v->payload+0x18e),v->record);
}

int gh_effect_enemy_light_esp_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(v&&v->type==5&&v->payload&&w(v->payload+0x23a)==0x00010206u)
  return gh_effect_registered_object_esp_is_bound(owner,v);
 /* Allocation provenance survives the emitter and changing AI action. An
  * identified allocation may not fall through legacy tuple predicates when
  * a caller corrupts the serial, row or selected root part. */
 if(owner&&owner->native&&owner->native->owner==owner&&v&&v->payload){
  const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
  if(at>=base&&at-base<1024u*0x400u&&!((at-base)%0x400u)){
   const esp_metadata *m=owner->native->esps+(at-base)/0x400u;
   if(m->enemy_ambient_member)return (v->type==0||v->type==0x1f)&&v->payload_size==0x400&&
     m->associated&&!m->quiesced&&m->type==v->type&&m->serial==v->serial&&
     m->actor==v->actor&&m->selector==v->selector&&v->actor==v->selector&&
     m->record.bytes==v->record.bytes&&enemy_ambient_row(owner,m->enemy_ambient_member,v->record)&&
     (!m->initialized||(w(v->payload+0x10c)==(m->enemy_ambient_member==7?5u:m->enemy_ambient_member==0xf?UINT32_MAX:4u)&&h(v->payload+0x23a)==0x58&&
                        h(v->payload+0x23c)==m->enemy_ambient_member));
   if(m->registered_roulette_light)return v->type==5&&v->payload_size==0x400&&
     w(v->payload+0x23a)==0x00610000u&&w(v->payload+0x10c)==6&&
     m->associated&&!m->quiesced&&m->type==5&&m->serial==v->serial&&
     m->actor==v->actor&&m->selector==v->selector&&v->actor==v->selector&&
     m->record.bytes==v->record.bytes&&m->light_part==v->light_part&&v->light_part&&
     roulette_light_est_row(owner,v->record);
  }
 }
 if(v&&v->type==5&&v->payload&&v->payload_size==0x400&&
    w(v->payload+0x23a)==0x00610000u&&w(v->payload+0x10c)==6){
  if(!roulette_light_row(owner,v->record,v->actor,v->selector))return 0;
  if(!r100_devil_roulette_light_actor(v->actor))return 1;
  if(!owner||!owner->native||owner->native->owner!=owner||!v->light_part)return 0;
  const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
  if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
  const esp_metadata *m=owner->native->esps+(at-base)/0x400u;
  return m->associated&&!m->quiesced&&m->type==5&&m->serial==v->serial&&m->actor==v->actor&&
    m->selector==v->selector&&m->record.bytes==v->record.bytes&&m->light_part==v->light_part;
 }
 return 0;
}
