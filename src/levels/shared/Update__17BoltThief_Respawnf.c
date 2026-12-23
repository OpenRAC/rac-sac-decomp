/* Update__17BoltThief_Respawnf -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits until the delay is over and the player is in the trigger, then shows the
 * thief and walks it along its entry curve.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

struct Curve;

typedef struct SpringParams {
    float field_00;                 /* 0x00 */
    float field_04;                 /* 0x04 */
    float field_08;                 /* 0x08 */
} SpringParams;

typedef struct BoltThiefConfig {
    char pad_00[0xC];
    SpringParams turnSpring;        /* 0x0C */
    float walkSpeed;                /* 0x18 */
} BoltThiefConfig;

typedef struct BoltThiefParams {
    char pad_00[0x58];
    const void *trigger;            /* 0x58 */
    const struct Curve *entryCurve; /* 0x5C */
} BoltThiefParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    BoltThiefParams *params;        /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
} Moby;

typedef struct PlayerRef {
    Moby *player;
} PlayerRef;

typedef struct RespawnData {
    VEC3 target;                    /* 0x00 */
    float turnSpeed;                /* 0x0C */
    float turnAngle;                /* 0x10 */
    int substate;                   /* 0x14 */
    float delay;                    /* 0x18 */
    unsigned char segment;          /* 0x1C */
} RespawnData;

typedef struct StateMachine {
    char pad_00[0xC];
    RespawnData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct BoltThief_Respawn {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} BoltThief_Respawn;

extern PlayerRef g_pActivePlayer;
extern const BoltThiefConfig D_L16_002B77D0;
extern int rand(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC4 *point);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *position, VEC3 *target, const struct Curve *curve, unsigned char *segment, float speed, float lead, int a, VEC3 *b, float *c, int d);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

static __inline__ float RandomUpTo(float max)
{
    return max * ((float)rand() * 4.656612873077393e-10f);
}

void Update__17BoltThief_Respawnf(BoltThief_Respawn *self, float dt)
{
    RespawnData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    BoltThiefParams *params = moby->params;

    switch (data->substate) {
    case 0:
        data->delay -= dt;
        if (data->delay <= 0.0f) {
            data->delay = 0.0f;
            if (params->trigger == 0
                || TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer.player->matrix.row[3])) {
                moby->flags &= ~0x20;
                if (params->entryCurve != 0) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.125f, 0, 1, RandomUpTo(MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 3)));
                    data->substate = 1;
                } else {
                    data->substate = 2;
                }
            }
        }
        break;
    case 1:
        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->matrix.row[3], &data->target, params->entryCurve,
                                                                    &data->segment, D_L16_002B77D0.walkSpeed, 1.2f, 1, 0, 0, 1))
            data->substate = 2;
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&moby->matrix, &data->turnSpeed, &data->turnAngle,
                                                                   &data->target, &D_L16_002B77D0.turnSpring);
        GU_DamageBreakables__FPC4VEC3fUi(&moby->matrix.row[3], 0.75f, 0);
        GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.row[3], 0.2f, 0, 1);
        break;
    }
}
