/* NightWatchmanMobile_Moved__FP4Moby -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clamps the night watchman to the floor, moves its link to the dynamic grid that fits
 * its collision box (or unlinks it when it has no box), then updates its navigation.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/AmoeboidSmall_Moved__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;
typedef struct Navigate Navigate;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;                   /* 0x4B */
} MobyType;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct WorldGridIntersectResult {
    unsigned short index;                   /* 0x00 */
    unsigned char unk_02;
    unsigned char grid;                     /* 0x03 */
    const struct Moby *owner;               /* 0x04 */
} WorldGridIntersectResult;

typedef struct NightWatchmanContent {
    char pad_00[0x2C];
    WorldGridIntersectResult link;          /* 0x2C */
} NightWatchmanContent;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0xF];
    Navigate *params;                       /* 0x54 */
    NightWatchmanContent *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid,
    WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, int attributes);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *navigate, VEC4 *position);

static __inline__ void Unlink(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes, int index)
{
    Unlink(&G_dynaGrid[link->grid], link);
    link->grid = index;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[index], link, min, max,
        attributes);
}

/* Boxes wider than 8 units go to the second grid. */
static __inline__ int GetGridIndex(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->unk_0C != 0 ? 0x80 : 0);
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

void NightWatchmanMobile_Moved__FP4Moby(Moby *self)
{
    WorldGridIntersectResult *link;
    VEC4 min;
    VEC4 max;
    unsigned int attributes;
    NightWatchmanContent *state = self->state;
    Navigate *navigate = self->params;

    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.5f, 0, 1);
    link = &state->link;
    attributes = GetGridAttributes(self) | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby((VEC3 *)&min, (VEC3 *)&max, link->owner)) {
        AddToGrid(link, (VEC3 *)&min, (VEC3 *)&max, attributes, GetGridIndex((VEC3 *)&min, (VEC3 *)&max));
    } else {
        Unlink(&G_dynaGrid[link->grid], link);
    }
    Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(navigate, &self->pos);
}
