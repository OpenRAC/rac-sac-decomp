/* Reset__12ApeSplineMgr -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unregisters every entry of the spline table, last one first, and empties the table.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

typedef struct ApeSpline {
    char pad_00[0x30];
    const VMethod *vtable;          /* 0x30 */
} ApeSpline;

typedef struct SplineEntry {
    unsigned int key;               /* 0x00 */
    ApeSpline *spline;              /* 0x04 */
} SplineEntry;

typedef struct SplineMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    char pad_04[0xC];
    SplineEntry *entries;           /* 0x10 */
} SplineMap;

extern SplineMap _12ApeSplineMgr$s_map;

static __inline__ void DeleteSpline(ApeSpline *spline)
{
    if (spline != 0) {
        const VMethod *method = &spline->vtable[1];

        ((void (*)(void *, int))method->func)((char *)spline + method->delta, 3);
    }
}

void Reset__12ApeSplineMgr(void)
{
    int count;
    int i;

    for (count = _12ApeSplineMgr$s_map.count; count > 0; count = i) {
        i = count - 1;
        DeleteSpline(_12ApeSplineMgr$s_map.entries[i].spline);
    }
    _12ApeSplineMgr$s_map.count = 0;
}
