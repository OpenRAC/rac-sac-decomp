/* func_001072A8 -- 72 bytes.
 *
 * A function of the boot executable at 0x001072A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates a vector about an axis, given as a vector, by an angle in radians.
 * The output may be the input vector.
 */

typedef struct {
    float m[16];
} MATRIX4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern void func_00106D30(void *a0, float *a1, float v);
extern void func_00109E38(VEC3 *out, const MATRIX4 *mat, const VEC3 *v);

void func_001072A8(VEC3 *out, const VEC3 *v, float *axis, float angle)
{
    MATRIX4 rotation;

    func_00106D30(&rotation, axis, angle);
    func_00109E38(out, &rotation, v);
}
