/* ArenaWave_StartWave__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a wave: sets its timer, in whole frames, then sends the crate teleporters that the
 * wave uses and gives all three their delays.
 * The result of each teleporter start, which tells whether it could go, is not used.
 */

typedef struct ArenaWaveParams {
    char pad_00[0xC];
    float duration;                 /* 0x0C: in seconds */
    char pad_10[0x38];
    unsigned char useTeleporter[3]; /* 0x48 */
    char pad_4B;
    float teleporterDelay[3];       /* 0x4C */
} ArenaWaveParams;

typedef struct Moby {
    char pad_00[0x54];
    ArenaWaveParams *params;        /* 0x54 */
    char pad_58[0x18];
    float timer;                    /* 0x70 */
} Moby;

extern Moby *g_arenaWave_CrateTeleporters[3];
extern int CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0(Moby *self, int spawnType,
    void (*callback)(Moby *, Moby *), Moby *other);
extern void CrateTeleporter_SetDelay__FP4Mobyf(Moby *self, float delay);

void ArenaWave_StartWave__FP4Moby(Moby *self)
{
    ArenaWaveParams *params = self->params;

    self->timer = (int)(params->duration * 25.0f);
    if (g_arenaWave_CrateTeleporters[0] && g_arenaWave_CrateTeleporters[1] && g_arenaWave_CrateTeleporters[2]) {
        if (params->useTeleporter[0]) {
            CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0(g_arenaWave_CrateTeleporters[0], 2, 0, 0);
        }
        if (params->useTeleporter[1]) {
            CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0(g_arenaWave_CrateTeleporters[1], 1, 0, 0);
        }
        if (params->useTeleporter[2]) {
            CrateTeleporter_Go__FP4Moby13CTP_SpawnTypePFP4MobyP4Moby_vT0(g_arenaWave_CrateTeleporters[2], 1, 0, 0);
        }
        CrateTeleporter_SetDelay__FP4Mobyf(g_arenaWave_CrateTeleporters[0], params->teleporterDelay[0]);
        CrateTeleporter_SetDelay__FP4Mobyf(g_arenaWave_CrateTeleporters[1], params->teleporterDelay[1]);
        CrateTeleporter_SetDelay__FP4Mobyf(g_arenaWave_CrateTeleporters[2], params->teleporterDelay[2]);
    }
}
