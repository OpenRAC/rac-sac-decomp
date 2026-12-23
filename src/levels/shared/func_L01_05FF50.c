/* func_L01_05FF50 -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reserves up to the wanted number of particles at the end of a group, adding a batch when
 * the last one is full. Stores the number reserved and returns the first particle.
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
extern PAR_Batch *func_L01_07CCB0(PAR_PooledUnits *pool);
extern PAR_Batch *func_L01_07CEA0(PAR_PooledUnits *pool);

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

static __inline__ PAR_Batch *TakePage(void)
{
    PAR_Batch *batch = D_L01_003223D0.free;

    D_L01_003223D0.free = batch->next;
    return batch;
}

static __inline__ PAR_Batch *TakeBatch(unsigned char kind)
{
    PAR_Batch *batch;

    switch (kind) {
    case 0:
        batch = TakePage();
        break;
    case 1:
        batch = func_L01_07CCB0(&D_L01_003223D0.small);
        break;
    case 2:
        batch = func_L01_07CEA0(&D_L01_003223D0.large);
        break;
    }
    return batch;
}

static __inline__ void InsertAfter(PAR_Batch *batch, PAR_Batch *where)
{
    batch->previous = where;
    batch->next = where->next;
    where->next->previous = batch;
    where->next = batch;
}

/* Adds a batch of the given kind at the end of the group. */
static __inline__ PAR_Batch *AppendBatch(PAR_Group *group, unsigned char kind)
{
    PAR_Batch *last = group->previous;
    PAR_Batch *batch = TakeBatch(kind);

    InsertAfter(batch, last);
    return batch;
}

char *func_L01_05FF50(int *reserved, PAR_Group *group, PAR_Unit *unit, int wanted)
{
    int capacity = group->lastSlot + 1;
    PAR_Batch *batch = group->previous;
    int size = unit->size;
    unsigned char kind = group->kind;
    int used;
    int room;
    char *particles;

    if (batch == (PAR_Batch *)group || batch->first + batch->count == capacity) {
        if (!HasBatch(kind)) {
            *reserved = 0;
            return 0;
        }
        batch = AppendBatch(group, kind);
        batch->first = 0;
        batch->count = 0;
    }
    used = batch->first + batch->count;
    room = capacity - used;
    if (wanted < room) {
        batch->count += wanted;
    } else {
        batch->count = capacity - batch->first;
        wanted = room;
    }
    particles = batch->particles + size * used;
    *reserved = wanted;
    return particles;
}
