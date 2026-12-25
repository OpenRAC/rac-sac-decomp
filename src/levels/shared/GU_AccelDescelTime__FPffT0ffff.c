/* GU_AccelDescelTime__FPffT0ffff -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a value towards its target with a damped spring, one step for each 60th
 * of a second in the given time.
 */

void GU_AccelDescelTime__FPffT0ffff(float *position, float target, float *velocity,
    float acceleration, float damping, float limit, float time)
{
    unsigned int steps = (unsigned int)(time * (1.0f / 0.016667f));
    unsigned int i;

    for (i = 0; i < steps; i++) {
        *velocity = (target - *position) * acceleration - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *position += *velocity;
    }
}
