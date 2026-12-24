/* Update__21SensorDogState_Attackf -- 1536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the sensor dog's attack: it jumps toward the target, bites while turning
 * to it, and pauses between bites, then lunges or chases once out of reach.
 *
 * The height of the direction to the target is stored and then replaced by zero before
 * it is read, and the choice between lunge and chase is written out in two places; the
 * original code performs both stores and has both copies of the tests.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/Update__20SensorDogState_Lungef.c.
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

typedef struct Navigate {
    char pad_00[0x10];
    Trigger *trigger; /* 0x10 */
} Navigate;

typedef struct {
    char pad_00[0x68];
} AnimTranslator;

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
    char pad_18[4];
    AnimTranslator translator;  /* 0x1C */
    char machine[0x5C];         /* 0x84 */
    SensorDogSteer steer;       /* 0xE0 */
    char pad_11C[0x80];
    char chase_state[0xC];      /* 0x19C */
    char pad_1A8[0xC];
    char lunge_state[0xC];      /* 0x1B4 */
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
    char pad_5C[0x14];
    float delay;         /* 0x70 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} SensorDogOwner;

typedef struct {
    char pad_00[0x10];
    short can_activate_delta;          /* 0x10 */
    char pad_12[2];
    int (*can_activate)(void *state);  /* 0x14 */
} SensorDogStateVt;

typedef struct {
    char pad_00[4];
    SensorDogOwner *owner;         /* 0x04 */
    const SensorDogStateVt *vtable; /* 0x08 */
} SensorDogState_Attack;

extern unsigned int G_levelId;
extern const float D_L01_002ADC38[]; /* pause between attacks, by difficulty */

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
extern int CanActivate__20SensorDogState_Lunge(void *state);
extern int LEVEL_GetDifficulty__Fv(void);
extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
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

void Update__21SensorDogState_Attackf(SensorDogState_Attack *self, float dt)
{
    Moby *moby = self->owner->moby;
    Navigate *nav = moby->nav;
    SensorDogVars *vars = moby->vars;

    if (moby->state == 4) {
        GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(&moby->pos, AnimTranslator_GetFrameTrans__FP14AnimTranslator(&vars->translator),
                                                      nav->trigger, 0, 0.2f);
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->pos, 0, 5);
        SensorDog_Moved__FP4Moby(moby);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.5f, 0.5f, 0);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            moby->state = 5;
            AnimTranslator_Stop__FP14AnimTranslator(&vars->translator);
            Copy(&vars->steer.vel.x, &moby->fwd.x);
            vars->anim = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        }
    } else if (moby->state == 6) {
        moby->delay -= 1.0f;
        if (moby->delay <= 0.0f) {
            if (!self->vtable->can_activate((char *)self + self->vtable->can_activate_delta)) {
                if (CanActivate__20SensorDogState_Lunge(vars->lunge_state)) {
                    SetActiveState__12StateMachineP5State(vars->machine, vars->lunge_state);
                } else {
                    SetActiveState__12StateMachineP5State(vars->machine, vars->chase_state);
                }
            } else {
                moby->state = 5;
                vars->anim = 0;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
            }
        }
    } else {
        VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);
        float t;

        Sub(&vars->steer.dir, target, &moby->pos);
        vars->steer.dir.y = 0.0f;
        NormalizeOr(&vars->steer.dir.x, &moby->fwd.x);
        AccelDescelVec(&vars->steer.vel, &vars->steer.dir, &vars->steer.accel,
                       vars->steer.rate_a, vars->steer.rate_b, vars->steer.rate_c);
        Normalize(&moby->fwd.x, &vars->steer.vel.x);
        Cross(&moby->right.x, &moby->up.x, &moby->fwd.x);
        t = MOBY_GetMobyAnimTime__FPC4Moby(moby);
        if (t >= 0.26666668f && t <= 0.36666667f) {
            if (GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(moby, 0, 1.0f, 1.5f, 0.94f)) {
                float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x01E87BBD, 0xE16F8C2E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int type = ENEMYSTATS_GetAttackType__FUiUiUib(0x01E87BBD, 0xE16F8C2E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x01E87BBD, 0xE16F8C2E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

                ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, damage, type, strength, &moby->pos, &moby->fwd, moby);
            }
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (!self->vtable->can_activate((char *)self + self->vtable->can_activate_delta)) {
                if (CanActivate__20SensorDogState_Lunge(vars->lunge_state)) {
                    SetActiveState__12StateMachineP5State(vars->machine, vars->lunge_state);
                } else {
                    SetActiveState__12StateMachineP5State(vars->machine, vars->chase_state);
                }
            } else {
                moby->delay = D_L01_002ADC38[LEVEL_GetDifficulty__Fv()];
                if (moby->delay > 0.0f) {
                    vars->anim = 5;
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
                    moby->state = 6;
                }
            }
        }
    }
}
