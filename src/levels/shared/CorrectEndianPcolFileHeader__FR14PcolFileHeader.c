/* CorrectEndianPcolFileHeader__FR14PcolFileHeader -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the four words after the magic of a collision
 * file header.
 */

typedef union Word {
    unsigned int value;
    unsigned char c[4];
} Word;

typedef struct PcolFileHeader {
    int magic;                  /* 0x00 */
    unsigned int field_04;      /* 0x04 */
    unsigned int field_08;      /* 0x08 */
    unsigned int field_0C;      /* 0x0C */
    unsigned int field_10;      /* 0x10 */
} PcolFileHeader;

/* Reverses the four bytes of a word in place. */
static __inline__ void SwapWord(void *data)
{
    const unsigned char *bytes = data;
    Word swapped;

    swapped.c[3] = bytes[0];
    swapped.c[2] = bytes[1];
    swapped.c[1] = bytes[2];
    swapped.c[0] = bytes[3];
    *(Word *)data = swapped;
}

void CorrectEndianPcolFileHeader__FR14PcolFileHeader(PcolFileHeader *self)
{
    SwapWord(&self->field_04);
    SwapWord(&self->field_08);
    SwapWord(&self->field_0C);
    SwapWord(&self->field_10);
}
