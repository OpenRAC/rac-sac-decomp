/* Allocation adds this accumulated size to the final request. */
u32 rad_pending_bytes[1] = {0}; /* D_001B67C0 */

/* Counts queued allocation results until the combined allocation. */
u32 rad_pending_count[1] = {0}; /* D_001B67C4 */

/* Each queued pointer receives its slice of the combined allocation. */
RadResultList rad_result_slots[1] = {
#include "data_inc/D_001B67C8.inc"
};

/* Each queued size advances the pointer to the next slice. */
RadSizeList rad_request_sizes[1] = {
#include "data_inc/D_001B67CC.inc"
};

/* Reaching this count doubles the size of the request arrays. */
u32 rad_request_capacity[1] = {
#include "data_inc/D_001B67D0.inc"
};

/* The memory setter supplies this optional allocation function. */
DataAddress rad_allocator[1] = {0}; /* D_001B67D4 */

/* The allocator copies this word into the header before the returned pointer. */
u32 rad_allocation_header[2] = {0}; /* D_001B67D8 */

/* Startup increments this count and file operations require a nonzero count. */
s32 rad_iop_start_count[1] = {0}; /* D_001B7900 */

/* Suppresses asynchronous completion and sound callbacks. */
s32 rad_iop_callbacks_disabled[1] = {0}; /* D_001B7904 */

/* The leading counter selects the interrupt variant of command dispatch. */
s32 rad_iop_handler_depth[1] = {0}; /* D_001B7908 */

/* Shortest period of the registered timers, sent to the sound processor. */
u32 rad_timer_shortest_period[1] = {
#include "data_inc/D_001B790C.inc"
};

/* Cache lookup and file close compare the file identifier for each page slot. */
s32 rad_cache_files[16] = {
#include "data_inc/D_001B7910.inc"
};

/* New cache entries receive this increasing sequence number. */
u32 rad_cache_sequence[2] = {0}; /* D_001B7950 */

/* Each channel skips repeated buffer clearing while silent. */
s32 rad_channel_silent[2] = {0}; /* D_001B7958 */

/* The channel selects the sound callback output and transfer source. */
ByteAddress rad_channel_buffers[2] = {0}; /* D_001B7960 */

/* Counts nested completion calls for reads satisfied from the cache. */
s32 rad_cached_read_callback_depth[2] = {0}; /* D_001B7968 */
