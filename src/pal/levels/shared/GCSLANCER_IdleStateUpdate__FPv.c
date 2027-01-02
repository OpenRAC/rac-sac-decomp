/* GCSLANCER_IdleStateUpdate__FPv -- 1280 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets a lancer hover around its home: it springs to its current spot, picks a
 * new one on the other side of the home every now and then, and changes state
 * once it is at rest and its attack or its stay is due.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    float attackTimer;                      /* 0x008 */
    float moveTimer;                        /* 0x00C */
    VEC3 velocity;                          /* 0x010 */
    VEC3 target;                            /* 0x01C */
    char pad_028[0x80];
    QUAT rotation;                          /* 0x0A8 */
    VEC3 pos;                               /* 0x0B8 */
    char pad_0C4[0x12C];
    VEC3 home;                              /* 0x1F0 */
    QUAT targetRotation;                    /* 0x1FC */
    float scale;                            /* 0x20C */
    float timer;                            /* 0x210 */
    char pad_214[0x0C];
    float turnSpeed;                        /* 0x220 */
} GCSLANCER_Actor;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    void (*destroy)(GCSLANCER_Actor *self); /* 0x04 */
    void (*enter)(GCSLANCER_Actor *self);   /* 0x08 */
    void (*leave)(GCSLANCER_Actor *self);   /* 0x0C */
    int rest[3];                            /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
} StateTable;

extern StateTable D_L24_0025B778;
extern const MATRIX3 D_L24_003A3078;

extern int rand(void);
extern float atan2f(float y, float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target,
    float strength, float damping);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(VEC3 *out,
    const MATRIX3 *m, const VEC3 *v, int hint);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3(MATRIX3 *m, const VEC3 *dir);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *q, const MATRIX3 *m);

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float VEC_LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void VEC_Normalize(VEC3 *out, const VEC3 *v)
{
    float length = sqrtf(VEC_LengthSquared(v));
    float scale = 1.0f / length;

    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* Draws a value to its target like a critically damped spring. */
static __inline__ void SpringUpdate(float *value, float *speed, float target, float rate, float decay)
{
    float offset = *value - target;
    float push = (*speed + offset * rate) * decay;
    float next = push + offset * decay;

    *speed = push - next * rate;
    *value = next + target;
}

static __inline__ void VEC_SpringUpdate(VEC3 *value, VEC3 *speed, const VEC3 *target, float rate,
    float decay)
{
    int i;

    for (i = 0; i < 3; i++) {
        SpringUpdate(&(&value->x)[i], &(&speed->x)[i], (&target->x)[i], rate, decay);
    }
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomFloat(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * Random01();
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159265f) {
        angle -= 6.2831853f;
    } else if (angle < -3.14159265f) {
        angle += 6.2831853f;
    }
    return angle;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

static __inline__ void ChangeState(GCSLANCER_Actor *self, int state)
{
    const StateInfo *info = &D_L24_0025B778.states[self->state];

    if (info->leave != 0) {
        info->leave(self);
    }
    self->state = state;
    info = &D_L24_0025B778.states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

void GCSLANCER_IdleStateUpdate__FPv(void *self)
{
    GCSLANCER_Actor *actor = self;
    int moving;
    int canMove;
    float attackTimer;
    float moveTimer;

    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&actor->rotation, &actor->turnSpeed,
        &actor->targetRotation, 15.0f * (1.0f / 25.0f), 0.60653067f);
    VEC_SpringUpdate(&actor->pos, &actor->velocity, &actor->target, 8.0f * (1.0f / 25.0f), 0.76592833f);
    moving = VEC_LengthSquared(&actor->velocity) > (1.0f / 25.0f) * (1.0f / 25.0f);
    canMove = 1;

    if (actor->timer < 0.0f) {
        if (moving) {
            canMove = 0;
        } else {
            ChangeState(actor, 1);
            return;
        }
    }
    attackTimer = actor->attackTimer - 1.0f;
    if (attackTimer <= 0.0f) {
        if (!moving) {
            ChangeState(actor, 3);
            return;
        }
        canMove = 0;
    }
    moveTimer = actor->moveTimer - 1.0f;
    actor->attackTimer = attackTimer;

    if (moveTimer < 0.0f && canMove) {
        const MATRIX3 *world = &D_L24_003A3078;
        VEC3 offset;
        VEC3 local;
        VEC3 spot;
        VEC3 move;
        VEC3 dir;
        MATRIX3 facing;
        float angle;
        float radius;
        float sine;
        float cosine;

        VEC_Sub(&offset, &actor->pos, &actor->home);
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&local, world, &offset, 0);
        angle = atan2f(local.y, local.x) + 3.14159265f - 1.57079633f;
        angle += Random01() * 3.14159265f;
        angle = WrapAngle(angle);
        radius = actor->scale * (Random01() + 3.0f);
        SinCos(angle, &sine, &cosine);
        spot.x = cosine * radius;
        spot.y = sine * radius;
        spot.z = 0.0f;
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&move, world, &spot);
        VEC_Add(&actor->target, &actor->home, &move);
        actor->moveTimer = RandomFloat(0.5f * 25.0f, 5.0f / 6.0f * 25.0f);
        VEC_Normalize(&dir, &move);
        GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3(&facing, &dir);
        Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&actor->targetRotation, &facing);
    } else {
        actor->moveTimer = moveTimer;
    }
}
