/* func_L03_135598 -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends five floats from one of three sources by a per-lane coefficient:
 * a zero coefficient takes the source value, a -1000 coefficient takes the
 * alternate table, anything else scales the fixed table.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_057428.c.
 */

extern float D_L03_002D8BA8[];

void func_L03_135598(float *dst, char *base, float *coef, int count)
{
    char *alt = base + 0xD70;
    float *src = (float *)(base + 0xD84);
    int i;

    for (i = 0; i < 5; i++) {
        float weight;
        float value;

        if (i >= count) {
            value = src[i];
        } else {
            weight = coef[i];
            if (weight == 0.0f)
                value = src[i];
            else if (weight == -1000.0f)
                value = *(float *)(alt + (i << 2));
            else
                value = D_L03_002D8BA8[i] * weight;
        }
        dst[i] = value;
    }
}
