/* MU_InverseSCurve__Fff -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts a smooth-step curve on the unit interval, with the square-root
 * branches for the two halves of the curve.
 */

extern float sqrtf(float x);

float MU_InverseSCurve__Fff(float x, float y)
{
    float t;

    t = y * 0.5f + (1.0f - y) * x;
    if (t < y)
        return sqrtf(2.0f * y * (1.0f - y) * x);
    if (1.0f - y < t)
        return 1.0f - sqrtf(2.0f * y * (1.0f - y) * (1.0f - x));
    return t;
}
