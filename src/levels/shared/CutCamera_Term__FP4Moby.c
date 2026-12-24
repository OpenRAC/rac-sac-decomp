/* CutCamera_Term__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps an active cut camera from respawning when its parameters ask for it.
 */

typedef struct CutCameraParams {
    char pad_00[0x50];
    unsigned char dontRespawn;  /* 0x50 */
} CutCameraParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x0E];
    CutCameraParams *params;    /* 0x54 */
} Moby;

extern void LEVEL_DontRespawnMobyImmediate__FP4Moby(Moby *moby);

void CutCamera_Term__FP4Moby(Moby *moby)
{
    if (moby->params->dontRespawn && moby->mode == 1) {
        LEVEL_DontRespawnMobyImmediate__FP4Moby(moby);
    }
}
