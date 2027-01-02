/* Lvl01GuardProp_Update__FP4Mobyf -- 912 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the guard prop's current action: idling, one-shot animations, exploding,
 * walking forward, attacking the player, turning to a direction and running to
 * a point. A finished action returns to idle. The time step is unused.
 * Mode 1 and the second phase of mode 0 make the same end-of-animation test,
 * each in its own branch. The results of the damage call and of the turn towards
 * the point are not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct GuardPropState {
    int unk_00;
    float speed;                    /* 0x04 */
    VEC3 target;                    /* 0x08 */
    float velocityX;               /* 0x14 */
    float velocityZ;               /* 0x18 */
} GuardPropState;

typedef struct GuardPropParams {
    unsigned char unk_00;
    unsigned char holdIdle;         /* 0x01 */
} GuardPropParams;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x54 - 0x47];
    GuardPropParams *params;        /* 0x54 */
    GuardPropState *state;          /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float value;                    /* 0x70: idle time, distance left or damage */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

typedef struct SpringParams SpringParams;

extern const SpringParams D_L02_002498C0;
extern const SpringParams D_L02_002498D0;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(void *matrix, float *velocityX, float *velocityZ, const VEC3 *direction, const SpringParams *spring);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *velocityX, float *velocityZ, const VEC3 *target, const SpringParams *spring);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source, int flag);
extern void NightWatchmanShared_Explode__FP4Moby(Moby *moby);
extern void Lvl01GuardProp_GoToIdle__FP4Moby(Moby *moby);
extern float sqrtf(float x);

static __inline__ int IsNearZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

static __inline__ float Dot(const VEC4 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float DistanceSqXZ(const VEC3 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void MoveForward(VEC4 *pos, const VEC4 *forward, float speed)
{
    pos->x += forward->x * speed;
    pos->z += forward->z * speed;
}

void Lvl01GuardProp_Update__FP4Mobyf(Moby *moby, float dt)
{
    GuardPropParams *params = moby->params;
    GuardPropState *state = moby->state;

    if (moby->mode == 0) {
        if (moby->phase == 0) {
            moby->value -= 1.0f / 25.0f;
            if (moby->value <= 0.0f && params->holdIdle == 0) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
                moby->phase = 1;
            }
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            Lvl01GuardProp_GoToIdle__FP4Moby(moby);
        }
    } else if (moby->mode == 1) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            Lvl01GuardProp_GoToIdle__FP4Moby(moby);
        }
    } else if (moby->mode == 3) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            NightWatchmanShared_Explode__FP4Moby(moby);
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
    } else if (moby->mode == 4) {
        if (state->speed > moby->value) {
            state->speed = moby->value;
        }
        MoveForward(&moby->pos, &moby->forward, state->speed);
        moby->value -= state->speed;
        if (moby->value <= 0.0f) {
            Lvl01GuardProp_GoToIdle__FP4Moby(moby);
        }
    } else if (moby->mode == 5) {
        if (moby->phase == 0 && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.5f) {
            unsigned char noDamage;

            moby->phase = 1;
            noDamage = IsNearZero(moby->value);
            if (!noDamage) {
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(moby->value, 2, 2, &moby->pos, &moby->forward, moby, 0);
            }
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            Lvl01GuardProp_GoToIdle__FP4Moby(moby);
        }
    } else if (moby->mode == 6) {
        GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &state->velocityX, &state->velocityZ, &state->target, &D_L02_002498C0);
        if (Dot(&moby->forward, &state->target) >= 0.99f) {
            Lvl01GuardProp_GoToIdle__FP4Moby(moby);
        }
    } else if (moby->mode == 7) {
        int arrived = 0;
        float distanceSq;

        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &state->velocityX, &state->velocityZ, &state->target, &D_L02_002498D0);
        distanceSq = DistanceSqXZ(&state->target, &moby->pos);
        if (distanceSq < state->speed * state->speed) {
            arrived = 1;
            state->speed = sqrtf(distanceSq);
        }
        MoveForward(&moby->pos, &moby->forward, state->speed);
        if (arrived) {
            Lvl01GuardProp_GoToIdle__FP4Moby(moby);
        }
    }
}
