/* Arena_ReCalcRoundsForChallenge__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts one more started round when the given wave is a round of its own.
 */

typedef struct WaveParams {
    unsigned char isRound;      /* 0x00 */
    struct Moby *next;          /* 0x04 */
} WaveParams;

typedef struct Moby {
    char pad_00[0x54];
    WaveParams *params;         /* 0x54 */
} Moby;

extern int D_L01_00254A24;

void Arena_ReCalcRoundsForChallenge__FP4Moby(Moby *wave)
{
    if (wave != 0 && wave->params->isRound) {
        D_L01_00254A24++;
    }
}
