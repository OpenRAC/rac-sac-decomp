/* Arena4WaveHazards_Deactivate__FP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns off the sudzers, the showers and the dryers of a wave.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
} Moby;

typedef struct WaveHazardsParams {
    Moby *sudzers[9];               /* 0x00 */
    Moby *dryers[3];                /* 0x24 */
    Moby *showers[3];               /* 0x30 */
} WaveHazardsParams;

extern void Arena4Sudzer_Deactivate__FP4Moby(Moby *moby);
extern void Arena4Shower_Deactivate__FP4Moby(Moby *moby);
extern void Arena4Dryer_Deactivate__FP4Moby(Moby *moby);

void Arena4WaveHazards_Deactivate__FP4Moby(Moby *self)
{
    WaveHazardsParams *params = self->params;

    {
        int i;

        for (i = 0; i < 9; i++) {
            if (params->sudzers[i] != 0)
                Arena4Sudzer_Deactivate__FP4Moby(params->sudzers[i]);
        }
    }
    {
        int i;

        for (i = 0; i < 3; i++) {
            if (params->showers[i] != 0)
                Arena4Shower_Deactivate__FP4Moby(params->showers[i]);
        }
    }
    {
        int i;

        for (i = 0; i < 3; i++) {
            if (params->dryers[i] != 0)
                Arena4Dryer_Deactivate__FP4Moby(params->dryers[i]);
        }
    }
}
