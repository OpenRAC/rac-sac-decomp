/* func_FE_0AB858 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds an allocator state at the start of a caller supplied memory block and
 * turns the rest of the block into its top chunk.
 */

typedef unsigned int u32;

typedef struct MallocParams {
    unsigned int magic;             /* 0x00 */
    unsigned int page_size;         /* 0x04 */
    unsigned int granularity;       /* 0x08 */
    unsigned int mmap_threshold;    /* 0x0C */
    unsigned int trim_threshold;    /* 0x10 */
    unsigned int default_mflags;    /* 0x14 */
} MallocParams;

extern MallocParams D_FE_00248488;

typedef struct MallocSegment {
    char *base;                     /* 0x00 */
    unsigned int size;              /* 0x04 */
    struct MallocSegment *next;     /* 0x08 */
    unsigned int sflags;            /* 0x0C */
} MallocSegment;

typedef struct MallocChunk {
    unsigned int prev_foot;         /* 0x00 */
    unsigned int head;              /* 0x04 */
} MallocChunk;

typedef struct MallocState {
    char pad_000[0x10];
    char *least_addr;               /* 0x010 */
    char pad_014[0xC];
    unsigned int magic;             /* 0x020 */
    char pad_024[0x188];
    unsigned int footprint;         /* 0x1AC */
    unsigned int max_footprint;     /* 0x1B0 */
    unsigned int mflags;            /* 0x1B4 */
    MallocSegment seg;              /* 0x1B8 */
} MallocState;

#define CHUNK_ALIGN_MASK 15
#define PINUSE_BIT 1
#define CINUSE_BIT 2
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)
#define USE_NONCONTIGUOUS_BIT 4
#define TOP_FOOT_SIZE 0x38

#define pad_request(req) (((req) + 4 + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define mem2chunk(mem) ((MallocChunk *)((char *)(mem) - 8))
#define align_offset(A) \
    ((((unsigned int)(A) & CHUNK_ALIGN_MASK) == 0) ? 0 : \
     ((16 - ((unsigned int)(A) & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK))
#define align_as_chunk(A) ((MallocChunk *)((A) + align_offset(chunk2mem(A))))
#define next_chunk(p) ((MallocChunk *)((char *)(p) + chunksize(p)))

static __inline__ unsigned int chunksize(const MallocChunk *p)
{
    return p->head & ~INUSE_BITS;
}

extern void *memset(void *dst, int value, u32 size);
extern void func_FE_0A9F08(MallocState *m);
extern void func_FE_0A9EB0(MallocState *m, MallocChunk *p, unsigned int psize);

MallocState *func_FE_0AB858(char *tbase, unsigned int tsize)
{
    unsigned int msize = pad_request(sizeof(MallocState));
    MallocChunk *mn;
    MallocChunk *msp = align_as_chunk(tbase);
    MallocState *m = (MallocState *)chunk2mem(msp);

    memset(m, 0, msize);
    msp->head = msize | PINUSE_BIT | CINUSE_BIT;
    m->seg.base = m->least_addr = tbase;
    m->seg.size = m->footprint = m->max_footprint = tsize;
    m->magic = D_FE_00248488.magic;
    m->mflags = D_FE_00248488.default_mflags;
    m->mflags |= USE_NONCONTIGUOUS_BIT;
    func_FE_0A9F08(m);
    mn = next_chunk(mem2chunk(m));
    func_FE_0A9EB0(m, mn, (unsigned int)((tbase + tsize) - (char *)mn) - TOP_FOOT_SIZE);
    return m;
}
