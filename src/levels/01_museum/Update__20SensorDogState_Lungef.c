/* Update__20SensorDogState_Lungef -- 2556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the sensor dog's lunge: it turns toward the target while winding up,
 * leaps forward damaging what it hits, then lands and returns to attacking
 * or chasing.
 */

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct Trigger Trigger;
typedef struct State State;
typedef struct StateMachine StateMachine;

typedef struct Navigate {
    char pad_00[0x10];
    Trigger *trigger; /* 0x10 */
} Navigate;

typedef struct {
    VEC4 vel;      /* 0x00 */
    VEC4 dir;      /* 0x10 */
    VEC4 accel;    /* 0x20 */
    float rate_a;  /* 0x30 */
    float rate_b;  /* 0x34 */
    float rate_c;  /* 0x38 */
} SensorDogSteer;

typedef struct {
    char pad_00[0x14];
    int anim;                   /* 0x14 */
    float travel;               /* 0x18 */
    char pad_1C[0x68];
    char machine[0x5C];         /* 0x84 */
    SensorDogSteer leap_steer;  /* 0xE0 */
    SensorDogSteer wind_steer;  /* 0x11C */
    char pad_158[0x44];
    char chase_state[0xC];      /* 0x19C */
    char attack_state[0xC];     /* 0x1A8 */
} SensorDogVars;

typedef struct Moby {
    VEC4 right;          /* 0x00 */
    VEC4 up;             /* 0x10 */
    VEC4 fwd;            /* 0x20 */
    VEC4 pos;            /* 0x30 */
    char pad_40[6];
    unsigned char state; /* 0x46 */
    char pad_47[0xD];
    Navigate *nav;       /* 0x54 */
    SensorDogVars *vars; /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} SensorDogOwner;

typedef struct {
    char pad_00[4];
    SensorDogOwner *owner; /* 0x04 */
} SensorDogState_Lunge;

extern unsigned int G_levelId;

extern float sqrtf(float x);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void GU_AccelDescel2__FPffT0fff(float *cur, float target, float *vel, float accel, float decel, float maxSpeed);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(VEC4 *pos, const VEC3 *move, Trigger *trigger, float *height, float radius);
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void SensorDog_Moved__FP4Moby(Moby *moby);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float a, float b, unsigned int flags);
extern int GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(const Moby *moby, unsigned int flags, float a, float b, float c);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);
extern int CanActivate__21SensorDogState_Attack(void *state);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);

static __inline__ void Copy(float *out, float *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static __inline__ void Normalize(float *out, float *v)
{
    float len2;
    float inv;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    out[0] = inv * v[0];
    out[1] = inv * v[1];
    out[2] = inv * v[2];
}

static __inline__ void NormalizeOr(float *v, float *fallback)
{
    float len2;
    float inv;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 9.5367432e-07f) {
        Copy(v, fallback);
    } else {
        inv = 1.0f / sqrtf(len2);
        v[0] = inv * v[0];
        v[1] = inv * v[1];
        v[2] = inv * v[2];
    }
}

static __inline__ void Cross(float *o, float *a, float *b)
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Sub(VEC4 *out, VEC3 *a, VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AccelDescelVec(VEC4 *cur, VEC4 *target, VEC4 *vel, float a, float b, float c)
{
    GU_AccelDescel2__FPffT0fff(&cur->x, target->x, &vel->x, a, b, c);
    GU_AccelDescel2__FPffT0fff(&cur->y, target->y, &vel->y, a, b, c);
    GU_AccelDescel2__FPffT0fff(&cur->z, target->z, &vel->z, a, b, c);
}

static __inline__ void LeapForward(Moby *moby, Navigate *nav, SensorDogVars *vars, float dt)
{
    VEC4 move;
    float step = dt * 15.0f;
    float *fwd = &moby->fwd.x;

    vars->travel += step;
    move.x = step * fwd[0];
    move.y = step * fwd[1];
    move.z = step * fwd[2];
    GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(&moby->pos, (VEC3 *)&move, nav->trigger, 0, 0.2f);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->pos, 0, 5);
    SensorDog_Moved__FP4Moby(moby);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.5f, 0.5f, 0);
}

void Update__20SensorDogState_Lungef(SensorDogState_Lunge *self, float dt)
{
    Moby *moby = self->owner->moby;
    Navigate *nav = moby->nav;
    SensorDogVars *vars = moby->vars;

    if (moby->state == 7) {
        VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);

        Sub(&vars->wind_steer.dir, target, &moby->pos);
        vars->wind_steer.dir.y = 0.0f;
        NormalizeOr(&vars->wind_steer.dir.x, &moby->fwd.x);
        AccelDescelVec(&vars->wind_steer.vel, &vars->wind_steer.dir, &vars->wind_steer.accel,
                       vars->wind_steer.rate_a, vars->wind_steer.rate_b, vars->wind_steer.rate_c);
        Normalize(&moby->fwd.x, &vars->wind_steer.vel.x);
        Cross(&moby->right.x, &moby->up.x, &moby->fwd.x);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            Copy(&vars->leap_steer.vel.x, &moby->fwd.x);
            moby->state = 8;
            vars->anim = 0xB;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xB, 0.125f, 0, 1, 0.0f);
        }
    } else if (moby->state == 8) {
        float t = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if (t < 0.33333334f) {
            VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);

            Sub(&vars->leap_steer.dir, target, &moby->pos);
            vars->leap_steer.dir.y = 0.0f;
            NormalizeOr(&vars->leap_steer.dir.x, &moby->fwd.x);
            AccelDescelVec(&vars->leap_steer.vel, &vars->leap_steer.dir, &vars->leap_steer.accel,
                           vars->leap_steer.rate_a, vars->leap_steer.rate_b, vars->leap_steer.rate_c);
            Normalize(&moby->fwd.x, &vars->leap_steer.vel.x);
            Cross(&moby->right.x, &moby->up.x, &moby->fwd.x);
        } else if (t >= 0.33333334f) {
            LeapForward(moby, nav, vars, dt);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                moby->state = 9;
                vars->anim = 0xC;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xC, 0.125f, 0, 1, 0.0f);
            }
        }
    } else if (moby->state == 9) {
        LeapForward(moby, nav, vars, dt);
        if (GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(moby, 0, 1.0f, 1.5f, 0.94f)) {
            float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x01E87BBD, 0xE16F8C2E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            int type = ENEMYSTATS_GetAttackType__FUiUiUib(0x01E87BBD, 0xE16F8C2E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x01E87BBD, 0xE16F8C2E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

            ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, damage, type, strength, &moby->pos, &moby->fwd, moby);
        }
        if (vars->travel >= 2.5f) {
            moby->state = 0xA;
            vars->anim = 0xD;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xD, 0.125f, 0, 1, 0.0f);
        }
    } else {
        float t = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if (t < 0.13333334f) {
            LeapForward(moby, nav, vars, dt);
            if (GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(moby, 0, 1.0f, 1.5f, 0.94f)) {
                float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x01E87BBD, 0x52C20086, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int type = ENEMYSTATS_GetAttackType__FUiUiUib(0x01E87BBD, 0x52C20086, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x01E87BBD, 0x52C20086, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

                ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, damage, type, strength, &moby->pos, &moby->fwd, moby);
            }
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            void *attack = vars->attack_state;

            if (CanActivate__21SensorDogState_Attack(attack)) {
                moby->state = 6;
                SetActiveState__12StateMachineP5State(vars->machine, attack);
            } else {
                SetActiveState__12StateMachineP5State(vars->machine, vars->chase_state);
            }
        }
    }
}
