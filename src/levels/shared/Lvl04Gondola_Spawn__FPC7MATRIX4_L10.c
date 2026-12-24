/* Lvl04Gondola_Spawn__FPC7MATRIX4 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a gondola at a matrix, in its first mode and fully transparent.
 */

struct MATRIX4;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x22];
    unsigned int color;             /* 0x68 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const struct MATRIX4 *m, int n);

Moby *Lvl04Gondola_Spawn__FPC7MATRIX4(const struct MATRIX4 *matrix)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xDF4130FC, 0xDF4130FC, matrix, 0);

    if (moby != 0) {
        moby->mode = 0;
        moby->color = 0xFFFFFF;
    }
    return moby;
}
