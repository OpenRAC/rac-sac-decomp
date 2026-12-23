/* Amoeboid_Moved__FP4Moby -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Snaps the amoeboid to a valid navigation position, then moves its link to the
 * dynamic grid that fits its collision box, or unlinks it when it has no box.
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

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[8];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;                   /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                     /* 0x0E */
    unsigned char grid;                     /* 0x0F */
    const Moby *owner;                      /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct AmoeboidParams {
    char pad_00[0x54];
    Moby *unk_54;                           /* 0x54 */
} AmoeboidParams;

typedef struct AmoeboidState {
    char pad_00[8];
    WorldGridTransientLink link;            /* 0x08 */
    char pad_20[0x70];
    unsigned char unk_90;                   /* 0x90 */
} AmoeboidState;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    AmoeboidParams *params;                 /* 0x54 */
    AmoeboidState *state;                   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid,
    WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const void *nav, VEC4 *pos, unsigned char *moved,
    unsigned int flags);

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes, int index)
{
    Unlink(link);
    link->grid = index;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[index], link, min, max,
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

void Amoeboid_Moved__FP4Moby(Moby *self)
{
    WorldGridTransientLink *link;
    VEC4 min;
    VEC4 max;
    unsigned int attributes;
    AmoeboidState *state = self->state;
    AmoeboidParams *params = self->params;
    unsigned int navFlags = 4;

    if (state->unk_90 == 0 || (params->unk_54 != 0 && params->unk_54->mode != 0)) {
        navFlags = 5;
    }
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(params, &self->pos, 0, navFlags);
    link = &state->link;
    attributes = GetGridAttributes(self) | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby((VEC3 *)&min, (VEC3 *)&max, link->owner)) {
        AddToGrid(link, (VEC3 *)&min, (VEC3 *)&max, attributes, GetGridIndex((VEC3 *)&min, (VEC3 *)&max));
    } else {
        Unlink(link);
    }
}
