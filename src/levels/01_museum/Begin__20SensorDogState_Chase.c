/* Begin__20SensorDogState_Chase -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the sensor dog's chase: it finds the way to the target and picks a turn
 * when the dog faces away from it, else a wind-up or an immediate run.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/Update__20SensorDogState_Chasef.c.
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
extern int rand(void);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *nav, const VEC3 *pos, int now);
extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *nav, VEC2 *target, const VEC4 *pos);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);

static __inline__ void Copy(float *out, float *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static __inline__ void SubFlat(VEC2 *out, VEC2 *a, VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->z;
}

static __inline__ void NormalizeFlatOr(VEC2 *v, VEC4 *fallback)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y;
    if (len2 < 9.5367432e-07f) {
        v->x = fallback->x;
        v->y = fallback->z;
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
    }
}

static __inline__ float DotFlat(VEC4 *a, VEC2 *b)
{
    return a->x * b->x + a->z * b->y;
}

void Begin__20SensorDogState_Chase(SensorDogState_Chase *self)
{
    Moby *moby = self->owner->moby;
    Navigate *nav = moby->nav;
    SensorDogVars *vars = moby->vars;
    VEC2 dir;
    float ahead;
    float side;

    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(nav, ENEMYTARGET_GetTargetPos__FUi(0), 0);
    vars->target_direct = Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(nav, &vars->target, &moby->pos);
    SubFlat(&dir, &vars->target, &moby->pos);
    NormalizeFlatOr(&dir, &moby->fwd);
    ahead = DotFlat(&moby->fwd, &dir);
    side = DotFlat(&moby->right, &dir);
    if (ahead <= 0.0f) {
        moby->state = 2;
        Copy(&vars->wind_steer.vel.x, &moby->fwd.x);
        if (side >= 0.0f) {
            vars->anim = 0x11;
        } else {
            vars->anim = 0x13;
        }
    } else if (ahead <= 0.94f) {
        moby->state = 2;
        Copy(&vars->wind_steer.vel.x, &moby->fwd.x);
        if (side >= 0.0f) {
            vars->anim = 0x10;
        } else {
            vars->anim = 0x12;
        }
    } else if (rand() * 4.6566128730773926e-10f < 0.5f) {
        Copy(&vars->wind_steer.vel.x, &moby->fwd.x);
        moby->state = 2;
        vars->anim = 3;
    } else {
        vars->travel = 0.0f;
        Copy(&vars->run_steer.vel.x, &moby->fwd.x);
        moby->state = 3;
        AnimTranslator_Start__FP14AnimTranslatorb(&vars->translator, 1);
        vars->anim = 0xE;
    }
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, vars->anim, 0.125f, 0, 1, 0.0f);
    moby->anim->anim_speed = 2.0f;
}
