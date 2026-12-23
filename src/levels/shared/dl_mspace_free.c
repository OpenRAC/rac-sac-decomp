/* dl_mspace_free -- 2032 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a block to a dlmalloc memory space: merges it with free
 * neighbours and files the result in the small bins or the tree bins.
 */

typedef unsigned int size_t;
typedef unsigned int bindex_t;

typedef struct malloc_chunk {
    size_t prev_foot;           /* 0x00 */
    size_t head;                /* 0x04 */
    struct malloc_chunk *fd;    /* 0x08 */
    struct malloc_chunk *bk;    /* 0x0C */
} mchunk, *mchunkptr;

typedef struct malloc_tree_chunk {
    size_t prev_foot;                    /* 0x00 */
    size_t head;                         /* 0x04 */
    struct malloc_tree_chunk *fd;        /* 0x08 */
    struct malloc_tree_chunk *bk;        /* 0x0C */
    struct malloc_tree_chunk *child[2];  /* 0x10 */
    struct malloc_tree_chunk *parent;    /* 0x18 */
    bindex_t index;                      /* 0x1C */
} tchunk, *tchunkptr;

typedef struct malloc_state {
    unsigned int smallmap;          /* 0x000 */
    unsigned int treemap;           /* 0x004 */
    size_t dvsize;              /* 0x008 */
    size_t topsize;             /* 0x00C */
    char *least_addr;           /* 0x010 */
    mchunkptr dv;               /* 0x014 */
    mchunkptr top;              /* 0x018 */
    size_t trim_check;          /* 0x01C */
    size_t magic;               /* 0x020 */
    mchunkptr smallbins[66];    /* 0x024 */
    tchunkptr treebins[32];     /* 0x12C */
} *mstate;

extern void abort(void) __attribute__((noreturn));
extern int func_FE_0AA820(mstate m, size_t pad);

#define PINUSE_BIT 1U
#define CINUSE_BIT 2U
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)

#define cinuse(p) ((p)->head & CINUSE_BIT)
#define pinuse(p) ((p)->head & PINUSE_BIT)
#define chunksize(p) ((p)->head & ~INUSE_BITS)
#define clear_pinuse(p) ((p)->head &= ~PINUSE_BIT)

#define mem2chunk(mem) ((mchunkptr)((char *)(mem) - 8))
#define chunk_plus_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define chunk_minus_offset(p, s) ((mchunkptr)((char *)(p) - (s)))

#define set_foot(p, s) (((mchunkptr)((char *)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) \
    ((p)->head = ((s) | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) \
    (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))

#define ok_address(M, a) ((char *)(a) >= (M)->least_addr)
#define ok_next(p, n) ((char *)(p) < (char *)(n))
#define ok_cinuse(p) cinuse(p)
#define ok_pinuse(p) pinuse(p)

#define should_trim(M, s) ((s) > (M)->trim_check)

#define NTREEBINS 32U
#define NSMALLBINS 32U
#define SMALLBIN_SHIFT 3U
#define TREEBIN_SHIFT 8U
#define is_small(s) (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s) ((s) >> SMALLBIN_SHIFT)

#define smallbin_at(M, i) ((mchunkptr)((char *)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i) (&((M)->treebins[i]))

#define idx2bit(i) ((unsigned int)1 << (i))
#define mark_smallmap(M, i) ((M)->smallmap |= idx2bit(i))
#define clear_smallmap(M, i) ((M)->smallmap &= ~idx2bit(i))
#define mark_treemap(M, i) ((M)->treemap |= idx2bit(i))
#define clear_treemap(M, i) ((M)->treemap &= ~idx2bit(i))

/* Nonzero when bin i has no chunk in the bitmap. */
static __inline__ unsigned char bin_is_empty(unsigned int map, bindex_t i)
{
    return (map & idx2bit(i)) == 0;
}

/* Nonzero when the chunk just before p is free. */
static __inline__ int prev_is_free(mchunkptr p)
{
    return (unsigned char)pinuse(p) == 0;
}

#define leftshift_for_tree_index(i) \
    (((i) == NTREEBINS - 1) ? 0 : (31U - (((i) >> 1) + TREEBIN_SHIFT - 2)))

