/* GU_AccelDescel_AngTime__FPffT0ffff -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns an angle towards its target the short way round with a damped spring,
 * one step for each 60th of a second in the given time.
 */

void GU_AccelDescel_AngTime__FPffT0ffff(float *position, float target, float *velocity,
    float acceleration, float damping, float limit, float time)
{
    unsigned int steps = (unsigned int)(time * (1.0f / 0.016667f));
    unsigned int i;
    float difference;

    for (i = 0; i < steps; i++) {
        difference = target - *position;
        if (difference > 3.1415927f)
            difference -= 6.2831855f;
        else if (difference < -3.1415927f)
            difference += 6.2831855f;

        *velocity = difference * acceleration - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;

        *position += *velocity;
        if (*position > 3.1415927f)
            *position -= 6.2831855f;
        else if (*position < -3.1415927f)
            *position += 6.2831855f;
    }
}
