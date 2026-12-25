/* ArenaWave_GetNextWaveCount__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of enemies of the wave that follows this one, or 0 for the last wave.
 */

typedef struct Moby Moby;

typedef struct ArenaWaveParams {
    char pad_00[4];
    Moby *nextWave;                 /* 0x04 */
} ArenaWaveParams;

struct Moby {
    char pad_00[0x54];
    ArenaWaveParams *params;        /* 0x54 */
};

extern int ArenaWave_GetEnemyWaveCount__FP4Moby(Moby *wave);

int ArenaWave_GetNextWaveCount__FP4Moby(Moby *self)
{
    Moby *next = self->params->nextWave;

    if (next != 0) {
        return ArenaWave_GetEnemyWaveCount__FP4Moby(next);
    }
    return 0;
}
