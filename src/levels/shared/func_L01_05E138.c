/* func_L01_05E138 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the largest value measured over a run of shapes, 0 for an empty run.
 */

/* One collision shape; only its size matters here. */
typedef struct Shape {
    char pad_00[0x28];
} Shape;

extern float func_L01_05E1C8(const Shape *shape);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

float func_L01_05E138(const Shape *shape, int count)
{
    const Shape *end = shape + count;

    if (shape != end) {
        float largest = func_L01_05E1C8(shape);

        shape++;
        while (shape != end) {
            float value = func_L01_05E1C8(shape);

            largest = *Max(&largest, &value);
            shape++;
        }
        return largest;
    }
    return 0.0f;
}
