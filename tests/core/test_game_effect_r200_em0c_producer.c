#include "game_enemy_move.h"
#include "game_enemy_manager.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_ik.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
#define GH_R200_CHECK C
#include "test_r200_entry_fixture.h"
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static gh_actor_motion_status release_effect(void*context,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*pc){
 unsigned slot;gh_effect_status e=gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot);
 return !e?GH_ACTOR_MOTION_OK:e==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}
#include "game_enemy_row2.h"
/* Both R301 ambushers have EM70 bodies with EM0C behavior. The
 * shared bank must survive the first release and disappear on the last. */
static void shared_em70_bank(gh_disc *disc, gh_game_effects *effects)
{
  size_t size = 0;
  uint8_t *data = gh_test_r200_asset(disc, "em/em70.dat", &size);
  gh_object_view view = {
      .bytes = data, .size = size, .kind = 0x270, .file_extent_known = 1, .file_extent = size};
  gh_bundle_entry member;
  C(!gh_enemy_resource_directory_entry(&view, 0x1ea8, "EFF", &member));
  gh_effect_view bank = {member.bytes, member.size};
  gh_enemy_initialize *pair = calloc(2, sizeof(*pair));
  C(pair && !effects->emd_tables[0x64].bytes);
  for (unsigned i = 0; i < 2; i++) {
    pair[i].request = (gh_enemy_request){.object_kind = 0x270,
                                         .dependency_kind = 0x20c,
                                         .appearance = 6,
                                         .entry_number = (uint8_t)(5 + i),
                                         .flags = 0x50100000u};
    pair[i].effects = effects;
    C(!gh_game_effects_register_20c_00305758(effects, bank));
    pair[i].effect_bank = bank;
  }
  const uint8_t *emd = effects->emd_tables[0x64].bytes;
  C(emd && !gh_enemy204_release_effect_bank_00305778(pair));
  C(!pair[0].effect_bank.bytes && pair[1].effect_bank.bytes == bank.bytes);
  C(!gh_enemy204_release_effect_bank_00305778(pair) && effects->emd_tables[0x64].bytes == emd);
  C(!gh_enemy204_release_effect_bank_00305778(pair + 1));
  C(!effects->emd_tables[0x64].bytes && !pair[1].effect_bank.bytes);
  free(pair);
  free(data);
}
static void run(gh_disc*d,unsigned row,unsigned delta){
 /* Same canonical prefix pattern as the original EM0C near/attack fixture:
  * retire the ordinary fixture prefix, then really register bank64 BEFORE
  * constructing the actual occurrence2 EM0C model. */
 gh_test_r200_entry*f=gh_test_r200_entry_create(d,1);C(!gh_enemy_entry_abort_prefix(f->entry));
 size_t cn,ri;gh_disc_entry room_info;C(!gh_disc_find(d,"st2/r200.dat",&ri)&&!gh_disc_entry_at(d,ri,&room_info));
 gh_bundle room;C(!gh_bundle_open(f->room_data,(size_t)room_info.size,&room));
 uint8_t*core=gh_test_r200_asset(d,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects*effects=calloc(1,sizeof(*effects));C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 if(row==0x1ef0&&delta==4)shared_em70_bank(d,effects);
 uint32_t flags=w(f->room.active+12+12*24+8);C(!gh_enemy_set_data_flags_00295498(&f->room,12,flags&0x7fffffffu));
 f->bindings.effects=effects;int spawn;int16_t vitality;uint32_t frontier;
 C(!gh_enemy_request_from_room_00294ca0(&f->room,12,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&f->request,&spawn,&vitality,&frontier)&&spawn);
 C(f->request.dependency_kind==0x20c&&f->request.entry_number==12&&!f->request.flags&&!f->request.dependency_flags);
 int original;C(gh_enemy_entry_002905d0(f->entry,&f->bindings,&f->request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&f->entry->frontier==0x28ebf0);
 gh_actor_model*m=&f->entry->initialize.model.model;uint8_t*actor=m->root.bytes;
 C(gh_enemy_entry_model_is_r200(m)&&f->entry->initialize.model.occurrence==2&&m->part_count>31&&f->entry->initialize.effect_bank.bytes);
 size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060};
 gh_effect_create_bindings cb={.storage=storage,.work=&f->work,.random=&f->init->random,.model=m};
 const gh_object_view*resource=&f->entry->resource;
 gh_actor_motion_bindings mb={.model=m,.resource=resource->bytes,.resource_bytes=resource->file_extent,.work=&f->work,.effect=release_effect,.context=&storage,.ik_globals=&ik};
 int special;C(!gh_enemy_manager_step_rates_00290250(f->init,1,&special));
 gh_actor_motion current={0};C(!gh_actor_motion_begin_002a8578(&current,&mb,w(mb.resource+0x1eac),w(mb.resource+0x1eb0),0));
 C(!gh_actor_motion_sequence_002c7fd0(&current,1,GH_STATIC_BINARY32_REFERENCE,&frontier));
 gh_actor_motion_call open={0};C(!gh_actor_motion_call_open_parameters_002a8578(&open,&current,&mb,w(mb.resource+row),w(mb.resource+row+delta),0,10,0,1));
 C(!gh_actor_motion_call_step_002a8578(&open)&&open.complete);
 /* Actual four SEQs all queue at frame0; their first sounds are at>=10. */
 C(!gh_actor_motion_sequence_002c7fd0(&current,1,GH_STATIC_BINARY32_REFERENCE,&frontier));
 const unsigned member=row==0x1ef0?(delta==4?0x68:0x69):(delta==4?0x6a:0x6b);
 C((w(actor+0x3ac)>>16)==1&&actor[0x3b0]==0x58&&actor[0x3b1]==member&&!w(actor+0x3b4)&&actor[0x3b8]==0xff&&actor[0x3b9]==7);
 gh_enemy202_move producer={.runtime={.entry=f->entry,.motion=&current},.impact_bindings=cb};producer.reaction_resource_offset=0xffff;
 gh_game_mt before=f->init->random;
 unsigned occurrence=f->entry->initialize.model.occurrence;f->entry->initialize.model.occurrence=0;
 C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&producer.frontier==0x14fb48);f->entry->initialize.model.occurrence=occurrence;
 uint8_t queue_flags=actor[0x3b9];actor[0x3b9]=3;
 C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&producer.frontier==0x14fb48);actor[0x3b9]=queue_flags;
 C(!w(emit+0x26000)&&!memcmp(&before,&f->init->random,sizeof(before)));
 gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0x58,member,&est)&&est.bytes&&w(est.bytes+4)==3);
 gh_game_mt expected=before;
 for(unsigned i=0;i<3;i++)if(!est.bytes[16+i*0x2f0+0x28e]){uint32_t ignored;C(!gh_game_mt_next_0030f348(&expected,&ignored));}
 put(actor+0x2f4,0xff011500);C(!gh_enemy_sequence_effects_0014fb48(&producer)&&producer.death_effect_create.complete&&producer.death_effect_create.row==3);
 C(!memcmp(&expected,&f->init->random,sizeof(expected)));
 for(unsigned i=0;i<3;i++){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v)&&v.initialized&&gh_effect_r200_attack_emitter_is_bound(effects,&v));
  C(v.record.bytes==est.bytes+16+i*0x2f0&&v.model==m&&v.part==m->parts+(i<2?31:10)&&v.record.bytes[0x133]==(i<2?0x24:0x12));
  gh_effect_emitter_view bad=v;bad.serial++;C(!gh_effect_r200_attack_emitter_is_bound(effects,&bad));
  bad=v;bad.part=m->parts+(i<2?30:9);C(!gh_effect_r200_attack_emitter_is_bound(effects,&bad));
  uint8_t copied[0x2f0];memcpy(copied,v.record.bytes,sizeof(copied));bad=v;bad.record.bytes=copied;C(!gh_effect_r200_attack_emitter_is_bound(effects,&bad));
 }
 const unsigned variants[]={0,1,255};uint32_t mask=w(emit+0x26000);
 for(unsigned i=0;i<3;i++){put(actor+0x2f4,0x00011500u|(variants[i]<<24));C(!gh_enemy_sequence_effects_0014fb48(&producer)&&w(emit+0x26000)==mask&&!memcmp(&expected,&f->init->random,sizeof(expected)));}
 int borrowed;C(!gh_effect_create_actor_has_live_refs(effects,&f->entry->object.view,&borrowed)&&borrowed);
 /* This isolated producer test does NOT run or acknowledge ESP24 Init/Move.
  * Its separate provider owns that strict frontier and runtime lifecycle.
  * Stop fixture consumers and abort the entire native effect owner before
  * freeing its still-borrowed model; raw masks are not runtime cleanup proof. */
 gh_effect_create_forget_on_owner_destroy(effects);gh_test_r200_entry_destroy(f);
 free(effects);free(esp);free(emit);free(core);free(elf);
 printf("PASS EM0C row%04X+%u CORE58:%02X actualSEQ producer and3original emitters/occ2/registeredrows; ESP24 execution is separate\n",row,delta,member);
}
int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));for(unsigned row=0x1ef0;row<=0x1f00;row+=0x10)for(unsigned delta=4;delta<=8;delta+=4)run(d,row,delta);gh_disc_close(d);return 0;}
