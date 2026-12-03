/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/levels/15_giant_clank_metalis/LEVEL_15_128A48.c
 */

/* Computes the two projected weights used by the color fade. */
void MU_AlphaCurveSetup__FP13MU_AlphaCurveff(float *out, float a, float b)
{
    float bb = b * b;
    float x = 1.0f - a;
    float b1 = b - 1.0f;
    float xb = x * b;
    float x1 = x - 1.0f;
    float xx = x * x;
    float y = 1.0f - x;
    float denom = (xb * x1) * b1;
    float first = (xx + xb) + bb;
    float second = y - b;
    float inv = 1.0f / denom;

    out[1] = second * inv;
    out[0] = (first - 1.0f) * inv;
}
