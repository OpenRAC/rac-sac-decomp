struct GCS_Curve;
struct GCS_CurveInterpolator;

extern float GCSUTIL_GetCurveTravelDistance__FPC9GCS_CurvePC21GCS_CurveInterpolatorT1(
    const struct GCS_Curve *curve, const struct GCS_CurveInterpolator *from,
    const struct GCS_CurveInterpolator *to);

float GCSUTIL_GetCurveTravelTime__FPC9GCS_CurvePC21GCS_CurveInterpolatorT1f(
    const struct GCS_Curve *curve, const struct GCS_CurveInterpolator *from,
    const struct GCS_CurveInterpolator *to, float speed)
{
    return GCSUTIL_GetCurveTravelDistance__FPC9GCS_CurvePC21GCS_CurveInterpolatorT1(
        curve, from, to) / speed;
}
