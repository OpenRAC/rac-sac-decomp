/* Update__20SensorDogState_Chasef -- 2248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the sensor dog's chase: it turns along the path to the target, runs
 * with the motion of its animation, then corrects its heading, attacks or
 * lunges once the target is close enough.
 */

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
} VEC2;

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
    int anim;                    /* 0x14 */
    float travel;                /* 0x18 */
    AnimTranslator translator;   /* 0x1C */
    char machine[0x14];          /* 0x84 */
    unsigned char target_direct; /* 0x98 */
    char pad_99[3];
    VEC2 target;                 /* 0x9C */
    SensorDogSteer run_steer;    /* 0xA4 */
    char pad_E0[0x3C];
    SensorDogSteer wind_steer;   /* 0x11C */
    char pad_158[0x50];
    char attack_state[0x18];     /* 0x1A8 */
    char correct_state[0xC];     /* 0x1C0 */
} SensorDogVars;

typedef struct {
    char pad_00[0x10];
    float anim_speed; /* 0x10 */
} MobyAnimInfo;

typedef struct Moby {
    VEC4 right;          /* 0x00 */
    VEC4 up;             /* 0x10 */
    VEC4 fwd;            /* 0x20 */
    VEC4 pos;            /* 0x30 */
    char pad_40[6];
    unsigned char state; /* 0x46 */
    char pad_47[1];
    MobyAnimInfo *anim;  /* 0x48 */
    char pad_4C[8];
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
} SensorDogState_Chase;

extern float sqrtf(float x);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *nav, const VEC3 *pos, int now);
extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *nav, VEC2 *target, const VEC4 *pos);
extern void GU_AccelDescel2__FPffT0fff(float *cur, float target, float *vel, float accel, float decel, float maxSpeed);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern void GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(VEC4 *pos, const VEC3 *move, Trigger *trigger, float *height, float radius);
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void SensorDog_Moved__FP4Moby(Moby *moby);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float a, float b, unsigned int flags);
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

/* Returns the length the vector had, 0 when the fallback was taken. */
static __inline__ float NormalizeOr(float *v, float *fallback)
{
    float len2;
    float len;
    float inv;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 9.5367432e-07f) {
        Copy(v, fallback);
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v[0] = inv * v[0];
    v[1] = inv * v[1];
    v[2] = inv * v[2];
    return len;
}

static __inline__ float Dot(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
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

static __inline__ void SubFlat(VEC4 *out, VEC2 *a, VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->y - b->z;
}

static __inline__ void AccelDescelVec(VEC4 *cur, VEC4 *target, VEC4 *vel, float a, float b, float c)
{
    GU_AccelDescel2__FPffT0fff(&cur->x, target->x, &vel->x, a, b, c);
    GU_AccelDescel2__FPffT0fff(&cur->y, target->y, &vel->y, a, b, c);
    GU_AccelDescel2__FPffT0fff(&cur->z, target->z, &vel->z, a, b, c);
}

void Update__20SensorDogState_Chasef(SensorDogState_Chase *self, float dt)
{
    Moby *moby = self->owner->moby;
    Navigate *nav = moby->nav;
    SensorDogVars *vars = moby->vars;

    if (moby->state == 2) {
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(nav, ENEMYTARGET_GetTargetPos__FUi(0), 0);
        vars->target_direct = Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(nav, &vars->target, &moby->pos);
        SubFlat(&vars->wind_steer.dir, &vars->target, &moby->pos);
        vars->wind_steer.dir.y = 0.0f;
        NormalizeOr(&vars->wind_steer.dir.x, &moby->fwd.x);
        AccelDescelVec(&vars->wind_steer.vel, &vars->wind_steer.dir, &vars->wind_steer.accel,
                       vars->wind_steer.rate_a, vars->wind_steer.rate_b, vars->wind_steer.rate_c);
        Normalize(&moby->fwd.x, &vars->wind_steer.vel.x);
        Cross(&moby->right.x, &moby->up.x, &moby->fwd.x);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            vars->travel = 0.0f;
            Copy(&vars->run_steer.vel.x, &moby->fwd.x);
            moby->state = 3;
            AnimTranslator_Start__FP14AnimTranslatorb(&vars->translator, 1);
            vars->anim = 0xE;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0xE, 0.125f, 0, 1, 0.0f);
            moby->anim->anim_speed = 2.0f;
        }
    } else if (moby->state == 3) {
        const VEC3 *move;

        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(nav, ENEMYTARGET_GetTargetPos__FUi(0), 0);
        vars->target_direct = Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(nav, &vars->target, &moby->pos);
        SubFlat(&vars->run_steer.dir, &vars->target, &moby->pos);
        vars->run_steer.dir.y = 0.0f;
        NormalizeOr(&vars->run_steer.dir.x, &moby->fwd.x);
        AccelDescelVec(&vars->run_steer.vel, &vars->run_steer.dir, &vars->run_steer.accel,
                       vars->run_steer.rate_a, vars->run_steer.rate_b, vars->run_steer.rate_c);
        Normalize(&moby->fwd.x, &vars->run_steer.vel.x);
        Cross(&moby->right.x, &moby->up.x, &moby->fwd.x);

        move = AnimTranslator_GetFrameTrans__FP14AnimTranslator(&vars->translator);
        vars->travel += sqrtf(move->x * move->x + move->z * move->z);
        GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(&moby->pos, move, nav->trigger, 0, 0.2f);
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->pos, 0, 5);
        SensorDog_Moved__FP4Moby(moby);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.5f, 0.5f, 0);

        if (vars->target_direct) {
            VEC4 dir;
            float dist;
            float facing;

            Sub(&dir, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
            dir.y = 0.0f;
            dist = NormalizeOr(&dir.x, &moby->fwd.x);
            facing = Dot(&moby->fwd.x, &dir.x);
            if (facing < 0.5f && dist <= 3.0f) {
                AnimTranslator_Stop__FP14AnimTranslator(&vars->translator);
                SetActiveState__12StateMachineP5State(vars->machine, vars->correct_state);
            } else if (facing >= 0.94f && vars->travel >= 5.0f && dist <= 2.2f) {
                AnimTranslator_Stop__FP14AnimTranslator(&vars->translator);
                moby->state = 4;
                SetActiveState__12StateMachineP5State(vars->machine, vars->attack_state);
            } else if (facing >= 0.94f && CanActivate__21SensorDogState_Attack(vars->attack_state)) {
                AnimTranslator_Stop__FP14AnimTranslator(&vars->translator);
                moby->state = 5;
                SetActiveState__12StateMachineP5State(vars->machine, vars->attack_state);
            }
        }
    }
}
