/* func_0012FA60 -- 788 bytes.
 *
 * A function of the boot executable at 0x0012FA60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs the remaining passes of a block of the first kind without recursion. It
 * divides the part size by four until the parts have at most 128 values. At
 * each size it runs passes of the first and second kind over the parts that
 * need them, and the smallest parts are then transformed completely.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB77B8.c.
 */

extern void func_001300B0(int count, float *samples, const float *weights);
extern void func_00130430(int count, float *samples, const float *weights);
extern void func_00132200(int count, float *samples, int weight_count, const float *weights);
extern void func_001325C0(int count, float *samples, int weight_count, const float *weights);

void func_0012FA60(int count, float *samples, int weight_count, const float *weights)
{
    int at;
    int stride;
    int part;

    part = count >> 2;
    while (part > 128) {
        for (stride = part; stride < count; stride *= 4) {
            for (at = stride - part; at < count; at += 4 * stride) {
                func_001300B0(part, samples + at, weights + (weight_count - (part >> 1)));
                func_00130430(part, samples + (stride + at), weights + (weight_count - part));
                func_001300B0(part, samples + (2 * stride + at),
                              weights + (weight_count - (part >> 1)));
            }
        }
        func_001300B0(part, samples + (count - part), weights + (weight_count - (part >> 1)));
        part >>= 2;
    }
    for (stride = part; stride < count; stride *= 4) {
        for (at = stride - part; at < count; at += 4 * stride) {
            func_001300B0(part, samples + at, weights + (weight_count - (part >> 1)));
            func_00132200(part, samples + at, weight_count, weights);
            func_00130430(part, samples + (stride + at), weights + (weight_count - part));
            func_001325C0(part, samples + (stride + at), weight_count, weights);
            func_001300B0(part, samples + (2 * stride + at),
                          weights + (weight_count - (part >> 1)));
            func_00132200(part, samples + (2 * stride + at), weight_count, weights);
        }
    }
    func_001300B0(part, samples + (count - part), weights + (weight_count - (part >> 1)));
    func_00132200(part, samples + (count - part), weight_count, weights);
}
