/* func_FE_0A9F08 -- 2228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Three neighbouring routines of Doug Lea's malloc (2.8), built with 16-byte
 * alignment: the small bin setup, the allocation at the front of a segment
 * that was extended downwards, and the addition of a separate segment.
 */

typedef unsigned int size_t;
typedef unsigned int bindex_t;
typedef unsigned int flag_t;

typedef struct malloc_chunk {
    size_t prev_foot;               /* 0x00 */
    size_t head;                    /* 0x04 */
    struct malloc_chunk *fd;        /* 0x08 */
    struct malloc_chunk *bk;        /* 0x0C */
} mchunk, *mchunkptr, *sbinptr;

typedef struct malloc_tree_chunk {
    size_t prev_foot;                       /* 0x00 */
    size_t head;                            /* 0x04 */
    struct malloc_tree_chunk *fd;           /* 0x08 */
    struct malloc_tree_chunk *bk;           /* 0x0C */
    struct malloc_tree_chunk *child[2];     /* 0x10 */
    struct malloc_tree_chunk *parent;       /* 0x18 */
    bindex_t index;                         /* 0x1C */
} *tchunkptr, *tbinptr;

typedef struct malloc_segment {
    char *base;                     /* 0x00 */
    size_t size;                    /* 0x04 */
    struct malloc_segment *next;    /* 0x08 */
    flag_t sflags;                  /* 0x0C */
} msegment, *msegmentptr;

typedef struct malloc_state {
    unsigned int smallmap;              /* 0x000 */
    unsigned int treemap;               /* 0x004 */
    size_t dvsize;                  /* 0x008 */
    size_t topsize;                 /* 0x00C */
    char *least_addr;               /* 0x010 */
    mchunkptr dv;                   /* 0x014 */
    mchunkptr top;                  /* 0x018 */
    size_t trim_check;              /* 0x01C */
    size_t magic;                   /* 0x020 */
    mchunkptr smallbins[66];        /* 0x024 */
    tbinptr treebins[32];           /* 0x12C */
    size_t footprint;               /* 0x1AC */
    size_t max_footprint;           /* 0x1B0 */
    flag_t mflags;                  /* 0x1B4 */
    msegment seg;                   /* 0x1B8 */
} *mstate;

extern void abort(void) __attribute__((noreturn));
extern msegmentptr func_FE_0A9988(mstate m, char *addr);
extern void func_FE_0A9EB0(mstate m, mchunkptr p, size_t psize);

#define NSMALLBINS 32U
#define NTREEBINS 32U
#define SMALLBIN_SHIFT 3U
#define TREEBIN_SHIFT 8U

#define SIZE_T_SIZE sizeof(size_t)
#define CHUNK_ALIGN_MASK 15U
#define MIN_CHUNK_SIZE 16U
#define CHUNK_OVERHEAD 4U
#define TOP_FOOT_SIZE 0x38U

#define PINUSE_BIT 1U
#define CINUSE_BIT 2U
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)
#define FENCEPOST_HEAD (INUSE_BITS | SIZE_T_SIZE)

