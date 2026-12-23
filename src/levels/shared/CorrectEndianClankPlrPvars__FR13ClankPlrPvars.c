/* CorrectEndianClankPlrPvars__FR13ClankPlrPvars -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the moby link and the three words of the Clank player variables.
 */

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct ClankPlrPvars {
    MobyLink link;                  /* 0x00 */
    unsigned int field_04;          /* 0x04 */
    unsigned int field_08;          /* 0x08 */
    unsigned int field_0C;          /* 0x0C */
} ClankPlrPvars;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

extern void CorrectEndianMobyLink__FR8MobyLink(MobyLink *link);

static __inline__ void Reverse32(unsigned int *field)
{
    union Word32 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b3 = p[0];
    w.bytes.b2 = p[1];
    w.bytes.b1 = p[2];
    w.bytes.b0 = p[3];
    *field = w.value;
}

void CorrectEndianClankPlrPvars__FR13ClankPlrPvars(ClankPlrPvars *pvars)
{
    CorrectEndianMobyLink__FR8MobyLink(&pvars->link);
    Reverse32(&pvars->field_04);
    Reverse32(&pvars->field_08);
    Reverse32(&pvars->field_0C);
}
