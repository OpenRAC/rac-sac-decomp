/* GadgetBotElevator_Init__FP4Moby -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the elevator, places its attached moby at a fixed
 * offset from the platform and enters the platform in the dynamic world grid.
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
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    void *trigger;                  /* 0x00 */
} TriggerLink;

typedef struct ElevatorParams {
    float height;                   /* 0x00 */
    MobyLink attached;              /* 0x04 */
    MobyLink link_08;               /* 0x08 */
    MobyLink link_0C;               /* 0x0C */
    TriggerLink trigger_10;         /* 0x10 */
    TriggerLink trigger_14;         /* 0x14 */
} ElevatorParams;

typedef struct ElevatorState {
    WorldGridIntersectResult link;  /* 0x00 */
    float offset;                   /* 0x08 */
    int field_0C;                   /* 0x0C */
} ElevatorState;

extern WorldGrid G_dynaGrid[];
extern VEC3 D_L04_002CCED8;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC4 *min, const VEC4 *max,
    unsigned int attributes);

static __inline__ void MulAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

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
static __inline__ int SelectGrid(const VEC4 *min, const VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC4 *min,
                                    const VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitStatic(WorldGridIntersectResult *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->cell = 0xFFFF;
}

static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC4 min;
    VEC4 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int GadgetBotElevator_Init__FP4Moby(Moby *self)
{
    ElevatorParams *params = self->params;
    ElevatorState *state = self->state;
    Moby *attached;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->attached, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_08, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_0C, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_10);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_14);

    if (params->height < 0.0f) {
        params->height = -params->height;
        state->offset = params->height;
    } else {
        state->offset = 0.0f;
    }

    attached = params->attached.moby;
    if (attached != 0) {
        MulAdd((VEC3 *)&attached->pos, (VEC3 *)&self->pos, (VEC3 *)&self->right, D_L04_002CCED8.x);
        MulAdd((VEC3 *)&attached->pos, (VEC3 *)&attached->pos, (VEC3 *)&self->up, D_L04_002CCED8.y);
        MulAdd((VEC3 *)&attached->pos, (VEC3 *)&attached->pos, (VEC3 *)&self->forward, D_L04_002CCED8.z);
    }

    InitStatic(&state->link, self);
    AddStatic(&state->link, GetCollisionAttributes(self));

    state->field_0C = 0;
    self->drawDistance = 15;
    self->updateDistance = 30;
    self->phase = 0;
    return 1;
}
