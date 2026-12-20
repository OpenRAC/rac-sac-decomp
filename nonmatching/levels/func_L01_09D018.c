/* func_L01_09D018 -- 396 bytes. LEVEL1.REL 0x09D018 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xA2; 3 of 99 words differ.
 * The loop and call structure match retail. The only differences are in the
 * load of the global variables pointer: the attempt uses a different
 * temporary register for the high half of the address and for the loaded
 * value than retail, which swaps the roles of two registers across a short
 * run of instructions. Mismatch class: register allocation.
 *
 * Builds the pause menu's item list: sets up the menu, its screen limits
 * and colors, then for each pending help entry (one per pass, from the
 * highest id downwards) adds the matching item, and finally closes the item
 * list.
 *
 * Reopen with the global variables pointer read at a different point or
 * through a typed struct pointer declared elsewhere in the file, or with
 * the loop counter variables declared in a different order so the allocator
 * hands out the two temporaries the other way round.
 */
typedef struct {
    char pad00[0x14];
    unsigned int flags14;       /* 0x14 */
} PauseMenu;

typedef struct {
    char pad00[0xEE0];
    int count;                  /* 0xEE0 */
} GameVars;

typedef struct {
    short a;                    /* 0x00 */
    char pad02[2];
    short b;                    /* 0x04 */
    char pad06[2];
    short c;                    /* 0x08 */
    char pad0A[2];
    short d;                    /* 0x0C */
} HudBox;

extern PauseMenu D_L01_003A6890;
extern void *D_L01_00262928;
extern GameVars *pGV;

extern void *PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(PauseMenu *m, void *buf, unsigned int a, unsigned int b);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HudBox *bb, float f);
extern void PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(PauseMenu *m, short a, short b, short c, short d);
extern void PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(PauseMenu *m, unsigned int a, unsigned int b);
extern void PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(PauseMenu *m, unsigned int a, unsigned int b);
extern int HUDHELP_WasShownAndLogged__Fib(int k, int b);
extern int HUDHELP_GetHelpViewOrder__Fi(int k);
extern void PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(PauseMenu *m, int a, int b);
extern void *GetStr__Fi(int id);
extern void PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(PauseMenu *m, void *str, int k, unsigned int a, unsigned int b, unsigned int c, int d, unsigned int e, unsigned int f);
extern void PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(PauseMenu *m);

void func_L01_09D018(void)
{
    HudBox bb;
    int i;
    int k;
    int count;
    int next;
    void *str;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A6890, D_L01_00262928, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xFA, &bb, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A6890, bb.a, bb.b, bb.c, bb.d);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A6890, 0xF9, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A6890, 0x40602020, 0xFFB07050);
    count = pGV->count;
    if (count != 0) {
        do {
            i = 0xE3;
            next = count - 1;
            while (i >= 2) {
                k = -i;
                if (HUDHELP_WasShownAndLogged__Fib(k, 1) != 0) {
                    if (HUDHELP_GetHelpViewOrder__Fi(k) == count) {
                        PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A6890, 1, 1);
                        str = GetStr__Fi(i + 0x7CF);
                        PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A6890, str, k, 0, 0, 0, 1, 0, 0xFFFFFFFF);
                        break;
                    }
                }
                i -= 1;
            }
            count = next;
        } while (count != 0);
    }
    D_L01_003A6890.flags14 |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A6890);
}