#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define align_offset(A) \
    ((((size_t)(A) & CHUNK_ALIGN_MASK) == 0) ? 0 : \
     ((16U - ((size_t)(A) & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK))
#define align_as_chunk(A) ((mchunkptr)((A) + align_offset(chunk2mem(A))))
#define pad_request(req) (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)

#define cinuse(p) ((p)->head & CINUSE_BIT)
#define chunksize(p) ((p)->head & ~INUSE_BITS)
#define clear_pinuse(p) ((p)->head &= ~PINUSE_BIT)
#define chunk_plus_offset(p, s) ((mchunkptr)(((char *)(p)) + (s)))
#define set_foot(p, s) (((mchunkptr)((char *)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) \
    ((p)->head = ((s) | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) \
    (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))
#define set_size_and_pinuse_of_inuse_chunk(M, p, s) \
    ((p)->head = ((s) | PINUSE_BIT | CINUSE_BIT))

#define is_small(s) (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s) ((s) >> SMALLBIN_SHIFT)
#define smallbin_at(M, i) ((sbinptr)((char *)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i) (&((M)->treebins[i]))

#define idx2bit(i) ((unsigned int)(1) << (i))
#define mark_smallmap(M, i) ((M)->smallmap |= idx2bit(i))
#define clear_smallmap(M, i) ((M)->smallmap &= ~idx2bit(i))
static __inline__ int bit_is_free(unsigned int map, bindex_t i)
{
    return (map & idx2bit(i)) == 0;
}
#define smallmap_is_free(M, i) bit_is_free((M)->smallmap, i)
#define mark_treemap(M, i) ((M)->treemap |= idx2bit(i))
#define clear_treemap(M, i) ((M)->treemap &= ~idx2bit(i))
#define treemap_is_free(M, i) bit_is_free((M)->treemap, i)

#define leftshift_for_tree_index(i) \
    ((i) == NTREEBINS - 1 ? 0 : ((31U) - (((i) >> 1) + TREEBIN_SHIFT - 2U)))

#define ok_address(M, a) ((char *)(a) >= (M)->least_addr)

#define compute_tree_index(S, I) { \
    size_t X = (S) >> TREEBIN_SHIFT; \
    if (X == 0) \
        I = 0; \
    else if (X > 0xFFFF) \
        I = NTREEBINS - 1; \
    else { \
        unsigned int Y = (unsigned int)X; \
        unsigned int N = ((Y - 0x100) >> 16) & 8; \
        unsigned int K = (((Y <<= N) - 0x1000) >> 16) & 4; \
        N += K; \
        N += K = (((Y <<= K) - 0x4000) >> 16) & 2; \
        K = 14 - N + ((Y <<= K) >> 15); \
        I = (K << 1) + (((S) >> (K + (TREEBIN_SHIFT - 1)) & 1)); \
    } \
}

#define insert_small_chunk(M, P, S) { \
    bindex_t I = small_index(S); \
    mchunkptr B = smallbin_at(M, I); \
    mchunkptr F = B; \
    if (smallmap_is_free(M, I)) \
        mark_smallmap(M, I); \
    else if (ok_address(M, B->fd)) \
        F = B->fd; \
    else \
        abort(); \
    B->fd = P; \
    F->bk = P; \
    P->fd = F; \
    P->bk = B; \
}

#define unlink_small_chunk(M, P, S) { \
    mchunkptr F = P->fd; \
    mchunkptr B = P->bk; \
    bindex_t I = small_index(S); \
    if (F == B) \
        clear_smallmap(M, I); \
    else if ((F == smallbin_at(M, I) || ok_address(M, F)) && \
             (B == smallbin_at(M, I) || ok_address(M, B))) { \
        F->bk = B; \
        B->fd = F; \
    } else \
        abort(); \
}

#define insert_large_chunk(M, X, S) { \
    tbinptr *H; \
    bindex_t I; \
    compute_tree_index(S, I); \
    H = treebin_at(M, I); \
    X->index = I; \
    X->child[0] = X->child[1] = 0; \
    if (treemap_is_free(M, I)) { \
        mark_treemap(M, I); \
        *H = X; \
        X->parent = (tchunkptr)H; \
        X->fd = X->bk = X; \
    } else { \
        tchunkptr T = *H; \
        size_t K = S << leftshift_for_tree_index(I); \
        for (;;) { \
            if (chunksize(T) != S) { \
                tchunkptr *C = &(T->child[(K >> 31) & 1]); \
                K <<= 1; \
                if (*C != 0) \
                    T = *C; \
                else if (ok_address(M, C)) { \
                    *C = X; \
                    X->parent = T; \
                    X->fd = X->bk = X; \
                    break; \
                } else { \
                    abort(); \
                    break; \
                } \
            } else { \
                tchunkptr F = T->fd; \
                if (ok_address(M, T) && ok_address(M, F)) { \
                    T->fd = F->bk = X; \
                    X->fd = F; \
                    X->bk = T; \
                    X->parent = 0; \
                    break; \
                } else { \
                    abort(); \
                    break; \
                } \
            } \
        } \
    } \
}

#define unlink_large_chunk(M, X) { \
    tchunkptr XP = X->parent; \
    tchunkptr R; \
    if (X->bk != X) { \
        tchunkptr F = X->fd; \
        R = X->bk; \
        if (ok_address(M, F)) { \
            F->bk = R; \
            R->fd = F; \
        } else \
            abort(); \
    } else { \
        tchunkptr *RP; \
        if (((R = *(RP = &(X->child[1]))) != 0) || \
            ((R = *(RP = &(X->child[0]))) != 0)) { \
            tchunkptr *CP; \
            while ((*(CP = &(R->child[1])) != 0) || \
                   (*(CP = &(R->child[0])) != 0)) { \
                R = *(RP = CP); \
            } \
            if (ok_address(M, RP)) \
                *RP = 0; \
            else \
                abort(); \
        } \
    } \
    if (XP != 0) { \
        tbinptr *H = treebin_at(M, X->index); \
        if (X == *H) { \
            if ((*H = R) == 0) \
                clear_treemap(M, X->index); \
        } else if (ok_address(M, XP)) { \
            if (XP->child[0] == X) \
                XP->child[0] = R; \
            else \
                XP->child[1] = R; \
        } else \
            abort(); \
        if (R != 0) { \
            if (ok_address(M, R)) { \
                tchunkptr C0, C1; \
                R->parent = XP; \
                if ((C0 = X->child[0]) != 0) { \
                    if (ok_address(M, C0)) { \
                        R->child[0] = C0; \
                        C0->parent = R; \
                    } else \
                        abort(); \
                } \
                if ((C1 = X->child[1]) != 0) { \
                    if (ok_address(M, C1)) { \
                        R->child[1] = C1; \
                        C1->parent = R; \
                    } else \
                        abort(); \
                } \
            } else \
                abort(); \
        } \
    } \
}

