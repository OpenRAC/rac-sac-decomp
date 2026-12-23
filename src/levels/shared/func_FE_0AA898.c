/* func_FE_0AA898 -- 1584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * tmalloc_large of Doug Lea's public domain malloc 2.8: takes the best
 * fitting chunk for a large request out of the tree bins, splits it when the
 * remainder is big enough and gives the remainder back to its bin.
 */

typedef unsigned int size_t;
typedef unsigned int bindex_t;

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
#define TREEBIN_SHIFT 8
#define SIZE_T_BITSIZE 32
#define MIN_CHUNK_SIZE 16

typedef struct malloc_state {
    unsigned int smallmap;                          /* 0x000 */
    unsigned int treemap;                           /* 0x004 */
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

#define chunksize(p) ((p)->head & ~INUSE_BITS)
#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define chunk_plus_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define leftmost_child(t) ((t)->child[0] != 0 ? (t)->child[0] : (t)->child[1])

#define is_small(s) (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s) ((s) >> SMALLBIN_SHIFT)
#define smallbin_at(M, i) ((sbinptr)((char *)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i) (&((M)->treebins[i]))

#define idx2bit(i) ((unsigned int)1 << (i))
#define least_bit(x) ((x) & -(x))
#define left_bits(x) (((x) << 1) | -((x) << 1))
#define mark_smallmap(M, i) ((M)->smallmap |= idx2bit(i))
#define mark_treemap(M, i) ((M)->treemap |= idx2bit(i))
#define clear_treemap(M, i) ((M)->treemap &= ~idx2bit(i))

static __inline__ int bin_is_empty(unsigned int map, bindex_t i)
{
    return (map & idx2bit(i)) == 0;
}

#define ok_address(M, a) ((char *)(a) >= (M)->least_addr)
#define ok_next(p, n) ((char *)(p) < (char *)(n))
#define CORRUPTION_ERROR_ACTION(M) abort()

#define leftshift_for_tree_index(i) \
    (((i) == NTREEBINS - 1) ? 0 : ((SIZE_T_BITSIZE - 1) - (((i) >> 1) + TREEBIN_SHIFT - 2)))

#define set_inuse_and_pinuse(M, p, s) \
    ((p)->head = ((s) | PINUSE_BIT | CINUSE_BIT), \
     (chunk_plus_offset(p, s))->head |= PINUSE_BIT)

#define set_size_and_pinuse_of_inuse_chunk(M, p, s) \
    ((p)->head = ((s) | PINUSE_BIT | CINUSE_BIT))

#define set_size_and_pinuse_of_free_chunk(p, s) \
    ((p)->head = ((s) | PINUSE_BIT), \
     (chunk_plus_offset(p, s))->prev_foot = (s))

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

#define insert_large_chunk(M, X, S) { \
    tbinptr *H; \
    bindex_t I; \
    compute_tree_index(S, I); \
    H = treebin_at(M, I); \
    X->index = I; \
    X->child[0] = X->child[1] = 0; \
    if (bin_is_empty((M)->treemap, I)) { \
        mark_treemap(M, I); \
        *H = X; \
        X->parent = (tchunkptr)H; \
        X->fd = X->bk = X; \
    } else { \
        tchunkptr T = *H; \
        size_t K = S << leftshift_for_tree_index(I); \
        for (;;) { \
            if (chunksize(T) != S) { \
                tchunkptr *C = &(T->child[(K >> (SIZE_T_BITSIZE - 1)) & 1]); \
                K <<= 1; \
                if (*C != 0) \
                    T = *C; \
                else if (ok_address(M, C)) { \
                    *C = X; \
                    X->parent = T; \
                    X->fd = X->bk = X; \
                    break; \
                } else { \
                    CORRUPTION_ERROR_ACTION(M); \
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
                    CORRUPTION_ERROR_ACTION(M); \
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
        } else { \
            CORRUPTION_ERROR_ACTION(M); \
        } \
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
            else { \
                CORRUPTION_ERROR_ACTION(M); \
            } \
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
            CORRUPTION_ERROR_ACTION(M); \
        if (R != 0) { \
            if (ok_address(M, R)) { \
                tchunkptr C0, C1; \
                R->parent = XP; \
                if ((C0 = X->child[0]) != 0) { \
                    if (ok_address(M, C0)) { \
                        R->child[0] = C0; \
                        C0->parent = R; \
                    } else \
                        CORRUPTION_ERROR_ACTION(M); \
                } \
                if ((C1 = X->child[1]) != 0) { \
                    if (ok_address(M, C1)) { \
                        R->child[1] = C1; \
                        C1->parent = R; \
                    } else \
                        CORRUPTION_ERROR_ACTION(M); \
                } \
            } else \
                CORRUPTION_ERROR_ACTION(M); \
        } \
    } \
}

#define insert_chunk(M, P, S) \
    if (is_small(S)) \
        insert_small_chunk(M, P, S) \
    else { \
        tchunkptr TP = (tchunkptr)(P); \
        insert_large_chunk(M, TP, S); \
    }

void *func_FE_0AA898(mstate m, size_t nb)
{
    tchunkptr v = 0;
    size_t rsize = -nb;
    tchunkptr t;
    bindex_t idx;

    compute_tree_index(nb, idx);
    if ((t = *treebin_at(m, idx)) != 0) {
        /* Walk down the tree of this bin looking for a chunk of size nb. */
        size_t sizebits = nb << leftshift_for_tree_index(idx);
        tchunkptr rst = 0; /* the deepest untaken right subtree */

        for (;;) {
            tchunkptr rt;
            size_t trem = chunksize(t) - nb;

            if (trem < rsize) {
                v = t;
                if ((rsize = trem) == 0)
                    break;
            }
            rt = t->child[1];
            t = t->child[(sizebits >> (SIZE_T_BITSIZE - 1)) & 1];
            if (rt != 0 && rt != t)
                rst = rt;
            if (t == 0) {
                t = rst; /* the least subtree holding sizes above nb */
                break;
            }
            sizebits <<= 1;
        }
    }

    if (t == 0 && v == 0) { /* use the root of the next non-empty bin */
        unsigned int leftbits = left_bits(idx2bit(idx)) & m->treemap;

        if (leftbits != 0) {
            bindex_t i;
            unsigned int leastbit = least_bit(leftbits);

            compute_bit2idx(leastbit, i);
            t = *treebin_at(m, i);
        }
    }

    while (t != 0) { /* find the smallest of the tree or subtree */
        size_t trem = chunksize(t) - nb;

        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
        t = leftmost_child(t);
    }

    /* If the designated victim is a better fit, leave it to the caller. */
    if (v != 0 && rsize < (size_t)(m->dvsize - nb)) {
        if (ok_address(m, v)) {
            mchunkptr r = chunk_plus_offset(v, nb);

            if (ok_next(v, r)) {
                unlink_large_chunk(m, v);
                if (rsize < MIN_CHUNK_SIZE)
                    set_inuse_and_pinuse(m, v, (rsize + nb));
                else {
                    set_size_and_pinuse_of_inuse_chunk(m, v, nb);
                    set_size_and_pinuse_of_free_chunk(r, rsize);
                    insert_chunk(m, r, rsize);
                }
                return chunk2mem(v);
            }
        }
        CORRUPTION_ERROR_ACTION(m);
    }
    return 0;
}
