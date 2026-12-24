/* func_0012DF70 -- 544 bytes.
 *
 * A function of the boot executable at 0x0012DF70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the weight table of the Fourier transform for a given length. Stores
 * the length and a second length of 1 in the work array, fills the first level
 * with cosines and sines of one and three times each angle, and derives each
 * smaller level from every second group of the one before.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB5CC8.c.
 */

extern float func_00128958(float angle);
extern float func_00128158(float angle);

void func_0012DF70(int count, int *work, float *weights)
{
    int half;
    int start;
    int next;
    int i;
    float step;
    float corner;
    float angle;
    float triple;
    float first_cos;
    float first_sin;
    float second_cos;
    float second_sin;

    work[0] = count;
    work[1] = 1;
    if (count > 2) {
        half = count >> 1;
        step = 0.78539818525314331f / half;
        corner = func_00128958(step * half);
        weights[0] = 1.0f;
        weights[1] = corner;
        if (half >= 4) {
            weights[2] = 0.5f / func_00128958(step * 2.0f);
            weights[3] = 0.5f / func_00128958(step * 6.0f);
        }
        for (i = 4; i < half; i += 4) {
            angle = step * i;
            weights[i] = func_00128958(angle);
            weights[i + 1] = func_00128158(angle);
            triple = step * (3.0f * i);
            weights[i + 2] = func_00128958(triple);
            weights[i + 3] = func_00128158(triple);
        }
        start = 0;
        while (half > 2) {
            next = start + half;
            half >>= 1;
            weights[next] = 1.0f;
            weights[next + 1] = corner;
            if (half >= 4) {
                first_cos = weights[start + 4];
                second_cos = weights[start + 6];
                weights[next + 2] = 0.5f / first_cos;
                weights[next + 3] = 0.5f / second_cos;
            }
            for (i = 4; i < half; i += 4) {
                first_cos = weights[start + 2 * i];
                first_sin = weights[start + 2 * i + 1];
                second_cos = weights[start + 2 * i + 2];
                second_sin = weights[start + 2 * i + 3];
                weights[next + i] = first_cos;
                weights[next + i + 1] = first_sin;
                weights[next + i + 2] = second_cos;
                weights[next + i + 3] = second_sin;
            }
            start = next;
        }
    }
}
