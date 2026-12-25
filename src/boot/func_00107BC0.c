/* func_00107BC0 -- 56 bytes.
 *
 * A function of the boot executable at 0x00107BC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies a 4 by 4 matrix in place by a rotation about the Z axis, by an
 * angle in radians.
 */

typedef struct {
    float m[16];
} MATRIX4;

extern void func_00106E78(MATRIX4 *matrix, float angle);
extern void func_001089A8(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

void func_00107BC0(MATRIX4 *m, float angle)
{
    MATRIX4 rotation;

    func_00106E78(&rotation, angle);
    func_001089A8(m, m, &rotation);
}
