/* func_L03_135270 -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point of a path at a distance from its start.  A closed path wraps
 * around at both ends, an open one fails beyond its end.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Curve {
    char pad_00[8];
    float *lengths;                 /* 0x08 */
    char pad_0C[4];
    float total;                    /* 0x10 */
    unsigned short count;           /* 0x14 */
} Curve;

extern unsigned char GU_CurveIsClosed__FPC5Curvef(const Curve *curve, float tolerance);
extern float func_L03_135238(const Curve *curve, int count, float sum);
extern int GU_GetPathOfs__FP4VEC3PC5CurvefPfPiT3b(VEC3 *out, const Curve *curve, float distance, float *offset, int *segment, float *start, int flag);

int func_L03_135270(VEC3 *out, float distance, float offset, int segment, float start, const Curve *curve)
{
    VEC3 point;

    if (GU_CurveIsClosed__FPC5Curvef(curve, 0.0625f)) {
        if (distance >= curve->total) {
            distance -= curve->total;
            segment = 0;
            offset = 0.0f;
            start = distance;
        } else if (distance < 0.0f) {
            offset = func_L03_135238(curve, curve->count - 2, 0.0f);
            distance += offset + *(curve->lengths + curve->count - 1);
            segment = curve->count - 2;
            start = distance - offset;
        }
    } else if (distance >= curve->total) {
        return 0;
    }
    if (GU_GetPathOfs__FP4VEC3PC5CurvefPfPiT3b(&point, curve, distance, &offset, &segment, &start, 0) == 3)
        return 0;
    *out = point;
    return 1;
}
