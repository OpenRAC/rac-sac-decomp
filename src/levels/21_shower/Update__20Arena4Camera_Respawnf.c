/* Update__20Arena4Camera_Respawnf -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the respawn delay and trigger, shows the camera again and flies it
 * along its respawn curve.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct Arena4CameraParams {
    char pad_00[0x34];
    Moby *cameraBottom;             /* 0x34 */
    char pad_38[0x14];
    float respawnDelay;             /* 0x4C */
    const MATRIX4 *respawnMatrix;   /* 0x50 */
    const void *respawnTrigger;     /* 0x54 */
    const void *respawnCurve;       /* 0x58 */
} Arena4CameraParams;

typedef struct RespawnData {
    VEC3 pos;                       /* 0x00 */
    float speed;                    /* 0x0C */
    float angle;                    /* 0x10 */
    int step;                       /* 0x14 */
    float timer;                    /* 0x18 */
    unsigned char curveIndex;       /* 0x1C */
} RespawnData;

typedef struct StateMachine {
    char pad_00[0xC];
    RespawnData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Arena4Camera_Respawn {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Arena4Camera_Respawn;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Arena4CameraParams *params;     /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct SpringParams {
    float unk_00;
    float unk_04;
    float unk_08;
} SpringParams;

typedef struct FlightConfig {
    SpringParams turn;              /* 0x00 */
    SpringParams respawnTurn;       /* 0x0C */
    float respawnSpeed;             /* 0x18 */
} FlightConfig;

extern PLAYER *g_pActivePlayer;
extern FlightConfig D_L21_002CC0B8;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *lookAt, const void *curve, unsigned char *index, float speed, float smooth, int stopAtEnd, VEC3 *velocity, float *distance, int flag);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float radius, float height, unsigned int flags);
extern void Arena4Camera_UpdateHover__FP4Moby(Moby *moby);

void Update__20Arena4Camera_Respawnf(Arena4Camera_Respawn *self, float dt)
{
    RespawnData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Arena4CameraParams *params = moby->params;

    switch (data->step) {
    case 0:
        data->timer -= dt;
        if (data->timer <= 0.0f) {
            data->timer = 0.0f;
            if (params->respawnTrigger == 0
                || TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->respawnTrigger, &g_pActivePlayer->pos)) {
                moby->flags &= ~0x20;
                params->cameraBottom->flags &= ~0x20;
                if (params->respawnCurve != 0) {
                    data->step = 1;
                    params->cameraBottom->mode = 1;
                } else {
                    data->step = 2;
                }
            }
        }
        break;
    case 1:
        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->matrix.row[3], &data->pos, params->respawnCurve, &data->curveIndex, D_L21_002CC0B8.respawnSpeed, 1.2f, 1, 0, 0, 1)) {
            data->step = 2;
        }
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&moby->matrix, &data->speed, &data->angle, &data->pos, &D_L21_002CC0B8.respawnTurn);
        GU_DamageBreakables__FPC7MATRIX4ffUi(&moby->matrix, 0.75f, 0.75f, 0);
        Arena4Camera_UpdateHover__FP4Moby(moby);
        break;
    }
}
