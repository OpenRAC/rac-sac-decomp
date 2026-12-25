/* func_00179D48 -- 80 bytes.
 *
 * A function of the boot executable at 0x00179D48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates a matrix by three angles: about z, then y, then x.
 */

extern void func_00179A68(float (*out)[4], float (*in)[4], float angle);
extern void func_00179B58(float (*out)[4], float (*in)[4], float angle);
extern void func_00179C50(float (*out)[4], float (*in)[4], float angle);

void func_00179D48(float (*out)[4], float (*in)[4], float *angles)
{
    func_00179A68(out, in, angles[2]);
    func_00179C50(out, out, angles[1]);
    func_00179B58(out, out, angles[0]);
}
