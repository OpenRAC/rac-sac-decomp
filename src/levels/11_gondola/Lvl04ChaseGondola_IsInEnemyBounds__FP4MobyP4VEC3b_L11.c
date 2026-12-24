/* Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a position lies on the gondola's floor and, on request, moves it back
 * inside.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct GondolaParams *params;   /* 0x54 */
    struct GondolaState *state;     /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const MATRIX4 *m, int hint);

int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *self, VEC3 *pos, int clamp)
{
    MATRIX4 inverse;
    VEC3 local;
    int inside;

    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, &self->matrix, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&local, &inverse, pos);
    inside = 1;
    if (local.x < -2.492f) {
        local.x = -2.492f;
        inside = 0;
    } else if (local.x > 2.492f) {
        local.x = 2.492f;
        inside = 0;
    }
    if (local.z < -6.131f) {
        local.z = -6.131f;
        inside = 0;
    } else if (local.z > 6.131f) {
        local.z = 6.131f;
        inside = 0;
    }
    if (inside) {
        return 1;
    }
    if (clamp) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &self->matrix, &local);
    }
    return 0;
}
