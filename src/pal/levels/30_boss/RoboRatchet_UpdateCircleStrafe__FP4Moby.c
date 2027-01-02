/* RoboRatchet_UpdateCircleStrafe__FP4Moby -- 1204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the giant Ratchet suit: around the player while it is active, or back to its
 * place while it is not in the chamber; stops with the idle animation once it is there.
 * Plays the matching walk and turns the upper body about the up axis with a damped spring:
 * by one angle for a walk to either side, by another for a walk in any other direction, by a
 * third for the other animations. Then it renews the entry of the suit in the world grid. The
 * retail code also sets the quaternion of the turn to identity before the conversion
 * overwrites it.
 */

typedef struct VEC2 { float x; float y; } VEC2;
typedef struct VEC3 { float x; float y; float z; } VEC3;
typedef struct VEC4 { float x; float y; float z; float w; } VEC4;
typedef struct QUAT { float x; float y; float z; float w; } QUAT;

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

typedef struct FinalBossCircleStrafe {
    float radius;                   /* 0x00 */
    int timer;                      /* 0x04 */
    unsigned char clockwise;        /* 0x08 */
    int duration;                   /* 0x0C */
} FinalBossCircleStrafe;

typedef struct FinalBossCircleStrafeConfig FinalBossCircleStrafeConfig;
typedef struct FinalBossMovementConfig FinalBossMovementConfig;

typedef struct FinalBossMovement {
    VEC2 dir;                       /* 0x00 */
    char pad_08[0x18];
    QUAT twist;                     /* 0x20 */
    char pad_30[0x1C];
} FinalBossMovement;

typedef struct FinalBossAnim {
    int unk_00;                     /* 0x00 */
    unsigned int anim;              /* 0x04 */
    char pad_08[0x1C];
} FinalBossAnim;

typedef struct Navigate {
    char pad_00[0x3C];
    struct Moby *home;              /* 0x3C */
} Navigate;

typedef struct RoboRatchetContent {
    char pad_00[0x58];
    FinalBossAnim anim;             /* 0x58 */
    FinalBossMovement movement;     /* 0x7C */
    FinalBossCircleStrafe strafe;   /* 0xC8 */
    float turn;                     /* 0xD8 */
    float turnSpeed;                /* 0xDC */
    WorldGridTransientLink link;    /* 0xE0 */
    char pad_F8[4];
    unsigned char active;           /* 0xFC */
    char pad_FD[2];
    unsigned char inChamber;        /* 0xFF */
} RoboRatchetContent;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    char pad_10[0x20];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    Navigate *params;               /* 0x54 */
    RoboRatchetContent *content;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern const FinalBossCircleStrafeConfig D_L30_00299860;
extern const FinalBossMovementConfig D_L30_0025DF40;
extern const VEC3 G_UpVector;
extern float sqrtf(float x);

extern void FinalBossCircleStrafe_UpdateTargetPos__FP21FinalBossCircleStrafeP4MobyP4VEC3PC27FinalBossCircleStrafeConfig(
    FinalBossCircleStrafe *self, Moby *moby, VEC3 *target,
    const FinalBossCircleStrafeConfig *config);

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos,
                                                      int now);

extern unsigned int FinalBossMovement_Update__FP17FinalBossMovementP4MobyP8NavigateUiPC23FinalBossMovementConfig(
    FinalBossMovement *self, Moby *moby, Navigate *navigate, unsigned int anim,
    const FinalBossMovementConfig *config);

extern void FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(FinalBossAnim *self, Moby *moby, unsigned int anim);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *out, float angle, const VEC3 *axis);
extern void Quat_Multiply__FP4QUATPC4QUATT1(QUAT *out, const QUAT *a, const QUAT *b);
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

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159265f)
        angle -= 2.0f * 3.14159265f;
    else if (angle < -3.14159265f)
        angle += 2.0f * 3.14159265f;
    return angle;
}

static __inline__ float StepSpring(float *speed, float x, float stiffness, float decay)
{
    float v = (*speed + x * stiffness) * decay;
    float next = v + x * decay;

    *speed = v - next * stiffness;
    return next;
}

/* Moves an angle towards the target one, the short way around. */
static __inline__ void SpringAngle(float *angle, float *speed, float target, float stiffness, float decay)
{
    float x = WrapAngle(*angle - target);

    x = StepSpring(speed, x, stiffness, decay);
    *angle = WrapAngle(x + target);
}

static __inline__ float DotFlat(const VEC4 *a, const VEC2 *b)
{
    return a->x * b->x + a->z * b->y;
}

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

void RoboRatchet_UpdateCircleStrafe__FP4Moby(Moby *self)
{
    RoboRatchetContent *content = self->content;
    Navigate *navigate = self->params;
    VEC3 pos;
    unsigned int anim;
    unsigned int newAnim;
    float target;
    QUAT twist;

    if (content->active) {
        FinalBossCircleStrafe_UpdateTargetPos__FP21FinalBossCircleStrafeP4MobyP4VEC3PC27FinalBossCircleStrafeConfig(
            &content->strafe, self, &pos, &D_L30_00299860);
    } else if (!content->inChamber) {
        Copy(&pos, &navigate->home->pos);
        if (DistanceXZ(&self->pos, &pos) < 0.25f) {
            if (content->anim.anim != 0)
                FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(&content->anim, self, 0);
            return;
        }
    } else {
        return;
    }

    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 0);
    anim = content->anim.anim;
    newAnim = FinalBossMovement_Update__FP17FinalBossMovementP4MobyP8NavigateUiPC23FinalBossMovementConfig(
        &content->movement, self, navigate, anim, &D_L30_0025DF40);
    if (newAnim != anim) {
        FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(&content->anim, self, newAnim);
        if (newAnim == 2)
            self->anim->speed = 2.0f;
    }
    if (content->anim.anim == 1) {
        float side = DotFlat(&self->right, &content->movement.dir);

        /* The same angle for either side; the compiler keeps one copy of it. */
        if (side >= 0.707106769f)
            target = 0.174532935f;
        else if (-side >= 0.707106769f)
            target = 0.174532935f;
        else
            target = -0.104719758f;
    } else {
        target = 0.52359879f;
    }
    SpringAngle(&content->turn, &content->turnSpeed, target, 15.0f * (1.0f / 25.0f), 0.606531f);
    SetIdentity(&twist);
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&twist, content->turn, &G_UpVector);
    Quat_Multiply__FP4QUATPC4QUATT1(&content->movement.twist, &content->movement.twist, &twist);
    UpdateTransient(&content->link, GetCollisionAttributes(self) | 0x10);
}
