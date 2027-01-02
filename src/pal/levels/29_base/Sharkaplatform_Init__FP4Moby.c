/* Sharkaplatform_Init__FP4Moby -- 612 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the platform into the dynamic world grid, starts its animation and gives
 * it a random bobbing motion, then sets up its idle and landing springs.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaWeight_Init__FP4Moby.c.
 */

typedef struct VEC4 {
    float x, y, z, w;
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
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    struct PlatformState *state;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* The platform's entry in the world grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

/* One step of a damped spring, as a 2x2 matrix. */
typedef struct SpringCoef {
    float posFromPos, posFromVel;
    float velFromPos, velFromVel;
} SpringCoef;

typedef struct PlatformState {
    WorldGridTransientLink link;    /* 0x00 */
    float sink;                     /* 0x18 */
    float bobSpeed;                 /* 0x1C */
    float restHeight;               /* 0x20 */
    float bob;                      /* 0x24 */
    SpringCoef idleSpring;          /* 0x28 */
    SpringCoef landSpring;          /* 0x38 */
    int unk_48;                     /* 0x48 */
} PlatformState;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);
extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *moby, unsigned int anim);
extern int rand(void);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoef *spring, float stiffness, float damping, float step);

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    return attributes;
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

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

/* A random number from 0 to 1. */
static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

/* A random number in the given range. */
static __inline__ float RandomRange(float base, float range)
{
    return base + RandomUnit() * range;
}

int Sharkaplatform_Init__FP4Moby(Moby *self)
{
    PlatformState *state = self->state;
    VEC4 min;
    VEC4 max;
    unsigned int attributes;
    float bob;
    float bobSpeed;
    float stiffness;

    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, 0);
    self->timer = 0.0f;
    state->sink = 0.0f;
    state->unk_48 = 0;
    InitTransient(&state->link, self);
    attributes = GetFormAttributes(self) | 0x1400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        InsertTransient(&state->link, &min, &max, attributes, SelectGrid(&min, &max));
    }
    MOBY_SnapMobyAnimRandStart__FP4MobyUi(self, 0);
    bob = RandomRange(0.1f, 0.05f);
    bobSpeed = RandomUnit() * 0.4f;
    stiffness = RandomUnit() * 0.4f + 1.0471976f;
    state->bobSpeed = bobSpeed;
    state->restHeight = self->pos.y + bob;
    state->bob = -bob;
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(&state->idleSpring, stiffness, 0.0f, 1.0f / 25.0f);
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(&state->landSpring, 6.25318f, 0.4f, 1.0f / 25.0f);
    self->updateDistance = 60;
    self->drawDistance = 50;
    return 1;
}
