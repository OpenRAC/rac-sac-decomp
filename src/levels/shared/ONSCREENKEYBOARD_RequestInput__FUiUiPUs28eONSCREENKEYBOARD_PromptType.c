/* ONSCREENKEYBOARD_RequestInput__FUiUiPUs28eONSCREENKEYBOARD_PromptType -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears two on-screen keyboard result flags and, when the keyboard is idle,
 * starts a new input request with the given parameters. Always returns 1.
 */

extern unsigned char D_FE_00108AE4;
extern unsigned char D_FE_00108ADC;

extern int ONSCREENKEYBOARD_IsIdle__Fv(void);
extern void ONSCREENKEYBOARD_SetCommonAndSpecificParams__FUiPUs28eONSCREENKEYBOARD_PromptTypeUi(
    unsigned int a, unsigned short *b, int promptType, unsigned int c);

int ONSCREENKEYBOARD_RequestInput__FUiUiPUs28eONSCREENKEYBOARD_PromptType(
    unsigned int first, unsigned int second, unsigned short *third, int promptType)
{
    D_FE_00108AE4 = 0;
    D_FE_00108ADC = 0;
    if (ONSCREENKEYBOARD_IsIdle__Fv()) {
        ONSCREENKEYBOARD_SetCommonAndSpecificParams__FUiPUs28eONSCREENKEYBOARD_PromptTypeUi(
            second, third, promptType, first);
    }
    return 1;
}
