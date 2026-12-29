#include "game_enemy_row2.h"
#include "game_enemy_placement_flags.h"
#include "game_enemy_late_boss.h"
#include "game_enemy_r704.h"
#include <string.h>

/* 2600E0 retains resource 220 but submits dependency 221 at rank five. */
int gh_enemy221_transform_profile(uint16_t room,uint32_t flags)
{
    return room==0x101&&(flags==0x01000000u||flags==0x02000000u);
}

int gh_enemy220_transform_request(const gh_enemy_request *r,uint16_t room)
{
  return r && r->object_kind == 0x220 && r->entry_number == 0xff && !r->appearance &&
         !r->dependency_flags &&
         (r->dependency_kind == 0x220 ||
          (r->dependency_kind == 0x221 && gh_enemy221_transform_profile(room, r->flags)) ||
          /* R200, R301 and R504 use native 25E790 -> 25FE30 with caller flags 0 and retain
           *the original260054 modulo3 dependency on resource220. */
          ((room == 0x200 || room == 0x301 || room == 0x504 || room == 0x804) && !r->flags &&
           (r->dependency_kind == 0x221 || r->dependency_kind == 0x222)) ||
          /* 260054 uses the same three-way draw for R701 wall landings.
           * The child still owns resource 220 for all three dependencies. */
          ((room == 0x804 || room == 0x701 || room == 0x605 || room == 0x600) &&
           (r->dependency_kind == 0x221 || r->dependency_kind == 0x222) &&
           (r->flags == 0x01000000u || r->flags == 0x02000000u)));
}

/*260890 builds this exact dynamic SET_EM_DATA, outside RoomSave. */
int gh_enemy_em1f_clone_request(const gh_enemy_request *r, uint16_t room)
{
  return r && room == 0x703 && r->object_kind == 0x21f && r->dependency_kind == 0x21f &&
         r->flags == 0x040c0000u && !r->dependency_flags && r->entry_number == 0xff &&
         r->appearance >= 18 && r->appearance <= 22;
}

/* The matched 213EA8 dependency switch returns adjacent motion and sequence words. */
size_t gh_enemy_chase_motion_row_00213ea8(uint32_t dependency)
{
    switch(dependency){
    case 0x202: case 0x203: case 0x213: case 0x216: case 0x217:
    case 0x229: case 0x22a: case 0x24b:
        return 0x658;
    case 0x242: case 0x243: case 0x244:
        return 0x35dc;
    case 0x256: case 0x27e:
        return 0x25e4;
    case 0x214: case 0x215: case 0x21a: case 0x21b: case 0x21c:
    case 0x21d: case 0x21e: case 0x22c: case 0x22d: case 0x22e:
    case 0x22f: case 0x248: case 0x249: case 0x24c: case 0x24e:
    case 0x252: case 0x25a:
        return 0x10b8;
    case 0x225: case 0x24d:
        return 0x3c98;
    case 0x20a: case 0x20b: case 0x20d: case 0x20e: case 0x218:
    case 0x245: case 0x246: case 0x247:
        return 0x838;
    case 0x278: case 0x279:
        return 0x1fc0;
    case 0x20c: case 0x24f:
        return 0x1ebc;
    case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
        return 0x1570;
    case 0x241:
        return 0x3a10;
    case 0x209: case 0x21f:
        return 0x3428;
    case 0x250: case 0x251:
        return 0x1900;
    case 0x260:
        return 0x3048;
    case 0x264:
        return 0x326c;
    case 0x265:
        return 0x3724;
    case 0x26a:
        return 0x3d34;
    case 0x20f: case 0x210: case 0x211: case 0x226: case 0x270:
    case 0x271: case 0x272: case 0x273: case 0x274:
        return 0xd08;
    case 0x220: case 0x221: case 0x222:
        return 0x1c00;
    case 0x223:
        return 0x2d6c;
    case 0x275: case 0x276:
        return 0x2284;
    default: return 0xb8;
    }
}

int gh_enemy202_is_row2_profile(const gh_enemy_request *request)
{
    return request && request->object_kind==0x202 && request->dependency_kind==0x200 &&
        request->appearance==2 && request->flags==0x04000000u && !request->dependency_flags;
}

int gh_enemy202_is_r100_appearance2_profile(const gh_enemy_request *request)
{
    return request && request->object_kind==0x202 &&
        (request->dependency_kind==0x200 || request->dependency_kind==0x202 ||
         request->dependency_kind==0x203) &&
        request->appearance==2 && request->flags==0x04000000u && !request->dependency_flags;
}

static int is_r100_appearance5_profile(const gh_enemy_request *request)
{
    if(!request||request->object_kind!=0x202||request->appearance!=5||request->dependency_flags)
        return 0;
    if(request->dependency_kind==0x200)
        return (request->entry_number==8 && request->flags==0x48800000u) ||
            (request->entry_number==10 && request->flags==0x04000000u);
    return request->dependency_kind==0x203 && request->entry_number==11 &&
        request->flags==0x04000000u;
}

static int is_r100_appearance9_profile(const gh_enemy_request *request)
{
    return request && request->object_kind==0x202 && request->dependency_kind==0x202 &&
        request->entry_number==18 && request->appearance==9 && request->flags==0x14000004u &&
        !request->dependency_flags;
}

static int is_r100_appearance0_profile(const gh_enemy_request *request)
{
    if(!request||request->object_kind!=0x202||request->appearance||request->dependency_flags)return 0;
    if(request->entry_number==2)
        return request->dependency_kind==0x203&&request->flags==0x04000001u;
    if(request->entry_number==16)
        return request->dependency_kind==0x202&&request->flags==0x04000002u;
    return request->flags==0x04000000u &&
        (((request->entry_number==19||request->entry_number==25||request->entry_number==26||request->entry_number==30) && request->dependency_kind==0x203) ||
         ((request->entry_number==20||request->entry_number==23||request->entry_number==27||request->entry_number==28||request->entry_number==31) && request->dependency_kind==0x200) ||
         ((request->entry_number==24||request->entry_number==29||request->entry_number==32) && request->dependency_kind==0x202));
}

static int is_r100_appearance1_profile(const gh_enemy_request *request)
{
    return request&&request->object_kind==0x202&&request->dependency_kind==0x20a&&
        request->entry_number==13&&request->appearance==1&&request->flags==0x08000000u&&
        !request->dependency_flags;
}

static int is_r100_appearance4_profile(const gh_enemy_request *request)
{
    return request&&request->object_kind==0x202&&request->dependency_kind==0x200&&
        request->entry_number==17&&request->appearance==4&&request->flags==0x04000000u&&
        !request->dependency_flags;
}

int gh_enemy202_is_r100_supported_profile(const gh_enemy_request *request)
{
    return is_r100_appearance1_profile(request)||is_r100_appearance4_profile(request)||gh_enemy202_is_r100_appearance2_profile(request)||is_r100_appearance5_profile(request)||
        is_r100_appearance9_profile(request)||is_r100_appearance0_profile(request);
}

static int is_r105_first_appearance0_profile(const gh_enemy_request *request)
{
    if(!request||request->object_kind!=0x202||request->appearance||request->flags)
        return 0;
    switch(request->entry_number){
    case 0:return request->dependency_kind==0x200&&!request->dependency_flags;
    case 1:return request->dependency_kind==0x203&&!request->dependency_flags;
    case 2:return request->dependency_kind==0x200&&request->dependency_flags==1;
    default:return 0;
    }
}

static int is_r105_battle_profile(const gh_enemy_request *request)
{
    /* REL0C08/0C14 clear the original hidden bit when activating these EMS rows. */
    return request&&request->object_kind==0x202&&!request->appearance&&!request->dependency_flags&&
        request->flags==0x50100000u&&((request->entry_number==7&&request->dependency_kind==0x200)||
        (request->entry_number==8&&request->dependency_kind==0x202));
}

