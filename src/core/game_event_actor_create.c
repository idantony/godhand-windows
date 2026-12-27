#include "game_event_actor_create.h"
#include "game_enemy_row2.h"

#include <string.h>

static uint16_t half(const uint8_t *p) {
    return (uint16_t)(p[0] | (unsigned)p[1] << 8);
}

static uint32_t word(const uint8_t *p) {
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static void put(uint8_t *p, uint32_t value) {
    for (unsigned i = 0; i < 4; ++i) p[i] = (uint8_t)(value >> (i * 8));
}

static gh_game_event_status component(gh_event_components *components, unsigned index,
                                      uint32_t offset, size_t size, gh_event_component_view *view) {
    if (!components || !components->constructed || gh_event_component_at(components, index, view) ||
        !view->bytes || view->original_offset != offset || view->size != size) return GH_EVENT_ARGUMENT;
    return GH_EVENT_OK;
}

static int same(const gh_event_actor_create_bindings *a, const gh_event_actor_create_bindings *b) {
    return a->components == b->components && a->data == b->data && a->heap == b->heap && a->pools == b->pools &&
           a->objects == b->objects && a->global_threads == b->global_threads && a->save.bytes == b->save.bytes &&
           a->save.size == b->save.size && a->object_view == b->object_view && a->context == b->context &&
           a->factory == b->factory && a->factory_context == b->factory_context &&
           a->initialize == b->initialize && a->extra == b->extra && a->extra_context == b->extra_context &&
           a->row_limit == b->row_limit && a->finish == b->finish &&
           a->room_enemy_slots == b->room_enemy_slots;
}

static gh_game_event_status suspend_unneeded(gh_event_actor_create *s, uint32_t *frontier) {
    const gh_event_actor_create_bindings *b = &s->bindings;
    gh_event_component_view env;
    if (component(b->components, 0, 0xd200, 0x44, &env)) return GH_EVENT_ARGUMENT;
    if (word(env.bytes + 0x28) & 0x40000000u) return GH_EVENT_OK;

    const gh_room_vector *objects;
    if (gh_room_registry_view(b->pools, 0x754c30, &objects)) return GH_EVENT_BOUNDS;
    for (; s->object_cursor < objects->count; ++s->object_cursor) {
        const uint8_t *entry = (const uint8_t *)objects->allocation.pointer + s->object_cursor * 4;
        gh_title_player_view object = {0};
        uint32_t child = 0;
        gh_game_event_status status = b->object_view(b->context, word(entry), &object, &child);
        if (status) {
            if (frontier && child) *frontier = child;
            return status;
        }
        if (!object.bytes || object.size < 0x300) return GH_EVENT_BOUNDS;
        const uint16_t kind = half(object.bytes + 0x2fe);
        if (kind && (kind < 0x300 || kind >= 0x500 || kind == 0x376)) {
            put(object.bytes + 0x250, word(object.bytes + 0x250) | 0x8000u);
        }
    }
    return GH_EVENT_OK;
}

static int hex_digit(uint8_t c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

static gh_game_event_status actor_source_kind(const uint8_t *info, uint16_t *kind) {
    const int hi = hex_digit(info[2]), lo = hex_digit(info[3]);
    if (hi < 0 || lo < 0) return GH_EVENT_UNSUPPORTED;
    if (info[0] == 'e' && info[1] == 'l') *kind = (uint16_t)(0x600 + hi * 16 + lo);
    else if (info[0] == 'e' && info[1] == 'm') *kind = (uint16_t)(0x200 + hi * 16 + lo);
    else if (info[0] == 'o' && info[1] == 'm') *kind = (uint16_t)(0x300 + hi * 16 + lo);
    else if (info[0] == 'o' && info[1] == 'l') *kind = (uint16_t)(0x400 + hi * 16 + lo);
    else return GH_EVENT_UNSUPPORTED;
    return GH_EVENT_OK;
}

/* Both authored scenes use the same EL10 family in rows 3 through 5. */
int gh_event_actor_ev05_ev06_source_kind(int32_t event,size_t row,uint16_t source)
{
    return ((event==5||event==6)&&row>=3&&row<=5&&source==0x610+row-3)||
        (row==6&&((event==5&&source==0x654)||(event==6&&source==0x653)));
}

/* Original EV07 DAT rows shared with the event REL's recovered EV04 leaves. */
int gh_event_actor_ev07_shared_source_kind(int32_t event,size_t row,uint16_t source,uint8_t code)
{
    static const uint16_t kinds[]={
        0x610,0x611,0x612,0x615,0x616,0x617,0x618,0x61a,
        0x620,0x621,0x622,0x625,0x626,0x627,0x660,0x660,0x661
    };
    return event==7&&row<sizeof(kinds)/sizeof(*kinds)&&source==kinds[row]&&code==(row==15);
}

/* EV08 actor row 7 is EL5B code zero. Its 312C44 factory and REL1E44
 * ExtraInitialize take the ordinary event actor and one-body path. */
int gh_event_actor_ev08_el5b(int32_t event,size_t row,uint16_t source,uint8_t code)
{
    return event==8&&row==7&&source==0x65b&&!code;
}

/* These exact source/code rows take the recovered ordinary Event actor class.
 * EL05's jacket branch is shared with the original EV02 row. */
int gh_event_actor_authored_03_09_10(int32_t event,size_t row,uint16_t source,uint8_t code)
{
 static const uint16_t ev03[]={0x605,0x606,0x607,0x60a,0x60b,0x60c,0x641,0x642,0x646,0x647,0x652,0x668,0x668,0x367};
 static const uint16_t ev09[]={0x600,0x601,0x602,0x610,0x611,0x612,0x630,0x634,0x63b,0x460};
 static const uint16_t ev10[]={0x600,0x601,0x602,0x610,0x611,0x612,0x656};
 const uint16_t *k=event==3?ev03:event==9?ev09:event==0x10?ev10:NULL;
 const size_t count=event==3?sizeof(ev03)/sizeof(*ev03):event==9?sizeof(ev09)/sizeof(*ev09):event==0x10?sizeof(ev10)/sizeof(*ev10):0;
 return k&&row<count&&source==k[row]&&code==(event==3&&row==12);
}
/* The same REL1A30 leaves are shared by the two R002 scenes. */
int gh_event_actor_authored_source_kind(int32_t event,size_t row,uint16_t source,uint8_t code)
{
  /* EV29/40/5C/7A actor-info occurrences are all zero. Event.rel 0470
   * excludes EM66 from EmdManager lookup. EL21/22 attach to EL20. */
  /* REL0470 excludes EM76; REL04D0 maps its event body to EL4D. */
  /* Original fourth-stage interludes: actor occurrence codes select
   * distinct Event rows, retaining the mounted actor resources. */
  if (event == 0x19) {
    static const uint16_t kinds[] = {0x610, 0x611, 0x612, 0x615, 0x616, 0x617, 0x61a, 0x620, 0x621,
                                     0x622, 0x625, 0x626, 0x627, 0x660, 0x660, 0x661, 0x662};
    return row < 17 && source == kinds[row] && code == (row == 14);
  }
  if (event == 0x20) {
    static const uint16_t kinds[] = {0x600, 0x601, 0x602, 0x60a, 0x60b, 0x60c, 0x625, 0x626,
                                     0x627, 0x634, 0x636, 0x637, 0x665, 0x66a, 0x67b, 0x67b,
                                     0x67b, 0x67c, 0x67c, 0x67c, 0x67d, 0x67d, 0x67d, 0x67e};
    const unsigned expected = row >= 14 && row <= 22 ? (unsigned)(row - 14) % 3u : 0;
    return row < 24 && source == kinds[row] && code == expected;
  }
  /* R500's first scene has two independent EL71 instances. The
   * four EM rows are resolved from room packs by REL0470 below. */
  if (event == 0x5d)
    return row < 2 && source == 0x671 && code == row;
  if (event == 0x5f) {
    static const uint16_t kinds[] = {0x634, 0x66e, 0x671};
    return row < 3 && !code && source == kinds[row];
  }
  if (event == 0x7b) {
    static const uint16_t kinds[] = {0x600, 0x601, 0x602, 0x276};
    return row < 4 && source == kinds[row] && !code;
  }
  /* EV30 retains the same two three-part actors as the EV29 intro.
   * EV31 only has the player group. Both use the original cut data. */
  if (event == 0x30 || event == 0x31) {
    static const uint16_t kinds[] = {0x600, 0x601, 0x602, 0x620, 0x621, 0x622};
    return row < (event == 0x30 ? 6u : 3u) && source == kinds[row] && !code;
  }
  if (event == 0x29) {
    static const uint16_t kinds[] = {0x600, 0x601, 0x602, 0x620, 0x621, 0x622, 0x62a, 0x266};
    return row < sizeof(kinds) / sizeof(*kinds) && source == kinds[row] && !code;
  }
  /* User ISO EV36/37/4A actor-info rows, code byte zero throughout.
   * EM75 remains a packed enemy through original REL0470, unlike EM76. */
  if (event == 0x36 || event == 0x37) {
    static const uint16_t ev36[] = {0x600, 0x601, 0x602, 0x635, 0x275};
    static const uint16_t ev37[] = {0x600, 0x601, 0x602, 0x65e, 0x275};
    return row < 5 && !code && source == (event == 0x36 ? ev36[row] : ev37[row]);
  }
  if (event == 0x4b) {
    static const uint16_t kinds[] = {0x600, 0x601, 0x602, 0x65f, 0x208, 0x20b, 0x21c, 0x366, 0x367};
    return row < 9 && !code && source == kinds[row];
  }
  if (event == 0x4a) {
    static const uint16_t kinds[] = {0x600, 0x601, 0x602, 0x208, 0x20b, 0x21c, 0x366, 0x367};
    return row < 8 && !code && source == kinds[row];
  }
  if ((event == 0x40 || event == 0x5c || event == 0x7a) && row < 3)
    return !code && source == 0x600u + row;
  if (event == 0x40)
    return !code && ((row == 3 && source == 0x670) || (row == 4 && source == 0x675));
  if (event == 0x5c)
    return !code && row == 5 && source == 0x36f;
  if (event == 0x7a)
    return !code && ((row == 3 && source == 0x66b) || (row == 5 && source == 0x378));
  if (event == 0x6b) {
    static const uint16_t kinds[] = {0x600, 0x601, 0x602, 0x211, 0x3b8, 0x3b8, 0x3b9, 0x3b9, 0x3ba};
    return row < sizeof(kinds) / sizeof(*kinds) && source == kinds[row] && code == (row == 5 || row == 7);
  }
  if (event == 0x8b)
    return row < 3 && source == 0x600u + row && !code;
  /* Original R603 first-visit EV6C, preceding the later EV6F exit. */
  static const uint16_t ev6c[] = {0x600, 0x601, 0x602, 0x270, 0x271, 0x272, 0x273, 0x274};
  if (event == 0x6c || event == 0x3b || event == 0x3c)
    return row < sizeof(ev6c) / sizeof(*ev6c) && source == ev6c[row] && !code;

  /* Verified original ISO EV6F and EV4C actor-info tables; each row's
  * occurrence byte is zero. Shared native factory/extra leaves retain
  * their real resources and full create/initialize/retire operations. */
  static const uint16_t ev6f[] = {0x600, 0x601, 0x602, 0x615, 0x616, 0x617};
  static const uint16_t ev4c[] = {0x625, 0x626, 0x627, 0x641, 0x642, 0x646, 0x648, 0x64a, 0x366, 0x367};
  if (event == 0x6f)
    return row < sizeof(ev6f) / sizeof(*ev6f) && source == ev6f[row] && !code;
  if (event == 0x4c)
    return row < sizeof(ev4c) / sizeof(*ev4c) && source == ev4c[row] && !code;

  static const uint16_t ev32[] = {0x600, 0x601, 0x602, 0x60a, 0x60b, 0x60c, 0x625, 0x626, 0x627, 0x67a};
  if (event == 0x32)
    return row < 10 && source == ev32[row] && !code;
  static const uint16_t ev34[] = {0x600, 0x601, 0x602, 0x60a, 0x60b, 0x60c,
                                  0x625, 0x659, 0x26a, 0x26b, 0x26c, 0x26c};
  if (event == 0x34)
    return row < 12 && source == ev34[row] && code == (row == 11);
  static const uint16_t ev11[] = {0x610, 0x611, 0x612, 0x615, 0x616, 0x617, 0x618, 0x620, 0x621,
                                  0x622, 0x625, 0x626, 0x627, 0x660, 0x660, 0x661, 0x662, 0x674};
  static const uint16_t ev12[] = {0x600, 0x601, 0x602, 0x60a, 0x60b, 0x60c, 0x657};
  /* Original EV16 info table C0, seven rows, each occurrence code zero. */
  static const uint16_t ev16[] = {0x600, 0x601, 0x602, 0x60a, 0x60b, 0x60c, 0x665};
  if (event == 0x16)
    return row < sizeof(ev16) / sizeof(*ev16) && source == ev16[row] && !code;
  /* Original EV15 actor-info table0x140:18 rows. EL1A is a
   * separate one-body actor; the second EL60 alone has code1. */
  static const uint16_t ev15[] = {0x610, 0x611, 0x612, 0x615, 0x616, 0x617, 0x618, 0x61a, 0x620,
                                  0x621, 0x622, 0x625, 0x626, 0x627, 0x660, 0x660, 0x661, 0x662};
  if (event == 0x15)
    return row < sizeof(ev15) / sizeof(*ev15) && source == ev15[row] && code == (row == 15);

  /* EV13 reuses EV11 EL15..18, then three REL1E44 props and EL76. */
  static const uint16_t ev13[] = {0x600, 0x601, 0x602, 0x615, 0x616, 0x617,
                                  0x618, 0x658, 0x663, 0x664, 0x676};
  /* EV14 retains the first six rows and replaces EL18 and the props
  * with a single EL5A. EL15 still owns its EM53 accessory. */
  static const uint16_t ev14[] = {0x600, 0x601, 0x602, 0x615, 0x616, 0x617, 0x65a};
  static const uint16_t ev17[] = {0x600, 0x601, 0x602, 0x625, 0x626, 0x627, 0x65c};
  /* EV33 repeats the first six EV17 actors and loads two more EL models.
  * Its final two EM6C instances have distinct occurrence codes. */
  static const uint16_t ev33[] = {0x600, 0x601, 0x602, 0x625, 0x626, 0x627,
                                  0x66f, 0x67a, 0x26a, 0x26b, 0x26c, 0x26c};
  static const uint16_t ev8a[] = {0x625, 0x626, 0x627, 0x67a};
  if (event == 0x8a)
    return row < 4 && source == ev8a[row] && !code;
  if (event == 0x33)
    return row < sizeof(ev33) / sizeof(*ev33) && source == ev33[row] && code == (row == 11);
  static const uint16_t ev21[] = {0x600, 0x601, 0x602, 0x603, 0x610, 0x611, 0x612};
  static const uint16_t ev22[] = {0x600, 0x601, 0x602, 0x610, 0x611, 0x612};
  static const uint16_t ev23[] = {0x615, 0x616, 0x617, 0x618, 0x620, 0x621,
                                  0x622, 0x625, 0x626, 0x627, 0x660};
  if (event == 0x23)
    return !code && row < sizeof(ev23) / sizeof(*ev23) && source == ev23[row];
  static const uint16_t ev24[] = {0x600, 0x601, 0x602, 0x60a, 0x60b, 0x60c, 0x659, 0x665, 0x666, 0x3c7};
  if (event == 0x24)
    return !code && row < sizeof(ev24) / sizeof(*ev24) && source == ev24[row];
  static const uint16_t ev27[] = {0x620, 0x621, 0x622, 0x625, 0x626, 0x627, 0x661};
  if (event == 0x27)
    return !code && row < sizeof(ev27) / sizeof(*ev27) && source == ev27[row];
  static const uint16_t ev28[] = {0x600, 0x601, 0x602, 0x63a, 0x63b, 0x63c, 0x665, 0x666, 0x672, 0x673};
  if (event == 0x28)
    return !code && row < sizeof(ev28) / sizeof(*ev28) && source == ev28[row];
  static const uint16_t ev25[] = {0x600, 0x601, 0x602, 0x615, 0x616, 0x617, 0x618, 0x263, 0x264, 0x369};
  static const uint16_t ev26[] = {0x600, 0x601, 0x602, 0x615, 0x616, 0x617, 0x618,
                                  0x634, 0x636, 0x637, 0x638, 0x380, 0x380};
  if (event == 0x17 || event == 0x18)
    return row < (event == 0x17 ? 7u : 6u) && source == ev17[row] && !code;
  if (event == 0x21)
    return row < sizeof(ev21) / sizeof(*ev21) && source == ev21[row] && !code;
  if (event == 0x22)
    return row < sizeof(ev22) / sizeof(*ev22) && source == ev22[row] && !code;
  /* Event REL 0470 returns zero for 263..266, even though these
  * IDs name enemies. Their own event resources bypass the EMS pack scan. */
  if (event == 0x25)
    return row < sizeof(ev25) / sizeof(*ev25) && source == ev25[row] && !code;
  if (event == 0x26)
    return row < sizeof(ev26) / sizeof(*ev26) && source == ev26[row] && code == (row == 12);
  if (event == 0x14)
    return row < sizeof(ev14) / sizeof(*ev14) && source == ev14[row] && !code;
  if (event == 0x13)
    return row < sizeof(ev13) / sizeof(*ev13) && source == ev13[row] && !code;
  /* EV3A EL5A/5D and OMA9 take REL1E44 and REL1C84 respectively. */
  if (event == 0x3a)
    return !code && ((row == 3 && source == 0x65a) || (row == 4 && source == 0x65d) ||
                     (row == 6 && source == 0x3a9));
  if (event == 0x11)
    return row < sizeof(ev11) / sizeof(*ev11) && source == ev11[row] && code == (row == 14);
  if (event == 0x12)
    return row < sizeof(ev12) / sizeof(*ev12) && source == ev12[row] && !code;
  return gh_event_actor_authored_03_09_10(event, row, source, code);
}
int gh_event_actor_authored_accessory(const gh_event_actor_create_request *q)
{
 const uint8_t *info;
 if(!q||!q->data||!q->data->components||gh_event_actor_info_at(q->data,q->actor_index,&info)||info[4])return 0;
 const int32_t event=q->data->components->event_no;
 /* REL1A30's EL15/EL1A reuse the two distinct EM53 attachment
  * slots, and EL25 creates its original EL28 child at parent part17. */
 if (event == 0x19) {
   return (q->source_kind == 0x253 && ((q->actor_index == 3 && !memcmp(info, "el15", 4)) ||
                                       (q->actor_index == 6 && !memcmp(info, "el1a", 4)))) ||
          (q->source_kind == 0x628 && q->actor_index == 10 && !memcmp(info, "el25", 4));
 }
 if (event == 0x27)
   return q->source_kind == 0x628 && q->actor_index == 3 && !memcmp(info, "el25", 4);
 if (event == 0x23)
   return (q->source_kind == 0x253 && !q->actor_index && !memcmp(info, "el15", 4)) ||
          (q->source_kind == 0x628 && q->actor_index == 7 && !memcmp(info, "el25", 4));
 if (event == 0x20 && q->source_kind == 0x628 && q->actor_index == 6 && !memcmp(info, "el25", 4))
   return 1;
 if (event == 0x15) {
   return (q->source_kind == 0x253 && ((q->actor_index == 3 && !memcmp(info, "el15", 4)) ||
                                       (q->actor_index == 7 && !memcmp(info, "el1a", 4)))) ||
          (q->source_kind == 0x628 && q->actor_index == 11 && !memcmp(info, "el25", 4));
 }

 if(q->source_kind==0x253&&!memcmp(info,"el15",4))
  return q->actor_index==3&&(event==0x6f||event==0x11||event==0x13||event==0x14||event==0x25||event==0x26);
 return q->source_kind == 0x628 && !memcmp(info, "el25", 4) &&
        ((event == 0x4c && q->actor_index == 0) ||
         ((event == 0x32 || event == 0x34) && q->actor_index == 6) ||
         (event == 0x8a && q->actor_index == 0) || (event == 0x11 && q->actor_index == 10) ||
         ((event == 0x17 || event == 0x18 || event == 0x33) && q->actor_index == 3));
}
int gh_event_actor_el05_jacket(int32_t event,size_t row)
{return (event==2&&row==3)||(event==3&&row==0);}

int gh_event_actor_ev04_source_kind(uint16_t kind)
{
    return (kind >= 0x610 && kind <= 0x612) || (kind >= 0x615 && kind <= 0x618) ||
        (kind >= 0x620 && kind <= 0x622) || (kind >= 0x625 && kind <= 0x627) ||
        (kind >= 0x660 && kind <= 0x662);
}

/* EV2C's two original non-enemy rows take the same REL1A30 default
 * prop category/layer-hide tail as EV1B's props. */
int gh_event_actor_ev2c_prop(int32_t event,size_t row,uint16_t source,uint8_t code)
{ return event==0x2c&&!code&&((row==4&&source==0x358)||(row==5&&source==0x3b7)); }

/* Authored EV2A rows 6/7 use Event.rel+1A30's ordinary prop tail.
 * The three preceding enemies are selected from the actual room pack below. */
int gh_event_actor_r203_prop(int32_t event,size_t row,uint16_t source,uint8_t code)
{
    if(code)return 0;
    /* The two-cut EV2D uses ordinary prop instances from the disc.
     * Its OMDA is an event actor, separate from the subsequent prize. */
    /* EV5E's B1 and DA are scene props. REL084C creates the real
     * reward only after the event has released both of them. */
    if(event==0x5e)return (row==4&&source==0x3b1)||(row==5&&source==0x3da);
    if (event == 0x2d)
      return (row == 1 && source == 0x358) || (row == 2 && source == 0x35b) ||
             (row == 3 && source == 0x3da);
    /*EV5B row2 is the original OM6F prop, Event.rel1A30 category0.
     * Reuse the same native prop factory/ExtraInitialize path as EV2A/B. */
    if (event == 0x5a)
      return row == 8 && source == 0x36f;
    if (event == 0x5b)
      return row == 2 && source == 0x36f;
    if(event==0x2b){
        if(row==6)return source==0x321;
        return (row==7&&source==0x366)||(row==8&&source==0x367);
    }
    if(event==0x4b)return (row==7&&source==0x366)||(row==8&&source==0x367);
    return (event==0x2a||event==0x4a)&&((row==6&&source==0x366)||(row==7&&source==0x367));
}

uint16_t gh_event_actor_pack_dependency(int32_t event, size_t row, uint16_t source, uint8_t code)
{
  /* Event.rel07B8: CBD0[24B-227] -> 0834 sets the pack lookup
   * dependency to 216. The event row retains its EM4B identity. */
  if(event==0x5d && row==4 && source==0x24b && !code)return 0x216;
  if ((event == 0x6c || event == 0x3b || event == 0x3c) && row >= 3 && row <= 7 && source == 0x270 + row - 3 && !code)
    return source >= 0x271 && source <= 0x273 ? 0x270 : source;
  return source;
}
int gh_event_actor_packed_enemy(int32_t event,size_t row,uint16_t source,uint8_t code)
{
  /* REL470 includes70..74 in the room EmdManager pack branch.
   * REL7B8 has already normalized71/72/73 before GetEm00CharIndex. */
  if (event == 0x5d) {
    static const uint16_t kinds[] = {0x203, 0x20a, 0x24b, 0x2a2};
    return row >= 2 && row < 6 && !code && source == kinds[row - 2];
  }
  if (event == 0x5e)
    return row == 3 && !code && source == 0x2a2;
  if (event == 0x5c)
    return !code && ((row == 3 && source == 0x20e) || (row == 4 && source == 0x217));
  if (event == 0x7a)
    return !code && row == 4 && source == 0x21f;
  if (event == 0x6b && row == 3 && source == 0x211 && !code)
    return 1;
  if ((event == 0x6c || event == 0x3b || event == 0x3c) && row >= 3 && row <= 7 && source == 0x270 + row - 3 && !code)
    return 1;
  /* Original EV5B actor-info has two EM17 instances, codes0/1.
     * The selected EmdManager pack supplies the real model occurrence;
     * retain the existing room-source capture and complete actor lifecycle. */
  if (event == 0x5a && row >= 3 && row <= 7) {
    static const uint16_t kinds[] = {0x202, 0x203, 0x216, 0x217, 0x217};
    return source == kinds[row - 3] && code == (row == 7);
  }
  if (event == 0x5b)
    return row < 2 && source == 0x217 && code == row;
  if (event == 0x21)
    return row == 7 && source == 0x260 && !code;
  if (event == 0x3a)
    return row == 5 && source == 0x278 && !code;
  if ((event == 0x36 || event == 0x37) && row == 4)
    return source == 0x275 && !code;
  if (event == 0x4b && row >= 4 && row <= 6) {
    static const uint16_t kinds[] = {0x208, 0x20b, 0x21c};
    return source == kinds[row - 4] && !code;
  }
  if ((event == 0x2a || event == 0x2b || event == 0x4a) && row >= 3 && row <= 5) {
    static const uint16_t kinds[] = {0x208, 0x20b, 0x21c};
    return source == kinds[row - 3] && !code;
  }
    if (event==0x2d)return !row && source==0x2a2 && !code;
    if(event==0x2c&&row<4){
        static const uint16_t kinds[]={0x200,0x202,0x20a,0x2a2};
        return source==kinds[row]&&!code;
    }
    if (event == 0x1a && row >= 3 && row <= 9) {
        static const uint16_t kinds[] = {0x200,0x200,0x203,0x203,0x20a,0x214,0x215};
        return source == kinds[row - 3] && code == (row == 4 || row == 6);
    }
    if (event == 0x1b && row >= 1 && row <= 4) {
        static const uint16_t kinds[] = {0x200,0x20a,0x20f,0x2a2};
        return source == kinds[row - 1] && code == 0;
    }
    return 0;
}

gh_game_event_status gh_event_actor_create_work_at(const gh_event_actor_create *s,
    size_t actor, const uint8_t **work, size_t *cut_offset) {
    if (!s || !s->stage || !work || !cut_offset) return GH_EVENT_ARGUMENT;
    const gh_event_data_prefix *data = s->bindings.data;
    const uint8_t *info;
    if (!data->actor_cuts_bound || gh_event_actor_info_at(data, actor, &info)) return GH_EVENT_BOUNDS;
    const size_t stride = (size_t)data->camera_count * 0x1c;
    if (data->actor_cut_table > data->bytes ||
        (actor + 1) * stride > data->bytes - data->actor_cut_table) return GH_EVENT_BOUNDS;
    *work = (const uint8_t *)s->work.pointer + actor * 0x48;
    *cut_offset = data->actor_cut_table + actor * stride;
    return GH_EVENT_OK;
}

gh_game_event_status gh_event_actor_create_task_status(const gh_event_actor_create *s, uint32_t *frontier) {
    if (frontier) *frontier = 0;
    if (!s || s->stage != 3) return GH_EVENT_ARGUMENT;
    if (frontier && s->task_error) *frontier = s->frontier;
    return s->task_error;
}

static gh_game_event_status create_row(gh_event_actor_create *s, size_t index) {
    const gh_event_actor_create_bindings *b = &s->bindings;
    gh_event_component_view actor;
    s->frontier = 0x297a48;
    if (component(b->components, 2, 0xcf00, 0x1c, &actor)) return GH_EVENT_ARGUMENT;
    const uint8_t *info;
    if (gh_event_actor_info_at(b->data, index, &info)) return GH_EVENT_BOUNDS;
    uint16_t source;
    s->frontier = 0x2c4c58;
    gh_game_event_status status = actor_source_kind(info, &source);
    if (status) return status;
    uint8_t *row = (uint8_t *)s->work.pointer + index * 0x48;
    put(row + 4, source);
    row[8] = actor.bytes[8] = info[4];

    s->frontier = 0x297a48;
    s->frontier_rel = 0x04d0;
    const int ev04_actor = b->components->event_no == 4 && gh_event_actor_ev04_source_kind(source);
    const int ev1b_el40 = b->components->event_no == 0x1b && index == 0 && source == 0x640;
    const int packed_enemy = gh_event_actor_packed_enemy(b->components->event_no,index,source,info[4]);
    const int ev1b_prop = b->components->event_no == 0x1b &&
        ((index == 5 && source == 0x338) || (index == 6 && source == 0x3bc));
    const int ev05_ev06_actor=!info[4]&&gh_event_actor_ev05_ev06_source_kind(b->components->event_no,index,source);
    const int ev07_actor=gh_event_actor_ev07_shared_source_kind(b->components->event_no,index,source,info[4]);
    const int ev08_actor=gh_event_actor_ev08_el5b(b->components->event_no,index,source,info[4]);
    const int ev2c_prop=gh_event_actor_ev2c_prop(b->components->event_no,index,source,info[4]);
    const int r203_prop=gh_event_actor_r203_prop(b->components->event_no,index,source,info[4]);
    const int authored=gh_event_actor_authored_source_kind(b->components->event_no,index,source,info[4]);
    if (!ev04_actor && !ev05_ev06_actor && !ev07_actor && !ev08_actor && !ev1b_el40 && !packed_enemy && !ev1b_prop && !ev2c_prop && !r203_prop && !authored &&
        (source < 0x600 || source > 0x602) && (source < 0x60a || source > 0x60c) &&
        (source < 0x605 || source > 0x607) && source != 0x630 && source != 0x631 && source != 0x634 && source != 0x639 &&
        source != 0x641 && source != 0x642 && source != 0x646 && source != 0x647 &&
        (source < 0x650 || source > 0x652) && source != 0x659 && source != 0x667 && source != 0x367) return GH_EVENT_UNSUPPORTED;
    const unsigned costume = gh_core_save_costume(b->save);
    uint16_t create = source;
    const int ev7b_el4d = authored && b->components->event_no == 0x7b && index == 3 && source == 0x276;
    if (ev7b_el4d) create = 0x64d;
    if ((source == 0x600 || source == 0x602) && costume >= 2 && costume < 8) {
        const uint16_t variants[] = {0x6f0, 0x6f2, 0x6f6};
        create = variants[(costume - 2) / 2] + (source == 0x602);
    }
    if ((source == 0x605 || source == 0x607) && costume >= 2 && costume < 8) {
        const uint16_t variants[] = {0x690, 0x693, 0x696};
        create = variants[(costume - 2) / 2] + (source == 0x607);
    }
    if (source == 0x652 && costume >= 2 && costume < 8) {
        const uint16_t variants[] = {0x692, 0x695, 0x698};
        create = variants[(costume - 2) / 2];
    }
    if (source == 0x60a) {
        gh_event_component_view env;
        if (component(b->components, 0, 0xd200, 0x44, &env)) return GH_EVENT_ARGUMENT;
        if (word(env.bytes) == 0x24) create = 0x609;
        else if (b->save.bytes[0xbc0] == 1) create = 0x6f4;
    }
    put(row + 0x40, create);
    gh_event_actor_create_request request = {
        .info = info, .work = row, .data = b->data, .actor_index = index, .source_kind = source,
        .create_kind = create, .resource_kind = ev7b_el4d ? create : source, .create_argument = 0xffff
    };
    s->frontier = 0x1fea00;
    gh_object_status lookup = GH_OBJECT_OK;
    if (packed_enemy) {
        /* REL+0EA8 selects the first room EmdManager pack whose
         * GetEm00CharIndex can supply this actor's model occurrence. */
        const uint16_t pack_dependency=gh_event_actor_pack_dependency(
            b->components->event_no,index,source,info[4]);
        const gh_stage_slots *slots = b->room_enemy_slots;
        s->frontier = 0x2ddea0;
        s->frontier_rel = 0;
        if (!slots || !slots->configured || !slots->records || slots->count != 32 ||
            slots->bytes < (size_t)slots->count * 0x5c) return GH_EVENT_ARGUMENT;
        for (uint32_t i = 0; i < slots->count; ++i) {
            const uint32_t pack = word(slots->records + (size_t)i * 0x5c + 0x20);
            if (pack != 0xffff && !gh_enemy_model_occurrence_002ddea0(pack, pack_dependency, &request.pack_index)) {
                request.packed_resource = 1;
                /* Original REL0EDC/0F48 uses selected pack s1 as the
                 * CreateEventObj resource/class argument, not source s0. */
                request.create_kind=request.resource_kind=(uint16_t)pack;
                put(row+0x40,pack);
                break;
            }
        }
        if (!request.packed_resource) {
            put(actor.bytes, word(actor.bytes) | 2u);
            return GH_EVENT_OK;
        }
    } else {
        lookup = gh_game_objects_find(b->objects, source, &request.loaded_resource);
        if (lookup != GH_OBJECT_OK && lookup != GH_OBJECT_MISSING) return GH_EVENT_CALLEE;
    }
    const uint16_t flags = half(row + 0x24) | (lookup == GH_OBJECT_MISSING ? 5 : 1);
    row[0x24] = (uint8_t)flags;
    row[0x25] = (uint8_t)(flags >> 8);
    s->pending = request;
    s->frontier = 0x312a80;
    s->frontier_rel = 0;
    if (b->factory) {
        int nonnull = 0;
        uint32_t child = 0;
        status = b->factory(b->factory_context, &s->pending, &nonnull, &child);
        if (status) {
            if (child) s->frontier = child;
            return status;
        }
        if (nonnull == 1) {
            // REL+0F84 dispatches actor vtable 44B528+44 before publishing its work row.
            s->frontier = 0x2b6768;
            if (b->initialize) {
                uint32_t handle = 0;
                child = 0;
                status = b->initialize(b->factory_context, &s->pending, &handle, &child);
                if (status) {
                    if (child) s->frontier = child;
                    return status;
                }
                if (!handle) {
                    s->frontier = 0x312778; // Actual virtual Init false calls delObj.
                    return GH_EVENT_UNSUPPORTED;
                }
                s->actor_handles[index] = handle;
                if (!index) s->first_actor_handle = handle;
                s->frontier = 0x297a48; // REL+1A30 ExtraInitialize, after row publication.
                s->frontier_rel = 0x1a30;
                if (b->extra) {
                    int original = 0;
                    child = 0;
                    status = b->extra(b->extra_context, &s->pending, handle, &original, &child);
                    if (status) {
                        if (child) s->frontier = child;
                        return status;
                    }
                    if (original == 1) {
                        return GH_EVENT_OK;
                    } else if (original == 0) {
                        s->frontier = 0x312778; // REL+10C4 calls delObj before clearing the work pointer.
                    } else {
                        return GH_EVENT_ARGUMENT;
                    }
                }
            }
        } else if (nonnull == 0) {
            // REL+1060..1078 marks the genuine failed actor and moves to the next row.
            row[0x24] &= (uint8_t)~4u;
            put(actor.bytes, word(actor.bytes) | 2u);
            s->frontier = 0x297a48; // Next actor iteration at REL+0DF8.
            s->frontier_rel = 0x0df8;
            return GH_EVENT_OK;
        } else {
            return GH_EVENT_ARGUMENT;
        }
    }
    return GH_EVENT_UNSUPPORTED;
}

static void create_task(void *context, int32_t argument) {
    gh_event_actor_create *s = context;
    s->task_entered = 1;
    s->task_error = argument == -1 ? GH_EVENT_OK : GH_EVENT_ARGUMENT;
    if (!s->task_error) {
        const size_t limit = s->bindings.row_limit ? s->bindings.row_limit : 1;
        for (; s->actor_cursor < s->bindings.data->actor_count && s->actor_cursor < limit; ++s->actor_cursor) {
            s->frontier_rel = 0;
            s->task_error = create_row(s, s->actor_cursor);
            if (s->task_error) break;
        }
        if (!s->task_error) {
            s->frontier = 0x297a48;
            s->frontier_rel = s->actor_cursor == s->bindings.data->actor_count ? 0x10f0 : 0x0df8;
            if (s->actor_cursor == s->bindings.data->actor_count && s->bindings.finish) {
                uint32_t child = 0;
                s->task_error = s->bindings.finish(s->bindings.extra_context, &child);
                if (s->task_error && child) s->frontier = child;
                if (!s->task_error) {
                    gh_event_component_view actor;
                    s->task_error = component(s->bindings.components, 2, 0xcf00, 0x1c, &actor);
                    if (!s->task_error) {
                        put(actor.bytes, word(actor.bytes) | 1);
                        s->frontier = s->frontier_rel = 0;
                        s->task_live = 0;
                        return;
                    }
                }
            } else {
                s->task_error = GH_EVENT_UNSUPPORTED;
            }
        }
    }
    // Preserve the suspended task and its work at the native factory boundary.
    while (gh_task_threads_sleep(s->bindings.global_threads, 1) == GH_THREAD_OK) {}
    s->task_live = 0;
}

gh_game_event_status gh_event_actor_create_start_002979f0(
    gh_event_actor_create *s, const gh_event_actor_create_bindings *b, uint32_t *frontier) {
    if (frontier) *frontier = 0x297a1c;
    if (!s || !b || !b->data || b->data->components != b->components || !b->data->actor_cuts_bound ||
        !b->heap || !b->pools || !b->objects || !b->global_threads || !b->object_view ||
        !b->save.bytes || b->save.size < GH_CORE_SAVE_BYTES) return GH_EVENT_ARGUMENT;
    if (s->stage && !same(&s->bindings, b)) return GH_EVENT_ARGUMENT;
    gh_event_component_view actor;
    if (component(b->components, 2, 0xcf00, 0x1c, &actor) || word(actor.bytes + 4) != b->data->actor_count) {
        return GH_EVENT_ARGUMENT;
    }
    if (!s->stage) {
        const size_t bytes = (size_t)b->data->actor_count * 0x48;
        if (bytes && gh_heap_allocate(b->heap, bytes, 16, &s->work)) return GH_EVENT_CALLEE;
        if (bytes) memset(s->work.pointer, 0, bytes);
        put(actor.bytes + 0x14, 0); // Native allocation is s->work.
        s->bindings = *b;
        s->task_slot = -1;
        s->stage = 1;
    }
    if (s->stage == 1) {
        if (frontier) *frontier = 0x297a40;
        gh_game_event_status status = suspend_unneeded(s, frontier);
        if (status) return status;
        s->stage = 2;
    }
    if (s->stage == 2) {
        if (frontier) *frontier = 0x2d5470;
        int32_t slot = -1;
        if (gh_task_threads_start(b->global_threads, -1, create_task, s, -1, &slot) || slot < 0) return GH_EVENT_CALLEE;
        put(actor.bytes, word(actor.bytes) & ~2u);
        s->task_slot = slot;
        s->task_live = 1;
        s->stage = 3;
    }
    if (frontier) *frontier = 0;
    return GH_EVENT_OK;
}

gh_game_event_status gh_event_actor_create_abort(gh_event_actor_create *s) {
    if (!s) return GH_EVENT_ARGUMENT;
    if (s->task_live) {
        if (gh_task_threads_cancel(s->bindings.global_threads, s->task_slot)) return GH_EVENT_CALLEE;
        s->task_live = 0;
    }
    if (s->work.pointer && gh_heap_release(s->bindings.heap, s->work)) return GH_EVENT_CALLEE;
    memset(s, 0, sizeof(*s));
    return GH_EVENT_OK;
}
