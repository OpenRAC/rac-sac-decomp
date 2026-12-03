/* FE.REL 0x04FA08, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x04FA4D (116 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

void MU_SCurve__FPfN20f(float *value, float *slope, float *curvature, float t)
{
    if (t < 0.5f) {
        *curvature = 4.0f;
        *slope = t * 4.0f;
        *value = 2.0f * t * t;
        return;
    }

    t -= 1.0f;
    *curvature = -4.0f;
    *slope = t * -4.0f;
    *value = 1.0f - 2.0f * t * t;
}
