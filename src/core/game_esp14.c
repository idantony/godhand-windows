#include "game_effect_em6a.h"
#include "game_effect_r602_bc21.h"
#include "game_effect_r704_attack.h"
#include "game_effect_r702.h"
#include "game_esp14.h"
#include "game_effect_r704_radial.h"
#include "game_enemy_3031.h"
#include "game_effect_event_ev14.h"
#include "game_actor_motion_step.h"
#include "game_actor_inverse.h"
#include "game_ray_query.h"
#include "game_scene_at_geometry.h"
#include "game_actor_model_nodes.h"
#include "game_actor_two_bone.h"
#include "id_layout_rotation.h"
#include "sdk_rotation_trig.h"

#include <fenv.h>
#include <math.h>
#include <string.h>

static uint32_t word(const uint8_t *p) {
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 |
           (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static void put(uint8_t *p, uint32_t n) {
    for (unsigned i = 0; i < 4; ++i) p[i] = (uint8_t)(n >> (i * 8));
}

static float number(uint32_t bits) {
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

static void store(uint8_t *p, float value) {
    memcpy(p, &value, sizeof(value));
}

static float multiply(float a, float b) {
    volatile float result = a * b;
    return result;
}

static float add(float a, float b) {
    volatile float result = a + b;
    return result;
}

static int signed_byte(uint8_t n) {
    return n < 128 ? n : (int)n - 256;
}

void gh_esp14_construct_tail_002ffd88(uint8_t p[0x400]) {
    put(p + 0x2b0, 0);
    put(p + 0xf0, GH_ESP14_VTABLE);
}

gh_effect_status gh_esp14_init_prefix_002f1d58(uint8_t p[0x400],
    gh_effect_view record, uint32_t parameter_40, uint32_t *frontier) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2f1d58;
    if (!p || !record.bytes || record.size < 0x2f0) return GH_EFFECT_ARGUMENT;
    const uint8_t *r = record.bytes;
    if (r[0x133] != 0x14 || p[0x102] != 0x14 || word(p + 0xf0) != GH_ESP14_VTABLE)
        return GH_EFFECT_ARGUMENT;

    static const unsigned destination[] = {0x2bc, 0x2c4, 0x2cc, 0x2c0, 0x2c8, 0x2d0};
    static const uint32_t factor[] = {
        0x3c23d70a, 0x3c23d70a, 0x3dcccccd, 0x3c23d70a, 0x3c23d70a, 0x3dcccccd
    };
    float values[6];
    for (unsigned i = 0; i < 6; ++i) {
        values[i] = number(word(r + 0x13c + i * 4));
        if (!isfinite(values[i])) return GH_EFFECT_UNSUPPORTED;
    }

    fenv_t env;
    if (feholdexcept(&env)) return GH_EFFECT_UNSUPPORTED;
    if (fesetround(FE_TONEAREST)) {
        (void)fesetenv(&env);
        return GH_EFFECT_UNSUPPORTED;
    }
    for (unsigned i = 0; i < 6; ++i) values[i] = multiply(values[i], number(factor[i]));
    const float scale_s = add(multiply((float)signed_byte(r[0x190]), number(0x3dcccccd)), 1.0f);
    const float scale_t = add(multiply((float)signed_byte(r[0x191]), number(0x3dcccccd)), 1.0f);
    const float angle = multiply((float)signed_byte(r[0x192]), number(0x3d00adfd));
    const float angular_speed = add(multiply((float)signed_byte(r[0x193]), number(0x3ba3d70a)), 0.0f);
    if (fesetenv(&env)) return GH_EFFECT_UNSUPPORTED;

    put(p + 0x300, parameter_40);
    put(p + 0x2b4, r[0x12e]);
    put(p + 0x2dc, (uint32_t)signed_byte(r[0x18c]));
    put(p + 0x2e0, r[0x18d]);
    put(p + 0x2b8, (uint32_t)signed_byte(r[0x18e]));
    p[0x2e8] = r[0x18f];
    store(p + 0x2ec, scale_s);
    store(p + 0x2f0, scale_t);
    store(p + 0x2f4, angle);
    store(p + 0x2f8, angular_speed);
    for (unsigned i = 0; i < 6; ++i) store(p + destination[i], values[i]);
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_resource_00306c78(const gh_game_effects *owner,
    unsigned index, gh_esp14_resources *out, int *found) {
    if (!owner || !owner->ready || !out || !found) return GH_EFFECT_ARGUMENT;
    *found = 0;
    *out = (gh_esp14_resources){0};
    if (index >= 64 || !owner->emitter_entries[index].bytes) return GH_EFFECT_OK;
    const gh_effect_view source = owner->emitter_entries[index];
    if (source.size < 16 || word(source.bytes) != 0x004d4645) return GH_EFFECT_BOUNDS;
    const size_t geometry = word(source.bytes + 4);
    const size_t texture = word(source.bytes + 8);
    const size_t motions = word(source.bytes + 12);
    if (geometry < 16 || geometry >= texture || texture >= motions || motions >= source.size)
        return GH_EFFECT_BOUNDS;
    if (texture - geometry < 4 || motions - texture < 4 || source.size - motions < 8 ||
        word(source.bytes + geometry) != 0x00726373 ||
        word(source.bytes + texture) != 0x00334d54 ||
        word(source.bytes + motions) != 0x004d4d45)
        return GH_EFFECT_UNSUPPORTED;
    out->geometry = (gh_bundle_entry){.bytes = source.bytes + geometry, .size = texture - geometry};
    out->texture = (gh_bundle_entry){.bytes = source.bytes + texture, .size = motions - texture};
    out->motions = (gh_effect_view){source.bytes + motions, source.size - motions};
    *found = 1;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_model_create_0030fa98(gh_esp14_model *s,
    const gh_esp14_model_bindings *b, int *found, uint32_t *frontier) {
    if (!frontier || !found) return GH_EFFECT_ARGUMENT;
    *frontier = 0x30fa98;
    *found = 0;
    if (!s || !b || !b->pools || !b->work || !b->factory_serial) return GH_EFFECT_ARGUMENT;
    if (s->handle) {
        if (s->pools != b->pools || !s->object.ready) return GH_EFFECT_ARGUMENT;
        *found = 1;
        *frontier = 0;
        return GH_EFFECT_OK;
    }
    const gh_room_vector *all, *objects;
    *frontier = 0x30fb70;
    if (gh_room_registry_view(b->pools, 0x754c30, &all) ||
        gh_room_registry_view(b->pools, 0x754c58, &objects)) return GH_EFFECT_ARGUMENT;
    const uint32_t flags = word((const uint8_t *)b->work + 0x594);
    if (all->count == all->capacity || objects->count == objects->capacity || (flags & 0x10000u)) {
        *frontier = 0;
        return GH_EFFECT_OK;
    }

    gh_room_arena_allocation storage;
    *frontier = 0x3139e0;
    if (gh_room_arena_allocate_002a9538(b->pools, 0x754c10, flags, 0x4e0, 16, &storage))
        return GH_EFFECT_UNSUPPORTED;
    if (!storage.pointer) {
        *frontier = 0;
        return GH_EFFECT_OK;
    }

    uint8_t *p = storage.pointer;
    memset(p, 0, storage.bytes);
    gh_title_player_view view;
    if (gh_game_actor_construct_0014e990(p, storage.bytes, &view)) {
        (void)gh_room_arena_free_002a9680(b->pools, storage);
        return GH_EFFECT_UNSUPPORTED;
    }
    put(p + 0x214, 0x44b840);
    view.original_vtable214 = 0x44b840;
    view.initial_memory = GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO;
    p[0x2fc] = (*b->factory_serial)++;
    p[0x2fe] = p[0x300] = 0;
    p[0x2ff] = p[0x301] = 5;
    put(p + 0x2d0, 0x10000000);
    /* 2C8 is the guest 754240 arena pointer. The actual arena allocation
     * above owns 754C10 separately; no pointer token is dereferenced. */
    s->object = (gh_game_title_player){
        .allocation = {storage.pointer, &b->pools->arenas[2]},
        .heap = b->pools->heap, .view = view, .ready = 1,
        .allocation_domain = GH_PLAYER_ALLOCATION_ROOM_ARENA, .arena_allocation = storage
    };
    s->pools = b->pools;
    *frontier = 0x30fcc0;
    if (gh_room_object_register(b->pools, &s->object, s, GH_ESP_MODEL_KIND, 9, &s->handle)) {
        (void)gh_game_title_player_release(&s->object);
        s->pools = NULL;
        return GH_EFFECT_UNSUPPORTED;
    }
    *found = 1;
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_model_initialize_002f1b60(gh_esp14_model *s,
    const gh_esp14_model_bindings *b, const gh_esp14_resources *r,
    int *original, uint32_t *frontier) {
    if (!frontier || !original) return GH_EFFECT_ARGUMENT;
    *original = 0;
    *frontier = 0x2b8820;
    if (!s || !b || !r || !s->handle || s->pools != b->pools ||
        !s->object.ready || !b->packet_heap || !b->fog_rgb) return GH_EFFECT_ARGUMENT;
    uint8_t *p = s->object.view.bytes;
    if (!s->virtual_initialized) {
        p[0x4d4] = 0;
        put(p + 0x254, word(p + 0x254) | 0x08000000u);
        put(p + 0x4a8, word(p + 0x4a8) | 0x10000000u);
        s->virtual_initialized = 1;
    }
    *frontier = 0x149738;
    if (!s->model.bound && gh_actor_model_bind_packet_inputs(&s->model, b->packet_heap, b->fog_rgb))
        return GH_EFFECT_ARGUMENT;
    gh_actor_model_status status = gh_actor_model_initialize_00149738(&s->model,
        &s->object.view, b->work, b->pools, &r->geometry, &r->texture, 0, 0, b->policy, original);
    if (status) {
        if (s->model.frontier) *frontier = s->model.frontier;
        return status == GH_ACTOR_MODEL_ARGUMENT ? GH_EFFECT_ARGUMENT : GH_EFFECT_UNSUPPORTED;
    }
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_model_dispose(gh_esp14_model *s) {
    if (!s) return GH_EFFECT_ARGUMENT;
    if (gh_actor_model_release(&s->model)) return GH_EFFECT_UNSUPPORTED;
    if (s->handle) {
        gh_room_pool_status status = gh_room_object_unregister(s->pools, s->handle, s);
        if (status && !(s->model_destroyed && status == GH_POOL_BOUNDS))
            return GH_EFFECT_UNSUPPORTED;
        s->handle = 0;
    }
    if (gh_game_title_player_release(&s->object)) return GH_EFFECT_UNSUPPORTED;
    *s = (gh_esp14_model){0};
    return GH_EFFECT_OK;
}

static unsigned half(const uint8_t *p) {
    return p[0] | (unsigned)p[1] << 8;
}

static void put_half(uint8_t *p, unsigned n) {
    p[0] = (uint8_t)n;
    p[1] = (uint8_t)(n >> 8);
}

/* 306CC8 -> 306A08 uses a zero-based EMM table row. The caller's
 * stored 2B8 is one-based; zero means the static kind500 model. */
static gh_effect_status select_model_motion(gh_esp14_model *child,
    const gh_esp14_model_bindings *bindings,const gh_esp14_resources *resources,
    uint32_t selection,uint32_t *frontier)
{
    *frontier=0x306cc8;
    const gh_effect_view source=resources->motions;
    if(!source.bytes||source.size<16||word(source.bytes)!=0x004d4d45u)
        return GH_EFFECT_BOUNDS;
    const uint32_t count=word(source.bytes+4);
    if(count>(source.size-16)/4)return GH_EFFECT_BOUNDS;
    if(selection>count)return GH_EFFECT_OK;
    const uint32_t offset=word(source.bytes+16+4*(size_t)(selection-1));
    if(!offset)return GH_EFFECT_OK;
    gh_motion_view motion;
    if(offset<16+(size_t)count*4||gh_motion_open_mtb3(source.bytes,source.size,offset,&motion))
        return GH_EFFECT_BOUNDS;
    if(!bindings->canonical_rate)return GH_EFFECT_ARGUMENT;
    child->motion_source=source;
    child->motion_offset=offset;
    child->motion_work=bindings->work;
    child->motion_rate=bindings->canonical_rate;
    return GH_EFFECT_OK;
}

static gh_effect_status move_model_motion(gh_esp14_model *child,const gh_boot_work *work,
    gh_static_transform_policy policy,uint32_t *frontier)
{
    if(child->motion_work!=work||!child->motion_rate)return GH_EFFECT_ARGUMENT;
    const gh_actor_motion_bindings bindings={.model=&child->model,.resource=child->motion_source.bytes,
        .resource_bytes=child->motion_source.size,.work=child->motion_work};
    if(!child->motion.complete){
        gh_actor_motion_status status=gh_actor_motion_begin_initial_00157568(&child->motion,
            &bindings,child->motion_offset,SIZE_MAX);
        if(status){
            *frontier=child->motion.frontier?child->motion.frontier:0x157568;
            return GH_EFFECT_UNSUPPORTED;
        }
    }
    int ended;
    if(gh_actor_motion_step_00157c18(&child->motion,*child->motion_rate,policy,&ended,frontier)){
        if(!*frontier)*frontier=0x157c18;
        return GH_EFFECT_UNSUPPORTED;
    }
    child->motion_step_applied=1;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_model_move_002b8850(gh_esp14_model *child,
    const gh_boot_work *work, gh_static_transform_policy policy, uint32_t *frontier) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2b8850;
    if (!child || !child->object.ready || !child->model.ready || !work)
        return GH_EFFECT_ARGUMENT;
    const uint8_t *p = child->object.view.bytes;
    if (!(word((const uint8_t *)work + 0x5d8) & 0x10000000u)) {
        if (!p[0x4d4]) {
            if (word(p + 0x4d0)) {
                *frontier=0x1582a0;
                return GH_EFFECT_UNSUPPORTED;
            }
            if (child->motion_source.bytes&&!child->motion_step_applied) {
                gh_effect_status status=move_model_motion(child,work,policy,frontier);
                if(status)return status;
            }
        }
        if (word(p + 0x2f8) & 1u) {
            *frontier = 0x150128;
            return GH_EFFECT_UNSUPPORTED;
        }
        if (gh_actor_model_update_hierarchy_00149eb8(&child->model, policy)) {
            *frontier = child->model.frontier ? child->model.frontier : 0x149eb8;
            return GH_EFFECT_UNSUPPORTED;
        }
        child->motion_step_applied=0;
    }
    *frontier = 0;
    return GH_EFFECT_OK;
}

static gh_effect_status model_pose(const gh_esp14_bindings *b, gh_esp14_instance *s,
    uint8_t *p, uint32_t *frontier) {
    float xyz[4], matrix[16], rotation[3] = {0};
    gh_effect_status status = gh_effect_node_world_position_native(
        b->effects, 0, s->slot, s->serial, xyz, b->model.policy, frontier);
    if (status) return status;
    float scale[3] = {number(word(p + 0x20)), number(word(p + 0x24)), number(word(p + 0x20))};
    status = gh_effect_node_set_scale_native(b->effects, 0, s->slot, s->serial, scale, frontier);
    if (status) return status;
    if (number(word(p + 0x20)) != 0 && number(word(p + 0x24)) != 0 &&
        number(word(p + 0x28)) != 0) {
        status = gh_effect_node_world_matrix_native(
            b->effects, 0, s->slot, s->serial, matrix, b->model.policy, frontier);
        if (status) return status;
        *frontier = 0x147c88;
        if (!b->atan_coeff || gh_actor_matrix_extract_euler_00147c88(
            matrix, b->atan_coeff, rotation, b->model.policy, frontier))
            return GH_EFFECT_UNSUPPORTED;
    }
    uint8_t *child = s->child.object.view.bytes;
    memcpy(s->child.object.view.alias_f0, xyz, 12);
    memcpy(child + 0x110, scale, 12);
    memcpy(child + 0x100, rotation, 12);
    memcpy(child + 0x240, p + 0x188, 16);
    return GH_EFFECT_OK;
}

static gh_effect_status configure_model_packets(gh_esp14_model *child,
    const uint8_t *p, int test_only, uint32_t *frontier) {
    static const uint64_t alpha[] = {
        UINT64_C(0x8000000044), UINT64_C(0x8000000048), UINT64_C(0x80000000a1),
        UINT64_C(0x8000000041), UINT64_C(0x8000000068), UINT64_C(0x80000000a4),
        UINT64_C(0x8000000009), UINT64_C(0x8000000042), UINT64_C(0x8000000006)
    };
    *frontier = 0x14d700;
    const uint32_t flags = word(p + 0x11c);
    if (test_only && !(flags & 0x80000u)) return GH_EFFECT_OK;
    if (!test_only && p[0x247] >= sizeof(alpha) / sizeof(*alpha))
        return GH_EFFECT_UNSUPPORTED;
    uint8_t *object = child->object.view.bytes;
    unsigned nodes = object[0x2b1];
    if (!nodes) return GH_EFFECT_ARGUMENT;
    for (unsigned i = 0; i < nodes; ++i) {
        const gh_actor_node_packets *packet;
        if (gh_actor_model_packet_at(&child->model, i, &packet) || !packet->ready || !packet->node)
            return GH_EFFECT_UNSUPPORTED;
        if (!test_only) {
            memcpy(packet->node + 0x50, &alpha[p[0x247]], 8);
            memcpy(packet->node + 0x100, &alpha[p[0x247]], 8);
        }
        if (flags & 0x80000u) {
            static const uint64_t test = 0x51011;
            memcpy(packet->node + 0x30, &test, 8);
            memcpy(packet->node + 0xe0, &test, 8);
        }
    }
    const unsigned blend_flags = (flags >> 13) & 3;
    if (!test_only && blend_flags) {
        static const uint8_t mask[] = {0, 2, 5, 1};
        put_half(object + 0x2ac, mask[blend_flags]);
        put(object + 0x2c0, 3);
    }
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_initialize_002f1d58(gh_esp14_instance *s,
    const gh_esp14_bindings *b, const gh_effect_esp_view *v, unsigned slot,
    uint32_t parameter_40, int *original, uint32_t *frontier) {
    if (!frontier || !original) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2f1d58;
    *original = 0;
    if (!s || !b || !b->effects || !v || v->type != 0x14 || v->payload_size != 0x400 ||
        !v->record.bytes || v->record.size < 0x2f0 || !v->serial ||
        ((v->actor || v->selector) && !gh_effect_model_esp_actor_is_bound(b->effects,v)))
        return GH_EFFECT_ARGUMENT;
    gh_effect_esp_view canonical;
    if (gh_effect_create_esp_at(b->effects, slot, &canonical) ||
        canonical.serial != v->serial || canonical.payload != v->payload ||
        canonical.record.bytes != v->record.bytes) return GH_EFFECT_ARGUMENT;
    if (s->stage && (s->effects != b->effects || s->slot != slot || s->serial != v->serial))
        return GH_EFFECT_ARGUMENT;
    if (s->complete) {
        *original = s->stage == 7;
        *frontier = 0;
        return GH_EFFECT_OK;
    }

    gh_effect_status status;
    uint8_t *p = v->payload;
    const uint8_t *record = v->record.bytes;
    if (!s->stage) {
        status = gh_esp14_init_prefix_002f1d58(p, v->record, parameter_40, frontier);
        if (status) return status;
        s->effects = b->effects;
        s->slot = slot;
        s->serial = v->serial;
        s->stage = 1;
    }
    if (s->stage == 1) {
        *frontier = 0x306c78;
        int found = 0;
        status = gh_esp14_resource_00306c78(b->effects, word(p + 0x2b4), &s->resources, &found);
        if (status) return status;
        if (!found) {
            s->complete = 1;
            *frontier = 0;
            return GH_EFFECT_OK;
        }
        if (word(p + 0x2dc) != 0) {
            *frontier = 0x2f1c04;
            return GH_EFFECT_UNSUPPORTED;
        }
        status = gh_esp14_model_create_0030fa98(&s->child, &b->model, &found, frontier);
        if (status) return status;
        if (!found) {
            s->complete = 1;
            *frontier = 0;
            return GH_EFFECT_OK;
        }
        s->stage = 2;
    }
    if (s->stage == 2) {
        int model_return;
        status = gh_esp14_model_initialize_002f1b60(&s->child, &b->model, &s->resources,
            &model_return, frontier);
        if (status) return status;
        if (!model_return) {
            *frontier = 0x312708;
            return GH_EFFECT_UNSUPPORTED;
        }
        s->stage = 3;
    }
    if (s->stage == 3) {
        if (p[0x2e8]) {
            const unsigned bank = half(p + 0x23a);
            const gh_esp14_nested_request request = {
                .request = {bank, half(p + 0x23c), &s->child.object.view, -1, -1},
                .group_74 = p[0x2e8], .config_40 = word(p + 0x300), .config_48 = word(p + 0x104)
            };
            *frontier = 0x306528;
            if (bank >= 0x8000 || !b->nested_create) return GH_EFFECT_UNSUPPORTED;
            int ignored;
            status = b->nested_create(b->context, &request, &s->child.model, &ignored, frontier);
            if (status) {
                if (!*frontier) *frontier = 0x306528;
                return status;
            }
        }
        s->stage = 4;
    }
    if (s->stage == 4) {
        uint8_t *child = s->child.object.view.bytes;
        if (record[0x196]) child[0x2b5] = record[0x196];
        if (record[0x197]) {
            put(child + 0x250, word(child + 0x250) | 0x10000u);
            put_half(child + 0x2ae, 6000);
        }
        put(p + 0x11c, word(p + 0x11c) & ~0x40000000u);
        status = model_pose(b, s, p, frontier);
        if (status) return status;
        s->stage = 5;
    }
    if (s->stage == 5) {
        status = configure_model_packets(&s->child, p, 0, frontier);
        if (status) return status;
        uint32_t motion=word(p+0x2b8);
        if(motion){
            status=select_model_motion(&s->child,&b->model,&s->resources,motion,frontier);
            if(status)return status;
        }
        if (word(p + 0x2ec) != 0x3f800000 || word(p + 0x2f0) != 0x3f800000 ||
            (word(p + 0x2f4) & 0x7fffffffu) || (word(p + 0x2f8) & 0x7fffffffu)) {
            *frontier = 0x14d7d0;
            return GH_EFFECT_UNSUPPORTED;
        }
        uint8_t *child = s->child.object.view.bytes;
        put(child + 0x254, word(child + 0x254) | 0x08000000u);
        s->stage = 6;
    }
    if (s->stage == 6) {
        status = gh_esp14_model_move_002b8850(&s->child, b->model.work, b->model.policy, frontier);
        if (status) return status;
        s->stage = 7;
    }
    s->complete = 1;
    *original = 1;
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp04_initialize_002e64b0(gh_esp14_instance *s,
    const gh_esp14_bindings *b, const gh_effect_esp_view *v, unsigned slot,
    uint32_t parameter_40, int *original, uint32_t *frontier)
{
    if (!frontier || !original) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2e64b0;
    *original = 0;
    if (!s || !b || !b->effects || !v || v->type != 4 || v->payload_size != 0x400 ||
        v->record.size != 0x2f0)
        return GH_EFFECT_ARGUMENT;
    const int om307=gh_effect_r100_om307_esp04_is_bound(b->effects,v);
    if (!om307 && !gh_effect_ev7a_esp04_is_bound(b->effects,v) && !gh_effect_model_esp_actor_is_bound(b->effects,v))
        return GH_EFFECT_ARGUMENT;
    uint8_t *p = v->payload;
    const uint8_t *r = v->record.bytes;
    const int charge = word(p + 0x23a) == 0x00190000u &&
        !word(r + 0x16c) && (r[0xbe] == 8 || r[0xbe] == 9) &&
        r[0x12e] >= 7 && r[0x12e] <= 9;
    const int paired_throw = word(r + 0x16c) == 2 && r[0x12e] == 5;
    /*21E3A0's six attacks share the original model4/model5 shards.
     * BD06/07,0A/0B and24/25 already carry the full authored EST hash
     * and source epoch into this child. Model4 follows the same mode2
     * ballistic, pose, fade and kind500 teardown as model5. */
    const uint32_t r704_tag = word(p + 0x23a);
    const int r704_shard =
        (r704_tag == 0x000600bdu || r704_tag == 0x000700bdu || r704_tag == 0x000a00bdu ||
         r704_tag == 0x000b00bdu || r704_tag == 0x002400bdu || r704_tag == 0x002500bdu) &&
        word(r + 0x16c) == 2 && !word(r + 0x170) && (r[0x12e] == 4 || r[0x12e] == 5) &&
        (r[0xbe] == 40 || r[0xbe] == 41) && gh_effect_r704_native_esp_is_bound(b->effects, v);
    const int em65_player_shard =
        ((r704_tag == 0x002900bdu && !r[0xbe]) || (r704_tag == 0x002a00bdu && r[0xbe] == 0xfe)) &&
        word(r + 0x16c) == 2 && !word(r + 0x170) && (r[0x12e] == 4 || r[0x12e] == 5) && !word(p + 0x10c) &&
        gh_effect_player_attachment_esp_is_bound(b->effects, v);
    const int heat_activation = word(p + 0x23a) == 0x00220000u &&
        !word(r + 0x16c) && r[0x12e] >= 7 && r[0x12e] <= 9;
    const int debris = om307 && word(r + 0x16c) == 2 && r[0x12e] == 2;
    const int held_impact = paired_throw && word(p + 0x23a) == 0x001900a8u && word(r + 0x170) == 3;
    const int em64_shard=paired_throw&&word(r+0x170)==3&&
        gh_effect_r602_bc21_esp_bound(b->effects,v);
    const int em6a = paired_throw &&
                     (word(p + 0x23a) == 0x000600c2u || word(p + 0x23a) == 0x000a00c2u ||
                      word(p + 0x23a) == 0x000b00c2u || word(p + 0x23a) == 0x001d00c2u ||
                      word(p + 0x23a) == 0x001e00c2u || word(p + 0x23a) == 0x000f00c2u ||
                      word(p + 0x23a) == 0x002000c2u) &&
                     word(r + 0x170) == 3 && gh_effect_em6a_entry_esp_is_bound(b->effects, v);
    if (!v->target120_known_null || word(p + 0x120) || (!paired_throw && !r704_shard && !em65_player_shard && !heat_activation && !charge && !debris) ||
        (word(r + 0x170) && !held_impact && !em6a && !em64_shard) || r[0x174] || word(r + 0x18c) || r[0x190] || r[0x191] || r[0x192])
        return GH_EFFECT_UNSUPPORTED;
    if (s->stage && (s->effects != b->effects || s->slot != slot || s->serial != v->serial))
        return GH_EFFECT_ARGUMENT;
    if (s->complete) {
        *original = s->stage == 7;
        *frontier = 0;
        return GH_EFFECT_OK;
    }
    gh_effect_status status;
    int found;
    if (!s->stage) {
        gh_effect_view impact;
        *frontier = 0x306030;
        status = gh_effect_est_at_00306030(b->effects, 0, 1, &impact);
        if (status) return status;
        if (!impact.bytes || impact.size < 16 || word(impact.bytes) != 0x00545345u)
            return GH_EFFECT_UNSUPPORTED;
        put(p + 0x2b4, r[0x12e]);
        put(p + 0x2d4, word(r + 0x16c));
        put(p + 0x2d8, word(r + 0x170));
        store(p + 0x2c0, multiply(number(word(r + 0x13c)), 0.1f));
        store(p + 0x2c4, multiply(number(word(r + 0x140)), 0.1f));
        put(p + 0x2e8, parameter_40);
        if ((int16_t)half(p + 0x238) < 1 && !r[0x293]) {
            put_half(p + 0x238, 0xff);
            put(p + 0x2dc, 4);
        }
        s->effects = b->effects;
        s->slot = slot;
        s->serial = v->serial;
        s->stage = 1;
    }
    if (s->stage == 1) {
        *frontier = 0x306c78;
        status = gh_esp14_resource_00306c78(b->effects, word(p + 0x2b4), &s->resources, &found);
        if (status) return status;
        if (found) {
            status = gh_esp14_model_create_0030fa98(&s->child, &b->model, &found, frontier);
            if (status) return status;
        }
        if (!found) {
            s->complete = 1;
            *frontier = 0;
            return GH_EFFECT_OK;
        }
        s->stage = 2;
    }
    if (s->stage == 2) {
        status = gh_esp14_model_initialize_002f1b60(&s->child, &b->model, &s->resources,
            &found, frontier);
        if (status) return status;
        if (!found) {
            *frontier = 0x312708;
            return GH_EFFECT_UNSUPPORTED;
        }
        s->stage = 3;
    }
    if (s->stage == 3) {
        put(p + 0x11c, word(p + 0x11c) & ~0x40000000u);
        status = model_pose(b, s, p, frontier);
        if (status) return status;
        status = configure_model_packets(&s->child, p, 1, frontier);
        if (status) return status;
        s->stage = 6;
    }
    status = gh_esp14_model_move_002b8850(&s->child, b->model.work, b->model.policy, frontier);
    if (status) return status;
    s->stage = 7;
    s->complete = 1;
    *original = 1;
    return GH_EFFECT_OK;
}

static gh_effect_status set_esp04_world_position(const gh_esp14_bindings *b, unsigned slot,
    const gh_effect_esp_view *v, const float position[4], uint32_t *frontier)
{
    if (v->parent_emitter < 0)
        return gh_effect_node_set_position_native(b->effects, 0, slot, v->serial, position, frontier);
    float parent[16], inverse[16], local[4];
    gh_effect_status status = gh_effect_node_world_matrix_native(b->effects, 1,
        (unsigned)v->parent_emitter, v->parent_serial, parent, b->model.policy, frontier);
    if (status) return status;
    if (gh_actor_matrix_inverse_00147568(parent, inverse, b->model.policy, frontier) ||
        gh_scene_at_apply_world_001508d8(inverse, position, local))
        return GH_EFFECT_UNSUPPORTED;
    return gh_effect_node_set_position_native(b->effects, 0, slot, v->serial, local, frontier);
}

/* Mode 0 samples a fixed floor height once and bounces against it (2E6EE8/2E6B88). */
static gh_effect_status move_esp04_floor_002e6ee8(const gh_esp14_bindings *b,
    unsigned slot, const gh_effect_esp_view *v, uint32_t *frontier)
{
    uint8_t *p = v->payload;
    const uint32_t flags = word(p + 0x2dc);
    float position[4], hit_at[4] = {0, 0, 0, 1};
    gh_effect_status status = gh_effect_node_world_position_native(b->effects, 0,
        slot, v->serial, position, b->model.policy, frontier);
    if (status) return status;

    if (!(flags & 2)) {
        if (!v->scene_actors) {
            *frontier = 0x131e10;
            return GH_EFFECT_ARGUMENT;
        }
        gh_scene_ray_request ray = {
            .mask = 2, .segmented = 1, .hit_position = hit_at,
            .from = {position[0], add(position[1], 1.0f), position[2], 1},
            .to = {position[0], add(position[1], -11.0f), position[2], 1}
        };
        int hit = 0;
        gh_scene_ray_status ray_status = gh_scene_ray_query_00131e10(
            v->scene_actors, &ray, &hit, frontier);
        if (ray_status)
            return ray_status == GH_RAY_ARGUMENT ? GH_EFFECT_ARGUMENT :
                ray_status == GH_RAY_BOUNDS ? GH_EFFECT_BOUNDS : GH_EFFECT_UNSUPPORTED;
        if (!hit) return GH_EFFECT_OK;
        store(p + 0x2e0, hit_at[1]);
        put(p + 0x2dc, flags | 2);
    }

    float matrix[16], scale[3];
    status = gh_effect_node_world_matrix_native(b->effects, 0, slot, v->serial,
        matrix, b->model.policy, frontier);
    if (status) return status;
    if (gh_actor_matrix_extract_scale_00148160(matrix, scale, b->model.policy, frontier))
        return GH_EFFECT_UNSUPPORTED;
    const float half_height = multiply(scale[1], 0.5f);
    const float floor = number(word(p + 0x2e0));
    if (add(position[1], -half_height) >= floor) return GH_EFFECT_OK;

    position[1] = add(floor, half_height);
    status = set_esp04_world_position(b, slot, v, position, frontier);
    if (status) return status;
    float speed_squared = 0;
    for (unsigned i = 0; i < 3; ++i) {
        const float factor = i == 1 ? -number(word(p + 0x2c4)) : number(word(p + 0x2c0));
        const float speed = multiply(number(word(p + 0x124 + 4*i)), factor);
        store(p + 0x124 + 4*i, speed);
        speed_squared = add(speed_squared, multiply(speed, speed));
    }
    if (sqrtf(speed_squared) < 0.1f) {
        put(p + 0x2dc, word(p + 0x2dc) | 1);
        memset(p + 0x124, 0, 12);
        memset(p + 0x134, 0, 12);
        memset(p + 0x178, 0, 12);
    }
    return GH_EFFECT_OK;
}

static gh_effect_status move_esp04_ballistic_002e7098(const gh_esp14_bindings *b,
    unsigned slot, const gh_effect_esp_view *v, uint32_t *frontier)
{
    uint8_t *p = v->payload;
    float pos[4], velocity[3], hit_pos[4] = {0,0,0,1}, normal[4] = {0,0,0,1};
    gh_effect_status status = gh_effect_node_world_position_native(b->effects,
        0, slot, v->serial, pos, b->model.policy, frontier);
    if (status) return status;
    memcpy(velocity, p + 0x124, 12);
    gh_scene_ray_request ray = {
        .mask = 3, .flags = 0x24, .hit_position = hit_pos, .hit_normal = normal,
        .segmented = 1
    };
    for (unsigned i = 0; i < 3; ++i) ray.from[i] = add(pos[i], -velocity[i]);
    ray.from[3] = 1;
    memcpy(ray.to, pos, 16);
    if (ray.from[0] == pos[0] && ray.from[1] == pos[1] && ray.from[2] == pos[2])
        return GH_EFFECT_OK;
    if (!v->scene_actors) {
        *frontier = 0x131e10;
        return GH_EFFECT_ARGUMENT;
    }
    int hit = 0;
    gh_scene_ray_status ray_status = gh_scene_ray_query_00131e10(v->scene_actors, &ray, &hit, frontier);
    if (ray_status)
        return ray_status == GH_RAY_ARGUMENT ? GH_EFFECT_ARGUMENT :
            ray_status == GH_RAY_BOUNDS ? GH_EFFECT_BOUNDS : GH_EFFECT_UNSUPPORTED;
    if (!hit) return GH_EFFECT_OK;
    for (unsigned i = 0; i < 3; ++i) hit_pos[i] = add(hit_pos[i], multiply(normal[i], 0.1f));
    status = set_esp04_world_position(b, slot, v, hit_pos, frontier);
    if (status) return status;
    /* Original 2E7410 pauses mode 3 on the first solid contact. */
    if (word(p + 0x2d8) == 3)
        return gh_effect_create_esp_pause_002fbe50(b->effects, slot, v->serial, frontier);
    float dot = 0, length_squared = 0, reflection_squared = 0, reflected[3];
    for (unsigned i = 0; i < 3; ++i) {
        dot = add(dot, multiply(-velocity[i], normal[i]));
        length_squared = add(length_squared, multiply(velocity[i], velocity[i]));
    }
    const float factor = multiply(sqrtf(length_squared), number(word(p + 0x2c4)));
    for (unsigned i = 0; i < 3; ++i) {
        reflected[i] = multiply(add(multiply(add(dot, dot), normal[i]), velocity[i]), factor);
        reflection_squared = add(reflection_squared, multiply(reflected[i], reflected[i]));
    }
    if (sqrtf(reflection_squared) >= 0.05f) {
        memcpy(p + 0x124, reflected, 12);
        for (unsigned i = 0; i < 3; ++i)
            store(p + 0x178 + 4*i, multiply(number(word(p + 0x178 + 4*i)), -0.8f));
    } else {
        put(p + 0x2dc, word(p + 0x2dc) | 1);
        memset(p + 0x124, 0, 12);
        memset(p + 0x134, 0, 12);
        memset(p + 0x178, 0, 12);
    }
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp04_move_after_base_002e6868(gh_esp14_instance *s,
    const gh_esp14_bindings *b, const gh_effect_esp_view *v, int active, uint32_t *frontier)
{
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2e6868;
    if (!s || !b || !v || v->type != 4 || v->serial != s->serial ||
        !s->complete || !s->child.handle)
        return GH_EFFECT_ARGUMENT;
    gh_effect_esp_view current;
    if (gh_effect_create_esp_at(b->effects, s->slot, &current) || current.serial != v->serial)
        return GH_EFFECT_ARGUMENT;
    uint8_t *p = current.payload;
    if (!(word(p + 0x2dc) & 1)) {
        const uint32_t impact_mode = word(p + 0x2d8);
        const int held_impact =
            impact_mode == 3 && (word(p + 0x23a) == 0x001900a8u ||
                                 ((word(p + 0x23a) == 0x000600c2u || word(p + 0x23a) == 0x000a00c2u ||
                                   word(p + 0x23a) == 0x000b00c2u || word(p + 0x23a) == 0x001d00c2u ||
                                   word(p + 0x23a) == 0x001e00c2u || word(p + 0x23a) == 0x000f00c2u ||
                                   word(p + 0x23a) == 0x002000c2u) &&
                                  gh_effect_em6a_entry_esp_is_bound(b->effects, &current)));
        /* BC21's two model5 shards use original mode3: pause at the
         * first solid hit, then inherited lifetime/fade and child teardown. */
        const int em64_impact = impact_mode == 3 && gh_effect_r602_bc21_esp_bound(b->effects, &current);
        if (impact_mode && !held_impact && !em64_impact)
          return GH_EFFECT_UNSUPPORTED;
        gh_effect_status status;
        switch (word(p + 0x2d4)) {
        case 0:
            status = move_esp04_floor_002e6ee8(b, s->slot, &current, frontier);
            break;
        case 2:
            status = move_esp04_ballistic_002e7098(b, s->slot, &current, frontier);
            break;
        default:
            return GH_EFFECT_UNSUPPORTED;
        }
        if (status) return status;
    } else if (word(p + 0x2dc) & 4) {
        p[0x24c] = p[0x2e5] ? p[0x2e5] : 30;
        put(p + 0x2dc, word(p + 0x2dc) & ~4u);
    }
    uint8_t *child = s->child.object.view.bytes;
    if (!active) {
        put(child + 0x250, word(child + 0x250) | 2);
    } else {
        if (!current.target120_known_null || word(p + 0x120)) return GH_EFFECT_UNSUPPORTED;
        gh_effect_status status = model_pose(b, s, p, frontier);
        if (status) return status;
        if (p[0x24c]) {
            volatile float fade = (float)((int)p[0x24c] - (int)p[0x24d]) / (float)p[0x24c];
            store(child + 0x24c, multiply(number(word(child + 0x24c)), fade));
        }
    }
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_trans_002f2758(gh_esp14_instance *s,
    const gh_effect_esp_view *v, uint32_t *frontier) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = v && v->type == 4 ? 0x2e6af8 : 0x2f2758;
    if (!s || !v || (v->type != 4 && v->type != 0x14) || v->serial != s->serial || !s->complete ||
        !v->payload || v->payload_size != 0x400) return GH_EFFECT_ARGUMENT;
    if (s->child.handle) {
        if (v->actor) {
            if (!v->actor->bytes || v->actor->size < 0x254) return GH_EFFECT_BOUNDS;
            uint8_t *p = s->child.object.view.bytes;
            put(p + 0x250, (word(p + 0x250) & ~0x8002u) |
                (word(v->actor->bytes + 0x250) & 0x8002u));
        } else if (word(v->payload + 0x114)) {
            return GH_EFFECT_UNSUPPORTED;
        }
    }
    *frontier = 0;
    return GH_EFFECT_OK;
}

static float take_random_signed(uint32_t *seed) {
    *seed = *seed * UINT32_C(0x19660d) + UINT32_C(0x3c6ef35f);
    float base = number((*seed & 0x7fffffu) | 0x3f800000u);
    return add(add(add(base, base), -2.0f), -1.0f);
}

static int core0c_radial_profile(gh_effect_view record)
{
    if(!record.bytes||record.size!=0x2f0)return 0;
    const uint8_t *r=record.bytes;
    return word(r+4)==0x00a02000u&&r[0xbe]==0xff&&!r[0x128]&&
           !r[0x12e]&&!r[0x133]&&!r[0x136];
}

static int core0b_radial_profile(gh_effect_view record)
{
    if(!record.bytes||record.size!=0x2f0)return 0;
    const uint8_t *r=record.bytes;
    return word(r)==0x1efe8010u&&word(r+4)==0x00a00000u&&word(r+0xbc)==0x00ff0201u&&
           word(r+0x130)==1&&!word(r+0x134)&&!word(r+0x2a0);
}

static int core40_radial_profile(gh_effect_view record)
{
    if(!record.bytes||record.size!=0x2f0)return 0;
    const uint8_t *r=record.bytes;
    return word(r)==0x1efee010u&&word(r+4)==0x00a00000u&&word(r+0xbc)==0x00ff0201u&&
           !r[0x128]&&r[0x12e]==1&&word(r+0x130)==1&&!word(r+0x134)&&!word(r+0x2a0);
}

int gh_effect_core0c_radial_record_bound(const gh_game_effects *effects,gh_effect_view record)
{
    gh_effect_view group;
    return effects&&core0c_radial_profile(record)&&
           !gh_effect_est_at_00306030(effects,0,0xc,&group)&&
           group.size>=16+4*0x2f0&&word(group.bytes+4)==4&&
           record.bytes==group.bytes+16+2*0x2f0;
}

int gh_effect_core_radial_record_bound(const gh_game_effects *effects,gh_effect_view record)
{
    if(gh_effect_core0c_radial_record_bound(effects,record))return 1;
    gh_effect_view group;
    if(effects&&core40_radial_profile(record)&&!gh_effect_est_at_00306030(effects,0,0x40,&group)&&
       group.size>=16+6*0x2f0&&word(group.bytes+4)==6&&record.bytes==group.bytes+16+3*0x2f0)
        return 1;
    return effects&&core0b_radial_profile(record)&&!gh_effect_est_at_00306030(effects,0,0xb,&group)&&
           group.size>=16+6*0x2f0&&word(group.bytes+4)==6&&record.bytes==group.bytes+16+4*0x2f0;
}

static int ev04_radial_profile(gh_effect_view record)
{
    if(!record.bytes||record.size!=0x2f0)return 0;
    const uint8_t *r=record.bytes;
    return word(r)==0x1efe0010u&&word(r+4)==0x00a00000u&&r[0xbe]==0xff&&
           !r[0x128]&&r[0x12e]==10&&word(r+0x130)==1&&!word(r+0x134)&&
           !word(r+0x2a0)&&(word(r+0xbc)==0x00ff0005u||word(r+0xbc)==0x00ff0008u);
}

static int room_radial_profile(gh_effect_view record)
{
    if(!record.bytes||record.size!=0x2f0)return 0;
    const uint8_t *r=record.bytes;
    const int idle=word(r+0xbc)==0x00ff0801u&&word(r+0xc0)==0xffff0000u;
    const int burst=word(r+0xbc)==0x00ff0804u&&word(r+0xc0)==0x00010000u;
    return word(r)==0x1efe0010u&&word(r+4)==0x00a00000u&&(idle||burst)&&
       word(r+0x128)==0xff000000u&&r[0x12e]==1&&
       word(r+0x130)==1&&word(r+0x134)==0xa32u&&!word(r+0x2a0)&&
       word(r+0x2a4)==0x41100000u&&!word(r+0x2a8)&&word(r+0x2ac)==0x41100000u;
}

/* R601 SSD group zero has a persistent and a burst type-0 emitter.
 * Both use 301C20/2FD610, independent of the class-2 ring operation. */
static int ambient_position_profile(gh_effect_view record)
{
    const uint8_t*r=record.bytes;
    if(!r||record.size!=0x2f0)return 0;
    /* R801 SSD0 row 5 applies the radial position to its ESP20 trail. */
    if(word(r)==0x1e3e0010u&&word(r+4)==0xa00000u&&r[0x133]==0x20){
        uint64_t hash=UINT64_C(14695981039346656037);
        for(unsigned i=0;i<0x2f0;i++)hash=(hash^r[i])*UINT64_C(1099511628211);
        return hash==UINT64_C(0xa7a900a7218a9170)||hash==UINT64_C(0xdf2bfe3def01477b)||hash==UINT64_C(0xd7ecff861782597e);
    }
    /* R504 SSD1 rows 25 and 28 have the same 301C20 position
     * operation with two different initial centers. */
    if(word(r)==0x1e36c010u&&word(r+4)==0xa00000u&&word(r+0xbc)==0xff0801u){
        uint64_t hash=UINT64_C(14695981039346656037);
        for(unsigned i=0;i<0x2f0;i++)hash=(hash^r[i])*UINT64_C(1099511628211);
        return hash==UINT64_C(0x2677a651366b8be8)||hash==UINT64_C(0x361b798ce6af0709);
    }
    /* R202 SSD0 row2: same original301C20 radial operation, type0,
     * X/Z amplitude9. The caller additionally proves canonical SSD ownership. */
    if(word(r)==0x1efe0010u&&word(r+4)==0x00a00000u&&word(r+0xbc)==0x00ff0801u&&
       r[0xbe]==0xff&&!r[0x128]&&!r[0x133]){
        uint64_t hash=UINT64_C(14695981039346656037);
        for(unsigned i=0;i<0x2f0;i++)hash=(hash^r[i])*UINT64_C(1099511628211);
        if(hash==UINT64_C(0xc1cf6959d73443cb))return 1;
    }
    const int idle=word(r)==0x1efe0010u&&word(r+0xbc)==0x00ff0701u&&word(r+0xc0)==0xffff0000u;
    const int burst=word(r)==0x1efe8010u&&word(r+0xbc)==0x00ff000bu&&word(r+0xc0)==0x00010000u;
    return (idle||burst)&&word(r+4)==0x00a01000u&&word(r+0x128)==0xff000100u&&
        word(r+0x12c)==0xff000101u&&word(r+0x130)==1&&!word(r+0x134)&&
        !word(r+0x2a0)&&word(r+0x2a4)==0x40000000u&&!word(r+0x2a8)&&
        word(r+0x2ac)==0x40333333u&&word(r+0x2b0)==0x32000000u&&
        !word(r+0x2b4)&&word(r+0x2b8)==0x46u;
}
int gh_effect_ambient_position_bound(gh_game_effects *effects,uint32_t tag,gh_effect_view record)
{
    if(tag==0x10001u&&gh_effect_r806_row_is_bound(effects,record,4))return 1;
 return (tag&0xffffu)==3u&&ambient_position_profile(record)&&
        gh_effect_ambient_row_is_bound(effects,tag>>16,record);
}

/* Both EV7A keys use model-free world-space waves. EV29 supplies
 * three EL20 trails with the same angular and amplitude update. */
static unsigned event_radial_cut(gh_effect_view record)
{
  const uint8_t *r = record.bytes;
  if (!r || record.size != 0x2f0 || word(r + 4) != 0xa00000u)
    return 0;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < record.size; i++)
    hash = (hash ^ r[i]) * 16777619u;
  switch (hash) {
  case 0x34c200c9u:
    return 5;
  case 0x98e8c1f4u:
    return 7;
  case 0x91b5efa2u:
  case 0x777cdcd6u:
  case 0x5bd00634u:
    return 13;
  default:
    return 0;
  }
}

/* The camera transition uses two independent radial sprites. The
 * room-table sprite follows EL0A, the bank-6 sprite is in world space. */
static int ev24_radial_row(gh_effect_view row, int room)
{
  if (!row.bytes || row.size != 0x2f0 || row.bytes[0x133] || row.bytes[0xbe] != 0xff ||
      word(row.bytes + 4) != 0xa00000)
    return 0;
  uint64_t h = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < row.size; ++i)
    h = (h ^ row.bytes[i]) * UINT64_C(1099511628211);
  return h == (room ? UINT64_C(0x12c8b1d57ece7a34) : UINT64_C(0xfc065628ea3ddc1f));
}
static int ev24_el0a_radial(const gh_game_effects *effects, gh_effect_view row,
                            const gh_title_player_view *actor, const gh_title_player_view *selector)
{
  gh_effect_view group;
  return actor && actor == selector && ev24_radial_row(row, 1) &&
         gh_effect_event_actor_root_is_bound(row, actor, selector) &&
         !gh_effect_est_at_00306030(effects, 1, 1, &group) && group.bytes && group.size >= 16 + 5 * 0x2f0 &&
         word(group.bytes + 4) == 5 && row.bytes == group.bytes + 16 + 4 * 0x2f0;
}
int gh_effect_event_radial_record_bound(const gh_game_effects *effects,gh_effect_view record)
{
    gh_effect_view group;
    if(!effects||!effects->event_registered_41c)return 0;
    if(ev24_radial_row(record,0))return effects->event_data.size==0x6c60&&
        !gh_effect_est_at_00306030(effects,6,6,&group)&&group.bytes&&
        group.size>=16+3*0x2f0&&word(group.bytes+4)==3&&record.bytes==group.bytes+16+2*0x2f0;
    if(gh_effect_event_ev25_trail_bound(effects,record))return 1;
    const unsigned cut = event_radial_cut(record);
    if (cut == 5 || cut == 7)
      return !gh_effect_est_at_00306030(effects, 6, cut, &group) && group.bytes &&
             group.size == 16 + 10 * 0x2f0 && word(group.bytes + 4) == 10 &&
             record.bytes == group.bytes + 16 + 4 * 0x2f0;
    /* Match the exact row before consuming RNG. R202 EST1 owns the
     * persistent emitter. EV09 EST3 pairs a burst with a persistent row. */
    if(room_radial_profile(record)){
        const int burst=record.bytes[0xbc]==4;
        if(!burst&&!gh_effect_est_at_00306030(effects,1,1,&group)&&group.bytes&&
           group.size>=16+3*0x2f0&&word(group.bytes+4)==3&&record.bytes==group.bytes+16+2*0x2f0)return 1;
        return !gh_effect_est_at_00306030(effects,6,3,&group)&&group.bytes&&
           group.size>=16+2*0x2f0&&word(group.bytes+4)==2&&record.bytes==group.bytes+16+(burst?0:0x2f0);
    }
    if(!ev04_radial_profile(record)||
       gh_effect_est_at_00306030(effects,6,21,&group)||group.size<16+10*0x2f0||
       word(group.bytes+4)!=10)return 0;
    for(unsigned i=5;i<=7;i++)if(record.bytes==group.bytes+16+i*0x2f0)return 1;
    return 0;
}

int gh_effect_roulette_release_radial_row(gh_effect_view record)
{
 if(!record.bytes||record.size!=0x2f0)return 0;
 const uint8_t *r=record.bytes;
 return word(r)==0x1efe8010u&&word(r+4)==0x00e00000u&&
     word(r+0xbc)==0xff090003u&&!r[0x133]&&!r[0x136]&&r[0x12e]==14;
}

static int transform_wall_radial(const gh_game_effects *effects,gh_effect_view record)
{
    gh_effect_view est;
    const uint8_t *r=record.bytes;
    return effects&&r&&record.size==0x2f0&&!gh_effect_est_at_00306030(effects,0x58,1,&est)&&
        est.bytes&&est.size>=16+4*0x2f0&&word(est.bytes)==0x00545345&&word(est.bytes+4)==4&&
        r==est.bytes+16&&word(r)==0x1efe8010&&word(r+4)==0x00e00000&&
        !r[0xbe]&&!r[0x128]&&!r[0x133]&&!r[0x136]&&r[0x28e]==2;
}

/* CORE58:3D rows with the radial bit share the same type-0 operation as
 * the wall effect. The issuer authenticates the actual row and actor. */
static int transform_fade_radial(gh_effect_view record)
{
    const uint8_t *r=record.bytes;
    return r&&record.size==0x2f0&&!r[0x128]&&!r[0x133]&&!r[0x136]&&
        (int8_t)r[0xbe]>=0&&word(r)==0x1efee010u&&
        (word(r+4)==0x00a80000u||word(r+4)==0x00e80000u);
}

static int ev21_flex_radial(gh_effect_view record)
{
 const uint8_t*r=record.bytes;
 return r&&record.size==0x2f0&&word(r)==0x1e8e0010u&&word(r+4)==0xa00000u&&
  (word(r+0xbc)==0xff040401u||word(r+0xbc)==0xff080401u||word(r+0xbc)==0xff0e0401u)&&
  word(r+0xc0)==0x1d60014u&&word(r+0x128)==0xff000100u&&word(r+0x130)==0x1f000001u&&
  !word(r+0x134)&&word(r+0x18c)==0x01020600u&&word(r+0x194)==0&&word(r+0x2a0)==0x6100000u;
}
static gh_effect_status position_init_scaled(uint8_t p[0x400], gh_effect_view record,
    int mirrored,float amplitude_scale,float position[3],uint32_t *frontier,int transform_radial) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x301c20;
    if (!p || !record.bytes || record.size < 0x2f0 || !position) return GH_EFFECT_ARGUMENT;
    const uint8_t *r = record.bytes;
    if ((!transform_radial && r[0x133] != 0x14 && r[0x133] != 9 && !gh_effect_esp08_screen_row(record) &&
         !gh_effect_player_stun_row(record) && !gh_effect_roulette_release_radial_row(record) &&
         !ev21_flex_radial(record) && !(amplitude_scale == 1.0f && gh_effect_event_ev14_el5a_row(record)) &&
         !(amplitude_scale == 1.0f &&
           (core0b_radial_profile(record) || core0c_radial_profile(record) || event_radial_cut(record) ||
            core40_radial_profile(record) || ev04_radial_profile(record) || room_radial_profile(record) ||
            ev24_radial_row(record,0) ||
            ambient_position_profile(record) || gh_effect_event_ev25_trail_row(record)))) ||
        !isfinite(amplitude_scale) || !(word(r + 4) & 0x200000u))
      return GH_EFFECT_UNSUPPORTED;
    uint32_t seed = word(p + 0x220);
    float random = take_random_signed(&seed);
    float angle = multiply(add((float)signed_byte(r[0x2b3]),
                               multiply((float)signed_byte(r[0x2b8]), random)), number(0x3d00adfd));
    random = take_random_signed(&seed);
    const float hundredth = number(0x3c23d70a);
    float amplitude = add(multiply(multiply((float)signed_byte(r[0x2b9]), hundredth), random), 1);
    random = take_random_signed(&seed);
    float step = multiply(add(multiply(multiply((float)signed_byte(r[0x2ba]),
        number(0x38d1b717)), random), hundredth), number(word(r + 0x2bc)));
    float sine, cosine;
    *frontier = 0x1f7ef0;
    if (gh_id_sincos_reference(angle, &sine, &cosine)) return GH_EFFECT_UNSUPPORTED;
    amplitude=multiply(amplitude,amplitude_scale);
    if (mirrored) amplitude = -amplitude;
    const float waves[3] = {sine, cosine, cosine};
    float next[3];
    for (unsigned i = 0; i < 3; ++i) {
        float base = i == 0 && mirrored ? -position[i] : position[i];
        next[i] = add(base, multiply(multiply(number(word(r + 0x2a4 + 4 * i)),
                                              waves[i]), amplitude));
        if (!isfinite(next[i])) return GH_EFFECT_UNSUPPORTED;
    }
    if (!isfinite(step) || !isfinite(amplitude)) return GH_EFFECT_UNSUPPORTED;
    put(p + 0x220, seed);
    for (unsigned i = 0; i < 3; ++i) store(p + 0x260 + i * 4, angle);
    store(p + 0x26c, amplitude);
    store(p + 0x270, step);
    memcpy(position, next, 12);
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_effect_position_init_scaled_00301c20(uint8_t p[0x400],gh_effect_view record,
    int mirrored,float scale,float position[3],uint32_t *frontier)
{
    return position_init_scaled(p,record,mirrored,scale,position,frontier,0);
}

/* 301C20 tests row flags4 bit 21. Keep the canonical group and owner
 * check outside the generic numeric helper. */
gh_effect_status gh_effect_transform_position_00301c20(uint8_t p[0x400],
    const gh_game_effects *effects,const gh_effect_emitter_view *v,int mirrored,float scale,float position[3],uint32_t *frontier)
{
    if(!frontier)return GH_EFFECT_ARGUMENT;
    *frontier=0x301c20;
    if(!v||!v->payload||v->payload_size!=0x260||!isfinite(scale))return GH_EFFECT_UNSUPPORTED;
    const uint32_t tag=word(v->payload+0x18c);
    /*301C20 uses the identical three random draws and authored angular
     *wave on the two real EM65 hand parts, including configuration scale. */
    if (gh_effect_r704_radial_emitter_bound(effects, v) && scale == number(word(v->payload + 0x1e0)))
      return position_init_scaled(p, v->record, mirrored, scale, position, frontier, 1);
    if(gh_effect_ev28_world_radial(effects,tag,v->record) &&
       gh_effect_ev6b_world10_child_scale_bound(effects,v) && scale==number(word(v->payload+0x1e0)))
      return position_init_scaled(p,v->record,mirrored,scale,position,frontier,1);
    const int em60_impact=gh_effect_em60_impact_emitter_is_bound(effects,v);
    const int wall=tag==0x00010058u&&gh_effect_knockdown_emitter_is_bound(v)&&
        transform_wall_radial(effects,v->record);
    const int fade=tag==0x003d0058u&&gh_effect_devil_emitter_is_bound(effects,v)&&
        transform_fade_radial(v->record);
    const int em6a =
        (tag == 0x000600c2u || tag == 0x000a00c2u || tag == 0x000b00c2u || tag == 0x001d00c2u ||
         tag == 0x001e00c2u || tag == 0x000f00c2u || tag == 0x002000c2u) &&
        v->record.bytes && v->record.bytes[0x133] == 4 && gh_effect_em6a_entry_emitter_is_bound(v);
    gh_effect_view ev22_est;
    const int ev22=tag==0x000a0006u&&v->actor&&!v->selector&&
        gh_effect_event_part_is_bound(v->record,v->actor,NULL)&&
        transform_fade_radial(v->record)&&word(v->record.bytes+0x2a0)==0x06100000u&&
        !gh_effect_est_at_00306030(effects,6,10,&ev22_est)&&ev22_est.bytes&&
        ev22_est.size==16+41*0x2f0&&word(ev22_est.bytes+4)==41&&
        (v->record.bytes==ev22_est.bytes+16+22*0x2f0||
         v->record.bytes==ev22_est.bytes+16+23*0x2f0||
         v->record.bytes==ev22_est.bytes+16+24*0x2f0);
    const int ev33=gh_effect_final_radial_bound(effects,tag,v->record,v->actor,v->selector);
    const int r702=gh_effect_r702_wave_emitter_is_bound(effects,v);
    const int em30=gh_enemy3031_em30_emitter_bound(effects,v);
    const int ship=gh_effect_r501_ship_root_emitter_is_bound(effects,v);
    /* EM76 uses the same type-0 radial operation for the left/right punches,
     * double strike, step and landing. The bound emitter verifies the live
     * boss, part and exact row in its mounted CD attack directory. */
    const int em76 = (uint16_t)tag == 0xcd && v->record.bytes && v->record.size == 0x2f0 &&
                     !v->record.bytes[0x133] && word(v->record.bytes + 4) == 0x00e00000u &&
                     gh_effect_em03_emitter_is_bound(effects, v);
    /* A8:15 rows1/3/4/5/6 carry the same original bit21 radial operation.
     * The issued subtype1 receipt proves all seven complete EST records,
     * the real OM3BE factory, part0 and source epoch before this numeric path. */
    const int em50_projectile = tag == 0x1500a8u && v->record.bytes && v->record.size == 0x2f0 &&
                                (word(v->record.bytes + 4) & 0x200000u) &&
                                gh_effect_registered_object_emitter_is_bound(effects, v);
    const int em52_signal=tag==0x000400aau&&v->record.bytes&&v->record.size==0x2f0&&
        !v->record.bytes[0x133]&&!v->record.bytes[0xbe]&&
        word(v->record.bytes+4)==0x00e00000u&&gh_effect_em03_emitter_is_bound(effects,v);
    const int ev24=tag==0x10001u && ev24_el0a_radial(effects,v->record,v->actor,v->selector);
    if ((!ev24 && !wall && !fade && !em6a && !ev22 && !ev33 && !r702 && !em30 && !ship && !em76 &&
         !em50_projectile && !em52_signal && !em60_impact) ||
        (scale != 1.0f && !em6a && !r702 && !em30 && !em76 && !em50_projectile && !em52_signal && !em60_impact) ||
        ((em6a || r702 || em30 || em76 || em50_projectile || em52_signal || em60_impact) && scale != number(word(v->payload + 0x1e0))))
      return GH_EFFECT_UNSUPPORTED;
    return position_init_scaled(p,v->record,mirrored,scale,position,frontier,1);
}

gh_effect_status gh_esp14_position_init_00301c20(uint8_t p[0x400],gh_effect_view record,
    int mirrored,float position[3],uint32_t *frontier)
{
    if(record.bytes&&record.size>=0x2f0&&record.bytes[0x133]!=0x14){
        if(frontier)*frontier=0x301c20;
        return GH_EFFECT_UNSUPPORTED;
    }
    return gh_effect_position_init_scaled_00301c20(p,record,mirrored,1.0f,position,frontier);
}

static gh_effect_status wave(const uint8_t *r, const float angles[3],
    float amplitude, float out[3], uint32_t *frontier) {
    for (unsigned i = 0; i < 3; ++i) {
        *frontier = i ? 0x1f7fb8 : 0x1f7ef0;
        /* Original2FD7FC/824/84C evaluate the saved prior wave before
         * advance_wave's1F7D48 normalization.301C20's authored random
         * start can exceed pi. Both scalar VU entries consume that value
         * directly; the numeric helpers still reject nonfinite results. */
        float value;
        if (i) {
            if (gh_id_cos_reference_001f7fb8(angles[i], &value)) return GH_EFFECT_UNSUPPORTED;
        } else {
            /* 2FD7FC / 2FD988 / 2FDAB0 call 1F7EF0. Its VU block and
             * coefficients match 30A5D0: VSQRT takes the magnitude even
             * when the cosine polynomial rounds just past +/-1. */
            float unused;
            uint32_t pc;
            if (gh_sdk_rotation_sincos_reference_0030a5d0(angles[i], &value, &unused,
                    GH_STATIC_BINARY32_REFERENCE, &pc)) return GH_EFFECT_UNSUPPORTED;
        }
        out[i] = multiply(multiply(number(word(r + 0x2a4 + i * 4)), value), amplitude);
        if (!isfinite(out[i])) return GH_EFFECT_UNSUPPORTED;
    }
    return GH_EFFECT_OK;
}

static gh_effect_status advance_wave(const uint8_t *r, float *amplitude,
    float *step, float angle[3], uint32_t *frontier) {
    const float thousandth = number(0x3a83126f);
    const unsigned value = half(r + 0x2b6);
    const int signed_value = value < 0x8000 ? (int)value : (int)value - 0x10000;
    *amplitude = multiply(add(*amplitude, multiply((float)signed_value, thousandth)),
        add(multiply((float)signed_byte(r[0x2b5]), thousandth), 1));
    *step = multiply(*step, add(multiply((float)signed_byte(r[0x2b4]), thousandth), 1));
    for (unsigned i = 0; i < 3; ++i) {
        const float next = add(angle[i], multiply((float)signed_byte(r[0x2b0 + i]), *step));
        *frontier = 0x1f7d48;
        if (gh_id_angle_reference_001f7d48(next, &angle[i])) return GH_EFFECT_UNSUPPORTED;
    }
    return GH_EFFECT_OK;
}

static gh_effect_status position_move(gh_game_effects *effects, unsigned slot,
    const gh_effect_esp_view *v, int scaled, float factor,
    gh_static_transform_policy policy, uint32_t *frontier) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2fd610;
    if (!effects || !v || !v->payload || v->payload_size != 0x400 ||
        !v->record.bytes || v->record.size < 0x2f0 || policy != GH_STATIC_BINARY32_REFERENCE ||
        (scaled != 0 && scaled != 1) || !isfinite(factor)) return GH_EFFECT_ARGUMENT;
    const uint8_t *r = v->record.bytes;
    const uint32_t flags = word(r + 4);
    const int room1trail=v->type==0x20&&word(v->payload+0x23a)==0x10001u&&
        gh_effect_event_without_part_is_bound(v->record,v->actor,v->selector)&&gh_effect_esp_trail_is_bound(effects,v);
    const int trail=room1trail||(v->type==0x20&&r[0x133]==0x20&&!v->actor&&!v->selector&&
        (gh_effect_ambient_position_bound(effects,word(v->payload+0x23a),v->record)||
         (gh_effect_event_ev25_trail_bound(effects,v->record)&&gh_effect_esp_trail_is_bound(effects,v))));
    const int collateral=v->type==0&&!v->actor&&!v->selector&&
        (gh_effect_core_radial_record_bound(effects,v->record)||
         gh_effect_event_radial_record_bound(effects,v->record)||
         gh_effect_ambient_position_bound(effects,word(v->payload+0x23a),v->record));
    const int roulette=word(v->payload+0x23a)==0x002e0000u&&
        gh_effect_roulette_release_radial_row(v->record)&&
        gh_effect_player_attachment_esp_is_bound(effects,v);
    const int wall=v->type==0&&word(v->payload+0x23a)==0x00010058u&&
        gh_effect_knockdown_esp_is_bound(effects,v)&&transform_wall_radial(effects,v->record);
    const int fade=v->type==0&&word(v->payload+0x23a)==0x003d0058u&&
        gh_effect_devil_esp_is_bound(effects,v)&&transform_fade_radial(v->record);
    const int event_spark=gh_effect_event_ev14_el5a_esp_bound(effects,v);
    const int em6a = v->type == 4 &&
                     (word(v->payload + 0x23a) == 0x000600c2u || word(v->payload + 0x23a) == 0x000a00c2u ||
                      word(v->payload + 0x23a) == 0x000b00c2u || word(v->payload + 0x23a) == 0x001d00c2u ||
                      word(v->payload + 0x23a) == 0x001e00c2u || word(v->payload + 0x23a) == 0x000f00c2u ||
                      word(v->payload + 0x23a) == 0x002000c2u) &&
                     gh_effect_em6a_entry_esp_is_bound(effects, v);
    gh_effect_view ev22_est;
    const int ev22=v->type==0&&word(v->payload+0x23a)==0x000a0006u&&
        v->actor&&!v->selector&&word(r+0x2a0)==0x06100000u&&
        gh_effect_event_part_is_bound(v->record,v->actor,NULL)&&transform_fade_radial(v->record)&&
        !gh_effect_est_at_00306030(effects,6,10,&ev22_est)&&ev22_est.bytes&&
        ev22_est.size==16+41*0x2f0&&word(ev22_est.bytes+4)==41&&
        (r==ev22_est.bytes+16+22*0x2f0||r==ev22_est.bytes+16+23*0x2f0||r==ev22_est.bytes+16+24*0x2f0);
    const int ev21=v->type==0x1f&&word(v->payload+0x23a)==0xa0006u&&ev21_flex_radial(v->record)&&gh_effect_esp_trail_is_bound(effects,v);
    const int ev29=v->type==0x1f&&word(v->payload+0x23a)==0xd0006u&&
        event_radial_cut(v->record)==13&&gh_effect_esp_trail_is_bound(effects,v);
    const int part_wave=v->type==0&&word(v->payload+0x23a)==0x000a0006u&&
        v->actor&&!v->selector&&(flags==0xa80000u||flags==0xe80000u);
    /* EV19's full-row/member certificate admits only the actual radial
     * spring records, preserving the ordinary2FD610 numeric operation. */
    const int ev19 =
        (v->type == 0 || (v->type == 0x1f && gh_effect_esp_trail_is_bound(effects, v))) &&
        (word(v->payload + 0x23a) == 0x100006u || word(v->payload + 0x23a) == 0x120006u) &&
        gh_effect_final_radial_bound(effects, word(v->payload + 0x23a), v->record, v->actor, v->selector);
    const int el20_wave = !v->type && flags == 0xe00000u && v->actor && !v->selector &&
                          (word(v->payload + 0x23a) == 0x70006u || word(v->payload + 0x23a) == 0x80006u) &&
                          word(r + 0x2a0) == 0x6200000u && r[0xbe] == 1;
    const int ev33 =
        (part_wave || el20_wave || v->type == 0x20 || v->type == 1 || v->type == 0x1a) &&
        word(v->payload + 0x104) == 6 &&
        word(v->payload + 0x10c) == 0x24ffu + (word(v->payload + 0x23a) >> 16) &&
        gh_effect_final_radial_bound(effects, word(v->payload + 0x23a), v->record, v->actor, v->selector);
    /* The same captured AA04 record owns radial integration after its
     * emitter has stopped or the source has changed from2504 to24EC. */
    const int em52_signal = v->type == 0 && word(v->payload + 0x23a) == 0x000400aau && !r[0xbe] &&
                            flags == 0x00e00000u && gh_effect_em03_esp_is_bound(effects, v);
    const int ev24 = !v->type && word(v->payload+0x23a)==0x10001u &&
        ev24_el0a_radial(effects,v->record,v->actor,v->selector);
    const int ev28 = !v->type && !v->actor && !v->selector && word(v->payload + 0x104) == 6 &&
                     word(v->payload + 0x10c) == UINT32_MAX &&
                     gh_effect_ev28_world_radial(effects, word(v->payload + 0x23a), v->record);
    int supported = gh_effect_em60_impact_esp_is_bound(effects, v) || ev24 || ev28 || em52_signal ||
                    (word(v->payload + 0x23a) == 0x1500a8u && (v->type == 0 || v->type == 9) &&
                     gh_effect_registered_object_esp_is_bound(effects, v)) ||
                    gh_effect_r704_radial_esp_bound(effects,v) ||
                    gh_effect_r501_ship_esp_is_bound(effects, v) ||
                    (!v->type && (word(v->payload + 0x23a) & 65535u) == 0xcd &&
                     gh_effect_em03_esp_is_bound(effects, v)) ||
                    gh_effect_em30_esp_is_bound(effects, v) ||
                    gh_effect_r702_wave_esp_is_bound(effects, v) || ev19 || ev33 || ev21 || ev29 || ev22 ||
                    em6a || v->type == 0x14 || trail || collateral || roulette || wall || fade ||
                    event_spark ||
                    (v->type == 0 && gh_effect_player_stun_row(v->record) &&
                     gh_effect_player_attachment_esp_is_bound(effects, v)) ||
                    (v->type == 9 && gh_effect_esp_trail_is_bound(effects, v)) ||
                    (v->type == 8 && gh_effect_esp08_screen_row(v->record) && !v->actor && !v->selector &&
                     v->parent_emitter == -1);
    gh_effect_view accumulating_est;
    const uint32_t accumulating_tag=word(v->payload+0x23a);
    const unsigned accumulating_index=accumulating_tag>>16;
    const int accumulating=v->type==0x14&&!v->actor&&!v->selector&&flags==0x00b00000u&&
        (accumulating_tag==0x000a0006u||accumulating_tag==0x000b0006u)&&
        word(v->payload+0x10c)==0x24ffu+accumulating_index&&
        !gh_effect_est_at_00306030(effects,6,accumulating_index,&accumulating_est)&&accumulating_est.bytes&&
        ((accumulating_index==10&&word(accumulating_est.bytes+4)==51&&accumulating_est.size==16+51*0x2f0&&
          (r==accumulating_est.bytes+16||r==accumulating_est.bytes+16+0x2f0||
           r==accumulating_est.bytes+16+2*0x2f0||r==accumulating_est.bytes+16+49*0x2f0))||
         (accumulating_index==11&&word(accumulating_est.bytes+4)==11&&accumulating_est.size==16+11*0x2f0&&
          r==accumulating_est.bytes+16+3*0x2f0));
    if (!supported || (flags & 0x10200000u) != 0x00200000u || ((flags & 0x100000u)&&!accumulating))
        return GH_EFFECT_UNSUPPORTED;
    gh_effect_esp_view canonical;
    if (gh_effect_create_esp_at(effects, slot, &canonical) ||
        canonical.serial != v->serial || canonical.payload != v->payload)
        return GH_EFFECT_ARGUMENT;
    uint8_t *p = v->payload;
    float pos[3], accumulated[4], last_delta[4];
    memcpy(accumulated, p + 0x290, 16);
    memcpy(last_delta, p + 0x280, 16);
    for (unsigned i = 0; i < 3; ++i) {
        const float velocity = number(word(p + 0x124 + i * 4));
        pos[i] = add(number(word(p + 0x40 + i * 4)), scaled ? multiply(velocity, factor) : velocity);
    }
    if (scaled && half(p + 0x22e) == half(p + 0x230)) {
        for (unsigned i = 0; i < 4; ++i) {
            const float delta = multiply(last_delta[i], factor);
            if (i < 3) pos[i] = add(pos[i], delta);
            accumulated[i] = add(accumulated[i], delta);
            if (!isfinite(accumulated[i])) return GH_EFFECT_UNSUPPORTED;
        }
        gh_effect_status status = gh_effect_node_set_position_native(effects, 0, slot, v->serial, pos, frontier);
        if (status) return status;
        memcpy(p + 0x290, accumulated, 16);
        return GH_EFFECT_OK;
    }

    float angle[3], amplitude = number(word(p + 0x26c)), step = number(word(p + 0x270));
    float prior[3], current[3], next[3];
    memcpy(angle, p + 0x260, 12);
    gh_effect_status status = accumulating?GH_EFFECT_OK:wave(r, angle, amplitude, prior, frontier);
    if (status) return status;
    /* Original2FD7D8: bit20 jumps to2FD874, bypassing removal of the
     * cached accumulation and previous wave; current wave accumulates. */
    if(!accumulating)for (unsigned i = 0; i < 3; ++i) pos[i] = add(add(pos[i], -accumulated[i]), -prior[i]);
    status = advance_wave(r, &amplitude, &step, angle, frontier);
    if (status) return status;
    status = wave(r, angle, amplitude, current, frontier);
    if (status) return status;
    float lookahead_angle[3], lookahead_amplitude = amplitude, lookahead_step = step;
    memcpy(lookahead_angle, angle, 12);
    status = advance_wave(r, &lookahead_amplitude, &lookahead_step, lookahead_angle, frontier);
    if (status) return status;
    status = wave(r, lookahead_angle, lookahead_amplitude, next, frontier);
    if (status) return status;
    for (unsigned i = 0; i < 3; ++i) {
        pos[i] = add(pos[i], current[i]);
        last_delta[i] = add(next[i], -current[i]);
    }
    status = gh_effect_node_set_position_native(effects, 0, slot, v->serial, pos, frontier);
    if (status) return status;
    memcpy(p + 0x260, angle, 12);
    store(p + 0x26c, amplitude);
    store(p + 0x270, step);
    memcpy(p + 0x280, last_delta, 12);
    memset(p + 0x290, 0, 12);
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_position_move_002fd610(gh_game_effects *effects, unsigned slot,
    const gh_effect_esp_view *v, int scaled, float factor,
    gh_static_transform_policy policy, uint32_t *frontier) {
    fenv_t env;
    if (feholdexcept(&env)) return GH_EFFECT_UNSUPPORTED;
    if (fesetround(FE_TONEAREST)) {
        (void)fesetenv(&env);
        return GH_EFFECT_UNSUPPORTED;
    }
    gh_effect_status status = position_move(effects, slot, v, scaled, factor, policy, frontier);
    return fesetenv(&env) ? GH_EFFECT_UNSUPPORTED : status;
}

static gh_effect_status move_after_base(gh_esp14_instance *s,
    const gh_esp14_bindings *b, const gh_effect_esp_view *v, int active,
    uint32_t *frontier) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2f2250;
    if (!s || !b || !v || v->type != 0x14 || v->serial != s->serial ||
        !s->complete || s->stage != 7 || !s->child.handle || b->effects != s->effects)
        return GH_EFFECT_ARGUMENT;
    gh_effect_esp_view canonical;
    if (gh_effect_create_esp_at(s->effects, s->slot, &canonical) ||
        canonical.serial != s->serial || canonical.payload != v->payload) return GH_EFFECT_ARGUMENT;
    uint8_t *child = s->child.object.view.bytes;
    if (!active) {
        put(child + 0x250, word(child + 0x250) | 2u);
        *frontier = 0;
        return GH_EFFECT_OK;
    }
    uint8_t *p = v->payload;
    if (!v->target120_known_null || word(p + 0x120)) {
        *frontier = 0x307118;
        return GH_EFFECT_UNSUPPORTED;
    }
    if (p[0x2e9]) {
        *frontier = 0x1491d0;
        return GH_EFFECT_UNSUPPORTED;
    }
    const gh_actor_node_packets *packets[255];
    const unsigned count = child[0x2b1];
    if (!count) return GH_EFFECT_ARGUMENT;
    for (unsigned i = 0; i < count; ++i) {
        if (gh_actor_model_packet_at(&s->child.model, i, &packets[i]) || !packets[i]->node) {
            *frontier = 0x14b6f8;
            return GH_EFFECT_UNSUPPORTED;
        }
    }
    float uv[2] = {
        add(number(word(packets[0]->node + 0x38c)), number(word(p + 0x2bc))),
        add(number(word(packets[0]->node + 0x390)), number(word(p + 0x2c0)))
    };
    /* 2F2460..2F24F4 adds the waves to the scrolling first packet.
     * Delay both phase writes until model_pose succeeds on this invocation. */
    float next_phase[2];
    for (unsigned i = 0; i < 2; ++i) {
        const float speed = number(word(p + 0x2cc + i * 4));
        if (speed != 0.0f) {
            const float phase = number(word(p + 0x2d4 + i * 4));
            float value, unused;
            if (i ? gh_id_cos_reference_001f7fb8(phase, &value) :
                    gh_id_sincos_reference(phase, &value, &unused)) {
                *frontier = i ? 0x1f7fb8 : 0x1f7ef0;
                return GH_EFFECT_UNSUPPORTED;
            }
            uv[i] = add(uv[i], multiply(value, number(word(p + 0x2c4 + i * 4))));
            if (gh_id_angle_reference_001f7d48(add(phase, speed), &next_phase[i])) {
                *frontier = 0x1f7d48;
                return GH_EFFECT_UNSUPPORTED;
            }
        }
        if (!isfinite(uv[i])) return GH_EFFECT_UNSUPPORTED;
        if (uv[i] > 2) uv[i] = add(uv[i], -2);
        if (uv[i] < -2) uv[i] = add(uv[i], 2);
    }
    volatile float fade = p[0x24c] ? (float)((int)p[0x24c] - (int)p[0x24d]) / (float)p[0x24c] : 1;
    const float alpha = multiply(number(word(p + 0x194)), fade);
    if (!isfinite(alpha)) return GH_EFFECT_UNSUPPORTED;
    gh_effect_status status = model_pose(b, s, p, frontier);
    if (status) return status;
    store(child + 0x24c, alpha);
    for (unsigned i = 0; i < 2; ++i)
        if (word(p + 0x2cc + i * 4) & 0x7fffffffu)
            store(p + 0x2d4 + i * 4, next_phase[i]);
    for (unsigned i = 0; i < count; ++i) memcpy(packets[i]->node + 0x38c, uv, 8);
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_move_after_base_002f2250(gh_esp14_instance *s,
    const gh_esp14_bindings *b, const gh_effect_esp_view *v, int active,
    uint32_t *frontier) {
    fenv_t env;
    if (feholdexcept(&env)) return GH_EFFECT_UNSUPPORTED;
    if (fesetround(FE_TONEAREST)) {
        (void)fesetenv(&env);
        return GH_EFFECT_UNSUPPORTED;
    }
    gh_effect_status status = move_after_base(s, b, v, active, frontier);
    return fesetenv(&env) ? GH_EFFECT_UNSUPPORTED : status;
}

/* EV5A EST9 group1 has seven true OM500 part0 rows; group2 has seven
 * root(-2) rows. Full original payloads keep this separate from arbitrary
 * nested part selectors while sharing the native OM500 lifetime proof. */
static int ev5a_nested_om500_record(gh_effect_view record)
{
  if (!record.bytes || record.size != 0x2f0)
    return 0;
  static const uint64_t hashes[] = {
      UINT64_C(0xaada3c151e239f42), UINT64_C(0x2279a9ccf807905e), UINT64_C(0xae23e43f26202577),
      UINT64_C(0xb3581c696dfc091f), UINT64_C(0xe8690b7d9fe06101), UINT64_C(0x0ffc5378be1e6514),
      UINT64_C(0x74a8ace7d989758a), UINT64_C(0x17905a79c3abae5c), UINT64_C(0x884b4c948786a1ad),
      UINT64_C(0x8d3c92c213fdf6f0), UINT64_C(0xa7e589d1705d17b7), UINT64_C(0xea3ac456032be88f),
      UINT64_C(0x7dae839b175ab587), UINT64_C(0xf8c789f1d5182fb2)};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ record.bytes[i]) * UINT64_C(1099511628211);
  for (unsigned i = 0; i < sizeof(hashes) / sizeof(*hashes); i++)
    if (hash == hashes[i])
      return 1;
  return 0;
}
int gh_esp14_nested_sprite_is_bound(gh_effect_view record, const gh_title_player_view *actor,
    const gh_title_player_view *selector) {
  int r400_group2 = 0;
  if (record.bytes && record.size == 0x2f0 && record.bytes[0x136] == 2 && record.bytes[0xbe] == 0xfe) {
    uint32_t hash = 2166136261u;
    for (unsigned i = 0; i < 0x2f0; i++)
      hash = (hash ^ record.bytes[i]) * 16777619u;
    r400_group2 = hash == 0xffad619eu || hash == 0x3f9bd00du;
  }
    if (!record.bytes || record.size < 0x2f0 ||
        (!r400_group2&&!ev5a_nested_om500_record(record) &&
         (record.bytes[0x136] != 1 || record.bytes[0xbe] != 0xfe)) ||
        !actor || !selector || actor != selector || !actor->bytes || actor->size < 0x4e0)
        return 0;
    const uint8_t *r=record.bytes;
    /* CORE39's group1 class1A rows inherit the same OM500 root transform
     * before their own original ground projection. */
    const int ground_splash=r[0x133]==0x1a&&r[0x12e]==132&&
        word(r)==0x1efe0010u&&word(r+4)==0x00802000u;
    /* EV5B EST5 rows3/4 are original nested copies15. They inherit
     * the real ESP14 OM500 target through signed part -2, including the
     * retained44B840->41ECA0 lifetime, just like nested sprite0. */
    int event_copies15 = 0;
    if (record.size == 0x2f0 && r[0x133] == 0x15) {
      uint64_t hash = UINT64_C(14695981039346656037);
      for (unsigned i = 0; i < 0x2f0; i++)
        hash = (hash ^ r[i]) * UINT64_C(1099511628211);
      event_copies15 = hash == UINT64_C(0x8e58ff447ac20305) || hash == UINT64_C(0x389b083a51cec900);
    }
    if (r[0x133] && !ground_splash && !event_copies15)
      return 0;
    const uint32_t vtable = word(actor->bytes + 0x214);
    const int retained = vtable == 0x41eca0 && (word(actor->bytes + 0x250) & 0x80000000u);
    return actor->original_vtable214 == 0x44b840 && (vtable == 0x44b840 || retained) &&
        half(actor->bytes + 0x2fe) == 0x500;
}

gh_effect_status gh_esp14_nested_emitter_pose_00302bb4(gh_game_effects *effects,
    unsigned slot, const gh_effect_emitter_view *v, const float atan_coeff[8],
    gh_static_transform_policy policy, uint32_t *frontier) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x302bb4;
    if (!effects || !v || !gh_esp14_nested_sprite_is_bound(v->record, v->actor, v->selector) ||
        v->payload_size != 0x260 || !v->payload || !atan_coeff)
        return GH_EFFECT_ARGUMENT;
    gh_effect_emitter_view canonical;
    if (gh_effect_create_emitter_at(effects, slot, &canonical) ||
        canonical.serial != v->serial || canonical.payload != v->payload ||
        canonical.actor != v->actor || canonical.record.bytes != v->record.bytes)
        return GH_EFFECT_ARGUMENT;
    /* Original302B58 takes root orientation and selected-source B0
     * translation when bit22 is set. 302BB4 copies the selected source's
     * full matrix otherwise. For -2 both sources are the true OM500 root;
     * EV5A group1 selects its actual part0, not a root substitute. */
    const int part = (int8_t)v->record.bytes[0xbe];
    const uint8_t *selected = v->actor->bytes;
    if (part >= 0) {
      const gh_actor_part *actual = NULL;
      if (!v->model || !v->part || v->model != canonical.model || v->part != canonical.part ||
          !v->model->ready || !v->model->parts_ready || v->model->root.bytes != v->actor->bytes ||
          gh_actor_model_part_at(v->model, (unsigned)part, &actual) || actual != v->part || !actual->bytes)
        return GH_EFFECT_ARGUMENT;
      selected = actual->bytes;
    } else if (part != -2 || v->model || v->part)
      return GH_EFFECT_ARGUMENT;
    float matrix[16], angles[3], offset[16], translation[3], rotation[3];
    if (word(v->record.bytes + 4) & 0x400000u) {
      memcpy(matrix, v->actor->bytes + 0x80, sizeof(matrix));
      memcpy(matrix + 12, selected + 0xb0, 12);
      matrix[15] = 1;
    } else
      memcpy(matrix, selected + 0x80, sizeof(matrix));
    memcpy(rotation, v->payload + 0x1b0, 12);
    memcpy(translation, v->payload + 0x1c0, 12);
    static const float unit[3] = {1, 1, 1};
    if (gh_actor_matrix_compose_00147a48(translation, rotation, unit, 0, offset, policy, frontier) ||
        gh_actor_matrix_product_00147548(matrix, offset, matrix, policy, frontier))
      return GH_EFFECT_UNSUPPORTED;
    *frontier = 0x147c88;
    if (gh_actor_matrix_extract_euler_00147c88(matrix, atan_coeff, angles, policy, frontier))
        return GH_EFFECT_UNSUPPORTED;
    gh_effect_status status = gh_effect_node_set_euler_native(effects, 1, slot, v->serial, angles, frontier);
    if (status) return status;
    status = gh_effect_node_set_position_native(effects, 1, slot, v->serial, matrix + 12, frontier);
    if (status) return status;
    put(v->payload + 0x114, word(v->payload + 0x114) | 0x00800000u);
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_effect_actor_sprite_alpha_002fec38(const gh_game_effects *owner,const gh_effect_esp_view *v,
    float alpha, float fade, float *out, uint32_t *frontier) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2ff1f0;
    if (!v || !v->payload || v->payload_size != 0x400 || !out ||
        !isfinite(alpha) || !isfinite(fade)) return GH_EFFECT_ARGUMENT;
    if (!gh_esp14_nested_sprite_is_bound(v->record, v->actor, v->selector) &&
        !gh_effect_event_part_is_bound(v->record, v->actor, v->selector) &&
        !gh_effect_event_without_part_is_bound(v->record, v->actor, v->selector) &&
        !gh_effect_r101_door_break_part_is_bound(v->record,v->actor,v->selector) &&
        !gh_effect_r200_catapult_part_is_bound(v->record,v->actor,v->selector) &&
        !gh_effect_attack_esp_is_bound(owner,v) &&
        !gh_effect_knockdown_esp_is_bound(owner,v) &&
        !gh_effect_player_attachment_esp_is_bound(owner,v)&&!gh_effect_devil_esp_is_bound(owner,v)&&
        !gh_effect_enemy_light_esp_is_bound(owner,v)&&!gh_effect_em6a_entry_esp_is_bound(owner,v)&&(!gh_effect_emad_esp_is_bound(owner,v)&&!(gh_effect_em03_esp_is_bound(owner,v)||gh_effect_r500_drinking_esp_is_bound(owner,v)||gh_effect_registered_object_esp_is_bound(owner,v)))) return GH_EFFECT_UNSUPPORTED;
    const uint8_t *p=v->actor?v->actor->bytes:NULL;
    if(!p&&!v->retired_actor.valid)return GH_EFFECT_ARGUMENT;
    const uint32_t actor_flags=p?word(p+0x250):v->retired_actor.flags;
    float result;
    if (v->payload[0x11c] & 0x80u) {
        result = multiply(alpha, fade);
    } else if (actor_flags & 2u) {
        result = 0;
    } else {
        const float tint=p?number(word(p+0x24c)):v->retired_actor.tint_alpha;
        result = multiply(alpha,tint);
        static const unsigned offsets[] = {0x2b6, 0x2b7, 0x2bc};
        for (unsigned i = 0; i < 3; ++i) {
            const unsigned opacity=p?p[offsets[i]]:v->retired_actor.opacity[i];
            volatile float factor = (float)opacity / 255.0f;
            result = multiply(result, factor);
        }
    }
    if (!isfinite(result)) return GH_EFFECT_UNSUPPORTED;
    *out = result;
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_nested_sprite_alpha_002fec38(const gh_effect_esp_view *v,
    float alpha, float fade, float *out, uint32_t *frontier)
{
    return gh_effect_actor_sprite_alpha_002fec38(NULL,v,alpha,fade,out,frontier);
}

gh_effect_status gh_esp14_destroy_hidden_002f27e8(gh_esp14_instance *s,
    gh_esp14_sound_detach detach, void *context, uint32_t *frontier) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2f27e8;
    if (!s || !s->effects || !s->serial || !s->complete || s->stage != 7 ||
        !s->child.handle || !s->child.object.ready)
        return GH_EFFECT_ARGUMENT;
    if (s->esp_destroyed) {
        *frontier = 0;
        return GH_EFFECT_OK;
    }
    if (!s->child.model.ready) return GH_EFFECT_ARGUMENT;
    gh_effect_status status = gh_effect_create_esp_check_hidden_14(s->effects, s->slot, s->serial);
    if (status) return status;
    uint8_t *child = s->child.object.view.bytes;
    put(child + 0x250, word(child + 0x250) | 2u);
    if (!s->child_delete_requested) {
        if (!(word(child + 0x250) & 0x80000000u)) {
            *frontier = 0x2cbe18;
            if (!detach) return GH_EFFECT_UNSUPPORTED;
            uint32_t detail = 0;
            status = detach(context, &s->child.model, &detail);
            if (status) {
                if (detail) *frontier = detail;
                return status;
            }
            /* Actual VT44B840 +48 adjust0/+4C 14E928 is JR RA/NOP. */
            put(child + 0x250, word(child + 0x250) | 0x80000002u);
        }
        s->child_delete_requested = 1;
    }
    status = gh_effect_create_esp_finish_hidden_14(s, frontier);
    if (status) return status;
    s->esp_destroyed = 1;
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_child_destroy_002b8908(gh_esp14_instance *s,
    const gh_game_objects *room, const gh_game_objects *global, uint32_t *frontier) {
    if (!frontier) return GH_EFFECT_ARGUMENT;
    *frontier = 0x2b8908;
    if (!s || !room || !global || room == global || !s->child.object.ready ||
        !s->child.handle || !s->child_delete_requested || !s->esp_destroyed)
        return GH_EFFECT_ARGUMENT;
    gh_esp14_model *child = &s->child;
    if (child->model_destroyed) {
        *frontier = 0;
        return GH_EFFECT_OK;
    }
    uint8_t *p = child->object.view.bytes;
    if ((word(p + 0x250) & 0x80000002u) != 0x80000002u) return GH_EFFECT_ARGUMENT;

    /* 14E5D0 probes room, then global. 3139E0/3078E0 never loads a kind500
     * resource, so its actual present-holder branch is still strict. */
    gh_object_view resource;
    *frontier = 0x1fe9b8;
    gh_object_status lookup = gh_game_objects_find(room, 0x500, &resource);
    if (lookup == GH_OBJECT_MISSING) lookup = gh_game_objects_find(global, 0x500, &resource);
    if (lookup == GH_OBJECT_OK) {
        *frontier = 0x1fed78;
        return GH_EFFECT_UNSUPPORTED;
    }
    if (lookup != GH_OBJECT_MISSING) return GH_EFFECT_UNSUPPORTED;
    *frontier = 0x1496c0;
    if (gh_actor_model_release(&child->model)) return GH_EFFECT_UNSUPPORTED;
    /* 1496C0 reaches 150048; preserve its final base vtable while
     * the native retirement owner still pins the original actor bytes. */
    put(p + 0x214, 0x41eca0);
    child->model_destroyed = 1;
    *frontier = 0;
    return GH_EFFECT_OK;
}

gh_effect_status gh_esp14_collect_retired(gh_esp14_instance *s, int *collected,
    uint32_t *frontier) {
    if (!frontier || !collected) return GH_EFFECT_ARGUMENT;
    *frontier = 0x30f5a0;
    *collected = 0;
    if (!s || !s->effects || !s->child.pools) return GH_EFFECT_ARGUMENT;
    if (!s->esp_destroyed || !s->child.model_destroyed) {
        *frontier = 0;
        return GH_EFFECT_OK;
    }
    void *object = NULL;
    gh_room_pool_status status = gh_room_object_lookup(s->child.pools, s->child.handle,
        GH_ESP_MODEL_KIND, &s->child, &object);
    if (status == GH_POOL_OK) {
        *frontier = 0;
        return GH_EFFECT_OK;
    }
    if (status != GH_POOL_BOUNDS) return GH_EFFECT_ARGUMENT;

    int borrowed = 0;
    gh_effect_status result = gh_effect_create_actor_has_live_refs(s->effects,
        &s->child.object.view, &borrowed);
    if (result) return result;
    if (!borrowed) {
        if (gh_game_title_player_release(&s->child.object)) return GH_EFFECT_UNSUPPORTED;
        *s = (gh_esp14_instance){0};
        *collected = 1;
    }
    *frontier = 0;
    return GH_EFFECT_OK;
}
