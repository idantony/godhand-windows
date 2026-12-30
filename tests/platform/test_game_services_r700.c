#include "../../src/platform/game_services.c"
#include "disc.h"
#include "game_stage.h"
#define C(x) do{if(!(x)){fprintf(stderr,"R700 line%d %s pc%x stage%u\n",__LINE__,#x,pc,s?s->r700_stage:0);exit(1);}}while(0)
static uint32_t pc;static gh_game_services *s;
static uint8_t *load(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
static unsigned running(void){unsigned n=0;for(unsigned i=0;i<16;i++)n+=!!s->scenario_records[i].running;return n;}
typedef struct{int done;gh_room_module_status result;}loader;
static void module_load(void*p,int32_t a){loader*c=p;C(!a);c->result=gh_room_module_load_002be708(&s->module,0x700);c->done=1;}
static void check_arena(void)
{
  uint32_t stop = 0;
  C(room_r700_arena_1b50(s, 5, &stop) && stop == 0x1c90);
  for (unsigned selected = 0; selected < 5; selected++) {
    uint8_t current[15];
    gh_at_native_unit unit;
    for (unsigned id = 0; id < 15; id++) {
      C(!gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) && unit.bytes);
      current[id] = unit.bytes[0x34] & 1u;
    }
    stop = 0;
    C(!room_r700_arena_1b50(s, selected, &stop) && !stop);
    for (unsigned id = 0; id < 15; id++) {
      C(!gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) && unit.bytes);
      C((unit.bytes[0x34] & 1u) == (id == 9 || id == 13 || id == 14 ? current[id] : 0));
    }
    C(!room_r700_arena_1d10(s, selected, &stop) && !stop);
    for (unsigned id = 0; id < 15; id++) {
      C(!gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) && unit.bytes);
      C((unit.bytes[0x34] & 1u) == current[id]);
    }
  }
}
static unsigned notice2470_half(const uint8_t *p)
{
  return (unsigned)p[0] | (unsigned)p[1] << 8;
}
/* Real R700 MSD1000 and the original2470 boundary. This isolated seam
 * deliberately has no sound/player-abort provider: it must preserve that
 * honest126770 frontier after publishing the message and stopping input. */
static void check_notice2470(const gh_bundle *room, const gh_bundle *language)
{
  gh_game_services *notice = calloc(1, sizeof(*notice));
  C(notice);
  gh_boot_work work = {.room = 0x700, .language = 1};
  uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &notice->title_player.view));
  w32(raw + 0x2f4, 0);
  notice->b.work = &work;
  gh_task_record32 record = {0};
  notice->scenario = (gh_task_manager){.records = &record, .count = 1, .capacity = 1, .current_index = -1};
  notice->scenario_scalar[0x112] = notice->scenario_scalar[0x113] = 255;
  gh_menu_state menu = {0};
  C(!gh_menu_load_tables_002ae990(&menu, language) &&
    !gh_scene_message_initialize_002aea18(&notice->scene_ui, &menu, room, 1));
  const gh_scene_scenario_view scene = {notice->scenario_scalar, sizeof(notice->scenario_scalar),
                                        &notice->scenario};
  uint32_t stop = 0;
  int active = 1;
  /* Not-start-ok cannot open a notice or increment soft depth. Outside a
  * task, its real sleep is an explicit boundary rather than fake success. */
  w32((uint8_t *)&work + 0x5e4, 0x40000000u);
  room_r700_area_task_body(notice, 0x2470, &stop);
  C(stop == 0x2d5aa0 && !u32(notice->scenario_scalar + 0xd8) &&
    !notice2470_half(notice->scenario_scalar + 0xe8));
  C(!gh_scenario_message_active_002c4350(scene, &notice->scene_ui, &active, &pc) && !active);
  w32((uint8_t *)&work + 0x5e4, 0);
  stop = 0;
  room_r700_area_task_body(notice, 0x2470, &stop);
  C(stop == 0x126770 && notice2470_half(notice->scenario_scalar + 0xd8) == 0x1000 &&
    !u32(notice->scenario_scalar + 0xdc) && !notice->scenario_scalar[0xe4] &&
    !notice->scenario_scalar[0xe5] && u32(notice->scenario_scalar + 0xe0) == 2 &&
    notice2470_half(notice->scenario_scalar + 0xe8) == 1 &&
    (u32((uint8_t *)&work + 0x5e4) & 0x40000040u) == 0x40000040u &&
    (u32((uint8_t *)&work + 0x5d8) & 0x500000u) == 0x500000u);
  C(!gh_scenario_message_active_002c4350(scene, &notice->scene_ui, &active, &pc) && active);
  const int slot = notice->scene_ui.active_head;
  C(slot >= 0 && slot < 16 && notice->scene_ui.sources[slot].bound);
  const gh_scene_message_text text = notice->scene_ui.sources[slot].primary;
  C(text.bytes >= notice->scene_ui.room_data.bytes &&
    text.bytes < notice->scene_ui.room_data.bytes + notice->scene_ui.room_data.size);
  C(!gh_scenario_message_close_002c4390(scene, &notice->scene_ui, &pc) &&
    !gh_scenario_message_active_002c4350(scene, &notice->scene_ui, &active, &pc) && !active);
  free(notice);
}

