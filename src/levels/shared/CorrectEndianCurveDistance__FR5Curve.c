/* CorrectEndianCurveDistance__FR5Curve -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps the distance table of a curve, when it has one.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct Curve {
    char pad_00[8];
    float *distances;               /* 0x08 */
    char pad_0C[8];
    unsigned short count;           /* 0x14 */
} Curve;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

static __inline__ void Reverse32(void *field)
{
    union Word32 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b3 = p[0];
    w.bytes.b2 = p[1];
    w.bytes.b1 = p[2];
    w.bytes.b0 = p[3];
    *(unsigned int *)field = w.value;
}

void CorrectEndianCurveDistance__FR5Curve(Curve *curve)
{
    unsigned int i;

    if (curve->distances != 0) {
        for (i = 0; i < curve->count; i++)
            Reverse32(&curve->distances[i]);
    }
}
