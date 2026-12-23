/* GiantQwarkChargePad_UpdateType__FP8MobyType -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scrolls the two texture offsets of the charge pad in opposite directions,
 * wrapped to the range 0 to 1.
 */

typedef struct MobyType MobyType;

extern float D_L05_00203418;
extern float D_L05_0020341C;

/* Adds delta, wraps the value to the range min to max and returns it. */
static __inline__ float AddWrapped(float *value, float delta, float min, float max)
{
    float x;

    *value += delta;
    x = *value;
    if (x < min) {
        x = *value = max - (min - x);
    } else if (x > max) {
        x = *value = x - max + min;
    }
    return x;
}

void GiantQwarkChargePad_UpdateType__FP8MobyType(MobyType *type)
{
    AddWrapped(&D_L05_00203418, 0.01f, 0.0f, 1.0f);
    AddWrapped(&D_L05_0020341C, -0.01f, 0.0f, 1.0f);
}
