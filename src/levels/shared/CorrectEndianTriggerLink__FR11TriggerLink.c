/* CorrectEndianTriggerLink__FR11TriggerLink -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the word held by a trigger link.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct TriggerLink {
    unsigned int value;                     /* 0x00 */
} TriggerLink;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

static __inline__ void Reverse32(unsigned int *field)
{
    const unsigned char *p = (const unsigned char *)field;
    unsigned int first = p[0];
    unsigned int second = p[1];
    unsigned int third = p[2];
    unsigned int fourth = p[3];
    union Word32 w;

    w.bytes.b3 = first;
    w.bytes.b2 = second;
    w.bytes.b1 = third;
    w.bytes.b0 = fourth;
    *field = w.value;
}

void CorrectEndianTriggerLink__FR11TriggerLink(TriggerLink *link)
{
    Reverse32(&link->value);
}
