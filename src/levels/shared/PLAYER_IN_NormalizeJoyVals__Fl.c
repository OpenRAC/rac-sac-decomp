/* PLAYER_IN_NormalizeJoyVals__Fl -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps a raw stick value (0 to 255) to the range 1 to -1, with a dead zone of 0.15
 * around the centre and a squared response that keeps the sign. Both sign branches end
 * with the same division by 0.85, whose divisor is loaded in each of them.
 */

extern float fabsf(float x);

float PLAYER_IN_NormalizeJoyVals__Fl(long raw)
{
    float sign = 1.0f;
    float value = ((float)raw * (1.0f / 255.0f) - 0.5f) * -2.0f;

    if (fabsf(value) < 0.15f) {
        value = 0.0f;
    } else {
        if (value < 0.0f) {
            sign = -1.0f;
            value += 0.15f;
            value = value / 0.85f;
        } else {
            value -= 0.15f;
            value = value / 0.85f;
        }
    }
    return value * value * sign;
}
