/* Arena_PreCalcRoundsForChallenge__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the rounds of an arena challenge by following its chain of waves until
 * it ends, returns to a wave already seen or reaches 32 waves. The total is also
 * written back for a wave that is not a round.
 */

typedef struct WaveParams {
    unsigned char isRound;      /* 0x00 */
    struct Moby *next;          /* 0x04 */
} WaveParams;

typedef struct Moby {
    char pad_00[0x54];
    WaveParams *params;         /* 0x54 */
} Moby;

#define MAX_WAVES 32

extern int D_L01_00254A20;
extern int D_L01_00254A24;

void Arena_PreCalcRoundsForChallenge__FP4Moby(Moby *moby)
{
    Moby *visited[MAX_WAVES];
    Moby *wave;
    unsigned int count;
    int done;

    D_L01_00254A20 = 0;
    D_L01_00254A24 = 0;
    wave = moby;
    count = 0;
    done = 0;
    while (wave != 0 && !done) {
        unsigned int i;

        visited[count++] = wave;
        if (count >= MAX_WAVES)
            done = 1;
        D_L01_00254A20 = wave->params->isRound ? D_L01_00254A20 + 1u : D_L01_00254A20;
        wave = wave->params->next;
        for (i = 0; i < count; i++) {
            if (wave == visited[i])
                done = 1;
        }
    }
}