static int is_r105_appearance1_profile(const gh_enemy_request *request)
{
    return request&&request->object_kind==0x202&&request->dependency_kind==0x203&&
        request->entry_number==6&&request->appearance==1&&!request->flags&&!request->dependency_flags;
}

static int is_r101_appearance1_profile(const gh_enemy_request *request)
{
    return request&&request->object_kind==0x202&&request->appearance==1&&!request->dependency_flags&&
        ((!request->entry_number&&request->dependency_kind==0x203&&!request->flags)||
         (request->entry_number==7&&request->dependency_kind==0x20a&&request->flags==0x08000000u));
}

static int is_r101_appearance4_profile(const gh_enemy_request *request)
{
    if(!request||request->object_kind!=0x202||request->appearance!=4||request->flags)
        return 0;
    switch(request->entry_number){
    case 5:return request->dependency_kind==0x202&&!request->dependency_flags;
    case 9:case 10:case 11:return request->dependency_kind==0x200&&request->dependency_flags==1;
    case 12:return request->dependency_kind==0x200&&!request->dependency_flags;
    default:return 0;
    }
}

/* The original2022D0/208268/20393C constructor depends on this plain
 * unarmed request, not its room or stamp. EM00's df1 texture exchange is
 * the already supported original227 model; EM03 df1 remains unsupported. */
static int is_default_appearance0_profile(const gh_enemy_request *request)
{
 return request&&request->object_kind==0x202&&!request->appearance&&!request->flags&&
    request->entry_number<64&&
    ((request->dependency_kind==0x200&&request->dependency_flags<=1)||
     (request->dependency_kind==0x203&&!request->dependency_flags));
}

static int is_r101_appearance0_profile(const gh_enemy_request *request)
{
    return request&&request->object_kind==0x202&&!request->appearance&&!request->dependency_flags&&
        ((request->entry_number==13&&request->dependency_kind==0x203&&request->flags==1)||
         (request->entry_number==15&&request->dependency_kind==0x200&&!request->flags));
}

static uint16_t r101_arena_dependency(unsigned stamp)
{
    static const uint16_t dependency[]={
        0x200,0x200,0x200,0x200,0x20f,0x20f,0x20f,0x20f,
        0x200,0x200,0x203,0x20a,0x20f,0x20f,0x20f,0x20f,0x200,0x202,0x203,
    };
    return stamp>=0x16&&stamp-0x16<sizeof(dependency)/sizeof(*dependency)
        ?dependency[stamp-0x16]:0;
}

/* The two sets of four MD3 placements use the same authored bank,
 * motion and effect rows. Never assume the first pair is the whole set. */
int gh_enemy202_is_r101_em0f_stamp(unsigned stamp)
{
    return r101_arena_dependency(stamp)==0x20f;
}

/* All three wave-four EMS rows request EM00 with equipment.
 * The high-level placement also enters the runtime EM27 group. */
int gh_enemy202_is_r101_wave4_stamp(unsigned stamp)
{
    return stamp==0x1e||stamp==0x1f||stamp==0x26;
}

int gh_enemy202_is_r101_em0f_defeat(const gh_title_player_view *actor)
{
    if(!actor||!actor->bytes||actor->size<0x17b8||actor->original_vtable214!=0x4479c8)return 0;
    const uint8_t *p=actor->bytes;
    uint16_t kind,stamp,hp;
    uint32_t dependency,prior,power;
    memcpy(&kind,p+0x2fe,2);memcpy(&stamp,p+0x640,2);memcpy(&hp,p+0x54a,2);
    memcpy(&dependency,p+0x564,4);memcpy(&prior,p+0x17ac,4);memcpy(&power,p+0x17b4,4);
    return kind==0x202&&dependency==0x20f&&p[0x1650]==6&&!hp&&
        gh_enemy202_is_r101_em0f_stamp(stamp)&&(power==50||(power==12&&prior<=12)||
        (power==3&&prior>0&&prior<=3));
}

static int is_r101_arena_appearance6_profile(const gh_enemy_request *request)
{
    if(!request||request->object_kind!=0x202||request->appearance!=6||request->flags)
        return 0;
    const unsigned stamp=request->entry_number;
    const uint16_t expected=r101_arena_dependency(stamp);
    const unsigned equipment=gh_enemy202_is_r101_wave4_stamp(stamp);
    return expected&&request->dependency_kind==expected&&request->dependency_flags==equipment;
}

static int is_r102_mount_stamp(const gh_enemy_request *request)
{
    static const uint16_t dependency[]={0x202,0x200,0x203};
    return request&&request->object_kind==0x202&&request->entry_number>=0x20&&
        request->entry_number<=0x22&&request->dependency_kind==dependency[request->entry_number-0x20]&&
        !request->flags&&!request->dependency_flags;
}

/* 203C78 selects ordinary unarmed pairs from dependency564 alone.
 * 203DAC binds {0,2,0,0}; RoomSave stamps do not change the constructor.
 * R100 REL1318 retains placement bit04000000 on this same family.
 * Equipment, MD3 and all other feature bits keep their existing domains. */
static int is_default_appearance6_profile(const gh_enemy_request *request)
{
  return request && request->object_kind == 0x202 && request->appearance == 6 &&
         request->entry_number < 64 && !request->dependency_flags &&
         (request->flags == 0 || request->flags == 0x04000000u) &&
         (request->dependency_kind == 0x200 || request->dependency_kind == 0x202 ||
          request->dependency_kind == 0x203 || request->dependency_kind == 0x20a);
}

static int is_r102_appearance0_profile(const gh_enemy_request *request)
{
    if (!request || request->object_kind != 0x202 || request->appearance)
        return 0;

    switch (request->entry_number) {
    case 4: return request->dependency_kind == 0x200 && !request->flags &&
                   request->dependency_flags == 1;
    case 7: return request->dependency_kind == 0x200 && !request->flags &&
                   !request->dependency_flags;
    case 8: return request->dependency_kind == 0x203 && !request->flags &&
                   !request->dependency_flags;
    case 16: return request->dependency_kind == 0x200 && request->flags == 0x10000000u &&
                    !request->dependency_flags;
    /* Both R102 route tasks call 295498(stamp 12h, 0). A later
     * 294CA0 reads the saved flags, not the initial EMS flags. */
    case 18: return request->dependency_kind == 0x20f &&
                    (request->flags == 0x10000000u || !request->flags) &&
                    !request->dependency_flags;
    case 23:
    case 0x19: return request->dependency_kind == 0x202 && !request->flags &&
                      !request->dependency_flags;
    case 0x1a: return request->dependency_kind == 0x203 && !request->flags &&
                      !request->dependency_flags;
    default: return is_r102_mount_stamp(request);
    }
}

static int is_r102_appearance1_profile(const gh_enemy_request *request)
{
    return request && request->object_kind == 0x202 &&
        request->dependency_kind == 0x200 && request->entry_number == 3 &&
        request->appearance == 1 && !request->flags && !request->dependency_flags;
}

static int is_r102_appearance2_profile(const gh_enemy_request *request)
{
    return request && request->object_kind == 0x202 &&
        request->dependency_kind == 0x200 && request->entry_number == 15 &&
        request->appearance == 2 && !request->flags && request->dependency_flags == 1;
}

static int is_r102_appearance5_profile(const gh_enemy_request *request)
{
    if (!request || request->object_kind != 0x202 || request->appearance != 5 ||
        request->dependency_flags)
        return 0;
    return (request->dependency_kind == 0x20a && request->entry_number == 2 &&
            request->flags == 0x10000000u) ||
           (request->dependency_kind == 0x200 && request->entry_number == 11 &&
            !request->flags);
}

