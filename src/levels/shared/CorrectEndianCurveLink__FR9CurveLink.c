/* CorrectEndianCurveLink__FR9CurveLink -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the word held by a curve link.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct CurveLink {
    unsigned int value;                     /* 0x00 */
} CurveLink;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

/* Builds a word from its four bytes, the highest one first. */
static __inline__ unsigned int PackBytes(unsigned int b3, unsigned int b2, unsigned int b1, unsigned int b0)
{
    union Word32 w;

    w.bytes.b3 = b3;
    w.bytes.b2 = b2;
    w.bytes.b1 = b1;
    w.bytes.b0 = b0;
    return w.value;
}

static __inline__ void Reverse32(unsigned int *field)
{
    const unsigned char *p = (const unsigned char *)field;

    *field = PackBytes(p[0], p[1], p[2], p[3]);
}

void CorrectEndianCurveLink__FR9CurveLink(CurveLink *link)
{
    Reverse32(&link->value);
}
