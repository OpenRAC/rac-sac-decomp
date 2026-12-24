/* func_00107040 -- 40 bytes.
 *
 * A function of the boot executable at 0x00107040; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a packed 3 by 3 rotation matrix from an axis vector and an angle, by
 * passing the three components of the axis and the angle to the function that
 * takes them separately.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_123DC8.c.
 */

extern void func_00106F08(void *out, float x, float y, float z, float v);

void func_00107040(void *a0, float *a1, float v)
{
    func_00106F08(a0, a1[0], a1[1], a1[2], v);
}
