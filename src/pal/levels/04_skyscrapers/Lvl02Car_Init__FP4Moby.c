/* Lvl02Car_Init__FP4Moby -- 752 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets a flying car up: enters it in the dynamic world grid, gives it a random
 * drift and its springs, and adds it to the enemy wave it is linked to.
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
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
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
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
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

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct SpringCoef {
    float value[4];                 /* 0x00 */
} SpringCoef;

typedef struct CarState {
    WorldGridTransientLink link;    /* 0x00 */
    char pad_18[0x10];
    int field_28;                   /* 0x28 */
    int field_2C;                   /* 0x2C */
    SpringCoef driftSpring;         /* 0x30 */
    VEC2 drift;                     /* 0x40 */
    VEC2 driftSpeed;                /* 0x48 */
    SpringCoef heightSpring;        /* 0x50 */
    float height;                   /* 0x60 */
    float heightSpeed;              /* 0x64 */
    VEC3 home;                      /* 0x68 */
    int field_74;                   /* 0x74 */
    unsigned char field_78;         /* 0x78 */
} CarState;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} EnemyWaveState;

typedef struct GlobalVars {
    char pad_0000[0xF754];
    unsigned char field_F754;       /* 0xF754 */
    unsigned char field_F755;       /* 0xF755 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *vars;               /* 0x00 */
} GlobalVarsRef;

extern GlobalVarsRef pGV;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoef *spring, float stiffness,
                                                          float damping, float step);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*callback)(Moby *));

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float RandomFloat(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ void SetVector2(VEC2 *out, float x, float y)
{
    out->x = x;
    out->y = y;
}

static __inline__ void SetDirection(VEC2 *out, float angle)
{
    out->x = cosf(angle);
    out->y = sinf(angle);
}

static __inline__ void ScaleVector2(VEC2 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
}

int Lvl02Car_Init__FP4Moby(Moby *self)
{
    CarState *state = self->state;
    MobyLink *wave = self->params;

    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self));
    state->field_78 = 0;
    state->field_28 = 0;
    state->field_2C = 0;
    CopyVector(&state->home, &self->matrix.pos);
    SetDirection(&state->drift, RandomFloat() * 2.0f * 3.14159274f);
    ScaleVector2(&state->drift, 0.2f);
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(&state->driftSpring, 0.5f, 0.0f, 1.0f / 25.0f);
    SetVector2(&state->driftSpeed, 0.0f, 0.0f);
    state->height = 0.1f;
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(&state->heightSpring, 2.0f, 0.0f, 1.0f / 25.0f);
    state->heightSpeed = 0.0f;
    if (pGV.vars->field_F755 && pGV.vars->field_F754 && self->mode == 4) {
        self->mode = 0;
    }
    if (self->mode == 4) {
        if (MOBY_InitMobyLink__FP8MobyLinkb(wave, 0)) {
            if (((EnemyWaveState *)wave->moby->state)->count < 12) {
                EnemyWave_Add__FP4MobyT0PFP4Moby_v(wave->moby, self, 0);
            }
        }
        self->matrix.pos.y -= 10.0f;
        self->target = 0;
    } else {
        self->drawDistance = 30;
    }
    state->field_74 = 0;
    return 1;
}
