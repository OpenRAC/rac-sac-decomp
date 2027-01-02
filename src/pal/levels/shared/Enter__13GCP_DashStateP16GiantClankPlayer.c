/* Enter__13GCP_DashStateP16GiantClankPlayer -- 696 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Entering the dash state takes the dash direction from the stick, or from the
 * camera when the stick is at rest, stops the turning motion, and starts the
 * forward, backward or sideways dash animation that fits the direction.
 * The retail stops the turning motion twice, before and after the direction
 * is chosen, although nothing changes it in between.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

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

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct YawMotion {
    float current;      /* 0x00 */
    float speed;        /* 0x04 */
    float goal;         /* 0x08 */
} YawMotion;

typedef struct MotionParams {
    float speedMin;     /* 0x00 */
    float speedMax;     /* 0x04 */
    float moveRate;     /* 0x08 */
    float moveDecay;    /* 0x0C */
    float turnLimit;    /* 0x10 */
    float turnRate;     /* 0x14 */
    float turnDecay;    /* 0x18 */
} MotionParams;

typedef struct GiantClankPlayer {
    char pad_000[0x20];
    VEC4 forward;           /* 0x020 */
    char pad_030[0xB0C];
    float stickLength;      /* 0xB3C */
    VEC2 stickDirection;    /* 0xB40 */
    float stickYaw;         /* 0xB48 */
    char pad_B4C[0x18];
    YawMotion yaw;          /* 0xB64 */
    MotionParams motion;    /* 0xB70 */
    char pad_B8C[0x3C];
    StateMachine machine;   /* 0xBC8 */
    State state_BDC;        /* 0xBDC */
} GiantClankPlayer;

typedef struct GCP_DashState {
    char pad_00[0x4];
    float yaw;              /* 0x04 */
    VEC2 direction;         /* 0x08 */
    int framesLeft;         /* 0x10 */
} GCP_DashState;

extern MotionParams D_L05_002381B8;
extern float sqrtf(float x);
extern float cosf(float x);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern const MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern float GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(const GiantClankPlayer *player, const VEC3 *direction);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);

static __inline__ void Normalize2(VEC2 *out, const VEC2 *in)
{
    float scale = 1.0f / sqrtf(in->x * in->x + in->y * in->y);

    out->x = scale * in->x;
    out->y = scale * in->y;
}

static __inline__ void SinCos(float *s, float *c, float angle)
{
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    *s = sine;
    *c = cosine;
}

static __inline__ float Dot(const VEC2 *v, float x, float y)
{
    return v->x * x + v->y * y;
}

static __inline__ float Cross(const VEC2 *v, float x, float y)
{
    return v->y * x - v->x * y;
}

void Enter__13GCP_DashStateP16GiantClankPlayer(GCP_DashState *self, GiantClankPlayer *player)
{
    float along;

    SetActiveState__12StateMachineP5State(&player->machine, &player->state_BDC);
    self->framesLeft = 10;
    player->yaw.speed = 0.0f;
    player->yaw.goal = player->yaw.current;
    if (player->stickLength > 0.001f) {
        Normalize2(&self->direction, &player->stickDirection);
        self->yaw = player->stickYaw;
    } else {
        self->yaw = GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(player, (const VEC3 *)&CAMDRIVER_GetWorldMatrix__Fv()->row[2]);
        SinCos(&self->direction.y, &self->direction.x, self->yaw);
    }
    player->yaw.speed = 0.0f;
    player->yaw.goal = player->yaw.current;
    player->motion = D_L05_002381B8;
    along = Dot(&self->direction, player->forward.x, player->forward.z);
    if (along >= 0.70710677f) {
        GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 7, 0.0f, 0.15f);
    } else if (along <= -0.70710677f) {
        GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 6, 0.0f, 0.15f);
    } else if (Cross(&self->direction, player->forward.x, player->forward.z) > 0.0f) {
        GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 9, 0.0f, 0.15f);
    } else {
        GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 8, 0.0f, 0.15f);
    }
}
