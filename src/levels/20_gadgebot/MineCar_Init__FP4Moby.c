/* MineCar_Init__FP4Moby -- 1188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the mine car's wheel, switches and track, puts the car on the track point of
 * the last checkpoint reached and enters it in the dynamic world grid.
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

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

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
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    struct MineCarParams *params;   /* 0x54 */
    struct MineCarState *state;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    int *data;                      /* 0x0C */
} CurvePoint;

typedef struct Curve {
    char pad_00[4];
    CurvePoint *points;             /* 0x04 */
    char pad_08[0xC];
    unsigned short numPoints;       /* 0x14 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct MineCarParams {
    MobyLink wheel;                 /* 0x00 */
    MobyLink field_04[2];           /* 0x04 */
    CurveLink track;                /* 0x0C */
    MobyLink field_10[2];           /* 0x10 */
    unsigned char checkpoints[2];   /* 0x18 */
    unsigned char checkpointPoints[2]; /* 0x1A */
    unsigned char firstPoint;       /* 0x1C */
} MineCarParams;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct MineCarState {
    WorldGridTransientLink link;    /* 0x00 */
    int point;                      /* 0x18 */
    int field_1C;                   /* 0x1C */
    int field_20;                   /* 0x20 */
    int field_24;                   /* 0x24 */
    char pad_28[4];
    int field_2C[2];                /* 0x2C */
    int field_34;                   /* 0x34 */
    unsigned int field_38;          /* 0x38 */
    unsigned int field_3C;          /* 0x3C */
} MineCarState;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct GlobalVars {
    char pad_0000[0xF754];
    unsigned char checkpoint;       /* 0xF754 */
    unsigned char hasCheckpoint;    /* 0xF755 */
} GlobalVars;

typedef struct GlobalVarsPointer {
    GlobalVars *vars;
} GlobalVarsPointer;

typedef struct MineCarShared {
    unsigned int value;
} MineCarShared;

extern GlobalVarsPointer pGV;
extern MineCarShared D_L20_001F0510;
extern WorldGrid G_dynaGrid[];

extern float sqrtf(float x);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern int MineCar_CanMove__FP4Mobyb(Moby *self, int forward);
extern void GadgetBotWheel_SetCanMoveFunction__FP4MobyPFP4Mobyb_bT0(
    Moby *wheel, int (*canMove)(Moby *, int), Moby *owner);

static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubtractXZ(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeXZ(VEC4 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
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
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int MineCar_Init__FP4Moby(Moby *self)
{
    MineCarParams *params = self->params;
    MineCarState *state = self->state;
    int reached;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->wheel, 0))
        return 0;
    CopyMatrix(&params->wheel.moby->matrix, &self->matrix);

    {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->field_04[i], 0))
                return 0;
            if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->field_10[i], 0))
                return 0;
            state->field_2C[i] = 0;
        }
    }

    if (!MOBY_InitCurveLink__FP9CurveLink(&params->track))
        return 0;
    {
        unsigned int i;

        for (i = 0; i < params->track.curve->numPoints; i++) {
            int *data = params->track.curve->points[i].data;

            if (data != 0)
                *data = 0;
        }
    }

    state->point = 0;
    reached = -1;
    if (pGV.vars->hasCheckpoint) {
        unsigned char checkpoint = pGV.vars->checkpoint;
        unsigned int i;

        for (i = 0; i < 2; i++) {
            unsigned char needed = params->checkpoints[i];

            if (checkpoint >= needed && needed >= reached)
                reached = i;
        }
    }

    if (reached != -1) {
        state->point = params->checkpointPoints[reached];
        if (state->point == 0) {
            Copy3(&self->matrix.pos, &params->track.curve->points[0].pos);
            SubtractXZ(&self->matrix.forward, &params->track.curve->points[1].pos,
                       (const VEC3 *)&self->matrix.pos);
        } else {
            Copy3(&self->matrix.pos, &params->track.curve->points[state->point].pos);
            SubtractXZ(&self->matrix.forward, (const VEC3 *)&self->matrix.pos,
                       &params->track.curve->points[state->point - 1].pos);
        }
        NormalizeXZ(&self->matrix.forward);
        self->matrix.right.x = self->matrix.forward.z;
        self->matrix.right.z = -self->matrix.forward.x;
    } else {
        state->point = params->firstPoint;
    }

    state->field_1C = 0;
    state->field_20 = 0;
    state->field_24 = 0;
    state->field_38 = D_L20_001F0510.value;
    state->field_3C = D_L20_001F0510.value;
    state->field_34 = 0;
    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self));
    GadgetBotWheel_SetCanMoveFunction__FP4MobyPFP4Mobyb_bT0(params->wheel.moby, MineCar_CanMove__FP4Mobyb, self);
    return 1;
}
