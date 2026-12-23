/* CorrectEndianVec2__FR4VEC2 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the two components of a vector.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianVec4__FR4VEC4.c.
 */

typedef union Word {
    unsigned int value;
    unsigned char c[4];
} Word;

typedef struct VEC2 {
    float x;                 /* 0x00 */
    float y;                 /* 0x04 */
} VEC2;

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

void CorrectEndianVec2__FR4VEC2(VEC2 *self)
{
    SwapWord(&self->x);
    SwapWord(&self->y);
}
