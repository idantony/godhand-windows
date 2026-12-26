#include "game_enemy_request.h"
#include "game_enemy_placement_flags.h"
#include "game_saved_scalar.h"
#include <string.h>
static uint32_t word(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static uint16_t half(const uint8_t*p){uint16_t v;memcpy(&v,p,2);return v;}

gh_scene_placement_status gh_enemy_store_survivor_002956f0(gh_em_scene_placements *em,
    uint8_t scenario14,const gh_title_player_view *view,uint32_t *frontier)
{
    if(!em||!frontier)return GH_PLACE_ARGUMENT;
    *frontier=0;
    if(scenario14==1||!view)return GH_PLACE_OK;
    const uint8_t *p=view->bytes;
    if(!p||view->size<0x54c)return GH_PLACE_BOUNDS;
    const unsigned kind=half(p+0x2fe);
    const int hp=(int16_t)half(p+0x54a);
    if(hp<=0||(kind!=0x220&&kind!=0x223))return GH_PLACE_OK;
    /* 295660 chooses the first of two records with a zero stamp. */
    uint8_t *row=em->scratch10;
    if(row[0x13])row+=24;
    if(row[0x13])return GH_PLACE_OK;
    if(view->size<0x1650||!view->alias_f0)return GH_PLACE_BOUNDS;
    /* Resolve the virtual position alias and inline yaw before publishing
     * anything. A failed conversion must not occupy a second slot on retry. */
    uint16_t packed[4];
    static const uint32_t pc[]={0x2957c8,0x2957dc,0x2957f0,0x295828};
    for(unsigned i=0;i<4;++i){
        uint32_t bits=word(i==3?p+0x104:(const uint8_t *)view->alias_f0+4*i);
        gh_scene_placement_status status=gh_em_quantize_chopzero_reference(bits,i==3,&packed[i],frontier);
        if(status){*frontier=pc[i];return status;}
    }
    memcpy(row,packed,8);
    memcpy(row+8,p+0x1644,4);
    memcpy(row+12,p+0x164c,4);
    row[0x10]=30;
    row[0x11]=p[0x564];
    row[0x12]=(uint8_t)kind;
    memcpy(row+0x16,p+0x54a,2);
    row[0x13]=0xff;
    return GH_PLACE_OK;
}
gh_scene_placement_status gh_enemy_request_from_room_00294ca0(const gh_room_state*room,unsigned index,gh_em_numeric_policy policy,gh_enemy_request*out,int*spawn,int16_t*saved,uint32_t*f){
 if(!room||!room->active||!out||!spawn||!saved||!f)return GH_PLACE_ARGUMENT;*f=0;*spawn=0;if(room->size<9||room->active[8]>64||index>=room->active[8]||room->size<12+(size_t)(index+1)*24)return GH_PLACE_BOUNDS;
 const uint8_t*p=room->active+12+(size_t)index*24;if(p[0x14]==1||(word(p+8)&0x80000000u))return GH_PLACE_OK;
 if(policy!=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE){*f=0x294e34;return GH_PLACE_UNSUPPORTED;}
 gh_enemy_request next={0};next.object_kind=(uint32_t)p[0x12]+0x200;
 for(unsigned i=0;i<3;i++)next.position_xyz[i]=gh_saved_s16_scaled_chopzero(half(p+i*2),0x3d4ccccd);next.yaw_bits=gh_saved_s16_scaled_chopzero(half(p+6),0x3c8efa35);next.flags=word(p+8);next.dependency_kind=(uint32_t)p[0x11]+0x200;next.dependency_flags=word(p+0xc);next.appearance=p[0x10];next.entry_number=p[0x13];uint16_t raw=half(p+0x16);*saved=(int16_t)(raw<32768?(int)raw:(int)raw-65536);*out=next;*spawn=1;return GH_PLACE_OK;
}
gh_actor_motion_status gh_enemy_apply_saved_vitality_00294f34(gh_game_title_player*object,int16_t saved){if(!object||!object->view.bytes||object->view.size<0x54c)return GH_ACTOR_MOTION_ARGUMENT;if(saved>0){uint16_t raw=half(object->view.bytes+0x548);int max=raw<32768?(int)raw:(int)raw-65536;int16_t current=saved<max?saved:(int16_t)max;memcpy(object->view.bytes+0x54a,&current,2);}return GH_ACTOR_MOTION_OK;}

/* 295498 uses the current cRoomSave at 5E8658. cEmSetParam's EMS file is
 * only the source of the page, and its first byte is unrelated here. */
static gh_actor_motion_status find_room_enemy_002bef60(const gh_room_state *room,
    uint16_t stamp,uint8_t **record)
{
    *record=NULL;
    if(stamp==0xff)return GH_ACTOR_MOTION_OK;
    if(!room||!room->active)return GH_ACTOR_MOTION_ARGUMENT;
    if(room->size<9)return GH_ACTOR_MOTION_BOUNDS;
    const unsigned count=room->active[8];
    if(count>64||(count&&room->size<12+(size_t)count*24))return GH_ACTOR_MOTION_BOUNDS;
    for(unsigned i=0;i<count;i++){
        uint8_t *row=room->active+12+(size_t)i*24;
        if(row[0x13]==stamp){
            *record=row;
            break;
        }
    }
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_set_data_position_00295380(const gh_room_state *room,
    uint16_t stamp,const float position[3])
{
    if(!position)return GH_ACTOR_MOTION_ARGUMENT;
    uint8_t *record;
    const gh_actor_motion_status status=find_room_enemy_002bef60(room,stamp,&record);
    if(status||!record)return status;
    uint16_t encoded[3];
    for(size_t i=0;i<3;++i){
        uint32_t bits,frontier;
        memcpy(&bits,position+i,sizeof(bits));
        if(gh_em_quantize_chopzero_reference(bits,0,encoded+i,&frontier))
            return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    memcpy(record,encoded,sizeof(encoded));
    return GH_ACTOR_MOTION_OK;
}

/* Original295400: stamp lookup, radians to the authored signed yaw halfword. */
gh_actor_motion_status gh_enemy_set_data_rotation_00295400(const gh_room_state *room, uint16_t stamp,
                                                           uint32_t yaw_bits)
{
  uint8_t *record;
  gh_actor_motion_status status = find_room_enemy_002bef60(room, stamp, &record);
  if (status || !record)
    return status;
  uint16_t encoded;
  uint32_t frontier = 0;
  if (gh_em_quantize_chopzero_reference(yaw_bits, 1, &encoded, &frontier))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  memcpy(record + 6, &encoded, 2);
  return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_set_data_appearance_00295458(const gh_room_state *room,
    uint16_t stamp,uint8_t appearance)
{
    uint8_t *record;
    const gh_actor_motion_status status=find_room_enemy_002bef60(room,stamp,&record);
    if(!status&&record)record[0x10]=appearance;
    return status;
}

gh_actor_motion_status gh_enemy_set_data_flags_00295498(const gh_room_state *room,
    uint16_t stamp,uint32_t flags)
{
    uint8_t *record;
    const gh_actor_motion_status status=find_room_enemy_002bef60(room,stamp,&record);
    if(!status&&record)memcpy(record+8,&flags,sizeof(flags));
    return status;
}

gh_actor_motion_status gh_enemy_clear_set_flags_002736f8(const gh_title_player_view *actor,
    const gh_room_state *room,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x2736f8;
    if(!actor||!actor->bytes)return GH_ACTOR_MOTION_ARGUMENT;
    if(actor->size<0x1648)return GH_ACTOR_MOTION_BOUNDS;
    uint8_t *flags=actor->bytes+0x1644,*record;
    const uint32_t next=gh_enemy_cleared_placement_flags(word(flags));
    gh_actor_motion_status status=find_room_enemy_002bef60(room,half(actor->bytes+0x640),&record);
    if(status){
        *frontier=0x295498;
        return status;
    }
    memcpy(flags,&next,4);
    if(record)memcpy(record+8,&next,4);
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}