static void check_wave(gh_game_init_state *init)
{
  uint8_t *free_slots = s->room_state.active + 0x1610;
  uint8_t slots[12], saved[12];
  memcpy(slots, free_slots + 16, sizeof(slots));
  memcpy(saved, s->title_player.view.alias_f0, sizeof(saved));
  memset(s->title_player.view.alias_f0, 0, sizeof(saved));
  const float points[][4] = {{3, 99, 4, 1}, {-4, 0, 3, 1}, {256, 0, 0, 1}};
  float nearest;
  int selected;
  uint32_t stop = 0;
  C(room_wave_nearest_xz(s, NULL, 3, 32, &selected, &nearest, &stop) && stop == 0x1f7eb0);
  stop = 0;
  C(!room_wave_nearest_xz(s, points, 3, 32, &selected, &nearest, &stop) && selected == 0 && nearest == 25);
  C(!room_wave_nearest_xz(s, points, 3, 0, &selected, &nearest, &stop) && selected == 1 && nearest == 25);
  C(!room_wave_nearest_xz(s, points + 2, 1, 32, &selected, &nearest, &stop) && selected == -1 &&
    nearest == 65535);
  memcpy(s->title_player.view.alias_f0, saved, sizeof(saved));

  gh_game_mt before = init->random, oracle = before;
  w32(free_slots + 16, 20);
  C(!room_r700_spawn_1ed8(s, points[0], &stop) && !stop && !memcmp(&before, &init->random, sizeof(before)));
  w32(free_slots + 16, 19);
  w32(free_slots + 20, 0x001ffffeu);
  for (unsigned i = 0; i < 514; i++) {
    uint32_t value;
    C(!gh_game_mt_next_0030f348(&oracle, &value));
  }
  C(!room_r700_spawn_1ed8(s, points[0], &stop) && !stop && !memcmp(&oracle, &init->random, sizeof(oracle)));
  C(u32(free_slots + 16) == 19 && u32(free_slots + 20) == 0x001ffffeu);
  init->random = before;
  memcpy(free_slots + 16, slots, sizeof(slots));
}

/* Real native item factory, virtual Init and292644 payload protocol.
 * This component has no audio adapter: FA honestly pauses AFTER Init/position. */
