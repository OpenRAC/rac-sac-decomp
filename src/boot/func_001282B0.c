/* func_001282B0 -- 956 bytes.
 *
 * A function of the boot executable at 0x001282B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the arc tangent of a value. It works on the absolute value, takes
 * the reciprocal of a value above one, moves a value above tan(pi/12) by a
 * sixth of pi and evaluates a rational approximation on the remainder. The
 * offsets are then added back for the range and the sign of the value.
 */

static __inline__ float SmallArcTan(float x)
{
    float square = x * x;

    return x * (square * 0.43784973f + 1.68676293f) / (square + 1.68676329f);
}

/* the tangent of the angle less pi/6 */
static __inline__ float TurnBack(float x)
{
    return (x - 0.577350259f) / (x * 0.577350259f + 1.0f);
}

float func_001282B0(float value)
{
    if (value < 0.0f) {
        value = -value;
        if (value > 1.0f) {
            value = 1.0f / value;
            if (value > 0.267949194f)
                return SmallArcTan(TurnBack(value)) - 1.04719758f;
            return SmallArcTan(value) - 1.57079637f;
        }
        if (value > 0.267949194f)
            return -(SmallArcTan(TurnBack(value)) + 0.52359879f);
        return -SmallArcTan(value);
    }
    if (value > 1.0f) {
        value = 1.0f / value;
        if (value > 0.267949194f)
            return 1.04719758f - SmallArcTan(TurnBack(value));
        return 1.57079637f - SmallArcTan(value);
    }
    if (value > 0.267949194f)
        return SmallArcTan(TurnBack(value)) + 0.52359879f;
    return SmallArcTan(value);
}
