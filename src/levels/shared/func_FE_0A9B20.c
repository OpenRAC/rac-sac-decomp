/* func_FE_0A9B20 -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The internal_mallinfo of dlmalloc: walks every chunk of every segment of the
 * space and returns the totals of used and free memory.
 */

typedef unsigned int u32;

typedef struct MallocChunk {
    u32 prev_foot;                  /* 0x00 */
    u32 head;                       /* 0x04 size and in-use bits */
    struct MallocChunk *fd;         /* 0x08 */
    struct MallocChunk *bk;         /* 0x0C */
} MallocChunk;

typedef struct MallocSegment {
    char *base;                     /* 0x00 */
    u32 size;                       /* 0x04 */
    struct MallocSegment *next;     /* 0x08 */
    u32 sflags;                     /* 0x0C */
} MallocSegment;

struct MallocTreeChunk;

typedef struct MallocState {
    u32 smallmap;                   /* 0x000 */
    u32 treemap;                    /* 0x004 */
    u32 dvsize;                     /* 0x008 */
    u32 topsize;                    /* 0x00C */
    char *least_addr;               /* 0x010 */
    MallocChunk *dv;                /* 0x014 */
    MallocChunk *top;               /* 0x018 */
    u32 trim_check;                 /* 0x01C */
    u32 magic;                      /* 0x020 */
    MallocChunk *smallbins[66];     /* 0x024 */
    struct MallocTreeChunk *treebins[32];      /* 0x12C */
    u32 footprint;                  /* 0x1AC */
    u32 max_footprint;              /* 0x1B0 */
    u32 mflags;                     /* 0x1B4 */
    MallocSegment seg;              /* 0x1B8 */
} MallocState;

typedef struct MallInfo {
    u32 arena;                      /* 0x00 */
    u32 ordblks;                    /* 0x04 */
    u32 smblks;                     /* 0x08 */
    u32 hblks;                      /* 0x0C */
    u32 hblkhd;                     /* 0x10 */
    u32 usmblks;                    /* 0x14 */
    u32 fsmblks;                    /* 0x18 */
    u32 uordblks;                   /* 0x1C */
    u32 fordblks;                   /* 0x20 */
    u32 keepcost;                   /* 0x24 */
} MallInfo;

#define PINUSE_BIT 1U
#define CINUSE_BIT 2U
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)

#define FENCEPOST_HEAD (INUSE_BITS | 4U)
#define TOP_FOOT_SIZE 0x38U
#define CHUNK_ALIGN_MASK 15U

#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define chunksize(p) ((p)->head & ~INUSE_BITS)
#define cinuse(p) ((p)->head & CINUSE_BIT)
#define next_chunk(p) ((MallocChunk *)((char *)(p) + chunksize(p)))
#define align_offset(a) \
    ((((u32)(a) & CHUNK_ALIGN_MASK) == 0) ? 0 : \
     ((16U - ((u32)(a) & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK))
#define align_as_chunk(a) ((MallocChunk *)((a) + align_offset(chunk2mem(a))))
#define segment_holds(s, a) \
    ((char *)(a) >= (s)->base && (char *)(a) < (s)->base + (s)->size)

extern void *memset(void *dst, int value, u32 size);

MallInfo func_FE_0A9B20(MallocState *m)
{
    MallInfo nm = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

    if (m->top != 0) {
        u32 nfree = 1;              /* top is always free */
        u32 mfree = m->topsize + TOP_FOOT_SIZE;
        u32 sum = mfree;
        MallocSegment *s = &m->seg;

        while (s != 0) {
            MallocChunk *q = align_as_chunk(s->base);

            while (segment_holds(s, q) && q != m->top && q->head != FENCEPOST_HEAD) {
                u32 sz = chunksize(q);

                sum += sz;
                if (!cinuse(q)) {
                    mfree += sz;
                    ++nfree;
                }
                q = next_chunk(q);
            }
            s = s->next;
        }

        nm.arena = sum;
        nm.ordblks = nfree;
        nm.hblkhd = m->footprint - sum;
        nm.usmblks = m->max_footprint;
        nm.uordblks = m->footprint - mfree;
        nm.fordblks = mfree;
        nm.keepcost = m->topsize;
    }
    return nm;
}
