/* LevelMusic_PlayVO__FPCcf -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a voice-over: stores the name of its stream, stops the one
 * that is playing and holds the new one back for five frames. The volume is the
 * level the music is lowered to meanwhile. The language is asked for but not used,
 * as in the retail code.
 */

extern char D_L01_0026C1A0[];
extern float D_L01_0026C2AC;
extern unsigned int g_frameCount;
extern unsigned int g_VOLockoutUntilFrame;

extern int GLOBALVARS_GetCurrentLanguage__Fv(void);
extern int sprintf(char *out, const char *format, ...);
extern void LevelMusic_StopVO__Fb(int restoreVolume);

void LevelMusic_PlayVO__FPCcf(const char *name, float musicVolume)
{
    GLOBALVARS_GetCurrentLanguage__Fv();
    sprintf(D_L01_0026C1A0, name);
    LevelMusic_StopVO__Fb(0);
    g_VOLockoutUntilFrame = g_frameCount + 5;
    D_L01_0026C2AC = musicVolume;
}
