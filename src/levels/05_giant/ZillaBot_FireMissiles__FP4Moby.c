/* ZillaBot_FireMissiles__FP4Moby -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The giant robot fires two missiles, one to each side: each starts at its launch tube, turned away
 * from the robot's back by an angle that depends on the phase of the fight.
 *
 * As in the retail code, the position of a missile is stored after each of its three steps, and the
 * first two stores are overwritten before anything reads them.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC4 m[3];
} MATRIX3;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[6];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    void *state;                            /* 0x58 */
} Moby;

typedef struct ZillaBotState {
    char pad_000[0x19F];
    unsigned char missileCount;             /* 0x19F */
} ZillaBotState;

extern const VEC3 g_zeroVec3;
/* The angle of the missiles for each phase. */
extern const float D_L05_00238EB8[];
/* The launch tubes: distances along the axes of the robot. */
extern const float D_L05_00238E60[][3];
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);
extern Moby *ZillaBotMissile_Launch__FP7MATRIX4Ui(MATRIX4 *matrix, unsigned int index);

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

/* Builds a matrix from its left axis, the opposite of its up axis, its forward axis and its position. */
static __inline__ void SetAxes(MATRIX4 *m, const VEC3 *left, const VEC3 *down, const VEC3 *forward, const VEC3 *pos)
{
    m->left.x = left->x;
    m->left.y = left->y;
    m->left.z = left->z;
    m->up.x = -down->x;
    m->up.y = -down->y;
    m->up.z = -down->z;
    m->forward.x = forward->x;
    m->forward.y = forward->y;
    m->forward.z = forward->z;
    m->pos.x = pos->x;
    m->pos.y = pos->y;
    m->pos.z = pos->z;
    m->left.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

void ZillaBot_FireMissiles__FP4Moby(Moby *self)
{
    ZillaBotState *state = self->state;
    float spread = D_L05_00238EB8[self->phase - 1];
    MATRIX4 base;
    unsigned int i;

    SetAxes(&base, LEFT(self), FORWARD(self), UP(self), &g_zeroVec3);
    for (i = 0; i < 2; i++) {
        MATRIX3 rotation;
        MATRIX4 matrix;

        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&base.up, (i & 1) ? spread : -spread);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&matrix, &base, &rotation);
        AddScaled((VEC3 *)&matrix.pos, POS(self), LEFT(self), D_L05_00238E60[state->missileCount][0]);
        AddScaled((VEC3 *)&matrix.pos, (const VEC3 *)&matrix.pos, UP(self), D_L05_00238E60[state->missileCount][1]);
        AddScaled((VEC3 *)&matrix.pos, (const VEC3 *)&matrix.pos, FORWARD(self), D_L05_00238E60[state->missileCount][2]);
        ZillaBotMissile_Launch__FP7MATRIX4Ui(&matrix, state->missileCount);
        state->missileCount++;
    }
}
