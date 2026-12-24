/* TangleVineBlossom_Spawn__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a blossom in its first mode and returns it, or 0 when no object is free.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int form);

Moby *TangleVineBlossom_Spawn__Fv(void)
{
    Moby *blossom = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xC0078B95, 0xC0078B95, 0, 0);

    if (blossom != 0) {
        blossom->mode = 0;
        return blossom;
    }
    return 0;
}
