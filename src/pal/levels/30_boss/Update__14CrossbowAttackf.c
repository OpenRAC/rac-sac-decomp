/* Update__14CrossbowAttackf -- 624 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fires a shot at the player once the delay has run out, moves the secondary
 * camera target towards the shot with a damped spring, and keeps the boss
 * circling. The player's height is copied first and then overwritten with the
 * height of the boss's trigger, as in the original code.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct Moby;

typedef struct CrossbowData {
    struct Moby *shot;          /* 0x00 */
    float speed;                /* 0x04 */
    char pad_08[0xC];
    int shotCount;              /* 0x14 */
    int delay;                  /* 0x18 */
} CrossbowData;

typedef struct AttackContext {
    char pad_00[0xC];
    CrossbowData *data;         /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} AttackContext;

typedef struct CrossbowAttack {
    char pad_00[4];
    AttackContext *context;     /* 0x04 */
} CrossbowAttack;

typedef struct Trigger {
    char pad_00[0x34];
    VEC3 pos;                   /* 0x34 */
} Trigger;

typedef struct RoboRatchetParams {
    char pad_00[0x10];
    Trigger *trigger;           /* 0x10 */
} RoboRatchetParams;

typedef struct RoboRatchetState {
    char pad_00[0xF8];
    struct Moby *crossbow;      /* 0xF8 */
} RoboRatchetState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    RoboRatchetParams *params;  /* 0x54 */
    RoboRatchetState *state;    /* 0x58 */
} Moby;

extern Moby *g_pActivePlayer;
extern const VEC3 D_L30_00299890;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const Moby *matrix, const VEC3 *in);
extern Moby *RoboRatchetCrossbowShot_Spawn__FPC4VEC3T0(const VEC3 *from, const VEC3 *to);
extern void RoboRatchetCrossbow_Fire__FP4Moby(Moby *crossbow);
extern const VEC3 *CAMDRIVER_GetTargetPos__Fv(void);
extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);
extern void RoboRatchet_UpdateCircleStrafe__FP4Moby(Moby *self);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Moves a point towards a goal with a critically damped spring; rate is the
 * stiffness times the time step and decay its negative exponential. */
static __inline__ void Spring(VEC3 *point, float *speed, const VEC3 *goal, float rate, float decay)
{
    float gx = goal->x;
    float gy = goal->y;
    float gz = goal->z;
    float dx = point->x - gx;
    float dy = point->y - gy;
    float dz = point->z - gz;
    float distance = sqrtf(dx * dx + dy * dy + dz * dz);
    float velocity = (*speed + distance * rate) * decay;
    float left = velocity + distance * decay;

    *speed = velocity - left * rate;
    if (left <= 0.0f) {
        *speed = 0.0f;
        point->x = gx;
        point->y = gy;
        point->z = gz;
    } else {
        float scale = left / distance;

        point->x = gx + dx * scale;
        point->y = gy + dy * scale;
        point->z = gz + dz * scale;
    }
}

void Update__14CrossbowAttackf(CrossbowAttack *self, float dt)
{
    Moby *moby = self->context->moby;
    CrossbowData *data = self->context->data;
    RoboRatchetState *state = moby->state;
    RoboRatchetParams *params = moby->params;
    Moby *shot;

    data->delay--;
    shot = data->shot;
    if (state->crossbow->mode == 0) {
        if (shot == 0 && data->delay <= 0) {
            VEC3 from;
            VEC3 to;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&from, state->crossbow, &D_L30_00299890);
            Copy(&to, &g_pActivePlayer->pos);
            to.y = params->trigger->pos.y;
            data->shot = RoboRatchetCrossbowShot_Spawn__FPC4VEC3T0(&from, &to);
            RoboRatchetCrossbow_Fire__FP4Moby(state->crossbow);
            shot = data->shot;
        }
    }
    if (shot != 0) {
        VEC3 target;

        Copy(&target, CAMDRIVER_GetTargetPos__Fv());
        Spring(&target, &data->speed, &shot->pos, 7.0f * (1.0f / 25.0f), 0.791889548f);
        CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&target, 1.0f, -CAMERA_GetFov__Fv(), 0);
    } else {
        CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&moby->pos, 1.0f, -CAMERA_GetFov__Fv(), 0);
    }
    RoboRatchet_UpdateCircleStrafe__FP4Moby(moby);
}
