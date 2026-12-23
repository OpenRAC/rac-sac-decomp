/* GU_AccelDescelTime__FP4VEC2T0RC4VEC2RC12SpringParamsf -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a two-dimensional value towards its target with a spring, one axis at a time.
 */

typedef struct VEC2 {
    float x; /* 0x0 */
    float y; /* 0x4 */
} VEC2;

typedef struct SpringParams SpringParams;

extern void GU_AccelDescelTime__FPffT0RC12SpringParamsf(float *value, float target, float *velocity,
    const SpringParams *params, float time);

void GU_AccelDescelTime__FP4VEC2T0RC4VEC2RC12SpringParamsf(VEC2 *value, VEC2 *velocity, const VEC2 *target,
    const SpringParams *params, float time)
{
    GU_AccelDescelTime__FPffT0RC12SpringParamsf(&value->x, target->x, &velocity->x, params, time);
    GU_AccelDescelTime__FPffT0RC12SpringParamsf(&value->y, target->y, &velocity->y, params, time);
}
