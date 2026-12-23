/* Lvl02Zapper_Init__FP4Moby -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the zapper in the dynamic world grid, resolves its moby link and puts
 * its emitter at a fixed offset in the zapper's own axes.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    int unk_68;                     /* 0x68 */
    unsigned int color;             /* 0x6C */
    char pad_70[6];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

/* A moby's entry in the dynamic world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ZapperParams {
    MobyLink target;                /* 0x00 */
} ZapperParams;

typedef struct ZapperState {
    int mode;                       /* 0x00 */
    WorldGridIntersectResult entry; /* 0x04 */
    struct Electric_Data *arcs[3];  /* 0x0C */
    VEC3 emitter;                   /* 0x18 */
    char pad_24[0xC];
    int unk_30;                     /* 0x30 */
    unsigned int sound;             /* 0x34 */
} ZapperState;

extern WorldGrid G_dynaGrid[];
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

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

static __inline__ void Insert(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
                              unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitEntry(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddEntry(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        Insert(link, &min, &max, attributes, SelectGrid(&min, &max));
}

extern VEC3 D_L04_002CD808;

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ void TransformPoint(VEC3 *out, const Moby *moby, const VEC3 *offset)
{
    AddScaled(out, (const VEC3 *)&moby->pos, &moby->right, offset->x);
    AddScaled(out, out, &moby->forward, offset->y);
    AddScaled(out, out, &moby->up, offset->z);
}

int Lvl02Zapper_Init__FP4Moby(Moby *self)
{
    ZapperState *state = self->state;
    ZapperParams *params = self->params;
    unsigned int i;

    InitEntry(&state->entry, self);
    state->entry.handle = 0xFFFF;
    AddEntry(&state->entry, GetCollisionAttributes(self) | 0x1010);
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->target, 0))
        return 0;

    self->drawDistance = 15;
    self->updateDistance = 30;
    for (i = 0; i < 3; i++)
        state->arcs[i] = 0;
    TransformPoint(&state->emitter, self, &D_L04_002CD808);
    state->unk_30 = 0;
    state->mode = 0;
    state->sound = 0;
    self->color = 0xFF000000;
    return 1;
}
