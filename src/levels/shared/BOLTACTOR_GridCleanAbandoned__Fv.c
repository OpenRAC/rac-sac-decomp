/* BOLTACTOR_GridCleanAbandoned__Fv -- 952 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs every resting bolt that lies outside the active grid window into its
 * grid cell and removes its actor.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BOLTACTOR_GridRange {
    int x0;                     /* 0x0 */
    int z0;                     /* 0x4 */
    int x1;                     /* 0x8 */
    int z1;                     /* 0xC */
} BOLTACTOR_GridRange;

/* A resting bolt packed into its grid cell. */
typedef struct GridBolt {
    unsigned char x;            /* 0x0 */
    unsigned char z;            /* 0x1 */
    unsigned short y;           /* 0x2 */
    unsigned short onMoby : 1;  /* 0x4 */
    unsigned short form : 3;
    unsigned short next : 12;
} GridBolt;

typedef struct BoltObjectVtbl {
    char pad_00[0x10];
    short delta;                /* 0x10 */
    short index;                /* 0x12 */
    void (*release)(void *self); /* 0x14 */
} BoltObjectVtbl;

typedef struct BoltObject {
    char pad_00[0xC];
    BoltObjectVtbl *vtbl;       /* 0x0C */
} BoltObject;

typedef struct BOLTACTOR_Actor {
    char pad_00[0x10];
    BoltObject *object;         /* 0x10 */
    unsigned short state;       /* 0x14 */
    unsigned short type;        /* 0x16 */
    char pad_18[0x3C - 0x18];
    VEC3 pos;                   /* 0x3C */
    char pad_48[0x50 - 0x48];
    void *parent;               /* 0x50 */
    char pad_54[0x68 - 0x54];
    int cellX;                  /* 0x68 */
    int cellZ;                  /* 0x6C */
    char pad_70[0x9C - 0x70];
} BOLTACTOR_Actor;

typedef struct ActorBlock {
    struct ActorBlock *next;    /* 0x00 */
    char pad_04[8];
    BOLTACTOR_Actor *actors;    /* 0x0C */
    int count;                  /* 0x10 */
} ActorBlock;

typedef struct BoltGlobals {
    char pad_0000[0x3C];
    ActorBlock *blocks;         /* 0x003C */
    char pad_0040[0x2A4 - 0x40];
    unsigned char gridDirty;    /* 0x02A4 */
    char pad_02A5[0x2AC - 0x2A5];
    GridBolt bolts[1024];       /* 0x02AC */
    int freeBolt;               /* 0x1AAC */
    char pad_1AB0[0x1ABC - 0x1AB0];
    VEC3 origin;                /* 0x1ABC */
    VEC3 size;                  /* 0x1AC8 */
    VEC3 packScale;             /* 0x1AD4 */
    VEC3 unpackScale;           /* 0x1AE0 */
    BOLTACTOR_GridRange range;  /* 0x1AEC */
} BoltGlobals;

#define GRID_NONE 0xFFF

extern BoltGlobals g_boltActor;

extern unsigned short *BOLTACTOR_GridGetCell__Fii(int x, int z);

static __inline__ int Clamp(int v, int max)
{
    v = v < max ? v : max;
    if (v < 0)
        v = 0;
    return v;
}

static __inline__ void Pack(GridBolt *bolt, const VEC3 *pos, int form, int onMoby, int x, int z)
{
    int px, py, pz;
    float cellX, cellZ;
    float cellY;

    cellX = g_boltActor.origin.x + x * 16.0f;
    cellZ = g_boltActor.origin.z + z * 16.0f;
    cellY = g_boltActor.origin.y;
    px = (int)((pos->x - cellX) * g_boltActor.packScale.x);
    py = (int)((pos->y - cellY) * g_boltActor.packScale.y);
    pz = (int)((pos->z - cellZ) * g_boltActor.packScale.z);
    bolt->onMoby = onMoby;
    bolt->x = Clamp(px, 0xFF);
    bolt->y = Clamp(py, 0xFFFF);
    bolt->z = Clamp(pz, 0xFF);
    bolt->form = form;
}

static __inline__ void Store(const BOLTACTOR_Actor *actor, int x, int z)
{
    int i = g_boltActor.freeBolt;

    if (i != GRID_NONE) {
        GridBolt *bolt = &g_boltActor.bolts[i];
        unsigned short *cell;

        g_boltActor.freeBolt = bolt->next;
        cell = BOLTACTOR_GridGetCell__Fii(x, z);
        bolt->next = *cell;
        *cell = i;
        Pack(bolt, &actor->pos, actor->type, actor->parent != 0, x, z);
    }
}

static __inline__ void Destroy(BOLTACTOR_Actor *self)
{
    if (self != 0) {
        BoltObject *object = self->object;

        if (object != 0) {
            object->vtbl->release((char *)object + object->vtbl->delta);
            self->object = 0;
        }
    }
}

static __inline__ int IsOutside(int x, int z, int x0, int z0, int x1, int z1)
{
    return (z > z1) | ((x < x0) | (x > x1) | (z < z0));
}

void BOLTACTOR_GridCleanAbandoned__Fv(void)
{
    int x0 = g_boltActor.range.x0;
    int z0 = g_boltActor.range.z0;
    int x1 = g_boltActor.range.x1;
    int z1 = g_boltActor.range.z1;
    ActorBlock *block;

    for (block = g_boltActor.blocks; block != 0; block = block->next) {
        BOLTACTOR_Actor *actor = block->actors;
        BOLTACTOR_Actor *end = actor + block->count;

        while (actor != end) {
            if (actor->state == 2) {
                int x = actor->cellX;
                int z = actor->cellZ;

                if (IsOutside(x, z, x0, z0, x1, z1)) {
                    Store(actor, x, z);
                    Destroy(actor);
                    end--;
                    *actor = *end;
                } else {
                    actor++;
                }
            } else {
                actor++;
            }
        }
        block->count = end - block->actors;
    }
    g_boltActor.gridDirty = 0;
}
