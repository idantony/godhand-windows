#include "game_enemy_motion.h"
#include "game_enemy_row2.h"
#include "game_enemy_late_boss.h"
#include <string.h>
static uint32_t word(const uint8_t*p,size_t o){uint32_t v;memcpy(&v,p+o,4);return v;}
static void put(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
void gh_enemy_start_action_00272570(uint8_t *actor)
{
 put(actor,0x16d0,word(actor,0x16d0)|0x20000000u);
}

gh_actor_motion_status gh_enemy_motion_initialize_002036b0(gh_enemy_motion*s,gh_enemy_hp*hp,const struct gh_motion_ik_globals*ik,gh_motion_effect_consumer effects,void*context){
 if(!s||!hp||hp->stage!=1||!hp->tail||!hp->tail->entry)return GH_ACTOR_MOTION_ARGUMENT;
 if(s->stage&&s->hp!=hp)return GH_ACTOR_MOTION_BUSY;
 gh_enemy_entry*e=hp->tail->entry;uint8_t*p=e->object.view.bytes;
 const int r103=gh_enemy204_is_r103_entry(&e->request,e->b.work->room);
 const int r104=gh_enemy203_is_boss_entry(&e->request,e->b.work->room);
 const int em1f_clone=gh_enemy_entry_model_is_em1f_clone(&e->initialize.model.model);
 const int r200=em1f_clone||gh_enemy_is_cem00_placement(&e->request,e->b.work->room)||
    (gh_enemy203_is_r202_entry(&e->request,e->b.work->room)&&e->request.entry_number);
 if(!r103&&!r104&&!r200&&(e->request.object_kind!=0x202||(e->request.dependency_kind!=0x20a&&!gh_enemy202_is_room_supported_profile(&e->request,e->b.work->room))))return GH_ACTOR_MOTION_ARGUMENT;
 if(!s->stage){const gh_object_view*r=&e->resource;if(!r->bytes||!r->file_extent_known||r->file_extent>r->size||r->file_extent<0xc10)return GH_ACTOR_MOTION_BOUNDS;
  size_t a,b;
  uint8_t substate,detail=0;
  if(r200){
   /* 42D4C0 chooses the dependency pair, then appearance 0 enters 20393C. */
   size_t first=0x98;
   /* Runtime aliases use the original 42D4C0 selector: 227/228 retain
    * the +98 rest pair, 229 selects the +648 pair. */
   switch(word(p,0x564)){
   case 0x213:case 0x217:
   case 0x203:case 0x216:case 0x22a:case 0x24b:
   case 0x202:case 0x229:first=0x648;break;
   case 0x218: /*42D4C0[218-202] ->203778, same828/82C pair.*/
   case 0x20a:
   case 0x20e:
   case 0x20b:
   case 0x245:
   case 0x246:
   case 0x247:
     first = 0x828;
     break; /* 42D4C0[20A-202] -> 203778 */
   case 0x21a:
   case 0x21b:
   case 0x22d:
   case 0x21c:
   case 0x21e:
   case 0x22f:
   case 0x249:
   case 0x24e:
   case 0x248:
   case 0x24c:
   case 0x21d:
   case 0x22c:
   case 0x22e:
     first = 0x10a8;
     break;
   case 0x207:
   case 0x205:case 0x206:case 0x208:first=0x1560;break; /* 203818 */
   case 0x20c:case 0x24f:first=0x1eac;break; /*42D4C0 ->203804.*/
   case 0x209:case 0x21f:first=0x3418;break; /*203840.*/
   case 0x265:first=0x3724;break; /*42D64C ->2037DC.*/
   case 0x210:first=0xfbc;break; /*203854: same MOT candidate, no SEQ.*/
   case 0x242:case 0x243:first=0x35cc;break; /*203728.*/
   case 0x225:case 0x24d:first=0x3c88;break; /*203750.*/
   case 0x252:first=0x24ec;break; /* Original203764. */
   case 0x278:first=0x1fb0;break; /* 42D4C0 ->20378C */
   }
   if(gh_enemy_stage7_is_cem00_entry(&e->request,e->b.work->room)&&word(p,0x564)==0x224)first=0x1560; /*42D548->203818.*/
   const int r700_app7 =
       (e->b.work->room == 0x700 && e->request.object_kind == 0x276 && e->request.appearance == 7 &&
        word(p, 0x564) == 0x20d && gh_enemy_stage7_is_cem00_entry(&e->request, 0x700)) ||
       (gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room) && e->request.appearance == 7 &&
        word(p, 0x564) == 0x20d);
   if(r700_app7)first=0x1eac; /*42D6DC ->203DC4:20D selects1EAC/1EB0.*/
   const int stage7=gh_enemy_stage7_is_cem00_entry(&e->request,e->b.work->room);
   if(stage7&&word(p,0x564)==0x226)first=0xfbc; /*203854.*/
   if(stage7&&e->b.work->room==0x701&&e->request.appearance==1){first=0x3fc;detail=2;} /*42D9F0 ->203A78.*/
   /* 20394C indexes the runtime dependency, then 203A20 sets detail 1.
    * Appearance 2 instead takes the independent 203C38 selector. */
   if(e->request.appearance==4){
    first=(word(p,0x564)==0x21a||word(p,0x564)==0x21e||word(p,0x564)==0x22f)?0x1418:0x40c;
    detail=1;
   }else if(e->request.appearance==2)first=0x41c;
   if(stage7&&e->request.appearance==4&&word(p,0x564)==0x224)first=0x1800; /*42D7D8 ->2039F4.*/
   if(gh_enemy_stage3_is_cem00_entry(&e->request,e->b.work->room)){
    if(e->request.appearance==1){first=0xbd8;detail=2;} /* 203A9C */
    if(e->request.appearance==5){first=word(p,0x564)==0x205?0x1560:0x1438;detail=3;} /* 203B8C/203BE0 */
   }
   /* 42D6C0[1] -> 203A40: EM01 uses the 203A6C default, detail 2.
    * Appearances 9 and 24 go to 20393C and retain the dependency pair. */
   if(e->request.object_kind==0x225&&e->request.appearance==1){first=0x3fc;detail=2;}
   if(gh_enemy_stage6_is_cem00_entry(&e->request,e->b.work->room)&&e->request.appearance==5){
    first=word(p,0x564)==0x21a?0x1438:0x3fc;detail=3; /*203B3C/default or203B8C.*/
   }
   if(gh_enemy_stage6_is_cem00_entry(&e->request,e->b.work->room)&&e->request.appearance==29)first=0x10a8; /*20415C.*/
   if(gh_enemy252_is_r302_entry(&e->request,e->b.work->room)){first=0x1418;detail=1;} /* 203978 ->203A20. */
   if(gh_enemy278_is_r303_partner(&e->request,e->b.work->room))first=0xcf8; /* 203F08. */
   /* 42D6C0[3] -> 203C58 selects C08/C0C and state 00/67. */
   const int bridge_wait = e->b.work->room == 0x608 && e->request.appearance == 3 &&
                           gh_enemy_stage6_is_cem00_entry(&e->request, 0x608);
   if (bridge_wait)
     first = 0xc08;
   if(gh_enemy214_is_r608_entry(&e->request,e->b.work->room)){
    /* 42D6C0[23] ->2040E4: explicit BE8 pair and event marker. */
    first=0xbe8;put(p,0x16d0,word(p,0x16d0)|0x400000u);
   }
   if(e->request.appearance==12){
    /* 203E6C: retain the dependency motion and authored airborne offset. */
    put(p,0x6d0,e->request.dependency_kind==0x208?0x4009db23:0xc01e147b);
    put(p,0x6d4,0x40900000);put(p,0x6d8,0xc1200000);put(p,0x6e0,0);detail=1;
   }
   if (gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room)) {
     const unsigned dep = word(p, 0x564);
     if (dep == 0x211 || (dep >= 0x270 && dep <= 0x274))
       first = 0xfbc; /*203854.*/
     if (e->request.appearance == 35)
       first = dep == 0x21c ? 0x3708 : dep == 0x22c ? 0x3710 : 0x36f0;
     if (e->request.appearance == 31) {
       static const uint32_t xyz[] = {0x40ece560, 0x40e420c5, 0x4158cd9f};
       if (!e->object.view.alias_f0)
         return GH_ACTOR_MOTION_ARGUMENT;
       memcpy(e->object.view.alias_f0, xyz, 12);
       memmove(p + 0x490, e->object.view.alias_f0, 12);
       put(p, 0x104, 0x40490fdb);
       first = 0x2fb4; /*204204..204298.*/
     }
   }
   const gh_late_boss *late=gh_late_boss_placement(&e->request,e->b.work->room);
   if(late){
    if(word(p,0x564)!=late->dependency)return GH_ACTOR_MOTION_ARGUMENT;
    first=late->first;
   }
   if(em1f_clone){first=0x3538;detail=(uint8_t)(e->request.appearance-18u);}
   /*42D6C0[34] ->20417C: initial1F70/1F74 for BOTH24F and20C,
    *independent of247218's later runtime-dependent Move selection. */
   const int r805_app34 = e->request.appearance==34 && gh_enemy_stage8_is_cem00_entry(&e->request, 0x805) && e->b.work->room == 0x805;
   if (r805_app34) {
     first = 0x1f70;
     detail = 0;
     put(p, 0x250, word(p, 0x250) | 2u);
     p[0x623] = 1;
   }
   if(stage7&&e->request.appearance==17)first=0xd78; /*203F94: NULL SEQ, state87.*/
   if(r->kind!=e->request.object_kind||r->file_extent<first+8){s->frontier=0x2036b0;return GH_ACTOR_MOTION_BOUNDS;}
   a = word(r->bytes, first);
   b = em1f_clone                              ? word(r->bytes, first + 8)
       : stage7 && e->request.appearance == 17 ? SIZE_MAX
       : stage7 && word(p, 0x564) == 0x226     ? a
                                               : word(r->bytes, first + 4);
   if(gh_enemy_stage6_is_cem00_entry(&e->request,e->b.work->room)&&word(p,0x564)==0x210)b=a; /*203864 delay-slot copies s0 to s1.*/
   if(gh_enemy_mixed_is_cem00_entry(&e->request,e->b.work->room)&&(word(p,0x564)==0x211||(word(p,0x564)>=0x270&&word(p,0x564)<=0x274)))b=a;
   substate = r805_app34 ? 0x94 : em1f_clone ? 0x8b :
       gh_enemy_mixed_is_cem00_entry(&e->request,e->b.work->room)&&e->request.appearance==31?0x97:
       gh_enemy_mixed_is_cem00_entry(&e->request,e->b.work->room)&&e->request.appearance==35?0x95:
       r700_app7                                                                                     ? 0x26
       : stage7&&e->request.appearance==17 ? 0x87
       : gh_enemy_stage6_is_cem00_entry(&e->request, e->b.work->room) && e->request.appearance == 29 ? 0x93
       : bridge_wait ? 0x67
       : late                                                    ? late->state
       : gh_enemy214_is_r608_entry(&e->request, e->b.work->room) ? 0x68
       : (gh_enemy_stage5_is_cem00_entry(&e->request, e->b.work->room) && e->request.appearance == 0x1a)
           ? 0x90
       : gh_enemy278_is_r303_partner(&e->request, e->b.work->room) ? 0x7b
       : e->b.work->room==0x403&&e->request.object_kind==0x206&&
         e->request.dependency_kind==0x21c&&e->request.appearance==16 ? 0x79
       : e->request.appearance == 6                                ? 2
       : e->request.appearance == 12                               ? 0x74
       : e->request.appearance == 14                               ? 0x7c
       : e->request.appearance == 2                                ? 0x71
                                                                   : 1; /* 203F28 or 20393C */
  }else if(r104){
   /* 2036B0 uses the 250 rest pair. Appearance zero sets selector 00/01. */
   if(r->file_extent<0x18f8){s->frontier=0x2036b0;return GH_ACTOR_MOTION_BOUNDS;}
   a=word(r->bytes,0x18f0);b=word(r->bytes,0x18f4);substate=e->request.appearance==11?0x77:1;
  }else if(r103){
   gh_enemy_initial_motion_selection selected;
   const gh_actor_model_status status=gh_enemy204_motion_select_002036b0(&e->request,r,&selected);
   if(status){
    s->frontier=e->request.entry_number<2?0x203f48:0x20393c;
    return status==GH_ACTOR_MODEL_BOUNDS?GH_ACTOR_MOTION_BOUNDS:GH_ACTOR_MOTION_UNSUPPORTED;
   }
   a=selected.motion_offset;b=selected.sequence_offset;substate=selected.substate;
  }else if(gh_enemy202_is_room_supported_profile(&e->request,e->b.work->room)){
   gh_enemy_initial_motion_selection selected;
   gh_actor_model_status status;
   uint32_t selection_pc;
   switch(e->request.appearance){
   case 1:
    selection_pc=e->request.dependency_kind==0x203?0x203a78:0x203a9c;
    status=gh_enemy202_appearance1_select_00203a9c(&e->request,r,&selected);break;
   case 0:
    selection_pc=0x20393c;status=gh_enemy202_appearance0_select_0020393c(&e->request,r,&selected);break;
   case 4:
    selection_pc=0x203a18;status=gh_enemy202_appearance4_select_00203a18(&e->request,r,&selected);break;
   case 5:
    selection_pc=0x203b3c;status=gh_enemy202_appearance5_select_00203b3c(&e->request,r,&selected);break;
   case 6:
    selection_pc=0x203c78;status=gh_enemy202_appearance6_select_00203c78(&e->request,r,&selected);break;
   case 9:
    selection_pc=0x20393c;status=gh_enemy202_appearance9_select_0020393c(&e->request,r,&selected);break;
   default:
    selection_pc=0x203c38;status=gh_enemy202_appearance2_select_00203c38(&e->request,r,&selected);break;
   }
   if(status){s->frontier=selection_pc;return status==GH_ACTOR_MODEL_BOUNDS?GH_ACTOR_MOTION_BOUNDS:GH_ACTOR_MOTION_UNSUPPORTED;}
   a=selected.motion_offset;b=selected.sequence_offset;substate=selected.substate;detail=selected.phase_detail;
  }else{
   unsigned app=e->request.appearance;
   if(app!=0&&app!=3){s->frontier=0x203918;return GH_ACTOR_MOTION_UNSUPPORTED;}
   size_t first=app==3?0xc08:0x828;
   a=word(r->bytes,first);b=word(r->bytes,first+4);substate=app==3?0x67:1;
   if(a>=r->file_extent||b>=r->file_extent)return GH_ACTOR_MOTION_BOUNDS;
  }
  put(p,0x54c,0x40a00000);p[0x2f4]=0;p[0x2f5]=substate;p[0x2f6]=0;p[0x2f7]=detail;
  if (em1f_clone) {
    /*203FB0..2040AC: all five real appearances enter8B phase2,
    * with their authored ordinal. Both current and max HP become50. */
    const uint16_t fifty = 50;
    p[0x2f6] = 2;
    memcpy(p + 0x548, &fifty, 2);
    memcpy(p + 0x54a, &fifty, 2);
    put(p, 0x16d4, word(p, 0x16d4) | 0x100002u);
    put(p, 0x4a8, word(p, 0x4a8) | 0x80000000u);
  }
  s->hp=hp;s->motion_offset=a;s->sequence_offset=b;s->stage=1;
 }
 if(s->stage==1){gh_actor_motion_bindings b={.model=&e->initialize.model.model,.resource=e->resource.bytes,.resource_bytes=e->resource.file_extent,.work=e->b.work,.effect=effects,.context=context,.ik_globals=ik};
  gh_actor_motion_status status=em1f_clone?
    gh_actor_motion_begin_parameters_002a8578(&s->motion,&b,s->motion_offset,s->sequence_offset,0x42200000u,0,0):
    gh_actor_motion_begin_002a8578(&s->motion,&b,s->motion_offset,s->sequence_offset,0);if(status){s->frontier=s->motion.frontier;return status;}s->stage=2;
 }
 /* EM6A attaches emitter C2:0C before the shared initial step. */
 if(e->request.dependency_kind==0x26a){s->frontier=0x306528;return GH_ACTOR_MOTION_UNSUPPORTED;}
 if((word(e->b.save.bytes,0x14)&0x4000000)||*e->b.scenario14)put(p,0x16d4,word(p,0x16d4)|2);
 s->frontier=0x157c18;e->frontier=s->frontier;return GH_ACTOR_MOTION_UNSUPPORTED;
}

