/* CorrectEndianWADHeader__FR10WAD_HEADER -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the file pointers and the last four words of a WAD header.
 */

struct WAD_FILE_HEADER;

typedef struct WAD_HEADER {
    char pad_00[4];
    struct WAD_FILE_HEADER *files[13];  /* 0x04 */
    unsigned int field_38;              /* 0x38 */
    unsigned int field_3C;              /* 0x3C */
    unsigned int field_40;              /* 0x40 */
    unsigned int field_44;              /* 0x44 */
} WAD_HEADER;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

extern void ApeEndianSwap__H1Z15WAD_FILE_HEADER_RPX01_v(struct WAD_FILE_HEADER **p);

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

void CorrectEndianWADHeader__FR10WAD_HEADER(WAD_HEADER *header)
{
    unsigned int i;

    for (i = 0; i < 13; i++) {
        ApeEndianSwap__H1Z15WAD_FILE_HEADER_RPX01_v(&header->files[i]);
    }
    Reverse32(&header->field_38);
    Reverse32(&header->field_3C);
    Reverse32(&header->field_40);
    Reverse32(&header->field_44);
}
