void GU_AccelDescel2__FPffT0fff(float *position, float *velocity, float target,
    float acceleration, float damping, float limit)
{
    float next_velocity;
    float previous_velocity = *velocity;

    next_velocity = previous_velocity
                    + ((target - *position) * acceleration - previous_velocity * damping);
    *velocity = next_velocity;
    if (limit < next_velocity || (limit = -limit, next_velocity < limit))
        *velocity = limit;

    *position += *velocity;
}
