/* Spore_Spawn__FPC7MATRIX4b -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a spore at the given matrix and records the caller's flag in its
 * parameters when the moby was created.
 */

typedef struct MATRIX4 MATRIX4;

typedef struct SporeParams {
    char pad_00[4];
    unsigned char flag;             /* 0x04 */
} SporeParams;

typedef struct Moby {
    char pad_00[0x54];
    SporeParams *params;            /* 0x54 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char flags);

Moby *Spore_Spawn__FPC7MATRIX4b(const MATRIX4 *matrix, int flag)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x87610D90, 0x87610D90, matrix, 0);

    if (moby != 0) {
        moby->params->flag = flag;
    }
    return moby;
}
