/* func_L01_05FA20 -- 1172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Compacts the batches of a particle group: empty batches go back to the pool of their kind,
 * and a batch that fits behind the previous one is copied there and released. A group that
 * ends up empty leaves the ring of its unit.
 */

typedef struct PAR_Batch {
    struct PAR_Batch *previous;     /* 0x00 */
    struct PAR_Batch *next;         /* 0x04 */
    char *particles;                /* 0x08 */
    unsigned short first;           /* 0x0C */
    unsigned short count;           /* 0x0E */
} PAR_Batch;

typedef struct PAR_Group {
    PAR_Batch *previous;            /* 0x00 */
    PAR_Batch *next;                /* 0x04 */
    struct PAR_Group *outerPrevious; /* 0x08 */
    struct PAR_Group *outerNext;    /* 0x0C */
    unsigned short unit;            /* 0x10 */
    unsigned char kind;             /* 0x12 */
    unsigned char lastSlot;         /* 0x13 */
} PAR_Group;

typedef struct PAR_Unit {
    char pad_00[8];
    unsigned short size;            /* 0x08 */
    char pad_0A[0xA];
    PAR_Group group;                /* 0x14 */
} PAR_Unit;

typedef struct PAR_Pool {
    PAR_Batch *free;                /* 0x00 */
} PAR_Pool;

struct PAR_PooledUnits;
extern PAR_Pool D_L01_003223D0;
extern struct PAR_PooledUnits D_L01_003223DC;
extern struct PAR_PooledUnits D_L01_003223F0;
extern int D_L01_0029C968[];

extern void PAR_UnitDestroy__FPv(void *p);
extern void *memset(void *out, int value, unsigned int size);
extern void FastMemCopy__FPvPCvUi(void *destination, const void *source, unsigned int words);
extern void func_L01_07CDA8(struct PAR_PooledUnits *pool, PAR_Batch *batch);
extern void func_L01_07CF88(struct PAR_PooledUnits *pool, PAR_Batch *batch);

static __inline__ void FreePage(PAR_Batch *batch)
{
    batch->next = D_L01_003223D0.free;
    D_L01_003223D0.free = batch;
    memset(batch->particles, 0, 0x1000);
}

static __inline__ void FreeBatch(unsigned char kind, PAR_Batch *batch)
{
    switch (kind) {
    case 0:
        FreePage(batch);
        break;
    case 1:
        func_L01_07CDA8(&D_L01_003223DC, batch);
        break;
    case 2:
        func_L01_07CF88(&D_L01_003223F0, batch);
        break;
    }
}

static __inline__ void Unlink(PAR_Batch *batch)
{
    batch->previous->next = batch->next;
    batch->next->previous = batch->previous;
}

static __inline__ void CopyWords(int *out, const int *in, int size)
{
    int *end = (int *)((char *)out + size);

    do {
        *out++ = *in++;
    } while (out != end);
}

void func_L01_05FA20(PAR_Unit *self, PAR_Group *group)
{
    unsigned char kind = group->kind;
    PAR_Batch *batch;
    int pageSize;
    int size;
    int room;

    if (kind & 0x80) {
        PAR_Batch *only = group->next;

        if (only->count == 0)
            PAR_UnitDestroy__FPv(only->particles);
        return;
    }
    size = self->size;
    pageSize = D_L01_0029C968[kind];
    room = -1;
    batch = group->next;
    if ((size & 0xF) == 0) {
        while (batch != (PAR_Batch *)group) {
            PAR_Batch *next = batch->next;
            int count = batch->count;

            if (count == 0) {
                Unlink(batch);
                FreeBatch(kind, batch);
            } else {
                int bytes = count * size;

                if (room >= bytes) {
                    PAR_Batch *previous = batch->previous;
                    char *from = batch->particles + batch->first * size;
                    char *to = previous->particles + (previous->first + previous->count) * size;

                    FastMemCopy__FPvPCvUi(to, from, bytes >> 4);
                    previous->count += count;
                    Unlink(batch);
                    FreeBatch(kind, batch);
                    room -= bytes;
                } else {
                    room = pageSize - (batch->first * size + bytes);
                }
            }
            batch = next;
        }
    } else {
        while (batch != (PAR_Batch *)group) {
            PAR_Batch *next = batch->next;
            int count = batch->count;

            if (count == 0) {
                Unlink(batch);
                FreeBatch(kind, batch);
            } else {
                int bytes = count * size;

                if (room >= bytes) {
                    PAR_Batch *previous = batch->previous;

                    CopyWords((int *)(previous->particles + (previous->first + previous->count) * size),
                              (int *)(batch->particles + batch->first * size), bytes);
                    previous->count += count;
                    Unlink(batch);
                    FreeBatch(kind, batch);
                    room -= bytes;
                } else {
                    room = pageSize - (batch->first * size + bytes);
                }
            }
            batch = next;
        }
    }
    if (group->next == (PAR_Batch *)group && group != &self->group) {
        group->outerPrevious->outerNext = group->outerNext;
        group->outerNext->outerPrevious = group->outerPrevious;
        group->outerPrevious = group;
        group->outerNext = group;
    }
}
