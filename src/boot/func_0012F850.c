/* func_0012F850 -- 528 bytes.
 *
 * A function of the boot executable at 0x0012F850; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs a pass of the second kind over a block and then transforms its four
 * quarters. Above 512 values the first and third quarter get a pass of the
 * first kind and are split again, and the second and fourth quarter are
 * handled by a call to this function; otherwise a routine without recursion
 * finishes the block.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB75A8.c.
 */

extern void func_001300B0(int count, float *samples, const float *weights);
extern void func_00130430(int count, float *samples, const float *weights);
extern void func_00132118(int count, float *samples, int weight_count, const float *weights);
extern void func_0012FA60(int count, float *samples, int weight_count, const float *weights);
extern void func_0012FD78(int count, float *samples, int weight_count, const float *weights);

void func_0012F850(int count, float *samples, int weight_count, const float *weights);

/* The inline copy of func_00132118: the first kind of pass and its four quarters. */
static __inline__ void transform_quarter(int count, float *samples, int weight_count,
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

void func_0012F850(int count, float *samples, int weight_count, const float *weights)
{
    int quarter;

    quarter = count >> 2;
    func_00130430(count, samples, weights + (weight_count - count));
    if (count > 512) {
        transform_quarter(quarter, samples, weight_count, weights);
        func_0012F850(quarter, samples + quarter, weight_count, weights);
        transform_quarter(quarter, samples + 2 * quarter, weight_count, weights);
        func_0012F850(quarter, samples + 3 * quarter, weight_count, weights);
    } else {
        func_0012FD78(count, samples, weight_count, weights);
    }
}
