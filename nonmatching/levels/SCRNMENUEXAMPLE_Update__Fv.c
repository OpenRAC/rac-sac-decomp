/* SCRNMENUEXAMPLE_Update__Fv -- 292 bytes. LEVEL1.REL 0x099F58 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x92; 9 of 73 words differ.
 * Control flow and instruction mix match, but from the second lookup of the
 * current item onward the register roles differ: retail keeps the item
 * pointer in one register and the item kind in another, while the attempt
 * uses a different pair, so the index arithmetic and loads are renamed.
 * Register allocation.
 *
 * Example menu update: reads pad input, forwards it to the diagnostic HUD
 * when that is showing, otherwise handles cancel and confirm on the current
 * item (sounds, game-mode change or dialog) or updates the pause menu, then
 * refreshes the cursor colour.
 *
 * Reopen with the current item fetched once into a local pointer reused for
 * the enabled, kind and dialog checks, or with the three item lookups
 * arranged so the common subexpression is not shared, since the retail
 * register pattern suggests a different sharing of the lookup.
 */
typedef struct Item { char pad_00[0xCC]; unsigned char enabled; char pad_CD[3]; int kind; } Item;
typedef struct Menu { Item **items; char pad_04[4]; int cur; char pad_0C[0x10]; int result; } Menu;

extern Menu D_L01_0025ED88;
extern char PAUSEMODE_G_CursorCycleFx[];

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int mask);
extern int HUDDIAG_IsShowing__Fv(void);
extern void SCRNMENUEXAMPLE_UpateHudDiag__FUi(unsigned int pad);
extern void HUDSOUND_Play__F9eHUDSOUND(int cue);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void SCRNMENUEXAMPLE_ShowDialog__Fv(void);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(Menu *menu, unsigned int pad);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(char *fx);

void SCRNMENUEXAMPLE_Update__Fv(void)
{
    unsigned int flags;
    int k;

    flags = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    if (HUDDIAG_IsShowing__Fv()) {
        SCRNMENUEXAMPLE_UpateHudDiag__FUi(flags);
    } else if (flags & 0x410) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        goto cancel;
    } else if (flags & 0x80) {
        if (D_L01_0025ED88.items[D_L01_0025ED88.cur]->enabled) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            if (D_L01_0025ED88.items[D_L01_0025ED88.cur]->kind == 0) {
cancel:
                HUDSOUND_Play__F9eHUDSOUND(7);
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            } else if (D_L01_0025ED88.items[D_L01_0025ED88.cur]->enabled) {
                if (D_L01_0025ED88.items[D_L01_0025ED88.cur]->kind == 0x3EA) {
                    SCRNMENUEXAMPLE_ShowDialog__Fv();
                }
            }
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_0025ED88, flags);
    }
    D_L01_0025ED88.result = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
}
