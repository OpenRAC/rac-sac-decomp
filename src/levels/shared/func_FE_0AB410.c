/* func_FE_0AB410 -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * internal_memalign of the memory space allocator: allocates a block whose address is a multiple
 * of the alignment and gives the spare room before and after it back.
 * The alignment is tested against the smallest chunk size although a value that small has already
 * returned.
 *
 * From dlmalloc 2.8.x by Doug Lea, released to the public domain.
 */

typedef unsigned int size_t;

#define ENOMEM 12
#define MALLOC_ALIGNMENT ((size_t)16)
#define MIN_CHUNK_SIZE ((size_t)16)
#define CHUNK_OVERHEAD ((size_t)4)
#define CHUNK_ALIGN_MASK (MALLOC_ALIGNMENT - 1)
#define MAX_REQUEST ((-MIN_CHUNK_SIZE) << 2)
#define MIN_REQUEST (MIN_CHUNK_SIZE - CHUNK_OVERHEAD - 1)
#define PINUSE_BIT ((size_t)1)
#define CINUSE_BIT ((size_t)2)
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)

typedef struct malloc_chunk {
    size_t prev_foot;               /* 0x00 */
    size_t head;                    /* 0x04 */
    struct malloc_chunk *fd;        /* 0x08 */
    struct malloc_chunk *bk;        /* 0x0C */
} malloc_chunk;

typedef malloc_chunk *mchunkptr;

#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define mem2chunk(mem) ((mchunkptr)((char *)(mem) - 8))
#define chunk_plus_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define chunksize(p) ((p)->head & ~INUSE_BITS)
#define pad_request(req) (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define request2size(req) (((req) < MIN_REQUEST) ? MIN_CHUNK_SIZE : pad_request(req))
#define set_inuse(p, s) \
    ((p)->head = (((p)->head & PINUSE_BIT) | (s) | CINUSE_BIT), \
     chunk_plus_offset(p, s)->head |= PINUSE_BIT)

extern int *__errno(void);
extern void *dl_mspace_malloc(void *mspace, size_t bytes);
extern void dl_mspace_free(void *mspace, void *ptr);

void *func_FE_0AB410(void *m, size_t alignment, size_t bytes)
{
    if (alignment <= MALLOC_ALIGNMENT)
        return dl_mspace_malloc(m, bytes);
    if (alignment < MIN_CHUNK_SIZE)
        alignment = MIN_CHUNK_SIZE;
    if ((alignment & (alignment - 1)) != 0) {
        size_t a = MALLOC_ALIGNMENT << 1;
        while (a < alignment)
            a <<= 1;
        alignment = a;
    }
    if (bytes >= MAX_REQUEST - alignment) {
        if (m != 0)
            *__errno() = ENOMEM;
    } else {
        size_t nb = request2size(bytes);
        size_t req = nb + alignment + MIN_CHUNK_SIZE - CHUNK_OVERHEAD;
        char *mem = (char *)dl_mspace_malloc(m, req);

        if (mem != 0) {
            void *leader = 0;
            void *trailer = 0;
            mchunkptr p = mem2chunk(mem);

            if (((size_t)mem % alignment) != 0) {
                char *br = (char *)mem2chunk((size_t)(((size_t)(mem + alignment - 1)) & -alignment));
                char *pos = ((size_t)(br - (char *)p) >= MIN_CHUNK_SIZE) ? br : br + alignment;
                mchunkptr newp = (mchunkptr)pos;
                size_t leadsize = pos - (char *)p;
                size_t newsize = chunksize(p) - leadsize;

                set_inuse(newp, newsize);
                set_inuse(p, leadsize);
                leader = chunk2mem(p);
                p = newp;
            }
            {
                size_t size = chunksize(p);
                if (size > nb + MIN_CHUNK_SIZE) {
                    size_t remainder_size = size - nb;
                    mchunkptr remainder = chunk_plus_offset(p, nb);

                    set_inuse(p, nb);
                    remainder->head = remainder_size | INUSE_BITS;
                    chunk_plus_offset(remainder, remainder_size)->head |= PINUSE_BIT;
                    trailer = chunk2mem(remainder);
                }
            }
            if (leader != 0)
                dl_mspace_free(m, leader);
            if (trailer != 0)
                dl_mspace_free(m, trailer);
            return chunk2mem(p);
        }
    }
    return 0;
}
