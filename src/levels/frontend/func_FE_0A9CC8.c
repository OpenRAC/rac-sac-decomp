/* func_FE_0A9CC8 -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the usage of a memory space on the error stream: the most memory it
 * ever held, what it holds now and what is in use. It walks every chunk of
 * every segment and takes the free ones off the total. The retail code also
 * tests the address of the first segment, a member of the space, against zero,
 * as the library does. This is the internal_malloc_stats of Doug Lea's public
 * domain malloc 2.8. The unit also holds two of its helpers for large blocks
 * taken straight from the system, which this platform cannot do: the
 * allocation always fails, and the resize keeps the block when it already has
 * a fitting size.
 */

typedef unsigned int size_t;

typedef struct malloc_chunk {
    size_t prev_foot;               /* 0x00 */
    size_t head;                    /* 0x04 size and in-use bits */
    struct malloc_chunk *fd;        /* 0x08 */
    struct malloc_chunk *bk;        /* 0x0C */
} *mchunkptr;

typedef struct malloc_segment {
    char *base;                     /* 0x00 */
    size_t size;                    /* 0x04 */
    struct malloc_segment *next;    /* 0x08 */
    unsigned int sflags;            /* 0x0C */
} msegment, *msegmentptr;

struct malloc_tree_chunk;

typedef struct malloc_state {
    unsigned int smallmap;                     /* 0x000 */
    unsigned int treemap;                      /* 0x004 */
    size_t dvsize;                             /* 0x008 */
    size_t topsize;                            /* 0x00C */
    char *least_addr;                          /* 0x010 */
    mchunkptr dv;                              /* 0x014 */
    mchunkptr top;                             /* 0x018 */
    size_t trim_check;                         /* 0x01C */
    size_t magic;                              /* 0x020 */
    mchunkptr smallbins[66];                   /* 0x024 */
    struct malloc_tree_chunk *treebins[32];    /* 0x12C */
    size_t footprint;                          /* 0x1AC */
    size_t max_footprint;                      /* 0x1B0 */
    unsigned int mflags;                       /* 0x1B4 */
    msegment seg;                              /* 0x1B8 */
} *mstate;

/* The start of the library's reentrancy state: its three standard streams. */
typedef struct Reent {
    int errnoValue;                 /* 0x00 */
    void *in;                       /* 0x04 */
    void *out;                      /* 0x08 */
    void *err;                      /* 0x0C */
} Reent;

/* The unit in which the library asks the system for memory; twice this many spare bytes are
 * tolerated in a block from the system. */
extern size_t D_FE_00248490;

extern Reent *_impure_ptr;
extern const char D_FE_001322A8[];
extern const char D_FE_001322C8[];
extern const char D_FE_001322E8[];

#define is_small(s) (((s) >> 3) < 32U)
#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define chunksize(p) ((p)->head & ~(1U | 2U))
#define cinuse(p) ((p)->head & 2U)
#define next_chunk(p) ((mchunkptr)((char *)(p) + chunksize(p)))
#define FENCEPOST_HEAD ((1U | 2U) | 4U)
#define MMAP_FOOT_PAD 16U
#define chunk_plus_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define granularity_align(s) (((s) + D_FE_00248490) & ~(D_FE_00248490 - 1U))
/* The second mask has no effect; the retail code performs it too. */
#define align_offset(a) \
    ((((size_t)(a) & 15U) == 0) ? 0 : \
     ((16U - ((size_t)(a) & 15U)) & 15U))
#define align_as_chunk(a) ((mchunkptr)((a) + align_offset(chunk2mem(a))))
#define segment_holds(s, a) \
    ((char *)(a) >= (s)->base && (char *)(a) < (s)->base + (s)->size)

extern int fprintf(void *stream, const char *format, ...);

void func_FE_0A9CC8(mstate m)
{
    size_t maxfp = 0;
    size_t fp = 0;
    size_t used = 0;

    if (m->top != 0) {
        msegmentptr s = &m->seg;

        maxfp = m->max_footprint;
        fp = m->footprint;
        used = fp - (m->topsize + 0x38U);

        while (s != 0) {
            mchunkptr q = align_as_chunk(s->base);

            while (segment_holds(s, q) && q != m->top && q->head != FENCEPOST_HEAD) {
                if (!cinuse(q)) {
                    used -= chunksize(q);
                }
                q = next_chunk(q);
            }
            s = s->next;
        }
    }

    fprintf(_impure_ptr->err, D_FE_001322A8, (unsigned long)maxfp);
    fprintf(_impure_ptr->err, D_FE_001322C8, (unsigned long)fp);
    fprintf(_impure_ptr->err, D_FE_001322E8, (unsigned long)used);
}

/* The library is built here without mapped memory of the system: this call always fails. */
#define MFAIL ((void *)~(size_t)0)
#define CALL_MREMAP(address, old_size, new_size, may_move) MFAIL

/* Takes a large block straight from the system (mmap_alloc), which always fails here. */
static mchunkptr func_FE_0A9E50(mstate m, size_t nb)
{
    return 0;
}

/* Resizes a block taken straight from the system (mmap_resize). Keeps it when it is big
 * enough without too much spare room. The rest is the library's own text for a system that
 * can move the block; the call always fails here, so the compiler leaves only the result 0. */
static mchunkptr func_FE_0A9E58(mstate m, mchunkptr oldp, size_t nb)
{
    size_t oldsize = chunksize(oldp);

    if (is_small(nb)) {
        return 0;
    }
    if (oldsize >= nb + sizeof(size_t) && oldsize - nb <= (D_FE_00248490 << 1)) {
        return oldp;
    } else {
        size_t offset = oldp->prev_foot & ~1U;
        size_t oldmmsize = oldsize + offset + MMAP_FOOT_PAD;
        size_t newmmsize = granularity_align(nb + 6 * sizeof(size_t) + 15U);
        char *cp = (char *)CALL_MREMAP((char *)oldp - offset, oldmmsize, newmmsize, 1);

        if (cp != (char *)MFAIL) {
            mchunkptr newp = (mchunkptr)(cp + offset);
            size_t psize = newmmsize - offset - MMAP_FOOT_PAD;

            newp->head = psize | 2U;
            chunk_plus_offset(newp, psize)->head = FENCEPOST_HEAD;
            chunk_plus_offset(newp, psize + sizeof(size_t))->head = 0;
            if (cp < m->least_addr) {
                m->least_addr = cp;
            }
            if ((m->footprint += newmmsize - oldmmsize) > m->max_footprint) {
                m->max_footprint = m->footprint;
            }
            return newp;
        }
    }
    return 0;
}
