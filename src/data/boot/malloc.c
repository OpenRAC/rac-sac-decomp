/* Thread identifier compared on recursive allocator lock entry. */
s32 malloc_lock_owner[1] = {
#include "data_inc/D_001CFC48.inc"
};

/* Nested allocator locks held by the owning thread. */
s32 malloc_lock_depth[1] = {0}; /* D_001CFC4C */

/* Allocator bin links used when allocating and freeing chunks. */
DataAddress __malloc_av_[258] = {
#include "data_inc/__malloc_av_.inc"
};

/* Allocator statistics with the arena size in the first word. */
AllocatorInfo __malloc_current_mallinfo[1] = {0}; /* __malloc_current_mallinfo */

/* Peak amount of memory obtained by extending the break. */
u64 __malloc_max_sbrked_mem[1] = {0}; /* __malloc_max_sbrked_mem */

/* Peak total memory recorded on heap growth. */
u64 __malloc_max_total_mem[1] = {0}; /* __malloc_max_total_mem */

/* First break address recorded by the allocator. */
DataAddress __malloc_sbrk_base[2] = {
#include "data_inc/__malloc_sbrk_base.inc"
};

/* Extra space requested when growing or trimming the heap. */
u64 __malloc_top_pad[1] = {0}; /* __malloc_top_pad */

/* Free space threshold for trimming the heap. */
u64 __malloc_trim_threshold[1] = {
#include "data_inc/__malloc_trim_threshold.inc"
};
