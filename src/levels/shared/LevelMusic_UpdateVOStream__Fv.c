/* LevelMusic_UpdateVOStream__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets the voice-over stream when it is no longer in use as one, and stops it
 * when it has played to its end.
 */

typedef struct SoundStreamInstance {
    char pad_00[0x1C];
    int flags;                      /* 0x1C */
} SoundStreamInstance;

extern SoundStreamInstance *D_L01_0026C198;

extern int SNDSTREAM_IsPlaying__FP19SoundStreamInstance(SoundStreamInstance *instance);
extern void LevelMusic_StopVO__Fb(int restoreVolume);

void LevelMusic_UpdateVOStream__Fv(void)
{
    if (D_L01_0026C198 != 0) {
        if ((D_L01_0026C198->flags & 7) != 2) {
            D_L01_0026C198 = 0;
        } else if (!SNDSTREAM_IsPlaying__FP19SoundStreamInstance(D_L01_0026C198)) {
            LevelMusic_StopVO__Fb(0);
        }
    }
}
