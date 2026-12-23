/* CorrectEndianWADFileHeader__FR15WAD_FILE_HEADER -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the numbers and pointers of a WAD file header.
 */

typedef struct WAD_FILE_HEADER {
    unsigned int field_00;              /* 0x00 */
    char pad_04[0x60];
    unsigned int field_64;              /* 0x64 */
    unsigned int field_68;              /* 0x68 */
    struct WAD_FILE_HEADER *field_6C;   /* 0x6C */
    struct WAD_FILE_HEADER *field_70;   /* 0x70 */
    unsigned int field_74;              /* 0x74 */
    unsigned int mesh_loaded;           /* 0x78 */
    void *mesh;                         /* 0x7C */
    unsigned int field_80;              /* 0x80 */
    void *field_84;                     /* 0x84 */
} WAD_FILE_HEADER;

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
extern void ApeEndianSwap__H1Zv_RPX01_v(void **p);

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

void CorrectEndianWADFileHeader__FR15WAD_FILE_HEADER(WAD_FILE_HEADER *header)
{
    Reverse32(&header->field_00);
    Reverse32(&header->field_64);
    Reverse32(&header->field_68);
    ApeEndianSwap__H1Z15WAD_FILE_HEADER_RPX01_v(&header->field_6C);
    ApeEndianSwap__H1Z15WAD_FILE_HEADER_RPX01_v(&header->field_70);
    Reverse32(&header->field_74);
    Reverse32(&header->mesh_loaded);
    ApeEndianSwap__H1Zv_RPX01_v(&header->mesh);
    Reverse32(&header->field_80);
    ApeEndianSwap__H1Zv_RPX01_v(&header->field_84);
}