static int is_r102_appearance9_profile(const gh_enemy_request *request)
{
    return request && request->object_kind == 0x202 && request->dependency_kind == 0x200 &&
        request->entry_number == 0x0a && request->appearance == 9 &&
        request->flags == 0x10000001u && !request->dependency_flags;
}

int gh_enemy202_is_room_supported_profile(const gh_enemy_request *request,uint16_t room)
{
    return is_default_appearance0_profile(request)||is_default_appearance6_profile(request)||
        gh_enemy202_is_r100_supported_profile(request)||
        (room==0x105&&(is_r105_first_appearance0_profile(request)||is_r105_appearance1_profile(request)||
                       is_r105_battle_profile(request)))||
        (room==0x101&&(is_r101_appearance1_profile(request)||is_r101_appearance4_profile(request)||
                       is_r101_appearance0_profile(request)||is_r101_arena_appearance6_profile(request)))||
        (room==0x102&&(is_r102_appearance0_profile(request)||is_r102_appearance1_profile(request)||
                       is_r102_appearance2_profile(request)||is_r102_appearance5_profile(request)||
                       is_r102_appearance9_profile(request)));
}

/* Original R104 EMS stamp zero, activated by EV05 release. */
int gh_enemy201_is_r200_entry(const gh_enemy_request *request,uint16_t room)
{
    if(!request||room!=0x200||request->object_kind!=0x201||request->appearance)
        return 0;
    /* Authenticated initial and REL0830 placements. Original REL tasks
     * retain activation order and save-flag branches. */
    static const struct {
        uint8_t stamp;
        uint16_t dependency;
        uint32_t flags;
        uint8_t dependency_flags;
    } rows[]={
        {0x00,0x21a,0,0},{0x01,0x202,0,0},{0x02,0x200,0,0},
        {0x04,0x202,0,0},{0x06,0x201,0x40000000,0},{0x07,0x201,0x40000000,0},
        {0x08,0x21a,0x40000008,0},{0x09,0x21a,0x40000000,0},
        {0x0b,0x201,0x40000000,1},{0x0c,0x20c,0,0},{0x0d,0x201,0,0},
        {0x0e,0x200,0x0,0},
        {0x0f,0x21a,0x0,0},
        {0x10,0x21a,0x8,0},
        {0x11,0x202,0x10,1},
        {0x12,0x202,0x0,0},
        {0x13,0x202,0x0,0},
        {0x14,0x202,0x0,0},
        {0x15,0x200,0x40000000,1},
        {0x16,0x21a,0x40000000,0},
    };
    for(unsigned i=0;i<sizeof(rows)/sizeof(rows[0]);++i)
        if(request->entry_number==rows[i].stamp)
            return request->dependency_kind==rows[i].dependency&&
                request->flags==rows[i].flags&&request->dependency_flags==rows[i].dependency_flags;
    return 0;
}

/* R204 EMS, after the original SetEm clears only the deferred bit.
 * Positions remain SetEm inputs; this authenticates the class/configuration,
 * without adding a second actor implementation or admitting other rooms. */
int gh_enemy205_is_r204_entry(const gh_enemy_request *request,uint16_t room)
{
 if(!request||room!=0x204||request->object_kind!=0x205||request->appearance)return 0;
 static const struct {uint8_t stamp;uint16_t dependency;uint32_t flags,dependency_flags;} rows[]={
  {0x00,0x202,0x44000020u,0},
  {0x01,0x21a,0x44000008u,0},
  {0x03,0x200,0x54000020u,0},
  {0x04,0x200,0x54000020u,0},
  {0x05,0x20a,0x44000000u,1},
  {0x06,0x200,0x44000000u,0},
  {0x07,0x20c,0x54000000u,0},
  {0x08,0x200,0x44000000u,0},
  {0x09,0x200,0x44000000u,0},
  {0x0a,0x200,0x44000000u,0},
  {0x0b,0x200,0x44000000u,0},
  {0x0c,0x200,0x04000000u,1},
 };
 for(unsigned i=0;i<sizeof(rows)/sizeof(rows[0]);++i)
  if(request->entry_number==rows[i].stamp)
    return request->dependency_kind == rows[i].dependency &&
           /* Original2736F8 commits this same mask to the live room EMS row.
       * A later SetEm/checkpoint may recreate the already-consumed placement. */
           gh_enemy_placement_flags_match(rows[i].flags, request->flags) &&
           request->dependency_flags == rows[i].dependency_flags;
 return 0;
}

/* Original R303 EMS0 uses3130E0/2022D0, with native EM78 selectors. */
int gh_enemy252_is_r302_entry(const gh_enemy_request *r,uint16_t room)
{
 return room==0x302&&r&&r->object_kind==0x252&&r->dependency_kind==0x252&&
  !r->appearance&&!r->entry_number&&r->flags==0x40080000u&&!r->dependency_flags;
}

/* R302 REL688 ->SetEm1/2 after the original A00 camera. Source EMS
 * flags88000000/84000008 lose only the deferred bit at2952D0; preserve
 * app6 and DF1 so the real MD1/MD2 and TXE22B/22F are selected. */
int gh_enemy252_is_r302_reinforcement(const gh_enemy_request *r, uint16_t room)
{
  if (!r || room != 0x302 || r->object_kind != 0x252 || r->appearance != 6 || r->dependency_flags != 1)
    return 0;
  return (r->entry_number == 1 && r->dependency_kind == 0x204 && r->flags == 0x08000000u) ||
         (r->entry_number == 2 && r->dependency_kind == 0x21e && r->flags == 0x04000008u);
}

/* Original REL644 SetEm clears only the deferred80000000 bit. */
int gh_enemy278_is_r303_partner(const gh_enemy_request *r,uint16_t room)
{
 return room==0x303&&r&&r->object_kind==0x278&&r->dependency_kind==0x20f&&
  r->entry_number==1&&r->appearance==13&&r->flags==0x44000000u&&!r->dependency_flags;
}

int gh_enemy278_is_r303_entry(const gh_enemy_request *r,uint16_t room)
{
 return room==0x303&&r&&r->object_kind==0x278&&r->dependency_kind==0x278&&
  !r->entry_number&&!r->appearance&&!r->flags&&!r->dependency_flags;
}

