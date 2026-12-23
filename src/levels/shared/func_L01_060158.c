/* func_L01_060158 -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds where the next particles of a group would go without reserving them: stores the
 * number of free places in that batch and returns the first one.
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
    struct PAR_Group *outerPrevious;        /* 0x08 */
    struct PAR_Group *outerNext;    /* 0x0C */
    unsigned short unit;            /* 0x10 */
    unsigned char kind;             /* 0x12 */
    unsigned char lastSlot;         /* 0x13 */
} PAR_Group;

typedef struct PAR_Unit {
    char pad_00[8];
    unsigned short size;            /* 0x08 */
} PAR_Unit;

typedef struct PAR_Link {
    struct PAR_Link *previous;      /* 0x00 */
    struct PAR_Link *next;          /* 0x04 */
} PAR_Link;

typedef struct PAR_PooledUnits {
    int field_00;                   /* 0x00 */
    PAR_Link open;                  /* 0x04 */
    char pad_0C[8];
} PAR_PooledUnits;

typedef struct PAR_Pools {
    PAR_Batch *free;                /* 0x00 */
    char pad_04[8];
    PAR_PooledUnits small;          /* 0x0C */
    PAR_PooledUnits large;          /* 0x20 */
} PAR_Pools;

extern PAR_Pools D_L01_003223D0;

static __inline__ unsigned char HasPage(void)
{
    return D_L01_003223D0.free != 0;
}

static __inline__ unsigned char HasSmall(PAR_PooledUnits *self)
{
    unsigned char has = 0;

    if (self->open.next != &self->open || HasPage())
        has = 1;
    return has;
}

static __inline__ unsigned char HasLarge(PAR_PooledUnits *self)
{
    unsigned char has = 0;

    if (self->open.next != &self->open || HasSmall(&D_L01_003223D0.small))
        has = 1;
    return has;
}

static __inline__ unsigned char HasBatch(unsigned char kind)
{
    switch (kind) {
    case 0:
        return HasPage();
    case 1:
        return HasSmall(&D_L01_003223D0.small);
    case 2:
        return HasLarge(&D_L01_003223D0.large);
    }
    return 0;
}

char *func_L01_060158(int *room, PAR_Group *group, PAR_Unit *unit)
{
    int capacity = group->lastSlot + 1;
    PAR_Batch *batch = group->previous;
    int size = unit->size;
    unsigned char kind = group->kind;
    int first = batch->first;
    int count = batch->count;
    int used;
    char *particles;

    if (batch == (PAR_Batch *)group || first + count == capacity) {
        if (!HasBatch(kind)) {
            *room = 0;
            return 0;
        }
        batch = D_L01_003223D0.free;
        first = 0;
        count = 0;
    }
    used = first + count;
    particles = batch->particles + size * used;
    *room = capacity - used;
    return particles;
}
