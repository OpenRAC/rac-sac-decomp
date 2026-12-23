/* CorrectEndianMGDPrimUpCapsule__FR17MGD_PrimUpCapsule -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of an upright capsule: its position vector and the two
 * words after it.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MGD_PrimUpCapsule {
    VEC3 position;                  /* 0x00 */
    u32 field_0C;                   /* 0x0C */
    u32 field_10;                   /* 0x10 */
} MGD_PrimUpCapsule;

/* A word seen as its four bytes, lowest first. */
typedef struct WordBytes {
    u32 b0 : 8;
    u32 b1 : 8;
    u32 b2 : 8;
    u32 b3 : 8;
} WordBytes;

extern void CorrectEndianVec3__FR4VEC3(VEC3 *vector);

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

void CorrectEndianMGDPrimUpCapsule__FR17MGD_PrimUpCapsule(MGD_PrimUpCapsule *capsule)
{
    CorrectEndianVec3__FR4VEC3(&capsule->position);
    SwapWord(&capsule->field_0C);
    SwapWord(&capsule->field_10);
}
