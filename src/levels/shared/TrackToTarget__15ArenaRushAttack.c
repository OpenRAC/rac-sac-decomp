/* TrackToTarget__15ArenaRushAttack -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the enemy to its target: while it turns before the rush, and afterwards
 * as long as the target stays roughly in front. Notes when it faces the target.
 *
 * The distance that the direction lookup returns is not used, and the facing flag
 * is tested a second time in the condition; the retail code does the same.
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
    float turnSpeedX;               /* 0x18 */
    float turnSpeedZ;               /* 0x1C */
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
    float hitDistanceSq;            /* 0x14 */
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

extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC3(unsigned int target, const VEC3 *from, VEC3 *direction);
extern void func_L03_155980(const SpringParams *params, const SlowMotion *slowMotion, SpringParams *out);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *moby, float *speedX, float *speedZ, const VEC3 *direction, const SpringParams *params);

void TrackToTarget__15ArenaRushAttack(ArenaRushAttack *self)
{
    Moby *moby = self->machine->moby;
    RushData *data = self->machine->data;
    VEC3 direction;
    float limit;

    ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC3(0, (VEC3 *)&moby->pos, &direction);
    limit = self->params->facingDot + (1.0f - self->params->facingDot) * 0.5f;
    if ((self->params->turnFirst && !data->facing)
        || (data->facing && direction.x * moby->forward.x + direction.z * moby->forward.z >= limit)) {
        SpringParams spring;

        func_L03_155980(&self->config->navParams->turnSpring, &self->machine->slowMotion, &spring);
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->turnSpeedX, &data->turnSpeedZ, &direction, &spring);
        if (direction.x * moby->forward.x + direction.z * moby->forward.z >= self->params->facingDot)
            data->facing = 1;
    }
}
