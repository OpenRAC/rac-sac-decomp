/* func_00107158 -- 116 bytes.
 *
 * A function of the boot executable at 0x00107158; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a rotation about the Z axis, by an angle in radians, as a 3x3
 * matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/VEC_ConstructRotZMat3__FP7MATRIX3f.c.
 */

typedef struct {
    float m[9];
} MATRIX3;

extern float func_0017AAA0(float x);
extern float func_0017A9B8(float x);

void func_00107158(MATRIX3 *out, float angle) {
    float s = func_0017AAA0(angle);
    float c = func_0017A9B8(angle);

    out->m[0] = c;
    out->m[1] = s;
    out->m[2] = 0.0f;
    out->m[3] = -s;
    out->m[4] = c;
    out->m[5] = 0.0f;
    out->m[6] = 0.0f;
    out->m[7] = 0.0f;
    out->m[8] = 1.0f;
}
