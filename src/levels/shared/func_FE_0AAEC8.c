/* func_FE_0AAEC8 -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The tmalloc_small of dlmalloc: takes the best fitting chunk of the lowest
 * non-empty tree bin and makes what is left of it the designated victim.
 */


typedef struct MallocChunk {
    unsigned int prev_foot;                  /* 0x00 */
    unsigned int head;                       /* 0x04 size and in-use bits */
    struct MallocChunk *fd;         /* 0x08 */
    struct MallocChunk *bk;         /* 0x0C */
} MallocChunk;

typedef struct MallocTreeChunk {
    unsigned int prev_foot;                      /* 0x00 */
    unsigned int head;                           /* 0x04 size and in-use bits */
    struct MallocTreeChunk *fd;         /* 0x08 */
    struct MallocTreeChunk *bk;         /* 0x0C */
    struct MallocTreeChunk *child[2];   /* 0x10 */
    struct MallocTreeChunk *parent;     /* 0x18 */
    unsigned int index;                          /* 0x1C */
} MallocTreeChunk;

typedef struct MallocState {
    unsigned int smallmap;                   /* 0x000 */
    unsigned int treemap;                    /* 0x004 */
    unsigned int dvsize;                     /* 0x008 */
    unsigned int topsize;                    /* 0x00C */
    char *least_addr;               /* 0x010 */
    MallocChunk *dv;                /* 0x014 */
    MallocChunk *top;               /* 0x018 */
    unsigned int trim_check;                 /* 0x01C */
    unsigned int magic;                      /* 0x020 */
    MallocChunk *smallbins[66];     /* 0x024 */
    MallocTreeChunk *treebins[32];      /* 0x12C */
    unsigned int footprint;                  /* 0x1AC */
    unsigned int max_footprint;              /* 0x1B0 */
    unsigned int mflags;                     /* 0x1B4 */
} MallocState;

#define PINUSE_BIT 1U
#define CINUSE_BIT 2U
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)

#define MIN_CHUNK_SIZE 16U

#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define chunksize(p) ((p)->head & ~INUSE_BITS)
#define chunk_plus_offset(p, s) ((MallocChunk *)((char *)(p) + (s)))
#define leftmost_child(t) ((t)->child[0] != 0 ? (t)->child[0] : (t)->child[1])
#define ok_address(m, a) ((char *)(a) >= (m)->least_addr)
#define ok_next(p, n) ((char *)(p) < (char *)(n))

#define set_inuse_and_pinuse(p, s) \
    ((p)->head = ((s) | PINUSE_BIT | CINUSE_BIT), \
     chunk_plus_offset(p, s)->head |= PINUSE_BIT)
#define set_size_and_pinuse_of_inuse_chunk(p, s) \
    ((p)->head = ((s) | PINUSE_BIT | CINUSE_BIT))
#define set_size_and_pinuse_of_free_chunk(p, s) \
    ((p)->head = ((s) | PINUSE_BIT), chunk_plus_offset(p, s)->prev_foot = (s))

#define idx2bit(i) ((unsigned int)1 << (i))
#define least_bit(x) ((x) & -(x))
#define treebin_at(m, i) (&((m)->treebins[i]))
#define smallbin_at(m, i) ((MallocChunk *)((char *)&((m)->smallbins[(i) << 1])))
#define small_index(s) ((s) >> 3)
#define mark_smallmap(m, i) ((m)->smallmap |= idx2bit(i))
#define clear_treemap(m, i) ((m)->treemap &= ~idx2bit(i))

static __inline__ int smallmap_is_clear(MallocState *m, unsigned int i)
{
    return (m->smallmap & idx2bit(i)) == 0;
}