int gh_enemy_stage3_is_cem00_entry(const gh_enemy_request *request,uint16_t room)
{
 if(!request||request->object_kind!=0x20b)return 0;
 /* The original SetEm consumes only the deferred top bit. No position gate. */
 static const struct {uint16_t room,dependency;uint8_t stamp;uint32_t flags;uint8_t dependency_flags,appearance;} rows[]={
  {0x300,0x204,0,0x10000000u,1,0},
  {0x300,0x245,1,0x00000000u,0,0},
  {0x300,0x21E,2,0x00000008u,0,0},
  {0x300,0x21E,3,0x00000000u,1,0},
  {0x300,0x205,4,0x00000000u,0,0},
  {0x300,0x200,5,0x00000000u,0,0},
  {0x300,0x200,6,0x00000000u,0,0},
  {0x300,0x21E,7,0x00000000u,0,0},
  {0x300,0x205,8,0x00000000u,0,0},
  {0x300,0x200,9,0x00000000u,0,0},
  {0x300,0x205,10,0x00000000u,0,5},
  {0x300,0x21E,11,0x00000000u,0,5},
  {0x300,0x21E,12,0x00000000u,1,0},
  {0x300,0x245,13,0x00000000u,0,1},
  {0x300,0x200,15,0x00000000u,0,24},
  {0x300,0x21E,16,0x00000000u,0,4},
  {0x300,0x200,18,0x00000000u,0,0},
  {0x300,0x204,20,0x00000000u,1,0},
  {0x300,0x21E,21,0x10000008u,0,0},
  {0x300,0x200,22,0x10000000u,0,0},
  {0x300,0x200,23,0x00000000u,0,0},
  {0x304,0x204,0,0x00000000u,1,0},
  {0x304,0x205,1,0x00000000u,0,0},
  {0x304,0x200,2,0x00000000u,0,0},
  {0x304,0x21E,3,0x00000008u,1,0},
  {0x304,0x245,4,0x00000000u,0,0},
  {0x304,0x205,5,0x00000000u,1,0},
  {0x304,0x245,6,0x00000000u,0,0},
  {0x304,0x200,7,0x00000000u,0,25},
  {0x304,0x200,8,0x00000000u,0,25},
  {0x304,0x21E,10,0x40000000u,0,6},
  {0x304,0x21E,11,0x40000000u,0,6},
  {0x304,0x245,12,0x40000000u,0,6},
  {0x304,0x200,13,0x00000000u,0,2},
  {0x304,0x200,14,0x00000000u,0,2},
  {0x304,0x204,16,0x00000000u,1,24},
  {0x304,0x21E,17,0x00000000u,0,24},
  {0x304,0x21E,18,0x00000000u,0,24},
  {0x304,0x21E,19,0x00000000u,1,0},
  {0x304,0x245,20,0x00000000u,0,24},
  {0x304,0x205,21,0x00000000u,0,0},
  {0x304,0x205,22,0x00000000u,0,0},
  {0x304,0x21E,23,0x00000000u,0,24}
 };
 for(unsigned i=0;i<sizeof(rows)/sizeof(rows[0]);++i){
  if(rows[i].room==room&&rows[i].stamp==request->entry_number)
   return request->dependency_kind==rows[i].dependency&&request->flags==rows[i].flags&&
      request->dependency_flags==rows[i].dependency_flags&&request->appearance==rows[i].appearance;
 }
 return 0;
}

/* R404 actual EM0A placement family; positions are original inputs.
 * Original SetEm consumes only the deferred bit before the same Init. */
int gh_enemy_stage4_is_cem00_entry(const gh_enemy_request*r,uint16_t room){
  /* REL0440..045C creates the three EM06 models after EV4A.
  * 2952D0 consumes the deferred bit before the virtual Init call. */
  if (r && room == 0x403 && r->object_kind == 0x206 && !r->dependency_flags) {
    static const uint16_t deps[] = {0x20b, 0x208, 0x21c};
    const unsigned i = r->entry_number;
    return i < 3 && r->dependency_kind == deps[i] && r->appearance == (i == 2 ? 16 : 6) &&
           r->flags == (i == 2 ? 0x40100008u : 0x50100000u);
  }
 /* R400 EM10: original2DE1AC models, then shared cEm00 Init. */
 if(r&&room==0x400&&r->object_kind==0x210&&!r->appearance){
  static const struct{uint8_t dependency,exchange;uint32_t flags;} rows[]={
   {0x48,0,0x00000000u},
   {0x48,1,0x00000000u},
   {0x1d,0,0x00000008u},
   {0x1a,1,0x00000008u},
   {0x48,1,0x00000000u},
   {0x48,0,0x00000000u},
   {0x1d,0,0x00000000u},
  };
  return r->entry_number<7&&r->dependency_kind==0x200u+rows[r->entry_number].dependency&&
   r->dependency_flags==rows[r->entry_number].exchange&&r->flags==rows[r->entry_number].flags;
 }

 /* Original R408 EMS: four delayed240 rows, then two live21D/MD3
  * actors in the same EM0A pack. The first2A3 row is a separate factory. */
 if (r && room == 0x408 && r->object_kind == 0x20a && !r->appearance && !r->dependency_flags) {
   return (r->entry_number >= 1 && r->entry_number <= 4 && r->dependency_kind == 0x240 &&
           (r->flags == 0xd4000000u || r->flags == 0x54000000u)) ||
          (r->entry_number >= 5 && r->entry_number <= 6 && r->dependency_kind == 0x21d && !r->flags);
 }

 /* R405 EM0A: the first eight wait at staggered samples. SetEm consumes
  * bit 31 before publishing the remaining five. */
 if (r && room == 0x405 && r->object_kind == 0x20a) {
   static const struct {
     uint8_t dependency, exchange;
   } wave[] = {
       {0x49, 0}, /* stamp 0 */
       {0x1D, 1}, /* stamp 1 */
       {0x49, 1}, /* stamp 2 */
       {0x48, 0}, /* stamp 3 */
       {0x40, 1}, /* stamp 4 */
       {0x49, 0}, /* stamp 5 */
       {0x49, 1}, /* stamp 6 */
       {0x48, 1}, /* stamp 7 */
       {0x48, 0}, /* stamp 8 */
       {0x49, 0}, /* stamp 9 */
       {0x49, 1}, /* stamp 10 */
       {0x1D, 1}, /* stamp 11 */
       {0, 0},    /* unused stamp 12 */
       {0x48, 1},
   };
   const unsigned i = r->entry_number;
   return i < sizeof(wave) / sizeof(*wave) && wave[i].dependency &&
          r->dependency_kind == 0x200u + wave[i].dependency && r->dependency_flags == wave[i].exchange &&
          r->appearance == (i < 8 ? 24 : 0) &&
          r->flags == (i < 8 ? (0x50120000u | (i == 7 ? 8u : 0u)) : 0x40020000u);
 }

 /* R402 shares the original EM0A factory with R404. Its authored page
  * adds appearance6 but keeps the same 240/249 texture and Init selectors. */
 if(r&&room==0x402&&r->object_kind==0x20a){
  static const struct{uint8_t stamp,dependency,appearance,exchange;uint32_t flags;} rows[]={
   {0,0x40,0,0,0x00000000u},
   {1,0x49,0,1,0x00000000u},
   {2,0x49,0,0,0x00000000u},
   {4,0x40,0,0,0x00000040u},
   {5,0x40,0,0,0x00000000u},
   {6,0x40,6,1,0x50120000u},
   {7,0x40,6,0,0x50120000u},
   {8,0x40,6,0,0x50120000u},
  };
  for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);i++)if(r->entry_number==rows[i].stamp)
   return r->dependency_kind==0x200u+rows[i].dependency&&r->appearance==rows[i].appearance&&
    r->dependency_flags==rows[i].exchange&&r->flags==rows[i].flags;
  return 0;
 }

 if(!r||room!=0x404||r->object_kind!=0x20a||r->appearance)return 0;
 static const struct{uint8_t stamp,dependency,exchange;uint32_t flags;} rows[]={
  {0,0x40,0,0x00000000u},
  {1,0x40,0,0x00000000u},
  {2,0x40,1,0x00000000u},
  {3,0x49,0,0x00000000u},
  {4,0x49,1,0x00000000u},
  {5,0x40,0,0x50000000u},
  {6,0x40,0,0x50000000u},
  {7,0x40,0,0x50000000u},
  {8,0x40,0,0x50000000u},
  {9,0x40,0,0x50000000u},
  {10,0x40,0,0x50000000u},
 };
 for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);++i)if(r->entry_number==rows[i].stamp)
  return r->dependency_kind==0x200u+rows[i].dependency&&r->flags==rows[i].flags&&r->dependency_flags==rows[i].exchange;
 return 0;
}

/* Pure supported subset of original42FD60. Authored model admission remains
 * separate; a set bit on dependency205 deliberately performs no exchange. */
