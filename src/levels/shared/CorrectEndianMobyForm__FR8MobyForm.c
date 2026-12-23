/* CorrectEndianMobyForm__FR8MobyForm -- 816 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the words of a moby form and of its collision primitives pointer.
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

struct MobyCollPrims;

struct MobyForm {
    unsigned int field_00;           /* 0x00 */
    unsigned int flags;              /* 0x04 */
    unsigned int field_08;           /* 0x08 */
    unsigned int field_0C;           /* 0x0C */
    struct MobyCollPrims *collPrims; /* 0x10 */
    unsigned int field_14;           /* 0x14 */
    unsigned int field_18;           /* 0x18 */
    char pad_1C[4];
    unsigned int field_20;           /* 0x20 */
    unsigned int field_24;           /* 0x24 */
    unsigned int field_28;           /* 0x28 */
    unsigned int field_2C;           /* 0x2C */
};

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

extern void ApeEndianSwap__H1Z13MobyCollPrims_RPX01_v(struct MobyCollPrims **p);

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

void CorrectEndianMobyForm__FR8MobyForm(struct MobyForm *form)
{
    Reverse32(&form->field_00);
    Reverse32(&form->flags);
    Reverse32(&form->field_08);
    Reverse32(&form->field_0C);
    ApeEndianSwap__H1Z13MobyCollPrims_RPX01_v(&form->collPrims);
    Reverse32(&form->field_14);
    Reverse32(&form->field_18);
    Reverse32(&form->field_20);
    Reverse32(&form->field_24);
    Reverse32(&form->field_28);
    Reverse32(&form->field_2C);
}
