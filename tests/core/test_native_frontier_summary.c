#include "../../src/core/native_frontier_summary.h"
#include <fenv.h>
#include "../../src/core/game_hitarea_shapes.h"
/* Only game_init original MT leaves are used. Pool services must never run. */
void gh_hitarea_detach_after_pool_reset(gh_game_init_state *s){(void)s;abort();}
gh_hitarea_status gh_hitarea_pool_slot_clear_001fd580(gh_game_init_state *s,unsigned slot,uint32_t *pc){(void)s;(void)slot;(void)pc;abort();}
#define CHECK(value) do{if(!(value)){fprintf(stderr,"fixture check failed line%u\n",(unsigned)__LINE__);return 1;}}while(0)

int main(int argc,char **argv)
{
    CHECK(argc==2);
    uint8_t receiver_bytes[0x1944]={0},player_bytes[0x1690]={0},contact[0x64]={0},source_bytes[0x1980]={0};
#define PUT(target,offset,type,value) do{type v=(value);memcpy((target)+(offset),&v,sizeof(v));}while(0)
    PUT(receiver_bytes,0x2fe,uint16_t,0x202);
    PUT(receiver_bytes,0x2f4,uint32_t,0x01016900);
    PUT(receiver_bytes,0x640,uint16_t,19);
    PUT(receiver_bytes,0x564,uint32_t,0x203);
    PUT(receiver_bytes,0x54a,uint16_t,31);
    PUT(receiver_bytes,0x17bd,uint8_t,1);
    PUT(receiver_bytes,0x17bc,uint8_t,2);
    PUT(receiver_bytes,0x104,uint32_t,0xbf800000);
    PUT(receiver_bytes,0x760,uint32_t,0x3f000000);
    PUT(receiver_bytes,0x560,uint32_t,0x11223344);
    PUT(receiver_bytes,0xb0,uint32_t,0x3f800000);
    PUT(player_bytes,0x2fe,uint16_t,0x100);
    PUT(player_bytes,0x2f4,uint32_t,0x00010b00);
    PUT(player_bytes,0x640,uint16_t,999); /* This player field is NOT an enemy stamp. */
    PUT(player_bytes,0x564,uint32_t,888);
    PUT(contact,0x46,uint16_t,7);
    PUT(contact,0x4c,uint32_t,4);
    PUT(source_bytes,0x2fe,uint16_t,0x202);
    PUT(source_bytes,0x564,uint32_t,0x200);
    PUT(source_bytes,0x640,uint16_t,16);
    if(!strcmp(argv[1],"prop_source"))PUT(source_bytes,0x2fe,uint16_t,0x303);
#undef PUT
    uint8_t before_receiver[sizeof(receiver_bytes)],before_player[sizeof(player_bytes)],before_contact[sizeof(contact)],before_source[sizeof(source_bytes)];
    memcpy(before_receiver,receiver_bytes,sizeof(receiver_bytes));
    memcpy(before_player,player_bytes,sizeof(player_bytes));memcpy(before_contact,contact,sizeof(contact));
    memcpy(before_source,source_bytes,sizeof(source_bytes));
    gh_title_player_view receiver={.bytes=receiver_bytes,.size=sizeof(receiver_bytes),.alias_f0=receiver_bytes+0xb0};
    gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xb0};
    gh_title_player_view source={.bytes=source_bytes,.size=sizeof(source_bytes),.alias_f0=source_bytes+0xb0,
        .original_vtable214=!strcmp(argv[1],"prop_source")?0x423230:0x4479c8};
    gh_native_frontier_summary record={.guard="direct_player_hit.rank_or_mode",.function="direct_player_hit",
        .file="game_enemy_damage.c",.line=1463,.stage=3,.rank=1,.status=4,.frontier=0x20a7e0,
        .receiver_handle=253,.receiver_handle_known=1,.call_effect_known=1,.call_effect=0x12,
        .manager_known=1,.manager=0,.room=0x100,.work_clock=1855,.work_known=1,
        .receiver=&receiver,.source=&player,.player=&player,.contact=contact,.contact_size=sizeof(contact)};
    if(!strcmp(argv[1],"reaction"))record.guard="gh_enemy202_hit.reaction_state";
    if(!strcmp(argv[1],"escaped"))record.guard="guard\"with\\quote";
    if(!strcmp(argv[1],"short")){
        receiver.size=0x2f5;receiver.alias_f0=NULL;record.receiver_handle_known=0;
        record.work_known=0;record.contact_size=0;record.call_effect_known=record.manager_known=0;
    }
    if(!strcmp(argv[1],"unknown"))record.receiver=record.source=record.player=NULL;
    if(!strcmp(argv[1],"enemy_source")||!strcmp(argv[1],"prop_source")||!strcmp(argv[1],"short_source"))record.source=&source;
    if(!strcmp(argv[1],"short_source"))source.size=0x2ff;
    if(!strcmp(argv[1],"bad_position"))receiver.alias_f0=receiver_bytes+sizeof(receiver_bytes)-4;
    if(!strcmp(argv[1],"success"))record.frontier=0;
    if(!strcmp(argv[1],"stale"))record.status=0;
    gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);const gh_game_mt before_random=random;
    if(!strcmp(argv[1],"decision")){
        record.decision_known=1;record.random=&random;record.room_weapon_handle=7;
    }
    if(!strcmp(argv[1],"effect")){
        record.effect_call_known=1;record.effect_bank=0x58;record.effect_index=0x2b;record.effect_selector=-1;
        record.effect_scale=0x3f851eb8;record.effect_part=255;record.effect_flags=3;
        record.effect_motion_offset=1737344;record.effect_sequence_offset=1742464;
        record.effect_resource_bytes=4681920;record.effect_registered_model=record.effect_bound=record.effect_complete=record.effect_sequence_valid=record.effect_resource_same=1;
        record.decision_known=1;record.random=&random;
    }
    const int old_round=fegetround();CHECK(!fesetround(FE_UPWARD)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
    errno=123;
    gh_native_frontier_emit(&record);
    CHECK(errno==123);
    CHECK(fegetround()==FE_UPWARD&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
    CHECK(!memcmp(&random,&before_random,sizeof(random)));CHECK(!fesetround(old_round));
    CHECK(!memcmp(receiver_bytes,before_receiver,sizeof(receiver_bytes)));
    CHECK(!memcmp(player_bytes,before_player,sizeof(player_bytes)));
    CHECK(!memcmp(contact,before_contact,sizeof(contact)));
    CHECK(!memcmp(source_bytes,before_source,sizeof(source_bytes)));
    puts("PASS unchanged actor/contact bytes and errno");
    return 0;
}
