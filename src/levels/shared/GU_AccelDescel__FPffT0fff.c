void GU_AccelDescel__FPffT0fff(float *position, float *velocity, float target,
    float acceleration, float damping, float limit)
{
    float next_velocity;

    next_velocity = (target - *position) * acceleration - *velocity * damping;
    *velocity = next_velocity;
    if (limit < next_velocity || (limit = -limit, next_velocity < limit))
        *velocity = limit;

    *position += *velocity;
}
