/* CorrectEndianShrubType__FR9ShrubType -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the six words of a shrub type.
 */

typedef unsigned int u32;

typedef struct ShrubType {
    u32 words[6];                   /* 0x00 */
} ShrubType;

/* A word seen as its four bytes, lowest first. */
typedef struct WordBytes {
    u32 b0 : 8;
    u32 b1 : 8;
    u32 b2 : 8;
    u32 b3 : 8;
} WordBytes;

static __inline__ void SwapWord(u32 *word)
{
    const unsigned char *src = (const unsigned char *)word;
    WordBytes swapped;

    swapped.b3 = src[0];
    swapped.b2 = src[1];
    swapped.b1 = src[2];
    swapped.b0 = src[3];
    *(WordBytes *)word = swapped;
}

void CorrectEndianShrubType__FR9ShrubType(ShrubType *type)
{
    SwapWord(&type->words[0]);
    SwapWord(&type->words[1]);
    SwapWord(&type->words[2]);
    SwapWord(&type->words[3]);
    SwapWord(&type->words[4]);
    SwapWord(&type->words[5]);
}
