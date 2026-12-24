/* func_0012DD20 -- 588 bytes.
 *
 * A function of the boot executable at 0x0012DD20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs a discrete cosine transform of the given length in place, forward or
 * inverse by the sign of the direction. Extends the weight and cosine tables
 * first when they are too short.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/ddct.c.
 */

extern void func_0012DF70(int count, int *work, float *weights);
extern void func_00131A08(int count, int *work, float *cosines);
extern void func_00131F38(int count, float *data, int cos_count, const float *cosines);
extern void func_00131CC0(int count, float *data, int *work, int weight_count, const float *weights);
extern void func_00132690(int count, float *data, int cos_count, const float *cosines);
extern void func_00131B18(int count, float *data, int *work, int weight_count, const float *weights);
extern void func_00131E68(int count, float *data, int cos_count, const float *cosines);

void func_0012DD20(int count, int direction, float *data, int *work, float *weights)
{
    int weight_count = work[0];
    int cos_count;
    int i;
    float edge;
    float *cosines;

    if ((weight_count << 2) < count) {
        weight_count = count >> 2;
        func_0012DF70(weight_count, work, weights);
    }
    cos_count = work[1];
    if (cos_count < count) {
        cos_count = count;
        func_00131A08(cos_count, work, weights + weight_count);
    }

    if (direction < 0) {
        edge = data[count - 1];
        for (i = count - 2; i >= 2; i -= 2) {
            float even = data[i];
            float odd = data[i - 1];
            data[i + 1] = even - odd;
            data[i] = even + odd;
        }
        data[1] = data[0] - edge;
        data[0] += edge;
        if (count > 4) {
            func_00131F38(count, data, cos_count, weights + weight_count);
            func_00131CC0(count, data, work + 2, weight_count, weights);
        } else if (count == 4) {
            func_00131CC0(4, data, work + 2, weight_count, weights);
        }
    }

    cosines = weights + weight_count;
    func_00132690(count, data, cos_count, cosines);
    if (direction >= 0) {
        float first;
        float second;

        if (count > 4) {
            func_00131B18(count, data, work + 2, weight_count, weights);
            func_00131E68(count, data, cos_count, cosines);
        } else if (count == 4) {
            func_00131B18(4, data, work + 2, weight_count, weights);
        }
        first = data[0];
        second = data[1];
        data[0] = first + second;
        edge = first - second;
        for (i = 2; i < count; i += 2) {
            float even = data[i];
            float odd = data[i + 1];
            data[i - 1] = even - odd;
            data[i] = even + odd;
        }
        data[count - 1] = edge;
    }
}
