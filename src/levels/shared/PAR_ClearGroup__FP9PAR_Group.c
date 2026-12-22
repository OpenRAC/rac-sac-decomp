/* PAR_ClearGroup__FP9PAR_Group -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties a particle group: it leaves the ring of its unit, and its batches of particles
 * go back to the pool of their kind.
 */

typedef struct PAR_Batch {
    struct PAR_Batch *previous;     /* 0x00 */
    struct PAR_Batch *next;         /* 0x04 */
    void *particles;                /* 0x08 */
} PAR_Batch;

typedef struct PAR_Group {
    PAR_Batch *previous;            /* 0x00 */
    PAR_Batch *next;                /* 0x04 */
    struct PAR_Group *outerPrevious;        /* 0x08 */
    struct PAR_Group *outerNext;    /* 0x0C */
    unsigned short unit;            /* 0x10 */
    unsigned char kind;             /* 0x12 */
} PAR_Group;

typedef struct PAR_Pool {
    PAR_Batch *free;                /* 0x00 */
} PAR_Pool;

struct PAR_PooledUnits;
extern PAR_Pool D_L01_003223D0;
extern struct PAR_PooledUnits D_L01_003223DC;
extern struct PAR_PooledUnits D_L01_003223F0;
extern void *memset(void *out, int value, unsigned int size);
extern void func_L01_07CDA8(struct PAR_PooledUnits *pool, PAR_Batch *batch);
extern void func_L01_07CF88(struct PAR_PooledUnits *pool, PAR_Batch *batch);

static __inline__ void FreePage(PAR_Batch *batch)
{
    batch->next = D_L01_003223D0.free;
    D_L01_003223D0.free = batch;
    memset(batch->particles, 0, 0x1000);
}

void PAR_ClearGroup__FP9PAR_Group(PAR_Group *group)
{
    unsigned char kind;

    if (group->next == (PAR_Batch *)group)
        return;
    group->outerPrevious->outerNext = group->outerNext;
    group->outerNext->outerPrevious = group->outerPrevious;
    group->outerPrevious = group;
    group->outerNext = group;
    kind = group->kind;
    while (group->next != (PAR_Batch *)group) {
        PAR_Batch *batch = group->next;

        batch->previous->next = batch->next;
        batch->next->previous = batch->previous;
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
}
