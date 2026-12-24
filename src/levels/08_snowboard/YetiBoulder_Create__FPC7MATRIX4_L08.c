/* YetiBoulder_Create__FPC7MATRIX4 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the boulder of a yeti, which stays still until it is thrown.
 */

typedef struct MATRIX4 MATRIX4;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;                     /* 0x64 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char group);

Moby *YetiBoulder_Create__FPC7MATRIX4(const MATRIX4 *matrix)
{
    Moby *boulder = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x7AD88246, 0x7AD88246, matrix, 0);

    if (boulder == 0) {
        return 0;
    }
    boulder->flags |= 0x800;
    return boulder;
}
