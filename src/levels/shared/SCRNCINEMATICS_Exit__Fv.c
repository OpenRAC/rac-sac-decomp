/* Run the existing handlers in their original order. */

extern void RENDEREFFECT_RestoreScreenEffectsState__Fv(void);
extern void GAMEMAP_ReleaseMapBuffers__Fv(void);
extern unsigned int HUDSOUND_Play__F9eHUDSOUND(int);
extern unsigned int BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv(void);

void SCRNCINEMATICS_Exit__Fv(void)
{
    BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv();
    GAMEMAP_ReleaseMapBuffers__Fv();
    HUDSOUND_Play__F9eHUDSOUND(7);
    RENDEREFFECT_RestoreScreenEffectsState__Fv();
}
