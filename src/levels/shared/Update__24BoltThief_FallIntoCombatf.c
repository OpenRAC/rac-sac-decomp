/* Update__24BoltThief_FallIntoCombatf -- 912 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the bolt thief into the fight: after a delay it joins the enemy
 * controller and the dynamic world grid, falls faster and faster until the ray
 * below meets the ground, and is ready once the landing animation is over.
 *
 * The first phase runs on into the second whether or not the delay is over, so the
 * phase 2 it stores is soon replaced by 3; the original code has the same flow and
 * both stores.
 *
 * Adapted from rac-sac-decomp src/levels/shared/BoltThief_Spawn__FP4Moby.c.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
} Navigate;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct BoltThiefState {
    float health;                   /* 0x00 */
    char pad_04[4];
    WorldGridTransientLink link;    /* 0x08 */
    char pad_20[0x1C];
    unsigned char enemyIndex;       /* 0x3C */
    char pad_3D[3];
    int field_40;                   /* 0x40 */
} BoltThiefState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *params;               /* 0x54 */
    BoltThiefState *state;          /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
};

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

static __inline__ int HasFlag(unsigned int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, HasFlag(moby->flags, 3));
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

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct FallData {
    float speed;                    /* 0x00 */
    float delay;                    /* 0x04 */
    unsigned char phase;            /* 0x08 */
    unsigned char done;             /* 0x09 */
} FallData;

typedef struct StateMachine {
    char pad_00[0xC];
    FallData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct FallState {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} FallState;

typedef struct CollSurfaceInfo {
    int field_00[8];
} CollSurfaceInfo;

extern int G_levelId;
extern const VEC3 G_UpVector;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
                                                      Navigate *navigate, float radius,
                                                      float height);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category,
    int mask, Moby *filter);
extern void BoltThief_Moved__FP4Moby(Moby *moby);

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner, int kind)
{
    link->owner = owner;
    link->kind = kind;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

void Update__24BoltThief_FallIntoCombatf(FallState *self, float dt)
{
    FallData *fall = self->machine->data;
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->params;
    BoltThiefState *state = moby->state;

    switch (fall->phase) {
    case 0:
        fall->delay -= dt;
        if (fall->delay <= 0.0f) {
            state->health = ENEMYSTATS_GetHealth__FUiUib(0xCAD4AF1, G_levelId,
                                                         GLOBALVARS_IsInReplayMode__Fv());
            state->field_40 = 0;
            fall->phase = 2;
        }
        /* fall through */
    case 2:
        moby->flags &= ~0x20;
        state->enemyIndex = EnemyController_Add__FP4MobyT0P8Navigateff(
            navigate->controller, moby, navigate, 0.75f, 0.75f);
        InitTransient(&state->link, moby, 2);
        AddTransient(&state->link, GetCollisionAttributes(moby) | 0x10);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x16, 0.125f, 0, 1, 0.0f);
        fall->phase = 3;
        break;
    case 3: {
        CollSurfaceInfo surface;
        float distance;

        fall->speed += 0.03f;
        if (fall->speed > 0.3f)
            fall->speed = 0.3f;
        if (MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
                &distance, &surface, &moby->pos, fall->speed, 0x838, 0, moby)) {
            AddScaled(&moby->pos, &G_UpVector, -distance);
            moby->flags &= ~0x400;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x17, 0.125f, 0, 1, 0.0f);
            fall->phase = 4;
        } else {
            AddScaled(&moby->pos, &G_UpVector, -fall->speed);
        }
        BoltThief_Moved__FP4Moby(moby);
        break;
    }
    case 4:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            moby->mode = 2;
            fall->done = 1;
        }
        break;
    }
}