static void check_positioned_caskets1069(gh_disc *disc, gh_game_services *owner)
{
  const uint8_t *table = gh_elf_file_span(owner->b.boot_elf, owner->b.boot_elf_bytes, 0x4298c0, 0x22 * 4);
  C(table && u32(table + 4 * (0x3da - 0x3bc)) == 0x1c01d8 && u32(table + 4 * (0x3db - 0x3bc)) == 0x1c01d8 &&
    u32(table + 4 * (0x3dc - 0x3bc)) == 0x1c01d8 && u32(table + 4 * (0x3dd - 0x3bc)) == 0x1c01d8 &&
    u32(table + 4 * (0x3d0 - 0x3bc)) == 0x1c0270);
  static const struct {
    uint16_t kind;
    uint32_t original;
  } cases[] = {{0x3da, 0x900}, {0x3da, 0x905}, {0x3db, 0xa00}, {0x3dc, 0x9c2}};
  for (unsigned i = 0; i < sizeof(cases) / sizeof(*cases); i++) {
    char path[24];
    snprintf(path, sizeof(path), "om/om%02x.dat", cases[i].kind & 255);
    size_t bytes;
    uint8_t *data = load(disc, path, &bytes);
    if (cases[i].kind == 0x3da)
      C(bytes == 18368);
    gh_stage_slots slots = {0};
    gh_game_objects *resources = NULL;
    int added;
    C(!gh_game_objects_create(&slots, 1, &resources) && !gh_stage_slots_reset(&slots, NULL) &&
      !gh_game_objects_add_pinned_001fece0(resources, cases[i].kind, data, bytes, &added) && added &&
      !gh_game_objects_set_file_extent(resources, cases[i].kind, data, bytes));
    gh_game_services *probe = calloc(1, sizeof(*probe));
    C(probe);
    probe->b = owner->b;
    probe->b.voices = NULL;
    probe->title_player = owner->title_player;
    uint8_t save[GH_CORE_SAVE_BYTES] = {0};
    C(!gh_core_save_system_init((gh_core_save_view){save, sizeof(save)}));
    probe->b.save = (gh_core_save_view){save, sizeof(save)};
    uint32_t fog = 0x123456;
    uint8_t serial = 0;
    gh_om_initializer_bindings initializer = {.work = owner->b.work,
                                              .packet_heap = owner->b.assets->heap,
                                              .fog_rgb = &fog,
                                              .init = owner->b.init,
                                              .elf = owner->b.boot_elf,
                                              .elf_bytes = owner->b.boot_elf_bytes,
                                              .save = probe->b.save,
                                              .room_state = &owner->room_state};
    gh_object_resource_bindings unused = {0};
    gh_om_factory_bindings bindings = {.pools = &owner->pools,
                                       .work = owner->b.work,
                                       .room_state = &owner->room_state,
                                       .objects = resources,
                                       .room_objects = resources,
                                       .factory_serial = &serial,
                                       .resources = &unused,
                                       .initializer = &initializer};
    C(!gh_om_factory_bind(&probe->om_factory, &bindings, 1));
    gh_om_box_item_drop drop = {0};
    drop.configured = 1;
    const float position[4] = {3.25f, 2.0f, -1.5f, 1.0f};
    uint32_t stop = 0;
    /* A mismatched raw payload fails after the real factory, before virtualInit. */
    C(om_spawn_positioned_item_002923e8(probe, &drop, position, cases[i].kind,
                                        cases[i].kind == 0x3db ? 0x900 : 0xa00, 0,
                                        &stop) == GH_OBJSTEP_UNSUPPORTED &&
      stop == 0x292644 && drop.stage == 1);
    gh_om_object *item = drop.create.object;
    C(item && drop.create.complete && item->registered && item->runtime_kind == cases[i].kind &&
      item->resource.kind == cases[i].kind && item->resource.file_extent == bytes &&
      gh_om_runtime_item_resource(item));
    if (cases[i].kind != 0x3dc)
      C(gh_om_runtime_casket_item(item) &&
        !gh_om_runtime_pickup_supported(owner->b.work->room, cases[i].kind));
    const gh_om_factory *factory = item->item_factory;
    gh_om_factory foreign = probe->om_factory;
    item->item_factory = &foreign;
    C(om_spawn_positioned_item_002923e8(probe, &drop, position, cases[i].kind, cases[i].original, 0,
                                        &stop) == GH_OBJSTEP_UNSUPPORTED &&
      stop == 0x292644);
    item->item_factory = factory;
    item->resource.source.generation++;
    C(om_spawn_positioned_item_002923e8(probe, &drop, position, cases[i].kind, cases[i].original, 0,
                                        &stop) == GH_OBJSTEP_UNSUPPORTED &&
      stop == 0x292644);
    item->resource.source.generation--;
    const uint32_t vt = item->view.original_vtable214;
    item->view.original_vtable214 ^= 1;
    C(!gh_om_runtime_item_resource(item));
    item->view.original_vtable214 = vt;
    const uint16_t kind = item->runtime_kind;
    item->runtime_kind ^= 1;
    C(!gh_om_runtime_item_resource(item));
    item->runtime_kind = kind;
    if (cases[i].kind != 0x3dc) {
      gh_boot_work wrong_work = *owner->b.work;
      initializer.work = &wrong_work;
      int initialized = 9;
      C(gh_om_factory_initialize_runtime_item_001c0128(&probe->om_factory, item, &initialized) ==
        GH_PLACE_ARGUMENT);
      initializer.work = owner->b.work;
    }
    C(om_spawn_positioned_item_002923e8(probe, &drop, position, cases[i].kind, cases[i].original, 0,
                                        &stop) == GH_OBJSTEP_UNSUPPORTED &&
      stop == 0x2cba48 && drop.stage == 5 && item->initialization && item->initialization->stage == 4 &&
      item->initialization->model.ready);
    const uint8_t *p = item->view.bytes;
    C(u32(p + 0x560) == cases[i].original && u32(p + 0x67c) == cases[i].original &&
      u32(p + 0x110) == 0x3fc00000 && u32(p + 0x114) == 0x3fc00000 && u32(p + 0x118) == 0x3fc00000 &&
      !u32(p + 0x670) && (u32(p + 0x5b8) & 8) && p[0x2f4] == 0);
    const float placed[3] = {3.25f, 2.5f, -1.5f};
    C(!memcmp(item->view.alias_f0, placed, sizeof(placed)));
    const gh_game_mt mt = owner->b.init->random;
    const uint16_t saved_serial = (uint16_t)u32(save + 0x288);
    const uint32_t item_handle = item->handle;
    C(om_spawn_positioned_item_002923e8(probe, &drop, position, cases[i].kind, cases[i].original, 0,
                                        &stop) == GH_OBJSTEP_UNSUPPORTED &&
      stop == 0x2cba48 && drop.stage == 5 && drop.create.object == item && item->handle == item_handle &&
      serial == 1 && (uint16_t)u32(save + 0x288) == saved_serial &&
      !memcmp(&mt, &owner->b.init->random, sizeof(mt)) &&
      u32(item->view.bytes + 0x560) == cases[i].original &&
      u32(item->view.bytes + 0x67c) == cases[i].original);
    C(!gh_om_factory_release(&probe->om_factory));
    gh_game_objects_destroy(resources);
    free(data);
    free(probe);
  }
  puts(
      "PASS real DA/DB/DC factory and virtual Init, raw292644 payload/67C, fixed casket profile, bad owner/source/binding and honest FA retry");
}

