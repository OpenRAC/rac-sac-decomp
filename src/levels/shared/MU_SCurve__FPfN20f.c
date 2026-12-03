void MU_SCurve__FPfN20f(float *value, float *slope, float *curvature, float t)
{
    float distance_from_end;

    if (t < 0.5f) {
        *curvature = 4.0f;
        *slope = t * 4.0f;
        *value = 2.0f * t * t;
        return;
    }

    distance_from_end = t - 1.0f;
    *curvature = -4.0f;
    *slope = distance_from_end * -4.0f;
    *value = 1.0f - (2.0f * distance_from_end * distance_from_end);
}
