/* func_00131A08 -- 268 bytes.
 *
 * A function of the boot executable at 0x00131A08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the weight table of the discrete cosine transform for a given length:
 * halved cosines from the front and halved sines from the back, over angles up
 * to a quarter of pi. The length is stored beside the table.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB9760.c.
 */

extern float func_00128958(float angle);
extern float func_00128158(float angle);

void func_00131A08(int count, int *table_state, float *table)
{
    table_state[1] = count;
    if (count > 1) {
        int half = count >> 1;
        float step = 0.7853981633974483f / (float)half;
        float midpoint = func_00128958(step * (float)half);
        int i;

        table[0] = midpoint;
        table[half] = midpoint * 0.5f;
        for (i = 1; i < half; i++) {
            float angle = step * (float)i;
            table[i] = func_00128958(angle) * 0.5f;
            table[count - i] = func_00128158(angle) * 0.5f;
        }
    }
}
