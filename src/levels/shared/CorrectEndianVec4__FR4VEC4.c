/* CorrectEndianVec4__FR4VEC4 -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the four components of a vector.
 */

typedef union Word {
    unsigned int value;
    unsigned char c[4];
} Word;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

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

void CorrectEndianVec4__FR4VEC4(VEC4 *self)
{
    SwapWord(&self->x);
    SwapWord(&self->y);
    SwapWord(&self->z);
    SwapWord(&self->w);
}
