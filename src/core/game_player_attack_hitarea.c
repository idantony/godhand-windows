#include "game_collision_pair_shapes.h"
#include "game_player_attack_hitarea.h"
#include "game_player_square_attack.h"
#include "id_layout_rotation.h"
#include <fenv.h>
#include <math.h>
#include <string.h>

static uint32_t word(const uint8_t *p) {
    uint32_t value;
    memcpy(&value, p, sizeof(value));
    return value;
}

static gh_hitarea_status stop(uint32_t *frontier, uint32_t entry, gh_hitarea_status status) {
    *frontier = entry;
    return status;
}

/* 111210 and 1114B0 differ only at the two 10A408/10A420 calls,
 * the original animation pair and the two 292F38 factors. */
static const gh_player_reel_attack reel_attacks[] = {
    /* entry,  startup,    SEQ100,    motion,power, flags, action,shape,Give,cost,bind first,radial */
    {0x10f1f0, 0, 0x3dcccccd, 0x0c8, 90, 0x123, 0x19, 0x0e, 0x1c, 1, 0, 1},
    {0x111210, 0x3dcccccd, 0x3dcccccd, 0x19c, 400, 0x123, 0x1a, 0x0f, 0x1e, 2, 1, 0},
    {0x1114b0, 0x3e4ccccd, 0x3d4ccccd, 0x614, 700, 0x123, 0x1b, 0x10, 0x1e, 2, 1, 0},
    {0x112318, 0x3dcccccd, 0x3dcccccd, 0x218, 50, 10, 0x20, 0x16, 0x22, 1, 0, 0},
};

const gh_player_reel_attack *gh_player_reel_attack_for(uint32_t entry)
{
  for (size_t i = 0; i < sizeof(reel_attacks) / sizeof(*reel_attacks); ++i)
    if (reel_attacks[i].entry == entry)
      return &reel_attacks[i];
  return NULL;
}

static int reel_give_side(const gh_title_player_view *player, unsigned side, unsigned shape)
{
  if (!player || !player->bytes || player->size <= 0x1684 || side > 1)
    return 0;
  const uint8_t *p = player->bytes;
  if (player->original_vtable214 != 0x41d220 || word(p + 0x214) != 0x41d220 ||
      (word(p + 0x2fe) & 0xffffu) != 0x100 || p[0x1684] != 1 || word(p + 0x1660 + 4 * side) != shape ||
      word(p + 0x1678 + 4 * side))
    return 0;
  const uint32_t state = word(p + 0x2f4);
  for (size_t i = 0; i < sizeof(reel_attacks) / sizeof(*reel_attacks); ++i) {
    const gh_player_reel_attack *a = &reel_attacks[i];
    if (a->shape == shape)
      return (!state || (state & 0xff00ffffu) == (uint32_t)a->action << 8) &&
             word(p + 0x1668 + 4 * side) == a->power && word(p + 0x1670 + 4 * side) == a->effect &&
             ((unsigned)p[0x1680 + 2 * side] | (unsigned)p[0x1681 + 2 * side] << 8) == a->flags;
  }
  return 0;
}

int gh_player_command7_give_side(const gh_title_player_view *player,unsigned side)
{
 return reel_give_side(player,side,0x16);
}

int gh_player_radial_give_side(const gh_title_player_view *player,unsigned side)
{
 return reel_give_side(player,side,0xe);
}

/* 10E3BC/E4 issue identical slots. PL00 1B4 only activates side zero. */
static int evade_strike_box(const gh_title_player_view *player)
{
    const uint8_t *p=player->bytes;
    if(player->original_vtable214!=0x41d220||word(p+0x214)!=0x41d220||
       (word(p+0x2fe)&0xffff)!=0x100||word(p+0x2f4)!=0x00010d00||
       (word(p+0x3ac)&0xffff)!=1||word(p+0x1680)!=0x000a000a)return 0;
    float scale;
    memcpy(&scale,p+0x600,4);
    return scale>=1&&scale<=2.4f&&word(p+0x1664)==2&&
        word(p+0x1668)==(uint32_t)(8*scale)&&word(p+0x166c)==word(p+0x1668)&&
        word(p+0x1670)==0x18&&word(p+0x1674)==0x18&&!word(p+0x1678)&&!word(p+0x167c);
}

