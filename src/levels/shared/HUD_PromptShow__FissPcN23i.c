/* HUD_PromptShow__FissPcN23i -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a prompt: opens the prompt window with a sound when none is active, then
 * hands the current text to the window. The position and the two other texts are
 * not used. When a prompt opens, the window first receives the previous text,
 * which the last store then replaces. The result of the sound call is not used.
 */

typedef struct tFontPrintWindowData {
    char pad_00[0x14];
    const char *text;           /* 0x14 */
} tFontPrintWindowData;

extern int D_L01_0025CBF0;
extern int D_L01_0025CBF4;
extern int D_L01_0025CBF8;
extern int D_L01_0025CBFC;
extern int D_L01_0025CC00;
extern struct { int value; } D_L01_0025CC04;
extern const char *D_L01_0025CC08;
extern tFontPrintWindowData D_L01_003A2F60;

extern void HUD_PromptResetAndInit__Fb(int silent);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

void HUD_PromptShow__FissPcN23i(int type, short x, short y, char *text, char *text2, char *text3, int flags)
{
    D_L01_0025CC04.value = flags;
    if (D_L01_003A2F60.text != text) {
        if (D_L01_0025CC00 == 0) {
            HUD_PromptResetAndInit__Fb(0);
            D_L01_0025CC00 = 1;
            D_L01_0025CBFC = D_L01_0025CBF8;
            D_L01_0025CBF4 = type;
            D_L01_003A2F60.text = D_L01_0025CC08;
            D_L01_0025CC08 = text;
            HUDSOUND_Play__F9eHUDSOUND(6);
            D_L01_0025CBF0 = 2;
        }
        D_L01_003A2F60.text = D_L01_0025CC08;
    } else {
        D_L01_0025CBF0 = 2;
    }
}
