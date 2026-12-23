/* SCRNRATCHETARENA_Exit__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the arena screen: drops its text targets and map buffers, lets the player
 * move again and plays the closing sound. The second function starts the level
 * chosen in the arena.
 */

extern int g_NextLevel;

extern unsigned int BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv(void);
extern void GAMEMAP_ReleaseMapBuffers__Fv(void);
extern void PLAYER_EnableUpdate__Fb(int enable);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int Arena_GetLevelToLoad__Fv(void);
extern void SetNextLevel__Fi(int level);
extern int UPDATE_ChangeToLevel__Fib(int level, int immediately);

void SCRNRATCHETARENA_Exit__Fv(void)
{
    BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv();
    GAMEMAP_ReleaseMapBuffers__Fv();
    PLAYER_EnableUpdate__Fb(1);
    HUDSOUND_Play__F9eHUDSOUND(7);
}

void func_L01_0A2600(void)
{
    SetNextLevel__Fi(Arena_GetLevelToLoad__Fv());
    UPDATE_ChangeToLevel__Fib(g_NextLevel, 1);
}
