/* Typed caller-continuation fixture. Real route state is separately observed;
 * this test starts just before original24C0F0 to isolate its source gate and
 * cleanup retry. No asset bytes or gameplay checkpoint is injected at runtime. */
#include "game_enemy_move.h"
#include "game_enemy_row2.h"
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"line%d: %s\n",__LINE__,#x);exit(1);} } while(0)
static void put(uint8_t *p,uint32_t value){memcpy(p,&value,4);}
static uint32_t word(const uint8_t *p){uint32_t value;memcpy(&value,p,4);return value;}

typedef struct {
    uint16_t room,stamp,hp,phase;
    uint32_t runtime_dependency,power,flags;
    uint8_t appearance,variant,object_kind_mismatch,request_appearance,dependency_flags;
    size_t view_size;
} sample;

static void verify(sample input,uint32_t expected)
{
    gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));
    gh_game_init_state *init=calloc(1,sizeof(*init));
    gh_boot_work *work=calloc(1,sizeof(*work));
    CHECK(enemy&&init&&work);
    uint8_t actor[0x1980]={0},player_bytes[0x640]={0};
    enemy->stage=13;enemy->entry.published=1;
    enemy->entry.b.init=init;enemy->entry.b.work=work;work->room=input.room;
    enemy->b.entry=enemy->entry.b; /* Both typed companions refer to the same original owner. */
    enemy->entry.request=(gh_enemy_request){.object_kind=input.object_kind_mismatch?0x202:0x201,
        .dependency_kind=0x21a,.entry_number=0,.flags=input.flags,
        .appearance=input.request_appearance,.dependency_flags=input.dependency_flags};
    enemy->entry.object.view=(gh_title_player_view){.bytes=actor,.size=input.view_size,
        .alias_f0=actor+0xf0,.original_vtable214=0x4479c8};
    put(actor+0x564,input.runtime_dependency);put(actor+0x640,input.stamp);
    put(actor+0x548,96u|((uint32_t)input.hp<<16));put(actor+0x17b4,input.power);
    put(actor+0x2f4,0x0301u|((uint32_t)input.phase<<16)|((uint32_t)input.variant<<24));
    actor[0x1650]=input.appearance;
    /* A real required owner is deliberately absent at1C2318. The supported
     * prefix must stop there and retry without advancing RNG or charging HP. */
    put(actor+0x70c,1);
    gh_game_mt_seed_0030f2b0(&init->random,77);const gh_game_mt random_before=init->random;
    uint8_t before[sizeof(actor)];memcpy(before,actor,sizeof(actor));
    gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
    gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
    const int rounding=fegetround();
    for(unsigned retry=0;retry<3;++retry){
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,NULL,0)==GH_ACTOR_MOTION_UNSUPPORTED);
        CHECK(move.frontier==expected&&!memcmp(&random_before,&init->random,sizeof(random_before)));
        CHECK(word(actor+0x548)==(96u|((uint32_t)input.hp<<16))&&word(actor+0x17b4)==input.power);
        CHECK(fegetround()==rounding);
        if(expected==0x24c0f0)CHECK(!memcmp(before,actor,sizeof(actor)));
        else CHECK(move.state1_phase==2&&word(actor+0x70c)==1&&(word(actor+0x16d0)&0x8002u)==2);
    }
    free(work);free(init);free(enemy);
}

/* Typed continuation after the already-completed core cues. Missing actual
 * resource bounds stop before animation binding, exposing the chosen original
 * row and exactly two MT draws without supplying invented animation bytes. */
static void verify_motion_row(unsigned hp)
{
    gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));
    gh_game_init_state *init=calloc(1,sizeof(*init));
    gh_boot_work work={0};uint8_t actor[0x1980]={0},player_bytes[0x640]={0};
    CHECK(enemy&&init);work.room=0x200;enemy->stage=13;enemy->entry.published=1;
    enemy->entry.b.init=init;enemy->entry.b.work=&work;enemy->b.entry=enemy->entry.b;
    enemy->entry.request=(gh_enemy_request){.object_kind=0x201,.dependency_kind=0x21a};
    enemy->entry.object.view=(gh_title_player_view){.bytes=actor,.size=sizeof(actor),
        .alias_f0=actor+0xf0,.original_vtable214=0x4479c8};
    put(actor+0x564,0x21a);put(actor+0x548,96u|(hp<<16));
    put(actor+0x17b4,80);put(actor+0x2f4,0x0301);
    gh_game_mt_seed_0030f2b0(&init->random,77);gh_game_mt expected=init->random;
    uint32_t facing,row;CHECK(!gh_game_mt_next_0030f348(&expected,&facing));
    CHECK(!gh_game_mt_next_0030f348(&expected,&row));
    gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
    gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0,
        .pending_ai_pc=0x24f638,.state1_phase=11};
    for(unsigned retry=0;retry<3;++retry){
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,NULL,0)==GH_ACTOR_MOTION_BOUNDS);
        CHECK(move.frontier==0x24f638&&move.state1_phase==13);
        CHECK(move.reaction_resource_offset==0x1270+8u*(row%3u));
        CHECK(actor[0x17c3]==(facing&1u)&&!memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(word(actor+0x548)==(96u|(hp<<16))&&word(actor+0x17b4)==80);
    }
    free(init);free(enemy);
}

int main(void)
{
    const sample observed={.room=0x200,.hp=16,.runtime_dependency=0x21a,.power=80,.view_size=0x1980};
    const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
    for(unsigned mode=0;mode<4;++mode){
        CHECK(!fesetround(modes[mode]));
        verify(observed,0x1c2318);
        verify_motion_row(16);verify_motion_row(0);
        sample value=observed;
        value.hp=0;verify(value,0x1c2318); /* Existing dead branch stays supported. */
        value=observed;value.hp=0xffff;verify(value,0x1c2318); /* Signed-dead branch unchanged. */
        value=observed;value.room=0x102;verify(value,0x24c0f0);
        value=observed;value.stamp=11;verify(value,0x24c0f0);
        value=observed;value.runtime_dependency=0x202;verify(value,0x24c0f0);
        value=observed;value.power=79;verify(value,0x24c0f0);
        value=observed;value.appearance=1;verify(value,0x24c0f0);
        value=observed;value.variant=1;verify(value,0x24c0f0);
        value=observed;value.phase=4;verify(value,0x24c0f0);
        value=observed;value.object_kind_mismatch=1;verify(value,0x24c0f0);
        value=observed;value.request_appearance=1;verify(value,0x24c0f0);
        value=observed;value.flags=8;verify(value,0x24c0f0);
        value=observed;value.dependency_flags=1;verify(value,0x24c0f0);
        value=observed;value.view_size=0x1774;verify(value,0x24c0f0);
    }
    CHECK(!fesetround(FE_TONEAREST));
    puts("PASS live R20021A0301 cleanup/retry; dead unchanged; negative identity/power/phase/bounds; four FP modes");
    return 0;
}
