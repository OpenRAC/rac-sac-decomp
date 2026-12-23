/* Update__19StaticMidge_Respawnf -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the respawn delay and for the player to enter the trigger, then
 * shows the midge and flies it along its entry path.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[8];
    struct MobyAnim *anim;                  /* 0x48 */
    char pad_4C[8];
    struct StaticMidgeParams *params;      /* 0x54 */
    char pad_58[0xC];
    int flags;                              /* 0x64 */
} Moby;

typedef struct CurvePoint {
    VEC3 pos;                               /* 0x00 */
    int pause;                              /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int field_00;
    CurvePoint *points;                     /* 0x04 */
    char pad_08[0xC];
    unsigned short count;                   /* 0x14 */
} Curve;

typedef struct StaticMidgeParams {
    char pad_00[0x5C];
    const void *trigger;                    /* 0x5C */
    const Curve *entryPath;                 /* 0x60 */
} StaticMidgeParams;

typedef struct SpringParams {
    float field_00, field_04, field_08;
} SpringParams;

typedef struct MoveConfig {
    char pad_00[0xC];
    SpringParams turn;                      /* 0x0C */
    float speed;                            /* 0x18 */
} MoveConfig;

typedef struct RespawnData {
    VEC3 target;                            /* 0x00 */
    float turnSpeed;                        /* 0x0C */
    float turnAngle;                        /* 0x10 */
    unsigned int substate;                  /* 0x14 */
    float delay;                            /* 0x18 */
    unsigned char node;                     /* 0x1C */
} RespawnData;

typedef struct StateMachine {
    char pad_00[0xC];
    struct RespawnData *data;            /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct RespawnConfig {
    unsigned int moveAnim;                  /* 0x00 */
    const MoveConfig *move;                 /* 0x04 */
} RespawnConfig;

typedef struct StaticMidge_Respawn {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    const RespawnConfig *config;            /* 0x0C */
} StaticMidge_Respawn;

typedef struct PlayerRef {
    Moby *player;
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC4 *point);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *node, float speed, float smooth, int backwards, VEC3 *velocity, float *distance, int flat);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

void Update__19StaticMidge_Respawnf(StaticMidge_Respawn *self, float dt)
{
    Moby *moby = self->machine->moby;
    RespawnData *data = self->machine->data;
    StaticMidgeParams *params = moby->params;

    switch (data->substate) {
    case 0:
        data->delay -= dt;
        if (data->delay <= 0.0f) {
            data->delay = 0.0f;
            if (params->trigger == 0
                || TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer.player->pos)) {
                moby->flags &= ~0x20;
                if (params->entryPath != 0) {
                    float start = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, self->config->moveAnim) * (rand() * (1.0f / 2147483648.0f));

                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->moveAnim, 0.125f, 0, 1, start);
                    data->substate = 1;
                } else {
                    data->substate = 2;
                }
            }
        }
        break;
    case 1: {
        VEC4 *pos = &moby->pos;

        MOBY_GetMobyAnimTime__FPC4Moby(moby);
        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(pos, &data->target, params->entryPath, &data->node,
                self->config->move->speed, 1.2f, 1, 0, 0, 1))
            data->substate = 2;
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &data->turnSpeed, &data->turnAngle,
            &data->target, &self->config->move->turn);
        GU_DamageBreakables__FPC4VEC3fUi(pos, 0.5f, 0);
        GU_ClampToFloor__FP4VEC3fPfb(pos, 0.2f, 0, 1);
        break;
    }
    }
}
