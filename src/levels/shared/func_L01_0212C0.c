/* func_L01_0212C0 -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the scenery objects that can be hit, ties then shrubs, into the dynamic collision grids. Objects
 * wider than a cell of the coarse grid are left out; small ones go to the fine grid.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/24_treehouse/LEVEL_24_0177C0.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct WorldGridIntersectResult {
    unsigned short id;              /* 0x00 */
    unsigned char type;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    void *object;                   /* 0x04 */
} WorldGridIntersectResult;

typedef struct Tie {
    char pad_00[0x54];
    WorldGridIntersectResult entry; /* 0x54 */
    char pad_5C[5];
    unsigned char flags;            /* 0x61 */
    unsigned char extra;            /* 0x62 */
    char pad_63;
} Tie;

typedef struct Shrub {
    char pad_00[0x48];
    WorldGridIntersectResult entry; /* 0x48 */
    char pad_50;
    unsigned char extra;            /* 0x51 */
    char pad_52;
    unsigned char flags;            /* 0x53 */
} Shrub;

typedef struct TieGroup {
    char pad_00[8];
    int hasCollision;               /* 0x08 */
    int field_0C;
    Tie *ties;                      /* 0x10 */
    unsigned int count;             /* 0x14 */
} TieGroup;

typedef struct ShrubGroup {
    char pad_00[8];
    int hasCollision;               /* 0x08 */
    int field_0C;
    Shrub *shrubs;                  /* 0x10 */
    unsigned int count;             /* 0x14 */
} ShrubGroup;

typedef struct UberBOG {
    char pad_00[0x14];
    ShrubGroup *shrubGroups;        /* 0x14 */
    int numShrubGroups;             /* 0x18 */
    char pad_1C[8];
    TieGroup *tieGroups;            /* 0x24 */
    int numTieGroups;               /* 0x28 */
} UberBOG;

extern UberBOG *G_UberBOG;
extern WorldGrid G_dynaGrid[];
extern float g_dg_coarseGridWidth;
extern int DYNAGRID_Enabled__Fv(void);
extern int TIE_GetCollisionAABB__FP4VEC3T0PC3Tie(VEC3 *min, VEC3 *max, const Tie *tie);
extern int SHRUB_GetCollisionAABB__FP4VEC3T0PC5Shrub(VEC3 *min, VEC3 *max, const Shrub *shrub);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *entry, const VEC3 *min, const VEC3 *max, int flags);

/* Tells whether an object needs the coarse grid. */
static __inline__ int IsLarge(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Insert(WorldGrid *grids, WorldGridIntersectResult *entry, int grid, const VEC3 *min, const VEC3 *max, unsigned int flags)
{
    entry->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&grids[grid], entry, min, max, flags);
}

void func_L01_0212C0(void)
{
    VEC3 min;
    VEC3 tieMax;
    VEC3 shrubMax;

    if (!DYNAGRID_Enabled__Fv()) {
        return;
    }
    {
        TieGroup *group = G_UberBOG->tieGroups;
        TieGroup *end = group + G_UberBOG->numTieGroups;

        for (; group < end; group++) {
            unsigned char *object = (unsigned char *)group->ties;
            unsigned int i;

            for (i = 0; i < group->count; i++) {
                WorldGridIntersectResult *entry = &((Tie *)object)->entry;

                entry->type = 3;
                entry->object = object;
                entry->id = 0xFFFF;
                if (group->hasCollision && !(((Tie *)object)->flags & 0x40) && TIE_GetCollisionAABB__FP4VEC3T0PC3Tie(&min, &tieMax, (Tie *)object)) {
                    float width = tieMax.x - min.x;
                    float depth = tieMax.z - min.z;

                    if (!(width > g_dg_coarseGridWidth) && !(depth > g_dg_coarseGridWidth)) {
                        int grid = IsLarge(width, depth);
                        unsigned int flags = 2;

                        flags |= 0x4200;
                        flags |= (~((Tie *)object)->flags & 1) << 5;
                        Insert(G_dynaGrid, entry, grid, &min, &tieMax, flags);
                    }
                }
                object += sizeof(Tie) + ((Tie *)object)->extra * 8;
            }
        }
    }
    {
        ShrubGroup *group = G_UberBOG->shrubGroups;
        ShrubGroup *end = group + G_UberBOG->numShrubGroups;

        for (; group < end; group++) {
            unsigned char *object = (unsigned char *)group->shrubs;
            unsigned int i;

            for (i = 0; i < group->count; i++) {
                WorldGridIntersectResult *entry = &((Shrub *)object)->entry;

                entry->type = 4;
                entry->object = object;
                entry->id = 0xFFFF;
                if (group->hasCollision && !(((Shrub *)object)->flags & 4) && SHRUB_GetCollisionAABB__FP4VEC3T0PC5Shrub(&min, &shrubMax, (Shrub *)object)) {
                    float width = shrubMax.x - min.x;
                    float depth = shrubMax.z - min.z;

                    if (!(width > g_dg_coarseGridWidth) && !(depth > g_dg_coarseGridWidth)) {
                        int grid = IsLarge(width, depth);
                        unsigned int flags = 4;

                        flags |= 0x4200;
                        flags |= (~((Shrub *)object)->flags & 1) << 5;
                        Insert(G_dynaGrid, entry, grid, &min, &shrubMax, flags);
                    }
                }
                object += sizeof(Shrub) + ((Shrub *)object)->extra * 8;
            }
        }
    }
}
