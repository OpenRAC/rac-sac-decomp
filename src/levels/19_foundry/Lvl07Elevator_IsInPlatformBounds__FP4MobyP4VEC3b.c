/* Lvl07Elevator_IsInPlatformBounds__FP4MobyP4VEC3b -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a point lies on the platform, a square of 8 units around the
 * elevator; on request moves a point outside to the edge.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const MATRIX4 *in, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

int Lvl07Elevator_IsInPlatformBounds__FP4MobyP4VEC3b(Moby *self, VEC3 *point, int clamp)
{
    MATRIX4 inverse;
    VEC3 local;
    int inside;

    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, &self->matrix, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&local, &inverse, point);
    inside = 1;
    if (local.x < -4.0f) {
        local.x = -4.0f;
        inside = 0;
    } else if (local.x > 4.0f) {
        local.x = 4.0f;
        inside = 0;
    }
    if (local.z < -4.0f) {
        local.z = -4.0f;
        inside = 0;
    } else if (local.z > 4.0f) {
        local.z = 4.0f;
        inside = 0;
    }
    if (!inside) {
        if (clamp) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(point, &self->matrix, &local);
        }
        return 0;
    }
    return 1;
}
