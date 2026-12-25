/* GCSUTIL_AllocCurve__FP9GCS_CurvePC5Curve -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates the points of a run-time curve, one for each point of the source
 * curve, and records their number.
 */

typedef struct GCS_CurvePoint {
    char pad_00[0x38];
} GCS_CurvePoint; /* 0x38 */

typedef struct GCS_Curve {
    GCS_CurvePoint *points; /* 0x00 */
    int count;              /* 0x04 */
} GCS_Curve;

typedef struct Curve {
    char pad_00[0x14];
    unsigned short count; /* 0x14 */
} Curve;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

static __inline__ void *AllocLevel(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

void GCSUTIL_AllocCurve__FP9GCS_CurvePC5Curve(GCS_Curve *curve, const Curve *source)
{
    int count = source->count;

    curve->points = AllocLevel(count * sizeof(GCS_CurvePoint));
    curve->count = count;
}
