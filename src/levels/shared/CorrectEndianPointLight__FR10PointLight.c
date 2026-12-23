/* CorrectEndianPointLight__FR10PointLight -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of a point light: its position vector and the two
 * words after it.
 */

typedef unsigned int u32;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct PointLight {
    VEC4 position;                  /* 0x00 */
    u32 field_10;                   /* 0x10 */
    u32 field_14;                   /* 0x14 */
} PointLight;

/* A word seen as its four bytes, lowest first. */
typedef struct WordBytes {
    u32 b0 : 8;
    u32 b1 : 8;
    u32 b2 : 8;
    u32 b3 : 8;
} WordBytes;

extern void CorrectEndianVec4__FR4VEC4(VEC4 *vector);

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

void CorrectEndianPointLight__FR10PointLight(PointLight *light)
{
    CorrectEndianVec4__FR4VEC4(&light->position);
    SwapWord(&light->field_10);
    SwapWord(&light->field_14);
}
