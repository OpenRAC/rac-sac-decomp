/* destroy_mspace__17ApePs2MemHeapCodePv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows destroy_mspace of Doug Lea's malloc (dlmalloc 2.8), public domain,
 * in the form it takes without mmap, magic checks and locks: the segment list
 * is walked but nothing is unmapped, so the number of freed bytes is always 0.
 * The test of the first segment's address, a member of the space, and the walk
 * itself, which has no effect, are redundant operations of the original code.
 */

typedef unsigned int size_t;

typedef struct malloc_segment {
    char *base;                     /* 0x00 */
    size_t size;                    /* 0x04 */
    struct malloc_segment *next;    /* 0x08 */
    unsigned int sflags;            /* 0x0C */
} msegment, *msegmentptr;

typedef struct malloc_state {
    char pad_000[0x1B8];
    msegment seg;                   /* 0x1B8 */
} *mstate;

/* Without mmap no segment can be unmapped. */
#define CALL_MUNMAP(base, size) (-1)

/* Segment flags. */
#define USE_MMAP_BIT 1U
#define EXTERN_BIT 8U

size_t destroy_mspace__17ApePs2MemHeapCodePv(void *msp)
{
    size_t freed = 0;
    mstate ms = (mstate)msp;
    msegmentptr sp = &ms->seg;

    while (sp != 0) {
        char *base = sp->base;
        size_t size = sp->size;
        unsigned int flag = sp->sflags;

        sp = sp->next;
        if ((flag & USE_MMAP_BIT) && !(flag & EXTERN_BIT) && CALL_MUNMAP(base, size) == 0) {
            freed += size;
        }
    }
    return freed;
}
