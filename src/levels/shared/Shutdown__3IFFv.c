/* Shutdown__3IFFv -- 708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Nothing to release for the IFF registry: reports success. The byte order
 * helpers of the IFF file structures follow it.
 */

typedef union SwapWord {
    unsigned int value;
    unsigned char bytes[4];
} SwapWord;

/* Reverses the four bytes of a word in place. */
static __inline__ void SwapBytes(unsigned int *value)
{
    const unsigned char *source = (const unsigned char *)value;
    SwapWord word;

    word.bytes[3] = source[0];
    word.bytes[2] = source[1];
    word.bytes[1] = source[2];
    word.bytes[0] = source[3];
    *value = word.value;
}

typedef struct IffWords3 {
    unsigned int field_00;          /* 0x00 */
    unsigned int field_04;          /* 0x04 */
    unsigned int field_08;          /* 0x08 */
} IffWords3;

typedef struct IffWords4 {
    unsigned int field_00;          /* 0x00 */
    unsigned int field_04;          /* 0x04 */
    unsigned int field_08;          /* 0x08 */
    unsigned int field_0C;          /* 0x0C */
} IffWords4;

typedef struct IffWords2 {
    unsigned int field_00;          /* 0x00 */
    unsigned int field_04;          /* 0x04 */
} IffWords2;

int Shutdown__3IFFv(void)
{
    return 1;
}

void func_FE_0A3750(IffWords3 *words)
{
    SwapBytes(&words->field_00);
    SwapBytes(&words->field_04);
    SwapBytes(&words->field_08);
}

void func_FE_0A3838(IffWords4 *words)
{
    SwapBytes(&words->field_00);
    SwapBytes(&words->field_04);
    SwapBytes(&words->field_08);
    SwapBytes(&words->field_0C);
}

void func_FE_0A3970(IffWords2 *words)
{
    SwapBytes(&words->field_00);
    SwapBytes(&words->field_04);
}