/* 433400 selects the MOT/SEQ pair after the stamp-dependent seek. */
unsigned gh_enemy_appearance24_offset_0020fec8(unsigned dependency)
{
  switch (dependency) {
  case 0x201:
  case 0x202:
  case 0x203:
  case 0x216:
  case 0x228:
  case 0x229:
  case 0x22a:
  case 0x22b:
  case 0x242:
  case 0x243:
  case 0x24b:
    return 0x3f4;
  case 0x21a:
  case 0x22c:
  case 0x248:
  case 0x24c:
    return 0x13f8;
  case 0x21b:
    return 0x1448;
  case 0x225:
  case 0x24d:
    return 0x1450;
  case 0x20d: /* 433400[20D-202] ->20FF54. */
  case 0x245:
  case 0x246:
    return 0xbcc;
  default:
    return 0;
  }
}

int gh_enemy_texture_exchange_selection_002082c0(uint32_t dependency,uint32_t flags,
 unsigned *occurrence,uint32_t *runtime_dependency)
{
  /* 2086E8/208728/208768 use three rows of the SAME DAT+5C TXE.
  * The last selected row replaces the complete16-entry material map. */
  if (dependency == 0x270 && occurrence && runtime_dependency && (flags & 7u)) {
    *occurrence = 6;
    *runtime_dependency = (flags & 4u) ? 0x273 : (flags & 2u) ? 0x272 : 0x271;
    return 1;
  }
 if(!occurrence||!runtime_dependency||!(flags&1u))return 0;
 unsigned selected;uint32_t runtime;
 switch(dependency){
 case 0x200:selected=0;runtime=0x227;break;
 case 0x201:selected=1;runtime=0x228;break;
 case 0x202:selected=2;runtime=0x229;break;
 case 0x203:selected=3;runtime=0x22a;break; /* 2083B8, DAT+50 */
 case 0x216:selected=10;runtime=0x24b;break; /* 2085D8, DAT+6C */
 case 0x204:selected=4;runtime=0x22b;break; /* 2083FC */
 case 0x21e:selected=9;runtime=0x22f;break; /* 20850C */
 case 0x240:selected=8;runtime=0x24a;break; /* 208440: resource64 */
 case 0x249:selected=17;runtime=0x24e;break; /* 208594: resource88 */
 case 0x248:selected=12;runtime=0x24c;break; /* 208550: resource74 */
 case 0x21a:selected=5;runtime=0x22c;break; /* 208484: resource58 */
 case 0x242:selected=15;runtime=0x243;break; /*2086A4: DAT+80.*/
 case 0x225:selected=14;runtime=0x24d;break; /* 208660: resource7C */
 case 0x21b:selected=13;runtime=0x22d;break; /*20861C: DAT+78.*/
 case 0x21d:selected=11;runtime=0x22e;break; /* 2084C8: resource70 */
 default:return 0;
 }
 *occurrence=selected;*runtime_dependency=runtime;return 1;
}

int gh_enemy_r400_em10_model(const gh_enemy_request *r, uint32_t runtime, unsigned *model)
{
  if (!r || r->object_kind != 0x210 || !gh_enemy_stage4_is_cem00_entry(r, 0x400))
    return 0;
  uint32_t expected = r->dependency_kind;
  unsigned texture;
  if (r->dependency_flags && !gh_enemy_texture_exchange_selection_002082c0(
                                 r->dependency_kind, r->dependency_flags, &texture, &expected))
    return 0;
  if (runtime != expected)
    return 0;
  if (model)
    *model = r->dependency_kind == 0x21a ? 0 : r->dependency_kind == 0x248 ? 1 : 2;
  return 1;
}

/* R604 SetEm0 activates original EMS225/204; bit31 is consumed by2952D0. */
int gh_enemy225_is_r604_entry(const gh_enemy_request*r,uint16_t room)
{return r&&room==0x604&&r->object_kind==0x225&&r->dependency_kind==0x204&&!r->entry_number&&!r->appearance&&!r->dependency_flags&&r->flags==0x44020000u;}

/* Original R500 EM0E placements share the cEm00 constructor and Init.
 * The seventh EMA2 row is a different native factory and stays separate. */
#include "game_enemy_stage5_rows.inc"
int gh_enemy_stage5_is_cem00_entry(const gh_enemy_request *r,uint16_t room)
{
 if(stage5_later_cem00_row(r,room))return 1;
 if(!r||room!=0x500||r->object_kind!=0x20e||r->entry_number>=6)return 0;
 static const struct{uint16_t dependency;uint8_t exchange;} rows[]={
  {0x203,1},{0x216,0},{0x245,0},{0x203,0},{0x216,1},{0x20a,0}
 };
 const unsigned i=r->entry_number;
 return r->dependency_kind==rows[i].dependency&&r->dependency_flags==rows[i].exchange&&
  r->appearance==(i<3?0:0x1a)&&r->flags==(i<3?0:0x14000000u);
}

int gh_enemy214_is_r608_entry(const gh_enemy_request*r,uint16_t room)
{return r&&room==0x608&&r->object_kind==0x214&&r->dependency_kind==0x20a&&
 r->entry_number==0&&r->appearance==23&&r->flags==0x04020000u&&!r->dependency_flags;}

 #include "game_enemy_stage6_rows.inc"

#include "game_enemy_stage7_rows.inc"
#include "game_enemy_stage8_rows.inc"
#include "game_enemy_mixed_rows.inc"

int gh_enemy_is_cem00_placement(const gh_enemy_request *request,uint16_t room)
{
  return gh_enemy_mixed_is_cem00_entry(request, room) || gh_enemy_stage8_is_cem00_entry(request, room) ||
         gh_enemy_stage7_is_cem00_entry(request, room) || gh_late_boss_placement(request, room) ||
         gh_enemy214_is_r608_entry(request, room) || gh_enemy225_is_r604_entry(request, room) ||
         gh_enemy_stage6_is_cem00_entry(request, room) || gh_enemy_stage5_is_cem00_entry(request, room) ||
         gh_enemy_stage2_is_cem00_entry(request, room) || gh_enemy_stage3_is_cem00_entry(request, room) ||
         gh_enemy_stage4_is_cem00_entry(request, room) || gh_enemy278_is_r303_entry(request, room) ||
         gh_enemy278_is_r303_partner(request, room) || gh_enemy252_is_r302_entry(request, room) ||
         gh_enemy252_is_r302_reinforcement(request,room);
}

