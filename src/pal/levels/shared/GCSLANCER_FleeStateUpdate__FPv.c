/* GCSLANCER_FleeStateUpdate__FPv -- 388 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns and accelerates the actor along its escape direction, and removes it
 * when its time is up or it is no longer visible.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX43 { MATRIX3 rotation; VEC3 pos; } MATRIX43;

typedef struct GCSLANCER_Type {
    char pad_00[0x14];
    float maxSpeed;                         /* 0x014 */
    float acceleration;                     /* 0x018 */
    char pad_1C[0x0C];
    float engineScale;                      /* 0x028 */
    char pad_2C[0xE0];
    float shieldScale;                      /* 0x10C */
} GCSLANCER_Type;

typedef struct GCSWORLD_Collider { char pad_00[0x74]; } GCSWORLD_Collider;
typedef struct GCSSHIELD_Effect { char pad_00[0x8C]; } GCSSHIELD_Effect;
typedef struct GCSLASER_Instance { char pad_00[0x04]; } GCSLASER_Instance;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    VEC3 direction;                         /* 0x008 */
    float speed;                            /* 0x014 */
    float timer;                            /* 0x018 */
    char pad_01C[0x2C];
    MATRIX43 local;                         /* 0x048 */
    MATRIX43 world;                         /* 0x078 */
    QUAT rotation;                          /* 0x0A8 */
    VEC3 pos;                               /* 0x0B8 */
    unsigned char flags_C4;                 /* 0x0C4 */
    unsigned char flags_C5;                 /* 0x0C5 */
    char pad_0C6[0x136];
    QUAT targetRotation;                    /* 0x1FC */
    float scale;                            /* 0x20C */
    char pad_210[0x04];
    float health;                           /* 0x214 */
    float shield;                           /* 0x218 */
    float armor;                            /* 0x21C */
    float turnSpeed;                        /* 0x220 */
    GCSLANCER_Type *type;                   /* 0x224 */
    GCSWORLD_Collider collider;             /* 0x228 */
    float engine;                           /* 0x29C */
    GCSSHIELD_Effect shieldEffect;          /* 0x2A0 */
    GCSLASER_Instance laser;                /* 0x32C */
} GCSLANCER_Actor;

extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(MATRIX3 *m, const QUAT *q);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void GCSLANCER_FleeStateUpdate__FPv(void *self)
{
    GCSLANCER_Actor *actor = self;
    GCSLANCER_Type *type = actor->type;
    MATRIX43 matrix;

    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&actor->rotation, &actor->turnSpeed, &actor->targetRotation, 15.0f * (1.0f / 25.0f), 0.606530666f);
    actor->speed = Min(actor->speed + type->acceleration, type->maxSpeed);
    AddScaled(&actor->pos, &actor->pos, &actor->direction, actor->speed);
    actor->engine = actor->speed * type->engineScale;

    Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(&matrix.rotation, &actor->rotation);
    matrix.pos = actor->pos;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&actor->world, &actor->local, &matrix);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &actor->world, actor->scale, actor->scale, actor->scale);

    actor->timer -= 1.0f;
    if (!(actor->flags_C5 & 2) || actor->timer < 0.0f) {
        actor->health = 0.0f;
        actor->flags_C4 |= 1;
    }
}
