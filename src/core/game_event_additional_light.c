#include "game_event_additional_light.h"
#include "game_event_authored_tracks.h"

#include <math.h>
#include <string.h>

enum {
    COMPONENT = 14, ROW_SIZE = 0x44, RECORD_SIZE = 0x70, RECORDS = 256,
    EV01_CUTS = 10, EV01_ROWS = 42, EV02_CUTS = 28, EV02_ROWS = 90,
    EV04_CUTS = 24, EV04_ROWS = 70, EV05_CUTS = 18, EV05_ROWS = 52, EV06_CUTS = 14, EV06_ROWS = 41,
    EV1A_CUTS = 11, EV1A_ROWS = 33,
    EV1B_CUTS = 12, EV1B_ROWS = 36
};

static uint16_t half(const uint8_t *p)
{
    return (uint16_t)(p[0] | (unsigned)p[1] << 8);
}

static uint32_t word(const uint8_t *p)
{
    uint32_t result;
    memcpy(&result, p, sizeof(result));
    return result;
}

static float number(const uint8_t *p)
{
    float result;
    memcpy(&result, p, sizeof(result));
    return result;
}

static void put(uint8_t *p, uint32_t value)
{
    memcpy(p, &value, sizeof(value));
}

static void put_half(uint8_t *p, uint16_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

static uint8_t *record(gh_game_world_light *world, unsigned i)
{
    return world->scalar + 0x80 + i * RECORD_SIZE;
}

static gh_game_event_status track_at(gh_event_link *link, const gh_event_data_prefix *data,
    gh_event_sequence_view *track, gh_event_component_view *component)
{
    if (!link || !data || !data->resource || !data->resource->loaded ||
        !link->components.constructed || data->components != &link->components ||
        gh_event_component_at(&link->components, COMPONENT, component) ||
        component->original_offset != 0xcf90 || component->size != 0x1c)
        return GH_EVENT_ARGUMENT;
    gh_game_event_status status = gh_event_sequence_at(data, COMPONENT, track);
    if (status) return status;
    if (word(component->bytes + 0x14) != track->count) return GH_EVENT_FORMAT;
    const unsigned event = link->components.event_no;
    if(gh_event_authored_camera_count(event))return gh_event_authored_track_domain(event,data->camera_count,14,track)?GH_EVENT_OK:GH_EVENT_UNSUPPORTED;
    if (event != 1 && event != 2 && event != 4 && event != 5 && event != 6 && event != 7 && event != 8 && event != 0x1a && event != 0x1b && event != 0x1e && event != 0x2a && event != 0x2c)
        return GH_EVENT_UNSUPPORTED;
    const unsigned cuts = event == 1 ? EV01_CUTS : event == 2 ? EV02_CUTS :
        event == 4 ? EV04_CUTS : event == 5 ? EV05_CUTS : event == 6 ? EV06_CUTS : event == 7 ? 22 : event == 8 ? 16 : event == 0x1a ? EV1A_CUTS : event == 0x2c ? 5 : event == 0x2a ? 8 : event == 0x1e ? 2 : EV1B_CUTS;
    const unsigned rows = event == 1 ? EV01_ROWS : event == 2 ? EV02_ROWS :
        event == 4 ? EV04_ROWS : event == 5 ? EV05_ROWS : event == 6 ? EV06_ROWS : event == 7 ? 65 : event == 8 ? 51 : event == 0x1a ? EV1A_ROWS : event == 0x2c ? 9 : event == 0x2a ? 32 : event == 0x1e ? 6 : EV1B_ROWS;
    if (data->camera_count != cuts || track->count != rows || track->stride != ROW_SIZE ||
        track->bytes != rows * ROW_SIZE || !track->records)
        return GH_EVENT_UNSUPPORTED;
    return GH_EVENT_OK;
}

static gh_game_event_status map_keys(const gh_event_data_prefix *data,
    gh_event_sequence_view track, uint16_t *cut_start)
{
    const unsigned event = data->components->event_no;
    const unsigned key_flags = event == 0x2a ? 7u : event == 0x1e ? 0u : event == 1 ? 4u : (event == 2 || event == 8) ? 5u : event == 4 ? 0x15u : event == 5 ? 2u : (event == 0x1a || event==7) ? 0x11u : 1u;
    for (unsigned cut = 0; cut < data->camera_count; ++cut) {
        gh_event_camera_cut camera;
        uint16_t length;
        if (gh_event_camera_cut_at(data, cut, &camera) || !camera.primary ||
            gh_event_camera_cut_length_00004e60(data, cut, &length) || !length ||
            length > INT16_MAX || length > UINT16_MAX - cut_start[cut])
            return GH_EVENT_UNSUPPORTED;
        cut_start[cut + 1] = (uint16_t)(cut_start[cut] + length);
    }
    if(gh_event_authored_camera_count(event)){
        if(!gh_event_authored_track_domain(event,data->camera_count,14,&track))return GH_EVENT_UNSUPPORTED;
        for(unsigned i=0;i<track.count;i++)for(unsigned j=0;j<9;j++)
            if(!isfinite(number(track.records+i*ROW_SIZE+0x14+j*4)))return GH_EVENT_FORMAT;
        return GH_EVENT_OK;
    }
    unsigned last_time = 0;
    for (unsigned i = 0; i < track.count; ++i) {
        const uint8_t *key = track.records + i * ROW_SIZE;
        const unsigned cut = key[3], frame = half(key + 6), id = half(key + 0x10);
        const int ev05_extra=event==5&&i==33&&cut==10&&!frame&&id==4&&
            key[0x0d]==2&&key[0x0e]==2;
        /* EV2A's fourth light is an authored kind-zero installation (flags3),
         * not an actor attachment. REL4140/2D90B0 treats it like the other IDs.
         * Keep the exact supported authored times, modes and IDs before entry. */
        const int ev2a_fourth=event==0x2a&&id==4;
        if(event==0x2a){
            static const uint8_t keys[32][5]={
                {0,0,1,2,1},{0,0,1,2,2},{0,0,1,2,3},{0,0,3,0,4},
                {1,0,1,2,1},{1,0,1,2,2},{1,0,1,2,3},{1,0,3,0,4},
                {2,0,1,2,1},{2,0,1,2,2},{2,0,1,2,3},{2,0,3,2,4},
                {3,0,5,2,1},{3,0,5,2,2},{3,0,5,2,3},{3,144,1,2,1},
                {3,144,1,2,3},{3,144,1,2,2},{4,0,5,2,1},{4,0,1,2,2},
                {4,0,5,2,3},{4,80,1,2,1},{4,80,1,2,3},{5,0,1,2,1},
                {5,0,1,2,2},{5,0,1,2,3},{6,0,1,2,2},{6,0,1,2,1},
                {6,0,1,2,3},{7,0,1,2,1},{7,0,1,2,2},{7,0,1,2,3},
            };
            const uint8_t *expected=keys[i];
            if(cut!=expected[0]||frame!=expected[1]||key[0x0d]!=expected[2]||key[0x0e]!=expected[3]||id!=expected[4]||
               half(key+8)!=(id==4?0:UINT16_MAX)||half(key+0xa))return GH_EVENT_UNSUPPORTED;
        }
        if(event==0x1e&&(cut!=i/3||frame||key[0x0d]||key[0x0e]!=2||id!=i%3+1||
           half(key+8)!=UINT16_MAX||half(key+0xa)))return GH_EVENT_UNSUPPORTED;
        if (event == 0x2c) {
            static const uint8_t ids[]={2,3,1,2,3,1,1,2,3};
            if (cut!=(i<3?0:i<6?3:4) || frame || key[0x0d] || id!=ids[i] ||
                key[0x0e]!=(id==2?0:2)) return GH_EVENT_UNSUPPORTED;
        }
        if (event == 0x1b && (cut != i / 3 || frame || key[0x0e] != 2 || id != i % 3 + 1))
            return GH_EVENT_UNSUPPORTED;
        /* 6978 keeps FFFF, 8378 maps it to camera-global FF. The four timing
         * repair calls leave these primary keys inside their original cuts. */
        if (word(key) != (0xffffu | cut << 24) || half(key + 4) ||
            cut >= data->camera_count || frame >= (unsigned)(cut_start[cut + 1] - cut_start[cut]) ||
            cut_start[cut] + frame < last_time ||
            key[0x0c] || (key[0x0d] & ~key_flags) ||
            (key[0x0e] != 2 && (event == 1 || key[0x0e] != 1) &&
             ((event != 4 && event != 5 && event != 6 && event != 7 && event != 0x1a && event != 0x2a && event != 0x2c) || key[0x0e])) || key[0x0f] ||
            id < 1 || (id > 3 && !ev05_extra && !ev2a_fourth) || (event==5&&key[0x0d]&&!ev05_extra))
            return GH_EVENT_UNSUPPORTED;
        if (event == 0x1a && (cut != i / 3 || frame || id != i % 3 + 1 ||
            key[0x0e] != (cut == 1 ? 0 : 2) || key[0x0d] != (i == 3 ? 0x10 : 1)))
            return GH_EVENT_UNSUPPORTED;
        for (unsigned j = 0; j < 9; ++j) {
            if (!isfinite(number(key + 0x14 + j * 4))) return GH_EVENT_FORMAT;
        }
        last_time = cut_start[cut] + frame;
    }
    return GH_EVENT_OK;
}

gh_game_event_status gh_event_additional_light_init_000040d8(gh_event_additional_light *state,
    gh_event_link *link, const gh_event_data_prefix *data, gh_game_world_light *world,
    uint32_t *frontier)
{
    if (!frontier) return GH_EVENT_ARGUMENT;
    *frontier = 0x40d8;
    if (!state || !world || !world->constructed || !world->ready ||
        (state->world_light && state->world_light != world)) return GH_EVENT_ARGUMENT;
    gh_event_component_view component;
    gh_event_sequence_view track;
    *frontier = 0xc8b8;
    gh_game_event_status status = track_at(link, data, &track, &component);
    if (status) return status;
    gh_event_additional_light bound = { .link = link, .data = data, .world_light = world,
        .allocation = data->resource->allocation.pointer };
    status = map_keys(data, track, bound.cut_start);
    if (status) return status;
    memcpy(component.bytes, "ADDLIGHT", sizeof("ADDLIGHT"));
    put(world->scalar + 0x78, 0);
    memset(record(world, 0), 0, RECORD_SIZE * RECORDS);
    for (unsigned i = 0; i < RECORDS; ++i) put_half(record(world, i), 0xff);
    memset(world->native_light_owners, 0, sizeof(world->native_light_owners));
    *state = bound;
    *frontier = 0;
    return GH_EVENT_OK;
}

/* 2D9158 removes a matching event ID, copying only the assignment fields
 * while shifting the dense list. 2D90B0 and 2D8810 use full records. */
static void erase(gh_game_world_light *world, unsigned id)
{
    unsigned count = word(world->scalar + 0x78);
    for (unsigned i = 0; i < count; ++i) {
        uint8_t *p = record(world, i);
        if (half(p) == 0xff || half(p + 2) != id || word(p + 0x54)) continue;
        for (unsigned j = i; j + 1 < count; ++j) {
            uint8_t *dst = record(world, j);
            const uint8_t *src = record(world, j + 1);
            memcpy(dst, src, 8);
            for (unsigned v = 0; v < 3; ++v)
                memcpy(dst + 0x10 + v * 0x10, src + 0x10 + v * 0x10, 12);
            memcpy(dst + 0x40, src + 0x40, 0x24);
            world->native_light_owners[j] = world->native_light_owners[j + 1];
        }
        put_half(record(world, --count), 0xff);
        world->native_light_owners[count] = NULL;
        put(world->scalar + 0x78, count);
    }
}

static void refresh_preset(gh_game_world_light *world, const uint8_t *preset, size_t preset_count,
    int copy_room_lights)
{
    unsigned count = word(world->scalar + 0x78), kept = 0;
    for (unsigned i = 0; i < count; ++i) {
        uint8_t *src = record(world, i);
        if (half(src) == 0xff || !half(src + 2)) continue;
        uint8_t saved[RECORD_SIZE];
        memcpy(saved, src, sizeof(saved));
        put_half(src, 0xff);
        memcpy(record(world, kept), saved, sizeof(saved));
        world->native_light_owners[kept++] = world->native_light_owners[i];
    }
    /* 2D8810's Event gate follows the compaction and bypasses the count
     * write along with the room-preset loop. */
    if (!copy_room_lights) return;
    for (size_t i = 0; i < preset_count; ++i) {
        const uint8_t *src = preset + i * RECORD_SIZE;
        if (half(src) == 0xff) continue;
        memcpy(record(world, kept), src, RECORD_SIZE);
        world->native_light_owners[kept++] = NULL;
    }
    put(world->scalar + 0x78, kept);
}

static void set_key(gh_event_additional_light *state, const uint8_t *key,
    const uint8_t *preset, size_t preset_count, int copy_room_lights)
{
    gh_game_world_light *world = state->world_light;
    const unsigned id = half(key + 0x10);
    erase(world, id);
    const unsigned i = word(world->scalar + 0x78);
    uint8_t *p = record(world, i);
    memset(p, 0, RECORD_SIZE);
    put_half(p, key[0x0e]);
    put_half(p + 2, (uint16_t)id);
    for (unsigned j = 0; j < 3; ++j) {
        uint32_t *v = state->link->vectors_cf30_cf50[j];
        for (unsigned k = 0; k < 3; ++k) v[k] = word(key + 0x14 + j * 12 + k * 4);
        v[3] = 0x3f800000;
        memcpy(p + 0x10 + j * 0x10, v, 0x10);
    }
    memcpy(p + 0x40, key + 0x38, 4);
    put(p + 0x50, 1);
    const uint32_t flags = 0xf0800000u |
        ((key[0x0d] & 2u) ? 0x400000u : 0) |
        ((key[0x0d] & 1u) ? 0x80000u : 0) |
        ((key[0x0d] & 8u) ? 0x200000u : 0) |
        ((key[0x0d] & 0x10u) ? 0x100000u : 0);
    put(p + 0x58, flags);
    put_half(p + 0x5c, half(key + 0x42));
    put_half(p + 0x5e, half(key + 0x40));
    memcpy(p + 0x60, key + 0x3c, 4);
    world->native_light_owners[i] = NULL;
    put(world->scalar + 0x78, i + 1);
    if (preset) refresh_preset(world, preset, preset_count, copy_room_lights);
}

static unsigned key_time(const gh_event_additional_light *state, const uint8_t *key)
{
    return state->cut_start[key[3]] + half(key + 6);
}

static void interpolate(gh_event_additional_light *state, gh_event_sequence_view track,
    unsigned cut, float frame)
{
    const float now = state->cut_start[cut] + frame;
    gh_game_world_light *world = state->world_light;
    const unsigned count = word(world->scalar + 0x78);
    for (unsigned i = 0; i < count; ++i) {
        uint8_t *p = record(world, i);
        const unsigned id = half(p + 2);
        if (!id || word(p + 0x54)) continue;
        const uint8_t *previous = NULL, *next = NULL;
        for (unsigned j = 0; j < track.count; ++j) {
            const uint8_t *key = track.records + j * ROW_SIZE;
            if (half(key + 0x10) != id) continue;
            if (key_time(state, key) <= now) previous = key;
            else {
                next = key;
                break;
            }
        }
        if (!previous || !next || !(previous[0x0d] & 4u)) continue;
        const float end = (float)key_time(state, next), start = (float)key_time(state, previous);
        const volatile float remainder = (end - now) / (end - start);
        const float ratio = 1.0f - remainder;
        for (unsigned v = 0; v < 3; ++v) {
            for (unsigned k = 0; k < 3; ++k) {
                const size_t key_offset = 0x14 + v * 12 + k * 4;
                const float a = number(previous + key_offset), b = number(next + key_offset);
                float value = a;
                if (a != b) {
                    const volatile float left = a * (1.0f - ratio), right = b * ratio;
                    value = left + right;
                }
                memcpy(p + 0x10 + v * 0x10 + k * 4, &value, sizeof(value));
            }
        }
    }
}

gh_game_event_status gh_event_additional_light_move_00004140(gh_event_additional_light *state,
    const gh_boot_work *work, uint32_t *frontier)
{
    if (!frontier) return GH_EVENT_ARGUMENT;
    *frontier = 0x4140;
    if (!state || !work || !state->world_light || !state->world_light->ready || !state->data ||
        !state->data->resource || state->allocation != state->data->resource->allocation.pointer)
        return GH_EVENT_ARGUMENT;
    gh_event_sequence_view track;
    gh_event_component_view component, camera, env;
    gh_game_event_status status = track_at(state->link, state->data, &track, &component);
    if (status) return status;
    if (gh_event_component_at(&state->link->components, 1, &camera) ||
        gh_event_component_at(&state->link->components, 0, &env))
        return GH_EVENT_ARGUMENT;
    const unsigned cut = half(camera.bytes + 6);
    const float frame = number(camera.bytes + 0x0c);
    if (camera.bytes[4] || cut >= state->data->camera_count || cut != word(env.bytes + 0x10) ||
        !isfinite(frame) || frame < 0 ||
        frame > state->cut_start[cut + 1] - state->cut_start[cut] - 1) {
        *frontier = 0x4ed0;
        return GH_EVENT_UNSUPPORTED;
    }
    gh_game_world_light *world = state->world_light;
    const unsigned count = word(world->scalar + 0x78);
    if (count > RECORDS) return GH_EVENT_BOUNDS;
    unsigned adds = 0;
    for (unsigned i = 0; i < track.count; ++i) {
        const uint8_t *key = track.records + i * ROW_SIZE;
        if (key[3] == cut && (float)half(key + 6) == frame) {
            ++adds;
        }
    }
    if (adds > RECORDS - count) return GH_EVENT_BOUNDS;
    const uint32_t system_flags = word((const uint8_t *)work + 0x5e4);
    const int copy_room_lights = !(system_flags & 0x20000000u);
    const uint8_t *preset = NULL;
    size_t preset_count = 0;
    if (adds && !(system_flags & 0x08000000u)) {
        *frontier = 0x2d8810;
        const unsigned index = word(world->scalar + 0x16288);
        if (gh_game_world_light_preset_records(world, index, &preset, &preset_count))
            return GH_EVENT_BOUNDS;
        if (preset && copy_room_lights) {
            size_t kept = 0;
            for (unsigned i = 0; i < count; ++i) {
                const uint8_t *p = record(world, i);
                if (half(p) != 0xff && half(p + 2)) ++kept;
            }
            if (kept + preset_count > RECORDS - adds) return GH_EVENT_BOUNDS;
        }
    }
    /* These tracks are install records, including EV04 kind zero. The
     * cut-start purge precedes every exact-frame add in file order. */
    if (number(env.bytes + 0x14) == 0) {
        for (unsigned i = 0; i < RECORDS; ++i) {
            const uint8_t *p = record(world, i);
            if ((word(p + 0x58) & 0x80000u) && !word(p + 0x54)) erase(world, half(p + 2));
        }
    }
    for (unsigned i = 0; i < track.count; ++i) {
        const uint8_t *key = track.records + i * ROW_SIZE;
        if (key[3] == cut && (float)half(key + 6) == frame)
            set_key(state, key, preset, preset_count, copy_room_lights);
    }
    interpolate(state, track, cut, frame);
    *frontier = 0;
    return GH_EVENT_OK;
}