int gh_enemy_stage2_is_cem00_entry(const gh_enemy_request *request,uint16_t room)
{
 /* R206 EMS uses the same cEm00 factory/virtual Init. SetEm consumes
  * only bit31 before admission; positions remain original request inputs. */
 if(room==0x206&&request&&request->object_kind==0x20c&&!request->dependency_flags){
  static const struct {uint8_t stamp,dependency,appearance;uint32_t flags;} rows[]={
   {0,0x0c,0,0x00000000u},
   {1,0x01,0,0x00000000u},
   {2,0x01,0,0x00000000u},
   {4,0x01,0,0x40000000u},
   {5,0x01,0,0x40000000u},
   {6,0x05,6,0x50000000u},
   {7,0x1a,0,0x40000008u},
   {8,0x01,0,0x40000000u},
   {9,0x1a,0,0x40000008u},
   {10,0x01,0,0x40000000u},
   {11,0x1a,0,0x40000008u},
   {12,0x01,0,0x40000000u},
   {13,0x1a,0,0x40000008u},
   {14,0x01,0,0x40000000u},
   {15,0x1a,0,0x40000008u},
   {16,0x01,0,0x40000000u},
   {17,0x1a,0,0x40000008u},
   {18,0x01,0,0x40000000u},
   {19,0x1a,0,0x40000008u},
   {20,0x01,0,0x40000000u},
   {21,0x1a,0,0x40000008u},
   {22,0x01,0,0x40000000u},
   {24,0x01,0,0x00000000u},
   {25,0x01,0,0x00000000u},
  };
  for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);++i)
   if(request->entry_number==rows[i].stamp)return request->dependency_kind==0x200u+rows[i].dependency&&
    request->appearance==rows[i].appearance&&request->flags==rows[i].flags;
  return 0;
 }
 /* Original R203 EMS uses the same cEm00 virtual Init with three EM06 models. */
 if(room==0x203&&request&&request->object_kind==0x206&&!request->dependency_flags){
  static const uint16_t deps[]={0x20b,0x208,0x21c};
  static const uint32_t flags[]={0x00080000,0x10000000,0x10000008};
  const unsigned i=request->entry_number;
  return i<3&&request->dependency_kind==deps[i]&&request->appearance==(i?12:0)&&request->flags==flags[i];
 }
 /* R205 SetEm deposits. The top bit gates the deferred placements and
  * is consumed before this call. The A3 actor has a separate factory. */
 if(room==0x205&&request&&request->object_kind==0x201){
  static const struct {uint16_t dep;uint8_t appearance,exchange;uint32_t flags;} rows[]={
   {0x202,0,1,0x40000010},{0x201,0,1,0x40000000},
   {0x21a,0,0,8},{0x21a,0,0,8},{0x21a,4,0,0},{0x201,4,0,0},
   {0x201,0,0,0x40000000},{0x201,0,0,0x40000000},
   {0x21a,2,0,0x40000000},{0x21a,2,0,0x40000000},
   {0,0,0,0},{0x201,4,0,0x40000000}
  };
  const unsigned i=request->entry_number;
  return i<sizeof(rows)/sizeof(rows[0])&&rows[i].dep&&
   request->dependency_kind==rows[i].dep&&request->appearance==rows[i].appearance&&
   request->flags==rows[i].flags&&request->dependency_flags==rows[i].exchange;
 }
 /* R201 EM08 in the original room page. The two appearance-14
  * placements share a motion bank with the later EM06 dependency. */
 if(room==0x201&&request&&request->object_kind==0x208&&!request->dependency_flags){
  static const uint16_t dependencies[]={0x205,0x205,0x202,0x200,0x206};
  const unsigned stamp=request->entry_number;
  /* SetEm clears the inactive bit on the five solo and six paired
   * reinforcements from the room's original EM08 placement table. */
  if (stamp >= 7 && stamp <= 17) {
    static const uint16_t reinforcements[] = {0x20f, 0x20f, 0x20f, 0x20f, 0x20f, 0x200,
                                              0x202, 0x205, 0x200, 0x200, 0x202};
    return request->dependency_kind == reinforcements[stamp - 7] && !request->appearance &&
           request->flags == 0x40000000u;
  }
  if(stamp<2||stamp>6)return 0;
  return request->dependency_kind==dependencies[stamp-2]&&
      request->appearance==(stamp<4?14:0)&&
      request->flags==(stamp<4?0x40020000u:stamp<6?0x40000000u:0);
 }
 return gh_enemy201_is_r200_entry(request,room)||gh_enemy205_is_r204_entry(request,room);
}

int gh_enemy203_is_r104_entry(const gh_enemy_request *request,uint16_t room)
{
    return room==0x104&&request&&request->object_kind==0x203&&
        request->dependency_kind==0x250&&request->flags==0x80000&&
        !request->entry_number&&!request->appearance&&!request->dependency_flags;
}

/* R202 original EMS page: the 251 boss uses MD1/app11; its two 205
 * attendants use MD2/app0. The 30FEB8 factory is cEm00 for all three. */
int gh_enemy203_is_r202_entry(const gh_enemy_request *r,uint16_t room)
{
 if(!r||room!=0x202||r->object_kind!=0x203||r->dependency_flags)return 0;
 if(!r->entry_number)return r->dependency_kind==0x251&&r->appearance==11&&!r->flags;
 return r->entry_number<=2&&r->dependency_kind==0x205&&!r->appearance&&r->flags==0x04000000u;
}
int gh_enemy203_is_boss_entry(const gh_enemy_request *r,uint16_t room)
{
 return gh_enemy203_is_r104_entry(r,room)||(gh_enemy203_is_r202_entry(r,room)&&!r->entry_number);
}

int gh_enemy204_is_r103_entry(const gh_enemy_request *request,uint16_t room)
{
    static const uint16_t dependencies[]={0x214,0x215,0x200,0x200,0x20a,0x20a,0x203,0x203};
    /* 2952D0 clears the deferred bit on the two balcony entries.
     * Keep the authored MD0 request distinct from the TXE0 alias 227. */
    if(room==0x103&&request&&request->object_kind==0x204&&
       (request->entry_number==8||request->entry_number==9))
        return request->flags==0x04000000u&&request->dependency_kind==0x200&&
            request->dependency_flags==1&&request->appearance==10;
    if (room!=0x103 || !request || request->object_kind!=0x204 || request->entry_number>=8 ||
        request->flags!=0x14000000u || request->dependency_flags)
        return 0;
    const unsigned stamp=request->entry_number;
    return request->dependency_kind==dependencies[stamp] && request->appearance==(stamp<2?15:24);
}

int gh_enemy202_body_radius_002070cc(uint32_t scale,uint32_t nominal,uint32_t *bits)
{
    if (!bits || ((scale<0x3f800000 || scale>0x3f8ccccd) && scale!=0x3f99999a && scale!=0x3f933333 &&
                  scale!=0x3fa66666 && scale!=0x3fc00000) ||
        (nominal!=0x3e99999a && nominal!=0x3ecccccd)) return 0;
    /* Binary32 exponents 0 and -2. Both finite positive operands are exact. */
    uint64_t product=(uint64_t)((scale&0x7fffff)|0x800000)*((nominal&0x7fffff)|0x800000);
    unsigned normalized=(unsigned)(product>>47);
    *bits=((125u+normalized)<<23)|((uint32_t)(product>>(23+normalized))&0x7fffff);
    return 1;
}

