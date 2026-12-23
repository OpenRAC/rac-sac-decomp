/* func_FE_0AB238 -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The internal_realloc of dlmalloc: resizes a block in place when it is large
 * enough or borders the top chunk, otherwise allocates, copies and frees.
 */

typedef unsigned int u32;

typedef struct MallocChunk {
    u32 prev_foot;                  /* 0x00 */
    u32 head;                       /* 0x04 size and in-use bits */
    struct MallocChunk *fd;         /* 0x08 */
    struct MallocChunk *bk;         /* 0x0C */
} MallocChunk;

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
} MallocState;

#define PINUSE_BIT 1U
#define CINUSE_BIT 2U
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)

#define MIN_CHUNK_SIZE 16U
#define CHUNK_OVERHEAD 4U
#define CHUNK_ALIGN_MASK 15U
#define MIN_REQUEST (MIN_CHUNK_SIZE - CHUNK_OVERHEAD - 1U)
#define pad_request(req) (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define request2size(req) (((req) < MIN_REQUEST) ? MIN_CHUNK_SIZE : pad_request(req))

#define MAX_REQUEST ((0U - MIN_CHUNK_SIZE) << 2)
#define ENOMEM 12

#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define mem2chunk(mem) ((MallocChunk *)((char *)(mem) - 8))
#define chunksize(p) ((p)->head & ~INUSE_BITS)
#define chunk_plus_offset(p, s) ((MallocChunk *)((char *)(p) + (s)))

#define cinuse(p) ((p)->head & CINUSE_BIT)
#define pinuse(p) ((p)->head & PINUSE_BIT)
#define ok_address(m, a) ((char *)(a) >= (m)->least_addr)
#define ok_next(p, n) ((char *)(p) < (char *)(n))
#define set_inuse(p, s) \
    ((p)->head = (((p)->head & PINUSE_BIT) | (s) | CINUSE_BIT), \
     chunk_plus_offset(p, s)->head |= PINUSE_BIT)
#define set_inuse_and_pinuse(p, s) \
    ((p)->head = ((s) | INUSE_BITS), chunk_plus_offset(p, s)->head |= PINUSE_BIT)

extern int *__errno(void);
extern void abort(void) __attribute__((noreturn));
extern void *memcpy(void *dst, const void *src, u32 size);
extern void *dl_mspace_malloc(void *mspace, u32 bytes);
extern void dl_mspace_free(void *mspace, void *ptr);

void *func_FE_0AB238(MallocState *m, void *oldmem, u32 bytes)
{
    MallocChunk *oldp;
    u32 oldsize;
    MallocChunk *next;
    MallocChunk *newp;
    void *extra;

    if (bytes >= MAX_REQUEST) {
        *__errno() = ENOMEM;
        return 0;
    }

    oldp = mem2chunk(oldmem);
    oldsize = chunksize(oldp);
    next = chunk_plus_offset(oldp, oldsize);
    newp = 0;
    extra = 0;

    if (ok_address(m, oldp) && cinuse(oldp) && ok_next(oldp, next) && pinuse(next)) {
        u32 nb = request2size(bytes);

        if (oldsize >= nb) {
            u32 rsize = oldsize - nb;

            newp = oldp;
            if (rsize >= MIN_CHUNK_SIZE) {
                MallocChunk *remainder = chunk_plus_offset(newp, nb);

                set_inuse(newp, nb);
                set_inuse_and_pinuse(remainder, rsize);
                extra = chunk2mem(remainder);
            }
        } else if (next == m->top && oldsize + m->topsize > nb) {
            u32 newsize = oldsize + m->topsize;
            u32 newtopsize = newsize - nb;
            MallocChunk *newtop = chunk_plus_offset(oldp, nb);

            set_inuse(oldp, nb);
            newtop->head = newtopsize | PINUSE_BIT;
            m->top = newtop;
            m->topsize = newtopsize;
            newp = oldp;
        }
    } else {
        abort();
    }

    if (newp != 0) {
        if (extra != 0) {
            dl_mspace_free(m, extra);
        }
        return chunk2mem(newp);
    } else {
        void *newmem = dl_mspace_malloc(m, bytes);

        if (newmem != 0) {
            u32 oc = oldsize - CHUNK_OVERHEAD;

            memcpy(newmem, oldmem, (oc < bytes) ? oc : bytes);
            dl_mspace_free(m, oldmem);
        }
        return newmem;
    }
}
