#ifndef GH_DISC_PARTITION_H
#define GH_DISC_PARTITION_H
#include "disc.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Native owner for the proven filename/32-bit partition directory path
 * 322AF8 -> 322C18 -> 322C68(...,1), polled by 323000. It is NOT a CRI ABI
 * object, hardware completion emulation, or the global FST/ISO owner. */
typedef struct gh_disc_partition gh_disc_partition;
typedef struct {const gh_disc_partition *owner;uint64_t generation;} gh_disc_partition_token;
typedef enum {GH_PARTITION_IDLE=1,GH_PARTITION_LOADING=2,
              GH_PARTITION_READY=3,GH_PARTITION_FAILED=4} gh_disc_partition_state;
typedef struct {
    gh_disc_partition_state state;unsigned partition_id;uint64_t generation;
    uint64_t archive_bytes,bytes_read;uint32_t members,polls;int reader_open;
    gh_disc_error error;
} gh_disc_partition_view;
gh_disc_error gh_disc_partition_create(gh_disc_partition **);
void gh_disc_partition_destroy(gh_disc_partition **);
/* The same object has one in-flight load, as original middleware. Request
 * opens a real bounded reader; readiness requires subsequent actual reads.
 * Accepted replacement retires the previous directory even if opening fails.
 * Busy/invalid arguments leave the current owner unchanged. The gh_disc can
 * close once request succeeds: the independent reader owns its actual file. */
gh_disc_error gh_disc_partition_request(gh_disc_partition *,gh_disc *,unsigned id,
                                       const char *path,gh_disc_partition_token *);
/* At most one 2048-byte native read per poll. No external pump/SyncV is
 * invented. Caller supplies its existing scheduler wait while state==2. */
gh_disc_error gh_disc_partition_poll(gh_disc_partition *,unsigned id,
                                    gh_disc_partition_state *);
int gh_disc_partition_snapshot(const gh_disc_partition *,gh_disc_partition_view *);
gh_disc_error gh_disc_partition_member(const gh_disc_partition *,gh_disc_partition_token,
                                       uint32_t member,uint64_t *offset,uint64_t *size);
/* Drops the owned native directory/reader, never the shared disc or other
 * audio archives. Idempotent; successful release invalidates prior tokens. */
void gh_disc_partition_release(gh_disc_partition *);
#ifdef __cplusplus
}
#endif
#endif