gh_hitarea_status gh_player_attack_hitarea_0010a438(
    const gh_title_player_view *player, const gh_hitarea_object give[5], uint32_t *frontier) {
    if (!frontier) return GH_HITAREA_ARGUMENT;
    *frontier = 0;
    if (!player || !player->bytes || player->size < 0x1684)
        return stop(frontier, 0x10a438, GH_HITAREA_ARGUMENT);
    const uint8_t *p = player->bytes;
    const unsigned flags = p[0x3ac] & 3;
    if (!flags) return GH_HITAREA_OK;

    const unsigned side = (flags & 1) ? 0 : 1;
    const unsigned shape_class = word(p + 0x1660 + side * 4);
    const int known_side=gh_player_combo_motion_shape_supported(word(p+0x5e8),side,
        shape_class,word(p+0x1670+side*4));
    const int kick=shape_class==7&&known_side;
    const int back_circle=shape_class==6&&known_side;
    /* 41BB70[0A] -> 10AAD0, shared 10B264 size setter on the +5D0 box. */
    const int tall_box=shape_class==0xa&&known_side;
    /* The original jump-table case 17h at 10AE28 uses the caller's power and effect. */
    const int centered_box = shape_class == 0x17;
    /* Original41BB70[25/26]: rear cylinder and rear-prompt box. */
    const int rear_cylinder = shape_class == 0x25;
    const int rear_box = shape_class == 0x26;
    /* 41BB70[16h]->10A86C, the recovered 112318 command7 producer.
     * The completion frame can already have cleared the original state. */
    /* 10ACE8 enters the cylinder tail. 10AD10 enters the box tail. */
    const int wide=shape_class==0xf&&reel_give_side(player,side,0xf);
    const int forward=shape_class==0x10&&reel_give_side(player,side,0x10);
    const int radial=shape_class==0xe&&gh_player_radial_give_side(player,side);
    const int command7=shape_class==0x16&&gh_player_command7_give_side(player,side);
    /* 41BB70[2] -> 10A768 sets local (0,0,.7), then 10ADC8
     * publishes a 1.8 x .8 x 1.8 box with the original yaw vector. */
    const int strike=shape_class==2&&evade_strike_box(player);
    if (shape_class > 1 && !rear_cylinder && !rear_box && !strike && !kick && !back_circle && !tall_box &&
        !centered_box && !command7 && !radial && !wide && !forward)
      return stop(frontier, 0x10a608, GH_HITAREA_UNSUPPORTED);
    if (!give) return stop(frontier, 0x10a438, GH_HITAREA_ARGUMENT);

    const unsigned order[] = {1, 2, 0, 3, 4};
    gh_collision_pair_shape shapes[5];
    for (unsigned i = 0; i < 5; ++i) {
        gh_title_player_view *owner;
        const uint8_t *node;
        if (give[i].fallback || give[i].group != 1 || give[i].size < 0x50 ||
            gh_hitarea_object_actor(&give[i], &owner) || owner != player ||
            gh_hitarea_node_at(&give[i], 0, &node, &shapes[i]) ||
            word(shapes[i].record + 0xe0) != (i == 4 ? 4u : 2u))
            return stop(frontier, 0x10a438, GH_HITAREA_ARGUMENT);
        for (unsigned j = 0; j < i; ++j) {
            if (give[i].bytes == give[j].bytes)
                return stop(frontier, 0x10a438, GH_HITAREA_ARGUMENT);
        }
    }

    float euler[3], rotation[16], multiplier;
    memcpy(euler, p + 0x100, sizeof(euler));
    if (rear_cylinder) {
      /*10B1C4: add binary32 pi, then the shared signed-angle wrap. */
      fenv_t angle_env;
      if (feholdexcept(&angle_env))
        return GH_HITAREA_UNSUPPORTED;
      if (fesetround(FE_TONEAREST)) {
        (void)fesetenv(&angle_env);
        return GH_HITAREA_UNSUPPORTED;
      }
      volatile float yaw = euler[1] + 3.1415927410125732421875f;
      const int failed = gh_id_angle_reference_001f7d48(yaw, &euler[1]);
      if (fesetenv(&angle_env) || failed)
        return stop(frontier, 0x1f7d48, GH_HITAREA_UNSUPPORTED);
    }
    if (gh_actor_matrix_rotation_00147728(euler, 0, rotation, GH_STATIC_BINARY32_REFERENCE, frontier))
        return GH_HITAREA_UNSUPPORTED;
    int32_t power;
    memcpy(&power, p + 0x1668 + side * 4, sizeof(power));
    memcpy(&multiplier, p + 0x1610, sizeof(multiplier));
    fenv_t saved;
    if (feholdexcept(&saved)) return stop(frontier, 0x10a5d4, GH_HITAREA_UNSUPPORTED);
    if (fesetround(FE_TONEAREST)) {
        (void)fesetenv(&saved);
        return stop(frontier, 0x10a5d4, GH_HITAREA_UNSUPPORTED);
    }
    volatile float converted = (float)power;
    volatile float scaled = converted * multiplier;
    if (fesetenv(&saved) || !isfinite(scaled) ||
        scaled < -2147483648.0f || scaled >= 2147483648.0f)
        return stop(frontier, 0x10a5e4, GH_HITAREA_UNSUPPORTED);
    power = (int32_t)scaled;

    const float offset1[3] = {0.0f, 1.3f, 0.2f};
    const float offset2[3] = {0.0f, 0.8f, 0.2f};
    const float base_box[3] = {0.0f, 1.3f, 0.0f};
    const float active_box[3] = {0.0f,
                                 rear_box || centered_box || strike || tall_box || forward ? 0.0f
                                 : shape_class                                 ? 0.5f
                                                                               : 0.9f,
                                 centered_box ? 0.0f
                                 : rear_box || forward ? 1.0f
                                              : 0.7f};
    const float box_size[3] = {
        rear_box ? 0.8f : centered_box || forward ? 2.0f : tall_box ? 0.8f : shape_class ? 1.8f : 0.7f,
        forward ? 2.2f : centered_box ? 2.0f : tall_box ? 2.2f : strike ? 0.8f : shape_class ? 1.5f : 1.0f,
        rear_box || centered_box || forward ? 2.0f : shape_class && !tall_box ? 1.8f : 1.2f
    };
    for (unsigned i = 0; i < 5; ++i) {
        uint8_t *object = give[order[i]].bytes;
        memcpy(object + 0x44, p + 0x1680 + side * 2, 2);
        memcpy(object + 0x40, p + 0x1678 + side * 4, 4);
    }
    if (gh_collision_pair_shape_offset_002bb258(&shapes[1], offset1, frontier) ||
        gh_collision_pair_shape_offset_002bb258(&shapes[2], offset2, frontier) ||
        gh_collision_pair_shape_offset_002bb258(&shapes[4], base_box, frontier))
        return GH_HITAREA_UNSUPPORTED;

    if(radial){
        /* 41BB70[0E] -> 10ACA0, first object at +5B0 and a zero vector. */
        int16_t index;
        memcpy(&index,p+0x5b4,sizeof(index));
        uint8_t *area=give[0].bytes;
        memcpy(area+0x46,p+0x1670+side*4,2);
        gh_hitarea_status status=gh_hitarea_object_set_active_001fd668(&give[0],1,frontier);
        if(status)return status;
        status=gh_hitarea_object_set_node_scalar_001fd7b0(&give[0],index,0x40c00000u,frontier);
        if(status)return status;
        memcpy(area+0x4c,&power,4);
        memset(area+0x10,0,12);
        return GH_HITAREA_OK;
    }
    if(command7){
        const float offset[3]={0,.9f,.5f};
        if(gh_collision_pair_shape_offset_002bb258(&shapes[1],offset,frontier))return GH_HITAREA_UNSUPPORTED;
    }
    if (rear_cylinder) {
      const float offset[3] = {0, 1.3f, -.5f};
      if (gh_collision_pair_shape_offset_002bb258(&shapes[1], offset, frontier))
        return GH_HITAREA_UNSUPPORTED;
    }
    if (rear_cylinder || kick || back_circle || command7 || wide) {
      /* Class 7 enters 10A9AC and class 6 enters 10AF5C. Both keep the
         * common center and select the first attack cylinder. */
      int16_t shape_index;
      memcpy(&shape_index, p + 0x5bc, sizeof(shape_index));
      uint8_t *cylinder = give[1].bytes;
      memcpy(cylinder + 0x46, p + 0x1670 + side * 4, 2);
      gh_hitarea_status status = gh_hitarea_object_set_active_001fd668(&give[1], 1, frontier);
      if (status)
        return status;
      const uint32_t radius = rear_cylinder ? 0x3f4ccccdu
                              : wide        ? 0x3f800000u
                              : command7    ? 0x3e99999au
                              : kick        ? 0x3f333333u
                                            : 0x3fc00000u;
      status = gh_hitarea_object_set_node_scalar_001fd7b0(&give[1], shape_index, radius, frontier);
      if (status)
        return status;
      memcpy(cylinder + 0x4c, &power, sizeof(power));
      memcpy(cylinder + 0x10, rotation + 8, 12);
      return GH_HITAREA_OK;
    }
    if (gh_collision_pair_shape_offset_002bb258(&shapes[4], active_box, frontier))
        return GH_HITAREA_UNSUPPORTED;
    uint8_t *box = give[4].bytes;
    memcpy(box + 0x46, p + 0x1670 + side * 4, 2);
    gh_hitarea_status status = gh_hitarea_object_set_active_001fd668(&give[4], 1, frontier);
    if (status) return status;
    memcpy(box + 0x4c, &power, sizeof(power));
    if(centered_box)memset(box + 0x10, 0, 12); /* 10AE60 copies original 747B00's zero vector. */
    else memcpy(box + 0x10, rotation + 8, 12);
    /* 1FD820 dispatches to box VT+3C = 2BAAA8 (SetSize). */
    return gh_collision_pair_box_size_002baaa8(&shapes[4],box_size,frontier)?
        GH_HITAREA_UNSUPPORTED:GH_HITAREA_OK;
}
