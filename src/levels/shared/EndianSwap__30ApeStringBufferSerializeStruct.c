/* EndianSwap__30ApeStringBufferSerializeStruct -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the three words of a serialized string buffer.
 */

typedef struct ApeStringBufferSerializeStruct {
    unsigned int field_00;          /* 0x00 */
    unsigned int field_04;          /* 0x04 */
    unsigned int field_08;          /* 0x08 */
} ApeStringBufferSerializeStruct;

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

void EndianSwap__30ApeStringBufferSerializeStruct(ApeStringBufferSerializeStruct *self)
{
    SwapBytes(&self->field_00);
    SwapBytes(&self->field_04);
    SwapBytes(&self->field_08);
}
