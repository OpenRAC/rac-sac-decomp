/* func_00179ED0 -- 192 bytes.
 *
 * A function of the boot executable at 0x00179ED0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a light direction matrix: each of the three directions is negated and
 * normalized into a row, the last row is set to 0, 0, 0, 1 and the matrix is
 * transposed.
 */

extern void func_00179260(float *out, float *in);
extern void func_001792E0(float (*out)[4], float (*in)[4]);
extern void func_001796B8(float *out, float *in, float scale);

void func_00179ED0(float (*out)[4], float *light0, float *light1, float *light2)
{
    float direction[4] __attribute__((aligned(16)));

    func_001796B8(direction, light0, -1.0f);
    func_00179260(out[0], direction);
    func_001796B8(direction, light1, -1.0f);
    func_00179260(out[1], direction);
    func_001796B8(direction, light2, -1.0f);
    func_00179260(out[2], direction);
    out[3][0] = out[3][1] = out[3][2] = 0.0f;
    out[3][3] = 1.0f;
    func_001792E0(out, out);
}
