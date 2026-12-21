#include "game_enemy_r400_wake.h"
/* EM10's actual13F0 recovery cue, frame9/local16. The three live
 * bank keys have distinct samples and EM1D keeps its authored age60.
 * Birth certifies the native SEQ; submitted PCM keeps the existing captured
 * resource witness and may outlive this AI selector. */
static int r400_recovery_voice(const struct voice*v,const gh_sequence_sound_proof*origin,const uint8_t*sample)
{
 const gh_actor_model*m=v->model;const gh_enemy_entry*e=m?m->enemy_entry:NULL;
 if(!e||!m->work||m->work->room!=0x400||e->request.object_kind!=0x210||
  m!=&e->initialize.model.model||
  !gh_enemy_entry_model_has_registered_resource(m)||m->root.bytes!=e->object.view.bytes||m->root.size<0x1652||
  !v->source_owner||v->part_index!=-1||v->requested_bank<=0||
  v->requested_bank!=v->info.bank||v->info.program!=v->requested_program||v->variants||
  (v->direct_request?(v->requested_program!=10&&v->requested_program!=11):v->requested_program!=16))return 0;
 const uint8_t*a=m->root.bytes;const unsigned stamp=e->request.entry_number;
 unsigned model;int32_t key=0;
 if(!gh_enemy_r400_em10_model(&e->request,w(a+0x564),&model)||e->initialize.model.occurrence!=model||
  h(a+0x640)!=stamp||a[0x1650]||a[0x1651]!=stamp||w(a+0x1644)!=e->request.flags||
  w(a+0x1648)!=e->request.dependency_kind||w(a+0x164c)!=e->request.dependency_flags||
  !e->b.banks||gh_enemy_se_normalize_002cb3a8(e->b.banks,(int32_t)w(a+0x564),&key)||
  (key!=0x248&&key!=0x21d&&key!=0x22c))return 0;
 if(origin){
  const gh_actor_motion*c=m->motion_owner;const gh_object_view*r=&e->resource;
  if(!c||c->b.model!=m||c->b.work!=m->work||c->b.resource!=r->bytes||c->b.resource_bytes!=r->file_extent||
   !c->bound||!c->complete||!c->sequence_valid||c->motion.bytes!=r->bytes||c->motion.size!=r->file_extent||
   r->file_extent<0x13f8||c->motion.offset!=w(r->bytes+0x13f0)||c->sequence_offset!=w(r->bytes+0x13f4)||
   c->start_frame_bits||c->blend_frames!=10||a[0x17c3]>1||c->flags!=2u*a[0x17c3]||
   !gh_actor_motion_matches_enemy_call(e,c,2,1,0)||
   (h(a+0x2f4)!=0x6b00&&h(a+0x2f4)!=0x6c00)||a[0x2f6]!=1||a[0x2f7]||
   v->request_key!=&c->pending_sound||origin->model!=m||origin->resource!=r->bytes||origin->resource_bytes!=r->file_extent||
   origin->sequence_offset!=c->sequence_offset||origin->record_index||origin->source_bank!=1||origin->source_program!=16||
   origin->source_flags||origin->variations||memcmp(c->pending_sound.sequence_record,(const uint8_t[]){9,0,16,0,0,0,0,0,1,0,0,0},12))return 0;
 }else if(!v->registered_finite_voice&&(!v->direct_request||
  !gh_enemy_r400_recovery_sound_request(m,(const gh_motion_sound_request*)v->request_key)))return 0;
 const uint8_t*p=v->descriptor;const uint32_t flags=!v->direct_request&&key==0x21d?0x003c0085u:0x00010085u;
 const uint32_t gain=v->direct_request||key==0x21d?0x00780078u:0x007d007du;
 const unsigned program=(unsigned)v->info.program,slot=program==16?12:program==10?8:9;
 if(w(p)!=((uint32_t)program<<16|(uint16_t)v->info.bank)||w(p+4)!=(0x022b0000u+slot)||w(p+8)!=0x255u||
  w(p+12)!=0x00200000u||w(p+16)!=gain||w(p+20)!=0x005a0040u||w(p+24)!=0x0064ff38u||
  w(p+28)!=0x00030000u||w(p+32)!=flags||w(p+36)!=0x400u||w(p+40)!=0xffffu||w(p+44))return 0;
 const uint32_t offsets[3][3]={{0xd570,0xf7d0,0x11e70},{0xd2c0,0xf160,0x10bd0},{0xc3a0,0xd900,0x10c30}};
 return !sample||(w(sample)==offsets[key==0x248?0:key==0x21d?1:2][program==10?0:program==11?1:2]&&
  w(sample+4)==11025u&&w(sample+8)==0x5fcb80ffu&&!w(sample+12));
}

/* Original 25EBB0 root bank1:8, authored EM48 slot6; finite age1.
 * Validate the native death caller at birth, retain the captured resource
 * witness for pending and PCM updates after the AI moves onward. */
static int r400_death_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                            const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  unsigned native_model;
  if (origin || !e || !m->work || m->work->room != 0x400 || !m->root.bytes || m->root.size < 0x1898 ||
      !gh_enemy_r400_em10_model(&e->request, w(m->root.bytes + 0x564), &native_model) || e->request.flags ||
      e->initialize.model.occurrence != native_model || e->resource.file_extent != 3634176u ||
      m != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(m) ||
      !v->direct_request || !v->source_owner || v->part_index != -1 || v->variants != 1 ||
      v->requested_program != 8 || (v->info.program != 8 && v->info.program != 9) ||
      v->requested_bank <= 0 || v->requested_bank != v->info.bank ||
      (!v->registered_finite_voice &&
       !gh_enemy_r400_death_sound_request(m, (const gh_motion_sound_request *)v->request_key)))
    return 0;
  const uint8_t *p = v->descriptor;
  const unsigned second = v->info.program == 9;
  /* Original EM48/EM1D SES programs8/9, including the selected TXE24C. */
  const unsigned md2 = e->request.dependency_kind == 0x21d;
  const uint32_t gain = md2 ? (second ? 0x006e006eu : 0x007d007du) : (second ? 0x00690069u : 0x00730073u);
  const uint32_t bytes = md2 ? (second ? 0x6c40u : 0x53c0u) : (second ? 0x8240u : 0x6280u);
  if (w(p) != ((uint32_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
      w(p + 4) != (0x012e0006u + second) || w(p + 8) != 0x25fu || w(p + 12) != 0x00200000u ||
      w(p + 16) != gain || w(p + 20) != 0x005a0040u ||
      w(p + 24) != 0x0064ff38u || w(p + 28) || w(p + 32) != (second ? 0x00010045u : 0x00010145u) ||
      w(p + 36) != 0x400u || w(p + 40) != 0xffffu || w(p + 44))
    return 0;
  return !sample || (w(sample) == bytes && w(sample + 4) == 11025u &&
                     w(sample + 8) == 0x5fcb80ffu && !w(sample + 12));
}
