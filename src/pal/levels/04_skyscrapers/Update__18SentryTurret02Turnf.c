/* Update__18SentryTurret02Turnf -- 604 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the turret toward the target of the player by a small step per frame.
 * Once it faces the target it waits half a second and activates the next state.
 * The step is a constant that is also clamped to half a turn either way; that
 * clamp has no effect, and its two limits are stored and never read.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct TurretState {
    char pad_00[0x38];
    int attackState;            /* 0x38 */
} TurretState;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x18];
    TurretState *state;         /* 0x58 */
} Moby;

typedef struct TurnData {
    float timer;                /* 0x0 */
    unsigned char turning;      /* 0x4 */
} TurnData;

typedef struct StateMachine {
    char pad_00[0xC];
    TurnData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct SentryTurret02Turn {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} SentryTurret02Turn;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex;   /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float sqrtf(float x);
extern float acosf(float x);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC4_PCX01PCX11_b(const void *dir, const void *point);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(void *out, const void *v, float angle);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);

static __inline__ const float *Clamp(const float *value, const float *min, const float *max)
{
    return *value < *min ? min : (*max < *value ? max : value);
}

static __inline__ float ClampedAcos(const float *value, float min, float max)
{
    return acosf(*Clamp(value, &min, &max));
}

static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float len = v->x * v->x + v->z * v->z;

    if (!(len < 9.5367432e-7f)) {
        len = length / sqrtf(len);
        v->x = len * v->x;
        v->z = len * v->z;
    }
}

static __inline__ float DotXZ(const VEC4 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

void Update__18SentryTurret02Turnf(SentryTurret02Turn *self, float dt)
{
    Moby *moby = self->machine->moby;
    TurnData *data = self->machine->data;
    TurretState *state = moby->state;

    if (data->turning) {
        VEC3 dir;
        float step;
        float min;
        float max;
        float facing;
        float angle;
        VEC3 *target;

        dir.y = 0.0f;
        target = ENEMYTARGET_GetTargetPos__FUi(g_pActivePlayer->targetIndex);
        dir.x = target->x - moby->pos.x;
        dir.z = target->z - moby->pos.z;
        SetLengthXZ(&dir, 1.0f);
        facing = DotXZ(&moby->forward, &dir);
        if (facing >= 0.999f) {
            data->turning = 0;
        } else {
            dir.x = -dir.x;
            dir.z = -dir.z;
            step = 0.05f;
            min = -3.14159265f;
            max = 3.14159265f;
            step = *Clamp(&step, &min, &max);
            angle = ClampedAcos(&facing, -1.0f, 1.0f);
            if (__builtin_fabsf(angle) < step)
                step = angle;
            if (GU_IsPointToLeft__H2Z4VEC4Z4VEC4_PCX01PCX11_b(&moby->forward, &dir))
                step = -step;
            VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&moby->forward, &moby->forward, step);
            moby->right.x = moby->forward.z;
            moby->right.y = 0.0f;
            moby->right.z = -moby->forward.x;
        }
    } else {
        data->timer += 1.0f / 25.0f;
        if (data->timer >= 0.5f)
            SetActiveState__12StateMachineP5State(self->machine, &state->attackState);
    }
}
