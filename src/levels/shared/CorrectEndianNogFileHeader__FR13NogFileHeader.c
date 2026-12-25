/* CorrectEndianNogFileHeader__FR13NogFileHeader -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps the three 32-bit fields that follow the first word of the header.
 * The local word is not cleared before its bytes are set one by one: the retail code
 * masks its old contents too.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct NogFileHeader {
    char pad_00[4];
    unsigned int unk_04;            /* 0x04 */
    unsigned int unk_08;            /* 0x08 */
    unsigned int unk_0C;            /* 0x0C */
} NogFileHeader;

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

void CorrectEndianNogFileHeader__FR13NogFileHeader(NogFileHeader *header)
{
    Reverse32(&header->unk_04);
    Reverse32(&header->unk_08);
    Reverse32(&header->unk_0C);
}
