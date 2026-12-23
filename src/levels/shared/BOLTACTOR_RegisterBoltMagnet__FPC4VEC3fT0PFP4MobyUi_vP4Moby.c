/* BOLTACTOR_RegisterBoltMagnet__FPC4VEC3fT0PFP4MobyUi_vP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a point that attracts bolts, with an optional separate destination and
 * the callback for collected bolts. Returns the new number of magnets, or 0 when
 * the table is full.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef struct GridNode {
    unsigned short unk_00;       /* 0x00 */
    unsigned short unk_02;       /* 0x02 */
    unsigned short unk_04 : 4;   /* 0x04 */
    unsigned short next : 12;
} GridNode;

typedef struct BoltActorData {
    SOUND_ASSET_HANDLE sounds[5]; /* 0x000 */
    void *models[3];             /* 0x028 */
    char troupe[0x1C];           /* 0x034 */
    int unk_50;                  /* 0x050 */
    char dispatcher[0x2C];       /* 0x054 */
    unsigned short queue[256];   /* 0x080 */
    int shineSystem;             /* 0x280 */
    int trailSystem;             /* 0x284 */
    unsigned char magnetCount;   /* 0x288 */
    char pad_289[0xF];
    float unk_298;               /* 0x298 */
    float unk_29C;               /* 0x29C */
    float unk_2A0;               /* 0x2A0 */
    char pad_2A4[4];
    unsigned short *cells;       /* 0x2A8 */
    GridNode nodes[1024];        /* 0x2AC */
    int firstFree;               /* 0x1AAC */
    int columns;                 /* 0x1AB0 */
    int rows;                    /* 0x1AB4 */
    int cellCount;               /* 0x1AB8 */
    char pad_1ABC[0x30];
    int minColumn;               /* 0x1AEC */
    int minRow;                  /* 0x1AF0 */
    int maxColumn;               /* 0x1AF4 */
    int maxRow;                  /* 0x1AF8 */
} BoltActorData;

extern BoltActorData g_boltActor;

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef void (*BoltCallback)(Moby *moby, unsigned int value);

typedef struct BoltMagnet {
    VEC3 pos;                    /* 0x00 */
    VEC3 dest;                   /* 0x0C */
    float radius;                /* 0x18 */
    int unk_1C;                  /* 0x1C */
    Moby *moby;                  /* 0x20 */
    BoltCallback callback;       /* 0x24 */
} BoltMagnet;

extern BoltMagnet D_L01_003B1738[];

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int BOLTACTOR_RegisterBoltMagnet__FPC4VEC3fT0PFP4MobyUi_vP4Moby(
    const VEC3 *pos, float radius, const VEC3 *dest, BoltCallback callback, Moby *moby)
{
    BoltMagnet *magnet;

    if (g_boltActor.magnetCount >= 9) {
        return 0;
    }
    magnet = &D_L01_003B1738[g_boltActor.magnetCount];
    CopyVec3(&magnet->pos, pos);
    if (dest != 0) {
        CopyVec3(&magnet->dest, dest);
    } else {
        CopyVec3(&magnet->dest, pos);
    }
    magnet->moby = moby;
    magnet->radius = radius;
    magnet->callback = callback;
    magnet->unk_1C = 0;
    g_boltActor.magnetCount++;
    return g_boltActor.magnetCount;
}
