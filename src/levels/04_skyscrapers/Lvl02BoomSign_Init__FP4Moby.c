/* Lvl02BoomSign_Init__FP4Moby -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the explosive sign up: checks that it has a trigger and a debris model,
 * enters it in the dynamic world grid and registers it with its enemy wave.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1CellBridge_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct FormModel {
    char pad_00[4];
    void *unk_04;                   /* 0x04 */
} FormModel;

typedef struct MobyForm {
    char pad_00[4];
    void *unk_04;                   /* 0x04 */
    char pad_08[4];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    FormModel *unk_18;              /* 0x18 */
    char pad_1C[0x18];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    unsigned int unk_68;            /* 0x68 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

/* A resting object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct BoomSignParams {
    MobyLink widget;                /* 0x00 */
    MobyLink wave;                  /* 0x04 */
} BoomSignParams;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} EnemyWaveState;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *member, void (*spawned)(Moby *));
extern void Lvl02BoomSign_Explode__FP4Moby(Moby *self);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertLink(WorldGridIntersectResult *link, const VEC3 *min,
                                  const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitLink(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->handle = 0xFFFF;
    link->owner = owner;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

/* Joins the linked wave while it has room; without a wave the member starts at once. */
static __inline__ void JoinWave(MobyLink *wave, Moby *member, void (*spawned)(Moby *))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(wave, 0)) {
        if (((EnemyWaveState *)wave->moby->state)->count < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(wave->moby, member, spawned);
    } else if (spawned != 0) {
        spawned(member);
    }
}

static __inline__ void ClearFlags(Moby *moby, unsigned int mask)
{
    moby->flags &= ~mask;
}

int Lvl02BoomSign_Init__FP4Moby(Moby *self)
{
    BoomSignParams *params = self->params;
    WorldGridIntersectResult *link = self->state;
    MobyForm *form;

    if (params->widget.moby == 0 && params->wave.moby == 0)
        return 0;
    form = &self->type->forms[self->form];
    if (form == 0 || form->unk_04 == 0 || form->unk_18 == 0 || form->unk_18->unk_04 == 0)
        return 0;

    self->flags |= 0x400;
    InitLink(link, self);
    AddLink(link, GetCollisionAttributes(self) | 0x10);
    self->unk_68 = 0xFFFFFFFF;
    self->flags |= 0x40;
    if (params->widget.moby == 0)
        self->flags |= 0x10;
    if (params->wave.moby != 0) {
        JoinWave(&params->wave, self, Lvl02BoomSign_Explode__FP4Moby);
        ClearFlags(self, 0x20);
    }
    return 1;
}
