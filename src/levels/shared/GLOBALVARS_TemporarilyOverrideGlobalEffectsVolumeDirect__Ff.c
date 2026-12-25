/* GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the effects at the given fraction of the volume set in the options.
 */

typedef struct GlobalVars {
    char pad_00[0x1C];
    int musicVolume;                /* 0x1C */
    int fxVolume;                   /* 0x20 */
} GlobalVars;

extern GlobalVars *pGV;
extern void SOUND_SetGlobalVolume__Ff(float volume);

void GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(float volume)
{
    SOUND_SetGlobalVolume__Ff((float)pGV->fxVolume / 255.0f * volume);
}
