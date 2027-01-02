/* DamPowerup_Init__FP4Moby -- 1160 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets a dam powerup up: enters it in the dynamic world grid, starts its
 * bobbing spring, hands it to its enemy wave and throws it from its start
 * towards the landing point.
 * Adapted from rac-sac-decomp src/levels/shared/ArenaWeight_Init__FP4Moby.c.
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
    VEC4 above;                     /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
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

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct SpringCoef {
    float coef[4];                  /* 0x00 */
} SpringCoef;

typedef struct PowerupState {
    WorldGridTransientLink link;    /* 0x00 */
    char pad_18[0x8C];
    VEC2 scroll[2];                 /* 0xA4 */
    float scrollTime[2];            /* 0xB4 */
    float scrollSpeed[2];           /* 0xBC */
    VEC3 velocity;                  /* 0xC4 */
    VEC3 up;                        /* 0xD0 */
    VEC3 home;                      /* 0xDC */
    float bob;                      /* 0xE8 */
    SpringCoef spring;              /* 0xEC */
    float age;                      /* 0xFC */
    float delay;                    /* 0x100 */
    unsigned char landed;           /* 0x104 */
    unsigned char kind;             /* 0x105 */
} PowerupState;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct PowerupParams {
    MobyLink wave;                  /* 0x00 */
} PowerupParams;

typedef struct WaveState {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} WaveState;

typedef struct Range {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} Range;

typedef struct PowerupForm {
    unsigned char kind;             /* 0x00 */
    char pad_01[3];
} PowerupForm;

typedef void (*SpawnFn)(Moby *moby);

#define FRAME_TIME (1.0f / 25.0f)
#define FLIGHT_TIME 1.25f
#define GRAVITY -15.8f

extern VEC3 g_zeroVec3;
extern const VEC3 G_UpVector;
extern VEC3 D_L27_00242A30;
extern Range D_L27_00242A40;
extern PowerupForm D_L27_003424C8[];

extern int rand(void);
extern float sqrtf(float x);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoef *spring, float stiffness,
                                                         float damping, float step);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *member, SpawnFn spawn);
extern void DamPowerup_SpawnInWave__FP4Moby(Moby *self);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetFlat(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ float RandomInRange(const Range *range)
{
    float min = range->min;
    float size = range->max - min;

    return min + size * (rand() * 4.6566129e-10f);
}

/* Queues a moby in its wave, or spawns it at once when it has none. */
static __inline__ void JoinWave(MobyLink *link, Moby *self, SpawnFn spawn)
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        Moby *wave = link->moby;

        if (((WaveState *)wave->state)->count < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(wave, self, spawn);
    } else if (spawn != 0) {
        spawn(self);
    }
}

static __inline__ void SubtractFlat(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void ScaleFlat(VEC3 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

/* Normalizes the horizontal part and returns its former length. */
static __inline__ float NormalizeFlat(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.5367432e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

/* Moves the powerup to its launch point and aims it at the place it stood on. */
static __inline__ void ThrowFrom(Moby *self, PowerupState *state, const VEC3 *from)
{
    VEC3 target;
    float speed;

    CopyVec3(&target, &self->pos);
    CopyVec3(&self->pos, from);
    state->velocity.y = (target.y - self->pos.y - 0.5f * GRAVITY * FLIGHT_TIME * FLIGHT_TIME) / FLIGHT_TIME * FRAME_TIME;
    SubtractFlat(&state->velocity, &target, &self->pos);
    speed = NormalizeFlat(&state->velocity) / FLIGHT_TIME * FRAME_TIME;
    ScaleFlat(&state->velocity, speed);
}

int DamPowerup_Init__FP4Moby(Moby *self)
{
    PowerupParams *params = self->params;
    PowerupState *state = self->state;
    unsigned int i;

    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self) | 0x1010);
    CopyVec3(&state->home, &self->pos);
    for (i = 0; i < 2; i++) {
        SetFlat(&state->scroll[i], &g_zeroVec3);
        state->scrollTime[i] = 0.0f;
        state->scrollSpeed[i] = RandomInRange(&D_L27_00242A40);
    }
    state->age = 0.0f;
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(&state->spring, 25.0f, 3.5f, FRAME_TIME);
    state->bob = 0.0f;
    CopyVec3(&state->up, &G_UpVector);
    state->landed = 0;
    JoinWave(&params->wave, self, DamPowerup_SpawnInWave__FP4Moby);
    self->target = 0;

    ThrowFrom(self, state, &D_L27_00242A30);
    state->delay = 2.0f;
    state->kind = D_L27_003424C8[self->form].kind;
    return 1;
}