/* Index of the only bit set in X. */
#define compute_bit2idx(X, I) \
{ \
    unsigned int Y = X - 1; \
    unsigned int K = Y >> (16 - 4) & 16; \
    unsigned int N = K;                  Y >>= K; \
    N += K = Y >> (8 - 3) & 8;  Y >>= K; \
    N += K = Y >> (4 - 2) & 4;  Y >>= K; \
    N += K = Y >> (2 - 1) & 2;  Y >>= K; \
    N += K = Y >> (1 - 0) & 1;  Y >>= K; \
    I = N + Y; \
}

/* Link a free chunk into its small bin. */
#define insert_small_chunk(M, P, S) \
{ \
    unsigned int I = small_index(S); \
    MallocChunk *B = smallbin_at(M, I); \
    MallocChunk *F = B; \
    if (smallmap_is_clear(M, I)) \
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

/* Make P the designated victim and put the old one into its bin. */
#define replace_dv(M, P, S) \
{ \
    unsigned int DVS = M->dvsize; \
    if (DVS != 0) { \
        MallocChunk *DV = M->dv; \
        insert_small_chunk(M, DV, DVS); \
    } \
    M->dvsize = S; \
    M->dv = P; \
}

/* Take X out of its tree: a chunk of the same size or a leaf below replaces it. */
#define unlink_large_chunk(M, X) \
{ \
    MallocTreeChunk *XP = X->parent; \
    MallocTreeChunk *R; \
    if (X->bk != X) { \
        MallocTreeChunk *F = X->fd; \
        R = X->bk; \
        if (ok_address(M, F)) { \
            F->bk = R; \
            R->fd = F; \
        } else { \
            abort(); \
        } \
    } else { \
        MallocTreeChunk **RP; \
        if (((R = *(RP = &(X->child[1]))) != 0) || \
            ((R = *(RP = &(X->child[0]))) != 0)) { \
            MallocTreeChunk **CP; \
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
        MallocTreeChunk **H = treebin_at(M, X->index); \
        if (X == *H) { \
            if ((*H = R) == 0) \
                clear_treemap(M, X->index); \
        } else if (ok_address(M, XP)) { \
            if (XP->child[0] == X) \
                XP->child[0] = R; \
            else \
                XP->child[1] = R; \
        } else { \
            abort(); \
        } \
        if (R != 0) { \
            if (ok_address(M, R)) { \
                MallocTreeChunk *C0, *C1; \
                R->parent = XP; \
                if ((C0 = X->child[0]) != 0) { \
                    if (ok_address(M, C0)) { \
                        R->child[0] = C0; \
                        C0->parent = R; \
                    } else { \
                        abort(); \
                    } \
                } \
                if ((C1 = X->child[1]) != 0) { \
                    if (ok_address(M, C1)) { \
                        R->child[1] = C1; \
                        C1->parent = R; \
                    } else { \
                        abort(); \
                    } \
                } \
            } else { \
                abort(); \
            } \
        } \
    } \
}

extern void abort(void) __attribute__((noreturn));

void *func_FE_0AAEC8(MallocState *m, unsigned int nb)
{
    MallocTreeChunk *t, *v;
    unsigned int rsize;
    unsigned int i;
    unsigned int leastbit = least_bit(m->treemap);

    compute_bit2idx(leastbit, i);

    v = t = *treebin_at(m, i);
    rsize = chunksize(t) - nb;

    while ((t = leftmost_child(t)) != 0) {
        unsigned int trem = chunksize(t) - nb;

        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
    }

    if (ok_address(m, v)) {
        MallocChunk *r = chunk_plus_offset(v, nb);

        if (ok_next(v, r)) {
            unlink_large_chunk(m, v);
            if (rsize < MIN_CHUNK_SIZE) {
                set_inuse_and_pinuse(v, (rsize + nb));
            } else {
                set_size_and_pinuse_of_inuse_chunk(v, nb);
                set_size_and_pinuse_of_free_chunk(r, rsize);
                replace_dv(m, r, rsize);
            }
            return chunk2mem(v);
        }
    }

    abort();
    return 0;
}
