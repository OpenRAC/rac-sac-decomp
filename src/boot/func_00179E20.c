/* func_00179E20 -- 176 bytes.
 *
 * A function of the boot executable at 0x00179E20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a camera matrix from a position, a view direction and an up direction:
 * makes the three axes, moves them to the position and inverts the result.
 */

extern void func_00179180(float *out, float *a, float *b);
extern void func_00179260(float *out, float *in);
extern void func_00179368(float (*out)[4], float (*in)[4]);
extern void func_00179720(float (*out)[4], float (*in)[4], float *offset);
extern void func_00179998(float (*out)[4]);

void func_00179E20(float (*out)[4], float *position, float *forward, float *up)
{
    float axes[4][4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));

    func_00179998(axes);
    func_00179180(side, up, forward);
    func_00179260(axes[0], side);
    func_00179260(axes[2], forward);
    func_00179180(axes[1], axes[2], axes[0]);
    func_00179720(axes, axes, position);
    func_00179368(out, axes);
}