/* Real currency instances and PL00 model; stop honestly at absent audio. */
static void check_currency_awards1078(gh_disc *disc, gh_game_services *owner)
{
  static const struct {
    uint16_t kind, program;
    unsigned value, entry;
  } cases[] = {{0x3c2, 0xdc, 1000, 0x1c1750}, {0x3c3, 0xde, 500, 0x1c1794},  {0x3c4, 0xd4, 200, 0x1c17d8},
               {0x3d6, 0xd4, 200, 0x1c1588},  {0x3d7, 0xde, 1000, 0x1c15cc}, {0x3d8, 0xdc, 2000, 0x1c1610}};
  const uint8_t *benefits =
      gh_elf_file_span(owner->b.boot_elf, owner->b.boot_elf_bytes, 0x429ac0, 0x20 * 4);
  C(benefits);
  for (unsigned i = 0; i < sizeof(cases) / sizeof(*cases); ++i)
    C(u32(benefits + 4 * (cases[i].kind - 0x3bc)) == cases[i].entry);
  size_t pl_bytes;
  uint8_t *pl = load(disc, "pl/pl00.dat", &pl_bytes);
  gh_bundle player_bundle;
  gh_bundle_entry md, tm;
  C(!gh_bundle_open(pl, pl_bytes, &player_bundle) && !gh_bundle_find(&player_bundle, "MD", 0, &md) &&
    !gh_bundle_find(&player_bundle, "TM3", 0, &tm));
  uint8_t *player_saved = malloc(owner->title_player.view.size);
  C(player_saved);
  memcpy(player_saved, owner->title_player.view.bytes, owner->title_player.view.size);
  for (unsigned i = 0; i < sizeof(cases) / sizeof(*cases); i++)
    for (unsigned devil = 0; devil < 2; devil++) {
      char path[24];
      snprintf(path, sizeof(path), "om/om%02x.dat", cases[i].kind & 255);
      size_t bytes;
      uint8_t *data = load(disc, path, &bytes);
      gh_stage_slots slots = {0};
      gh_game_objects *resources = NULL;
      int added;
      C(!gh_game_objects_create(&slots, 1, &resources) && !gh_stage_slots_reset(&slots, NULL) &&
        !gh_game_objects_add_pinned_001fece0(resources, cases[i].kind, data, bytes, &added) && added &&
        !gh_game_objects_set_file_extent(resources, cases[i].kind, data, bytes));
      gh_game_services *probe = calloc(1, sizeof(*probe));
      C(probe);
      probe->b = owner->b;
      probe->b.voices = NULL;
      probe->title_player = owner->title_player;
      uint8_t save[GH_CORE_SAVE_BYTES] = {0};
      C(!gh_core_save_system_init((gh_core_save_view){save, sizeof(save)}));
      probe->b.save = (gh_core_save_view){save, sizeof(save)};
      uint32_t fog = 0x123456;
      uint8_t serial = 0;
      gh_om_initializer_bindings initializer = {.work = owner->b.work,
                                                .packet_heap = owner->b.assets->heap,
                                                .fog_rgb = &fog,
                                                .init = owner->b.init,
                                                .elf = owner->b.boot_elf,
                                                .elf_bytes = owner->b.boot_elf_bytes,
                                                .save = probe->b.save,
                                                .room_state = &owner->room_state};
      gh_object_resource_bindings unused = {0};
      gh_om_factory_bindings bindings = {.pools = &owner->pools,
                                         .work = owner->b.work,
                                         .room_state = &owner->room_state,
                                         .objects = resources,
                                         .room_objects = resources,
                                         .factory_serial = &serial,
                                         .resources = &unused,
                                         .initializer = &initializer};
      C(!gh_om_factory_bind(&probe->om_factory, &bindings, 2));
      C(!gh_actor_model_bind_packet_inputs(&probe->player_model, owner->b.assets->heap, &fog));
      int ready = 0;
      C(!gh_actor_model_initialize_00149738(&probe->player_model, &probe->title_player.view, owner->b.work,
                                            &owner->pools, &md, &tm, 0, 0, GH_STATIC_BINARY32_REFERENCE,
                                            &ready) &&
        ready && probe->player_model.ready && probe->player_model.native_identity == &probe->player_model);
      uint8_t *player = probe->title_player.view.bytes;
      w32(player + 0x15f4, (u32(player + 0x15f4) & ~0x1000u) | (devil ? 0x1000u : 0u));
      gh_om_box_item_drop drops[2] = {{0}, {0}};
      const float position[4] = {3.25f, 2.0f, -1.5f, 1.0f};
      uint32_t stop = 0;
      gh_om_object *items[2];
      for (unsigned k = 0; k < 2; k++) {
        C(om_spawn_positioned_item_002923e8(probe, &drops[k], position, cases[i].kind, cases[i].kind, 0,
                                            &stop) == GH_OBJSTEP_UNSUPPORTED &&
          stop == 0x2cba48 && drops[k].stage == 5);
        items[k] = drops[k].create.object;
        C(items[k] && items[k]->initialization->model.ready && gh_om_runtime_item_resource(items[k]) &&
          items[k]->runtime_kind == cases[i].kind && items[k]->resource.kind == cases[i].kind &&
          items[k]->resource.file_extent == bytes && items[k]->item_creator == 0x316540 &&
          items[k]->item_constructor == 0x1c0068 && items[k]->item_factory == &probe->om_factory);
        w32(items[k]->view.bytes + 0x2f4, 0x40000);
        items[k]->view.bytes[0x660] = 1;
      }
      C(items[0] != items[1] && items[0]->handle != items[1]->handle);
      gh_om_item_pickup pickup = {0};
      const gh_game_mt random = owner->b.init->random;
      const gh_om_factory *factory = items[0]->item_factory;
      gh_om_factory other = probe->om_factory;
      items[0]->item_factory = &other;
      stop = 0;
      C(om_item_award_001c2408(probe, &pickup, &items[0]->view, &stop) == GH_OBJSTEP_ARGUMENT &&
        !pickup.stage && !u32(save + 0x20));
      items[0]->item_factory = factory;
      items[0]->resource.source.generation++;
      stop = 0;
      C(om_item_award_001c2408(probe, &pickup, &items[0]->view, &stop) == GH_OBJSTEP_ARGUMENT &&
        !pickup.stage && !u32(save + 0x20));
      items[0]->resource.source.generation--;
      const uint32_t resource_kind = items[0]->resource.kind;
      items[0]->resource.kind = cases[i].kind == 0x3d8 ? 0x3c4 : 0x3d8;
      stop = 0;
      C(om_item_award_001c2408(probe, &pickup, &items[0]->view, &stop) == GH_OBJSTEP_ARGUMENT &&
        !pickup.stage && !u32(save + 0x20));
      items[0]->resource.kind = resource_kind;
      const unsigned value =
          cases[i].value * ((u32((uint8_t *)owner->b.work + 0x59c) & 0x40000u) ? 2u : 1u);
      C(om_item_award_001c2408(probe, &pickup, &items[0]->view, &stop) == GH_OBJSTEP_UNSUPPORTED &&
        stop == 0x2cba48 && pickup.stage == 1 && u32(save + 0x20) == value &&
        pickup.sound.model == &probe->player_model && pickup.sound.actor == &probe->title_player.view &&
        pickup.sound.bank == (devil ? 2 : 0) && pickup.sound.program == (devil ? 200 : cases[i].program));
      const gh_om_item_pickup pending = pickup;
      items[0]->resource.source.generation++;
      stop = 0;
      C(om_item_award_001c2408(probe, &pickup, &items[0]->view, &stop) == GH_OBJSTEP_ARGUMENT &&
        u32(save + 0x20) == value && !memcmp(&pickup, &pending, sizeof(pickup)));
      items[0]->resource.source.generation--;
      stop = 0;
      C(om_item_award_001c2408(probe, &pickup, &items[1]->view, &stop) == GH_OBJSTEP_ARGUMENT &&
        u32(save + 0x20) == value && !memcmp(&pickup, &pending, sizeof(pickup)));
      stop = 0;
      C(om_item_award_001c2408(probe, &pickup, &items[0]->view, &stop) == GH_OBJSTEP_UNSUPPORTED &&
        stop == 0x2cba48 && pickup.stage == 1 && u32(save + 0x20) == value &&
        !memcmp(&pickup, &pending, sizeof(pickup)) &&
        !memcmp(&random, &owner->b.init->random, sizeof(random)));
      C(!gh_om_factory_release(&probe->om_factory) && !gh_actor_model_release(&probe->player_model));
      memcpy(owner->title_player.view.bytes, player_saved, owner->title_player.view.size);
      gh_game_objects_destroy(resources);
      free(data);
      free(probe);
    }
  free(player_saved);
  free(pl);
  puts(
      "PASS real C2/C3/C4/D8 platform awards1000/500/200/2000, normalDC/DE/D4/DC and devil2:C8, true316540 items, bad owner/resource, deferred source/peer rejection and no duplicate gold/MT");
}

