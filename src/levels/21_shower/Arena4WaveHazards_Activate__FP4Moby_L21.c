/* Arena4WaveHazards_Activate__FP4Moby -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns on the sudzers, the showers and the dryers of a wave. A dryer marked for it is
 * overloaded instead of only turned on.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
} Moby;

typedef struct WaveHazardsParams {
    Moby *sudzers[9];               /* 0x00 */
    Moby *dryers[3];                /* 0x24 */
    Moby *showers[3];               /* 0x30 */
    unsigned char overload[3];      /* 0x3C */
} WaveHazardsParams;

extern void Arena4Sudzer_Activate__FP4Moby(Moby *moby);
extern void Arena4Shower_Activate__FP4Moby(Moby *moby);
extern void Arena4Dryer_Overload__FP4Moby(Moby *moby);
extern void Arena4Dryer_Activate__FP4Moby(Moby *moby);

void Arena4WaveHazards_Activate__FP4Moby(Moby *self)
{
    WaveHazardsParams *params = self->params;

    {
        int i;

        for (i = 0; i < 9; i++) {
            if (params->sudzers[i] != 0)
                Arena4Sudzer_Activate__FP4Moby(params->sudzers[i]);
        }
    }
    {
        int i;

        for (i = 0; i < 3; i++) {
            if (params->showers[i] != 0)
                Arena4Shower_Activate__FP4Moby(params->showers[i]);
        }
    }
    {
        int i;

        for (i = 0; i < 3; i++) {
            if (params->dryers[i] != 0) {
                if (params->overload[i])
                    Arena4Dryer_Overload__FP4Moby(params->dryers[i]);
                else
                    Arena4Dryer_Activate__FP4Moby(params->dryers[i]);
            }
        }
    }
}
