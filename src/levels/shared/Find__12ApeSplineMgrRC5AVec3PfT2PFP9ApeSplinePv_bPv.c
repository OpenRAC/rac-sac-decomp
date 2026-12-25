/* Find__12ApeSplineMgrRC5AVec3PfT2PFP9ApeSplinePv_bPv -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the spline nearest to a position among those the optional filter
 * accepts. Reports the parameter on that spline and the distance when the
 * caller asks for them.
 */

struct ApeSpline;
struct AVec3;

typedef struct SplineMapEntry {
    unsigned int key;           /* 0x00 */
    struct ApeSpline *spline;   /* 0x04 */
} SplineMapEntry;

typedef struct SplineMap {
    unsigned short count;       /* 0x00 */
    unsigned short capacity;    /* 0x02 */
    char pad_04[0xC];
    SplineMapEntry *items;      /* 0x10 */
} SplineMap;

extern SplineMap _12ApeSplineMgr$s_map;
extern const float D_FE_001305CC;
extern float CalcTByPos__9ApeSplineRC5AVec3PUiPf(struct ApeSpline *self, const struct AVec3 *pos, unsigned int *segment, float *distance);

static __inline__ unsigned int Count(const SplineMap *self)
{
    return self->count;
}

static __inline__ struct ApeSpline *At(const SplineMap *self, unsigned int i)
{
    return self->items[i].spline;
}

struct ApeSpline *Find__12ApeSplineMgrRC5AVec3PfT2PFP9ApeSplinePv_bPv(const struct AVec3 *pos, float *outT, float *outDistance, unsigned char (*filter)(struct ApeSpline *spline, void *context), void *context)
{
    struct ApeSpline *best = 0;
    float bestT = 0.0f;
    float bestDistance = D_FE_001305CC;
    unsigned int i;

    for (i = 0; i < Count(&_12ApeSplineMgr$s_map); i++) {
        struct ApeSpline *spline = At(&_12ApeSplineMgr$s_map, i);

        if (filter == 0 || filter(spline, context)) {
            float distance;
            float t = CalcTByPos__9ApeSplineRC5AVec3PUiPf(spline, pos, 0, &distance);

            if (distance < bestDistance) {
                best = spline;
                bestDistance = distance;
                bestT = t;
            }
        }
    }
    if (outT != 0) {
        *outT = bestT;
    }
    if (outDistance != 0) {
        *outDistance = bestDistance;
    }
    return best;
}
