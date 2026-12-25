/* LevelMusic_StopVO__Fb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the voice-over that is playing, if any, and on request sets the volume of
 * the effects back to full.
 */

struct SoundStreamInstance;

extern struct SoundStreamInstance *D_L01_0026C198;

extern void SNDSTREAM_StopInstance__FP19SoundStreamInstance(struct SoundStreamInstance *instance);
extern void GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(float volume);

void LevelMusic_StopVO__Fb(int restoreVolume)
{
    if (D_L01_0026C198 != 0) {
        SNDSTREAM_StopInstance__FP19SoundStreamInstance(D_L01_0026C198);
    }
    D_L01_0026C198 = 0;
    if (restoreVolume) {
        GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(1.0f);
    }
}
