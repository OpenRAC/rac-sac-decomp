/* Begin__20SensorDogState_Death -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the sensor dog's death: it turns to face the target, is marked as dead and
 * plays its death animation, moved by the animation itself. The height of the facing
 * direction is stored first and then overwritten with zero.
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

typedef struct {
    char pad_00[0x68];
} AnimTranslator;

typedef struct Trigger Trigger;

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
    AnimTranslator translator;  /* 0x1C */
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
    char pad_5C[8];
    unsigned int flags;  /* 0x64 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} SensorDogOwner;

typedef struct {
    char pad_00[4];
    SensorDogOwner *owner; /* 0x04 */
} SensorDogState_Death;

extern const VEC3 G_AtVector;

extern float sqrtf(float x);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367432e-07f) {
        Copy(v, fallback);
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

static __inline__ void Cross(VEC3 *o, const VEC3 *a, const VEC3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Sub(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Begin__20SensorDogState_Death(SensorDogState_Death *self)
{
    Moby *moby = self->owner->moby;
    SensorDogVars *vars = moby->vars;

    moby->flags |= 8;
    Sub(&moby->fwd, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
    moby->fwd.y = 0.0f;
    NormalizeOr((VEC3 *)&moby->fwd, &G_AtVector);
    Cross((VEC3 *)&moby->right, (const VEC3 *)&moby->up, (const VEC3 *)&moby->fwd);
    AnimTranslator_Start__FP14AnimTranslatorb(&vars->translator, 1);
    vars->anim = 1;
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 1, 0.0f);
}
