#include "../src/platform/model_readback_audit.h"
#include <cstdio>
#include <cstdlib>

static void check(bool condition, const char *message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(EXIT_FAILURE);
    }
}

static void check_staging_planes() {
    ModelReadbackStaging cache;
    check(!cache.reusable(false, 0), "new color staging is invalid");
    cache.completed(false, 0);
    check(cache.reusable(false, 0), "completed color generation is reusable");
    check(!cache.reusable(false, 1), "color write invalidates staging");
    check(!cache.reusable(true, 0), "color completion does not complete depth");
    cache.completed(true, 9);
    check(cache.reusable(true, 9), "completed depth generation is reusable");
    check(!cache.reusable(true, 10), "depth write invalidates staging");
    check(cache.reusable(false, 0), "depth completion preserves color staging");

    ModelReadbackAudit writes;
    writes.write(true, false);
    check(!writes.enabled && writes.color == 1 && writes.depth == 0,
          "production color generations advance with audit disabled");
    writes.write(false, true);
    check(writes.color == 1 && writes.depth == 1, "independent production depth generation");
}

static void check_audit_window() {
    ModelReadbackAudit audit;
    audit.tick = 537;
    check(!audit.active(), "audit is disabled by default");
    audit.enabled = true;
    check(audit.active(), "first bounded window start");
    audit.tick = 568;
    check(!audit.active(), "first bounded window end");
    audit.tick = 1917;
    check(audit.active(), "second bounded window start");
    audit.tick = 1948;
    check(!audit.active(), "second bounded window end");
}

static void check_repeat_observations() {
    ModelReadbackAudit audit;
    unsigned char original[] = {1, 2, 3, 4};
    unsigned char changed[] = {1, 2, 3, 5};
    audit.frame = 1;
    check(!audit.repeat(original, 4, false), "first color observation");
    check(audit.repeat(original, 4, false), "same frame and bytes repeat");
    check(!audit.repeat(changed, 4, false), "changed caller bytes do not repeat");
    check(!audit.repeat(original, 4, false), "restored bytes differ from preceding observation");
    audit.write(true, false);
    check(!audit.repeat(original, 4, false), "color write invalidates repeat proof");
    check(audit.repeat(original, 4, false), "unchanged new generation repeats");
    check(!audit.repeat(original, 4, true), "depth observation is independent");
    audit.frame = 2;
    check(!audit.repeat(original, 4, false), "new frame invalidates color repeat proof");
    check(!audit.repeat(original, 4, true), "new frame invalidates depth repeat proof");
    check(audit.repeat(original, 4, true), "unchanged depth repeats within its frame");
    audit.write(false, true);
    check(!audit.repeat(original, 4, true), "depth write invalidates depth repeat proof");
    check(audit.repeat(original, 4, false), "depth write does not invalidate color repeat proof");
    check(ModelReadbackAudit::hash("", 0) == UINT64_C(14695981039346656037), "empty FNV fingerprint");
}

int main() {
    check_staging_planes();
    check_audit_window();
    check_repeat_observations();
    std::puts("PASS independent staging planes, audit gating, frame/write and exact-byte repeat checks");
}
