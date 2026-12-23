/* dl_mspace_malloc -- 916 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * mspace_malloc of Doug Lea's public domain malloc 2.8: allocates from the small
 * bins, the designated victim, the tree bins or the top chunk of the given space,
 * and asks the system for more when none of them can serve the request.
 */

typedef unsigned int size_t;
typedef unsigned int bindex_t;
typedef unsigned int binmap_t;

typedef struct malloc_chunk {
    size_t prev_foot;            /* 0x00 */
    size_t head;                 /* 0x04 */
    struct malloc_chunk *fd;     /* 0x08 */
    struct malloc_chunk *bk;     /* 0x0C */
} mchunk, *mchunkptr, *sbinptr;

typedef struct malloc_tree_chunk {
    size_t prev_foot;                    /* 0x00 */
    size_t head;                         /* 0x04 */
    struct malloc_tree_chunk *fd;        /* 0x08 */
    struct malloc_tree_chunk *bk;        /* 0x0C */
    struct malloc_tree_chunk *child[2];  /* 0x10 */
    struct malloc_tree_chunk *parent;    /* 0x18 */
    bindex_t index;                      /* 0x1C */
} tchunk, *tchunkptr, *tbinptr;

#define NSMALLBINS 32
#define NTREEBINS 32
#define SMALLBIN_SHIFT 3
#define MIN_CHUNK_SIZE 16
#define CHUNK_ALIGN_MASK 15
#define CHUNK_OVERHEAD 4
#define MAX_SIZE_T (~(size_t)0)
#define MAX_REQUEST ((-MIN_CHUNK_SIZE) << 2)
#define MIN_REQUEST (MIN_CHUNK_SIZE - CHUNK_OVERHEAD - 1)
#define MAX_SMALL_REQUEST (255 - CHUNK_ALIGN_MASK - CHUNK_OVERHEAD)
#define pad_request(req) (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)

typedef struct malloc_state {
    binmap_t smallmap;                          /* 0x000 */
    binmap_t treemap;                           /* 0x004 */
    size_t dvsize;                              /* 0x008 */
    size_t topsize;                             /* 0x00C */
    char *least_addr;                           /* 0x010 */
    mchunkptr dv;                               /* 0x014 */
    mchunkptr top;                              /* 0x018 */
    size_t trim_check;                          /* 0x01C */
    size_t magic;                               /* 0x020 */
    mchunkptr smallbins[(NSMALLBINS + 1) * 2];  /* 0x024 */
    tbinptr treebins[NTREEBINS];                /* 0x12C */
} *mstate;

extern void abort(void) __attribute__((noreturn));

#define PINUSE_BIT 1u
#define CINUSE_BIT 2u
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)

#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define chunk_plus_offset(p, s) ((mchunkptr)((char *)(p) + (s)))

#define small_index(s) ((s) >> SMALLBIN_SHIFT)
#define small_index2size(i) ((i) << SMALLBIN_SHIFT)
#define smallbin_at(M, i) ((sbinptr)((char *)&((M)->smallbins[(i) << 1])))

#define idx2bit(i) ((binmap_t)1 << (i))
#define least_bit(x) ((x) & -(x))
#define left_bits(x) (((x) << 1) | -((x) << 1))
#define mark_smallmap(M, i) ((M)->smallmap |= idx2bit(i))
#define clear_smallmap(M, i) ((M)->smallmap &= ~idx2bit(i))

static __inline__ int bin_is_empty(binmap_t map, bindex_t i)
{
    return (map & idx2bit(i)) == 0;
}

#define ok_address(M, a) ((char *)(a) >= (M)->least_addr)
#define CORRUPTION_ERROR_ACTION(M) abort()

#define set_inuse_and_pinuse(M, p, s) \
    ((p)->head = ((s) | PINUSE_BIT | CINUSE_BIT), \
     (chunk_plus_offset(p, s))->head |= PINUSE_BIT)

#define set_size_and_pinuse_of_inuse_chunk(M, p, s) \
    ((p)->head = ((s) | PINUSE_BIT | CINUSE_BIT))

#define set_size_and_pinuse_of_free_chunk(p, s) \
    ((p)->head = ((s) | PINUSE_BIT), \
     (chunk_plus_offset(p, s))->prev_foot = (s))

#define compute_bit2idx(X, I) { \
    unsigned int Y = X - 1; \
    unsigned int K = Y >> (16 - 4) & 16; \
    unsigned int N = K; \
    Y >>= K; \
    N += K = Y >> (8 - 3) & 8; \
    Y >>= K; \
    N += K = Y >> (4 - 2) & 4; \
    Y >>= K; \
    N += K = Y >> (2 - 1) & 2; \
    Y >>= K; \
    N += K = Y >> (1 - 0) & 1; \
    Y >>= K; \
    I = (bindex_t)(N + Y); \
}

