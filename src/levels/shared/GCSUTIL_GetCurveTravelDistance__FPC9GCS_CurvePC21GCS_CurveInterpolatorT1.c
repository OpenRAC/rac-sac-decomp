/* GCSUTIL_GetCurveTravelDistance__FPC9GCS_CurvePC21GCS_CurveInterpolatorT1 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the distance along the curve between two interpolators, the second
 * one being at or after the first.
 */

typedef struct GCS_CurvePoint {
    char pad_00[0x2C];
    float length; /* 0x2C, to the next point */
    char pad_30[0x8];
} GCS_CurvePoint; /* 0x38 */

typedef struct GCS_Curve {
    GCS_CurvePoint *points; /* 0x00 */
} GCS_Curve;

typedef struct GCS_CurveInterpolator {
    int index;      /* 0x00 */
    float distance; /* 0x04, from the point */
} GCS_CurveInterpolator;

float GCSUTIL_GetCurveTravelDistance__FPC9GCS_CurvePC21GCS_CurveInterpolatorT1(const GCS_Curve *curve,
    const GCS_CurveInterpolator *from, const GCS_CurveInterpolator *to)
{
    const GCS_CurvePoint *points = curve->points;
    float travel;

    if (from->index == to->index) {
        travel = to->distance - from->distance;
    } else {
        const GCS_CurvePoint *end = &points[to->index];
        const GCS_CurvePoint *point;

        travel = points[from->index].length - from->distance;
        for (point = &points[from->index] + 1; point != end; point++) {
            travel += point->length;
        }
        travel += to->distance;
    }
    return travel;
}
