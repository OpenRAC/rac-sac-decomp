/* CanActivate__15ArenaRushAttack -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the rush may start: its delay is over and the target stands
 * between the minimum and the maximum distance on the ground plane.
 *
 * The y and w components of the copied target position are stored but never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate Navigate;
typedef struct AnimData AnimData;

typedef struct SpringParams {
    float unk_00;
    float unk_04;
    float unk_08;
} SpringParams;

typedef struct SlowMotion {
    char pad_00[0x14];
} SlowMotion;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring;        /* 0x0C */
} NavigateParams;

typedef struct EnemyData {
    char pad_00[0x20];
    unsigned int statsId;           /* 0x20 */
    char pad_24[0x10];
} EnemyData;

typedef struct MobyType {
    int unk_00;
    EnemyData *forms;               /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct RushData {
    VEC4 target;                    /* 0x00 */
    float fallSpeed;                /* 0x10 */
    int moving;                     /* 0x14 */
    float turnSpeed;                /* 0x18 */
    float turnAngle;                /* 0x1C */
    float bestDistance;             /* 0x20 */
    unsigned char phase;            /* 0x24 */
    unsigned char facing;           /* 0x25 */
    unsigned char unk_26;
} RushData;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    RushData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
} ArenaStateMachine;

typedef struct ArenaRushAttackConfig {
    const AnimData *windUpAnim;     /* 0x00 */
    const AnimData *rushAnim;       /* 0x04 */
    char pad_08[0x8];
    const AnimData *turnAnim;       /* 0x10 */
    float reach;                    /* 0x14, squared when there is no hit radius */
    float hitRadius;                /* 0x18 */
    float hitHeight;                /* 0x1C */
    unsigned int attackId;          /* 0x20 */
    const NavigateParams *navParams;/* 0x24 */
} ArenaRushAttackConfig;

typedef struct ArenaRushAttackParams {
    float minDistance;              /* 0x00 */
    float maxDistance;              /* 0x04 */
    char pad_08[0x4];
    float delay;                    /* 0x0C */
    float facingDot;                /* 0x10 */
    char pad_14[0x4];
    unsigned char unk_18;
    char pad_19[0x1];
    unsigned char turnFirst;        /* 0x1A */
} ArenaRushAttackParams;

typedef struct ArenaRushAttack {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[0x4];
    unsigned char unk_0C;
    const ArenaRushAttackConfig *config;    /* 0x10 */
    const ArenaRushAttackParams *params;    /* 0x14 */
    Navigate *navigate;             /* 0x18 */
    float remaining;                /* 0x1C */
    void *nextState;                /* 0x20 */
} ArenaRushAttack;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ float DistanceSqXZ(const VEC4 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

int CanActivate__15ArenaRushAttack(ArenaRushAttack *self)
{
    if (self->remaining <= 0.0f) {
        Moby *moby = self->machine->moby;
        VEC4 target;
        float distanceSq;

        SetPoint(&target, ENEMYTARGET_GetTargetPos__FUi(0));
        distanceSq = DistanceSqXZ(&moby->pos, &target);
        return distanceSq >= self->params->minDistance * self->params->minDistance
            && distanceSq <= self->params->maxDistance * self->params->maxDistance;
    }
    return 0;
}