#define compute_tree_index(S, I)                                    \
{                                                                   \
    size_t X = (S) >> TREEBIN_SHIFT;                                \
    if (X == 0) {                                                   \
        I = 0;                                                      \
    } else if (X > 0xFFFF) {                                        \
        I = NTREEBINS - 1;                                          \
    } else {                                                        \
        unsigned int Y = (unsigned int)X;                           \
        unsigned int N = ((Y - 0x100) >> 16) & 8;                   \
        unsigned int K = (((Y <<= N) - 0x1000) >> 16) & 4;          \
        N += K;                                                     \
        N += K = (((Y <<= K) - 0x4000) >> 16) & 2;                  \
        K = 14 - N + ((Y <<= K) >> 15);                             \
        I = (K << 1) + (((S) >> (K + (TREEBIN_SHIFT - 1)) & 1));    \
    }                                                               \
}

#define insert_small_chunk(M, P, S)             \
{                                               \
    bindex_t I = small_index(S);                \
    mchunkptr B = smallbin_at(M, I);            \
    mchunkptr F = B;                            \
    if (bin_is_empty((M)->smallmap, I))         \
        mark_smallmap(M, I);                    \
    else if (ok_address(M, B->fd))              \
        F = B->fd;                              \
    else                                        \
        abort();                                \
    B->fd = P;                                  \
    F->bk = P;                                  \
    P->fd = F;                                  \
    P->bk = B;                                  \
}

#define unlink_small_chunk(M, P, S)                                 \
{                                                                   \
    mchunkptr F = P->fd;                                            \
    mchunkptr B = P->bk;                                            \
    bindex_t I = small_index(S);                                    \
    if (F == B)                                                     \
        clear_smallmap(M, I);                                       \
    else if ((F == smallbin_at(M, I) || ok_address(M, F)) &&        \
             (B == smallbin_at(M, I) || ok_address(M, B))) {        \
        F->bk = B;                                                  \
        B->fd = F;                                                  \
    } else {                                                        \
        abort();                                                    \
    }                                                               \
}

#define insert_large_chunk(M, X, S)                                 \
{                                                                   \
    tchunkptr *H;                                                   \
    bindex_t I;                                                     \
    compute_tree_index(S, I);                                       \
    H = treebin_at(M, I);                                           \
    X->index = I;                                                   \
    X->child[0] = X->child[1] = 0;                                  \
    if (bin_is_empty((M)->treemap, I)) {                            \
        mark_treemap(M, I);                                         \
        *H = X;                                                     \
        X->parent = (tchunkptr)H;                                   \
        X->fd = X->bk = X;                                          \
    } else {                                                        \
        tchunkptr T = *H;                                           \
        size_t K = S << leftshift_for_tree_index(I);                \
        for (;;) {                                                  \
            if (chunksize(T) != S) {                                \
                tchunkptr *C = &(T->child[(K >> 31) & 1]);          \
                K <<= 1;                                            \
                if (*C != 0) {                                      \
                    T = *C;                                         \
                } else if (ok_address(M, C)) {                      \
                    *C = X;                                         \
                    X->parent = T;                                  \
                    X->fd = X->bk = X;                              \
                    break;                                          \
                } else {                                            \
                    abort();                                        \
                    break;                                          \
                }                                                   \
            } else {                                                \
                tchunkptr F = T->fd;                                \
                if (ok_address(M, T) && ok_address(M, F)) {         \
                    T->fd = F->bk = X;                              \
                    X->fd = F;                                      \
                    X->bk = T;                                      \
                    X->parent = 0;                                  \
                    break;                                          \
                } else {                                            \
                    abort();                                        \
                    break;                                          \
                }                                                   \
            }                                                       \
        }                                                           \
    }                                                               \
}

