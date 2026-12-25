/* GU_AccelDescelTime__FPffT0RC12SpringParamsf -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a value towards its target with a damped spring, one step for each 60th
 * of a second in the given time.
 */

typedef struct SpringParams {
    float acceleration;             /* 0x0 */
    float damping;                  /* 0x4 */
    float limit;                    /* 0x8 */
} SpringParams;

void GU_AccelDescelTime__FPffT0RC12SpringParamsf(float *position, float target, float *velocity,
    const SpringParams *params, float time)
{
    unsigned int steps = (unsigned int)(time * (1.0f / 0.016667f));
    unsigned int i;

    for (i = 0; i < steps; i++) {
        *velocity = (target - *position) * params->acceleration - *velocity * params->damping;
        if (*velocity > params->limit)
            *velocity = params->limit;
        else if (*velocity < -params->limit)
            *velocity = -params->limit;
        *position += *velocity;
    }
}