gh_actor_model_status gh_enemy_model_occurrence_002ddea0(uint32_t kind,
    uint32_t dependency, unsigned *occurrence)
{
    /* 44D620 indexes the model pack by kind - 0x200. Each nonempty
     * row below lists dependencies in MD/TM3 order. Zero ends a short
     * row. Five selectors use occurrence zero for an unmatched dependency
     * (including 23B, which has no other occurrence). An empty pack has
     * no such fallback. Selecting an index never proves the asset exists. */
    enum { DEFAULT_MD0 = 0xffff };
    static const uint16_t dependencies[0xaa][8] = {
        [0x01] = {0x200, 0x201, 0x20c, 0x21a, 0x202},
        [0x02] = {0x200, 0x203, 0x20a, 0x20f, 0x202},
        [0x03] = {0x250, 0x251, 0x205},
        [0x04] = {0x200, 0x203, 0x20a, 0x214, 0x215},
        [0x05] = {0x200, 0x21a, 0x20a, 0x20c, 0x202},
        [0x06] = {0x21c, 0x208, 0x20b},
        [0x07] = {0x205, 0x21b, 0x216, 0x242},
        [0x08] = {0x200, 0x202, 0x205, 0x20f, 0x206},
        [0x09] = {0x209},
        [0x0a] = {0x240, 0x207, 0x248, 0x21d, 0x249},
        [0x0b] = {0x200, 0x205, 0x245, 0x21e, 0x204},
        [0x0c] = {0x204, 0x205, 0x20c, 0x21a, 0x201},
        [0x0d] = {0x201, 0x206, 0x210, 0x225, 0x21a},
        [0x0e] = {0x245, 0x216, 0x20a, 0x21b, 0x203},
        [0x0f] = {0x21a, 0x249, 0x246, 0x207, 0x241},
        [0x10] = {0x21a, 0x248, 0x21d, 0x249},
        [0x11] = {0x211, 0x200, 0x203},
        [0x13] = {DEFAULT_MD0, 0x20e, 0x213},
        [0x14] = {0x20a, 0x20c, 0x20d, 0x247},
        [0x15] = {0x200, 0x202, 0x205, 0x21a, 0x206},
        [0x16] = {0x21d, 0x20d, 0x249, 0x207, 0x21a},
        [0x17] = {DEFAULT_MD0, 0x20e, 0x202, 0x203, 0x216},
        [0x18] = {DEFAULT_MD0, 0x23a, 0x244},
        [0x1a] = {0x242, 0x205, 0x246, 0x21b, 0x216},
        [0x1b] = {0x201, 0x245, 0x21b, 0x216},
        [0x1c] = {0x201, 0x202, 0x203, 0x248, 0x216},
        [0x1d] = {0x203, 0x225, 0x226, 0x224, 0x216},
        [0x1e] = {0x24f, 0x225, 0x201, 0x224, 0x20d},
        [0x1f] = {0x21f},
        [0x20] = {0x220, 0x221, 0x222},
        [0x23] = {0x223},
        [0x24] = {0x200, 0x210, 0x245, 0x21e, 0x204},
        [0x25] = {0x201, 0x206, 0x204, 0x225, 0x21a},
        [0x3a] = {DEFAULT_MD0, 0x242, 0x225, 0x204, 0x247},
        [0x3b] = {DEFAULT_MD0},
        [0x40] = {0x240, 0x249, 0x21e, 0x245},
        [0x41] = {0x200, 0x201, 0x204, 0x225, 0x247},
        [0x42] = {0x201, 0x206, 0x242, 0x225, 0x21a},
        [0x43] = {0x247, 0x205, 0x242, 0x21a, 0x20c},
        [0x44] = {0x244, 0x23a, 0x21a, 0x21c, 0x24f},
        [0x46] = {0x216, 0x205, 0x246, 0x21b},
        [0x47] = {0x247, 0x24f},
        [0x4f] = {0x20c, 0x24f, 0x240, 0x246, 0x249},
        [0x52] = {0x252, 0x204, 0x21e},
        [0x56] = {0x256},
        [0x58] = {0x256, 0x200},
        [0x5a] = {0x25a, 0x25b},
        [0x60] = {0x260, 0x250},
        [0x64] = {0x264},
        [0x65] = {0x265},
        [0x6a] = {0x26a},
        [0x70] = {0x270, 0x274, 0x20c, 0x202, 0x210},
        [0x75] = {0x275},
        [0x76] = {0x276, 0x224, 0x226, 0x20f, 0x20d},
        [0x78] = {0x278, 0x20f},
        [0x79] = {0x279, 0x20f},
        [0x7e] = {0x27e},
        [0xa2] = {0x2a2, 0x2a3, 0x2a4},
        [0xa3] = {0x2a7},
        [0xa4] = {0x2a2},
        [0xa5] = {0x2a2, 0x2a3, 0x2a4, 0x2a5, 0x2a6, 0x2a7, 0x2a9, 0x2ab},
        [0xa7] = {0x2a2, 0x2a3, 0x2a5},
        [0xa8] = {0x2a2, 0x2a3, 0x2a6},
        [0xa9] = {0x2a9},
    };
    if (!occurrence)
        return GH_ACTOR_MODEL_ARGUMENT;
    if (kind < 0x200 || kind >= 0x2aa)
        return GH_ACTOR_MODEL_UNSUPPORTED;
    const uint16_t *row = dependencies[kind - 0x200];
    const unsigned fallback = row[0] == DEFAULT_MD0;
    for (unsigned slot = fallback; slot < 8 && row[slot]; ++slot) {
        if (row[slot] == dependency) {
            *occurrence = slot;
            return GH_ACTOR_MODEL_OK;
        }
    }
    if (fallback) {
        *occurrence = 0;
        return GH_ACTOR_MODEL_OK;
    }
    return GH_ACTOR_MODEL_UNSUPPORTED;
}

gh_actor_model_status gh_enemy_resource_directory_entry(const gh_object_view *r,size_t directory,
 const char *tag,gh_bundle_entry *out)
{
 if(!r||!out||!tag||!r->bytes||!r->file_extent_known||r->file_extent>r->size||
    r->file_extent<4||directory<4||(directory&3))return GH_ACTOR_MODEL_BOUNDS;
 uint32_t count;memcpy(&count,r->bytes,4);
 const size_t index=(directory-4)/4;
 if(count>(r->file_extent-4)/8||index>=count)return GH_ACTOR_MODEL_BOUNDS;
 const uint8_t *tags=r->bytes+4+4*(size_t)count;
 unsigned occurrence=0;
 for(size_t i=0;i<=index;i++){
  const uint8_t *t=tags+4*i;
  if(t[0]&&t[1]&&t[2]&&t[3])return GH_ACTOR_MODEL_BOUNDS;
  if(!strcmp((const char *)t,tag)){
   if(i==index){
    gh_bundle_entry entry;
    if(gh_enemy_bundle_find(r->bytes,r->file_extent,tag,occurrence,&entry))return GH_ACTOR_MODEL_BOUNDS;
    uint32_t offset;memcpy(&offset,r->bytes+directory,4);
    if(entry.offset!=offset||!entry.size)return GH_ACTOR_MODEL_BOUNDS;
    *out=entry;return GH_ACTOR_MODEL_OK;
   }
   ++occurrence;
  }
 }
 return GH_ACTOR_MODEL_BOUNDS;
}

