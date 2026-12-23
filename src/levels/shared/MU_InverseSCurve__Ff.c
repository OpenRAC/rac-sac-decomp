/* MU_InverseSCurve__Ff -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverse of a smooth S-shaped curve on the unit interval: takes the
 * square root of half the input, measured from the nearer end of the curve.
 */

extern float sqrtf(float);

float MU_InverseSCurve__Ff(float x)
{
    float half = x * 0.5f;

    if (half + 0.25f < 0.5f) {
        return sqrtf(half);
    }
    return 1.0f - sqrtf(0.5f - half);
}
