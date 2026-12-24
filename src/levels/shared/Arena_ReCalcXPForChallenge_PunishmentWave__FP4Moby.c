/* Arena_ReCalcXPForChallenge_PunishmentWave__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recalculates the experience of every enemy that a punishment wave spawns.
 */

struct Moby;

typedef struct WaveParams {
    char pad_00[0x18];
    struct Moby *enemies[0];        /* 0x18, one for each enemy of the wave */
} WaveParams;

typedef struct Moby {
    char pad_00[0x54];
    WaveParams *params;             /* 0x54 */
} Moby;

extern unsigned int ArenaWave_GetEnemyWaveCount__FP4Moby(Moby *wave);
extern void Arena_ReCalcXPForChallenge_SpawnMoby__FP4Moby(Moby *enemy);

void Arena_ReCalcXPForChallenge_PunishmentWave__FP4Moby(Moby *wave)
{
    unsigned int i;

    for (i = 0; i < ArenaWave_GetEnemyWaveCount__FP4Moby(wave); i++) {
        Arena_ReCalcXPForChallenge_SpawnMoby__FP4Moby(wave->params->enemies[i]);
    }
}
