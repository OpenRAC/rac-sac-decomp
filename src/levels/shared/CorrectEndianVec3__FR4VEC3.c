/* CorrectEndianVec3__FR4VEC3 -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the three components of a vector.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef union SwapWord {
    float value;
    unsigned char bytes[4];
} SwapWord;

/* Reverses the four bytes of a word in place. */
static __inline__ void SwapBytes(float *value)
{
    const unsigned char *source = (const unsigned char *)value;
    SwapWord word;

    word.bytes[3] = source[0];
    word.bytes[2] = source[1];
    word.bytes[1] = source[2];
    word.bytes[0] = source[3];
    *value = word.value;
}

void CorrectEndianVec3__FR4VEC3(VEC3 *v)
{
    SwapBytes(&v->x);
    SwapBytes(&v->y);
    SwapBytes(&v->z);
}
