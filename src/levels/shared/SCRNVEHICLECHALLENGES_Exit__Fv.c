/* Run the existing handlers in their original order. */

extern void GAMEMAP_ReleaseMapBuffers__Fv(void);
extern unsigned int HUDSOUND_Play__F9eHUDSOUND(int);
extern void PLAYER_EnableUpdate__Fb(void *);
extern unsigned int BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv(void);

unsigned int SCRNVEHICLECHALLENGES_Exit__Fv(void)
{
    unsigned int value1;

    BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv();
    GAMEMAP_ReleaseMapBuffers__Fv();
    PLAYER_EnableUpdate__Fb(1);
    value1 = HUDSOUND_Play__F9eHUDSOUND(7);
    return value1;
}
