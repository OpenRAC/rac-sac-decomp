/* LevelMusic_IsVOPlayingOrQueued__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a voice-over is playing or waiting to be started.
 */

struct SoundStreamInstance;

extern struct SoundStreamInstance *D_L01_0026C198;
extern char D_L01_0026C1A0[];

int LevelMusic_IsVOPlayingOrQueued__Fv(void)
{
    return D_L01_0026C198 != 0 || D_L01_0026C1A0[0] != 0;
}
