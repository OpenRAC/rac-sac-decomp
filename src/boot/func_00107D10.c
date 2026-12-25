/* func_00107D10 -- 56 bytes.
 *
 * A function of the boot executable at 0x00107D10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies the 3 by 3 part of a 4 by 4 matrix in place by a rotation about
 * the axis x, y, z, by an angle in radians. The fourth column and the
 * translation row keep their values.
 */

typedef struct {
    float m[9];
} MATRIX3;

extern void func_00106F08(void *out, float x, float y, float z, float v);
extern void func_001099B0(float *o, float *a, float *b);

void func_00107D10(float *m, float x, float y, float z, float angle)
{
    MATRIX3 rotation;

    func_00106F08(&rotation, x, y, z, angle);
    func_001099B0(m, m, rotation.m);
}
