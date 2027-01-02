/* SecurityLaserSwinging_Init__FP4Moby -- 952 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets a swinging security laser up: its angles become radians, it starts at one end
 * of its swing with its beam laid along its width, and it is entered in the
 * dynamic world grid, off when its door is already open.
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

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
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

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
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

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct SecurityLaserBeam {
    char pad_000[0xC0];
    VEC3 start;                     /* 0x0C0 */
    VEC3 end;                       /* 0x0CC */
    char pad_0D8[0x3C];
} SecurityLaserBeam;

typedef struct SecurityLaserSwingingParams {
    float radius;                   /* 0x00 */
    float speed;                    /* 0x04 */
    float leftAngle;                /* 0x08 */
    float rightAngle;               /* 0x0C */
    float width;                    /* 0x10 */
    float startTime;                /* 0x14 */
    unsigned char reversed;         /* 0x18 */
} SecurityLaserSwingingParams;

typedef struct SecurityLaserSwingingState {
    char pad_000[4];
    SecurityLaserBeam beam;         /* 0x004 */
    WorldGridTransientLink link;    /* 0x118 */
    VEC3 pivot;                     /* 0x130 */
    VEC3 arm;                       /* 0x13C */
    float angle;                    /* 0x148 */
    float startAngle;               /* 0x14C */
    float endAngle;                 /* 0x150 */
    float timeStep;                 /* 0x154 */
    float time;                     /* 0x158 */
    unsigned char returning;        /* 0x15C */
    char pad_15D[3];
    VEC3 up;                        /* 0x160 */
    SoundHandle sound;              /* 0x16C */
} SecurityLaserSwingingState;

extern const VEC3 G_UpVector;
extern SoundHandle G_invalidSoundHandle;

extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void SecurityLaserBeam_InitScorchMoving__FP17SecurityLaserBeam(SecurityLaserBeam *beam);
extern int GLOBALVARS_IsDoorOpen__FUi(unsigned int door);

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ float Saturate(const float *value)
{
    float low = 0.0f;
    float high = 1.0f;

    return *Clamp(value, &low, &high);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

int SecurityLaserSwinging_Init__FP4Moby(Moby *self)
{
    SecurityLaserSwingingParams *params = self->params;
    SecurityLaserSwingingState *state = self->state;
    MATRIX3 rotation;

    params->speed = params->speed * 3.14159274f / 180.0f;
    params->leftAngle = params->leftAngle * 3.14159274f / 180.0f;
    params->rightAngle = params->rightAngle * 3.14159274f / 180.0f;
    Copy(&state->pivot, (VEC3 *)&self->pos);
    if (params->reversed) {
        state->startAngle = params->leftAngle + params->rightAngle;
        state->endAngle = 0.0f;
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->up, params->leftAngle);
        state->returning = 0;
    } else {
        state->startAngle = 0.0f;
        state->endAngle = params->leftAngle + params->rightAngle;
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->up, -params->rightAngle);
        state->returning = 1;
    }
    state->angle = state->startAngle;
    state->time = Saturate(&params->startTime);
    state->timeStep = 1.0f / ((params->leftAngle + params->rightAngle) / params->speed * 25.0f);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&state->arm, &rotation, (VEC3 *)&self->forward);
    AddScaled((VEC3 *)&self->pos, &state->pivot, (VEC3 *)&self->forward, params->radius);
    Copy(&state->beam.start, (VEC3 *)&self->pos);
    Copy(&state->beam.end, (VEC3 *)&self->pos);
    state->beam.end.x += params->width * 0.5f;
    Copy(&state->up, &G_UpVector);
    SecurityLaserBeam_InitScorchMoving__FP17SecurityLaserBeam(&state->beam);
    if (GLOBALVARS_IsDoorOpen__FUi(self->door)) {
        self->mode = 2;
        self->drawFlags = ~4;
    } else {
        self->mode = 0;
        self->drawFlags = ~1;
    }
    state->sound = G_invalidSoundHandle;
    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self));
    return 1;
}
