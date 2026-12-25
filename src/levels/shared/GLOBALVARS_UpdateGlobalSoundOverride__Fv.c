/* GLOBALVARS_UpdateGlobalSoundOverride__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the frames of a temporary volume override and restores the volume
 * of the options when they have passed.
 */

extern int D_FE_000F04DC;
extern void GLOBALVARS_UpdateGameVolumeFromTempSettings__Fv(void);

void GLOBALVARS_UpdateGlobalSoundOverride__Fv(void)
{
    if (D_FE_000F04DC != 0) {
        D_FE_000F04DC--;
        if (D_FE_000F04DC == 0)
            GLOBALVARS_UpdateGameVolumeFromTempSettings__Fv();
    }
}
