/* Update__10NinjaResetf -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the reset animation is over, puts the ninja back at its start position and
 * facing, rebuilds its matrix around the up vector and blends into the first
 * animation. As in the retail code, the w component of the side row is set to zero
 * twice.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                             /* 0x0C */
    Moby *actor;                            /* 0x10 */
} StateMachine;

typedef struct NinjaReset {
    char pad_00[0x4];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x4];
    float startX;                           /* 0x0C */
    float startZ;                           /* 0x10 */
    float facingX;                          /* 0x14 */
    float facingZ;                          /* 0x18 */
} NinjaReset;

extern const VEC4 G_UpVector;
extern float sqrtf(float x);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void RobotNinja_Moved__FP4Moby(Moby *moby);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC4 *up)
{
    Cross(&m->row[0], up, forward);
    m->row[0].w = 0.0f;
    Normalize(&m->row[0]);
    Cross(&m->row[1], &m->row[2], &m->row[0]);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

void Update__10NinjaResetf(NinjaReset *self, float deltaTime)
{
    Moby *moby = self->machine->actor;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 8 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        VEC4 *forward = &moby->matrix.row[2];

        forward->x = self->facingX;
        forward->z = self->facingZ;
        moby->matrix.row[3].x = self->startX;
        moby->matrix.row[3].z = self->startZ;
        BuildBasis(&moby->matrix, forward, &G_UpVector);
        SetAffine(&moby->matrix);
        RobotNinja_Moved__FP4Moby(moby);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    }
}