#define insert_small_chunk(M, P, S) { \
    bindex_t I = small_index(S); \
    mchunkptr B = smallbin_at(M, I); \
    mchunkptr F = B; \
    if (bin_is_empty((M)->smallmap, I)) \
        mark_smallmap(M, I); \
    else if (ok_address(M, B->fd)) \
        F = B->fd; \
    else { \
        CORRUPTION_ERROR_ACTION(M); \
    } \
    B->fd = P; \
    F->bk = P; \
    P->fd = F; \
    P->bk = B; \
}


#define unlink_first_small_chunk(M, B, P, I) { \
    mchunkptr F = P->fd; \
    if (B == F) \
        clear_smallmap(M, I); \
    else if (ok_address(M, F)) { \
        B->fd = F; \
        F->bk = B; \
    } else { \
        CORRUPTION_ERROR_ACTION(M); \
    } \
}

#define replace_dv(M, P, S) { \
    size_t DVS = M->dvsize; \
    if (DVS != 0) { \
        mchunkptr DV = M->dv; \
        insert_small_chunk(M, DV, DVS); \
    } \
    M->dvsize = S; \
    M->dv = P; \
}

extern void *func_FE_0AAEC8(mstate m, size_t nb); /* tmalloc_small */
extern void *func_FE_0AA898(mstate m, size_t nb); /* tmalloc_large */
extern void *func_FE_0AA7C0(mstate m, size_t nb); /* sys_alloc */

void *dl_mspace_malloc(void *msp, size_t bytes)
{
    mstate ms = (mstate)msp;
    void *mem;
    size_t nb;

    if (bytes <= MAX_SMALL_REQUEST) {
        bindex_t idx;
        binmap_t smallbits;

        nb = (bytes < MIN_REQUEST) ? MIN_CHUNK_SIZE : pad_request(bytes);
        idx = small_index(nb);
        smallbits = ms->smallmap >> idx;

        if ((smallbits & 0x3U) != 0) { /* remainderless fit to a small bin */
            mchunkptr b, p;

            idx += ~smallbits & 1; /* uses next bin if idx empty */
            b = smallbin_at(ms, idx);
            p = b->fd;
            unlink_first_small_chunk(ms, b, p, idx);
            set_inuse_and_pinuse(ms, p, small_index2size(idx));
            mem = chunk2mem(p);
            goto postaction;
        } else if (nb > ms->dvsize) {
            if (smallbits != 0) { /* use chunk in next nonempty small bin */
                mchunkptr b, p, r;
                size_t rsize;
                bindex_t i;
                binmap_t leftbits = (smallbits << idx) & left_bits(idx2bit(idx));
                binmap_t leastbit = least_bit(leftbits);

                compute_bit2idx(leastbit, i);
                b = smallbin_at(ms, i);
                p = b->fd;
                unlink_first_small_chunk(ms, b, p, i);
                rsize = small_index2size(i) - nb;
                set_size_and_pinuse_of_inuse_chunk(ms, p, nb);
                r = chunk_plus_offset(p, nb);
                set_size_and_pinuse_of_free_chunk(r, rsize);
                replace_dv(ms, r, rsize);
                mem = chunk2mem(p);
                goto postaction;
            } else if (ms->treemap != 0 && (mem = func_FE_0AAEC8(ms, nb)) != 0) {
                goto postaction;
            }
        }
    } else if (bytes >= MAX_REQUEST) {
        nb = MAX_SIZE_T; /* too big to allocate: force failure */
    } else {
        nb = pad_request(bytes);
        if (ms->treemap != 0 && (mem = func_FE_0AA898(ms, nb)) != 0) {
            goto postaction;
        }
    }

    if (nb <= ms->dvsize) {
        size_t rsize = ms->dvsize - nb;
        mchunkptr p = ms->dv;

        if (rsize >= MIN_CHUNK_SIZE) { /* split dv */
            mchunkptr r = ms->dv = chunk_plus_offset(p, nb);

            ms->dvsize = rsize;
            set_size_and_pinuse_of_free_chunk(r, rsize);
            set_size_and_pinuse_of_inuse_chunk(ms, p, nb);
        } else { /* exhaust dv */
            size_t dvs = ms->dvsize;

            ms->dvsize = 0;
            ms->dv = 0;
            set_inuse_and_pinuse(ms, p, dvs);
        }
        mem = chunk2mem(p);
        goto postaction;
    } else if (nb < ms->topsize) { /* split top */
        size_t rsize = ms->topsize -= nb;
        mchunkptr p = ms->top;
        mchunkptr r = ms->top = chunk_plus_offset(p, nb);

        r->head = rsize | PINUSE_BIT;
        set_size_and_pinuse_of_inuse_chunk(ms, p, nb);
        mem = chunk2mem(p);
        goto postaction;
    }

    mem = func_FE_0AA7C0(ms, nb);

postaction:
    return mem;
}