static gh_actor_model_status select_initial_motion(const gh_object_view *resource,
    size_t table_offset,uint8_t substate,uint8_t detail,gh_enemy_initial_motion_selection *out)
{
    if (!resource->file_extent_known || resource->file_extent>resource->size ||
        resource->file_extent<table_offset+8)
        return GH_ACTOR_MODEL_BOUNDS;

    uint32_t motion, sequence;
    memcpy(&motion,resource->bytes+table_offset,sizeof(motion));
    memcpy(&sequence,resource->bytes+table_offset+4,sizeof(sequence));
    if (motion>resource->file_extent-4 || sequence>resource->file_extent-4)
        return GH_ACTOR_MODEL_BOUNDS;
    if (memcmp(resource->bytes+motion,"mtb3",4) || memcmp(resource->bytes+sequence,"SEQ\0",4))
        return GH_ACTOR_MODEL_UNSUPPORTED;
    *out=(gh_enemy_initial_motion_selection){.motion_offset=motion,.sequence_offset=sequence,
        .substate=substate,.phase_detail=detail};
    return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_enemy204_motion_select_002036b0(
    const gh_enemy_request *request,const gh_object_view *resource,
    gh_enemy_initial_motion_selection *out)
{
    if (!request || !resource || !out || !resource->bytes || resource->kind!=0x204)
        return GH_ACTOR_MODEL_ARGUMENT;
    if (!gh_enemy204_is_r103_entry(request,0x103))
        return GH_ACTOR_MODEL_UNSUPPORTED;
    if(request->appearance==10) /* 42D6C0[10] -> 203E2C */
        return select_initial_motion(resource,0x434,0x76,0,out);
    switch (request->dependency_kind) {
    case 0x214: case 0x215: /* Appearance 15 takes 203F48. */
        return select_initial_motion(resource,0x10a8,0x7d,0,out);
    case 0x200: return select_initial_motion(resource,0x98,1,0,out);
    case 0x203: return select_initial_motion(resource,0x648,1,0,out);
    case 0x20a: return select_initial_motion(resource,0x828,1,0,out);
    default: return GH_ACTOR_MODEL_UNSUPPORTED;
    }
}

gh_actor_model_status gh_enemy202_appearance2_select_00203c38(
    const gh_enemy_request *request, const gh_object_view *resource,
    gh_enemy_initial_motion_selection *out)
{
    if (!request || !resource || !out || !resource->bytes || resource->kind!=0x202)
        return GH_ACTOR_MODEL_ARGUMENT;
    if (request->object_kind!=0x202 || (request->dependency_kind!=0x200 &&
        request->dependency_kind!=0x202 && request->dependency_kind!=0x203) ||
        request->appearance!=2 ||
        ((request->dependency_flags&1u) && !is_r102_appearance2_profile(request)))
        return GH_ACTOR_MODEL_UNSUPPORTED;
    /* 42D6C0[2] -> 203C38 overrides the default pair, including EM27. */
    return select_initial_motion(resource,0x41c,0x71,0,out);
}

gh_actor_model_status gh_enemy202_appearance5_select_00203b3c(
    const gh_enemy_request *request, const gh_object_view *resource,
    gh_enemy_initial_motion_selection *out)
{
    if (!request || !resource || !out || !resource->bytes || resource->kind!=0x202)
        return GH_ACTOR_MODEL_ARGUMENT;
    if (!is_r100_appearance5_profile(request) && !is_r102_appearance5_profile(request))
        return GH_ACTOR_MODEL_UNSUPPORTED;
    /* 20A takes 42DB50[8] -> 203B98. Dependency 200 uses the underflow
     * default and 203 reaches the same pair via 42DB50[1]. 203C24 binds
     * the selected pair and stores {0,1,0,3}. */
    const size_t directory = request->dependency_kind == 0x20a ? 0xbd8 : 0x3fc;
    return select_initial_motion(resource,directory,1,3,out);
}

gh_actor_model_status gh_enemy202_appearance6_select_00203c78(
    const gh_enemy_request *request, const gh_object_view *resource,
    gh_enemy_initial_motion_selection *out)
{
    if(!request||!resource||!out||!resource->bytes||resource->kind!=0x202)
        return GH_ACTOR_MODEL_ARGUMENT;
    if(!is_default_appearance6_profile(request)&&!is_r101_arena_appearance6_profile(request))
        return GH_ACTOR_MODEL_UNSUPPORTED;
    /* 42DD50 maps 202/203 to 203CB0, 20A to 203CF8 and 20F to 203D7C.
     * The latter forwards the MTB3 as both candidates and keeps no SEQ. */
    if(request->dependency_kind==0x20f){
        size_t directory=0xfbc;
        if(!resource->file_extent_known||resource->file_extent>resource->size||
           resource->file_extent<directory+4)return GH_ACTOR_MODEL_BOUNDS;
        uint32_t motion;
        memcpy(&motion,resource->bytes+directory,sizeof(motion));
        if(motion>resource->file_extent-4)return GH_ACTOR_MODEL_BOUNDS;
        if(memcmp(resource->bytes+motion,"mtb3",4))return GH_ACTOR_MODEL_UNSUPPORTED;
        *out=(gh_enemy_initial_motion_selection){.motion_offset=motion,.sequence_offset=motion,.substate=2};
        return GH_ACTOR_MODEL_OK;
    }
    const size_t directory=request->dependency_kind==0x200?0x98:request->dependency_kind==0x20a?0x828:0x648;
    return select_initial_motion(resource,directory,2,0,out);
}

gh_actor_model_status gh_enemy202_appearance9_select_0020393c(
    const gh_enemy_request *request, const gh_object_view *resource,
    gh_enemy_initial_motion_selection *out)
{
    if (!request || !resource || !out || !resource->bytes || resource->kind!=0x202)
        return GH_ACTOR_MODEL_ARGUMENT;
    if (!is_r100_appearance9_profile(request) && !is_r102_appearance9_profile(request))
        return GH_ACTOR_MODEL_UNSUPPORTED;
    /* Appearance 9 maps to 20393C and keeps the dependency's default pair.
     * The 0200 underflow branch uses 98 and 0202 uses 648 via 203700. */
    const size_t directory = request->dependency_kind == 0x200 ? 0x98 : 0x648;
    return select_initial_motion(resource,directory,1,0,out);
}

gh_actor_model_status gh_enemy202_appearance0_select_0020393c(
    const gh_enemy_request *request, const gh_object_view *resource,
    gh_enemy_initial_motion_selection *out)
{
    if (!request || !resource || !out || !resource->bytes || resource->kind!=0x202)
        return GH_ACTOR_MODEL_ARGUMENT;
    if (!is_default_appearance0_profile(request) && !is_r100_appearance0_profile(request) && !is_r105_first_appearance0_profile(request) &&
        !is_r105_battle_profile(request) && !is_r101_appearance0_profile(request) &&
        !is_r102_appearance0_profile(request))
        return GH_ACTOR_MODEL_UNSUPPORTED;
    if (request->dependency_kind==0x20f) {
        /* 42D4C0[13] -> 203854 uses the one offset for both candidates.
         * The original motion binder accepts the MTB3 as motion and finds no SEQ. */
        if (!resource->file_extent_known || resource->file_extent>resource->size ||
            resource->file_extent<0xfc0) return GH_ACTOR_MODEL_BOUNDS;
        uint32_t motion;
        memcpy(&motion,resource->bytes+0xfbc,sizeof(motion));
        if (motion>resource->file_extent-4) return GH_ACTOR_MODEL_BOUNDS;
        if (memcmp(resource->bytes+motion,"mtb3",4)) return GH_ACTOR_MODEL_UNSUPPORTED;
        *out=(gh_enemy_initial_motion_selection){.motion_offset=motion,
            .sequence_offset=motion,.substate=1};
        return GH_ACTOR_MODEL_OK;
    }
    /* Dependency 203 uses 42D4C0[1] -> 203700; dependency 200 takes
     * the underflow branch 2036EC. 20393C keeps those candidate pairs. */
    size_t directory=request->dependency_kind==0x200?0x98:0x648;
    return select_initial_motion(resource,directory,1,0,out);
}

gh_actor_model_status gh_enemy202_appearance1_select_00203a9c(
    const gh_enemy_request *request, const gh_object_view *resource,
    gh_enemy_initial_motion_selection *out)
{
    if (!request || !resource || !out || !resource->bytes || resource->kind!=0x202)
        return GH_ACTOR_MODEL_ARGUMENT;
    if (is_r105_appearance1_profile(request)||is_r101_appearance1_profile(request))
        return select_initial_motion(resource,0x3fc,1,2,out); /* 42D954 -> 203A78 */
    if (is_r102_appearance1_profile(request))
        return select_initial_motion(resource,0x3fc,1,2,out); /* 203A6C -> 203B28 */
    if (!is_r100_appearance1_profile(request))
        return GH_ACTOR_MODEL_UNSUPPORTED;
    /* 42D6C4 -> 203A40, then 42D970 -> 203A9C for dependency 20A. */
    return select_initial_motion(resource,0xbd8,1,2,out);
}

gh_actor_model_status gh_enemy202_appearance4_select_00203a18(
    const gh_enemy_request *request, const gh_object_view *resource,
    gh_enemy_initial_motion_selection *out)
{
    if (!request || !resource || !out || !resource->bytes || resource->kind!=0x202)
        return GH_ACTOR_MODEL_ARGUMENT;
    if (!is_r100_appearance4_profile(request)&&!is_r101_appearance4_profile(request))
        return GH_ACTOR_MODEL_UNSUPPORTED;
    /* Dependency 200 underflows to 203A18; dependency 202 uses
     * the same branch through the first entry at 42D750. */
    return select_initial_motion(resource,0x40c,1,1,out);
}
