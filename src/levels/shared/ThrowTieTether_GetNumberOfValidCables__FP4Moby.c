/* ThrowTieTether_GetNumberOfValidCables__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the cables of a tether: two, or three when it has a third anchor. As in the
 * original, the loop tests the third anchor whatever its counter is.
 */

typedef struct Moby Moby;

typedef struct TetherParams {
    Moby *anchors[3];               /* 0x00 */
} TetherParams;

struct Moby {
    char pad_00[0x54];
    TetherParams *params;           /* 0x54 */
};

unsigned char ThrowTieTether_GetNumberOfValidCables__FP4Moby(Moby *self)
{
    TetherParams *params = self->params;
    unsigned int i;

    for (i = 2; i < 3; i++) {
        if (params->anchors[2] == 0) {
            return i;
        }
    }
    return 3;
}
