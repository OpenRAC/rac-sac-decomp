/* func_00132118 -- 232 bytes.
 *
 * A function of the boot executable at 0x00132118; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs one split-radix pass over the samples and then transforms the four
 * quarters. Above 512 values it calls itself for three quarters and a separate
 * routine for the second one; otherwise a base routine finishes the block.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB9E70.c.
 */

extern void func_001300B0(int count, float *samples, const float *weights);
extern void func_0012F850(int count, float *samples, int weight_count,
                          const float *weights);
extern void func_0012FA60(int count, float *samples, int weight_count,
                          const float *weights);

void func_00132118(int count, float *samples, int weight_count,
                    const float *weights)
{
    int quarter = count >> 2;

    func_001300B0(count, samples, weights + (weight_count - 2 * quarter));
    if (count > 512) {
        func_00132118(quarter, samples, weight_count, weights);
        func_0012F850(quarter, samples + quarter, weight_count, weights);
        func_00132118(quarter, samples + 2 * quarter, weight_count, weights);
        func_00132118(quarter, samples + 3 * quarter, weight_count, weights);
    } else {
        func_0012FA60(count, samples, weight_count, weights);
    }
}
