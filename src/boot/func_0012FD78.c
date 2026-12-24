/* func_0012FD78 -- 820 bytes.
 *
 * A function of the boot executable at 0x0012FD78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs the remaining passes of a block of the second kind without recursion.
 * It works on the two halves of the block in parallel and divides the part
 * size by four until the parts have at most 128 values, which are then
 * transformed completely.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB7AD0.c.
 */

extern void func_001300B0(int count, float *samples, const float *weights);
extern void func_00130430(int count, float *samples, const float *weights);
extern void func_00132200(int count, float *samples, int weight_count, const float *weights);
extern void func_001325C0(int count, float *samples, int weight_count, const float *weights);

void func_0012FD78(int count, float *samples, int weight_count, const float *weights)
{
    int at;
    int stride;
    int part;
    int half;

    half = count >> 1;
    part = count >> 2;
    while (part > 128) {
        for (stride = part; stride < half; stride *= 4) {
            for (at = stride - part; at < half; at += 2 * stride) {
                func_001300B0(part, samples + at, weights + (weight_count - (part >> 1)));
                func_001300B0(part, samples + (half + at),
                              weights + (weight_count - (part >> 1)));
            }
            for (at = 2 * stride - part; at < half; at += 4 * stride) {
                func_00130430(part, samples + at, weights + (weight_count - part));
                func_00130430(part, samples + (half + at), weights + (weight_count - part));
            }
        }
        part >>= 2;
    }
    for (stride = part; stride < half; stride *= 4) {
        for (at = stride - part; at < half; at += 2 * stride) {
            func_001300B0(part, samples + at, weights + (weight_count - (part >> 1)));
            func_00132200(part, samples + at, weight_count, weights);
            func_001300B0(part, samples + (half + at), weights + (weight_count - (part >> 1)));
            func_00132200(part, samples + (half + at), weight_count, weights);
        }
        for (at = 2 * stride - part; at < half; at += 4 * stride) {
            func_00130430(part, samples + at, weights + (weight_count - part));
            func_001325C0(part, samples + at, weight_count, weights);
            func_00130430(part, samples + (half + at), weights + (weight_count - part));
            func_001325C0(part, samples + (half + at), weight_count, weights);
        }
    }
}
