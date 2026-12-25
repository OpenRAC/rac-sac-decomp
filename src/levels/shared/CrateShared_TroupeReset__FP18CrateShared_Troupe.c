/* CrateShared_TroupeReset__FP18CrateShared_Troupe -- 580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts every crate of a troupe back: clears the slots of the draw list, resets the
 * state of each crate, and adds the crates that stay in place to the grid of
 * dynamic objects with a box around their collision.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct WorldGrid {
    char pad_00[4];
} WorldGrid;

typedef struct Moby Moby;
typedef struct CrateShared_Troupe CrateShared_Troupe;

typedef struct CrateContent {
    unsigned short below;               /* 0x00 */
    unsigned char mode;                 /* 0x02 */
    unsigned char cells;                /* 0x03 */
    Moby *moby;                         /* 0x04 */
} CrateContent;

struct Moby {
    VEC4 axisX;                         /* 0x00 */
    VEC4 axisY;                         /* 0x10 */
    VEC4 axisZ;                         /* 0x20 */
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x14];
    CrateShared_Troupe *troupe;         /* 0x50 */
    char pad_54[4];
    CrateContent *content;              /* 0x58 */
    char pad_5C[8];
    int flags;                 /* 0x64 */
    char pad_68[0x10];
    unsigned char bits;                 /* 0x78 */
    char pad_79[7];
};

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                        /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                       /* 0x3C */
    char pad_40[8];
    unsigned char numSlots;             /* 0x48 */
} MobyType;

typedef struct CrateSlot {
    char pad_00[0x18];
    int count;                          /* 0x18 */
    char pad_1C[4];
} CrateSlot;

struct CrateShared_Troupe {
    char pad_00[4];
    MobyType *type;                     /* 0x04 */
    CrateSlot *slots;                   /* 0x08 */
    char pad_0C[0x2C];
    int field_38;                       /* 0x38 */
    char pad_3C[4];
    int field_40;                       /* 0x40 */
};

typedef struct CrateShared {
    char pad_00[0x10];
    unsigned char field_10;             /* 0x10 */
    unsigned char field_11;             /* 0x11 */
    int field_14;                       /* 0x14 */
} CrateShared;

extern const VEC3 G_CrateCollScale;
extern WorldGrid G_dynaGrid[];
extern CrateShared g_crateShared;
extern int LEVEL_CheckDontRespawnMoby__FP4Moby(Moby *moby);
extern void func_L01_1189B8(Moby *moby);

extern void GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(VEC3 *out, const VEC3 *size, const VEC3 *x, const VEC3 *y,
    const VEC3 *z);

extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid,
    CrateContent *entry, const VEC3 *min, const VEC3 *max, int attributes);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, const VEC3 *dir, float scale)
{
    out->x = v->x + dir->x * scale;
    out->y = v->y + dir->y * scale;
    out->z = v->z + dir->z * scale;
}

void CrateShared_TroupeReset__FP18CrateShared_Troupe(CrateShared_Troupe *troupe)
{
    MobyType *type = troupe->type;
    Moby *mobys = type->mobys;
    int numMobys = type->numMobys;
    CrateSlot *slot = troupe->slots;
    CrateSlot *lastSlot = slot + type->numSlots;
    Moby *moby;
    Moby *end;
    Moby *crate;
    Moby *last;

    for (; slot != lastSlot; slot++)
        slot->count = 0;
    for (moby = mobys, end = moby + numMobys; moby != end; moby++) {
        CrateContent *content;

        if (LEVEL_CheckDontRespawnMoby__FP4Moby(moby)) {
            moby->flags &= ~1;
            moby->flags &= ~6;
            moby->flags |= 0x20;
        }
        moby->troupe = troupe;
        moby->flags |= 0x10000;
        moby->flags |= 0x8000;
        func_L01_1189B8(moby);
        content = moby->content;
        content->moby = moby;
        content->mode = 2;
        content->below = 0xFFFF;
    }
    for (crate = mobys, last = crate + numMobys; crate != last; crate++) {
        /* A crate that is there, does not move and takes part in collisions. */
        if ((((crate->flags & 0x2F) ^ 1) | (crate->bits & 0x18)) == 0) {
            CrateContent *content;
            VEC3 min;
            VEC3 max;
            VEC3 extent;
            VEC3 center;

            GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(&extent, &G_CrateCollScale, (const VEC3 *)&crate->axisX,
                (const VEC3 *)&crate->axisY, (const VEC3 *)&crate->axisZ);
            AddScaled(&center, &crate->pos, (const VEC3 *)&crate->axisY, -0.5f);
            Subtract(&min, &center, &extent);
            Add(&max, &center, &extent);
            content = crate->content;
            content->cells = 0;
            WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(G_dynaGrid, content, &min, &max,
                0x181);
        }
    }
    troupe->field_38 = -1;
    troupe->field_40 = 0;
    g_crateShared.field_11 = 0;
    g_crateShared.field_14 = 0;
    g_crateShared.field_10 = 1;
}
