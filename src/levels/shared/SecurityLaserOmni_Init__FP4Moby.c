/* SecurityLaserOmni_Init__FP4Moby -- 932 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets an omnidirectional security laser up: one beam from its centre to every point
 * of its curve, off when its door is already open, hidden when it is placed
 * invisible, silent, and entered in the dynamic world grid.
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
    char pad_47[5];
    void *object;                   /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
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

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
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
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct SoundHandle {
    unsigned int id;                /* 0x00 */
} SoundHandle;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
    char pad_08[0xC];
    unsigned short pointCount;      /* 0x14 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct SecurityLaserBeam {
    char pad_000[0xC0];
    VEC3 start;                     /* 0x0C0 */
    char pad_0CC[0x48];
    VEC3 direction;                 /* 0x114 */
    char pad_120[0x10];
} SecurityLaserBeam;

typedef struct SecurityLaserOmniParams {
    CurveLink targets;              /* 0x00 */
    unsigned char visible;          /* 0x04 */
} SecurityLaserOmniParams;

typedef struct SecurityLaserOmniState {
    char pad_00[4];
    SecurityLaserBeam *beams;       /* 0x04 */
    int beamCount;                  /* 0x08 */
    WorldGridIntersectResult link;  /* 0x0C */
    unsigned char armed;            /* 0x14 */
    char pad_15[3];
    SoundHandle sound;              /* 0x18 */
} SecurityLaserOmniState;

extern unsigned char g_moby_firstInit;
extern SoundHandle G_invalidSoundHandle;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int GLOBALVARS_IsDoorOpen__FUi(unsigned int door);
extern float sqrtf(float x);

static __inline__ void *Allocate(unsigned int size)
{
    if (size != 0)
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    return 0;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSquared < 9.5367432e-07f)
        return;
    scale = 1.0f / sqrtf(lengthSquared);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

int SecurityLaserOmni_Init__FP4Moby(Moby *self)
{
    SecurityLaserOmniParams *params = self->params;
    SecurityLaserOmniState *state = self->state;

    if (!MOBY_InitCurveLink__FP9CurveLink(&params->targets))
        return 0;
    if (g_moby_firstInit) {
        VEC3 centre;
        Curve *curve;
        int i;

        AddScaled(&centre, (VEC3 *)&self->pos, (VEC3 *)&self->forward, 0.15f);
        curve = params->targets.curve;
        state->beamCount = curve->pointCount;
        state->beams = Allocate(state->beamCount * sizeof(SecurityLaserBeam));
        for (i = 0; i < state->beamCount; i++) {
            SecurityLaserBeam *beam = &state->beams[i];

            Copy(&beam->start, &centre);
            Subtract(&beam->direction, (VEC3 *)&curve->points[i], &centre);
            Normalize(&beam->direction);
        }
    }
    state->sound = G_invalidSoundHandle;
    self->mode = 0;
    if (GLOBALVARS_IsDoorOpen__FUi(self->door)) {
        self->phase = 2;
        self->drawFlags = ~4;
        state->armed = 0;
    } else {
        self->phase = 0;
        self->drawFlags = ~1;
        state->armed = 1;
    }
    if (!params->visible)
        self->drawFlags |= 2;
    else
        self->drawFlags &= ~2;
    InitStatic(&state->link, self);
    AddStatic(&state->link, GetCollisionAttributes(self) | 0x10);
    return 1;
}