gh_actor_motion_status gh_enemy_motion_initial_step_00204abc(gh_enemy_motion*s,float rate,gh_static_transform_policy policy,int*ended){
 if(!s||!ended||s->stage<2||!s->hp||!s->hp->tail||!s->hp->tail->entry)return GH_ACTOR_MOTION_ARGUMENT;
 gh_enemy_entry*e=s->hp->tail->entry;uint8_t*p=e->object.view.bytes;*ended=0;
 if(s->stage==2){gh_actor_motion_status status=gh_actor_motion_step_00157c18(&s->motion,rate,policy,ended,&s->frontier);if(status)return status;s->initial_ended=*ended;s->stage=3;}
 *ended=s->initial_ended;
 if(s->stage==3){if(word(p,0x1644)&0x80000){
   if(!gh_enemy203_is_r104_entry(&e->request,e->b.work->room)&&
      !gh_enemy_is_cem00_placement(&e->request,e->b.work->room)&&
      !gh_enemy_entry_model_is_em1f_clone(&e->initialize.model.model)){
    s->frontier=0x204ae8;return GH_ACTOR_MOTION_UNSUPPORTED;
   }
   gh_enemy_start_action_00272570(p);
  }
  gh_actor_model_status status=gh_actor_model_update_hierarchy_00149eb8(&e->initialize.model.model,policy);if(status){s->frontier=e->initialize.model.model.frontier;return GH_ACTOR_MOTION_UNSUPPORTED;}s->stage=4;
 }
 s->frontier=0x152a20;e->frontier=s->frontier;return GH_ACTOR_MOTION_UNSUPPORTED;
}

