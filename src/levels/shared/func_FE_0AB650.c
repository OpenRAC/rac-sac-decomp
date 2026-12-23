/* func_FE_0AB650 -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The ialloc of dlmalloc: allocates one block, splits it into independently
 * freeable elements and returns the array of their addresses.
 */

typedef unsigned int u32;

typedef struct MallocChunk {
    u32 prev_foot;                  /* 0x00 */
    u32 head;                       /* 0x04 size and in-use bits */
    struct MallocChunk *fd;         /* 0x08 */
    struct MallocChunk *bk;         /* 0x0C */
} MallocChunk;

#define PINUSE_BIT 1U
#define CINUSE_BIT 2U
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)

#define MIN_CHUNK_SIZE 16U
#define CHUNK_OVERHEAD 4U
#define CHUNK_ALIGN_MASK 15U
#define MIN_REQUEST (MIN_CHUNK_SIZE - CHUNK_OVERHEAD - 1U)
#define pad_request(req) (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define request2size(req) (((req) < MIN_REQUEST) ? MIN_CHUNK_SIZE : pad_request(req))

#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define mem2chunk(mem) ((MallocChunk *)((char *)(mem) - 8))
#define chunksize(p) ((p)->head & ~INUSE_BITS)
#define chunk_plus_offset(p, s) ((MallocChunk *)((char *)(p) + (s)))

#define set_size_and_pinuse_of_inuse_chunk(p, s) ((p)->head = ((s) | INUSE_BITS))

extern void *memset(void *dst, int value, u32 size);
extern void *dl_mspace_malloc(void *mspace, u32 bytes);

void **func_FE_0AB650(void *m, u32 n_elements, u32 *sizes, int opts, void **chunks)
{
    u32 element_size;               /* size of each element, if all the same */
    u32 contents_size;              /* total size of the elements */
    u32 array_size;                 /* request size of the pointer array */
    void *mem;
    MallocChunk *p;
    u32 remainder_size;
    void **marray;
    MallocChunk *array_chunk;
    u32 size;
    u32 i;

    if (chunks != 0) {
        if (n_elements == 0) {
            return chunks;
        }
        marray = chunks;
        array_size = 0;
    } else {
        if (n_elements == 0) {
            return (void **)dl_mspace_malloc(m, 0);
        }
        marray = 0;
        array_size = request2size(n_elements * sizeof(void *));
    }

    if (opts & 1) {                 /* all the same size */
        element_size = request2size(*sizes);
        contents_size = n_elements * element_size;
    } else {
        element_size = 0;
        contents_size = 0;
        for (i = 0; i != n_elements; ++i) {
            contents_size += request2size(sizes[i]);
        }
    }

    size = contents_size + array_size;
    mem = dl_mspace_malloc(m, size - CHUNK_OVERHEAD);
    if (mem == 0) {
        return 0;
    }

    p = mem2chunk(mem);
    remainder_size = chunksize(p);

    if (opts & 2) {                 /* clear the elements */
        memset(mem, 0, remainder_size - sizeof(u32) - array_size);
    }

    if (marray == 0) {
        u32 array_chunk_size;

        array_chunk = chunk_plus_offset(p, contents_size);
        array_chunk_size = remainder_size - contents_size;
        marray = (void **)chunk2mem(array_chunk);
        set_size_and_pinuse_of_inuse_chunk(array_chunk, array_chunk_size);
        remainder_size = contents_size;
    }

    for (i = 0; ; ++i) {
        marray[i] = chunk2mem(p);
        if (i != n_elements - 1) {
            if (element_size != 0) {
                size = element_size;
            } else {
                size = request2size(sizes[i]);
            }
            remainder_size -= size;
            set_size_and_pinuse_of_inuse_chunk(p, size);
            p = chunk_plus_offset(p, size);
        } else {                    /* the last element takes the rest */
            set_size_and_pinuse_of_inuse_chunk(p, remainder_size);
            break;
        }
    }
    return marray;
}
