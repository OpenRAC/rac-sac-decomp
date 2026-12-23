/* FindSegment__9ApeSplinefRf -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the spline segment that contains the parameter t, starting from the
 * cached segment index and wrapping around the segment table, and returns
 * the local fraction within that segment through the output pointer.
 * Returns 0xFFFFFFFF when no segment contains t.
 */

struct ApeSplineSeg {
    char pad_00[0x30];
    float t;                    /* 0x30 */
    char pad_34[0xC];
};

struct ApeSpline {
    char pad_00[0x20];
    unsigned int cyclic : 1;    /* 0x20 */
    unsigned int unk_20 : 15;
    unsigned int count : 16;    /* 0x22 */
    struct ApeSplineSeg *segs;  /* 0x24 */
    char pad_28[0x4];
    unsigned int cur;           /* 0x2C */
};

unsigned int FindSegment__9ApeSplinefRf(struct ApeSpline *self, float t, float *frac)
{
    unsigned int start;
    unsigned int idx;
    float t0;
    float t1;

    if (self->cyclic)
        t = t - (float)(int)t;
    idx = self->cur;
    start = idx;
    do {
        t0 = self->segs[idx].t;
        if (t0 <= t) {
            t1 = self->segs[idx + 1].t;
            if (t <= t1) {
                *frac = (t - t0) / (t1 - t0);
                self->cur = idx;
                return idx;
            }
        }
        idx++;
        if (idx >= self->count - 1)
            idx = 0;
    } while (idx != start);
    return 0xFFFFFFFF;
}