#define unlink_large_chunk(M, X)                                    \
{                                                                   \
    tchunkptr XP = X->parent;                                       \
    tchunkptr R;                                                    \
    if (X->bk != X) {                                               \
        tchunkptr F = X->fd;                                        \
        R = X->bk;                                                  \
        if (ok_address(M, F)) {                                     \
            F->bk = R;                                              \
            R->fd = F;                                              \
        } else {                                                    \
            abort();                                                \
        }                                                           \
    } else {                                                        \
        tchunkptr *RP;                                              \
        if (((R = *(RP = &(X->child[1]))) != 0) ||                  \
            ((R = *(RP = &(X->child[0]))) != 0)) {                  \
            tchunkptr *CP;                                          \
            while ((*(CP = &(R->child[1])) != 0) ||                 \
                   (*(CP = &(R->child[0])) != 0)) {                 \
                R = *(RP = CP);                                     \
            }                                                       \
            if (ok_address(M, RP))                                  \
                *RP = 0;                                            \
            else                                                    \
                abort();                                            \
        }                                                           \
    }                                                               \
    if (XP != 0) {                                                  \
        tchunkptr *H = treebin_at(M, X->index);                     \
        if (X == *H) {                                              \
            if ((*H = R) == 0)                                      \
                clear_treemap(M, X->index);                         \
        } else if (ok_address(M, XP)) {                             \
            if (XP->child[0] == X)                                  \
                XP->child[0] = R;                                   \
            else                                                    \
                XP->child[1] = R;                                   \
        } else {                                                    \
            abort();                                                \
        }                                                           \
        if (R != 0) {                                               \
            if (ok_address(M, R)) {                                 \
                tchunkptr C0, C1;                                   \
                R->parent = XP;                                     \
                if ((C0 = X->child[0]) != 0) {                      \
                    if (ok_address(M, C0)) {                        \
                        R->child[0] = C0;                           \
                        C0->parent = R;                             \
                    } else {                                        \
                        abort();                                    \
                    }                                               \
                }                                                   \
                if ((C1 = X->child[1]) != 0) {                      \
                    if (ok_address(M, C1)) {                        \
                        R->child[1] = C1;                           \
                        C1->parent = R;                             \
                    } else {                                        \
                        abort();                                    \
                    }                                               \
                }                                                   \
            } else {                                                \
                abort();                                            \
            }                                                       \
        }                                                           \
    }                                                               \
}

#define insert_chunk(M, P, S)                       \
    if (is_small(S)) {                              \
        insert_small_chunk(M, P, S)                 \
    } else {                                        \
        tchunkptr TP = (tchunkptr)(P);              \
        insert_large_chunk(M, TP, S);               \
    }

#define unlink_chunk(M, P, S)                       \
    if (is_small(S)) {                              \
        unlink_small_chunk(M, P, S)                 \
    } else {                                        \
        tchunkptr TP = (tchunkptr)(P);              \
        unlink_large_chunk(M, TP);                  \
    }

void dl_mspace_free(void *msp, void *mem)
{
    if (mem != 0) {
        mchunkptr p = mem2chunk(mem);
        mstate fm = (mstate)msp;

        if (ok_address(fm, p) && ok_cinuse(p)) {
            size_t psize = chunksize(p);
            mchunkptr next = chunk_plus_offset(p, psize);

            if (prev_is_free(p)) {
                size_t prevsize = p->prev_foot;
                mchunkptr prev = chunk_minus_offset(p, prevsize);

                psize += prevsize;
                p = prev;
                if (ok_address(fm, prev)) {
                    if (p != fm->dv) {
                        unlink_chunk(fm, p, prevsize);
                    } else if ((next->head & INUSE_BITS) == INUSE_BITS) {
                        fm->dvsize = psize;
                        set_free_with_pinuse(p, psize, next);
                        goto postaction;
                    }
                } else {
                    goto erroraction;
                }
            }

            if (ok_next(p, next) && ok_pinuse(next)) {
                if (!cinuse(next)) {
                    if (next == fm->top) {
                        size_t tsize = fm->topsize += psize;

                        fm->top = p;
                        p->head = tsize | PINUSE_BIT;
                        if (p == fm->dv) {
                            fm->dv = 0;
                            fm->dvsize = 0;
                        }
                        if (should_trim(fm, tsize))
                            func_FE_0AA820(fm, 0);
                        goto postaction;
                    } else if (next == fm->dv) {
                        size_t dsize = fm->dvsize += psize;

                        fm->dv = p;
                        set_size_and_pinuse_of_free_chunk(p, dsize);
                        goto postaction;
                    } else {
                        size_t nsize = chunksize(next);

                        psize += nsize;
                        unlink_chunk(fm, next, nsize);
                        set_size_and_pinuse_of_free_chunk(p, psize);
                        if (p == fm->dv) {
                            fm->dvsize = psize;
                            goto postaction;
                        }
                    }
                } else {
                    set_free_with_pinuse(p, psize, next);
                }
                insert_chunk(fm, p, psize);
                goto postaction;
            }
        }
erroraction:
        abort();
postaction:
        ;
    }
}
