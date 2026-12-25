/* KlunkKingpin_CircleStrafe__FP4MobyP4VEC3 -- 820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the Kingpin suit towards the given place, around the player while it is
 * active, or back home otherwise; then plays the matching walk and renews its
 * entry in the world grid.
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

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const struct Moby *owner;                   /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* Circling around the player: how far, which way and for how long. */
typedef struct FinalBossCircleStrafe {
    float radius;                   /* 0x00 */
    int timer;                      /* 0x04 */
    unsigned char clockwise;        /* 0x08 */
    int duration;                   /* 0x0C */
} FinalBossCircleStrafe;

typedef struct FinalBossCircleStrafeConfig {
    int unk_00;                     /* 0x00 */
    int minDuration;                /* 0x04 */
    int maxDuration;                /* 0x08 */
    float minRadius;                /* 0x0C */
    float maxRadius;                /* 0x10 */
} FinalBossCircleStrafeConfig;

typedef struct FinalBossMovementConfig FinalBossMovementConfig;

typedef struct FinalBossMovement {
    char pad_00[0x4C];
} FinalBossMovement;

typedef struct StateMachine {
    char pad_00[0x14];
    int anim;                       /* 0x14 */
} StateMachine;

/* The navigation data comes first, the links of the suit follow it. */
typedef struct Navigate {
    char pad_00[0x18];
    struct Moby *triggers;          /* 0x18 */
    char pad_1C[0x20];
    struct Moby *home;              /* 0x3C */
} Navigate;

typedef struct KingpinState {
    char pad_00[0x44];
    StateMachine machine;           /* 0x44 */
    FinalBossMovement movement;     /* 0x5C */
    FinalBossCircleStrafe strafe;   /* 0xA8 */
    WorldGridTransientLink link;    /* 0xB8 */
    char pad_D0[4];
    unsigned char active;           /* 0xD4 */
    char pad_D5[7];
    unsigned char inChamber;        /* 0xDC */
} KingpinState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    Navigate *params;               /* 0x54 */
    KingpinState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern const FinalBossCircleStrafeConfig D_L30_00298D08;
extern const FinalBossMovementConfig D_L30_0025D9C0;

extern float sqrtf(float x);
extern void FinalBossCircleStrafe_UpdateTargetPos__FP21FinalBossCircleStrafeP4MobyP4VEC3PC27FinalBossCircleStrafeConfig(
    FinalBossCircleStrafe *self, Moby *moby, VEC3 *target,
    const FinalBossCircleStrafeConfig *config);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *triggers, VEC4 *pos);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos,
                                                      int now);
extern unsigned int FinalBossMovement_Update__FP17FinalBossMovementP4MobyP8NavigateUiPC23FinalBossMovementConfig(
    FinalBossMovement *self, Moby *moby, Navigate *navigate, unsigned int anim,
    const FinalBossMovementConfig *config);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float DistanceXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

static __inline__ void PlayAnim(Moby *self, int anim, float blend)
{
    self->state->machine.anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, blend, 0, 1, 0.0f);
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

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    UnlinkTransient(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

/* Moves the entry to the cells that the owner's collision box now covers. */
static __inline__ void UpdateTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        UnlinkTransient(link);
}

void KlunkKingpin_CircleStrafe__FP4MobyP4VEC3(Moby *self, VEC3 *target)
{
    Navigate *navigate = self->params;
    KingpinState *state = self->state;
    VEC3 pos;
    int anim;
    int newAnim;

    if (target != 0) {
        Copy(&pos, target);
    } else if (state->active) {
        VEC4 clamped;

        FinalBossCircleStrafe_UpdateTargetPos__FP21FinalBossCircleStrafeP4MobyP4VEC3PC27FinalBossCircleStrafeConfig(
            &state->strafe, self, &pos, &D_L30_00298D08);
        Copy((VEC3 *)&clamped, &pos);
        if (TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(navigate->triggers, &clamped))
            Copy(&pos, (VEC3 *)&clamped);
    } else if (!state->inChamber) {
        Copy(&pos, &navigate->home->pos);
        if (DistanceXZ(&self->pos, &pos) < 1.0f) {
            if (state->machine.anim != 9)
                PlayAnim(self, 9, 0.125f);
            return;
        }
    } else {
        return;
    }

    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 0);
    anim = state->machine.anim;
    newAnim = FinalBossMovement_Update__FP17FinalBossMovementP4MobyP8NavigateUiPC23FinalBossMovementConfig(
        &state->movement, self, navigate, anim, &D_L30_0025D9C0);
    if (newAnim != anim)
        PlayAnim(self, newAnim, 0.125f);
    UpdateTransient(&state->link, GetCollisionAttributes(self) | 0x10);
}
