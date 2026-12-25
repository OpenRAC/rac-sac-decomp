/* GCSUTIL_MoveCurveInterpolator__FP21GCS_CurveInterpolatorPC9GCS_CurvefbT3 -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an interpolator along a curve by a signed distance, optionally looping
 * and running the payloads of the points it passes. The result is dropped when
 * a payload has already moved the interpolator the other way. The interpolator is
 * saved whole at the start, but the distance in that copy is never read.
 */

struct GCS_CurvePoint;

typedef struct GCS_Payload {
    struct GCS_Payload *next; /* 0x00 */
    int kind;                 /* 0x04 */
    void (*process)(struct GCS_Payload *payload, const struct GCS_CurvePoint *point); /* 0x08 */
} GCS_Payload;

typedef struct GCS_CurvePoint {
    char pad_00[0x2C];
    float length;          /* 0x2C, to the next point */
    char pad_30[0x4];
    GCS_Payload *payloads; /* 0x34 */
} GCS_CurvePoint; /* 0x38 */

typedef struct GCS_Curve {
    GCS_CurvePoint *points; /* 0x00 */
    int count;              /* 0x04 */
} GCS_Curve;

typedef struct GCS_CurveInterpolator {
    int index;      /* 0x00 */
    float distance; /* 0x04, from the point */
} GCS_CurveInterpolator;

static __inline__ void ProcessPayloads(const GCS_CurvePoint *point)
{
    GCS_Payload *payload;

    for (payload = point->payloads; payload != 0; payload = payload->next) {
        payload->process(payload, point);
    }
}

void GCSUTIL_MoveCurveInterpolator__FP21GCS_CurveInterpolatorPC9GCS_CurvefbT3(GCS_CurveInterpolator *interpolator,
    const GCS_Curve *curve, float distance, int loop, int process)
{
    GCS_CurveInterpolator previous = *interpolator;
    const GCS_CurvePoint *points = curve->points;
    int count = curve->count;
    int index = interpolator->index;
    float position = interpolator->distance + distance;

    if (distance > 0.0f) {
        int last = count - 2;

        if (index == -1) {
            index = 0;
            if (process) {
                ProcessPayloads(&points[0]);
            }
        }
        while (1) {
            float length = points[index].length;

            if (position < length) {
                break;
            }
            position -= length;
            if (index == last) {
                if (loop) {
                    index = 0;
                } else {
                    position = length;
                    break;
                }
            } else {
                index++;
            }
            if (process) {
                ProcessPayloads(&points[index]);
            }
        }
    } else {
        while (!(position > 0.0f)) {
            if (index <= 0) {
                if (loop) {
                    index = count - 2;
                } else {
                    position = 0.0f;
                    break;
                }
            } else {
                index--;
            }
            position += points[index].length;
        }
    }

    if ((distance > 0.0f && interpolator->index >= previous.index)
        || (distance < 0.0f && interpolator->index <= previous.index)) {
        interpolator->index = index;
        interpolator->distance = position;
    }
}
