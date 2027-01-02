/* Lvl04Trash_Update__FP4Mobyf -- 608 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a piece of thrown trash with the ball physics and rolls its matrix.
 * Once it has come to rest it fades out and the object is removed.
 *
 * Adapted from rac-sac-decomp src/levels/09_cafeteria/Arena2Trash_Update__FP4Mobyf.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct BALLPHYSICS_Config {
    float gravity;                          /* 0x00 */
    float spinDamping;                      /* 0x04 */
} BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;                    /* 0x00 */
    char pad_01[0xF];
    VEC3 spinAxis;                          /* 0x10 */
    float spinSin;                          /* 0x1C */
    float spinCos;                          /* 0x20 */
    char pad_24[0x14];
} BALLPHYSICS_Body;

typedef struct TrashState {
    BALLPHYSICS_Body body;                  /* 0x00 */
    float alpha;                            /* 0x38 */
    unsigned char thrown;                   /* 0x3C */
} TrashState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    TrashState *state;                      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    unsigned int color;                     /* 0x68 */
} Moby;

typedef struct CollSurfaceInfo {
    int field_00[8];
} CollSurfaceInfo;

struct BALLPHYSICS_Dispatcher;

extern struct BALLPHYSICS_Dispatcher g_lvl04Trash_physics;
extern BALLPHYSICS_Config D_L10_0026E5F0;
extern BALLPHYSICS_Config D_L10_0026E648;

extern float sqrtf(float x);
extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos,
    CollSurfaceInfo *surface, const BALLPHYSICS_Config *config, float radius, float maxSpeed);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *m);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *m);
extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out,
    const MATRIX3 *m, int op, float x, float y, float z, float s, float c);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ void DampSpin(BALLPHYSICS_Body *body, const BALLPHYSICS_Config *config)
{
    float damping = config->spinDamping;
    float c = body->spinCos * damping + (1.0f - damping);
    float s = body->spinSin * damping;
    float length = sqrtf(c * c + s * s);
    float scale = 1.0f / length;

    body->spinCos = c * scale;
    body->spinSin = s * scale;
}

static __inline__ void SimulateBody(BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher,
    VEC3 *pos, CollSurfaceInfo *surface, const BALLPHYSICS_Config *config)
{
    if (body->flags & 4) {
        DampSpin(body, config);
    } else {
        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
            body, dispatcher, pos, surface, config, 0.135f, 250.0f);
    }
}

static __inline__ void RotateAxis(MATRIX3 *out, const MATRIX3 *m, const VEC3 *axis, float s, float c)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(out, m, 0, axis->x, axis->y, axis->z, s, c);
}

void Lvl04Trash_Update__FP4Mobyf(Moby *moby, float dt)
{
    TrashState *state = moby->state;

    switch (moby->mode) {
    case 0: {
        CollSurfaceInfo surface;
        MATRIX3 matrix;

        if (state->thrown) {
            SimulateBody(&state->body, &g_lvl04Trash_physics, (VEC3 *)&moby->matrix.row[3], &surface, &D_L10_0026E5F0);
        } else {
            SimulateBody(&state->body, &g_lvl04Trash_physics, (VEC3 *)&moby->matrix.row[3], &surface, &D_L10_0026E648);
        }
        VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&matrix, &moby->matrix);
        RotateAxis(&matrix, &matrix, &state->body.spinAxis, state->body.spinSin, state->body.spinCos);
        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&moby->matrix, &matrix);
        if (state->body.flags & 4) {
            moby->mode = 1;
            moby->flags |= 0x40;
            moby->color = 0xFFFFFFFF;
            state->alpha = 255.0f;
        }
        break;
    }
    case 1:
        if (state->alpha != 0.0f) {
            state->alpha -= 350.0f * (1.0f / 25.0f);
            if (state->alpha < 0.0f) {
                state->alpha = 0.0f;
            }
            moby->color = ((unsigned int)state->alpha << 24) | (moby->color & 0xFFFFFF);
        } else {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
        break;
    }
}
