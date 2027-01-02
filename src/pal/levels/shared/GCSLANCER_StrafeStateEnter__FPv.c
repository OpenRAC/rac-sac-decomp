/* GCSLANCER_StrafeStateEnter__FPv -- 496 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the strafing state: blends the flight motor out, faces the way the
 * actor was moving and turns the laser on towards the strafe target.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;

typedef struct GCSENEMY_Motor { char pad_00[0x128]; } GCSENEMY_Motor;
typedef struct GCSLASER_Instance { char pad_00[4]; } GCSLASER_Instance;
typedef struct GCSLASER_Type { char pad_00[4]; } GCSLASER_Type;
typedef struct GCSLANCER_Config GCSLANCER_Config;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;       /* 0x000 */
    int state;                          /* 0x004 */
    float timer;                        /* 0x008 */
    VEC3 center;                        /* 0x00C */
    VEC3 up;                            /* 0x018 */
    VEC3 side;                          /* 0x024 */
    char pad_030[8];
    VEC3 velocity;                      /* 0x038 */
    char pad_044[0x74];
    VEC3 pos;                           /* 0x0B8 */
    char pad_0C4[4];
    GCSENEMY_Motor motor;               /* 0x0C8 */
    VEC3 offset;                        /* 0x1F0 */
    char pad_1FC[0x28];
    const GCSLANCER_Config *config;     /* 0x224 */
    char pad_228[0x74];
    float engine;                       /* 0x29C */
    char pad_2A0[0x8C];
    GCSLASER_Instance laser;            /* 0x32C */
} GCSLANCER_Actor;

extern MATRIX43 D_L24_003A3078;
extern const GCSLASER_Type g_gcslancer_laser_type;
extern float sqrtf(float x);
extern void GCSENEMY_IdentityMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(MATRIX43 *matrix, void *data, float dt);
extern char *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(GCSENEMY_Motor *motor,
    void (*update)(MATRIX43 *, void *, float), float rate);
extern void GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3(MATRIX3 *m, const VEC3 *dir);
extern void GCSLANCER_GetStrafeTarget__FP4VEC3PC4VEC3PC16GCSLANCER_Config(VEC3 *target, const VEC3 *from, const GCSLANCER_Config *config);
extern void GCSLASER_Activate__FP17GCSLASER_InstancePC13GCSLASER_TypePC4VEC3(GCSLASER_Instance *laser, const GCSLASER_Type *type, const VEC3 *target);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ const VEC3 *Row(const MATRIX43 *m, int i) { return &m->row[i]; }
static __inline__ float LengthSquared(const VEC3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }

/* Unit vector along v, or the fallback when v is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float length2 = LengthSquared(v);

    if (length2 < 9.5367431640625e-7f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float length = sqrtf(length2);
        float scale = 1.0f / length;

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

void GCSLANCER_StrafeStateEnter__FPv(void *self)
{
    GCSLANCER_Actor *actor = self;
    const GCSLANCER_Config *config = actor->config;
    VEC3 dir;
    MATRIX3 facing;
    VEC3 from;
    VEC3 target;

    actor->timer = 0.0f;
    Subtract(&actor->center, &actor->pos, &actor->offset);
    GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(&actor->motor,
        GCSENEMY_IdentityMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.35f * 25.0f));
    actor->engine = 1.0f;
    NormalizeOr(&dir, &actor->velocity, Row(&D_L24_003A3078, 1));
    GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3(&facing, &dir);
    actor->up = facing.row[1];
    actor->side = facing.row[0];
    Subtract(&from, &actor->pos, &actor->center);
    GCSLANCER_GetStrafeTarget__FP4VEC3PC4VEC3PC16GCSLANCER_Config(&target, &from, config);
    GCSLASER_Activate__FP17GCSLASER_InstancePC13GCSLASER_TypePC4VEC3(&actor->laser, &g_gcslancer_laser_type, &target);
}
