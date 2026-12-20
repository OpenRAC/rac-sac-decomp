/* LEDGEGRAB_CalcLedgeEndPos__FP7RATCHETbP4VEC4 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the point a ratchet ends up at when it grabs a ledge: its
 * position lifted by a fixed height, moved half a unit along one ledge axis
 * (reversed when the flag is set) and 0.6 along another, written to the output.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_0500B0.c.
 */

typedef struct RATCHET {
    char pad_00[0x30];
    float pos[3];                   /* 0x30 */
    char pad_3C[0xC14];
    float axis_C50[3];              /* 0xC50 */
    char pad_C5C[0x14];
    float axis_C70[3];              /* 0xC70 */
} RATCHET;

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void Scale3(float *dst, float *src, float k)
{
    dst[0] = k * src[0];
    dst[1] = k * src[1];
    dst[2] = k * src[2];
}

static __inline__ void Add3(float *dst, float *a, float *b)
{
    dst[0] = a[0] + b[0];
    dst[1] = a[1] + b[1];
    dst[2] = a[2] + b[2];
}

void LEDGEGRAB_CalcLedgeEndPos__FP7RATCHETbP4VEC4(RATCHET *self, int flag, float *out)
{
    float start[3];
    float d[3];
    float e[3];
    float k;

    Copy3(start, self->pos);
    start[1] = start[1] + 1.5499999523162842f;
    k = 0.5f;
    if (flag != 0) {
        k = -k;
    }
    Scale3(d, self->axis_C70, k);
    Add3(start, start, d);
    Scale3(e, self->axis_C50, 0.6000000238418579f);
    Add3(out, start, e);
}
