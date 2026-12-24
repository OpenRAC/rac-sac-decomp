/* MU_SCurve__FPfN20ff -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates an S curve that eases in and out over the given blend length and is
 * straight in between: value, slope and curvature at time t.
 */

void MU_SCurve__FPfN20ff(float *value, float *slope, float *curvature, float t, float blend)
{
    float end = 1.0f - blend;

    if (t < blend) {
        float area = blend * end;
        float curve = 1.0f / area;
        float rate = curve * t;

        *curvature = curve;
        *slope = rate;
        *value = rate * 0.5f * t;
    } else if (t > end) {
        float left = t - 1.0f;
        float area = blend * end;
        float curve = -1.0f / area;
        float rate = curve * left;

        *curvature = curve;
        *slope = rate;
        *value = rate * 0.5f * left + 1.0f;
    } else {
        float rate = 1.0f / end;

        *curvature = 0.0f;
        *slope = rate;
        *value = rate * (t - blend * 0.5f);
    }
}