#define insert_chunk(M, P, S) \
    if (is_small(S)) insert_small_chunk(M, P, S) \
    else { tchunkptr TP = (tchunkptr)(P); insert_large_chunk(M, TP, S); }

#define unlink_chunk(M, P, S) \
    if (is_small(S)) unlink_small_chunk(M, P, S) \
    else { tchunkptr TP = (tchunkptr)(P); unlink_large_chunk(M, TP); }

/* Makes every small bin an empty circular list. */
void func_FE_0A9F08(mstate m)
{
    bindex_t i;

    for (i = 0; i < NSMALLBINS; ++i) {
        sbinptr bin = smallbin_at(m, i);
        bin->fd = bin->bk = bin;
    }
}

/* Allocates nb bytes at newbase and merges the rest with the old first chunk. */
void *func_FE_0A9F30(mstate m, char *newbase, char *oldbase, size_t nb)
{
    mchunkptr p = align_as_chunk(newbase);
    mchunkptr oldfirst = align_as_chunk(oldbase);
    size_t psize = (char *)oldfirst - (char *)p;
    mchunkptr q = chunk_plus_offset(p, nb);
    size_t qsize = psize - nb;

    set_size_and_pinuse_of_inuse_chunk(m, p, nb);

    if (oldfirst == m->top) {
        size_t tsize = m->topsize += qsize;
        m->top = q;
        q->head = tsize | PINUSE_BIT;
    } else if (oldfirst == m->dv) {
        size_t dsize = m->dvsize += qsize;
        m->dv = q;
        set_size_and_pinuse_of_free_chunk(q, dsize);
    } else {
        if (!cinuse(oldfirst)) {
            size_t nsize = chunksize(oldfirst);
            unlink_chunk(m, oldfirst, nsize);
            oldfirst = chunk_plus_offset(oldfirst, nsize);
            qsize += nsize;
        }
        set_free_with_pinuse(q, qsize, oldfirst);
        insert_chunk(m, q, qsize);
    }
    return chunk2mem(p);
}

/* Moves top to a new segment and files the rest of the old top in a bin. */
void func_FE_0AA460(mstate m, char *tbase, size_t tsize, flag_t mmapped)
{
    char *old_top = (char *)m->top;
    msegmentptr oldsp = func_FE_0A9988(m, old_top);
    char *old_end = oldsp->base + oldsp->size;
    size_t ssize = pad_request(sizeof(struct malloc_segment));
    char *rawsp = old_end - (ssize + 4 * SIZE_T_SIZE + CHUNK_ALIGN_MASK);
    size_t offset = align_offset(chunk2mem(rawsp));
    char *asp = rawsp + offset;
    char *csp = (asp < (old_top + MIN_CHUNK_SIZE)) ? old_top : asp;
    mchunkptr sp = (mchunkptr)csp;
    msegmentptr ss = (msegmentptr)(chunk2mem(sp));
    mchunkptr tnext = chunk_plus_offset(sp, ssize);
    mchunkptr p = tnext;

    func_FE_0A9EB0(m, (mchunkptr)tbase, tsize - TOP_FOOT_SIZE);

    set_size_and_pinuse_of_inuse_chunk(m, sp, ssize);
    *ss = m->seg;
    m->seg.base = tbase;
    m->seg.size = tsize;
    m->seg.sflags = mmapped;
    m->seg.next = ss;

    for (;;) {
        mchunkptr nextp = chunk_plus_offset(p, SIZE_T_SIZE);
        p->head = FENCEPOST_HEAD;
        if ((char *)(&(nextp->head)) < old_end)
            p = nextp;
        else
            break;
    }

    if (csp != old_top) {
        mchunkptr q = (mchunkptr)old_top;
        size_t psize = csp - old_top;
        mchunkptr tn = chunk_plus_offset(q, psize);
        set_free_with_pinuse(q, psize, tn);
        insert_chunk(m, q, psize);
    }
}