static void check(gh_disc*d,const uint8_t*elf,size_t en,uint32_t flags)
{
 s=calloc(1,sizeof(*s));C(s);size_t rn,ln;uint8_t*raw=load(d,"st7/r700.dat",&rn),*lang=load(d,"etc/core_usa.bin",&ln);uint64_t original_hash=hash(raw,rn);gh_bundle room,language;gh_bundle_entry idd;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_open(lang,ln,&language)&&!gh_id_find_language_data(&language,&idd));gh_game_prepare prep={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prep,(gh_core_save_view){0},0x700,&state)&&!gh_room_state_select_002bebc8(&prep,0x700,0,&s->room_state));s->prepare=prep;w32(s->room_state.active+4,flags);
 gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room,heap));gh_boot_work work={.room=0x700};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_game_assets assets={.work=&work,.heap=heap,.dvd=&dvd};
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));s->b.assets=&assets;s->b.work=&work;s->b.init=init;s->b.boot_elf=elf;s->b.boot_elf_bytes=en;
 int returned;C(!gh_game_player_construct_00312f00(&s->title_player,&s->pools,&work,&returned)&&returned);
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));s->module.input.dvd=&dvd;s->module.input.heap=heap;s->module.input.threads=s->scenario_threads;loader lc={0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,module_load,&lc,0,&slot));for(unsigned n=0;!lc.done&&n<8;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!gh_dvd_pump(&dvd));C(lc.done&&!lc.result&&s->module.move_offset==0x950);
 gh_game_world_light *light=calloc(1,sizeof(*light));C(light&&!gh_game_world_light_construct_002d6d80(light)&&!gh_game_world_light_initialize_with_heap_002d6f40(light,&room,heap));gh_stage_textures*textures;C(!gh_stage_textures_create(&textures));uint8_t serial;C(!gh_scene_mesh_factory_serial_from_elf(elf,en,&serial));s->meshes.factory_serial=&serial;gh_scene_mesh_construction_bindings mb={textures,light,elf,en};C(!gh_scene_meshes_bind_construction(&s->meshes,&mb)&&!gh_scene_meshes_construct_0031d1b0(&s->meshes,&s->scene_tables,&work,&room,&s->pools,heap)&&!gh_scene_actors_0012e670(&s->scene_tables,&room));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room,heap,0x700,1));gh_id_state*id=calloc(1,sizeof(*id));gh_id_runtime*rt;C(id&&!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&rt)&&!gh_id_runtime_set_path_policy(rt,GH_ID_PATH_REFERENCE_NEAREST));C(!gh_game_cockpit_create(rt,id,&init->random,&s->cockpit));uint8_t save_data[GH_CORE_SAVE_BYTES];gh_core_save_view save={save_data,sizeof(save_data)};C(!gh_core_save_system_init(save)&&!gh_game_cockpit_initialize_00140c88(s->cockpit,save));s->b.id=id;s->b.save=save;
 if(!flags){
  gh_at_native_unit area;C(!gh_scene_at_find_id_002c3118(&s->scene_at,0,&area)&&area.bytes&&area.bytes[0x35]==12);
  float xyz[3];C(!gh_scene_at_center_002c0e78(area,xyz));
  gh_title_player_view *v=&s->title_player.view;uint8_t pos[12];memcpy(pos,v->alias_f0,12);memcpy(v->alias_f0,xyz,12);
  gh_player_idle_input_bindings b={.frame={.init=init,.work=&work,.player=&s->title_player,.scene_at=&s->scene_at}};
  gh_player_idle_input idle={.phase=3};int selected=0;
  C(!gh_game_player_idle_input_00123938(&idle,&b,&selected)&&selected&&u32(v->bytes+0x2f4)==0x3700);
  C(!memcmp(v->bytes+0x580,xyz,12)&&u32(v->bytes+0x598)==u32(area.bytes+0x10));
  memcpy(v->alias_f0,pos,12);w32(v->bytes+0x2f4,0);
 }
 w32(s->room_state.active+0x162c,99);w32(s->room_state.active+0x1630,99);const gh_game_mt pre=init->random;
 work.room=0x701;size_t used=gh_heap_used(heap);C(room_r700_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->r700_work.pointer&&gh_heap_used(heap)==used);work.room=0x700;
 gh_game_cockpit *owned=s->cockpit;s->cockpit=NULL;C(room_r700_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x13f330&&s->r700_stage==6&&!running()&&!u32(s->room_state.active+0x162c)&&!u32(s->room_state.active+0x1630));used=gh_heap_used(heap);C(room_r700_init(s,&pc)==GH_SCENE_CALLEE&&gh_heap_used(heap)==used&&!running());s->cockpit=owned;
 gh_scene_status e=room_r700_init(s,&pc);
 if(flags&0x20000000u){C(e==GH_SCENE_UNSUPPORTED&&pc==0x306528&&s->r700_stage==48&&!running());C(!memcmp(&pre,&init->random,sizeof(pre)));}
 else{
  C(!e&&!pc&&s->r700_stage==53&&running()==((flags&0x40000000u)?1:2));used=gh_heap_used(heap);gh_game_mt ready=init->random;C(!room_r700_init(s,&pc)&&gh_heap_used(heap)==used&&!memcmp(&ready,&init->random,sizeof(ready)));
  if(!flags){const unsigned a=u32(s->room_state.active+0x1610),b=u32(s->room_state.active+0x1614);C(a<5&&b<5&&a!=b&&u32(s->room_state.active+0x1618)==(0xf8000000u&~(0x80000000u>>a)&~(0x80000000u>>b)));C(memcmp(&pre,&ready,sizeof(pre)));}
  if(!flags){check_wave(init);check_arena();check_notice2470(&room,&language);check_positioned_caskets1069(d,s);
    check_currency_awards1078(d,s);}
  for(unsigned n=0;n<600;n++)C(!gh_tasks_run_matching_002d52a0(&s->scenario).status&&!room_r700_move(s,&pc));
  if(!flags){C(s->r700_frontier==0x126770&&running()==2&&u32(s->room_state.active+4)==0x40000000u);C(!memcmp(&ready,&init->random,sizeof(ready)));}
  /* No player model is bound in this fixture. The retry now reaches PL00 reset. */
  else{C(s->r700_frontier==0x12c418&&!running()&&(u32((const uint8_t*)&work+0x5ec)&0xc0000000u)==0xc0000000u);}
  /* Authored AT14 is a notice button. It is never reclassified as a jump. */
  gh_at_native_unit at;C(!gh_scene_at_find_id_002c3118(&s->scene_at,14,&at)&&at.bytes&&at.bytes[0x35]==2&&at.bytes[0x3b]==8&&u32(at.bytes+0x3c)==0x2470);gh_scene_at_task_request request={at,4,2,0x2c2138,0,2};gh_game_action_buttons_reset_001f72c0(&s->action_buttons);C(!gh_game_services_r700_action_offer(s,&request,&pc));uint8_t copy[0x9c];memcpy(copy,at.bytes,sizeof(copy));request.unit.bytes=copy;C(gh_game_services_r700_action_offer(s,&request,&pc)==GH_AT_UNSUPPORTED);C(gh_game_services_r700_area_action(s,0x2c2138,copy,&pc)==GH_ACTION_STEP_UNSUPPORTED);
  if(!flags){C(gh_game_services_task_status(s,&pc)==GH_SCENE_STEP_UNSUPPORTED&&pc==0x126770);}
 }
 C(hash(raw,rn)==original_hash);C(!gh_scenario_quit_002c32c0((gh_scene_scenario_view){s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario},s->scenario_threads,&pc)&&!gh_task_threads_destroy(s->scenario_threads));C(!gh_heap_release(heap,s->r700_work)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc)&&!gh_room_module_release(&s->module)&&!gh_game_cockpit_abort_middle_boss(s->cockpit)&&!gh_game_cockpit_destroy(s->cockpit));gh_id_runtime_destroy(rt);free(id);C(!gh_collision_scroll_mutation_release(&s->r100.collision)&&!gh_scene_actors_reset_0012e800(&s->scene_tables)&&!gh_scene_meshes_release_prefix(&s->meshes)&&!gh_game_world_light_release_presets(light));gh_stage_textures_destroy(textures);free(light);C(!gh_game_title_player_release(&s->title_player)&&!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);free(raw);free(lang);free(s);s=NULL;printf("PASS R700 flags%08x realREL/meshes/SCA/HUD/MT/600Moves/strictstops/cleanup0\n",flags);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check(d,elf,n,0);check(d,elf,n,0x40000000u);check(d,elf,n,0x20000000u);free(elf);gh_disc_close(d);return 0;}
