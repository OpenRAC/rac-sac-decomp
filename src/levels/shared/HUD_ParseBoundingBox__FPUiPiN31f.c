/* HUD_ParseBoundingBox__FPUiPiN31f -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0AE1B0.c (commit 3470a58cb).
 */

static __inline__ int FloatToFixed(float t)
{
    int i;

    if (t == 0.0f)
        return 0;
    i = (int)t;
    return ((int)((t - (float)i) * 2047.0f)) | (i << 11);
}

extern unsigned char D_FE_000FB461;

int *HUD_ParseBoundingBox__FPUiPiN31f(int *src, int *o0, int *o1, int *o2, int *o3, float t)
{
    int *p;
    int *start;
    unsigned int h, w1, w2, hi;
    unsigned int y0, y1, y2, y3;
    int a, b, c, d;
    int r0, r1, r2, r3;
    int m;
    int i;

    p = src + 1;
    if (D_FE_000FB461 == 0)
        p = src;
    start = p;
    h = ((unsigned short *)p)[1];
    y0 = h & 0xFFF;
    if (h & 0x800)
        a = y0 | 0xFFFFF000;
    else
        a = y0;
    r0 = a;
    w1 = *p++;
    y1 = w1 & 0xFFF;
    if (w1 & 0x800)
        b = y1 | 0xFFFFF000;
    else
        b = y1;
    r1 = b;
    hi = *(unsigned int *)p >> 16;
    y2 = hi & 0xFFF;
    if (hi & 0x800)
        c = y2 | 0xFFFFF000;
    else
        c = y2;
    r2 = c;
    w2 = *p++;
    y3 = w2 & 0xFFF;
    if (w2 & 0x800)
        d = y3 | 0xFFFFF000;
    else
        d = y3;
    r3 = d;
    if (*(unsigned int *)start & 0x10000000) {
        if (t == 0.0f)
            m = 0;
        else if (t == 1.0f)
            m = 0x800;
        else
            m = FloatToFixed(t);
        r0 = (((*p++ - a) * m) >> 11) + a;
        r1 = (((*p++ - b) * m) >> 11) + b;
        r2 = (((*p++ - c) * m) >> 11) + c;
        r3 = (((*p++ - d) * m) >> 11) + d;
    }
    *o0 = r0;
    *o1 = r1;
    *o2 = r2;
    *o3 = r3;
    return p;
}
