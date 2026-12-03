void GU_AccelDescel_Ang__FPffT0fff(float *position, float *velocity, float target,
    float acceleration, float damping, float limit)
{
    float next_velocity;
    float difference = target - *position;
    float updated_position;

    if (difference > 3.1415927f)
        difference -= 6.2831855f;
    else if (difference < -3.1415927f)
        difference += 6.2831855f;

    next_velocity = difference * acceleration - *velocity * damping;
    *velocity = next_velocity;
    if (limit < next_velocity || (limit = -limit, next_velocity < limit))
        *velocity = limit;

    updated_position = *position + *velocity;
    *position = updated_position;
    if (updated_position > 3.1415927f) {
        *position = updated_position - 6.2831855f;
        return;
    }
    if (updated_position < -3.1415927f)
        *position = updated_position + 6.2831855f;
}
