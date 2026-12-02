#ifndef GODHAND_PLATFORM_MEMORY_CARD_H
#define GODHAND_PLATFORM_MEMORY_CARD_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct gh_memory_card gh_memory_card;
typedef enum gh_mc_error {GH_MC_OK,GH_MC_ARGUMENT,GH_MC_BUSY,GH_MC_IO,GH_MC_MEMORY,GH_MC_UNSUPPORTED,GH_MC_ENDED} gh_mc_error;
typedef struct gh_mc_result {
    int32_t result; /* original command result: GetInfo0, SearchFile1/0 */
    int32_t card_type,free_clusters,formatted;
    uint64_t file_bytes; /* size of a positively matched icon.sys */
} gh_mc_result;
/* Native replacement for the card commands used during mcport boot checks.
 * The explicit UTF-8 profile directory stands for slot0 storage.
 * Opening never creates it; a missing directory is genuinely no card.
 * Existing directory maps to compatible/formatted storage, free space is
 * measured on its real host volume in 1024-byte clusters. No EE RPC/thread
 * initialization, writes or formatting. The caller interprets save bytes. */
gh_mc_error gh_memory_card_open(const char *profile_directory,gh_memory_card **);
void gh_memory_card_close(gh_memory_card *);
/* Native endpoint shutdown corresponding to McPort.End service lifetime.
 * Pending real filesystemcommand returnsBUSY withoutcanceling/mutating it.
 * Idle End isidempotent; furtherrequests/poll returnENDED. Caller stillowns
 * objectandmustcloseit. No guestRPC/thread/semaphore success isfabricated. */
gh_mc_error gh_memory_card_begin(gh_memory_card *);
gh_mc_error gh_memory_card_end(gh_memory_card *);
/* Abandon unexecuted native I/O and close the current file during teardown. */
gh_mc_error gh_memory_card_abort(gh_memory_card *);
gh_mc_error gh_memory_card_request_info(gh_memory_card *);
/* USA original folder base, slot0..19, icon.sys. No caller path interpolation. */
gh_mc_error gh_memory_card_request_icon(gh_memory_card *,uint32_t save_slot);
gh_mc_error gh_memory_card_request_slot_directory(gh_memory_card *,uint32_t save_slot);
enum {GH_MC_SAVE_HEADER_BYTES=0x400, GH_MC_SAVE_RECORD_BYTES=0xb400, GH_MC_SAVE_NOT_FOUND=-4};
/* One original slot file, whose basename matches its directory. The read
 * buffer remains borrowed until the queued command completes. */
gh_mc_error gh_memory_card_request_save_open(gh_memory_card *,uint32_t save_slot);
gh_mc_error gh_memory_card_request_save_header(gh_memory_card *,uint8_t out[GH_MC_SAVE_HEADER_BYTES]);
gh_mc_error gh_memory_card_request_save_record(gh_memory_card *,uint8_t out[GH_MC_SAVE_RECORD_BYTES]);
/* Original 0x202 write/create path. Writes from offset zero and preserves
 * bytes beyond the fixed record. The queued write borrows the input.
 * A successful explicit close publishes the staged file. Teardown discards it. */
gh_mc_error gh_memory_card_request_save_write_open(gh_memory_card *,uint32_t save_slot);
gh_mc_error gh_memory_card_request_save_write(gh_memory_card *,const uint8_t record[GH_MC_SAVE_RECORD_BYTES]);
gh_mc_error gh_memory_card_request_save_close(gh_memory_card *);
typedef enum {GH_MC_SAVE_ICON_MODEL=1,GH_MC_SAVE_ICON_SYSTEM=2} gh_mc_save_icon_kind;
gh_mc_error gh_memory_card_request_slot_create(gh_memory_card *,uint32_t slot);
/* Original occupied-save overwrite invalidates only the selected icon.sys. */
gh_mc_error gh_memory_card_request_save_icon_delete(gh_memory_card *,uint32_t slot);
gh_mc_error gh_memory_card_request_save_icon_write_open(gh_memory_card *,uint32_t slot,gh_mc_save_icon_kind);
gh_mc_error gh_memory_card_request_save_icon_write(gh_memory_card *,gh_mc_save_icon_kind,const uint8_t *,uint32_t bytes);
/* pending command executes real filesystem query here; completed=1 reports
 * completed result. With no queued command completed=0. Overlap is BUSY. */
gh_mc_error gh_memory_card_poll(gh_memory_card *,int *completed,gh_mc_result *);
/* Read-only native filesystem ownership; no poll/End/abort. Open files and
 * staged writes can outlive a completed command; borrowed buffers cannot be
 * inferred from module flags. Endpoint itself may remain allocated. */
typedef struct {unsigned pending,ended,open_file,staged_write;const void *read_buffer,*write_buffer;} gh_mc_ownership;
gh_mc_error gh_memory_card_ownership(const gh_memory_card *,gh_mc_ownership *);
#ifdef __cplusplus
}
#endif
#endif