static gh_actor_motion_status devil_stop(gh_enemy_devil_initialize *s,uint32_t pc,
 gh_actor_motion_status status)
{
 s->owner->entry.frontier=s->frontier=pc;
 return status;
}

gh_actor_motion_status gh_enemy_devil_initial_motion_select_00204400(
 const gh_enemy_entry *e,gh_enemy_devil_motion_selection *out,uint32_t *frontier)
{
 if(!e||!out||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 *frontier=0x2042e0;
 if(!gh_enemy_entry_has_registered_transform_resource(e)||e->request.appearance||
    e->object.view.bytes[0x1650]||e->request.entry_number!=0xff||e->request.dependency_flags)
  return GH_ACTOR_MOTION_UNSUPPORTED;
 const uint32_t flags=word(e->object.view.bytes,0x1644);
 if(flags!=e->request.flags||flags!=e->transform_owner->request.flags)return GH_ACTOR_MOTION_BUSY;
 gh_enemy_devil_motion_selection selected={.row=0x1bc0,.substate=4};
 if(flags&0x400000u){selected.row=0x1d78;selected.phase=2;}
 else if(flags&0x02000000u){selected.row=0x1ce8;selected.mode=1;selected.substate=0xe;selected.sequence_or=0x200;}
 /* 2044B4 binds 1CF0 and joins 2046B4 without setting SEQ200. */
 else if(flags&0x01000000u){selected.row=0x1cf0;selected.mode=1;selected.substate=0xe;}
 const gh_object_view*r=&e->resource;
 if(r->file_extent<selected.row+8){*frontier=0x204a7c;return GH_ACTOR_MOTION_BOUNDS;}
 selected.motion_offset=word(r->bytes,selected.row);selected.sequence_offset=word(r->bytes,selected.row+4);
 gh_motion_view motion;
 if(gh_motion_open_mtb3(r->bytes,r->file_extent,selected.motion_offset,&motion)||
    selected.sequence_offset>r->file_extent||r->file_extent-selected.sequence_offset<4){
  *frontier=0x2a8578;return GH_ACTOR_MOTION_BOUNDS;
 }
 *out=selected;*frontier=0;return GH_ACTOR_MOTION_OK;
}

static int same_devil_resource(const gh_enemy_devil_initialize*s,const gh_enemy_entry*e)
{
 const gh_object_source_witness*a=&s->source,*b=&e->resource.source;
 return s->resource==e->resource.bytes&&s->resource_extent==e->resource.file_extent&&
    s->request_flags==e->request.flags&&s->request_flags==word(e->object.view.bytes,0x1644)&&
    s->request_appearance==e->request.appearance&&s->request_appearance==e->object.view.bytes[0x1650]&&
    a->owner==b->owner&&a->owner_identity==b->owner_identity&&a->generation==b->generation&&
    a->bytes==b->bytes&&a->size==b->size&&a->kind==b->kind;
}

int gh_enemy_devil_initial_resource_is_current(const gh_enemy_devil_initialize*s)
{
 if(!s||!s->owner)return 0;
 const gh_enemy_entry*e=&s->owner->entry;
 if(!gh_enemy_entry_has_registered_transform_resource(e))return 0;
 const gh_object_source_witness*a=&s->source,*b=&e->resource.source;
 return s->resource==e->resource.bytes&&s->resource_extent==e->resource.file_extent&&
  a->owner==b->owner&&a->owner_identity==b->owner_identity&&a->generation==b->generation&&
  a->bytes==b->bytes&&a->size==b->size&&a->kind==b->kind;
}

gh_actor_motion_status gh_enemy_devil_initialize_0028ebf0(gh_enemy_devil_initialize *s,
 gh_enemy_devil_entry *owner,const gh_enemy_devil_bindings *b)
{
 if(!s||!owner||!b||!b->cockpit||!b->solids||!owner->parent)
  return GH_ACTOR_MOTION_ARGUMENT;
 if(s->owner&&(s->owner!=owner||s->bindings.cockpit!=b->cockpit||
    s->bindings.solids!=b->solids||s->bindings.ik!=b->ik||
    s->bindings.sound!=b->sound||s->bindings.sound_context!=b->sound_context||
    s->bindings.rate!=b->rate))return GH_ACTOR_MOTION_BUSY;
 gh_enemy_entry *e=&owner->entry;
 if(!gh_enemy_entry_has_registered_transform_resource(e)||e->request.entry_number!=0xff||
    e->request.dependency_flags)return GH_ACTOR_MOTION_ARGUMENT;
 if(!s->owner){
  s->owner=owner;s->bindings=*b;s->resource=e->resource.bytes;
  s->resource_extent=e->resource.file_extent;s->source=e->resource.source;s->request_flags=e->request.flags;s->request_appearance=e->request.appearance;
 }
 if(!same_devil_resource(s,e))return GH_ACTOR_MOTION_BUSY;
 if(!s->stage){
  gh_actor_model_status status=gh_enemy_devil_continue_002022d0(&s->tail,owner,b->cockpit);
  if(status!=GH_ACTOR_MODEL_UNSUPPORTED||s->tail.stage!=3||s->tail.frontier!=0x202b88)
   return devil_stop(s,s->tail.frontier?s->tail.frontier:0x28ebf0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->stage=1;
 }
 uint8_t *p=e->object.view.bytes;
 if(s->stage==1){
  gh_actor_model_status status=gh_enemy_hp_initialize_00202b88(
      &s->hp,&s->tail,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE);
  if(status!=GH_ACTOR_MODEL_UNSUPPORTED||s->hp.stage!=1||s->hp.frontier!=0x2036b0)
   return devil_stop(s,s->hp.frontier?s->hp.frontier:0x202b88,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p,0x54c,0x40a00000);
  /* Original2042E0..F8, before appearance/flags and CORE05. */
  put(p,0x16d4,word(p,0x16d4)|0x00100000u);
  if(e->request.appearance||p[0x1650])return devil_stop(s,0x2042e8,GH_ACTOR_MOTION_UNSUPPORTED);
  s->cue=(gh_motion_sound_request){.model=&e->initialize.model.model,
      .actor=&e->object.view,.bank=0,.program=5};
  s->stage=2;
 }
 if(s->stage==2){
  if(!b->sound)return devil_stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
  uint32_t handle,pc=0;
  gh_actor_motion_status status=b->sound(b->sound_context,&s->cue,&handle,&pc);
  if(status)return devil_stop(s,pc?pc:0x2cba48,status);
  s->stage=3;
 }
 if(s->stage==3){
  uint32_t pc=0;
  if(gh_collision_solid_set_enabled_001351d8(b->solids,&e->object.view,0,&pc))
   return devil_stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
  /* 26EB00 starts the original opacity ramp. */
  put(p,0x54c,0x41700000);put(p,0x24c,0);put(p,0x1704,0x3f800000);
  put(p,0x250,word(p,0x250)|0x10u);
  s->stage=6;
 }
 if(s->stage==6){
  uint32_t pc=0;
  gh_actor_motion_status status=gh_enemy_devil_initial_motion_select_00204400(e,&s->selected,&pc);
  if(status)return devil_stop(s,pc?pc:0x204400,status);
  if(s->selected.sequence_or){uint16_t seq;memcpy(&seq,p+0x3ac,2);seq|=s->selected.sequence_or;memcpy(p+0x3ac,&seq,2);}
  /* 204498 and 2044D8 commit 1/0E after the original begin returns. Other
   * selected arms write0/04 before begin, matching204414 and2044EC. */
  if(!s->selected.mode){p[0x2f4]=0;p[0x2f5]=s->selected.substate;p[0x2f6]=s->selected.phase;p[0x2f7]=0;}
  s->stage=4;
 }
 if(s->stage==4){
  const gh_object_view *r=&e->resource;
  if(!r->bytes||!r->file_extent_known||r->file_extent>r->size||r->file_extent<s->selected.row+8)
   return devil_stop(s,0x2036b0,GH_ACTOR_MOTION_BOUNDS);
  gh_enemy_motion *m=&s->motion;
  gh_actor_motion_bindings bind={.model=&e->initialize.model.model,.resource=r->bytes,
      .resource_bytes=r->file_extent,.work=e->b.work,.ik_globals=b->ik,
      .sound=b->sound,.sound_context=b->sound_context};
  m->motion_offset=s->selected.motion_offset;m->sequence_offset=s->selected.sequence_offset;
  gh_actor_motion_status status=gh_actor_motion_begin_002a8578(
      &m->motion,&bind,m->motion_offset,m->sequence_offset,0);
  if(status)return devil_stop(s,m->motion.frontier?m->motion.frontier:0x2a8578,status);
  m->hp=&s->hp;m->stage=2;
  if(s->selected.mode){p[0x2f4]=s->selected.mode;p[0x2f5]=s->selected.substate;p[0x2f6]=s->selected.phase;p[0x2f7]=0;}
  if((word(e->b.save.bytes,0x14)&0x4000000)||*e->b.scenario14)
   put(p,0x16d4,word(p,0x16d4)|2u);
  s->stage=5;
 }
 int ended;
 gh_actor_motion_status status=gh_enemy_motion_initial_step_00204abc(
     &s->motion,b->rate,e->b.policy,&ended);
 return devil_stop(s,s->motion.frontier?s->motion.frontier:0x157c18,status);
}
