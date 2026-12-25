/* func_00107BF8 -- 56 bytes.
 *
 * A function of the boot executable at 0x00107BF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies a 4 by 4 matrix in place by a rotation about the axis x, y, z, by
 * an angle in radians.
 */

typedef struct {
    float m[16];
} MATRIX4;

extern void func_00106BD8(void *out, float x, float y, float z, float v);
extern void func_001089A8(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

void func_00107BF8(MATRIX4 *m, float x, float y, float z, float angle)
{
    MATRIX4 rotation;

    func_00106BD8(&rotation, x, y, z, angle);
    func_001089A8(m, m, &rotation);
}
